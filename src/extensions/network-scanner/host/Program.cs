// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Ignore spaces when naming a scan result. | A spaced range still has to map to one result file. | | Grok 4.7 |
// | 2026-12-02 | Host quick scans and single-host deep probes. | Salamatrix listings cannot wait for a whole subnet scan. | | Grok 4.7 |
using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Net;
using System.Text;
using System.Text.Json;
using System.Threading;
using System.Threading.Tasks;
using KillerScan.Engine;

namespace OpenSamandarin.ScannerHost
{
    internal static class Program
    {
        private const int MaxTargetLength = 256;
        private static readonly JsonSerializerOptions JsonOptions = new JsonSerializerOptions
        {
            WriteIndented = true
        };

        private static int Main(string[] args)
        {
            try
            {
                return RunAsync(args).GetAwaiter().GetResult();
            }
            catch (Exception ex)
            {
                Console.Error.WriteLine(ex.GetBaseException().Message);
                return 1;
            }
        }

        private static async Task<int> RunAsync(string[] args)
        {
            var options = HostOptions.Parse(args);
            if (options == null)
                return 4;
            Directory.CreateDirectory(options.DataDirectory);
            switch (options.Command)
            {
                case "detect":
                    return Detect(options);
                case "validate":
                    return Validate(options);
                case "scan":
                    return await ScanAsync(options, quick: true).ConfigureAwait(false);
                case "probe":
                    return await ProbeAsync(options).ConfigureAwait(false);
                default:
                    return 4;
            }
        }

        private static int Detect(HostOptions options)
        {
            var local = LocalNetwork.Detect();
            var document = new NetworkDocument();
            if (local != null && !string.IsNullOrWhiteSpace(local.Subnet))
            {
                document.subnet = local.Subnet;
                document.localIp = local.LocalIp ?? "";
                document.gateway = local.Gateway ?? "";
                document.dns = local.Dns ?? "";
                document.adapter = local.AdapterName ?? "";
                document.@interface = local.InterfaceLabel ?? "";
                document.linkSpeed = local.LinkSpeedText ?? "";
            }
            WriteJson(Path.Combine(options.DataDirectory, "networks.json"), document);
            return 0;
        }

        private static int Validate(HostOptions options)
        {
            var parsed = ParseTarget(options.Target);
            var result = new ValidationDocument();
            if (parsed == null)
            {
                result.ok = false;
                result.error = "invalid";
            }
            else if (!parsed.Ok)
            {
                result.ok = false;
                result.error = parsed.Error.ToString().ToLowerInvariant();
                result.detail = parsed.Detail ?? "";
            }
            else
            {
                result.ok = true;
                result.targets = parsed.Targets.ToArray();
            }
            if (!string.IsNullOrWhiteSpace(options.ResultPath))
                WriteJson(options.ResultPath, result);
            return result.ok ? 0 : 2;
        }

        private static async Task<int> ScanAsync(HostOptions options, bool quick)
        {
            var parsed = ParseTarget(options.Target);
            if (parsed == null || !parsed.Ok || parsed.Targets.Count != 1)
            {
                WriteScanFailure(options, options.Target, parsed);
                return 2;
            }
            var target = parsed.Targets[0];
            var path = ScanPath(options, target);
            FileStream scanLock;
            if (!TryLock(path + ".lock", out scanLock))
                return 3;
            using (scanLock)
            {
                var document = NewDocument(target, quick ? "quick" : "probe");
                document.stage = "discovering";
                var devices = new Dictionary<string, StoredDevice>(StringComparer.Ordinal);
                var gate = new object();
                var lastFlush = DateTime.MinValue;
                WriteJson(path, document);
                try
                {
                    LocalNetwork.Detect();
                    try { OuiLookup.Load(); }
                    catch (Exception ex)
                    {
                        Console.Error.WriteLine(ex.GetBaseException().Message);
                    }
                    var scanner = new NetworkScanner();
                    scanner.DeviceFound += device =>
                    {
                        var stored = Project(device);
                        if (stored == null)
                            return;
                        var flush = false;
                        lock (gate)
                        {
                            devices[stored.ip] = stored;
                            var now = DateTime.UtcNow;
                            if ((now - lastFlush).TotalMilliseconds >= 400)
                            {
                                lastFlush = now;
                                flush = true;
                            }
                        }
                        if (flush)
                            Flush(path, document, devices, gate);
                    };
                    scanner.StatusChanged += status =>
                    {
                        document.stage = StageName(status.Stage);
                        document.count = status.Count;
                        Flush(path, document, devices, gate);
                    };
                    using (var cancellation = new CancellationTokenSource())
                    {
                        ConsoleCancelEventHandler cancel = (sender, eventArgs) =>
                        {
                            eventArgs.Cancel = true;
                            cancellation.Cancel();
                        };
                        Console.CancelKeyPress += cancel;
                        try
                        {
                            var found = await scanner.ScanSubnetAsync(
                                target, cancellation.Token, fullScan: false).ConfigureAwait(false);
                            lock (gate)
                            {
                                devices.Clear();
                                if (found != null)
                                {
                                    foreach (var device in found)
                                    {
                                        var stored = Project(device);
                                        if (stored != null)
                                            devices[stored.ip] = stored;
                                    }
                                }
                            }
                        }
                        finally
                        {
                            Console.CancelKeyPress -= cancel;
                        }
                    }
                    document.state = "completed";
                    document.stage = "complete";
                    document.finishedAt = Timestamp();
                    Flush(path, document, devices, gate);
                    return 0;
                }
                catch (OperationCanceledException)
                {
                    document.state = "failed";
                    document.error = "canceled";
                    document.finishedAt = Timestamp();
                    Flush(path, document, devices, gate);
                    return 1;
                }
                catch (Exception ex)
                {
                    document.state = "failed";
                    document.error = ex.GetBaseException().Message;
                    document.finishedAt = Timestamp();
                    Flush(path, document, devices, gate);
                    return 1;
                }
            }
        }

        private static async Task<int> ProbeAsync(HostOptions options)
        {
            IPAddress address;
            if (options.Address == null ||
                !IPAddress.TryParse(options.Address, out address) ||
                address.AddressFamily != System.Net.Sockets.AddressFamily.InterNetwork)
                return 2;
            var parsed = ParseTarget(options.Target);
            if (parsed == null || !parsed.Ok || parsed.Targets.Count != 1)
                return 2;
            var target = parsed.Targets[0];
            var path = ScanPath(options, target);
            FileStream scanLock;
            if (!TryLock(path + ".lock", out scanLock))
                return 3;
            using (scanLock)
            {
                var document = ReadJson<ScanDocument>(path) ?? NewDocument(target, "probe");
                document.mode = "probe";
                document.state = "running";
                document.stage = "probe";
                document.error = "";
                document.finishedAt = "";
                var devices = Index(document);
                WriteJson(path, document);
                try
                {
                    LocalNetwork.Detect();
                    try { OuiLookup.Load(); }
                    catch (Exception ex)
                    {
                        Console.Error.WriteLine(ex.GetBaseException().Message);
                    }
                    var scanner = new NetworkScanner();
                    using (var cancellation = new CancellationTokenSource())
                    {
                        var device = await scanner.DeepProbeHostAsync(
                            address.ToString(),
                            cancellation.Token,
                            portConcurrency: 128,
                            flushLocalDnsCache: false).ConfigureAwait(false);
                        var stored = Project(device);
                        if (stored != null)
                            devices[stored.ip] = stored;
                    }
                    document.state = "completed";
                    document.stage = "complete";
                    document.finishedAt = Timestamp();
                    document.devices = Sorted(devices);
                    document.count = document.devices.Length;
                    WriteJson(path, document);
                    return 0;
                }
                catch (Exception ex)
                {
                    document.state = "failed";
                    document.error = ex.GetBaseException().Message;
                    document.finishedAt = Timestamp();
                    document.devices = Sorted(devices);
                    WriteJson(path, document);
                    return 1;
                }
            }
        }

        private static void WriteScanFailure(HostOptions options, string target, ScanTargetResult parsed)
        {
            var safeTarget = string.IsNullOrWhiteSpace(target) ? "invalid" : target.Trim();
            string key;
            if (!TryTargetKey(safeTarget, out key))
                key = "invalid";
            var document = NewDocument(safeTarget, "quick");
            document.state = "failed";
            document.stage = "failed";
            document.error = parsed == null
                ? "invalid"
                : (parsed.Error + " " + (parsed.Detail ?? "")).Trim();
            document.finishedAt = Timestamp();
            var directory = Path.Combine(options.DataDirectory, "scans");
            Directory.CreateDirectory(directory);
            WriteJson(Path.Combine(directory, key + ".json"), document);
        }

        private static ScanDocument NewDocument(string target, string mode)
        {
            return new ScanDocument
            {
                target = target,
                mode = mode,
                state = "running",
                stage = "discovering",
                error = "",
                startedAt = Timestamp(),
                finishedAt = "",
                devices = new StoredDevice[0]
            };
        }

        private static void Flush(
            string path, ScanDocument document,
            Dictionary<string, StoredDevice> devices, object gate)
        {
            StoredDevice[] snapshot;
            lock (gate)
                snapshot = Sorted(devices);
            document.devices = snapshot;
            document.count = snapshot.Length;
            try { WriteJson(path, document); }
            catch (Exception ex)
            {
                Console.Error.WriteLine(ex.GetBaseException().Message);
            }
        }

        private static Dictionary<string, StoredDevice> Index(ScanDocument document)
        {
            var devices = new Dictionary<string, StoredDevice>(StringComparer.Ordinal);
            if (document.devices == null)
                return devices;
            foreach (var device in document.devices)
            {
                if (device != null && !string.IsNullOrWhiteSpace(device.ip))
                    devices[device.ip] = device;
            }
            return devices;
        }

        private static StoredDevice[] Sorted(Dictionary<string, StoredDevice> devices)
        {
            return devices.Values
                .OrderBy(device => IpKey(device.ip))
                .ThenBy(device => device.ip, StringComparer.Ordinal)
                .ToArray();
        }

        private static uint IpKey(string ip)
        {
            IPAddress address;
            if (!IPAddress.TryParse(ip, out address))
                return 0;
            var bytes = address.GetAddressBytes();
            if (bytes.Length != 4)
                return 0;
            return ((uint)bytes[0] << 24) | ((uint)bytes[1] << 16) |
                   ((uint)bytes[2] << 8) | bytes[3];
        }

        private static StoredDevice Project(NetworkDevice device)
        {
            if (device == null || string.IsNullOrWhiteSpace(device.IpAddress))
                return null;
            IPAddress address;
            if (!IPAddress.TryParse(device.IpAddress, out address) ||
                address.AddressFamily != System.Net.Sockets.AddressFamily.InterNetwork)
                return null;
            var stored = new StoredDevice
            {
                ip = address.ToString(),
                hostname = device.Hostname ?? "",
                mac = device.MacAddress ?? "",
                vendor = device.Vendor ?? "",
                type = string.IsNullOrWhiteSpace(device.DeviceType) ? "Unknown" : device.DeviceType,
                ttl = device.Ttl,
                httpTitle = device.HttpTitle ?? "",
                httpServer = device.HttpServer ?? "",
                sshBanner = device.SshBanner ?? "",
                tlsSubject = device.TlsSubject ?? "",
                snmp = device.SnmpDescr ?? "",
                netbios = device.NetbiosName ?? "",
                ssdp = device.SsdpServer ?? "",
                mdns = device.MdnsServices == null
                    ? new string[0]
                    : device.MdnsServices.Where(item => !string.IsNullOrWhiteSpace(item)).ToArray(),
                ports = device.OpenPorts == null
                    ? new int[0]
                    : device.OpenPorts.Where(port => port >= 1 && port <= 65535).Distinct().OrderBy(port => port).ToArray(),
                web = "",
                confidence = "",
                signals = new StoredSignal[0]
            };
            var best = DeviceAccess.BestWeb(device);
            if (best != null)
            {
                var web = DeviceAccess.Address(stored.ip, best) ?? "";
                if (web.StartsWith("http://", StringComparison.Ordinal) ||
                    web.StartsWith("https://", StringComparison.Ordinal))
                    stored.web = web;
            }
            if (device.Recognition != null)
            {
                stored.confidence = device.Recognition.Confidence.ToString().ToLowerInvariant();
                if (device.Recognition.Signals != null)
                {
                    stored.signals = device.Recognition.Signals
                        .Where(signal => signal != null && !string.IsNullOrWhiteSpace(signal.Source))
                        .Select(signal => new StoredSignal
                        {
                            source = signal.Source,
                            detail = signal.Detail ?? "",
                            weight = signal.Weight
                        })
                        .ToArray();
                }
            }
            return stored;
        }

        private static string StageName(ScanStage stage)
        {
            switch (stage)
            {
                case ScanStage.Discovering: return "discovering";
                case ScanStage.ResolvingMacs: return "resolvingMacs";
                case ScanStage.Probing: return "probing";
                case ScanStage.ResolvingHosts: return "resolvingHosts";
                case ScanStage.Complete: return "complete";
                default: return "discovering";
            }
        }

        private static ScanTargetResult ParseTarget(string target)
        {
            if (string.IsNullOrWhiteSpace(target) || target.Length > MaxTargetLength)
                return null;
            foreach (var character in target)
            {
                if (character != ' ' && character != '\t' &&
                    (character < '0' || character > '9') &&
                    character != '.' && character != '/' && character != '-' &&
                    character != ',' && character != ';')
                    return null;
            }
            return ScanTargets.Parse(target);
        }

        private static string ScanPath(HostOptions options, string target)
        {
            string key;
            if (!TryTargetKey(target, out key))
                throw new InvalidOperationException("Target cannot be stored.");
            var directory = Path.Combine(options.DataDirectory, "scans");
            Directory.CreateDirectory(directory);
            return Path.Combine(directory, key + ".json");
        }

        private static bool TryTargetKey(string target, out string key)
        {
            var builder = new StringBuilder(target.Length);
            foreach (var character in target.Trim())
            {
                if (character == '/' || character == '\\' || character == ':')
                    builder.Append('_');
                else if (character == ' ' || character == '\t')
                    continue;
                else if (char.IsLetterOrDigit(character) || character == '.' ||
                         character == '_' || character == '-')
                    builder.Append(character);
                else
                {
                    key = "";
                    return false;
                }
            }
            key = builder.ToString();
            return key.Length > 0 && key.Length <= 180;
        }

        private static bool TryLock(string path, out FileStream stream)
        {
            stream = null;
            try
            {
                var directory = Path.GetDirectoryName(path);
                if (!string.IsNullOrEmpty(directory))
                    Directory.CreateDirectory(directory);
                stream = new FileStream(
                    path, FileMode.OpenOrCreate, FileAccess.ReadWrite, FileShare.None);
                var bytes = Encoding.ASCII.GetBytes(
                    System.Diagnostics.Process.GetCurrentProcess().Id.ToString(
                        CultureInfo.InvariantCulture));
                stream.SetLength(0);
                stream.Write(bytes, 0, bytes.Length);
                stream.Flush();
                return true;
            }
            catch (IOException)
            {
                if (stream != null)
                    stream.Dispose();
                stream = null;
                return false;
            }
        }

        private static readonly object WriteGate = new object();

        private static void WriteJson(string path, object value)
        {
            lock (WriteGate)
                WriteJsonUnlocked(path, value);
        }

        private static void WriteJsonUnlocked(string path, object value)
        {
            var directory = Path.GetDirectoryName(path);
            if (!string.IsNullOrEmpty(directory))
                Directory.CreateDirectory(directory);
            var temporary = path + ".tmp";
            File.WriteAllText(temporary, JsonSerializer.Serialize(value, JsonOptions), new UTF8Encoding(false));
            if (File.Exists(path))
                File.Replace(temporary, path, null);
            else
                File.Move(temporary, path);
        }

        private static T ReadJson<T>(string path) where T : class
        {
            try
            {
                if (!File.Exists(path))
                    return null;
                return JsonSerializer.Deserialize<T>(File.ReadAllText(path, Encoding.UTF8), JsonOptions);
            }
            catch (Exception)
            {
                return null;
            }
        }

        private static string Timestamp()
        {
            return DateTime.UtcNow.ToString("yyyy-MM-ddTHH:mm:ssZ", CultureInfo.InvariantCulture);
        }

        private sealed class HostOptions
        {
            public string Command;
            public string DataDirectory;
            public string Target;
            public string Address;
            public string ResultPath;

            public static HostOptions Parse(string[] args)
            {
                if (args == null || args.Length == 0)
                    return null;
                var options = new HostOptions { Command = args[0] };
                if (options.Command != "detect" && options.Command != "validate" &&
                    options.Command != "scan" && options.Command != "probe")
                    return null;
                for (var index = 1; index < args.Length; ++index)
                {
                    var name = args[index];
                    if (name == "--quick")
                        continue;
                    if (index + 1 >= args.Length)
                        return null;
                    var value = args[++index];
                    if (name == "--data")
                        options.DataDirectory = value;
                    else if (name == "--target")
                        options.Target = value;
                    else if (name == "--address")
                        options.Address = value;
                    else if (name == "--result")
                        options.ResultPath = value;
                    else
                        return null;
                }
                if (string.IsNullOrWhiteSpace(options.DataDirectory))
                    return null;
                options.DataDirectory = Path.GetFullPath(options.DataDirectory);
                if (options.Command != "detect" && string.IsNullOrWhiteSpace(options.Target))
                    return null;
                if (options.Command == "probe" && string.IsNullOrWhiteSpace(options.Address))
                    return null;
                if (options.Command == "validate" && string.IsNullOrWhiteSpace(options.ResultPath))
                    return null;
                return options;
            }
        }
    }

    internal sealed class NetworkDocument
    {
        public string subnet { get; set; } = "";
        public string localIp { get; set; } = "";
        public string gateway { get; set; } = "";
        public string dns { get; set; } = "";
        public string adapter { get; set; } = "";
        public string @interface { get; set; } = "";
        public string linkSpeed { get; set; } = "";
    }

    internal sealed class ValidationDocument
    {
        public bool ok { get; set; }
        public string error { get; set; } = "";
        public string detail { get; set; } = "";
        public string[] targets { get; set; } = new string[0];
    }

    internal sealed class ScanDocument
    {
        public string target { get; set; } = "";
        public string mode { get; set; } = "";
        public string state { get; set; } = "";
        public string stage { get; set; } = "";
        public int count { get; set; }
        public string error { get; set; } = "";
        public string startedAt { get; set; } = "";
        public string finishedAt { get; set; } = "";
        public StoredDevice[] devices { get; set; } = new StoredDevice[0];
    }

    internal sealed class StoredDevice
    {
        public string ip { get; set; } = "";
        public string hostname { get; set; } = "";
        public string mac { get; set; } = "";
        public string vendor { get; set; } = "";
        public string type { get; set; } = "";
        public int? ttl { get; set; }
        public string httpTitle { get; set; } = "";
        public string httpServer { get; set; } = "";
        public string sshBanner { get; set; } = "";
        public string tlsSubject { get; set; } = "";
        public string snmp { get; set; } = "";
        public string netbios { get; set; } = "";
        public string ssdp { get; set; } = "";
        public string[] mdns { get; set; } = new string[0];
        public int[] ports { get; set; } = new int[0];
        public string web { get; set; } = "";
        public string confidence { get; set; } = "";
        public StoredSignal[] signals { get; set; } = new StoredSignal[0];
    }

    internal sealed class StoredSignal
    {
        public string source { get; set; } = "";
        public string detail { get; set; } = "";
        public int weight { get; set; }
    }
}
