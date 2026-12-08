<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-08 | Store profile-scoped operation metadata in Salamatrix storage. | Interrupted-operation recovery must follow the active configuration and not a shared log file. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
| 2026-11-15 | Align current UAC test and consent instructions. | Make noninteractive verification and exact multi-root scope authoritative. | #731 | GPT-6 |
| 2026-11-14 | Define shared read-consent scope for sizes, Find and panel F3. | Avoid repeated elevation within an already approved operation. | #731 | GPT-6 |
| 2026-11-14 | Make UAC verification noninteractive until further notice. | Keep user-run checks separate from automatic evidence. | #731 | GPT-6 |
| 2026-11-14 | Require concrete reasons for additional UAC acceptance gates. | Prevent stronger-than-native guarantees from expanding the refactor again. | #731 | GPT-6 |
| 2026-11-14 | Define native-worker UAC refactor acceptance. | Replace absolute handle and consistency requirements with scoped privilege checks. | #731 | GPT-6 |
| 2026-11-04 | Rename the product to Open Samandarin and record the file-header rule. | Distinguish this community fork from upstream Open Salamander. | https://github.com/KRtkovo-eu-AI/salamander/issues/776 | Grok 4.7 |
| 2026-11-09 | Add UI and dialog guidelines. | Standardize reuse of existing dialogs and Open Samandarin UI components. | | nvidia/nemotron-3.5-super-vl:free |
| 2026-11-10 | Add rule to keep all third_party_*.md files synced. | Ensure translated third-party attribution files do not diverge. | | nvidia/nemotron-3.5-super-vl:free |
-->

# Codex rules for Open Samandarin path/Unicode work

These rules apply to all future agentic development in this repository.

## UAC refactor: binding scope (2026-11-14)

### Shared read consent (user requirements, 2026-11-14)

- One directory-size operation (including Ctrl+Q, Space and selected items) has at most one UAC consent for its exact selected scope and traversed subtrees; unrelated siblings are not implicitly authorized.
- One Find, including independent roots and refinement of protected results, has at most one consent for its exact requested roots or selected identities and read capability. Continue searching accessible locations while consent is pending; do not prompt for each protected subtree.
- Reuse the live approved panel read session inside its scope for navigation, refresh, sizes and internal F3; F3 must not prompt or launch another helper when that session authorizes the read.
- Reuse the actual authenticated session, not a consent flag. The application remains unelevated; read consent does not grant writes, external elevated programs or access outside the approved operation scope.
- A refusal applies to the rest of the current operation. Continue accessible work and indicate incomplete results clearly; a later independent operation may ask again.
- Denial even to an approved administrator is a genuine failure or omission, never a reason for repeated prompts or ACL/owner changes. A disconnected session is not valid and must not cause automatic prompt loops.

Until the user changes this instruction, do not use Computer Use, run Samandarin, brokers, pilots, installers or acceptance scripts interactively, trigger UAC, or request interactive confirmation. Build and run relevant existing noninteractive automated tests; skip tests requiring interaction or elevation and report them. Add a targeted regression test only for changed behavior or a concrete uncovered defect. The user performs interactive checks independently: distinguish implemented, automatically verified, user verified, user-reported defect and not yet user verified. Treat the user's report as user evidence, and after a fix explicitly mark user confirmation pending. Do not make interactive acceptance a prerequisite for completing an implementation step. Preserve other UAC security and native-behavior requirements.

The current UAC refactor follows the authoritative current-state overview in `doc/uac-implementation-plan.md` and the rules in this section. Historical design notes and test results apply only to their recorded revisions and do not override the current overview.

- Continue from the current work and preserve the return point `uac-pre-handle-refactor-20261112`. Do not reset to pre-UAC code. Use upstream as a behavior reference.
- Use actual native workers, including `DoCopyFile` and its sync/async loops. Preserve conflicts, Retry (fresh opens and tail checks), Scan Ahead identity checks, Skip/Skip All/Ignore, pause, speed limits, cancellation, progress and foreground return. A normally writable target stays on the normal token even when its source needs elevation. Do not add a general target revision check after the ordinary overwrite dialog or a transaction engine.
- Before adding a UAC-specific check or acceptance gate, identify the corresponding native-worker behavior and the concrete privilege-boundary, wrong-object, resource-lifetime or memory-safety failure the addition prevents. Prefer the smallest existing mechanism that addresses that failure. Hypothetical concurrency or crash scenarios alone do not justify stronger content-consistency, transaction or recovery guarantees than ordinary operations. Do not turn such guarantees into mandatory work without an explicit user request; retain necessary authorization and lifetime checks.
- The helper authenticates peer, protocol, actual process, approved batch scope, parents, redirections and necessary object identities. One consent covers subsequent eligible steps in that scope. Justify each additional check by a concrete privilege-boundary or wrong-object risk; do not remove checks merely because of their names.
- A failed identity probe is not a permanent ban if a fresh request can be safely checked against the still-valid scope. Never treat cancellation, disconnected sessions or uncertain handle ownership as recoverable identity probes.
- Privileged cleanup may remove only the identified object created by this operation, never an arbitrary replacement at its path. Do not require proof that nobody changed that same object's contents. On an unidentifiable object or actual cleanup failure, preserve data and use the existing error flow.
- Judge file, process and token handles by their exact required access masks. Waiting, limited process identity queries and `TOKEN_QUERY` are not inherently delegation of administrator authority. Never grant host rights to take over the elevated process or identity; narrowing a dangerous handle after receipt does not make its original transfer safe. Keep Windows launch authentication when it meets this boundary.
- Track handle ownership and failed transfers, drain cancelled async I/O before freeing buffers, and stop further work/close known handles on session loss. A helper crash does not revoke transferred handles. Test lost replies between duplication and receipt. A third escrow process is optional, not a milestone requirement. Record a bounded hard-crash leak as an unresolved risk with measured impact; reject unbounded repeatable leaks and present options before expanding the architecture.
- The first thin-helper F5 milestone is closed. CopyAttrs is implemented in the corresponding experimental thin path. Historical VM evidence applies only to the builds recorded in the plan; do not reopen that milestone without a concrete regression. Current implementation work uses noninteractive automated tests only; the user performs any manual verification and it is not a prerequisite for completing an implementation block.
- Measure comparable final Release sizes for both executables and their sum, plus private memory for both processes after removing replaced code; full measurement is not required after every fix. Continue migration based on the first milestone's results; the prototype or revised conditions alone do not complete the goal.
- No new user features/settings, persistent journals/recovery menus, installer changes or plugins beyond ZIP. Keep commits local; push only on explicit request.

## Hard command timeout
- Every command must run with escalation.
- Never allow any command or approval wait to exceed 120 seconds.
- If a command returns a session/cell, terminate it before 120 seconds.
- Never leave a command running while waiting for output.
- If escalation approval hangs, cancel the tool call; do not wait or retry.

## Python cache cleanup

- Before finishing any task, remove Python cache artifacts created during the task from the repository working tree, including `__pycache__` directories and `*.pyc`/`*.pyo` files.
- Delete only cache artifacts; do not alter, stage, restore, or remove unrelated user or parallel-agent changes while performing this cleanup.

## Windows paths and buffer sizes

- Do not introduce new `MAX_PATH`-sized buffers for file names, directory names, command lines, viewer/editor arguments, or paths.
- Use `SAL_MAX_PATH` for Open Samandarin path buffers. If a buffer may be larger than a few KB or is used in nested call paths, prefer heap-backed storage such as `CPathBuffer`, `CWidePathBuffer`, `std::string`, `std::wstring`, or `std::vector` instead of large stack arrays.
- When passing a mutable path buffer to helpers such as `SalGetFullName`, pass the real buffer capacity (usually `SAL_MAX_PATH` or `buffer.Capacity()`), never rely on the default `MAX_PATH` argument.
- Any feature that accepts or constructs a file path must be checked for:
  - long file names,
  - long directory names,
  - full Win32 long paths,
  - Unicode characters in file names,
  - Unicode characters in any directory component,
  - paths whose UTF-8 byte length is greater than `MAX_PATH` even when the UTF-16 character count is not.

## Unicode and text conversion

- Be explicit about encoding. Do not assume that `char*` path text is always ANSI/ACP.
- For paths or names that may come from panels, file listings, history, viewers, or plugins, prefer converting as UTF-8 first and fall back to ACP only when UTF-8 conversion fails.
- Preserve and use wide path data (`wchar_t`, `std::wstring`, `NameW`, `GetPathW()`) when it is already available. Do not round-trip through ACP if wide data exists.
- Use wide Win32 APIs (`CreateFileW`, `CreateProcessW`, `GetFileAttributesW`, etc.) when opening or launching paths that may contain Unicode or be longer than `MAX_PATH`.
- Add the Win32 extended-length prefix (`\\?\` or `\\?\UNC\...`) for wide paths that reach/exceed `MAX_PATH`, unless the path already has that prefix.
- Avoid truncating UTF-8 text by raw byte count. Truncation must not split a multi-byte sequence or surrogate pair, and must not introduce the replacement character `�`.
- When shortening text for display, logs, captions, menus, or error messages, trim at Unicode code point / grapheme-safe boundaries where possible. If that is not possible, prefer a well-tested helper over ad hoc `lstrcpyn`/`strncpy` on UTF-8 text.

## Legacy conversion-table encodings

- Treat `convert/centeuro/convert.cfg`, `convert/cyrillic/convert.cfg`, and `convert/westeuro/convert.cfg` as legacy-encoded data files, not as UTF-8 text. Their non-ASCII bytes must remain encoded in the Windows code page declared by `WINDOWS_CODE_PAGE_IDENTIFIER`; do not add a BOM or convert the files to UTF-8.
- When editing ASCII comments or otherwise touching these files, preserve every pre-existing non-ASCII byte. Do not let an editor, formatter, bulk rewrite, patch generator, or Git helper transparently transcode the complete file.
- In `convert/centeuro/convert.cfg`, the CP1250 menu names must retain the single-byte values `E8` for `č`, `ED` for `í`, and `C8` for `Č`. UTF-8 sequences such as `C3 A8`, `C3 AD`, or `C3 88` in those positions are a regression even if a text editor displays readable characters.
- Keep the loader behavior introduced by commit `c83187b4e4e7ddb5a4eda0ac7a1836c51ab8f910`: decode conversion-table UI names from the code page declared by the file, preserve an exact UTF-16 representation for Win32 UI APIs, and do not reinterpret already-normalized text through ACP a second time.
- Keep `.tab` files as exact 256-byte binary single-byte mapping tables. Never apply text encoding conversion, newline normalization, or a formatter to them.
- Any change touching conversion tables, their loader, Internal Viewer Convert menu construction, or staging/copy scripts must run the native conversion-table regression test. The test must read the shipped `convert.cfg` as binary and assert exact decoded names including `Kameničtí - CP1250` and `KOI-8 ČS2 - CP1250`; a synthetic string-only test is not sufficient.
- Before a manual viewer test, refresh the staged `convert` directory beside the tested `salamand.exe` and restart Salamander because conversion tables are cached for the lifetime of the process. A stale staged `convert.cfg` is not valid verification of the source change.

## Viewer/editor/file-action specifics

- Internal viewer code must support long and Unicode paths end-to-end: panel selection, history, title/caption, file open, refresh/reload, previous/next file navigation, and error reporting.
- Editor and external viewer launch code must support long and Unicode paths through argument expansion, initial-directory expansion, command-line assembly, policy checks, and process creation.
- Be careful with scratch buffers inside expansion callbacks. A caller using `SAL_MAX_PATH` is not enough if a nested helper still copies into a `MAX_PATH` buffer.
- Do not place multiple `SAL_MAX_PATH`/`2 * SAL_MAX_PATH`/`4 * SAL_MAX_PATH` arrays on the stack in the same function. Use heap-backed buffers for large temporary data to avoid stack overflows.
- If a function keeps a current directory or file path only for UI convenience (for example an Open dialog initial directory), bound the copy by the destination capacity. If the path is too long, clear the optional UI field instead of overflowing or truncating unsafely.

## Testing expectations for path-related changes

For any change touching file paths, viewers, editors, file actions, command expansion, shell integration, or process/file Win32 APIs, test or reason through at least these cases:

1. A normal ASCII path under `MAX_PATH`.
2. A Unicode file name in an ASCII directory.
3. An ASCII file name in a Unicode directory.
4. Multiple Unicode directory components.
5. A path whose UTF-8 byte length exceeds `MAX_PATH`.
6. A Win32 long path whose UTF-16 length exceeds `MAX_PATH`.
7. External viewer/editor launch with the long/Unicode path in arguments and in the initial directory.
8. Internal viewer open, refresh, previous/next file, and title/caption rendering with long/Unicode paths.

When a Windows build/test environment is unavailable, document that limitation clearly and still run static checks that look for newly introduced `MAX_PATH` path buffers, ANSI-only Win32 APIs, unsafe copies, and nested `MAX_PATH` scratch buffers.

## Credits and attributions

- Add visible attribution to authors of the third party component, to the repository used as a reference point for implementation or fixing issues in our code or for taking an inspiration, in the doc/third_party.md file (keep the existing structure).
- Preserve all authors copyright/SPDX/provenance notices in files directly derived from other sources.
- Add comments or documentation where substantial code or tooling was copied or adapted from other sources.
- When adding a third party dependency or attribution to `doc/third_party.md`, update every other `third_party_*.md` file in all languages in the same change. All `third_party.md` files must always be synced and must not diverge; components and authorship must be written to all files, not just some of them.

## Darkmode

By Darkmode we always means the situation when user has set the Configuration - Colors - Scheme as Windows Dark Mode (experimental) scheme, not the operating system being in dark mode (if we means the system settings, we mention it specifically in the task prompt). All others color schemes are in light mode.

- Darkmode win32 winapi components and controls should use the win32-darkmodelib library included our project. USE_DARKMODELIB=1
- Darkmode windows and dialogs have to use dark window title bar, IMMERSIVEMODE and other undocumented Windows API calls.
- If creating any new window, any new dialog, showing new messagebox, creating new plugin etc., always don't forget to support the darkmode!
- The horizontal and vertical scrollbars in both file panels intentionally paint their track/background as `RGB(23, 23, 23)` in darkmode. Preserve this exact panel-specific color and the `DarkPanelScrollbarProc` custom painting path when changing scrollbar hooks, theming, invalidation, Viewer code, or shared darkmode code. Never replace it with `DarkModeGetColors().background`, a system brush, or native light background. Keep a source-contract regression test for both panel scrollbar opt-ins and this exact track color.

## Setup/Installer

By the Setup/Installer for Salamander we mean the Inno Setup script in doc/runbook-setup/inno_setup_salamander_x64.iss

## Localization and translate

All texts and strings has to be localized!
## SVG icons in CMenuPopup menus

When adding SVG icons to Salamander popup menus, use the same shared toolbar/menu image-list path that the Tab button bar context menu uses:

1. Add the SVG file to both `toolbars/` and `src/res/toolbars/`, and include it in the Inno Setup script (`doc/runbook-setup/inno_setup_salamander_x64.iss`) so installed builds receive it.
2. Do not hardcode newly added menu SVG artwork in `src/svg.cpp`; keep the SVG content in the files above and let `LoadToolbarSVG()` load it from the installed `toolbars` directory.
3. Reserve a stable `IDX_TB_*` image index in `src/consts.h`. Keep `IDX_TB_FD` after all statically reserved SVG indices so dynamically appended shell icons do not overlap them.
4. Add the SVG name and image index to `GetSVGIconsMainToolbar()` in `src/toolbar4.cpp`. Extra menu-only SVGs can be appended there without adding them as toolbar buttons.
5. For every `CMenuPopup` that owns icon-bearing items, including nested submenus, call `SetImageList(HGrayToolBarImageList)` and `SetHotImageList(HHotToolBarImageList)`.
6. Insert menu items with `MENU_MASK_IMAGEINDEX` and the reserved `IDX_TB_*` value. Do not create a private image list for these SVG menu icons unless there is a strong reason.
7. If the SVG has a non-16x16 viewBox, make sure the common SVG renderer scales and centers it into the requested icon bounds before rasterization.

## Plugin SDK binary compatibility

When changing any plug-in-facing SDK interface, preserve binary compatibility with plug-ins built against older headers. In particular, never insert, remove, reorder, or change the signature of existing `virtual` methods in `*Abstract` interfaces such as `CSalamanderGeneralAbstract`, `CSalamanderGUIAbstract`, `CSalamanderConnectAbstract`, `CPluginInterfaceAbstract`, or related shared headers under `src/plugins/shared/`. New virtual methods must be appended at the end of the relevant interface and mirrored in the concrete implementation class in the same appended order. Before committing SDK/interface changes, compare the virtual method order against the latest released Samandarin tag and verify that all pre-existing methods remain an unchanged prefix of the new interface layout. This is required because older binary plug-ins call methods by vtable slot, so even source-compatible insertions can crash existing plug-ins at runtime.

## Salamatrix storage for host records

- Store host metadata that must follow the active configuration and profile in Salamatrix storage (`Salamander.storage` / `IStorageService`). This includes the record used to resume an interrupted file operation, and the same rule applies to similar recovery or history metadata.
- Do not put that metadata in a separate file, in `operation-journal.log`, or in a path chosen from `OPEN_SAMANDARIN_PROFILE_DIR` or the roaming profile directory. Salamatrix storage is loaded and saved with the active configuration, so another running instance that has a different configuration or profile does not read or replace it.
- Write the update through the storage service before the operation continues past a point that crash recovery must observe. A later ordinary configuration save is not a substitute for that update.
- The UAC broker's internal recovery files are a separate privilege-boundary mechanism. Do not move those broker journals into Salamatrix storage.

## Salamatrix runtime parity

- Treat the JavaScript, Python, PowerShell, PHP, and Lua runtime providers as one shared public capability surface. Their language syntax may be idiomatic, but supported operations, host wire methods, payload fields, defaults, return semantics, error handling, and lifecycle behavior must remain equivalent.
- Any runtime change that adds, removes, or modifies a function, option, payload, capability, or behavior must update all five runtime providers and worker facades in the same change: `src/plugins/javascriptruntime`, `src/plugins/pythonruntime`, `src/plugins/powershellruntime`, `src/plugins/phpruntime`, and `src/plugins/luaruntime`.
- Update the corresponding demos, manifests, documentation, source-contract checks, and isolated process-runtime tests together. Do not merge a runtime capability change while another runtime still exposes an older contract.

## Allocation failure handling and CodeQL

- Never silence CodeQL's "Incorrect allocation-error handling" warning by deleting an existing `NULL` check after a C++ `new`. In Open Samandarin, that check usually documents intentional non-throwing, low-memory behavior; changing it to throwing allocation can terminate an operation or the application instead of following the established failure path.
- When an allocation is followed by a `NULL`/`LOW_MEMORY` branch, or the surrounding API is explicitly exception-free, use `new (std::nothrow)` and preserve the complete existing failure behavior. For required objects, return or otherwise stop before any later dereference; for optional UI helpers, retain the guarded degraded-mode path.
- Main Salamander and many plug-ins redefine `new` in `precomp.h` for CRT debug allocation tracking. A placement form such as `new (std::nothrow)` must use the established narrow workaround: conditionally `#undef new`, define a uniquely named local restore marker, perform only the nothrow allocation, then immediately restore `#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)` and undefine the marker. Do not disable the debug macro for a wider scope.
- Before applying an automated CodeQL/Copilot suggestion about allocation handling, inspect the constructor's ownership, all later dereferences, and the caller's low-memory contract. The correct fix must satisfy both CodeQL's throwing-`new` semantics and Salamander's existing runtime behavior; a clean alert alone is not sufficient.

## File headers

Every modified file gets a new changelog row at the top. Do not delete older rows. The columns are:

- Date (`YYYY-MM-DD`)
- Summary of the change
- Reason for the change
- Link to the ticket, or an empty field when there is no ticket
- Name of the AI model that worked on the change. The Model value must be the actual AI model name and version that performed the work (for example `nvidia/nemotron-3.5-super-vl:free`), not the provider name (not `OpenAI`, `Groq`, `OpenRouter`, `Microsoft`, etc.) and not any other label.

Keep SPDX as the first lines so license tools still see it. Do not remove an existing `SPDX-FileCopyrightText` line. When the file already has one, add a second line for the year of the edit:

```
SPDX-FileCopyrightText: 2023 Open Salamander Authors
SPDX-FileCopyrightText: 2026 Open Samandarin Authors
SPDX-License-Identifier: GPL-2.0-or-later
```

Put the changelog table immediately under the SPDX block, using that file's comment syntax. In Markdown and HTML, put the table in an HTML comment so it is not rendered.

Do not invent an SPDX block in a file that does not already have one. Do not add the changelog to translation `.slt` files, because the importer requires `[EXPORTINFO]` as the first line. Do not add it to binary `.tab` tables or to the installer license texts in `doc/runbook-setup/license*.txt`, because Inno Setup shows those files verbatim. Do not edit SVG artwork only to add a header.

When a visible copyright line is updated, keep `Open Salamander Authors` and add `Open Samandarin Authors` beside it.

# Font used for C++ dialogs, windows etc.

- Don't use SegoeUI.
- Use: FONT 8, "MS Shell Dlg"

## UI and dialogs

- Always try to reuse existing Open Samandarin dialogs and components (e.g. Salamatrix UI framework) before creating custom solutions.
- If no suitable dialog or component exists, create a new one in the same style as existing ones: keep the same spacing between elements, same element sizes, same layout, and same behavior.
- For text input from the user via a dialog, use the same dialog used for rename (already used for add new pattern in configuration-file associations). Do not create a new dialog for text input.
- For file operation progress, use the native Salamander file operations dialog.
- All texts and strings in dialogs must be localized (see Localization and translate).
- When creating a new window, dialog, messagebox, or plugin, don't forget to support darkmode (see Darkmode).
- Font for C++ dialogs, windows etc. is FONT 8, "MS Shell Dlg" (do not use SegoeUI).
