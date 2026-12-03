<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-03 | Add cross-runtime checksum service examples. | Extensions need a concise working example for the shared native hash facade and files.read permission. | | openrouter/openai/gpt-6-luna-pro |
| 2026-12-03 | Document the native operation-progress demo. | Each runtime demonstrates per-session status visibility and both progress bars. | | openrouter/openai/gpt-6-luna-pro |
-->
# Salamatrix extension package demos

These five directories are complete, standalone extension packages. Each one
contains an `extension.json`, a runtime-specific entry point, and package-owned
SVG artwork. They are deliberately outside `plugins/automation`: Automation
provides only the legacy script bridge, while package metadata and modern
runtime selection are owned by the Salamatrix Framework and surfaced by the
native Plugin Manager.

Install a demo by copying its directory below one of the configured
Salamatrix extension roots, then refresh the extension catalog. The package is
shown as a registered extension row, its icon is taken from `icon.svg`, and its
command contributes to the Plugin menu, panel context menu, and toolbar.

All manifests use the canonical public `schema` field and canonical capability
names. The framework also accepts `schemaVersion` as a compatibility alias. All
five demos use schema 2 and exercise both native v1 roles:

| Runtime | Viewer sample and mask | `salamatrix:` provider |
| --- | --- | --- |
| Node.js | `javascript-node/sample.smxview` (`*.smxview`) | `Salamatrix.Demo.JavaScriptNode!demo-machines` |
| Python | `python/sample.smxpyview` (`*.smxpyview`) | `Salamatrix.Demo.Python!demo-machines` |
| PowerShell | `powershell/sample.smxpsview` (`*.smxpsview`) | `Salamatrix.Demo.PowerShell!demo-machines` |
| PHP | `php/sample.smxphpview` (`*.smxphpview`) | `Salamatrix.Demo.PHP!demo-machines` |
| Lua | `lua/sample.smxluaview` (`*.smxluaview`) | `Salamatrix.Demo.Lua!demo-machines` |

Restart Salamander after installing or changing a Viewer package so the native
association list can be rebuilt. Configuration > Viewers shows the package and
the optional Viewer `name`, rather than only `Salamatrix Framework (plugin)`.
Each sample handler reads UTF-8 text and displays it through the runtime-neutral
UI facade.

Change a panel to `salamatrix:` and open any provider listed above. Each flat
provider publishes SVG-icon items, a default Inspect action, a Toggle state
action backed by extension storage, and a five-second refresh interval. The
provider level contains `..`, Directory Line exposes clickable root/provider
segments, and Salamander's full-path, shortened-path, and directory-only title
modes are honored.

Each **Run** command demonstrates the native file-operation progress dialog
through its runtime's `operationProgress` facade, passing `false` for
`showStatus` because the sample reports scanning rather than transferred bytes.
The corresponding `ui.dialogs` capability is already declared by every demo
manifest; omitting the option in other extensions still defaults to `true`.

### Native checksum service

The same API is available to all five runtime facades. An extension that hashes
files through this service declares `files.read` in its manifest:

| Runtime | Example |
| --- | --- |
| Node.js | `await Salamander.checksum.hashFile(path, ['SHA256', 'SHA512'])` |
| Python | `Salamander.checksum.hash_file(path, ['SHA256', 'SHA512'])` |
| PowerShell | `$Salamander.checksum.HashFile($path, @('SHA256', 'SHA512'))` |
| PHP | `$Salamander->checksum->hashFile($path, array('SHA256', 'SHA512'))` |
| Lua | `Salamander.checksum.hash_file(path, {'SHA256', 'SHA512'})` |

All requested digests share one sequential file read. The loaded Checksum
plug-in exposes CRC32, MD5, SHA-1, SHA-256, and SHA-512; the native fallback
exposes SHA-256 and SHA-512. Check the returned `error` field before using the
uppercase hexadecimal values in `hashes`.

For many files with the same algorithm set, create one reusable hasher with
`createHasher`, call `hashFileWithSession` for each path, and release it with
`destroyHasher`. This keeps the native provider, buffers, and algorithm handles
warm instead of rebuilding them for every candidate.
