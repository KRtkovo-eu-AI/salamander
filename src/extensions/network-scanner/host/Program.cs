// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-10 | Relabel computers that a quick scan called IoT and keep the SMB banner. | No port probe makes ordinary PC network cards fall through to the IoT guess. | | Grok 4.7 |
// | 2026-12-03 | Read subnets from the IPv4 address table and the TCP/IP registry. | KillerScan's net48 mask skips cards whose prefix Windows still stores. | | Grok 4.7 |
// | 2026-12-03 | List every IPv4 adapter from the engine and the address table. | A zero .NET mask hid every network card, so the panel stayed empty. | | Grok 4.7 |
// | 2026-12-03 | Keep the adapter KillerScan detected when the full list is empty. | The panel stayed on the no-IPv4 row after every mask read failed. | | Grok 4.7 |
// | 2026-12-03 | Read each adapter prefix when the IPv4 mask is empty. | A zero mask dropped every card and the panel reported no IPv4 network. | | Grok 4.7 |
// | 2026-12-03 | List every IPv4 adapter and expose the engine tools. | One detected subnet hid the other network cards, and the panel had no report. | | Grok 4.7 |
// | 2026-12-02 | Ignore spaces when naming a scan result. | A spaced range still has to map to one result file. | | Grok 4.7 |
// | 2026-12-02 | Host quick scans and single-host deep probes. | Salamatrix listings cannot wait for a whole subnet scan. | | Grok 4.7 |
using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Net;
using System.Net.NetworkInformation;
using System.Net.Sockets;
using Microsoft.Win32;
using System.Runtime.InteropServices;
using System.Text;
using System.Text.Json;
using System.Text.RegularExpressions;
using System.Threading;
using System.Threading.Tasks;
using KillerScan.Engine;
using KillerScan.Engine.SpeedTest;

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
                    return await ScanAsync(options, quick: !options.Full).ConfigureAwait(false);
                case "probe":
                    return await ProbeAsync(options).ConfigureAwait(false);
                case "ping":
                    return Ping(options);
                case "trace":
                    return Trace(options);
                case "wol":
                    return Wake(options);
                case "watch":
                    return Watch(options);
                case "vendors":
                    return await UpdateVendorsAsync(options).ConfigureAwait(false);
                case "speed":
                    return await MeasureSpeedAsync(options).ConfigureAwait(false);
                default:
                    return 4;
            }
        }

        private static int Detect(HostOptions options)
        {
            LocalNet preferred = null;
            try { preferred = LocalNetwork.Detect(); }
            catch (Exception ex)
            {
                Console.Error.WriteLine(ex.GetBaseException().Message);
            }
            var path = Path.Combine(options.DataDirectory, "networks.json");
            var adapters = DetectAdapters();
            RememberPreferredAdapter(adapters, preferred);
            if (adapters.Count == 0)
            {
                var existing = ReadJson<NetworksDocument>(path);
                if (existing != null && existing.adapters != null &&
                    existing.adapters.Length > 0)
                    return 0;
            }
            var document = new NetworksDocument();
            document.adapters = adapters.ToArray();
            WriteJson(path, document);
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
                ArchiveCompletedScan(options, path, target);
                var document = NewDocument(target, quick ? "quick" : "full");
                document.stage = "discovering";
                var devices = new Dictionary<string, StoredDevice>(StringComparer.Ordinal);
                var gate = new object();
                var lastFlush = DateTime.MinValue;
                WriteJson(path, document);
                try
                {
                    ApplyAdapterIdentity(options.DataDirectory, target);
                    try { OuiLookup.Load(); }
                    catch (Exception ex)
                    {
                        Console.Error.WriteLine(ex.GetBaseException().Message);
                    }
                    var scanOptions = LoadScanOptions(options.DataDirectory);
                    var scanner = new NetworkScanner();
                    BindScanner(scanner, options.DataDirectory, target);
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
                            Task<List<NetworkDevice>> scanTask;
                            if (quick)
                            {
                                scanTask = scanner.ScanSubnetAsync(
                                    target, cancellation.Token, scanOptions, fullScan: false);
                            }
                            else
                            {
                                scanTask = scanner.ScanSubnetAsync(
                                    target, cancellation.Token, scanOptions, fullScan: true);
                            }
                            var found = await scanTask.ConfigureAwait(false);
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
                    ApplyAdapterIdentity(options.DataDirectory, target);
                    try { OuiLookup.Load(); }
                    catch (Exception ex)
                    {
                        Console.Error.WriteLine(ex.GetBaseException().Message);
                    }
                    var scanOptions = LoadScanOptions(options.DataDirectory);
                    var scanner = new NetworkScanner();
                    using (var cancellation = new CancellationTokenSource())
                    {
                        var device = await scanner.DeepProbeHostAsync(
                            address.ToString(),
                            cancellation.Token,
                            scanOptions,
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

        // A quick scan does not probe ports, so the engine's no-ports fallback
        // labels ordinary PC network cards as IoT and a random Windows MAC as a phone.
        private static readonly Regex MacComputerName = new Regex(
            @"\bmacbook|\bimac(?:pro)?\b|\bmac[\s\-]?mini\b|\bmac[\s\-]?pro(?:\d|\b)|\bmac[\s\-]?studio\b",
            RegexOptions.IgnoreCase | RegexOptions.CultureInvariant | RegexOptions.Compiled);
        private static readonly Regex WindowsHostName = new Regex(
            @"\b(?:desktop|laptop|notebook)\b|\bwin-[a-z0-9]+\b",
            RegexOptions.IgnoreCase | RegexOptions.CultureInvariant | RegexOptions.Compiled);
        private static readonly Regex PcNicVendor = new Regex(
            @"\b(?:intel|realtek|broadcom|atheros|azurewave|rivet|ralink|dell|lenovo|asus|asustek|acer|gigabyte|framework|micro-star)\b",
            RegexOptions.IgnoreCase | RegexOptions.CultureInvariant | RegexOptions.Compiled);
        private static readonly Regex HpVendor = new Regex(
            @"\b(?:hp|hewlett-packard|hewlett packard)\b",
            RegexOptions.IgnoreCase | RegexOptions.CultureInvariant | RegexOptions.Compiled);
        private static readonly Regex WindowsMdns = new Regex(
            @"_workstation\._tcp|_smb\._tcp|_microsoft",
            RegexOptions.IgnoreCase | RegexOptions.CultureInvariant | RegexOptions.Compiled);

        private static bool IsWeakComputerFallback(StoredDevice device)
        {
            var type = string.IsNullOrWhiteSpace(device.type) ? "Unknown" : device.type;
            var signals = device.signals ?? new StoredSignal[0];
            var meaningful = 0;
            foreach (var signal in signals)
            {
                if (signal == null || string.IsNullOrWhiteSpace(signal.source))
                    continue;
                meaningful++;
                var source = signal.source.Trim();
                if (source.Equals("ttl", StringComparison.OrdinalIgnoreCase))
                    continue;
                if (source.Equals("fallback", StringComparison.OrdinalIgnoreCase))
                {
                    var detail = signal.detail ?? "";
                    if (detail.IndexOf("no-ports-with-mac", StringComparison.OrdinalIgnoreCase) >= 0 ||
                        detail.IndexOf("private-mac-few-ports", StringComparison.OrdinalIgnoreCase) >= 0)
                        continue;
                }
                return false;
            }
            if (meaningful == 0)
                return type == "IoT" || type == "Mobile";
            return true;
        }

        private static bool HasWindowsEvidence(StoredDevice device)
        {
            if (!string.IsNullOrWhiteSpace(device.netbios))
                return true;
            if (!string.IsNullOrWhiteSpace(device.smb) &&
                device.smb.IndexOf("windows", StringComparison.OrdinalIgnoreCase) >= 0)
                return true;
            if (!string.IsNullOrWhiteSpace(device.ssdp) &&
                (device.ssdp.IndexOf("windows", StringComparison.OrdinalIgnoreCase) >= 0 ||
                 device.ssdp.IndexOf("microsoft", StringComparison.OrdinalIgnoreCase) >= 0))
                return true;
            if (!string.IsNullOrWhiteSpace(device.hostname) && WindowsHostName.IsMatch(device.hostname))
                return true;
            if (device.mdns == null)
                return false;
            foreach (var name in device.mdns)
            {
                if (!string.IsNullOrWhiteSpace(name) && WindowsMdns.IsMatch(name))
                    return true;
            }
            return false;
        }

        private static bool LooksLikeMacComputer(StoredDevice device)
        {
            if (!string.IsNullOrWhiteSpace(device.hostname) && MacComputerName.IsMatch(device.hostname))
                return true;
            if (device.mdns == null)
                return false;
            foreach (var name in device.mdns)
            {
                if (!string.IsNullOrWhiteSpace(name) && MacComputerName.IsMatch(name))
                    return true;
            }
            return false;
        }

        private static bool TypeMayBeMacComputer(string type)
        {
            return type == "iPhone" || type == "iPad" || type == "Mobile" ||
                type == "IoT" || type == "Unknown" || type == "Other";
        }

        private static bool IsPcNicVendor(StoredDevice device)
        {
            var vendor = device.vendor ?? "";
            if (PcNicVendor.IsMatch(vendor))
                return true;
            return device.ttl == 128 && HpVendor.IsMatch(vendor);
        }

        private static string RefineStoredType(StoredDevice device)
        {
            var type = string.IsNullOrWhiteSpace(device.type) ? "Unknown" : device.type;
            var weak = IsWeakComputerFallback(device);
            if (LooksLikeMacComputer(device) && type != "Windows" &&
                (weak || TypeMayBeMacComputer(type)))
                return "Mac";
            if (!weak)
                return type;
            if (HasWindowsEvidence(device))
                return "Windows";
            if (IsPcNicVendor(device))
                return device.ttl == 128 ? "Windows" : "Computer";
            return type;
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
                smb = device.SmbOs ?? "",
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
            stored.type = RefineStoredType(stored);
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

        private static void BindScanner(NetworkScanner scanner, string dataDirectory, string target)
        {
            if (scanner == null || string.IsNullOrWhiteSpace(target))
                return;
            var networks = ReadJson<NetworksDocument>(Path.Combine(dataDirectory, "networks.json"));
            if (networks == null || networks.adapters == null)
                return;
            foreach (var adapter in networks.adapters)
            {
                if (adapter == null || string.IsNullOrWhiteSpace(adapter.subnet) ||
                    !string.Equals(adapter.subnet.Trim(), target.Trim(), StringComparison.OrdinalIgnoreCase))
                    continue;
                try
                {
                    ScanBinding binding = null;
                    if (!string.IsNullOrWhiteSpace(adapter.localIp))
                        binding = ScanBinding.Find(adapter.localIp);
                    if (binding == null && !string.IsNullOrWhiteSpace(adapter.name))
                        binding = ScanBinding.Find(adapter.name);
                    if (binding != null)
                        scanner.Binding = binding;
                }
                catch (Exception ex)
                {
                    Console.Error.WriteLine(ex.GetBaseException().Message);
                }
                return;
            }
        }

        private static void AddEngineBindings(List<AdapterDocument> found, HashSet<string> seen)
        {
            IReadOnlyList<ScanBinding> bindings;
            try { bindings = ScanBinding.Available(); }
            catch (Exception ex)
            {
                Console.Error.WriteLine(ex.GetBaseException().Message);
                return;
            }
            if (bindings == null)
                return;
            foreach (var binding in bindings)
            {
                try
                {
                    if (binding == null || binding.LocalAddress == null ||
                        binding.LocalAddress.AddressFamily != AddressFamily.InterNetwork)
                        continue;
                    var local = binding.LocalAddress.ToString();
                    if (local.StartsWith("127.", StringComparison.Ordinal))
                        continue;
                    var prefix = binding.PrefixLength;
                    if (prefix <= 0 || prefix > 32)
                        continue;
                    var subnet = string.IsNullOrWhiteSpace(binding.Network)
                        ? NetworkAddress(binding.LocalAddress, prefix) + "/" +
                          prefix.ToString(CultureInfo.InvariantCulture)
                        : binding.Network;
                    var gateway = "";
                    try { gateway = binding.Gateway() ?? ""; }
                    catch (Exception) { }
                    var description = "";
                    var speed = "";
                    var wireless = false;
                    var kind = "Ethernet";
                    try
                    {
                        var iface = NetworkInterface.GetAllNetworkInterfaces().FirstOrDefault(item =>
                            string.Equals(item.Name, binding.InterfaceName, StringComparison.OrdinalIgnoreCase));
                        if (iface != null)
                        {
                            description = iface.Description ?? "";
                            wireless = iface.NetworkInterfaceType == NetworkInterfaceType.Wireless80211;
                            kind = wireless ? "Wi-Fi" :
                                iface.NetworkInterfaceType == NetworkInterfaceType.Ethernet ? "Ethernet" :
                                iface.NetworkInterfaceType.ToString();
                            speed = FormatLinkSpeed(SafeSpeed(iface));
                        }
                    }
                    catch (Exception) { }
                    RememberAdapter(found, seen, new AdapterDocument
                    {
                        subnet = subnet,
                        localIp = local,
                        gateway = gateway,
                        dns = "",
                        adapter = description,
                        name = binding.InterfaceName ?? "",
                        @interface = kind,
                        linkSpeed = speed,
                        wireless = wireless
                    });
                }
                catch (Exception) { }
            }
        }

        private sealed class ConfiguredIpv4
        {
            public string LocalIp = "";
            public string Mask = "";
            public string Gateway = "";
            public string Dns = "";
            public string Name = "";
        }

        // KillerScan.Engine on net48 reads UnicastIPAddressInformation.IPv4Mask and skips a
        // prefix of zero. GetIpAddrTable is the IPv4 table Windows routes with, and the TCP/IP
        // registry stores the configured address when that mask is 0.0.0.0.
        [DllImport("iphlpapi.dll", SetLastError = true)]
        private static extern int GetIpAddrTable(IntPtr table, ref int size, bool order);

        private static void RememberAdapter(
            List<AdapterDocument> found, HashSet<string> seen, AdapterDocument adapter)
        {
            if (found == null || seen == null || adapter == null ||
                string.IsNullOrWhiteSpace(adapter.subnet) ||
                string.IsNullOrWhiteSpace(adapter.localIp))
                return;
            var identity = adapter.subnet + "|" + adapter.localIp;
            if (!seen.Add(identity))
            {
                foreach (var item in found)
                {
                    if (item == null ||
                        !string.Equals(item.subnet, adapter.subnet, StringComparison.OrdinalIgnoreCase) ||
                        !string.Equals(item.localIp, adapter.localIp, StringComparison.OrdinalIgnoreCase))
                        continue;
                    if (string.IsNullOrEmpty(item.gateway))
                        item.gateway = adapter.gateway ?? "";
                    if (string.IsNullOrEmpty(item.dns))
                        item.dns = adapter.dns ?? "";
                    if (string.IsNullOrEmpty(item.name))
                        item.name = adapter.name ?? "";
                    if (string.IsNullOrEmpty(item.adapter))
                        item.adapter = adapter.adapter ?? "";
                    if (string.IsNullOrEmpty(item.@interface))
                        item.@interface = adapter.@interface ?? "";
                    if (string.IsNullOrEmpty(item.linkSpeed))
                        item.linkSpeed = adapter.linkSpeed ?? "";
                    if (!item.wireless)
                        item.wireless = adapter.wireless;
                    return;
                }
                return;
            }
            found.Add(adapter);
        }

        private static bool IsLocalIpv4(string text)
        {
            IPAddress address;
            if (string.IsNullOrWhiteSpace(text) ||
                text.StartsWith("127.", StringComparison.Ordinal) ||
                !IPAddress.TryParse(text.Trim(), out address) ||
                address.AddressFamily != AddressFamily.InterNetwork ||
                address.Equals(IPAddress.Any))
                return false;
            return true;
        }

        private static string[] RegistryStrings(RegistryKey key, string name)
        {
            if (key == null || string.IsNullOrEmpty(name))
                return new string[0];
            var value = key.GetValue(name);
            var many = value as string[];
            if (many != null)
                return many;
            var one = value as string;
            if (!string.IsNullOrWhiteSpace(one))
                return new[] { one };
            return new string[0];
        }

        private static string FirstRegistryIpv4(string[] values)
        {
            if (values == null)
                return "";
            foreach (var value in values)
            {
                var text = (value ?? "").Trim();
                if (IsLocalIpv4(text))
                    return text;
            }
            return "";
        }

        private static int PrefixFromMask(string mask)
        {
            IPAddress address;
            if (string.IsNullOrWhiteSpace(mask) ||
                !IPAddress.TryParse(mask.Trim(), out address) ||
                address.AddressFamily != AddressFamily.InterNetwork)
                return 0;
            var prefix = PrefixLength(address);
            return prefix > 0 && prefix <= 32 ? prefix : 0;
        }

        private static List<ConfiguredIpv4> ReadConfiguredAdapters()
        {
            var found = new List<ConfiguredIpv4>();
            try
            {
                var names = new Dictionary<string, string>(StringComparer.OrdinalIgnoreCase);
                using (var network = Registry.LocalMachine.OpenSubKey(
                    @"SYSTEM\CurrentControlSet\Control\Network\{4D36E972-E325-11CE-BFC1-08002BE10318}"))
                {
                    if (network != null)
                    {
                        foreach (var guid in network.GetSubKeyNames())
                        {
                            using (var connection = network.OpenSubKey(guid + "\\Connection"))
                            {
                                var name = connection == null ? null : connection.GetValue("Name") as string;
                                if (!string.IsNullOrWhiteSpace(name))
                                    names[guid] = name.Trim();
                            }
                        }
                    }
                }
                using (var interfaces = Registry.LocalMachine.OpenSubKey(
                    @"SYSTEM\CurrentControlSet\Services\Tcpip\Parameters\Interfaces"))
                {
                    if (interfaces == null)
                        return found;
                    foreach (var guid in interfaces.GetSubKeyNames())
                    {
                        using (var key = interfaces.OpenSubKey(guid))
                        {
                            if (key == null)
                                continue;
                            var connection = "";
                            names.TryGetValue(guid, out connection);
                            var gateway = FirstRegistryIpv4(RegistryStrings(key, "DefaultGateway"));
                            if (gateway.Length == 0)
                                gateway = FirstRegistryIpv4(RegistryStrings(key, "DhcpDefaultGateway"));
                            var dns = FirstRegistryIpv4(SplitDns(RegistryStrings(key, "NameServer")));
                            if (dns.Length == 0)
                                dns = FirstRegistryIpv4(SplitDns(RegistryStrings(key, "DhcpNameServer")));
                            AddConfiguredPairs(found, RegistryStrings(key, "IPAddress"),
                                RegistryStrings(key, "SubnetMask"), gateway, dns, connection ?? "");
                            AddConfiguredPairs(found, RegistryStrings(key, "DhcpIPAddress"),
                                RegistryStrings(key, "DhcpSubnetMask"), gateway, dns, connection ?? "");
                        }
                    }
                }
            }
            catch (Exception ex)
            {
                Console.Error.WriteLine(ex.GetBaseException().Message);
            }
            return found;
        }

        private static string[] SplitDns(string[] values)
        {
            if (values == null || values.Length == 0)
                return new string[0];
            var parts = new List<string>();
            foreach (var value in values)
            {
                if (string.IsNullOrWhiteSpace(value))
                    continue;
                foreach (var part in value.Split(new[] { ' ', ',', ';' }, StringSplitOptions.RemoveEmptyEntries))
                    parts.Add(part);
            }
            return parts.ToArray();
        }

        private static void AddConfiguredPairs(
            List<ConfiguredIpv4> found, string[] addresses, string[] masks,
            string gateway, string dns, string name)
        {
            if (found == null || addresses == null)
                return;
            for (var index = 0; index < addresses.Length; ++index)
            {
                var local = (addresses[index] ?? "").Trim();
                if (!IsLocalIpv4(local))
                    continue;
                var mask = masks != null && index < masks.Length ? (masks[index] ?? "").Trim() : "";
                found.Add(new ConfiguredIpv4
                {
                    LocalIp = local,
                    Mask = mask,
                    Gateway = gateway ?? "",
                    Dns = dns ?? "",
                    Name = name ?? ""
                });
            }
        }

        private static void AddSystemAdapters(List<AdapterDocument> found, HashSet<string> seen)
        {
            var configured = ReadConfiguredAdapters();
            var byAddress = new Dictionary<string, ConfiguredIpv4>(StringComparer.OrdinalIgnoreCase);
            foreach (var item in configured)
            {
                if (item != null && !byAddress.ContainsKey(item.LocalIp))
                    byAddress[item.LocalIp] = item;
            }
            AddIpAddressTable(found, seen, byAddress);
            foreach (var item in configured)
            {
                var prefix = PrefixFromMask(item == null ? "" : item.Mask);
                if (item == null || prefix <= 0)
                    continue;
                var address = IPAddress.Parse(item.LocalIp);
                var wireless = LooksWireless(item.Name);
                RememberAdapter(found, seen, new AdapterDocument
                {
                    subnet = NetworkAddress(address, prefix) + "/" +
                        prefix.ToString(CultureInfo.InvariantCulture),
                    localIp = item.LocalIp,
                    gateway = item.Gateway ?? "",
                    dns = item.Dns ?? "",
                    adapter = "",
                    name = item.Name ?? "",
                    @interface = wireless ? "Wi-Fi" : "Ethernet",
                    linkSpeed = "",
                    wireless = wireless
                });
            }
        }

        private static bool LooksWireless(string name)
        {
            if (string.IsNullOrEmpty(name))
                return false;
            return name.IndexOf("Wi-Fi", StringComparison.OrdinalIgnoreCase) >= 0 ||
                name.IndexOf("Wireless", StringComparison.OrdinalIgnoreCase) >= 0 ||
                name.IndexOf("WLAN", StringComparison.OrdinalIgnoreCase) >= 0;
        }

        private static void AddIpAddressTable(
            List<AdapterDocument> found, HashSet<string> seen,
            Dictionary<string, ConfiguredIpv4> configured)
        {
            // MIB_IPADDRROW is 24 bytes: five DWORDs and two USHORTs. dwAddr and dwMask are
            // network-order, so the first octet is the lowest byte. wType is at offset 22.
            var interfaces = IndexInterfaces();
            var size = 15000;
            var buffer = Marshal.AllocHGlobal(size);
            try
            {
                var error = 122;
                for (var attempt = 0; attempt < 3 && error == 122; ++attempt)
                {
                    if (attempt > 0)
                    {
                        Marshal.FreeHGlobal(buffer);
                        buffer = IntPtr.Zero;
                        if (size <= 4 || size > 65536)
                            return;
                        buffer = Marshal.AllocHGlobal(size);
                    }
                    error = GetIpAddrTable(buffer, ref size, false);
                }
                if (error != 0)
                    return;
                var count = Marshal.ReadInt32(buffer);
                var capacity = (size - 4) / 24;
                if (count > capacity)
                    count = capacity;
                if (count < 0)
                    count = 0;
                for (var index = 0; index < count && index < 256; ++index)
                {
                    var offset = 4 + index * 24;
                    var address = unchecked((uint)Marshal.ReadInt32(buffer, offset));
                    var interfaceIndex = Marshal.ReadInt32(buffer, offset + 4);
                    var maskValue = unchecked((uint)Marshal.ReadInt32(buffer, offset + 8));
                    var flags = (ushort)Marshal.ReadInt16(buffer, offset + 22);
                    if ((flags & 0x40) != 0)
                        continue;
                    var local = FormatIpv4(address);
                    if (!IsLocalIpv4(local))
                        continue;
                    var prefix = PrefixLength(new IPAddress(new byte[]
                    {
                        (byte)(maskValue & 0xFF),
                        (byte)((maskValue >> 8) & 0xFF),
                        (byte)((maskValue >> 16) & 0xFF),
                        (byte)((maskValue >> 24) & 0xFF)
                    }));
                    if (prefix <= 0 || prefix > 32)
                        continue;
                    ConfiguredIpv4 stored = null;
                    if (configured != null)
                        configured.TryGetValue(local, out stored);
                    NetworkInterface iface = null;
                    if (interfaces != null)
                        interfaces.TryGetValue(interfaceIndex, out iface);
                    var wireless = iface != null &&
                        iface.NetworkInterfaceType == NetworkInterfaceType.Wireless80211;
                    if (!wireless)
                        wireless = LooksWireless(stored == null ? "" : stored.Name) ||
                            (iface != null && LooksWireless(iface.Name));
                    var kind = wireless ? "Wi-Fi" :
                        iface != null && iface.NetworkInterfaceType == NetworkInterfaceType.Ethernet ? "Ethernet" :
                        iface != null ? iface.NetworkInterfaceType.ToString() : "Adapter";
                    var gateway = iface == null ? "" : InterfaceGateway(iface);
                    if (gateway.Length == 0 && stored != null)
                        gateway = stored.Gateway ?? "";
                    var dns = "";
                    if (iface != null)
                    {
                        try { dns = FirstIpv4(iface.GetIPProperties().DnsAddresses); }
                        catch (Exception) { }
                    }
                    if (dns.Length == 0 && stored != null)
                        dns = stored.Dns ?? "";
                    RememberAdapter(found, seen, new AdapterDocument
                    {
                        subnet = NetworkAddress(new IPAddress(new byte[]
                        {
                            (byte)(address & 0xFF),
                            (byte)((address >> 8) & 0xFF),
                            (byte)((address >> 16) & 0xFF),
                            (byte)((address >> 24) & 0xFF)
                        }), prefix) + "/" + prefix.ToString(CultureInfo.InvariantCulture),
                        localIp = local,
                        gateway = gateway,
                        dns = dns,
                        adapter = iface == null ? "" : iface.Description ?? "",
                        name = iface != null && !string.IsNullOrEmpty(iface.Name)
                            ? iface.Name
                            : stored == null ? "" : stored.Name ?? "",
                        @interface = kind,
                        linkSpeed = iface == null ? "" : FormatLinkSpeed(SafeSpeed(iface)),
                        wireless = wireless
                    });
                }
            }
            catch (Exception ex)
            {
                Console.Error.WriteLine(ex.GetBaseException().Message);
            }
            finally
            {
                Marshal.FreeHGlobal(buffer);
            }
        }

        private static string FormatIpv4(uint value)
        {
            return string.Format(
                CultureInfo.InvariantCulture, "{0}.{1}.{2}.{3}",
                value & 0xFF, (value >> 8) & 0xFF, (value >> 16) & 0xFF, (value >> 24) & 0xFF);
        }

        private static Dictionary<int, NetworkInterface> IndexInterfaces()
        {
            var map = new Dictionary<int, NetworkInterface>();
            try
            {
                foreach (var iface in NetworkInterface.GetAllNetworkInterfaces())
                {
                    try
                    {
                        var ipv4 = iface.GetIPProperties().GetIPv4Properties();
                        if (ipv4 != null && !map.ContainsKey(ipv4.Index))
                            map[ipv4.Index] = iface;
                    }
                    catch (Exception) { }
                }
            }
            catch (Exception) { }
            return map;
        }

        private static string InterfaceGateway(NetworkInterface iface)
        {
            try
            {
                if (iface == null)
                    return "";
                foreach (var gate in iface.GetIPProperties().GatewayAddresses)
                {
                    if (gate == null || gate.Address == null ||
                        gate.Address.AddressFamily != AddressFamily.InterNetwork)
                        continue;
                    var text = gate.Address.ToString();
                    if (text != "0.0.0.0")
                        return text;
                }
            }
            catch (Exception) { }
            return "";
        }

        [DllImport("iphlpapi.dll", SetLastError = true)]
        private static extern int GetAdaptersAddresses(
            uint family, uint flags, IntPtr reserved, IntPtr addresses, ref uint size);

        private static void AddAddressTable(List<AdapterDocument> found, HashSet<string> seen)
        {
            // AF_INET, include the on-link prefix and gateway, skip unused address lists.
            const uint flags = 0x0010 | 0x0080 | 0x0002 | 0x0004;
            uint size = 16384;
            for (var attempt = 0; attempt < 3; ++attempt)
            {
                var buffer = Marshal.AllocHGlobal((int)size);
                try
                {
                    var written = size;
                    var error = GetAdaptersAddresses(2, flags, IntPtr.Zero, buffer, ref written);
                    if (error == 111)
                    {
                        size = written;
                        continue;
                    }
                    if (error != 0)
                        return;
                    var cursor = buffer;
                    for (var hop = 0; cursor != IntPtr.Zero && hop < 128; ++hop)
                    {
                        try { ReadAddressAdapter(cursor, found, seen); }
                        catch (Exception) { }
                        cursor = Marshal.ReadIntPtr(cursor, 8);
                    }
                    return;
                }
                catch (Exception ex)
                {
                    Console.Error.WriteLine(ex.GetBaseException().Message);
                    return;
                }
                finally
                {
                    Marshal.FreeHGlobal(buffer);
                }
            }
        }

        private static void ReadAddressAdapter(
            IntPtr adapter, List<AdapterDocument> found, HashSet<string> seen)
        {
            var adapterLength = Marshal.ReadInt32(adapter);
            var pointer = IntPtr.Size;
            var ifTypeOffset = pointer == 8 ? 100 : 64;
            if (adapterLength < ifTypeOffset + 4)
                return;
            var ifType = Marshal.ReadInt32(adapter, ifTypeOffset);
            // Software loopback and tunnels are not local networks.
            if (ifType == 24 || ifType == 131)
                return;
            var description = ReadWide(adapter, pointer == 8 ? 64 : 36, adapterLength);
            var friendly = ReadWide(adapter, pointer == 8 ? 72 : 40, adapterLength);
            var speedOffset = pointer == 8 ? 184 : 144;
            long speed = 0;
            if (adapterLength >= speedOffset + 8)
                speed = Marshal.ReadInt64(adapter, speedOffset);
            var gateway = "";
            var gatewayOffset = pointer == 8 ? 208 : 164;
            if (adapterLength > gatewayOffset)
                gateway = FirstSocketIpv4(Marshal.ReadIntPtr(adapter, gatewayOffset));
            var dns = "";
            var dnsOffset = pointer == 8 ? 48 : 28;
            if (adapterLength > dnsOffset)
                dns = FirstSocketIpv4(Marshal.ReadIntPtr(adapter, dnsOffset));
            var wireless = ifType == 71;
            var kind = wireless ? "Wi-Fi" : ifType == 6 ? "Ethernet" : "Adapter";
            var unicastOffset = pointer == 8 ? 24 : 16;
            if (adapterLength <= unicastOffset)
                return;
            var unicast = Marshal.ReadIntPtr(adapter, unicastOffset);
            for (var hop = 0; unicast != IntPtr.Zero && hop < 32; ++hop)
            {
                var next = Marshal.ReadIntPtr(unicast, 8);
                try
                {
                    var local = ReadIpv4(IntPtr.Add(unicast, 8 + pointer));
                    if (!string.IsNullOrEmpty(local) && !local.StartsWith("127.", StringComparison.Ordinal))
                    {
                        var length = Marshal.ReadInt32(unicast);
                        var prefixOffset = 8 + pointer + (pointer == 8 ? 16 : 8) + 24;
                        var prefix = length > prefixOffset ? Marshal.ReadByte(unicast, prefixOffset) : 0;
                        if (prefix > 0 && prefix <= 32)
                        {
                            var address = IPAddress.Parse(local);
                            var subnet = NetworkAddress(address, prefix) + "/" +
                                prefix.ToString(CultureInfo.InvariantCulture);
                            var identity = subnet + "|" + local;
                            AdapterDocument existing = null;
                            if (!seen.Add(identity))
                            {
                                foreach (var item in found)
                                {
                                    if (item != null &&
                                        string.Equals(item.subnet, subnet, StringComparison.OrdinalIgnoreCase) &&
                                        string.Equals(item.localIp, local, StringComparison.OrdinalIgnoreCase))
                                    {
                                        existing = item;
                                        break;
                                    }
                                }
                            }
                            if (existing == null && !found.Exists(item =>
                                    item != null &&
                                    string.Equals(item.subnet, subnet, StringComparison.OrdinalIgnoreCase) &&
                                    string.Equals(item.localIp, local, StringComparison.OrdinalIgnoreCase)))
                            {
                                found.Add(new AdapterDocument
                                {
                                    subnet = subnet,
                                    localIp = local,
                                    gateway = gateway,
                                    dns = dns,
                                    adapter = description,
                                    name = friendly,
                                    @interface = kind,
                                    linkSpeed = FormatLinkSpeed(speed),
                                    wireless = wireless
                                });
                            }
                            else if (existing != null)
                            {
                                if (string.IsNullOrEmpty(existing.gateway))
                                    existing.gateway = gateway;
                                if (string.IsNullOrEmpty(existing.dns))
                                    existing.dns = dns;
                                if (string.IsNullOrEmpty(existing.name))
                                    existing.name = friendly;
                                if (string.IsNullOrEmpty(existing.adapter))
                                    existing.adapter = description;
                                if (string.IsNullOrEmpty(existing.linkSpeed))
                                    existing.linkSpeed = FormatLinkSpeed(speed);
                            }
                        }
                    }
                }
                catch (Exception) { }
                unicast = next;
            }
        }

        private static string FirstSocketIpv4(IntPtr node)
        {
            for (var hop = 0; node != IntPtr.Zero && hop < 16; ++hop)
            {
                var next = Marshal.ReadIntPtr(node, 8);
                try
                {
                    var address = ReadIpv4(IntPtr.Add(node, 8 + IntPtr.Size));
                    if (!string.IsNullOrEmpty(address) && address != "0.0.0.0")
                        return address;
                }
                catch (Exception) { }
                node = next;
            }
            return "";
        }

        private static string ReadIpv4(IntPtr socketAddress)
        {
            if (socketAddress == IntPtr.Zero)
                return "";
            var sock = Marshal.ReadIntPtr(socketAddress);
            if (sock == IntPtr.Zero || Marshal.ReadInt16(sock) != 2)
                return "";
            var value = unchecked((uint)Marshal.ReadInt32(sock, 4));
            return string.Format(
                CultureInfo.InvariantCulture, "{0}.{1}.{2}.{3}",
                value & 0xFF, (value >> 8) & 0xFF, (value >> 16) & 0xFF, (value >> 24) & 0xFF);
        }

        private static string ReadWide(IntPtr adapter, int offset, int adapterLength)
        {
            if (adapterLength <= offset)
                return "";
            var pointer = Marshal.ReadIntPtr(adapter, offset);
            return pointer == IntPtr.Zero ? "" : Marshal.PtrToStringUni(pointer) ?? "";
        }

        private static List<AdapterDocument> DetectAdapters()
        {
            var found = new List<AdapterDocument>();
            var seen = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
            // The address table and the TCP/IP registry see a mask that .NET reports as zero.
            // ScanBinding.Available is still the engine's own list of every up adapter.
            AddSystemAdapters(found, seen);
            AddEngineBindings(found, seen);
            AddAddressTable(found, seen);
            NetworkInterface[] adapters = new NetworkInterface[0];
            try { adapters = NetworkInterface.GetAllNetworkInterfaces(); }
            catch (Exception) { adapters = new NetworkInterface[0]; }
            foreach (var iface in adapters)
            {
                try
                {
                    if (iface.OperationalStatus != OperationalStatus.Up &&
                        iface.OperationalStatus != OperationalStatus.Unknown)
                        continue;
                    if (iface.NetworkInterfaceType == NetworkInterfaceType.Loopback ||
                        iface.NetworkInterfaceType == NetworkInterfaceType.Tunnel)
                        continue;
                    var properties = iface.GetIPProperties();
                    var gateway = FirstIpv4(properties.GatewayAddresses.Select(item => item.Address));
                    var dns = FirstIpv4(properties.DnsAddresses);
                    foreach (var unicast in properties.UnicastAddresses)
                    {
                        if (unicast.Address == null ||
                            unicast.Address.AddressFamily != AddressFamily.InterNetwork)
                            continue;
                        var prefix = AddressPrefix(unicast);
                        if (prefix <= 0 || prefix > 32)
                            continue;
                        var subnet = NetworkAddress(unicast.Address, prefix) + "/" +
                            prefix.ToString(CultureInfo.InvariantCulture);
                        var local = unicast.Address.ToString();
                        var wireless = iface.NetworkInterfaceType == NetworkInterfaceType.Wireless80211;
                        RememberAdapter(found, seen, new AdapterDocument
                        {
                            subnet = subnet,
                            localIp = local,
                            gateway = gateway,
                            dns = dns,
                            adapter = iface.Description ?? "",
                            name = iface.Name ?? "",
                            @interface = wireless ? "Wi-Fi" :
                                iface.NetworkInterfaceType == NetworkInterfaceType.Ethernet ? "Ethernet" :
                                iface.NetworkInterfaceType.ToString(),
                            linkSpeed = FormatLinkSpeed(SafeSpeed(iface)),
                            wireless = wireless
                        });
                    }
                }
                catch (Exception) { }
            }
            return found
                .OrderByDescending(item => !string.IsNullOrEmpty(item.gateway))
                .ThenBy(item => item.subnet, StringComparer.OrdinalIgnoreCase)
                .ThenBy(item => item.localIp, StringComparer.OrdinalIgnoreCase)
                .ToList();
        }

        private static string FirstIpv4(IEnumerable<IPAddress> addresses)
        {
            if (addresses == null)
                return "";
            foreach (var address in addresses)
            {
                if (address != null && address.AddressFamily == AddressFamily.InterNetwork)
                    return address.ToString();
            }
            return "";
        }

        private static void RememberPreferredAdapter(List<AdapterDocument> adapters, LocalNet preferred)
        {
            if (adapters == null || preferred == null ||
                string.IsNullOrWhiteSpace(preferred.Subnet))
                return;
            foreach (var adapter in adapters)
            {
                if (adapter != null &&
                    string.Equals(adapter.subnet, preferred.Subnet, StringComparison.OrdinalIgnoreCase) &&
                    string.Equals(adapter.localIp, preferred.LocalIp, StringComparison.OrdinalIgnoreCase))
                    return;
            }
            adapters.Insert(0, new AdapterDocument
            {
                subnet = preferred.Subnet ?? "",
                localIp = preferred.LocalIp ?? "",
                gateway = preferred.Gateway ?? "",
                dns = preferred.Dns ?? "",
                adapter = preferred.AdapterName ?? "",
                name = preferred.AdapterName ?? "",
                @interface = preferred.InterfaceLabel ?? "",
                linkSpeed = preferred.LinkSpeedText ?? "",
                wireless = preferred.Wireless
            });
        }

        private static int AddressPrefix(UnicastIPAddressInformation unicast)
        {
            if (unicast == null)
                return 0;
            try
            {
                var mask = unicast.IPv4Mask;
                if (mask != null)
                {
                    var prefix = PrefixLength(mask);
                    if (prefix > 0 && prefix <= 32)
                        return prefix;
                }
            }
            catch (Exception) { }
            try
            {
                var prefix = unicast.PrefixLength;
                if (prefix > 0 && prefix <= 32)
                    return prefix;
            }
            catch (Exception) { }
            return 0;
        }

        private static int PrefixLength(IPAddress mask)
        {
            // Count every set bit, the same way KillerScan.Engine reads a net48 mask.
            var bytes = mask.GetAddressBytes();
            var prefix = 0;
            foreach (var value in bytes)
            {
                var bits = value;
                while (bits != 0)
                {
                    prefix += bits & 1;
                    bits >>= 1;
                }
            }
            return prefix;
        }

        private static string NetworkAddress(IPAddress address, int prefix)
        {
            var ip = address.GetAddressBytes();
            if (ip.Length != 4 || prefix <= 0)
                return address.ToString();
            var network = new byte[4];
            var remaining = prefix;
            for (var index = 0; index < 4; ++index)
            {
                var bits = remaining > 8 ? 8 : remaining;
                if (bits < 0)
                    bits = 0;
                remaining -= bits;
                var maskByte = bits == 0 ? (byte)0 : (byte)(0xFF << (8 - bits));
                network[index] = (byte)(ip[index] & maskByte);
            }
            return new IPAddress(network).ToString();
        }

        private static long SafeSpeed(NetworkInterface iface)
        {
            try { return iface.Speed; }
            catch (NetworkInformationException) { return 0; }
        }

        private static string FormatLinkSpeed(long bitsPerSecond)
        {
            if (bitsPerSecond <= 0)
                return "";
            if (bitsPerSecond >= 1000000000)
                return (bitsPerSecond / 1000000000d).ToString("0.##", CultureInfo.InvariantCulture) + " Gbps";
            return (bitsPerSecond / 1000000d).ToString("0.##", CultureInfo.InvariantCulture) + " Mbps";
        }

        private static void ApplyAdapterIdentity(string dataDirectory, string target)
        {
            try { LocalNetwork.Detect(); }
            catch (Exception) { }
            var networks = ReadJson<NetworksDocument>(Path.Combine(dataDirectory, "networks.json"));
            if (networks == null || networks.adapters == null)
                return;
            foreach (var adapter in networks.adapters)
            {
                if (adapter == null || string.IsNullOrWhiteSpace(adapter.subnet))
                    continue;
                if (!string.Equals(adapter.subnet.Trim(), target.Trim(), StringComparison.OrdinalIgnoreCase))
                    continue;
                NetworkScanner.GatewayIp = adapter.gateway ?? "";
                NetworkScanner.DnsIp = adapter.dns ?? "";
                return;
            }
        }

        private static readonly string[] ScanFeatures = new[]
        {
            "neighbor-cache", "arp", "icmp", "tcp-liveness", "dns", "mdns", "ssdp",
            "ports", "http", "tls", "ssh", "snmp", "netbios"
        };

        private static ScanOptions LoadScanOptions(string dataDirectory)
        {
            var options = new ScanOptions();
            var document = ReadJson<OptionsDocument>(Path.Combine(dataDirectory, "scan-options.json"));
            if (document == null || document.disabled == null)
                return options;
            var known = new HashSet<string>(ScanFeatures, StringComparer.OrdinalIgnoreCase);
            var disabled = document.disabled
                .Where(name => !string.IsNullOrWhiteSpace(name) && known.Contains(name.Trim()))
                .Select(name => name.Trim().ToLowerInvariant())
                .Distinct()
                .ToArray();
            if (disabled.Length == 0)
                return options;
            return options.Without(string.Join(",", disabled));
        }

        private static void ArchiveCompletedScan(HostOptions options, string path, string target)
        {
            var existing = ReadJson<ScanDocument>(path);
            if (existing == null || existing.state != "completed")
                return;
            string key;
            if (!TryTargetKey(target, out key))
                return;
            var stamp = string.IsNullOrWhiteSpace(existing.finishedAt) ? Timestamp() : existing.finishedAt;
            foreach (var character in Path.GetInvalidFileNameChars())
                stamp = stamp.Replace(character, '-');
            stamp = stamp.Replace(':', '-');
            var directory = Path.Combine(options.DataDirectory, "history", key);
            Directory.CreateDirectory(directory);
            var destination = Path.Combine(directory, stamp + ".json");
            if (!File.Exists(destination))
                WriteJson(destination, existing);
            var stale = new DirectoryInfo(directory).GetFiles("*.json")
                .OrderByDescending(file => file.LastWriteTimeUtc)
                .Skip(20);
            foreach (var file in stale)
            {
                try { file.Delete(); }
                catch (IOException) { }
            }
        }

        private static int Ping(HostOptions options)
        {
            IPAddress address;
            if (!TryIpv4(options.Address, out address))
                return 2;
            var document = new ToolDocument { address = address.ToString(), state = "running" };
            var path = ToolPath(options, "ping-" + address);
            WriteJson(path, document);
            var replies = 0;
            long total = 0;
            try
            {
                using (var ping = new Ping())
                {
                    var buffer = new byte[32];
                    for (var attempt = 0; attempt < 4; ++attempt)
                    {
                        var reply = ping.Send(address, 1000, buffer);
                        if (reply != null && reply.Status == IPStatus.Success)
                        {
                            replies++;
                            total += reply.RoundtripTime;
                        }
                    }
                }
                document.state = "completed";
                document.ok = replies > 0;
                document.count = replies;
                document.latency = replies > 0 ? (double)total / replies : (double?)null;
                document.summary = replies.ToString(CultureInfo.InvariantCulture);
                WriteJson(path, document);
                return replies > 0 ? 0 : 1;
            }
            catch (Exception ex)
            {
                document.state = "failed";
                document.error = ex.GetBaseException().Message;
                WriteJson(path, document);
                return 1;
            }
        }

        private static int Trace(HostOptions options)
        {
            IPAddress address;
            if (!TryIpv4(options.Address, out address))
                return 2;
            var document = new ToolDocument { address = address.ToString(), state = "running" };
            var path = ToolPath(options, "trace-" + address);
            var hops = new List<StoredHop>();
            try
            {
                using (var ping = new Ping())
                {
                    var buffer = new byte[32];
                    for (var ttl = 1; ttl <= 20; ++ttl)
                    {
                        var reply = ping.Send(address, 1000, buffer, new PingOptions(ttl, true));
                        var hop = new StoredHop { ttl = ttl, status = "timeout" };
                        if (reply != null)
                        {
                            hop.status = reply.Status.ToString();
                            hop.roundtrip = reply.RoundtripTime;
                            if (reply.Address != null)
                                hop.address = reply.Address.ToString();
                        }
                        hops.Add(hop);
                        if (reply != null && reply.Status == IPStatus.Success)
                            break;
                    }
                }
                document.state = "completed";
                document.hops = hops.ToArray();
                document.ok = hops.Any(hop => hop.status == "Success");
                WriteJson(path, document);
                return document.ok ? 0 : 1;
            }
            catch (Exception ex)
            {
                document.state = "failed";
                document.error = ex.GetBaseException().Message;
                document.hops = hops.ToArray();
                WriteJson(path, document);
                return 1;
            }
        }

        private static int Wake(HostOptions options)
        {
            byte[] mac;
            if (!TryMac(options.Address, out mac))
                return 2;
            var packet = new byte[6 + 16 * 6];
            for (var index = 0; index < 6; ++index)
                packet[index] = 0xff;
            for (var copy = 0; copy < 16; ++copy)
                Buffer.BlockCopy(mac, 0, packet, 6 + copy * 6, 6);
            using (var client = new UdpClient())
            {
                client.EnableBroadcast = true;
                client.Send(packet, packet.Length, new IPEndPoint(IPAddress.Broadcast, 9));
                client.Send(packet, packet.Length, new IPEndPoint(IPAddress.Broadcast, 7));
            }
            var document = new ToolDocument
            {
                state = "completed",
                ok = true,
                address = BitConverter.ToString(mac),
                summary = "sent"
            };
            WriteJson(ToolPath(options, "wol-" + BitConverter.ToString(mac).Replace("-", "")), document);
            return 0;
        }

        private static int Watch(HostOptions options)
        {
            var addresses = new List<IPAddress>();
            foreach (var part in (options.Addresses ?? "").Split(','))
            {
                IPAddress address;
                if (!TryIpv4(part, out address))
                    continue;
                if (addresses.Any(item => item.Equals(address)))
                    continue;
                addresses.Add(address);
                if (addresses.Count == 16)
                    break;
            }
            if (addresses.Count == 0)
                return 2;
            var stop = Path.Combine(options.DataDirectory, "watch.stop");
            FileStream watchLock;
            if (!TryLock(Path.Combine(options.DataDirectory, "watch.lock"), out watchLock))
                return 3;
            using (watchLock)
            {
                try { if (File.Exists(stop)) File.Delete(stop); }
                catch (IOException) { }
                var path = Path.Combine(options.DataDirectory, "keepalive.json");
                var deadline = DateTime.UtcNow.AddMinutes(10);
                while (DateTime.UtcNow < deadline && !File.Exists(stop))
                {
                    var hosts = new List<WatchedHost>();
                    using (var ping = new Ping())
                    {
                        foreach (var address in addresses)
                        {
                            if (File.Exists(stop))
                                break;
                            var watched = new WatchedHost { ip = address.ToString() };
                            try
                            {
                                var reply = ping.Send(address, 800, new byte[16]);
                                watched.online = reply != null && reply.Status == IPStatus.Success;
                                watched.roundtrip = reply == null ? 0 : reply.RoundtripTime;
                            }
                            catch (PingException) { }
                            hosts.Add(watched);
                        }
                    }
                    WriteJson(path, new ToolDocument
                    {
                        state = "running",
                        hosts = hosts.ToArray(),
                        count = hosts.Count
                    });
                    if (File.Exists(stop) || DateTime.UtcNow >= deadline)
                        break;
                    Thread.Sleep(5000);
                }
                var finalDocument = ReadJson<ToolDocument>(path) ?? new ToolDocument();
                finalDocument.state = "completed";
                WriteJson(path, finalDocument);
                try { if (File.Exists(stop)) File.Delete(stop); }
                catch (IOException) { }
            }
            return 0;
        }

        private static async Task<int> UpdateVendorsAsync(HostOptions options)
        {
            var path = Path.Combine(options.DataDirectory, "vendors.json");
            WriteJson(path, new ToolDocument { state = "running" });
            try
            {
                var update = await VendorDbUpdater.UpdateAsync().ConfigureAwait(false);
                var status = update.status;
                WriteJson(path, new ToolDocument
                {
                    state = "completed",
                    ok = update.ok,
                    count = update.count,
                    key = status.Key ?? "",
                    detail = status.Detail ?? ""
                });
                return update.ok ? 0 : 1;
            }
            catch (Exception ex)
            {
                WriteJson(path, new ToolDocument
                {
                    state = "failed",
                    error = ex.GetBaseException().Message
                });
                return 1;
            }
        }

        private static async Task<int> MeasureSpeedAsync(HostOptions options)
        {
            var path = Path.Combine(options.DataDirectory, "speed.json");
            FileStream speedLock;
            if (!TryLock(path + ".lock", out speedLock))
                return 3;
            using (speedLock)
            {
                var document = new ToolDocument { state = "running", phase = "starting" };
                WriteJson(path, document);
                var last = DateTime.MinValue;
                var progress = new Progress<SpeedTestProgress>(sample =>
                {
                    var now = DateTime.UtcNow;
                    if ((now - last).TotalMilliseconds < 700 && !sample.IsPhaseComplete)
                        return;
                    last = now;
                    document.phase = sample.Phase.ToString();
                    document.latency = sample.LatencyMs;
                    if (sample.Phase == SpeedTestPhase.Upload ||
                        sample.Phase == SpeedTestPhase.UploadWarmup)
                        document.upload = sample.Mbps;
                    else if (sample.Mbps.HasValue)
                        document.download = sample.Mbps;
                    try { WriteJson(path, document); }
                    catch (IOException) { }
                });
                try
                {
                    var engine = new SpeedTestEngine();
                    var result = await engine.RunAsync(
                        new SpeedTestOptions(), progress, CancellationToken.None).ConfigureAwait(false);
                    document.state = "completed";
                    document.ok = true;
                    document.phase = "Completed";
                    document.download = result.Download == null ? (double?)null : result.Download.Mbps;
                    document.upload = result.Upload == null ? (double?)null : result.Upload.Mbps;
                    document.latency = result.IdleLatencyMs;
                    document.jitter = result.JitterMs;
                    WriteJson(path, document);
                    return 0;
                }
                catch (Exception ex)
                {
                    document.state = "failed";
                    document.error = ex.GetBaseException().Message;
                    WriteJson(path, document);
                    return 1;
                }
            }
        }

        private static string ToolPath(HostOptions options, string name)
        {
            var directory = Path.Combine(options.DataDirectory, "tools");
            Directory.CreateDirectory(directory);
            return Path.Combine(directory, name + ".json");
        }

        private static bool TryIpv4(string text, out IPAddress address)
        {
            address = null;
            if (string.IsNullOrWhiteSpace(text))
                return false;
            if (!IPAddress.TryParse(text.Trim(), out address) ||
                address.AddressFamily != AddressFamily.InterNetwork)
            {
                address = null;
                return false;
            }
            address = IPAddress.Parse(address.ToString());
            return true;
        }

        private static bool TryMac(string text, out byte[] mac)
        {
            mac = null;
            if (string.IsNullOrWhiteSpace(text))
                return false;
            var hex = new string(text.Where(Uri.IsHexDigit).ToArray());
            if (hex.Length != 12)
                return false;
            mac = new byte[6];
            for (var index = 0; index < 6; ++index)
                mac[index] = byte.Parse(hex.Substring(index * 2, 2), NumberStyles.HexNumber, CultureInfo.InvariantCulture);
            return true;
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
            public string Addresses;
            public string ResultPath;
            public bool Full;

            public static HostOptions Parse(string[] args)
            {
                if (args == null || args.Length == 0)
                    return null;
                var options = new HostOptions { Command = args[0] };
                if (options.Command != "detect" && options.Command != "validate" &&
                    options.Command != "scan" && options.Command != "probe" &&
                    options.Command != "ping" && options.Command != "trace" &&
                    options.Command != "wol" && options.Command != "watch" &&
                    options.Command != "vendors" && options.Command != "speed")
                    return null;
                for (var index = 1; index < args.Length; ++index)
                {
                    var name = args[index];
                    if (name == "--quick")
                        continue;
                    if (name == "--full")
                    {
                        options.Full = true;
                        continue;
                    }
                    if (index + 1 >= args.Length)
                        return null;
                    var value = args[++index];
                    if (name == "--data")
                        options.DataDirectory = value;
                    else if (name == "--target")
                        options.Target = value;
                    else if (name == "--address")
                        options.Address = value;
                    else if (name == "--addresses")
                        options.Addresses = value;
                    else if (name == "--result")
                        options.ResultPath = value;
                    else
                        return null;
                }
                if (string.IsNullOrWhiteSpace(options.DataDirectory))
                    return null;
                options.DataDirectory = Path.GetFullPath(options.DataDirectory);
                var needsTarget = options.Command == "validate" || options.Command == "scan" ||
                    options.Command == "probe";
                if (needsTarget && string.IsNullOrWhiteSpace(options.Target))
                    return null;
                var needsAddress = options.Command == "probe" || options.Command == "ping" ||
                    options.Command == "trace" || options.Command == "wol";
                if (needsAddress && string.IsNullOrWhiteSpace(options.Address))
                    return null;
                if (options.Command == "watch" && string.IsNullOrWhiteSpace(options.Addresses))
                    return null;
                if (options.Command == "validate" && string.IsNullOrWhiteSpace(options.ResultPath))
                    return null;
                return options;
            }
        }
    }

    internal sealed class NetworksDocument
    {
        public AdapterDocument[] adapters { get; set; } = new AdapterDocument[0];
    }

    internal sealed class AdapterDocument
    {
        public string subnet { get; set; } = "";
        public string localIp { get; set; } = "";
        public string gateway { get; set; } = "";
        public string dns { get; set; } = "";
        public string adapter { get; set; } = "";
        public string name { get; set; } = "";
        public string @interface { get; set; } = "";
        public string linkSpeed { get; set; } = "";
        public bool wireless { get; set; }
    }

    internal sealed class OptionsDocument
    {
        public string[] disabled { get; set; } = new string[0];
    }

    internal sealed class ToolDocument
    {
        public string state { get; set; } = "";
        public string address { get; set; } = "";
        public string error { get; set; } = "";
        public string summary { get; set; } = "";
        public bool ok { get; set; }
        public int count { get; set; }
        public string key { get; set; } = "";
        public string detail { get; set; } = "";
        public double? download { get; set; }
        public double? upload { get; set; }
        public double? latency { get; set; }
        public double? jitter { get; set; }
        public string phase { get; set; } = "";
        public StoredHop[] hops { get; set; } = new StoredHop[0];
        public WatchedHost[] hosts { get; set; } = new WatchedHost[0];
    }

    internal sealed class StoredHop
    {
        public int ttl { get; set; }
        public string address { get; set; } = "";
        public string status { get; set; } = "";
        public long roundtrip { get; set; }
    }

    internal sealed class WatchedHost
    {
        public string ip { get; set; } = "";
        public bool online { get; set; }
        public long roundtrip { get; set; }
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
        public string smb { get; set; } = "";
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
