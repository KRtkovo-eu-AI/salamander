// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-11 | Select standalone file roots before native F5 copying. | Use the same approved batch for selected files and directories. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
// | 2026-12-10 | Reconcile native copy with the 0.18 branch. | Keep scoped worker I/O and allow an exact independent directory create after local denial. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
// | 2026-12-10 | Skip the denied local create once a folder copy is approved. | Each file was paying for an access check the broker was going to repeat. | | Grok 4.7 |
// | 2026-12-10 | Prefix the selection-merge target with the worker helper. | The panel-only prefix helper is not visible in this file. | | Grok 4.7 |
// | 2026-12-10 | Open one merge consent for a multi-folder copy. | Each selected folder was starting its own UAC dialog. | | Grok 4.7 |
// | 2026-12-10 | Create protected directories outside a single tree session. | A folder or a mixed selection never reached the broker and stopped with access denied. | | Grok 4.7 |
// | 2026-12-10 | Ask the broker again when a folder copy has no open tree consent. | A missing tree session was reporting access denied for every file and never showing UAC. | | Grok 4.7 |
// | 2026-12-10 | Use the worker path prefix for the planned tree destination. | The panel-only prefix helper is not visible in this file. | | Grok 4.7 |
// | 2026-12-10 | Open one tree consent before creating a protected folder. | Copying a whole folder must ask once and must not use a missing session. | | Grok 4.7 |
// | 2026-12-10 | Complete selected tree moves through the native copy worker. | Retire the verified ordinary source only after native copying succeeds. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
// | 2026-12-10 | Reuse the approved move batch after a denied native rename. | Keep Retry and Skip without launching an unrelated or overwrite request. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
// | 2026-12-10 | Route native root work through the selected batch member. | Keep each directory creation and its descendants in the matching approved scope. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
// | 2026-12-10 | Reuse scoped target-parent identities for tree copies. | Continue a confirmed copy when a created directory denies host access. | | GPT-6 |
// | 2026-12-08 | Match the progress-dialog start declaration. | Callers can pass the optional completion pointer and thread handle. | | Grok 4.7 |
// | 2026-12-05 | Throttle external progress while the worker runs. | WorkerNotSuspended is signaled during normal operation, so waiting on it spun and flooded the progress dialog. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Keep the host responsive while external progress is paused. | The extension host waited synchronously on the native dialog and stopped pumping main-window messages. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Show external progress with unknown totals as indeterminate. | Directory listing and other unmeasured phases must look active instead of reporting 0 percent. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Set external progress status visibility per session. | Scans can hide transfer-only text without changing other callers. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Hold the copy worker while an extension reports progress. | The existing dialog shows the file name, both bars, pause, and minimize. | | Grok 4.7 |
// | 2026-12-02 | Name shared UAC operations by their current role. | Avoid historical pilot terminology without changing behavior. | | GPT-6 |
// | 2026-12-02 | Clarify the scoped F5 overwrite comment. | Describe the active path without a historical pilot label. | | GPT-6 |
// | 2026-12-02 | Record a copy before its first file is transferred. | Killing the process during the operation leaves a record that the next start can resume. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-02 | Clone same-volume ReFS copies and journal each file. | Keep the ordinary copy loop as fallback and record an interrupted move before its source is removed. | https://github.com/KRtkovo-eu-AI/salamander/issues/860 https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-11-15 | Clarify protected worker fallback and dispatch. | Explain scoped retries and native operation handling. | #731 | GPT-6 |
// | 2026-11-15 | Explain UAC paths in the native worker. | Document approval, handle ownership, and error boundaries. | #731 | GPT-6 |
// | 2026-11-14 | Preserve native CopyAttrs handling on scoped file handles. | Reuse the F5 worker for attribute-aware copies. | #731 | GPT-6 |
// | 2026-11-14 | Preserve the requested archive attribute on scoped completion. | Match native CopyAttrs semantics before enabling the option. | #731 | GPT-6 |
// | 2026-11-14 | Observe broker loss while paused during F5 completion. | Preserve uncertain targets even when cancellation coincides with disconnection. | #731 | GPT-6 |
// | 2026-11-14 | Recheck thin-session liveness while finishing an F5 item. | Stop metadata updates after a detected broker loss. | #731 | GPT-6 |
// | 2026-11-14 | Preserve scoped partial targets after terminal session loss. | Do not truncate broker-owned data when cleanup can no longer be verified. | #731 | GPT-6 |
// | 2026-11-14 | Inject one overwrite denial in the unelevated laboratory build. | Exercise real scoped F5 overwrite without changing fixture ACLs. | #731 | GPT-6 |
// | 2026-11-14 | Distinguish session loss from uncertain privileged cleanup. | Keep ordinary target cleanup and error reporting native. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Observe thin-session loss while waiting for async I/O. | Cancel and drain issued operations before returning to the worker. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Check remaining async pause paths for thin-session loss. | Preserve issued I/O until its native cancel drain completes. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Observe thin session loss at native synchronous pause points. | Stop an approved copy without changing ordinary pause behavior. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Check the thin session during an async pause wait. | Drain pending I/O if the broker exits before resume. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Preserve native handling of locally created targets. | Elevated source access must not restrict ordinary target Retry or cleanup. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Check the thin job between native copy operations. | Stop after detected broker loss and drain issued async I/O. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Probe inaccessible Scan Ahead targets through the approved job. | Reach the native conflict path without treating access denial as a replacement. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Recheck Scan Ahead evidence after UAC consent. | Preserve native deferred overwrite decisions without a general revision check. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Route plain protected F5 overwrites through the native worker. | Use scoped file handles while retaining native conflict and transfer handling. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Track write-only reopened target handles. | Preserve target identity and cleanup ownership for native overwrite checks. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Read protected overwrite attributes through the approved session. | Preserve the native hidden and system overwrite confirmations. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Track broker-opened overwrite handles in the native copy worker. | Apply existing cancellation and cleanup ownership to the new target open. | #731 | gpt-6.1-terra |
// | 2026-11-14 | Recheck transient identity failures on native Retry. | Preserve approved identities without treating an unavailable probe as a permanent substitution. | #731 | GPT-6 |
// | 2026-11-14 | Preserve native overwrite for an unprivileged target. | Keep protected-source copies on the original worker without elevating target mutations. | #731 | GPT-6 |
// | 2026-11-13 | Preserve target identity loss across Retry. | Prevent later opens from clearing the cleanup guard. | #731 | gpt-6.1-terra |
// | 2026-11-13 | Reject unobservable cancellation after handle delivery. | Close received handles when the worker cannot check cancellation. | #731 | GPT-6 |
// | 2026-11-13 | Retain displayed batch consent after proven prelaunch failure. | Avoid repeating approval on the next matching native F5 item. | #731 | GPT-6 |
// | 2026-11-13 | Give experimental F5 item custody of the planned job. | Preserve scope and lifetime across native worker I/O. | #731 | GPT-6 |
// | 2026-11-13 | Preserve consent after proven pre-probe failure. | Allow native retry without reviving a started broker scope. | #731 | GPT-6 |
// | 2026-11-13 | Propagate transfer prompt allocation failures. | Keep refusal and native operation errors distinct. | #731 | GPT-6 |
// | 2026-11-13 | Handle thin-copy prompt allocation failure. | Preserve earlier sessions and return the actual low-memory error. | #731 | GPT-6 |
// | 2026-11-13 | Reuse the exact scoped target after a verified preallocation reset. | Preserve native incremental copying without deleting an uncertain pathname. | #731 | GPT-6 |
// | 2026-11-13 | Wait for native resume before thin F5 elevation. | Honor pause and cancellation before prompts and broker requests. | #731 | GPT-6 |
// | 2026-11-13 | Preserve ordinary Retry before any elevated scope. | Track lost source continuity without imposing UAC identity rules on local copying. | #731 | GPT-6 |
// | 2026-11-13 | Respect prior skip and cancellation before scoped opens. | Preserve native batch decisions without suppressing Retry or conflict probes. | #731 | GPT-6 |
// | 2026-11-13 | Preserve native plain-copy attribute failure behavior. | Do not fail a completed scoped copy when ordinary attribute setting is ignored. | #731 | GPT-6 |
// | 2026-11-13 | Release the broker's retained target after completed F5. | Preserve the native worker's per-item handle lifetime. | #731 | GPT-6 |
// | 2026-11-13 | Track issued asynchronous copy I/O before observing cancellation. | Drain pending reads and writes before releasing their buffers and file handles. | #731 | GPT-6 |
// | 2026-11-13 | Inject a write fault only after completed test I/O. | Exercise Retry after partial native transfer without changing production behavior. | #731 | GPT-6 |
// | 2026-11-13 | Preserve uncertain thin-copy targets and report unknown completion. | Avoid unsafe cleanup and duplicate dialogs. | #731 | GPT-6 |
// | 2026-11-13 | Distinguish experimental thin copy consent. | Avoid claiming support for alternate streams. | #731 | GPT-6 |
// | 2026-11-12 | Observe test-only native read fault and Retry. | Distinguish injected failure from a worker-accepted Retry without changing production flow. | #731 | GPT-6 |
// | 2026-11-12 | Keep target Retry on its recorded identity. | Do not assume a missing broker target was recreated. | #731 | GPT-6 |
// | 2026-11-12 | Defer target cleanup when cancelling a source open. | Let the copy worker close its live output before verified discard. | #731 | GPT-6 |
// | 2026-11-12 | Keep experimental scoped-copy cleanup identity-bound. | Preserve targets when close or cleanup cannot be verified. | #731 | GPT-6 |
// | 2026-11-12 | Record test-only denied and broker-open events. | Prove each side of the real worker experiment without changing its error flow. | #731 | GPT-6 |
// | 2026-11-12 | Observe test-only overlapped I/O completion. | Distinguish issued, completed and drained worker states without changing the production path. | #731 | GPT-6 |
// | 2026-11-12 | Inject target denial before native creation in test builds. | Keep the real worker fixture free of premature files and leaked handles. | #731 | GPT-6 |
// | 2026-11-12 | Add isolated native copy acceptance instrumentation. | Exercise the original worker, both I/O loops and Retry without affecting production builds. | #731 | GPT-6 |
// | 2026-11-12 | Make parallel conflict preflight allocation-safe. | Preserve the destination and release coordinator resources on failure. | #731 | GPT-6 (Codex) |
// | 2026-11-12 | Allocate the parallel copy buffer before opening the target. | Preserve an existing target and its links when buffer allocation fails. | #731 | GPT-6 (Codex) |
// | 2026-11-12 | Probe an unreadable existing singleton F5 target before its conflict dialog. | Offer a scoped UAC choice only after a concrete access denial. | #731 | GPT-6 (Codex) |
// | 2026-11-12 | Route eligible singleton F5 overwrite through a scoped probe. | Keep this UAC slice reviewable and fail closed. | #731 | GPT-6 (Codex) |
// | 2026-11-11 | Retry one denied F5 overwrite through a reviewed probe. | Preserve scoped consent and the native conflict dialog. | #731 | GPT-6 (Codex) |
// | 2026-11-11 | Apply conflict choices atomically against their captured snapshot. | Reject stale modal results and keep Apply All scoped to the current conflict. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Permit a verified late F6 retry after an ordinary Overwrite Older copy. | Preserve the native local deletion and ignored-time decisions. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Route ignored-stream F5 overwrites through typed UAC. | Keep the approved conflict and copy only the default stream. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Verify the singleton special-file timestamp request. | Reject attribute edits and preserve existing compression, sparsity and encryption. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Show a listed target revision in native overwrite confirmation. | Offer a verified retry when opening the target for metadata is denied. | #731 | GPT-6.1 Terra |
// | 2026-11-11 | Route native overwrites and protected read-only moves through one transaction. | Keep conflict decisions and prevent separate elevated target deletion. | | GPT-6.1 Sol |
// | 2026-11-11 | Route native large-file transfers through shared eligibility. | Offer UAC without applying snapshot limits to streamed file copies. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Pass explicit retry to the leaf consent dialog. | Allow the user to reconsider a previous refusal from the usual error dialog. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Use prepared delete identities for all direct selection types. | Keep a failed identity preparation in the error flow and allow only exact verified retry. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Remove a permanent-delete directory by its owned wide name. | Keep Unicode and long paths through the normal attempt and elevated retry. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Create the missing approved tree root through the worker. | Keep collisions in the normal error flow and do not merge a newly appeared root. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Honor a declined tree copy in the transfer worker. | Return to the normal error flow without a second consent prompt. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Reuse the broker opened during F5 source analysis. | Keep exact listed identities, one consent and session cleanup through the worker. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Start scoped F5 merge on the first denied child. | Capture the confirmed root identity and retain normal merge and overwrite choices. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Retry denied tree entries within one broker job. | Create a verified root and preserve ordinary file progress and conflict handling. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Route deferred directory moves through the transfer broker. | Create the protected target before the atomic rename. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Offer UAC for denied whole-directory moves on the same volume. | Reuse the verified transfer dialog and keep conflict handling in the worker. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Execute deferred target file jobs through the scoped broker. | Use the same destination identity and consent for single-file and sequential batch requests. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Use the listed source only on the matching transfer operation. | Preserve the ordinary worker for other rows and keep F5 overwrite confirmation. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Retry Branch View deletion only after an actual access denial. | Preserve ordinary deletion and sharing-error recovery. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Report an unverified Branch View row through the delete error flow. | Allow Skip or Cancel while keeping that file untouched. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Use the exact prepared Branch View file during permanent deletion. | Keep the existing local check, consent and skip handling in the worker. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Run verified panel transfers in the existing worker path. | Preserve job consent, progress and cancellation while refusing an occupied destination. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Integrate clipboard lease cleanup with UAC worker teardown. | Release staged sources in the existing out-of-line destructor. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Keep staged clipboard sources alive for async disk copies. | Worker operations need their temp source after clipboard replacement. | https://github.com/KRtkovo-eu-AI/salamander/issues/741 | GPT-6 |
// | 2026-11-10 | Distinguish transfer retries caused by the destination. | Preserve separate consent for a protected source and F6 completion. | #731 | GPT-6 (Codex) |
// | 2026-11-10 | Reuse shielded Yes only for the exact selected delete. | Ask for protected descendants during the operation and stop before child changes on cancellation. | #731 | GPT-6.1 Sol |
// | 2026-11-10 | Forward the metadata shield on the first verified access denial. | Preserve local execution and ordinary retry behavior. | #731 | GPT-6.1 Sol (Codex) |
// | 2026-11-10 | Execute protected panel metadata through the existing verified worker flow. | Preserve exact choices, confirmation, cancellation and error handling. | #731 | GPT-6.1 Sol (Codex) |
// | 2026-11-10 | Keep EFS diagnostics and upstream lock recovery in the copy worker | Integrate UAC with current upstream behavior. | #731 | Codex |
// | 2026-11-09 | Signal Scan Ahead on terminal worker failure. | Stop the scanner when a protected transfer is cancelled. | | Codex |
// | 2026-11-09 | Reopen the native overwrite dialog for a broker collision. | Require a fresh decision for a file that appeared during elevated F5. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Calculate native transfer progress without overflowing. | Keep the exact bar value for large F6 operations and batch totals. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Mark active elevated transfers in the progress caption. | Keep ordinary transfers on the existing icon. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Show tree and EFS import progress. | Reuse the native transfer bars with an explicit broker total. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Show broker byte counts in the existing progress dialog. | Count completed work only after the terminal result. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Pin the exact copied files before local F6 source retirement. | Detect a substituted source or destination before trying either local or elevated deletion. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Release a closed transfer session immediately. | Avoid keeping dead scope paths during long-running batches. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Route combined compression and permissions to protected F5. | Keep both existing copy options active in the worker retry. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Use item eligibility for protected transfer in the worker. | Keep mixed selections serial on denied direct items and preserve recursive behavior. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Admit named streams to verified F5 overwrite. | Allow the broker to preserve eligible source streams before publication. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Allow verified overwrite when F5 cannot open the source. | Keep the ordinary conflict decision and retry tied to the prepared target. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Bind protected Scan Ahead overwrites to the scanned revision. | Requeue changed targets before the protected retry and leave reviewed overwrites to the serial worker. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Complete Scan Ahead transfer admission and cancellation. | Keep protected retries serial, separate from scanned conflicts, and admit compressed streams to guarded F6. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Keep F6 source retirement retries on the verified path. | Never retry a denied protected delete by name after copying. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Allow large F6 completions after ordinary copying. | Apply the same F6 byte limit before capturing the copy identity. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Allow cross-volume F6 to retain known named streams. | Keep the normal attribute option and same-volume retry within their existing scopes. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Keep preflight-denied F6 requests cross-volume only. | Bind the deferred source read to a verified move between distinct volumes. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Retry exact compressed F6 with the scoped broker. | Honor the existing Copy attributes option before retiring the source. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Offer brokered cross-volume F6 for sparse files. | Limit the new route to a guarded copy that preserves sparse ranges. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Capture the handles used by an ordinary F6 copy. | Complete denied source deletion only for that exact copy. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Route denied cross-volume F6 to the broker. | Avoid removing the source twice after a confirmed move. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Preserve and verify EFS alternate data streams. | Keep the source stream inventory consistent through encrypted export and publication. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Cancel active protected transfers. | Keep the progress dialog responsive and wait for the actual broker outcome. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Preserve worker error choices for leaf mutations. | Return cancelled elevation to the ordinary retry and skip dialog. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Resume the ordinary transfer error flow after known UAC outcomes. | Preserve skipped items, progress and confirmed overwrite revisions. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Allow protected EFS in the serial transfer batch. | Keep one authorization per compatible scope. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Route eligible encrypted F5 failures to the broker. | Preserve ciphertext and release the normal copy handle before elevation. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Process approved leaves in the existing worker sequence. | Preserve progress and stop the batch on a canceled or unconfirmed elevated operation. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Offer the verified F5 replacement after ordinary access is denied. | Capture the conflict before consent and exclude locally modified targets. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Explain denied protected EFS copies. | Keep ordinary EFS success and existing retry choices available. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Route the explicit F5 security option to the broker. | Keep security copy independent of move and other copy options. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Offer the verified delete path for one eligible junction. | Use the classified request for permanent deletion only. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Route one permanent directory symbolic-link delete to the verified worker. | Keep the recycling policy and unsupported object types on their established paths. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Use the verified delete flow for one file symbolic link. | Keep recycling and directory links on their existing paths. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Allow F5 to preserve supported compressed-file attributes through UAC. | Use a distinct request only with the copy attributes option. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Admit sparse files to the default F5 broker path. | Retain existing eligibility for move and explicit ADS omission. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Admit one-file F5 with planned named streams. | Keep the planned ADS bytes in the copy progress total. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Select the typed main-stream-only copy request. | Keep default copy and move strict about named streams. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Allow a basic attribute update for a selected directory. | Preserve the item type and the existing single-item limits. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Route directory timestamps through the basic metadata worker. | Use the broker only for a single nonrecursive time-only request. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Execute consented tree transfers on the worker thread. | Keep the dialog available for cancellation until the broker replies. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Dispatch the protected tree copy after queue admission. | Count one completion only when the broker confirms publication. | | GPT-6.1 Sol (Codex) |
// | 2026-11-07 | Run eligible permanent deletion with the verified file executor. | Preserve the original file identity across ordinary attempts and elevated consent. | | GPT-6.1 Sol (Codex) |
// | 2026-11-07 | Run one-file basic metadata changes through the verified executor. | Offer elevation only after an ordinary access denial and retain worker accounting. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Offer one verified broker copy after ordinary access is denied. | Keep the existing worker lease and only count an acknowledged copy. | | GPT-6.1 Sol (Codex) |
// | 2026-11-08 | Offer a verified same-volume move after access denial. | Complete the existing F6 item only after an authenticated result. | | GPT-6.1 Sol (Codex) |
// | 2026-11-09 | Send typed file-lock recovery dialog data. | Remove the unsafe narrow-to-wide pointer cast reported by CodeQL. | https://github.com/KRtkovo-eu-AI/salamander/pull/842 | GPT-6 (Codex) |
// | 2026-11-09 | Offer lock-process recovery after delete and overwrite failures. | Make the issue #836 workflow available in core file operations. | https://github.com/KRtkovo-eu-AI/salamander/issues/836 | GPT-6 (Codex) |

#include "precomp.h"

#include "cfgdlg.h"
#include "worker.h"
#include "opjournal.h"
#include "refsclone.h"
#include "workerpath.h"
#include "filelock.h"
#include "operationrecycle.h"

#include <list>
#include "common/widepath.h"
#include "uacbroker/uacoperations.h"

#include <Aclapi.h>
#include <Ntsecapi.h>
#include <algorithm>
#include <deque>
#include <exception>
#include <new>
#include <utility>
#include <vector>

// these functions have no header, we must load them dynamically
NTQUERYINFORMATIONFILE DynNtQueryInformationFile = NULL;
NTFSCONTROLFILE DynNtFsControlFile = NULL;

COperationsQueue OperationsQueue; // queue of disk operations

static BOOL IsLockRecoveryError(DWORD error)
{
    return error == ERROR_SHARING_VIOLATION || error == ERROR_LOCK_VIOLATION || error == ERROR_ACCESS_DENIED;
}

// if defined, various debug messages are written to TRACE
//#define WORKER_COPY_DEBUG_MSG

// comment out when we no longer want to monitor all the messages from the asynchronous copy algorithm
//#define ASYNC_COPY_DEBUG_MSG

//
// ****************************************************************************
// CTransferSpeedMeter
//

CTransferSpeedMeter::CTransferSpeedMeter()
{
    Clear();
}

void CTransferSpeedMeter::Clear()
{
    ActIndexInTrBytes = 0;
    ActIndexInTrBytesTimeLim = 0;
    CountOfTrBytesItems = 0;
    ActIndexInLastPackets = 0;
    CountOfLastPackets = 0;
    ResetSpeed = TRUE;
    MaxPacketSize = 0;
}

void CTransferSpeedMeter::GetSpeed(CQuadWord* speed)
{
    CALL_STACK_MESSAGE1("CTransferSpeedMeter::GetSpeed()");

    DWORD time = GetTickCount();

    if (CountOfLastPackets >= 2)
    { // test whether this is a low speed (calculated from LastPacketsSize and LastPacketsTime)
        int firstPacket = ((TRSPMETER_NUMOFSTOREDPACKETS + 1) + ActIndexInLastPackets - CountOfLastPackets) % (TRSPMETER_NUMOFSTOREDPACKETS + 1);
        int lastPacket = ((TRSPMETER_NUMOFSTOREDPACKETS + 1) + ActIndexInLastPackets - 1) % (TRSPMETER_NUMOFSTOREDPACKETS + 1);
        DWORD lastPacketTime = LastPacketsTime[lastPacket];
        DWORD totalTime = lastPacketTime - LastPacketsTime[firstPacket]; // time between receiving the first and last packet
        if (totalTime >= ((DWORD)(CountOfLastPackets - 1) * TRSPMETER_STPCKTSMININTERVAL) / TRSPMETER_NUMOFSTOREDPACKETS)
        {                                     // this is a low speed (up to TRSPMETER_NUMOFSTOREDPACKETS packets per TRSPMETER_STPCKTSMININTERVAL ms)
            if (time - lastPacketTime > 2000) // two-second "protection" period for the last computed slow speed
            {                                 // check whether the speed has dropped by more than double compared to the speed of the last packet; if so, display
                                              // zero speed (so that when a slow transfer stops we do not keep showing the last recorded speed value)
                int preLastPacket = ((TRSPMETER_NUMOFSTOREDPACKETS + 1) + ActIndexInLastPackets - 2) % (TRSPMETER_NUMOFSTOREDPACKETS + 1);
                if ((UINT64)2 * MaxPacketSize * (lastPacketTime - LastPacketsTime[preLastPacket]) < (UINT64)LastPacketsSize[lastPacket] * (time - lastPacketTime))
                {
                    speed->SetUI64(0);
                    ResetSpeed = TRUE;
                    return; // speed dropped at least two times, better show zero
                }
            }
            if (totalTime > TRSPMETER_ACTSPEEDSTEP * TRSPMETER_ACTSPEEDNUMOFSTEPS)
            { // compute the speed only from data closest to TRSPMETER_ACTSPEEDSTEP * TRSPMETER_ACTSPEEDNUMOFSTEPS
                // (if packets arrive slowly, the queue may contain packets from the last five minutes - but here we
                // compute the "instant" speed, not the average over the last five minutes)
                int i = firstPacket;
                while (1)
                {
                    if (++i >= TRSPMETER_NUMOFSTOREDPACKETS + 1)
                        i = 0;
                    if (i == lastPacket || lastPacketTime - LastPacketsTime[i] < TRSPMETER_ACTSPEEDSTEP * TRSPMETER_ACTSPEEDNUMOFSTEPS)
                        break;
                    firstPacket = i;
                }
                totalTime = lastPacketTime - LastPacketsTime[firstPacket];
            }
            UINT64 totalSize = 0; // sum of all packet sizes except the first one (from whitch we use only the time)
            do
            {
                if (++firstPacket >= TRSPMETER_NUMOFSTOREDPACKETS + 1)
                    firstPacket = 0;
                totalSize += LastPacketsSize[firstPacket];
            } while (firstPacket != lastPacket);
            speed->SetUI64((1000 * totalSize) / totalTime);
            return; // low speed computed, we are done
        }
        else // this is a high speed (more than TRSPMETER_NUMOFSTOREDPACKETS packets per TRSPMETER_STPCKTSMININTERVAL ms),
        {    // perform a sudden speed drop test (especially when copying zero-sized files or creating empty directories begins)
            if (time - lastPacketTime > 800)
            { // if no packet has arrived for 800 ms, report zero speed
                speed->SetUI64(0);
                ResetSpeed = TRUE;
                return;
            }
        }
    }
    else // nothing to calculate from yet, report "0 B/s"
    {
        speed->SetUI64(0);
        return;
    }
    // high speed (more than TRSPMETER_NUMOFSTOREDPACKETS packets per TRSPMETER_STPCKTSMININTERVAL ms)
    if (CountOfTrBytesItems > 0) // after the connection is established this is "always true"
    {
        int actIndexAdded = 0;                           // 0 = current index not included, 1 = current index included
        int emptyTrBytes = 0;                            // number of counted empty steps
        UINT64 total = 0;                                // total number of bytes over the last at most TRSPMETER_ACTSPEEDNUMOFSTEPS steps
        int addFromTrBytes = CountOfTrBytesItems - 1;    // number of closed steps to add from the queue
        DWORD restTime = 0;                              // time from the last counted step to now
        if ((int)(time - ActIndexInTrBytesTimeLim) >= 0) // current index already closed + empty steps may be needed
        {
            emptyTrBytes = (time - ActIndexInTrBytesTimeLim) / TRSPMETER_ACTSPEEDSTEP;
            restTime = (time - ActIndexInTrBytesTimeLim) % TRSPMETER_ACTSPEEDSTEP;
            emptyTrBytes = min(emptyTrBytes, TRSPMETER_ACTSPEEDNUMOFSTEPS);
            if (emptyTrBytes < TRSPMETER_ACTSPEEDNUMOFSTEPS) // empty steps are not enough; include the current index as well
            {
                total = TransferedBytes[ActIndexInTrBytes];
                actIndexAdded = 1;
            }
            addFromTrBytes = TRSPMETER_ACTSPEEDNUMOFSTEPS - actIndexAdded - emptyTrBytes;
            addFromTrBytes = min(addFromTrBytes, CountOfTrBytesItems - 1); // how many closed steps from the queue to include
        }
        else
        {
            restTime = time + TRSPMETER_ACTSPEEDSTEP - ActIndexInTrBytesTimeLim;
            total = TransferedBytes[ActIndexInTrBytes];
        }

        int actIndex = ActIndexInTrBytes;
        int i;
        for (i = 0; i < addFromTrBytes; i++)
        {
            if (--actIndex < 0)
                actIndex = TRSPMETER_ACTSPEEDNUMOFSTEPS; // moving along the circular queue
            total += TransferedBytes[actIndex];
        }
        DWORD t = (addFromTrBytes + actIndexAdded + emptyTrBytes) * TRSPMETER_ACTSPEEDSTEP + restTime;
        if (t > 0)
            speed->SetUI64((total * 1000) / t);
        else
            speed->SetUI64(0); // nothing to calculate from yet, report "0 B/s"
    }
    else
        speed->SetUI64(0); // nothing to calculate from yet, report "0 B/s"
}

void CTransferSpeedMeter::JustConnected()
{
    CALL_STACK_MESSAGE_NONE
    //  CALL_STACK_MESSAGE1("CTransferSpeedMeter::JustConnected()");

    TransferedBytes[0] = 0;
    ActIndexInTrBytes = 0;
    ActIndexInTrBytesTimeLim = (LastPacketsTime[0] = GetTickCount()) + TRSPMETER_ACTSPEEDSTEP;
    CountOfTrBytesItems = 1;
    LastPacketsSize[0] = 0;
    ActIndexInLastPackets = 1;
    CountOfLastPackets = 1;
    ResetSpeed = TRUE;
    MaxPacketSize = 0;
}

void CTransferSpeedMeter::BytesReceived(DWORD count, DWORD time, DWORD maxPacketSize)
{
    DEBUG_SLOW_CALL_STACK_MESSAGE1("CTransferSpeedMeter::BytesReceived(, ,)"); // ignore parameters for performance reasons (the call stack already slows us down)

    MaxPacketSize = maxPacketSize;

    if (count > 0)
    {
        //    if (count > MaxPacketSize)  // happens when the speed changes (due to SpeedLimit or ProgressBufferLimit); packets arrive that were read using the old buffer size
        //      TRACE_E("CTransferSpeedMeter::BytesReceived(): count > MaxPacketSize (" << count << " > " << MaxPacketSize << ")");

        if (ResetSpeed)
            ResetSpeed = FALSE;

        LastPacketsSize[ActIndexInLastPackets] = count;
        LastPacketsTime[ActIndexInLastPackets] = time;
        if (++ActIndexInLastPackets >= TRSPMETER_NUMOFSTOREDPACKETS + 1)
            ActIndexInLastPackets = 0;
        if (CountOfLastPackets < TRSPMETER_NUMOFSTOREDPACKETS + 1)
            CountOfLastPackets++;
    }
    if ((int)(time - ActIndexInTrBytesTimeLim) < 0) // within the current time interval, just add the byte count to the interval
    {
        TransferedBytes[ActIndexInTrBytes] += count;
    }
    else // outside the current time interval, we must create a new interval
    {
        int emptyTrBytes = (time - ActIndexInTrBytesTimeLim) / TRSPMETER_ACTSPEEDSTEP;
        int i = min(emptyTrBytes, TRSPMETER_ACTSPEEDNUMOFSTEPS); // more has no effect (the entire queue would be reset)
        if (i > 0 && CountOfTrBytesItems <= TRSPMETER_ACTSPEEDNUMOFSTEPS)
            CountOfTrBytesItems = min(TRSPMETER_ACTSPEEDNUMOFSTEPS + 1, CountOfTrBytesItems + i);
        while (i--)
        {
            if (++ActIndexInTrBytes > TRSPMETER_ACTSPEEDNUMOFSTEPS)
                ActIndexInTrBytes = 0; // moving along the circular queue
            TransferedBytes[ActIndexInTrBytes] = 0;
        }
        ActIndexInTrBytesTimeLim += (emptyTrBytes + 1) * TRSPMETER_ACTSPEEDSTEP;
        if (++ActIndexInTrBytes > TRSPMETER_ACTSPEEDNUMOFSTEPS)
            ActIndexInTrBytes = 0; // moving along the circular queue
        if (CountOfTrBytesItems <= TRSPMETER_ACTSPEEDNUMOFSTEPS)
            CountOfTrBytesItems++;
        TransferedBytes[ActIndexInTrBytes] = count;
    }
}

void CTransferSpeedMeter::AdjustProgressBufferLimit(DWORD* progressBufferLimit, DWORD lastFileBlockCount,
                                                    DWORD lastFileStartTime)
{
    if (CountOfLastPackets > 1 && lastFileBlockCount > 0) // "always true": at the start of the file CountOfLastPackets is 1 (2 = we already have one packet)
    {
        unsigned __int64 size = 0; // total size of stored packets of the last file
        int i = ((TRSPMETER_NUMOFSTOREDPACKETS + 1) + ActIndexInLastPackets - 1) % (TRSPMETER_NUMOFSTOREDPACKETS + 1);
        int c = min((DWORD)(CountOfLastPackets - 1), lastFileBlockCount);
        int packets = c;
        DWORD ti = GetTickCount();
        while (c--)
        {
            size += LastPacketsSize[i];
            if (i-- == 0)
                i = TRSPMETER_NUMOFSTOREDPACKETS;
            if (ti - LastPacketsTime[i] > 2000)
            {
                packets -= c;
                break; // take packets at most 2 seconds old (trying to compute the "current" speed)
            }
        }
        DWORD totalTime = min(ti - LastPacketsTime[i], ti - lastFileStartTime); // LastPacketsTime[i] may be older than lastFileStartTime (it is the last packet of the previous file); we care only about the time spent on this file
        if (totalTime == 0)
            totalTime = 10; // treat 0 ms as 10 ms (approx. the GetTickCount() step)
        unsigned __int64 speed = (size * 1000) / totalTime;
        DWORD bufLimit = ASYNC_SLOW_COPY_BUF_SIZE;
        while (bufLimit < ASYNC_COPY_BUF_SIZE)
        {
            // determined experimentally that Windows 7 loves a 32 KB buffer size; with it the utilization curve
            // of the network link is usually nicely smooth, whereas with 64 KB it jumps like crazy
            // and the overall achieved speed is about 5% lower... so a dirty bloody hack: we will also
            // prefer 32 KB... up to 8 * 128 (1024 KB/s)... that skips 64 KB and 128 KB, the next
            // buffer limit is as high as 256 KB
            // +
            // introduce a measure against oscillation between two buffer limit sizes when the speed is on the boundary
            // between two buffer limit sizes; raising it by one level will be harder (to choose the same buffer
            // the speed may be up to 9 * bufLimit instead of the standard 8 * bufLimit)
            if (bufLimit == 32 * 1024) // for the 32 KB buffer limit we use the values for the 128 KB buffer limit (instead of choosing 64 KB and 128 KB we pick 32 KB)
            {
                if (speed <= (bufLimit == *progressBufferLimit ? 9 * 128 * 1024 : 8 * 128 * 1024))
                    break;
                bufLimit = 256 * 1024; // 32 KB did not work, try up to 256 KB (64 KB and 128 KB cannot happen, 32 KB would have been chosen)
            }
            else
            {
                if (speed <= (bufLimit == *progressBufferLimit ? 9 * bufLimit : 8 * bufLimit))
                    break;
                bufLimit *= 2;
            }
        }
        if (bufLimit > ASYNC_COPY_BUF_SIZE)
            bufLimit = ASYNC_COPY_BUF_SIZE;
        *progressBufferLimit = bufLimit;
#ifdef WORKER_COPY_DEBUG_MSG
        TRACE_I("AdjustProgressBufferLimit(): speed=" << speed / 1024.0 << " KB/s, size=" << size << " B, packets=" << packets << ", new buffer limit=" << bufLimit);
#endif // WORKER_COPY_DEBUG_MSG
    }
    else
        TRACE_E("Unexpected situation in CTransferSpeedMeter::AdjustProgressBufferLimit()!");
}

//
// ****************************************************************************
// CProgressSpeedMeter
//

CProgressSpeedMeter::CProgressSpeedMeter()
{
    Clear();
}

void CProgressSpeedMeter::Clear()
{
    ActIndexInTrBytes = 0;
    ActIndexInTrBytesTimeLim = 0;
    CountOfTrBytesItems = 0;
    ActIndexInLastPackets = 0;
    CountOfLastPackets = 0;
    MaxPacketSize = 0;
}

void CProgressSpeedMeter::GetSpeed(CQuadWord* speed)
{
    CALL_STACK_MESSAGE1("CProgressSpeedMeter::GetSpeed()");

    DWORD time = GetTickCount();

    if (CountOfLastPackets >= 2)
    { // test whether this is a low speed (calculated from LastPacketsSize and LastPacketsTime)
        int firstPacket = ((PRSPMETER_NUMOFSTOREDPACKETS + 1) + ActIndexInLastPackets - CountOfLastPackets) % (PRSPMETER_NUMOFSTOREDPACKETS + 1);
        int lastPacket = ((PRSPMETER_NUMOFSTOREDPACKETS + 1) + ActIndexInLastPackets - 1) % (PRSPMETER_NUMOFSTOREDPACKETS + 1);
        DWORD lastPacketTime = LastPacketsTime[lastPacket];
        DWORD totalTime = lastPacketTime - LastPacketsTime[firstPacket]; // time between receiving the first and last packet
        if (totalTime >= ((DWORD)(CountOfLastPackets - 1) * PRSPMETER_STPCKTSMININTERVAL) / PRSPMETER_NUMOFSTOREDPACKETS)
        {                                     // this is a low speed (up to PRSPMETER_NUMOFSTOREDPACKETS packets per PRSPMETER_STPCKTSMININTERVAL ms)
            if (time - lastPacketTime > 5000) // five-second "protection" period for the last computed slow speed
            {                                 // check whether the speed has dropped by more than four times compared to the speed of the last packet; if so, display
                                              // zero speed (so that when a slow transfer stops we do not keep showing the last recorded time-left value)
                int preLastPacket = ((PRSPMETER_NUMOFSTOREDPACKETS + 1) + ActIndexInLastPackets - 2) % (PRSPMETER_NUMOFSTOREDPACKETS + 1);
                if ((UINT64)4 * MaxPacketSize * (lastPacketTime - LastPacketsTime[preLastPacket]) < (UINT64)LastPacketsSize[lastPacket] * (time - lastPacketTime))
                {
                    speed->SetUI64(0);
                    return; // speed dropped at least two times, better show zero
                }
            }
            if (totalTime > PRSPMETER_ACTSPEEDSTEP * PRSPMETER_ACTSPEEDNUMOFSTEPS)
            { // compute the speed only from data closest to PRSPMETER_ACTSPEEDSTEP * PRSPMETER_ACTSPEEDNUMOFSTEPS
                // (if packets arrive slowly, the queue may contain packets from the last five minutes, but here we
                // compute the speed over the last X seconds, not the average over the last five minutes)
                int i = firstPacket;
                while (1)
                {
                    if (++i >= PRSPMETER_NUMOFSTOREDPACKETS + 1)
                        i = 0;
                    if (i == lastPacket || lastPacketTime - LastPacketsTime[i] < PRSPMETER_ACTSPEEDSTEP * PRSPMETER_ACTSPEEDNUMOFSTEPS)
                        break;
                    firstPacket = i;
                }
                totalTime = lastPacketTime - LastPacketsTime[firstPacket];
            }
            UINT64 totalSize = 0; // sum of all packet sizes except the first one (from whitch we use only the time)
            do
            {
                if (++firstPacket >= PRSPMETER_NUMOFSTOREDPACKETS + 1)
                    firstPacket = 0;
                totalSize += LastPacketsSize[firstPacket];
            } while (firstPacket != lastPacket);
            speed->SetUI64((1000 * totalSize) / totalTime);
            return; // low speed computed, we are done
        }
        else // this is a high speed (more than PRSPMETER_NUMOFSTOREDPACKETS packets per PRSPMETER_STPCKTSMININTERVAL ms),
        {    // perform a sudden speed drop test (especially when copying zero-sized files or creating empty directories begins)
            if (time - lastPacketTime > 5000)
            { // if no packet has arrived for 5000 ms, report zero speed
                speed->SetUI64(0);
                return;
            }
        }
    }
    else // nothing to calculate from yet, report "0 B/s"
    {
        speed->SetUI64(0);
        return;
    }
    // high speed (more than PRSPMETER_NUMOFSTOREDPACKETS packets per PRSPMETER_STPCKTSMININTERVAL ms)
    if (CountOfTrBytesItems > 0) // after the connection is established this is "always true"
    {
        int actIndexAdded = 0;                           // 0 = current index not included, 1 = current index included
        int emptyTrBytes = 0;                            // number of counted empty steps
        UINT64 total = 0;                                // total number of bytes over the last at most PRSPMETER_ACTSPEEDNUMOFSTEPS steps
        int addFromTrBytes = CountOfTrBytesItems - 1;    // number of closed steps to add from the queue
        DWORD restTime = 0;                              // time from the last counted step to now
        if ((int)(time - ActIndexInTrBytesTimeLim) >= 0) // current index already closed + empty steps may be needed
        {
            emptyTrBytes = (time - ActIndexInTrBytesTimeLim) / PRSPMETER_ACTSPEEDSTEP;
            restTime = (time - ActIndexInTrBytesTimeLim) % PRSPMETER_ACTSPEEDSTEP;
            emptyTrBytes = min(emptyTrBytes, PRSPMETER_ACTSPEEDNUMOFSTEPS);
            if (emptyTrBytes < PRSPMETER_ACTSPEEDNUMOFSTEPS) // empty steps are not enough; include the current index as well
            {
                total = TransferedBytes[ActIndexInTrBytes];
                actIndexAdded = 1;
            }
            addFromTrBytes = PRSPMETER_ACTSPEEDNUMOFSTEPS - actIndexAdded - emptyTrBytes;
            addFromTrBytes = min(addFromTrBytes, CountOfTrBytesItems - 1); // how many closed steps from the queue to include
        }
        else
        {
            restTime = time + PRSPMETER_ACTSPEEDSTEP - ActIndexInTrBytesTimeLim;
            total = TransferedBytes[ActIndexInTrBytes];
        }

        int actIndex = ActIndexInTrBytes;
        int i;
        for (i = 0; i < addFromTrBytes; i++)
        {
            if (--actIndex < 0)
                actIndex = PRSPMETER_ACTSPEEDNUMOFSTEPS; // moving along the circular queue
            total += TransferedBytes[actIndex];
        }
        DWORD t = (addFromTrBytes + actIndexAdded + emptyTrBytes) * PRSPMETER_ACTSPEEDSTEP + restTime;
        if (t > 0)
            speed->SetUI64((total * 1000) / t);
        else
            speed->SetUI64(0); // nothing to calculate from yet, report "0 B/s"
    }
    else
        speed->SetUI64(0); // nothing to calculate from yet, report "0 B/s"
}

void CProgressSpeedMeter::JustConnected()
{
    CALL_STACK_MESSAGE_NONE
    //  CALL_STACK_MESSAGE1("CProgressSpeedMeter::JustConnected()");

    TransferedBytes[0] = 0;
    ActIndexInTrBytes = 0;
    ActIndexInTrBytesTimeLim = (LastPacketsTime[0] = GetTickCount()) + PRSPMETER_ACTSPEEDSTEP;
    CountOfTrBytesItems = 1;
    LastPacketsSize[0] = 0;
    ActIndexInLastPackets = 1;
    CountOfLastPackets = 1;
    MaxPacketSize = 0;
}

void CProgressSpeedMeter::BytesReceived(DWORD count, DWORD time, DWORD maxPacketSize)
{
    DEBUG_SLOW_CALL_STACK_MESSAGE1("CProgressSpeedMeter::BytesReceived(, ,)"); // ignore parameters for performance reasons (the call stack already slows us down)

    MaxPacketSize = maxPacketSize;

    if (count > 0)
    {
        //    if (count > MaxPacketSize)  // happens when the speed changes (due to SpeedLimit or ProgressBufferLimit); packets arrive that were read using the old buffer size
        //      TRACE_E("CProgressSpeedMeter::BytesReceived(): count > MaxPacketSize (" << count << " > " << MaxPacketSize << ")");

        LastPacketsSize[ActIndexInLastPackets] = count;
        LastPacketsTime[ActIndexInLastPackets] = time;
        if (++ActIndexInLastPackets >= PRSPMETER_NUMOFSTOREDPACKETS + 1)
            ActIndexInLastPackets = 0;
        if (CountOfLastPackets < PRSPMETER_NUMOFSTOREDPACKETS + 1)
            CountOfLastPackets++;
    }
    if ((int)(time - ActIndexInTrBytesTimeLim) < 0) // within the current time interval, just add the byte count to the interval
    {
        TransferedBytes[ActIndexInTrBytes] += count;
    }
    else // outside the current time interval, we must create a new interval
    {
        int emptyTrBytes = (time - ActIndexInTrBytesTimeLim) / PRSPMETER_ACTSPEEDSTEP;
        int i = min(emptyTrBytes, PRSPMETER_ACTSPEEDNUMOFSTEPS); // more has no effect (the entire queue would be reset)
        if (i > 0 && CountOfTrBytesItems <= PRSPMETER_ACTSPEEDNUMOFSTEPS)
            CountOfTrBytesItems = min(PRSPMETER_ACTSPEEDNUMOFSTEPS + 1, CountOfTrBytesItems + i);
        while (i--)
        {
            if (++ActIndexInTrBytes > PRSPMETER_ACTSPEEDNUMOFSTEPS)
                ActIndexInTrBytes = 0; // moving along the circular queue
            TransferedBytes[ActIndexInTrBytes] = 0;
        }
        ActIndexInTrBytesTimeLim += (emptyTrBytes + 1) * PRSPMETER_ACTSPEEDSTEP;
        if (++ActIndexInTrBytes > PRSPMETER_ACTSPEEDNUMOFSTEPS)
            ActIndexInTrBytes = 0; // moving along the circular queue
        if (CountOfTrBytesItems <= PRSPMETER_ACTSPEEDNUMOFSTEPS)
            CountOfTrBytesItems++;
        TransferedBytes[ActIndexInTrBytes] = count;
    }
}

//
// ****************************************************************************
// COperations
//

COperations::COperations(int base, int delta, char* waitInQueueSubject, char* waitInQueueFrom,
                         char* waitInQueueTo) : TDirectArray<COperation>(base, delta), Sizes(1, 400)
{
    ClipboardLease = NULL;
    TotalSize = CQuadWord(0, 0);
    CompressedSize = CQuadWord(0, 0);
    OccupiedSpace = CQuadWord(0, 0);
    TotalFileSize = CQuadWord(0, 0);
    FreeSpace = CQuadWord(0, 0);
    BytesPerCluster = 0;
    ClearReadonlyMask = 0xFFFFFFFF;
    InvertRecycleBin = FALSE;
    AllowPermanentDeleteBroker = FALSE;
    AllowTransferBroker = FALSE;
    IgnoreTransferAds = FALSE;
    CanUseRecycleBin = TRUE;
    SameRootButDiffVolume = FALSE;
    TargetPathSupADS = FALSE;
    //  TargetPathSupEFS = FALSE;
    IsCopyOrMoveOperation = FALSE;
    OverwriteOlder = FALSE;
    CopySecurity = FALSE;
    PreserveDirTime = FALSE;
    SourcePathIsNetwork = FALSE;
    CopyAttrs = FALSE;
    CopyMoveTransferMode = CMS_STORAGE_AWARE;
    CopyMoveConflictMode = CMCM_CURRENT;
    ConflictScanActive = FALSE;
    ConflictScanFinished = FALSE;
    ConflictScannedCount = 0;
    DeferredConflictCount = 0;
    ConflictApplyAll[cmctNone] = cmcdNone;
    ConflictApplyAll[cmctFileExists] = cmcdNone;
    ConflictApplyAll[cmctDirectoryExists] = cmcdNone;
    ConflictApplyAll[cmctTypeMismatch] = cmcdNone;
    ConflictListVersion = 0;
    NextConflictLeaseGeneration = 0;
    NextConflictLeaseToken = 0;
    NextConflictOperationId = 0;
    ConflictScannerState = ccspNotStarted;
    ConflictWorkerState = ccwpIdle;
    ConflictCoordinatorGeneration = 0;
    ConflictChangedEvent = NULL;
    ConflictProgressWindow = NULL;
    ConflictProgressNotificationPosted = FALSE;
    OperationSchedulingPolicy = COSP_STORAGE_AWARE;
    OperationSchedulingOverride = COSO_DEFAULT;
    ExternalProgress = NULL;
    ShowStatus = FALSE;
    IsCopyOperation = FALSE;
    FastMoveUsed = FALSE;
    ChangeSpeedLimit = FALSE;
    FilesCount = 0;
    DirsCount = 0;
    RemapNameFrom = NULL;
    RemapNameFromLen = 0;
    RemapNameTo = NULL;
    RemapNameToLen = 0;
    RemovableTgtDisk = FALSE;
    RemovableSrcDisk = FALSE;
    SkipAllCountSizeErrors = FALSE;
    WorkPath1[0] = 0;
    WorkPath1InclSubDirs = FALSE;
    WorkPath2[0] = 0;
    WorkPath2InclSubDirs = FALSE;
    WaitInQueueSubject = waitInQueueSubject; // released in FreeScript()
    WaitInQueueFrom = waitInQueueFrom;       // released in FreeScript()
    WaitInQueueTo = waitInQueueTo;           // released in FreeScript()
    StorageUse_Reset(&StorageUse);
    HANDLES(InitializeCriticalSection(&StatusCS));
    HANDLES(InitializeCriticalSection(&ConflictCS));
    TransferredFileSize = CQuadWord(0, 0);
    ProgressSize = CQuadWord(0, 0);
    UseSpeedLimit = FALSE;
    ParallelCopyDisabled = FALSE;
    SpeedLimit = 1;
    SleepAfterWrite = -1;
    LastBufferLimit = 1;
    LastSetupTime = GetTickCount();
    BytesTrFromLastSetup = CQuadWord(0, 0);
    UseProgressBufferLimit = FALSE;
    ProgressBufferLimit = ASYNC_SLOW_COPY_BUF_SIZE;
    LastProgBufLimTestTime = GetTickCount() - 1000;
    LastFileBlockCount = 0;
    LastFileStartTime = GetTickCount();
}

COperations::~COperations()
{
    if (ClipboardLease != NULL)
        ClipboardLease->Release();
    HANDLES(DeleteCriticalSection(&ConflictCS));
    HANDLES(DeleteCriticalSection(&StatusCS));
}

void COperations::AddStoragePath(const char* path, int access)
{
    AddPathToStorageUse(&StorageUse, path, access);
}

void COperations::SetTFS(const CQuadWord& TFS)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        TransferredFileSize = TFS;
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

void COperations::CalcLimitBufferSize(int* limitBufferSize, int bufferSize)
{
    if (limitBufferSize != NULL)
    {
        *limitBufferSize = UseSpeedLimit && SpeedLimit < (DWORD)bufferSize ? (UseProgressBufferLimit && ProgressBufferLimit < SpeedLimit ? ProgressBufferLimit : SpeedLimit) : (UseProgressBufferLimit && ProgressBufferLimit < (DWORD)bufferSize ? ProgressBufferLimit : bufferSize);
    }
}

void COperations::EnableProgressBufferLimit(BOOL useProgressBufferLimit)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        UseProgressBufferLimit = useProgressBufferLimit;
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

void COperations::SetFileStartParams()
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        LastFileBlockCount = 0;
        LastFileStartTime = GetTickCount();
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

void COperations::SetTFSandProgressSize(const CQuadWord& TFS, const CQuadWord& pSize,
                                        int* limitBufferSize, int bufferSize)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        TransferredFileSize = TFS;
        ProgressSize = pSize;
        CalcLimitBufferSize(limitBufferSize, bufferSize);
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

void COperations::GetNewBufSize(int* limitBufferSize, int bufferSize)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        CalcLimitBufferSize(limitBufferSize, bufferSize);
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

void COperations::AddBytesToSpeedMetersAndTFSandPS(DWORD bytesCount, BOOL onlyToProgressSpeedMeter,
                                                   int bufferSize, int* limitBufferSize, DWORD maxPacketSize)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        DWORD ti = GetTickCount();

        if (maxPacketSize == 0)
            CalcLimitBufferSize((int*)&maxPacketSize, bufferSize);

        DWORD bytesCountForSpeedMeters = bytesCount;
        if (!onlyToProgressSpeedMeter)
        {
            if (limitBufferSize != NULL && bytesCount > 0)
            {
                if (UseSpeedLimit)
                {
                    DWORD sleepNow = 0;
                    if (SleepAfterWrite == -1) // this is the first packet, set up the speed limit parameters
                    {
                        CalcLimitBufferSize(limitBufferSize, bufferSize);
                        LastBufferLimit = *limitBufferSize;
                        if (SpeedLimit >= HIGH_SPEED_LIMIT)
                        { // here there is no risk of receiving more data than the speed limit allows (HIGH_SPEED_LIMIT must be >= the largest buffer)
                            SleepAfterWrite = 0;
                            BytesTrFromLastSetup.SetUI64(bytesCount);
                        }
                        else
                        {
                            SleepAfterWrite = (1000 * *limitBufferSize) / SpeedLimit; // for the first second of the transfer assume the transfer itself is "infinitely fast" (determining the actual speed from the first packet is unrealistic)
                            if (bytesCount > SpeedLimit)                              // a slowdown occurred during the operation (for example, a 32 KB buffer read & write happened and the speed limit is 1 B/s, so theoretically we should now wait 32768 seconds, which is naturally unrealistic)
                                sleepNow = 1000;                                      // wait one second + add to the speed meter only the bytes allowed by the speed limit (e.g., just 1 B)
                            else
                                sleepNow = (SleepAfterWrite * bytesCount) / *limitBufferSize;
                            BytesTrFromLastSetup.SetUI64(0);
                            LastSetupTime = ti + sleepNow;
                        }
                    }
                    else
                    {
                        if ((int)(ti - LastSetupTime) >= 1000 || BytesTrFromLastSetup.Value + bytesCount >= SpeedLimit ||
                            SpeedLimit >= HIGH_SPEED_LIMIT && BytesTrFromLastSetup.Value + bytesCount >= SpeedLimit / HIGH_SPEED_LIMIT_BRAKE_DIV)
                        { // time to recalculate the speed limit parameters + possibly "brake"
                            __int64 sleepFromLastSetup64 = (SleepAfterWrite * BytesTrFromLastSetup.Value) / LastBufferLimit;
                            DWORD sleepFromLastSetup = sleepFromLastSetup64 < 1000 ? (DWORD)sleepFromLastSetup64 : 1000;
                            BytesTrFromLastSetup += CQuadWord(bytesCount, 0);
                            __int64 idealTotalTime64 = (1000 * BytesTrFromLastSetup.Value + SpeedLimit - 1) / SpeedLimit; // "+ SpeedLimit - 1" is for rounding
                            int idealTotalTime = idealTotalTime64 < 10000 ? (int)idealTotalTime64 : 10000;
                            if (idealTotalTime > (int)(ti - LastSetupTime))
                            {
                                sleepNow = idealTotalTime - (ti - LastSetupTime); // need to brake (we are faster or only slightly slower than the speed limit)
                                if (sleepNow > 1000)                              // waiting longer than a second makes no sense (the meter will accept at most *limitBufferSize)
                                    sleepNow = 1000;
                            }
                            // else sleepNow = 0;  // we are slower than the speed limit (at ideal speed we would wait the proportional part of SleepAfterWrite)

                            CalcLimitBufferSize(limitBufferSize, bufferSize);
                            LastBufferLimit = *limitBufferSize;

                            if (SpeedLimit >= HIGH_SPEED_LIMIT)
                                SleepAfterWrite = 0;
                            else
                            {
                                int idealTotalSleep = (int)(sleepFromLastSetup + (idealTotalTime - (ti - LastSetupTime)));
                                if (idealTotalSleep > 0) // speed limit is lower than the copy speed, we will brake after each packet
                                    SleepAfterWrite = (DWORD)(((unsigned __int64)idealTotalSleep * LastBufferLimit) / BytesTrFromLastSetup.Value);
                                else
                                    SleepAfterWrite = 0; // speed limit is higher than the copy speed (no need to brake)
                            }
                            LastSetupTime = ti + sleepNow;
                            BytesTrFromLastSetup.SetUI64(0);
                        }
                        else // for intermediate packets use the precomputed parameters
                        {
                            BytesTrFromLastSetup += CQuadWord(bytesCount, 0);
                            *limitBufferSize = LastBufferLimit < bufferSize ? LastBufferLimit : bufferSize;
                            if (SleepAfterWrite > 0)
                            {
                                sleepNow = (SleepAfterWrite * bytesCount) / LastBufferLimit;
                                if (sleepNow > 1000) // waiting longer than a second makes no sense (the meter will accept at most the speed limit)
                                    sleepNow = 1000;
                            }
                        }
                    }
                    if (bytesCount > SpeedLimit)               // a slowdown occurred during the operation (for example, a 32 KB buffer read & write happened and the speed limit is 1 B/s, so theoretically we should now wait 32768 seconds, which is naturally unrealistic)
                        bytesCountForSpeedMeters = SpeedLimit; // add to the speed meter only the bytes allowed by the speed limit (e.g., just 1 B)
                    if (sleepNow > 0)                          // braking because of the speed limit
                    {
                        HANDLES(LeaveCriticalSection(&StatusCS));
                        Sleep(sleepNow);
                        HANDLES(EnterCriticalSection(&StatusCS));
                        ti = GetTickCount();
                    }
                }
                else
                    CalcLimitBufferSize(limitBufferSize, bufferSize); // without limit - full speed (except for ProgressBufferLimit)
            }
            TransferSpeedMeter.BytesReceived(bytesCountForSpeedMeters, ti, maxPacketSize);
            TransferredFileSize.Value += bytesCount;

            if (UseProgressBufferLimit &&
                (++LastFileBlockCount >= ASYNC_SLOW_COPY_BUF_MINBLOCKS || // provided there is enough data for the test
                 ProgressBufferLimit * LastFileBlockCount >= ASYNC_SLOW_COPY_BUF_MINBLOCKS * ASYNC_SLOW_COPY_BUF_SIZE) &&
                ti - LastProgBufLimTestTime >= 1000) // and it is time for another test
            {                                        // compute ProgressBufferLimit for the next round (the next read still uses the current value)
                TransferSpeedMeter.AdjustProgressBufferLimit(&ProgressBufferLimit, LastFileBlockCount, LastFileStartTime);
                LastProgBufLimTestTime = GetTickCount();
                if (LastFileBlockCount > 1000000000)
                    LastFileBlockCount = 1000000; // overflow protection (just a ton of blocks, the exact count is not that important)
            }
        }
        ProgressSpeedMeter.BytesReceived(bytesCountForSpeedMeters, ti, maxPacketSize);
        ProgressSize.Value += bytesCount;
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

void COperations::AddParallelCopyBytes(DWORD bytesCount, DWORD maxPacketSize)
{
    if (ShowStatus && bytesCount > 0)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        DWORD ti = GetTickCount();
        TransferSpeedMeter.BytesReceived(bytesCount, ti, maxPacketSize);
        ProgressSpeedMeter.BytesReceived(bytesCount, ti, maxPacketSize);
        TransferredFileSize.Value += bytesCount;
        ProgressSize.Value += bytesCount;
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

void COperations::AddBytesToTFSandSetProgressSize(const CQuadWord& bytesCount, const CQuadWord& pSize)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        TransferredFileSize += bytesCount;
        ProgressSize = pSize;
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

void COperations::AddBytesToTFS(const CQuadWord& bytesCount)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        TransferredFileSize += bytesCount;
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

void COperations::GetTFS(CQuadWord* TFS)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        *TFS = TransferredFileSize;
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

void COperations::GetTFSandResetTrSpeedIfNeeded(CQuadWord* TFS)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        *TFS = TransferredFileSize;
        if (TransferSpeedMeter.ResetSpeed)
        {
            TransferSpeedMeter.JustConnected();
            if (UseSpeedLimit)
            {
                SleepAfterWrite = -1; // compute when the first packet arrives
                LastSetupTime = GetTickCount();
                BytesTrFromLastSetup.SetUI64(0);
            }
        }
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

static std::wstring GetParallelCopyPathW(const COperation* operation, BOOL source);
static BOOL GetParallelFileIdentity(const std::wstring& path, DWORD& volumeSerial,
                                    ULONGLONG& fileIndex);
static BOOL CanUseParallelCopy(const COperations* script, const COperation* operation);

int COperations::GetDeferredConflictCount()
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    int value = DeferredConflictCount;
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return value;
}

int COperations::GetConflictScannedCount()
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    int value = ConflictScannedCount;
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return value;
}

BOOL COperations::IsConflictScanActive()
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    BOOL value = ConflictScanActive;
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return value;
}

BOOL COperations::IsConflictScanFinished()
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    BOOL value = ConflictScanFinished;
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return value;
}

int COperations::GetConflictListVersion()
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    int value = ConflictListVersion;
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return value;
}

void COperations::GetDeferredConflicts(std::vector<CCopyMoveConflictSnapshot>& conflicts)
{
    conflicts.clear();
    HANDLES(EnterCriticalSection(&ConflictCS));
    try
    {
        for (int index = 0; index < Count; index++)
            if (At(index).ConflictState == cmisConflict)
            {
                CCopyMoveConflictSnapshot item = {index, At(index).ConflictType, cmisConflict, At(index).ConflictOperationId, At(index).ConflictGeneration, 0, At(index).ConflictGeneration, At(index).ConflictDecision};
                conflicts.push_back(item);
            }
    }
    catch (const std::bad_alloc&)
    {
        conflicts.clear();
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
}

void COperations::GetConflictSnapshotLocked(int index, CCopyMoveConflictSnapshot& conflict)
{
    conflict.ScriptIndex = index;
    conflict.Type = At(index).ConflictType;
    conflict.State = At(index).ConflictState;
    conflict.OperationId = At(index).ConflictOperationId;
    conflict.Generation = At(index).ConflictGeneration;
    conflict.LeaseToken = At(index).ConflictLeaseToken;
    conflict.DependencyEpoch = At(index).ConflictLeaseDependencyEpoch;
    conflict.AuthorizedDecision = At(index).ConflictDecision;
}

BOOL COperations::GetConflictSnapshot(int index, CCopyMoveConflictSnapshot& conflict)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    BOOL found = index >= 0 && index < Count && At(index).ConflictState == cmisConflict;
    if (found)
    {
        GetConflictSnapshotLocked(index, conflict);
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return found;
}

// Capture the item and its target identity under the same lock so a dialog
// response can be rejected if a scan changes the conflict while it is open.
BOOL COperations::GetConflictDecisionSnapshot(int index, CCopyMoveConflictDecisionSnapshot& conflict)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    const BOOL found = index >= 0 && index < Count && At(index).ConflictState == cmisConflict;
    if (found)
    {
        GetConflictSnapshotLocked(index, conflict.Conflict);
        conflict.TargetVolumeSerial = At(index).ScannedTargetVolumeSerial;
        conflict.TargetFileIndex = At(index).ScannedTargetFileIndex;
        conflict.TargetIdentityValid = At(index).ScannedTargetIdentityValid;
        conflict.TargetExisted = At(index).ScannedTargetExisted;
        conflict.TargetAttributes = At(index).ScannedTargetAttributes;
        conflict.TargetSize = At(index).ScannedTargetSize;
        conflict.TargetWriteTime = At(index).ScannedTargetWriteTime;
        conflict.TargetRevision = At(index).ScannedTargetRevision;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return found;
}

BOOL COperations::GetNextConflictPromptItem(int& index, int excludedIndex)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    BOOL found = FALSE;
    for (int item = 0; item < Count && !found; item++)
    {
        COperation& op = At(item);
        if (item == excludedIndex || op.ConflictState != cmisConflict)
            continue;
        BOOL blocked = !AreConflictAncestorsPreparedLocked(item);
        if (!blocked && op.ConflictIsFinalizer)
            for (int dependency = op.ConflictFinalizeStart; dependency <= op.ConflictSubtreeEnd; dependency++)
                if (dependency != item && At(dependency).ConflictState != cmisDone &&
                    At(dependency).ConflictState != cmisSuppressed) { blocked = TRUE; break; }
        if (!blocked)
        {
            index = item;
            found = TRUE;
        }
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return found;
}

void COperations::SetConflictChangedEvent(HANDLE event)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    ConflictChangedEvent = event;
    HANDLES(LeaveCriticalSection(&ConflictCS));
}

void COperations::SetConflictProgressWindow(HWND window)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    ConflictProgressWindow = window;
    if (window == NULL)
        ConflictProgressNotificationPosted = FALSE;
    HANDLES(LeaveCriticalSection(&ConflictCS));
}

void COperations::AcknowledgeConflictProgressNotification()
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    ConflictProgressNotificationPosted = FALSE;
    HANDLES(LeaveCriticalSection(&ConflictCS));
}

void COperations::SignalConflictChanged()
{
    HANDLE event;
    HWND progressWindow = NULL;
    HANDLES(EnterCriticalSection(&ConflictCS));
    event = ConflictChangedEvent;
    if (ConflictProgressWindow != NULL && !ConflictProgressNotificationPosted)
    {
        ConflictProgressNotificationPosted = TRUE;
        progressWindow = ConflictProgressWindow;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
    if (event != NULL)
        SetEvent(event);
    if (progressWindow != NULL &&
        !PostMessage(progressWindow, WM_USER_PROGRDLG_CONFLICT_CHANGED, 0, 0))
    {
        HANDLES(EnterCriticalSection(&ConflictCS));
        if (ConflictProgressWindow == progressWindow)
            ConflictProgressNotificationPosted = FALSE;
        HANDLES(LeaveCriticalSection(&ConflictCS));
    }
}

void COperations::WaitForConflictChange(DWORD timeout)
{
    HANDLE event;
    HANDLES(EnterCriticalSection(&ConflictCS));
    event = ConflictChangedEvent;
    HANDLES(LeaveCriticalSection(&ConflictCS));
    if (event != NULL) WaitForSingleObject(event, timeout);
}

BOOL COperations::IsPreparedParentDirectoryLocked(int index) const
{
    if (index < 0 || index >= Count) return FALSE;
    const COperation& parent = At(index);
    if (parent.ConflictState == cmisDone) return TRUE;
    if (parent.Opcode == ocCreateDir && parent.ConflictDirectoryPrepared &&
        parent.ScannedTargetIdentityValid) return TRUE;
    return parent.Opcode == ocCreateDir &&
           parent.ConflictState == cmisOverwrite &&
           parent.ConflictDecision == cmcdOverwrite &&
           parent.ConflictType == cmctDirectoryExists &&
           parent.ScannedTargetExisted && parent.ScannedTargetIdentityValid &&
           (parent.ScannedTargetAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

BOOL COperations::AreConflictAncestorsPreparedLocked(int index) const
{
    if (index < 0 || index >= Count || index >= (int)ConflictDependencies.size()) return FALSE;
    for (int parent = ConflictDependencies[index].Parent; parent >= 0;
         parent = ConflictDependencies[parent].Parent)
        if (!IsPreparedParentDirectoryLocked(parent)) return FALSE;
    return TRUE;
}

BOOL COperations::IsConflictItemReadyLocked(int index) const
{
    if (index < 0 || index >= Count || index >= (int)ConflictDependencies.size()) return FALSE;
    const COperation& op = At(index);
    if (op.ConflictState != cmisReady && op.ConflictState != cmisOverwrite && op.ConflictState != cmisSkip) return FALSE;
    const CConflictDependencyNode& node = ConflictDependencies[index];
    if (!AreConflictAncestorsPreparedLocked(index)) return FALSE;
    if (node.Finalizer >= 0)
        for (int dependency = node.FinalizeStart; dependency <= node.SubtreeEnd; ++dependency)
            if (dependency != index && At(dependency).ConflictState != cmisDone && At(dependency).ConflictState != cmisSuppressed) return FALSE;
    return TRUE;
}

class CScopedConflictLock
{
    CRITICAL_SECTION* Lock;
public:
    explicit CScopedConflictLock(CRITICAL_SECTION* lock) : Lock(lock) { HANDLES(EnterCriticalSection(Lock)); }
    ~CScopedConflictLock() { HANDLES(LeaveCriticalSection(Lock)); }
    CScopedConflictLock(const CScopedConflictLock&) = delete;
    CScopedConflictLock& operator=(const CScopedConflictLock&) = delete;
};

void COperations::SuppressConflictSubtreeLocked(int index)
{
    if (index < 0 || index >= Count || index >= (int)ConflictDependencies.size()) return;
    const int last = ConflictDependencies[index].SubtreeEnd;
    for (int item = index; item <= last && item < Count; ++item)
    {
        COperation& op = At(item);
        if (At(item).ConflictState == cmisConflict && DeferredConflictCount > 0) --DeferredConflictCount;
        if (op.ConflictState != cmisDone)
        {
            op.ConflictDecision = cmcdSkip;
            op.ConflictOperationSkipped = TRUE;
            op.ConflictState = cmisSuppressed;
            op.ConflictItemState = ccipSuppressed;
        }
    }
}

void COperations::AdmitConflictSubtreeLocked(int index)
{
    if (index < 0 || index >= Count || index >= (int)ConflictDependencies.size()) return;
    const int last = ConflictDependencies[index].SubtreeEnd;
    for (int item = index + 1; item <= last && item < Count; ++item)
    {
        COperation& op = At(item);
        if (op.ConflictState != cmisBlocked || !AreConflictAncestorsPreparedLocked(item)) continue;
        if (op.ScannedTargetExisted && op.ConflictType != cmctNone)
        {
            // A compatible directory merge is normally authorized by the admitted
            // ancestor, but an operation-wide/type-wide Skip All policy still wins.
            CCopyMoveConflictDecision automatic = ConflictApplyAll[op.ConflictType];
            if (op.Opcode == ocCreateDir && op.ConflictType == cmctDirectoryExists &&
                automatic != cmcdSkip)
            {
                op.ConflictDecision = cmcdOverwrite;
                op.ConflictState = cmisOverwrite;
                op.ConflictItemState = ccipReady;
            }
            else
            {
                if (automatic == cmcdSkip)
                {
                    op.ConflictDecision = cmcdSkip;
                    op.ConflictState = cmisSkip;
                    op.ConflictItemState = ccipReady;
                }
                else if (automatic == cmcdOverwrite)
                {
                    op.ConflictDecision = cmcdOverwrite;
                    op.ConflictState = cmisOverwrite;
                    op.ConflictItemState = ccipReady;
                }
                else
                {
                    op.ConflictState = cmisConflict;
                    op.ConflictItemState = ccipAwaitingDecision;
                    DeferredConflictCount++;
                }
            }
        }
        else
        {
            op.ConflictState = cmisReady;
            op.ConflictItemState = ccipReady;
        }
    }
}

void COperations::RetractConflictSubtreeLocked(int index)
{
    if (index < 0 || index >= Count || index >= (int)ConflictDependencies.size()) return;
    const int last = ConflictDependencies[index].SubtreeEnd;
    for (int item = index + 1; item <= last && item < Count; ++item)
    {
        COperation& op = At(item);
        if (op.ConflictState == cmisDone || op.ConflictState == cmisSuppressed) continue;
        op.ConflictGeneration = ++ConflictCoordinatorGeneration;
        if (op.ConflictState == cmisRunning)
            continue; // The stale lease is rejected by the final pre-side-effect validation.
        if (op.ConflictState == cmisConflict && DeferredConflictCount > 0)
            --DeferredConflictCount;
        op.ConflictState = cmisBlocked;
        op.ConflictItemState = ccipProbed;
        op.ConflictDecision = cmcdNone;
    }
}


BOOL COperations::BeginConflictScan()
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    if (ConflictScannerState != ccspNotStarted) { HANDLES(LeaveCriticalSection(&ConflictCS)); return FALSE; }
    ConflictScannerState = ccspScanning;
    ConflictScanActive = TRUE;
    ConflictScanFinished = FALSE;
    ConflictWorkerState = ccwpWaitingForScan;
    ++ConflictCoordinatorGeneration;
    HANDLES(LeaveCriticalSection(&ConflictCS));
    SignalConflictChanged();
    return TRUE;
}

void COperations::FailConflictScan()
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    ConflictScannerState = ccspFailed;
    ConflictScanActive = FALSE;
    ConflictScanFinished = TRUE;
    ++ConflictCoordinatorGeneration;
    HANDLES(LeaveCriticalSection(&ConflictCS));
    SignalConflictChanged();
}

void COperations::SetConflictScanState(BOOL active, BOOL finished)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    ConflictScanActive = active;
    ConflictScanFinished = finished;
    ConflictScannerState = active ? ccspScanning : (finished ? ccspFinished : ccspCancelled);
    if (!active && finished) ConflictWorkerState = ccwpExecuting;
    ++ConflictCoordinatorGeneration;
    ConflictListVersion++;
    HANDLES(LeaveCriticalSection(&ConflictCS));
    SignalConflictChanged();
}

void COperations::InitializeConflictDependencies()
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    std::vector<int> stack;
    try
    {
        for (int index = 0; index < Count; index++)
        {
            COperation& op = At(index);
            op.ConflictState = cmisUnscanned;
            op.ConflictOperationId = ++NextConflictOperationId;
            op.ConflictGeneration = ConflictCoordinatorGeneration;
            op.ConflictItemState = ccipUnscanned;
            op.ConflictType = cmctNone;
            op.ConflictDecision = cmcdNone;
            op.ConflictParent = stack.empty() ? -1 : stack.back();
            op.ConflictSubtreeEnd = index;
            op.ConflictFinalizeStart = -1;
            op.ConflictIsFinalizer = FALSE;
            op.ConflictHasSkippedDescendant = FALSE;
            op.ConflictOperationSkipped = FALSE;
            if (op.Opcode == ocCreateDir)
                stack.push_back(index);
            else if (op.Opcode == ocLabelForSkipOfCreateDir && op.Attr < (DWORD)Count)
            {
                int createIndex = (int)op.Attr;
                At(createIndex).ConflictSubtreeEnd = index;
                op.ConflictParent = At(createIndex).ConflictParent;
                int finalizer = index - 1;
                while (finalizer > createIndex &&
                       (At(finalizer).Opcode == ocCopyDirTime ||
                        At(finalizer).Opcode == ocDeleteDir ||
                        At(finalizer).Opcode == ocDeleteDirLink))
                {
                    At(finalizer).ConflictIsFinalizer = TRUE;
                    At(finalizer).ConflictFinalizeStart = createIndex + 1;
                    At(finalizer).ConflictSubtreeEnd = finalizer - 1;
                    finalizer--;
                }
                while (!stack.empty())
                {
                    int top = stack.back();
                    stack.pop_back();
                    if (top == createIndex)
                        break;
                }
            }
        }
    }
    catch (const std::bad_alloc&)
    {
        for (int index = 0; index < Count; index++)
        {
            At(index).ConflictParent = -1;
            At(index).ConflictIsFinalizer = TRUE; // conservative sequential barrier
            At(index).ConflictFinalizeStart = 0;
            At(index).ConflictSubtreeEnd = index - 1;
        }
    }
    ConflictDependencies.clear();
    ConflictDependencies.resize(Count);
    for (int index = 0; index < Count; ++index)
    {
        ConflictDependencies[index].Parent = At(index).ConflictParent;
        ConflictDependencies[index].SubtreeEnd = At(index).ConflictSubtreeEnd;
        ConflictDependencies[index].FinalizeStart = At(index).ConflictFinalizeStart;
        ConflictDependencies[index].Finalizer = At(index).ConflictIsFinalizer ? index : -1;
    }
    ConflictListVersion++;
    HANDLES(LeaveCriticalSection(&ConflictCS));

}

BOOL COperations::TransitionConflictItem(int index, CCopyMoveItemState from, CCopyMoveItemState to, DWORD generation)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    BOOL valid = index >= 0 && index < Count && At(index).ConflictState == from &&
                 (generation == 0 || At(index).ConflictGeneration == generation);
    if (valid)
    {
        At(index).ConflictState = to;
        At(index).ConflictGeneration = ++ConflictCoordinatorGeneration;
        At(index).ConflictItemState = to == cmisRunning ? ccipLeased :
                                   to == cmisDone ? ccipCompleted :
                                   to == cmisSuppressed ? ccipSuppressed :
                                   to == cmisConflict ? ccipAwaitingDecision : ccipReady;
        ++ConflictListVersion;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
    if (valid) SignalConflictChanged();
    return valid;
}

void COperations::PublishConflictScanResult(int index, CCopyMoveConflictType type, DWORD attributes,
                                            ULONGLONG size, const FILETIME& writeTime, DWORD volumeSerial,
                                            ULONGLONG fileIndex, BOOL identityValid, BOOL existed, const Uac::ArchiveRevision& revision)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    if (index >= 0 && index < Count)
    {
        COperation& op = At(index);
        if (op.ConflictState == cmisDone || op.ConflictState == cmisSuppressed ||
            op.ConflictState == cmisRunning || op.ConflictParent >= 0 &&
            At(op.ConflictParent).ConflictState == cmisSuppressed)
        {
            HANDLES(LeaveCriticalSection(&ConflictCS));
            return;
        }
        // Keep the optional no-follow broker revision with the ordinary scan
        // fields so a later overwrite decision refers to the same observation.
        op.ScannedTargetAttributes = attributes;
        op.ScannedTargetSize = size;
        op.ScannedTargetWriteTime = writeTime;
        op.ScannedTargetVolumeSerial = volumeSerial;
        op.ScannedTargetFileIndex = fileIndex;
        op.ScannedTargetIdentityValid = identityValid;
        op.ScannedTargetExisted = existed;
        op.ScannedTargetRevision = revision;
        op.ConflictProbe.Type = type;
        op.ConflictProbe.Attributes = attributes;
        op.ConflictProbe.Size = size;
        op.ConflictProbe.WriteTime = writeTime;
        op.ConflictProbe.VolumeSerial = volumeSerial;
        op.ConflictProbe.FileIndex = fileIndex;
        op.ConflictProbe.IdentityValid = identityValid;
        op.ConflictProbe.Existed = existed;
        op.ConflictItemState = existed && type != cmctNone ? ccipAwaitingDecision : ccipReady;
        op.ConflictType = type;
        BOOL blockedByParent = !AreConflictAncestorsPreparedLocked(index);
        CCopyMoveConflictDecision automatic = type <= cmctTypeMismatch ? ConflictApplyAll[type] : cmcdNone;
        if (blockedByParent)
        {
            // Keep the metadata probe, but do not publish/admit this subtree yet.
            op.ConflictState = cmisBlocked;
            op.ConflictItemState = ccipProbed;
        }
        else if (existed && op.Opcode == ocCreateDir && type == cmctDirectoryExists &&
                 automatic != cmcdSkip)
        {
            // Scan-ahead directory-to-directory is preparation, not an item conflict.
            // CMCM_CURRENT never uses this coordinator and keeps its prompt semantics.
            op.ConflictDecision = cmcdOverwrite;
            op.ConflictState = cmisOverwrite;
            op.ConflictItemState = ccipReady;
        }
        else if (existed && type != cmctNone && automatic == cmcdNone)
        {
            op.ConflictState = cmisConflict;
            op.ConflictItemState = ccipAwaitingDecision;
            CCopyMoveConflictRequest request = {op.ConflictOperationId, op.ConflictGeneration, index, type, 0, op.ConflictGeneration, op.ScannedTargetVolumeSerial, op.ScannedTargetFileIndex, op.ScannedTargetIdentityValid, op.ConflictDecision};
            ConflictRequestQueue.push_back(request);
            DeferredConflictCount++;
        }
        else if (existed && automatic == cmcdSkip)
        {
            op.ConflictDecision = cmcdSkip;
            op.ConflictState = cmisSkip;
        }
        else if (existed && automatic == cmcdOverwrite)
        {
            op.ConflictDecision = cmcdOverwrite;
            op.ConflictState = cmisOverwrite;
        }
        else op.ConflictState = cmisReady;
        ConflictScannedCount++;
        ConflictListVersion++;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
}

BOOL COperations::GetNextConflictRequest(CCopyMoveConflictRequest& request)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    if (ConflictRequestQueue.empty())
    {
        HANDLES(LeaveCriticalSection(&ConflictCS));
        return FALSE;
    }
    request = ConflictRequestQueue.front();
    ConflictRequestQueue.pop_front();
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return TRUE;
}

BOOL COperations::ResolveConflictRequest(const CCopyMoveConflictRequest& request,
                                          CCopyMoveConflictDecision decision, BOOL applyAll)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    const BOOL valid = (decision == cmcdOverwrite || decision == cmcdSkip) &&
                       request.Type > cmctNone && request.Type <= cmctTypeMismatch &&
                       request.ScriptIndex >= 0 && request.ScriptIndex < Count &&
                       At(request.ScriptIndex).ConflictOperationId == request.OperationId &&
                       At(request.ScriptIndex).ConflictGeneration == request.Generation &&
                       At(request.ScriptIndex).ConflictState == cmisConflict &&
                       At(request.ScriptIndex).ConflictType == request.Type &&
                       At(request.ScriptIndex).ScannedTargetVolumeSerial == request.ExpectedTargetVolumeSerial &&
                       At(request.ScriptIndex).ScannedTargetFileIndex == request.ExpectedTargetFileIndex &&
                       At(request.ScriptIndex).ScannedTargetIdentityValid == request.ExpectedTargetIdentityValid &&
                       At(request.ScriptIndex).ConflictDecision == request.AuthorizedDecision;
    if (valid)
        SetDeferredConflictDecisionLocked(request.ScriptIndex, decision, applyAll);
    HANDLES(LeaveCriticalSection(&ConflictCS));
    if (valid) SignalConflictChanged();
    return valid;
}

// Accept the dialog result only while both the ordinary scan data and any
// captured broker-compatible revision still match its decision snapshot.
BOOL COperations::ResolveConflictSnapshot(const CCopyMoveConflictDecisionSnapshot& conflict,
                                          CCopyMoveConflictDecision decision, BOOL applyAll)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    const auto& basic = conflict.Conflict;
    const int index = basic.ScriptIndex;
    const BOOL valid = (decision == cmcdOverwrite || decision == cmcdSkip) &&
        basic.Type > cmctNone && basic.Type <= cmctTypeMismatch &&
        index >= 0 && index < Count && basic.State == cmisConflict &&
        At(index).ConflictState == cmisConflict && At(index).ConflictType == basic.Type &&
        At(index).ConflictOperationId == basic.OperationId && At(index).ConflictGeneration == basic.Generation &&
        At(index).ConflictDecision == basic.AuthorizedDecision &&
        At(index).ScannedTargetVolumeSerial == conflict.TargetVolumeSerial &&
        At(index).ScannedTargetFileIndex == conflict.TargetFileIndex &&
        At(index).ScannedTargetIdentityValid == conflict.TargetIdentityValid &&
        At(index).ScannedTargetExisted == conflict.TargetExisted &&
        At(index).ScannedTargetAttributes == conflict.TargetAttributes &&
        At(index).ScannedTargetSize == conflict.TargetSize &&
        CompareFileTime(&At(index).ScannedTargetWriteTime, &conflict.TargetWriteTime) == 0 &&
        Uac::SameFileRevision(At(index).ScannedTargetRevision, conflict.TargetRevision);
    if (valid)
        SetDeferredConflictDecisionLocked(index, decision, applyAll);
    HANDLES(LeaveCriticalSection(&ConflictCS));
    if (valid) SignalConflictChanged();
    return valid;
}

void COperations::SetDeferredConflictDecisionLocked(int index, CCopyMoveConflictDecision decision, BOOL applyAll)
{
    if (index >= 0 && index < Count && At(index).ConflictType != cmctNone)
    {
        CCopyMoveConflictType type = At(index).ConflictType;
        if (applyAll) ConflictApplyAll[type] = decision;
        for (int item = 0; item < Count; item++)
        {
            COperation& op = At(item);
            if ((item == index || applyAll && op.ConflictType == type) && op.ConflictState == cmisConflict)
            {
                op.ConflictDecision = decision;
                op.ConflictState = decision == cmcdSkip ? cmisSkip : cmisOverwrite;
                op.ConflictItemState = ccipReady;
                DeferredConflictCount--;
                if (item == index && decision == cmcdOverwrite && op.Opcode == ocCreateDir &&
                    op.ConflictType == cmctDirectoryExists)
                    AdmitConflictSubtreeLocked(item);
            }
        }
        ConflictListVersion++;
    }
}

void COperations::SetDeferredConflictDecision(int index, CCopyMoveConflictDecision decision, BOOL applyAll)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    SetDeferredConflictDecisionLocked(index, decision, applyAll);
    HANDLES(LeaveCriticalSection(&ConflictCS));
    SignalConflictChanged();
}

void COperations::SetOperationWideConflictDecision(CCopyMoveConflictDecision decision)
{
    if (decision != cmcdSkip && decision != cmcdOverwrite)
        return;

    HANDLES(EnterCriticalSection(&ConflictCS));
    for (int type = cmctFileExists; type <= cmctTypeMismatch; ++type)
        ConflictApplyAll[type] = decision;

    for (int item = 0; item < Count; ++item)
    {
        COperation& op = At(item);
        if (op.ConflictState != cmisConflict || op.ConflictType == cmctNone)
            continue;

        op.ConflictDecision = decision;
        op.ConflictState = decision == cmcdSkip ? cmisSkip : cmisOverwrite;
        op.ConflictItemState = ccipReady;
        if (DeferredConflictCount > 0)
            --DeferredConflictCount;
        if (decision == cmcdOverwrite && op.Opcode == ocCreateDir &&
            op.ConflictType == cmctDirectoryExists)
            AdmitConflictSubtreeLocked(item);
    }
    ++ConflictListVersion;
    HANDLES(LeaveCriticalSection(&ConflictCS));
    SignalConflictChanged();
}

BOOL COperations::GetNextConflictReadyItem(int& index, ULONGLONG& leaseToken)
{
    leaseToken = 0;
    HANDLES(EnterCriticalSection(&ConflictCS));
    BOOL found = FALSE;
    for (int item = 0; item < Count; ++item)
    {
        if (!IsConflictItemReadyLocked(item)) continue;
        COperation& op = At(item);
        op.ConflictState = cmisRunning;
        op.ConflictItemState = ccipLeased;
        op.ConflictLeaseGeneration = ++NextConflictLeaseGeneration;
        op.ConflictLeaseToken = ++NextConflictLeaseToken;
        if (op.ConflictLeaseToken == 0) op.ConflictLeaseToken = ++NextConflictLeaseToken;
        op.ConflictLeaseDependencyEpoch = op.ConflictGeneration;
        op.ConflictLeaseDecision = op.ConflictDecision;
        leaseToken = op.ConflictLeaseToken;
        index = item;
        found = TRUE;
        ConflictWorkerState = ccwpExecuting;
        break;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return found;
}

BOOL COperations::LeaseNextParallelCopy(int& index, ULONGLONG& leaseToken, int startIndex)
{
    leaseToken = 0;
    HANDLES(EnterCriticalSection(&ConflictCS));
    BOOL found = FALSE;
    for (int item = 0; item < Count; ++item)
    {
        // startIndex is only a fairness hint; it must never exclude an older ready item.
        if (!IsConflictItemReadyLocked(item)) continue;
        COperation& op = At(item);
        if (op.Opcode != ocCopyFile || op.ConflictIsFinalizer || op.ScannedTargetRevision.attributes ||
            (op.ConflictState != cmisReady && op.ConflictState != cmisOverwrite)) continue;
        op.ConflictState = cmisRunning;
        op.ConflictItemState = ccipLeased;
        op.ConflictLeaseGeneration = ++NextConflictLeaseGeneration;
        op.ConflictLeaseToken = ++NextConflictLeaseToken;
        if (op.ConflictLeaseToken == 0) op.ConflictLeaseToken = ++NextConflictLeaseToken;
        op.ConflictLeaseDependencyEpoch = op.ConflictGeneration;
        op.ConflictLeaseDecision = op.ConflictDecision;
        index = item; leaseToken = op.ConflictLeaseToken; found = TRUE; break;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return found;
}

CConflictLeaseOutcome COperations::FinishParallelCopyLeaseLocked(int index, ULONGLONG leaseToken,
                                                                    CConflictLeaseOutcome outcome)
{
    if (index < 0 || index >= Count || leaseToken == 0) return ccloInvalid;
    COperation& op = At(index);
    if (op.ConflictState != cmisRunning || op.ConflictLeaseToken != leaseToken)
        return ccloInvalid;
    if (outcome == ccloCommitted &&
        (op.ConflictLeaseDependencyEpoch != op.ConflictGeneration ||
         op.ConflictLeaseDecision != op.ConflictDecision))
        outcome = ccloReblocked; // invalidate safely instead of leaving a running lease behind
    op.ConflictLeaseGeneration = 0;
    op.ConflictLeaseToken = 0;
    op.ConflictLeaseDependencyEpoch = 0;
    op.ConflictLeaseDecision = cmcdNone;
    if (outcome == ccloCommitted)
    {
        op.ConflictState = cmisDone;
        op.ConflictItemState = ccipCompleted;
    }
    else if (outcome == ccloReblocked)
    {
        op.ConflictState = cmisBlocked;
        op.ConflictItemState = ccipProbed;
        op.ConflictDecision = cmcdNone;
    }
    else
    {
        op.ConflictState = op.ConflictDecision == cmcdOverwrite ? cmisOverwrite : cmisReady;
        op.ConflictItemState = ccipReady;
        outcome = ccloReleased;
    }
    op.ConflictGeneration = ++ConflictCoordinatorGeneration;
    ++ConflictListVersion;
    return outcome;
}

BOOL COperations::CompleteParallelCopyLease(int index, ULONGLONG leaseToken, BOOL success)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    CConflictLeaseOutcome outcome = FinishParallelCopyLeaseLocked(
        index, leaseToken, success ? ccloCommitted : ccloReleased);
    HANDLES(LeaveCriticalSection(&ConflictCS));
    if (outcome != ccloInvalid) SignalConflictChanged();
    return outcome == (success ? ccloCommitted : ccloReleased);
}

CConflictLeaseOutcome COperations::ReleaseParallelCopyLease(int index, ULONGLONG leaseToken)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    CConflictLeaseOutcome outcome = FinishParallelCopyLeaseLocked(index, leaseToken, ccloReleased);
    HANDLES(LeaveCriticalSection(&ConflictCS));
    if (outcome != ccloInvalid) SignalConflictChanged();
    return outcome;
}

CConflictLeaseOutcome COperations::ReblockParallelCopyLease(int index, ULONGLONG leaseToken)
{
    CConflictLeaseOutcome outcome;
    {
        CScopedConflictLock lock(&ConflictCS);
        outcome = FinishParallelCopyLeaseLocked(index, leaseToken, ccloReblocked);
    }
    if (outcome != ccloInvalid) SignalConflictChanged();
    return outcome;
}

void COperations::MarkConflictItemSkipped(int index)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    if (index >= 0 && index < Count)
    {
        At(index).ConflictOperationSkipped = TRUE;
        for (int parent = index; parent >= 0; parent = At(parent).ConflictParent)
            At(parent).ConflictHasSkippedDescendant = TRUE;
        ConflictListVersion++;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
}

void COperations::GetConflictExecutionInfo(int index, CCopyMoveConflictDecision& decision,
                                           int& subtreeEnd, BOOL& skipCleanup)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    decision = cmcdNone;
    subtreeEnd = index;
    skipCleanup = FALSE;
    if (index >= 0 && index < Count)
    {
        const COperation& op = At(index);
        decision = op.ConflictDecision;
        subtreeEnd = op.ConflictSubtreeEnd;
        skipCleanup = op.ConflictHasSkippedDescendant;
        for (int parent = op.ConflictParent; parent >= 0; parent = At(parent).ConflictParent)
            if (At(parent).ConflictHasSkippedDescendant) skipCleanup = TRUE;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
}

void COperations::CompleteConflictItem(int index, BOOL skipped, int throughIndex)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    if (index >= 0 && index < Count)
    {
        At(index).ConflictState = cmisDone;
        At(index).ConflictItemState = ccipCompleted;
        At(index).ConflictLeaseGeneration = 0;
        At(index).ConflictLeaseToken = 0;
        At(index).ConflictLeaseDependencyEpoch = 0;
        At(index).ConflictLeaseDecision = cmcdNone;
        At(index).ConflictGeneration = ++ConflictCoordinatorGeneration;
        if (!skipped && At(index).Opcode == ocCreateDir)
            AdmitConflictSubtreeLocked(index);
        if (skipped)
        {
            At(index).ConflictOperationSkipped = TRUE;
            for (int parent = index; parent >= 0; parent = At(parent).ConflictParent)
                At(parent).ConflictHasSkippedDescendant = TRUE;
            if (index < (int)ConflictDependencies.size())
                SuppressConflictSubtreeLocked(index);
            else if (throughIndex > index)
            {
                for (int item = index + 1; item <= throughIndex && item < Count; ++item)
                {
                    At(item).ConflictState = cmisSuppressed;
                    At(item).ConflictItemState = ccipSuppressed;
                }
            }
        }
        ConflictListVersion++;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
}

// The ordinary scan may follow a link. Only capture a broker revision from
// the exact, no-follow object, and bind it to the item the scan displayed.
static void CaptureScannedOverwriteRevision(const std::wstring& path, const BY_HANDLE_FILE_INFORMATION& observed,
                                            Uac::ArchiveRevision& revision)
{
    HANDLE file = HANDLES_Q(CreateFileW(path.c_str(), FILE_READ_ATTRIBUTES,
                                        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                        OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    if (file == INVALID_HANDLE_VALUE)
        return;
    BY_HANDLE_FILE_INFORMATION current;
    if (GetFileInformationByHandle(file, &current) &&
        current.dwVolumeSerialNumber == observed.dwVolumeSerialNumber &&
        current.nFileIndexHigh == observed.nFileIndexHigh && current.nFileIndexLow == observed.nFileIndexLow &&
        current.dwFileAttributes == observed.dwFileAttributes &&
        current.nFileSizeHigh == observed.nFileSizeHigh && current.nFileSizeLow == observed.nFileSizeLow &&
        CompareFileTime(&current.ftLastWriteTime, &observed.ftLastWriteTime) == 0)
        Uac::CaptureOverwriteRevision(file, revision);
    HANDLES(CloseHandle(file));
}

BOOL COperations::RevalidateConflictItem(int index, CCopyMoveConflictType& conflictType)
{
    conflictType = cmctNone;
    HANDLES(EnterCriticalSection(&ConflictCS));
    BOOL valid = FALSE;
    bool refreshRevision = false;
    if (index >= 0 && index < Count)
    {
        COperation& op = At(index);
        conflictType = op.ConflictType;
        std::wstring target = GetParallelCopyPathW(&op, FALSE);
        if (!target.empty())
        {
            target = SalPathAddExtendedPrefixW(target.c_str());
            HANDLE file = HANDLES_Q(CreateFileW(target.c_str(), FILE_READ_ATTRIBUTES,
                                                FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                                NULL, OPEN_EXISTING,
                                                op.ScannedTargetRevision.attributes ? FILE_FLAG_OPEN_REPARSE_POINT :
                                                op.ConflictType == cmctDirectoryExists ? FILE_FLAG_BACKUP_SEMANTICS : 0, NULL));
            if (file != INVALID_HANDLE_VALUE)
            {
                BY_HANDLE_FILE_INFORMATION info;
                valid = GetFileInformationByHandle(file, &info) && op.ScannedTargetExisted &&
                        (!op.ScannedTargetIdentityValid ||
                         info.dwVolumeSerialNumber == op.ScannedTargetVolumeSerial &&
                         (((ULONGLONG)info.nFileIndexHigh << 32) | info.nFileIndexLow) == op.ScannedTargetFileIndex) &&
                        info.dwFileAttributes == op.ScannedTargetAttributes &&
                        (((ULONGLONG)info.nFileSizeHigh << 32) | info.nFileSizeLow) == op.ScannedTargetSize &&
                        CompareFileTime(&info.ftLastWriteTime, &op.ScannedTargetWriteTime) == 0;
                // A recorded no-follow revision also has to match before an
                // injected Scan Ahead decision can reach a broker overwrite.
                if (valid && op.ScannedTargetRevision.attributes)
                {
                    Uac::ArchiveRevision current;
                    valid = Uac::CaptureOverwriteRevision(file, current) &&
                            Uac::SameFileRevision(op.ScannedTargetRevision, current);
                }
                HANDLES(CloseHandle(file));
            }
            else if (GetLastError() == ERROR_FILE_NOT_FOUND || GetLastError() == ERROR_PATH_NOT_FOUND)
            {
                op.ConflictDecision = cmcdNone;
                op.ConflictType = cmctNone;
                conflictType = cmctNone;
                op.ScannedTargetRevision = {};
                op.ConflictState = cmisRunning;
                valid = TRUE;
            }
        }
        refreshRevision = !valid && op.ScannedTargetRevision.attributes;
        if (!valid && !refreshRevision)
        {
            op.ConflictDecision = cmcdNone;
            op.ConflictState = cmisConflict;
            op.ConflictItemState = ccipAwaitingDecision;
            DeferredConflictCount++;
        }
        ConflictListVersion++;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
    if (refreshRevision)
        RequeueChangedConflictItem(index);
    return valid;
}

BOOL COperations::RevalidatePreparedConflictAncestors(int index)
{
    std::vector<int> ancestors;
    {
        CScopedConflictLock lock(&ConflictCS);
        if (index >= 0 && index < Count && index < (int)ConflictDependencies.size())
            for (int parent = ConflictDependencies[index].Parent; parent >= 0;
                 parent = ConflictDependencies[parent].Parent)
                if (At(parent).Opcode == ocCreateDir &&
                    (At(parent).ConflictDirectoryPrepared || At(parent).ConflictState != cmisDone))
                    ancestors.push_back(parent);
    }

    for (std::vector<int>::reverse_iterator item = ancestors.rbegin(); item != ancestors.rend(); ++item)
    {
        DWORD expectedVolume;
        ULONGLONG expectedIndex;
        BOOL expectedIdentity;
        std::wstring target;
        BOOL prepared;
        {
            CScopedConflictLock lock(&ConflictCS);
            prepared = IsPreparedParentDirectoryLocked(*item);
            expectedVolume = At(*item).ScannedTargetVolumeSerial;
            expectedIndex = At(*item).ScannedTargetFileIndex;
            expectedIdentity = At(*item).ScannedTargetIdentityValid;
            target = GetParallelCopyPathW(&At(*item), FALSE);
        }
        if (!target.empty()) target = SalPathAddExtendedPrefixW(target.c_str());
        HANDLE directory = prepared && expectedIdentity && !target.empty() ?
            HANDLES_Q(CreateFileW(target.c_str(), FILE_READ_ATTRIBUTES,
                                  FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                  NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL)) :
            INVALID_HANDLE_VALUE;
        BY_HANDLE_FILE_INFORMATION info;
        const BOOL unchanged = directory != INVALID_HANDLE_VALUE &&
            GetFileInformationByHandle(directory, &info) &&
            (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 &&
            info.dwVolumeSerialNumber == expectedVolume &&
            (((ULONGLONG)info.nFileIndexHigh << 32) | info.nFileIndexLow) == expectedIndex;
        if (directory != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(directory));
        if (!unchanged)
        {
            ULONGLONG leaseToken = 0;
            {
                CScopedConflictLock lock(&ConflictCS);
                if (index >= 0 && index < Count) leaseToken = At(index).ConflictLeaseToken;
            }
            RequeueChangedConflictItem(*item);
            if (leaseToken != 0) ReblockParallelCopyLease(index, leaseToken);
            return FALSE;
        }
    }
    return TRUE;
}

// Discard the old decision and refresh ordinary and broker revision data when
// the target observed by Scan Ahead can no longer be used.
void COperations::RequeueChangedConflictItem(int index)
{
    if (index < 0 || index >= Count) return;
    COperation& operation = At(index);
    std::wstring target = GetParallelCopyPathW(&operation, FALSE);
    if (!target.empty()) target = SalPathAddExtendedPrefixW(target.c_str());
    DWORD attributes = INVALID_FILE_ATTRIBUTES;
    ULONGLONG size = 0;
    FILETIME writeTime = {};
    DWORD volumeSerial = 0;
    ULONGLONG fileIndex = 0;
    BOOL identityValid = FALSE;
    Uac::ArchiveRevision revision;
    HANDLE targetHandle = target.empty() ? INVALID_HANDLE_VALUE :
        HANDLES_Q(CreateFileW(target.c_str(), FILE_READ_ATTRIBUTES,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL));
    if (targetHandle != INVALID_HANDLE_VALUE)
    {
        BY_HANDLE_FILE_INFORMATION info;
        if (GetFileInformationByHandle(targetHandle, &info))
        {
            attributes = info.dwFileAttributes;
            size = ((ULONGLONG)info.nFileSizeHigh << 32) | info.nFileSizeLow;
            writeTime = info.ftLastWriteTime;
            volumeSerial = info.dwVolumeSerialNumber;
            fileIndex = ((ULONGLONG)info.nFileIndexHigh << 32) | info.nFileIndexLow;
            identityValid = TRUE;
            if ((operation.OpFlags & OPFL_UAC_TRANSFER_ELIGIBLE) && operation.Opcode == ocCopyFile)
                CaptureScannedOverwriteRevision(target, info, revision);
        }
        HANDLES(CloseHandle(targetHandle));
    }

    CScopedConflictLock lock(&ConflictCS);
    COperation& op = At(index);
    RetractConflictSubtreeLocked(index);
    op.ConflictGeneration = ++ConflictCoordinatorGeneration;
    op.ConflictDecision = cmcdNone;
    op.ScannedTargetAttributes = attributes;
    op.ScannedTargetSize = size;
    op.ScannedTargetWriteTime = writeTime;
    op.ScannedTargetVolumeSerial = volumeSerial;
    op.ScannedTargetFileIndex = fileIndex;
    op.ScannedTargetIdentityValid = identityValid;
    op.ScannedTargetExisted = identityValid;
    op.ScannedTargetRevision = revision;
    if (!identityValid)
    {
        op.ConflictType = cmctNone;
        op.ConflictState = cmisReady;
    }
    else
    {
        op.ConflictType = op.Opcode == ocCreateDir ?
            ((attributes & FILE_ATTRIBUTE_DIRECTORY) != 0 ? cmctDirectoryExists : cmctTypeMismatch) :
            ((attributes & FILE_ATTRIBUTE_DIRECTORY) != 0 ? cmctTypeMismatch : cmctFileExists);
        op.ConflictState = cmisConflict;
        op.ConflictItemState = ccipAwaitingDecision;
        DeferredConflictCount++;
    }
    ConflictListVersion++;
}

void COperations::MarkConflictDirectoryPrepared(int index, BOOL created, DWORD volumeSerial,
                                                 ULONGLONG fileIndex)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    if (index >= 0 && index < Count && At(index).Opcode == ocCreateDir)
    {
        COperation& op = At(index);
        op.ConflictDirectoryPrepared = TRUE;
        op.ConflictPreparedCreated = created;
        op.ScannedTargetExisted = TRUE;
        op.ScannedTargetIdentityValid = TRUE;
        op.ScannedTargetVolumeSerial = volumeSerial;
        op.ScannedTargetFileIndex = fileIndex;
        op.ScannedTargetAttributes = FILE_ATTRIBUTE_DIRECTORY;
        op.ConflictGeneration = ++ConflictCoordinatorGeneration;
        AdmitConflictSubtreeLocked(index);
        ++ConflictListVersion;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
    SignalConflictChanged();
}

void COperations::RollbackConflictDirectoryPrepared(int index, BOOL removed)
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    if (index >= 0 && index < Count && At(index).Opcode == ocCreateDir)
    {
        COperation& op = At(index);
        if (removed)
        {
            op.ConflictDirectoryPrepared = FALSE;
            op.ConflictPreparedCreated = FALSE;
            op.ScannedTargetExisted = FALSE;
            op.ScannedTargetIdentityValid = FALSE;
            RetractConflictSubtreeLocked(index);
        }
        // If identity-safe removal failed, committed children may own the directory.
        // Keep/adopt it as prepared so coordinator state remains physically truthful.
        op.ConflictGeneration = ++ConflictCoordinatorGeneration;
        ++ConflictListVersion;
    }
    HANDLES(LeaveCriticalSection(&ConflictCS));
    SignalConflictChanged();
}

BOOL COperations::ValidateParallelCopyLeaseForSideEffect(int index, ULONGLONG leaseToken)
{
    BOOL valid;
    {
        CScopedConflictLock lock(&ConflictCS);
        valid = index >= 0 && index < Count && leaseToken != 0 &&
                At(index).ConflictState == cmisRunning &&
                At(index).ConflictLeaseToken == leaseToken &&
                At(index).ConflictLeaseDependencyEpoch == At(index).ConflictGeneration &&
                At(index).ConflictLeaseDecision == At(index).ConflictDecision &&
                AreConflictAncestorsPreparedLocked(index);
    }
    if (!valid) ReblockParallelCopyLease(index, leaseToken);
    return valid && RevalidatePreparedConflictAncestors(index);
}

void COperations::GetConflictCoordinatorSnapshot(CConflictCoordinatorSnapshot& snapshot)
{
    memset(&snapshot, 0, sizeof(snapshot));
    HANDLES(EnterCriticalSection(&ConflictCS));
    snapshot.ScannerPhase = ConflictScannerState;
    snapshot.WorkerPhase = ConflictWorkerState;
    snapshot.Generation = ConflictCoordinatorGeneration;
    for (int index = 0; index < Count; ++index)
    {
        switch (At(index).ConflictState)
        {
        case cmisUnscanned: ++snapshot.Unscanned; break;
        case cmisBlocked: ++snapshot.Blocked; break;
        case cmisConflict: ++snapshot.Pending; break;
        case cmisReady: case cmisOverwrite: case cmisSkip: ++snapshot.Ready; break;
        case cmisRunning: ++snapshot.Running; break;
        case cmisDone: case cmisSuppressed: ++snapshot.Terminal; break;
        }
    }
    snapshot.Complete = ConflictScannerState == ccspFinished &&
                        snapshot.Unscanned == 0 && snapshot.Blocked == 0 &&
                        snapshot.Pending == 0 && snapshot.Ready == 0 &&
                        snapshot.Running == 0 && snapshot.Terminal == Count;
    HANDLES(LeaveCriticalSection(&ConflictCS));
}

BOOL COperations::IsConflictCoordinatorComplete()
{
    CConflictCoordinatorSnapshot snapshot;
    GetConflictCoordinatorSnapshot(snapshot);
    return snapshot.Complete;
}

BOOL COperations::HasReadySerialConflictWork()
{
    HANDLES(EnterCriticalSection(&ConflictCS));
    BOOL found = FALSE;
    for (int index = 0; index < Count && !found; ++index)
        if (IsConflictItemReadyLocked(index) &&
            (At(index).Opcode != ocCopyFile || At(index).ConflictState == cmisSkip ||
             At(index).ConflictIsFinalizer || At(index).ScannedTargetRevision.attributes || !CanUseParallelCopy(this, &At(index))))
            found = TRUE;
    HANDLES(LeaveCriticalSection(&ConflictCS));
    return found;
}

void COperations::SetProgressSize(const CQuadWord& pSize)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        ProgressSize = pSize;
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

void COperations::GetStatus(CQuadWord* transferredFileSize, CQuadWord* transferSpeed,
                            CQuadWord* progressSize, CQuadWord* progressSpeed,
                            BOOL* useSpeedLimit, DWORD* speedLimit)
{
    HANDLES(EnterCriticalSection(&StatusCS));
    *transferredFileSize = TransferredFileSize;
    *progressSize = ProgressSize;
    TransferSpeedMeter.GetSpeed(transferSpeed);
    ProgressSpeedMeter.GetSpeed(progressSpeed);
    *useSpeedLimit = UseSpeedLimit;
    *speedLimit = SpeedLimit;
    HANDLES(LeaveCriticalSection(&StatusCS));
}

void COperations::InitSpeedMeters(BOOL operInProgress)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        TransferSpeedMeter.JustConnected();
        ProgressSpeedMeter.JustConnected();
        if (UseSpeedLimit)
        {
            SleepAfterWrite = -1; // compute when the first packet arrives
            LastSetupTime = GetTickCount();
            BytesTrFromLastSetup.SetUI64(0);
        }
        // after a pause, a speed limit change, or an error dialog discard the old data
        if (operInProgress)
        {
            LastFileBlockCount = 0;
            LastFileStartTime = GetTickCount();
            LastProgBufLimTestTime = GetTickCount(); // postpone the next test by a second so that we have relevant data
        }
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
}

BOOL COperations::GetTFSandProgressSize(CQuadWord* transferredFileSize, CQuadWord* progressSize)
{
    if (ShowStatus)
    {
        HANDLES(EnterCriticalSection(&StatusCS));
        *transferredFileSize = TransferredFileSize;
        *progressSize = ProgressSize;
        HANDLES(LeaveCriticalSection(&StatusCS));
    }
    return ShowStatus;
}

void COperations::SetSpeedLimit(BOOL useSpeedLimit, DWORD speedLimit)
{
    HANDLES(EnterCriticalSection(&StatusCS));
    UseSpeedLimit = useSpeedLimit;
    if (useSpeedLimit)
        ParallelCopyDisabled = TRUE;
    SpeedLimit = speedLimit;
    HANDLES(LeaveCriticalSection(&StatusCS));
}

void COperations::GetSpeedLimit(BOOL* useSpeedLimit, DWORD* speedLimit)
{
    HANDLES(EnterCriticalSection(&StatusCS));
    *useSpeedLimit = UseSpeedLimit;
    *speedLimit = SpeedLimit;
    HANDLES(LeaveCriticalSection(&StatusCS));
}

//
// ****************************************************************************
// CAsyncCopyParams
//

struct CAsyncCopyParams
{
    void* Buffers[8];         // allocated buffers of size ASYNC_COPY_BUF_SIZE bytes
    OVERLAPPED Overlapped[8]; // structures for asynchronous operations

    BOOL UseAsyncAlg; // TRUE = use the asynchronous algorithm (data must be allocated), FALSE = old synchronous algorithm (allocate nothing)

    BOOL HasFailed; // TRUE = failed to create an event for the Overlapped array, the structure is unusable

    CAsyncCopyParams();
    ~CAsyncCopyParams();

    void Init(BOOL useAsyncAlg);

    BOOL Failed() { return HasFailed; }

    DWORD GetOverlappedFlag() { return UseAsyncAlg ? FILE_FLAG_OVERLAPPED : 0; }

    OVERLAPPED* InitOverlapped(int i);                                    // zeroes and returns Overlapped[i]
    OVERLAPPED* InitOverlappedWithOffset(int i, const CQuadWord& offset); // zeroes it, sets 'offset', and returns Overlapped[i]
    OVERLAPPED* GetOverlapped(int i) { return &Overlapped[i]; }
    void SetOverlappedToEOF(int i, const CQuadWord& offset); // sets Overlapped[i] to the state after finishing asynchronous reading that detected EOF
};

CAsyncCopyParams::CAsyncCopyParams()
{
    memset(Buffers, 0, sizeof(Buffers));
    memset(Overlapped, 0, sizeof(Overlapped));
    UseAsyncAlg = FALSE;
    HasFailed = FALSE;
}

void CAsyncCopyParams::Init(BOOL useAsyncAlg)
{
    UseAsyncAlg = useAsyncAlg;
    if (UseAsyncAlg && Buffers[0] == NULL)
    {
        for (int i = 0; i < 8; i++)
        {
            Buffers[i] = malloc(ASYNC_COPY_BUF_SIZE);
            Overlapped[i].hEvent = HANDLES(CreateEvent(NULL, TRUE, FALSE, NULL));
            if (Overlapped[i].hEvent == NULL)
            {
                DWORD err = GetLastError();
                TRACE_E("Unable to create synchronization object for Copy rutine: " << GetErrorText(err));
                HasFailed = TRUE;
            }
        }
    }
}

CAsyncCopyParams::~CAsyncCopyParams()
{
    for (int i = 0; i < 8; i++)
    {
        if (Buffers[i] != NULL)
            free(Buffers[i]);
        if (Overlapped[i].hEvent != NULL)
            HANDLES(CloseHandle(Overlapped[i].hEvent));
    }
}

OVERLAPPED*
CAsyncCopyParams::InitOverlapped(int i)
{
    if (!UseAsyncAlg)
        TRACE_C("CAsyncCopyParams::InitOverlapped(): unexpected call, UseAsyncAlg is FALSE!");
    Overlapped[i].Internal = 0;
    Overlapped[i].InternalHigh = 0;
    Overlapped[i].Offset = 0;
    Overlapped[i].OffsetHigh = 0;
    // Overlapped[i].Pointer = 0;  // this is a union, Pointer overlaps with Offset and OffsetHigh
    return &Overlapped[i];
}

OVERLAPPED*
CAsyncCopyParams::InitOverlappedWithOffset(int i, const CQuadWord& offset)
{
    if (!UseAsyncAlg)
        TRACE_C("CAsyncCopyParams::InitOverlappedWithOffset(): unexpected call, UseAsyncAlg is FALSE!");
    Overlapped[i].Internal = 0;
    Overlapped[i].InternalHigh = 0;
    Overlapped[i].Offset = offset.LoDWord;
    Overlapped[i].OffsetHigh = offset.HiDWord;
    // Overlapped[i].Pointer = 0;  // this is a union, Pointer overlaps with Offset and OffsetHigh
    return &Overlapped[i];
}

void CAsyncCopyParams::SetOverlappedToEOF(int i, const CQuadWord& offset)
{
    if (!UseAsyncAlg)
        TRACE_C("CAsyncCopyParams::SetOverlappedToEOF(): unexpected call, UseAsyncAlg is FALSE!");
    Overlapped[i].Internal = 0xC0000011 /* STATUS_END_OF_FILE */; // NTSTATUS code equivalent to system error code ERROR_HANDLE_EOF
    Overlapped[i].InternalHigh = 0;
    Overlapped[i].Offset = offset.LoDWord;
    Overlapped[i].OffsetHigh = offset.HiDWord;
    // Overlapped[i].Pointer = 0;  // this is a union, Pointer overlaps with Offset and OffsetHigh
    SetEvent(Overlapped[i].hEvent);
}

// **********************************************************************************

BOOL HaveWriteOwnerRight = FALSE; // does the process have the WRITE_OWNER right?

void InitWorker()
{
    if (NtDLL != NULL) // "always true"
    {
        DynNtQueryInformationFile = (NTQUERYINFORMATIONFILE)GetProcAddress(NtDLL, "NtQueryInformationFile"); // has no header
        DynNtFsControlFile = (NTFSCONTROLFILE)GetProcAddress(NtDLL, "NtFsControlFile");                      // has no header
    }
    InitStorageResourceCache();
}

void ReleaseWorker()
{
    DynNtQueryInformationFile = NULL;
    DynNtFsControlFile = NULL;
    ReleaseStorageResourceCache();
}

struct CWorkerData
{
    COperations* Script;
    HWND HProgressDlg;
    void* Buffer;
    BOOL BufferIsAllocated;
    DWORD ClearReadonlyMask;
    CConvertData* ConvertData;
    HANDLE WContinue;

    HANDLE WorkerNotSuspended;
    HANDLE CancelWorkerEvent;
    BOOL* CancelWorker;
    int* OperationProgress;
    int* SummaryProgress;
};

struct CProgressDlgData
{
    HANDLE WorkerNotSuspended;
    BOOL* CancelWorker;
    HANDLE CancelWorkerEvent;
    // Keep approved helper jobs with this operation so compatible items reuse
    // the same scoped session and teardown closes every connection.
    std::list<Uac::TransferJobSession> TransferJobs;
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    // These sessions and deferred consents are used by the standalone lab path.
    std::list<Uac::ThinCopySession> ThinCopyJobs;
    // Consent, not a broker job: valid only for the displayed exact batch
    // scope and consumed before attempting another broker launch.
    std::optional<Uac::TransferJobScope> PendingThinConsent;
#endif
    struct TreeMerge
    {
        Uac::PreparedTransfer Request;
        std::string Source, Target;
    };
    std::optional<TreeMerge> PendingTreeMerge;
    int* OperationProgress;
    int* SummaryProgress;
    BOOL AsyncProgressPublication;

    BOOL OverwriteAll; // keeps the state of automatic overwriting of the target with the source
    BOOL OverwriteHiddenAll;
    BOOL DeleteHiddenAll;
    BOOL EncryptSystemAll;
    BOOL DirOverwriteAll;
    BOOL FileOutLossEncrAll;
    BOOL DirCrLossEncrAll;
    BOOL ConflictDecisionInjected;
    CCopyMoveConflictType InjectedConflictType;
    DWORD InjectedTargetVolumeSerial;
    ULONGLONG InjectedTargetFileIndex;
    BOOL InjectedTargetIdentityValid;
    BOOL ConflictTargetChanged;

    BOOL SkipAllFileWrite; // has the Skip All button already been used?
    BOOL SkipAllFileRead;
    BOOL SkipAllOverwrite;
    BOOL SkipAllSystemOrHidden;
    BOOL SkipAllFileOpenIn;
    BOOL SkipAllFileOpenOut;
    BOOL SkipAllOverwriteErr;
    BOOL SkipAllMoveErrors;
    BOOL SkipAllDeleteErr;
    BOOL SkipAllDirCreate;
    BOOL SkipAllDirCreateErr;
    BOOL SkipAllChangeAttrs;
    BOOL SkipAllEncryptSystem;
    BOOL SkipAllFileADSOpenIn;
    BOOL SkipAllFileADSOpenOut;
    BOOL SkipAllGetFileTime;
    BOOL SkipAllSetFileTime;
    BOOL SkipAllFileADSRead;
    BOOL SkipAllFileADSWrite;
    BOOL SkipAllDirOver;
    BOOL SkipAllFileOutLossEncr;
    BOOL SkipAllDirCrLossEncr;

    BOOL IgnoreAllADSReadErr;
    BOOL IgnoreAllADSOpenOutErr;
    BOOL IgnoreAllGetFileTimeErr;
    BOOL IgnoreAllSetFileTimeErr;
    BOOL IgnoreAllSetAttrsErr;
    BOOL IgnoreAllCopyPermErr;
    BOOL IgnoreAllCopyDirTimeErr;

    int CnfrmFileOver; // local copy of the Salamander configuration
    int CnfrmDirOver;
    int CnfrmSHFileOver;
    int CnfrmSHFileDel;
    int UseRecycleBin;
    CMaskGroup RecycleMasks;

    BOOL PrepareRecycleMasks(int& errorPos)
    {
        return RecycleMasks.PrepareMasks(errorPos);
    }

    BOOL AgreeRecycleMasks(const char* fileName, const char* fileExt)
    {
        return RecycleMasks.AgreeMasks(fileName, fileExt);
    }
};

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
enum class ThinOpenPhase { Initial, Retry, Probe };

// A successful FILE_CREATE starts a new target lifetime even if this worker
// previously transferred data before COPY_AGAIN. Retry and overwrite do not
// establish the same fresh-object guarantee.
static void ThinCopyAcceptedTarget(bool& transferStarted, Uac::ThinOpenKind kind)
{
    if (kind == Uac::ThinOpenKind::TargetCreate)
        transferStarted = false;
}

// One operation keeps its reviewed identities; sessions live with the batch.
// The ordinary worker remains responsible for every byte of file I/O.
struct CThinCopyWorker
{
    COperation& operation;
    COperations& script;
    CProgressDlgData& dialog;
    HWND progress;
    HANDLE* sourceHandle;
    std::unique_ptr<Uac::PreparedTransfer> request;
    Uac::ThinCopySession* session = nullptr;
    Uac::ThinCopySession plannedSession;
    std::shared_ptr<COperations::ThinCopyPlanAnchor> claimedAnchor;
    bool plannedTaken = false;
    int exceptionsAtEntry = std::uncaught_exceptions();
    Uac::MoveFileIdentity target{}, earlierSource{};
    bool active = false;
    bool earlierSourceRequired = false;
    bool earlierSourceKnown = false;
    bool sourceContinuityLost = false;
    // Remains true once a broker operation may have started. The sole reset
    // is an explicitly reported pre-probe failure on the first attempt.
    bool scopeMayHaveStarted = false;
    bool pendingConsent = false;
    bool batchScopeApproved = false;
    bool brokerHandleDelivered = false;
    bool targetContinuityLost = false;
    bool targetKnown = false;
    bool targetCreatedByBroker = false;
    // Existing targets remain under the worker's ordinary token; this does
    // not authorize mutation of a broker-created or uncertain target.
    bool nativeTargetOverwrite = false;
    bool nativeTargetCreated = false;
    bool dataTransferStarted = false;
    bool suppressLocalCleanup = false;
    bool cleanupUncertain = false;
    bool sourceVerified = false;
    bool terminal = false;
    bool scanProbeError = false;
    // Test-only injection state belongs to the item, not the whole process.
    bool labSourceOpenDenied = false;
    bool labTargetOpenDenied = false;

    CThinCopyWorker(COperation& op, COperations& batch, CProgressDlgData& data, HWND owner, HANDLE* source)
        : operation(op), script(batch), dialog(data), progress(owner), sourceHandle(source) {}

    ~CThinCopyWorker()
    {
        const bool samePlan = claimedAnchor && script.CopySource && script.CopySource->ThinAnchor == claimedAnchor;
        if (plannedTaken)
        {
            // A retained target or stack unwinding cannot leave a live job
            // for a later item. Closing it does not revoke host file handles.
            if (targetCreatedByBroker || cleanupUncertain || std::uncaught_exceptions() > exceptionsAtEntry)
                plannedSession.Close();
            auto returned = plannedSession.ReturnPlanned();
            if (samePlan && !script.CopySource->Session)
                script.CopySource->Session = std::move(returned);
            else
            {
                // Preserve any unexpected new owner and stop the batch; the
                // checked-out job is destroyed instead of being misassigned.
                if (returned && returned->IsOpen()) returned->Close();
                if (dialog.CancelWorker) *dialog.CancelWorker = TRUE;
                if (dialog.CancelWorkerEvent) SetEvent(dialog.CancelWorkerEvent);
            }
        }
        if (claimedAnchor)
            InterlockedExchange(&claimedAnchor->Claim, 0);
    }

    bool ClaimPlan()
    {
        if (!script.CopySource) return true;
        auto* plan = &*script.CopySource;
        auto anchor = plan->ThinAnchor;
        if (!anchor)
        {
            SetLastError(ERROR_INVALID_DATA);
            return false;
        }
        if (InterlockedCompareExchange(&anchor->Claim, 1, 0) != 0)
        {
            SetLastError(ERROR_BUSY);
            return false;
        }
        claimedAnchor = std::move(anchor);
        return true;
    }

    bool PlanAvailableForOriginal() const
    {
        if (!script.CopySource) return true;
        const auto anchor = script.CopySource->ThinAnchor;
        if (!anchor)
        {
            SetLastError(ERROR_INVALID_DATA);
            return false;
        }
        if (InterlockedCompareExchange(&anchor->Claim, 0, 0) != 0)
        {
            SetLastError(ERROR_BUSY);
            return false;
        }
        return true;
    }

    bool Configure(bool isMove, bool copyADS, bool encrypted);
    bool SourceContinuityAllowsElevation() const;
    bool TargetContinuityAllowsElevation() const;
    bool EnsurePrepared();
    HANDLE Open(Uac::ThinOpenKind kind, bool overlapped);
    bool CancelBeforeElevation();
    bool WaitBeforeElevation();
    DWORD WaitTransferResume() const;
    HANDLE CancelReceivedHandle(Uac::ThinOpenKind kind, HANDLE received, DWORD reason = ERROR_CANCELLED);
    bool RememberSource(HANDLE file, bool force = false);
    void RememberTarget(HANDLE file, bool force = false);
    bool ValidateRetriedTarget(HANDLE file);
    bool Scoped() const { return active && session != nullptr && scopeMayHaveStarted; }
    DWORD CheckTransferConnection() const
    {
        const DWORD previousError = GetLastError();
        const DWORD result = Scoped() && brokerHandleDelivered ? session->CheckTransport() : ERROR_SUCCESS;
        if (result == ERROR_SUCCESS) SetLastError(previousError);
        return result;
    }
    bool CheckCompletionConnection(int caption)
    {
        const DWORD error = CheckTransferConnection();
        if (error == ERROR_SUCCESS) return true;
        ReportTransferLoss(error, caption);
        return false;
    }
    bool WaitCompletionResume(int caption)
    {
        const DWORD error = WaitTransferResume();
        if (error == ERROR_SUCCESS) return true;
        if (error != ERROR_CANCELLED) ReportTransferLoss(error, caption);
        return false;
    }
    bool NativeOverwrite() const { return nativeTargetOverwrite && !targetCreatedByBroker && !cleanupUncertain && !suppressLocalCleanup; }
    bool NativeTarget() const { return !targetCreatedByBroker && (nativeTargetCreated || NativeOverwrite()); }
    bool ScopedTarget() const { return Scoped() && !NativeTarget(); }
    bool ReportTargetFailure(DWORD error, int caption = IDS_ERRORDELETINGFILE);
    bool ReportTransferLoss(DWORD error, int caption);
    bool CloseScopedTarget(HANDLE& file);
    bool RefuseUnsafeTargetCleanup();
    bool DiscardTarget();
    void ReleaseTargetPin();
};

// Called only before data transfer on the still-open target created for this
// item. Verify the reset instead of deleting and reopening its pathname.
static bool ThinCopyResetFailedPreallocation(HANDLE file)
{
    LARGE_INTEGER zero{}, position{}, size{};
    if (!SetFilePointerEx(file, zero, &position, FILE_BEGIN)) return false;
    if (position.QuadPart != 0) { SetLastError(ERROR_INVALID_DATA); return false; }
    if (!SetEndOfFile(file) || !GetFileSizeEx(file, &size)) return false;
    if (size.QuadPart != 0) { SetLastError(ERROR_INVALID_DATA); return false; }
    if (!SetFilePointerEx(file, zero, &position, FILE_CURRENT)) return false;
    if (position.QuadPart != 0) { SetLastError(ERROR_INVALID_DATA); return false; }
    return true;
}

static void ThinCopyTestSignalPreserve(const wchar_t* variable);

DWORD CThinCopyWorker::WaitTransferResume() const
{
    const DWORD saved = GetLastError();
    if (!Scoped() || !brokerHandleDelivered)
    {
        WaitForSingleObject(dialog.WorkerNotSuspended, INFINITE);
        SetLastError(saved);
        return ERROR_SUCCESS;
    }
    for (;;)
    {
        const DWORD wait = WaitForSingleObject(dialog.WorkerNotSuspended, 200);
        const DWORD waitError = wait == WAIT_FAILED ? GetLastError() : ERROR_GEN_FAILURE;
        const DWORD error = CheckTransferConnection();
        if (error != ERROR_SUCCESS) return error;
        if (*dialog.CancelWorker) return ERROR_CANCELLED;
        if (wait != WAIT_OBJECT_0 && wait != WAIT_TIMEOUT)
            return waitError ? waitError : ERROR_GEN_FAILURE;
        if (wait == WAIT_OBJECT_0)
        {
            SetLastError(saved);
            return ERROR_SUCCESS;
        }
    }
}

bool CThinCopyWorker::CancelBeforeElevation()
{
    const DWORD savedError = GetLastError();
    const bool cancelled = *dialog.CancelWorker ||
        (dialog.CancelWorkerEvent && WaitForSingleObject(dialog.CancelWorkerEvent, 0) == WAIT_OBJECT_0);
    if (!cancelled)
    {
        SetLastError(savedError);
        return false;
    }
    terminal = true;
    SetLastError(ERROR_CANCELLED);
    return true;
}

bool CThinCopyWorker::WaitBeforeElevation()
{
    const DWORD savedError = GetLastError();
    if (CancelBeforeElevation())
        return false;
    // These events belong to the native progress worker. Without both,
    // neither a paused job nor cancellation can be observed safely.
    if (!dialog.CancelWorkerEvent || !dialog.WorkerNotSuspended)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return false;
    }
    const HANDLE events[] = {dialog.CancelWorkerEvent, dialog.WorkerNotSuspended};
    const DWORD wait = WaitForMultipleObjects(2, events, FALSE, INFINITE);
    if (wait == WAIT_OBJECT_0)
    {
        terminal = true;
        SetLastError(ERROR_CANCELLED);
        return false;
    }
    if (wait != WAIT_OBJECT_0 + 1)
    {
        if (wait != WAIT_FAILED)
            SetLastError(ERROR_GEN_FAILURE);
        return false;
    }
    // Cancel may be signalled alongside resume or just after the wait.
    if (CancelBeforeElevation())
        return false;
    SetLastError(savedError);
    return true;
}

static HANDLE ThinCopyOpened(CThinCopyWorker* context, HANDLE local, Uac::ThinOpenKind kind,
                             bool overlapped, ThinOpenPhase phase)
{
    // LastError is part of the original worker's error flow, including a
    // successful CREATE_NEW followed by its legacy encryption checks.
    const DWORD error = GetLastError();
    if (!context)
        return local;
    if (context->active && kind == Uac::ThinOpenKind::TargetCreate)
        context->nativeTargetCreated = local != INVALID_HANDLE_VALUE;
    if (local != INVALID_HANDLE_VALUE)
    {
        if (kind == Uac::ThinOpenKind::Source)
        {
            // Keep the original identity even if a query temporarily fails.
            // Retry can query a fresh handle; it cannot adopt a replacement.
            const bool identified = context->RememberSource(local, context->earlierSourceRequired);
            // Once an elevated scope exists, even an ordinary reopening must
            // not switch the worker to a different same-named object.
            if (context->active && (context->request || context->session) &&
                (!identified || !context->sourceVerified))
            {
                const DWORD identityError = identified ? ERROR_FILE_INVALID : GetLastError();
                HANDLES(CloseHandle(local));
                SetLastError(identityError ? identityError : ERROR_GEN_FAILURE);
                return INVALID_HANDLE_VALUE;
            }
        }
        if (kind == Uac::ThinOpenKind::TargetCreate)
            context->RememberTarget(local);
        if (kind == Uac::ThinOpenKind::TargetRetry && context->active && !context->Scoped())
        {
            if ((context->request || context->session) && !context->ValidateRetriedTarget(local))
            {
                const DWORD identityError = GetLastError();
                HANDLES(CloseHandle(local));
                SetLastError(identityError ? identityError : ERROR_GEN_FAILURE);
                return INVALID_HANDLE_VALUE;
            }
            context->RememberTarget(local, true);
        }
        if (kind == Uac::ThinOpenKind::TargetRetry && context->Scoped() &&
            !context->ValidateRetriedTarget(local))
        {
            const DWORD identityError = GetLastError();
            HANDLES(CloseHandle(local));
            SetLastError(identityError ? identityError : ERROR_GEN_FAILURE);
            return INVALID_HANDLE_VALUE;
        }
        SetLastError(error);
        return local;
    }
    const bool listedSource = kind == Uac::ThinOpenKind::Source &&
        (context->operation.OpFlags & OPFL_UAC_TRANSFER_SOURCE) &&
        (error == ERROR_PATH_NOT_FOUND || error == ERROR_FILE_NOT_FOUND);
    if (context->active && (error == ERROR_ACCESS_DENIED || listedSource))
    {
        if (context->CancelBeforeElevation())
            return INVALID_HANDLE_VALUE;
        if (phase == ThinOpenPhase::Initial &&
            ((kind == Uac::ThinOpenKind::Source && context->dialog.SkipAllFileOpenIn) ||
             ((kind == Uac::ThinOpenKind::TargetCreate || kind == Uac::ThinOpenKind::TargetOverwrite) && context->dialog.SkipAllFileOpenOut)))
        {
            // Let the ordinary open-error handler account for this skipped
            // item. Do not close or alter an already approved batch session.
            SetLastError(error);
            return INVALID_HANDLE_VALUE;
        }
        HANDLE elevated = context->Open(kind, overlapped);
        if (elevated != INVALID_HANDLE_VALUE && kind == Uac::ThinOpenKind::Source)
        {
            const bool identified = context->RememberSource(elevated);
            if (!identified || !context->sourceVerified)
            {
                const DWORD identityError = identified ? ERROR_FILE_INVALID : GetLastError();
                CloseHandle(elevated);
                SetLastError(identityError ? identityError : ERROR_GEN_FAILURE);
                return INVALID_HANDLE_VALUE;
            }
        }
        if (elevated != INVALID_HANDLE_VALUE && kind != Uac::ThinOpenKind::TargetCreate)
        {
            const DWORD openError = GetLastError();
            HANDLES_ADD_EX(__otQuiet, TRUE, __htFile, __hoCreateFile, elevated, openError, TRUE);
            SetLastError(openError);
        }
        if (elevated != INVALID_HANDLE_VALUE)
        {
            if (kind == Uac::ThinOpenKind::Source)
                ThinCopyTestSignalPreserve(L"SAM_UAC_TEST_SOURCE_GRANTED_EVENT");
            else if (kind == Uac::ThinOpenKind::TargetCreate || kind == Uac::ThinOpenKind::TargetOverwrite)
                ThinCopyTestSignalPreserve(L"SAM_UAC_TEST_TARGET_GRANTED_EVENT");
        }
        return elevated;
    }
    SetLastError(error);
    return INVALID_HANDLE_VALUE;
}
// An inaccessible target must not silently bypass the native confirmation
// for hidden or system files. Probe metadata only, with the existing scope.
static DWORD ThinCopyTargetAttributes(CThinCopyWorker* context, DWORD attributes, bool& attempted)
{
    const DWORD error = GetLastError();
    attempted = false;
    if (attributes != INVALID_FILE_ATTRIBUTES || error != ERROR_ACCESS_DENIED || !context || !context->active)
    {
        SetLastError(error);
        return attributes;
    }
    attempted = true;
    HANDLE probe = ThinCopyOpened(context, INVALID_HANDLE_VALUE, Uac::ThinOpenKind::TargetProbe,
                                  false, ThinOpenPhase::Probe);
    if (probe == INVALID_HANDLE_VALUE)
        return INVALID_FILE_ATTRIBUTES;
    BY_HANDLE_FILE_INFORMATION information{};
    const BOOL ok = GetFileInformationByHandle(probe, &information);
    const DWORD probeError = ok ? ERROR_SUCCESS : GetLastError();
    HANDLES(CloseHandle(probe));
    SetLastError(probeError);
    return ok ? information.dwFileAttributes : INVALID_FILE_ATTRIBUTES;
}

static HANDLE ThinCopyOpenRetry(CThinCopyWorker* context, bool overlapped)
{
    HANDLE file = context->Open(Uac::ThinOpenKind::TargetRetry, overlapped);
    if (file != INVALID_HANDLE_VALUE)
    {
        const DWORD openError = GetLastError();
        HANDLES_ADD_EX(__otQuiet, TRUE, __htFile, __hoCreateFile, file, openError, TRUE);
        SetLastError(openError);
    }
    return file;
}
// Only a compile-time laboratory build may inject an access denial before
// the real CreateFile expression is evaluated. Each side is injected once.
#ifdef SAM_UAC_THIN_COPY_TEST
static bool ThinCopyTestDenyOpen(CThinCopyWorker* context, bool target)
{
    if (!context || !context->active)
        return false;
    const DWORD savedError = GetLastError();
    wchar_t mode[16]{};
    const DWORD length = GetEnvironmentVariableW(L"SAM_UAC_TEST_DENY_OPEN", mode, _countof(mode));
    bool injected = false;
    wchar_t lab[2]{};
    const bool each = length && length < _countof(mode) &&
        _wcsicmp(mode, target ? L"target-each" : L"source-each") == 0 &&
        GetEnvironmentVariableW(L"SAM_UAC_THIN_UNELEVATED_TEST", lab, _countof(lab)) == 1 && lab[0] == L'1';
    if (each)
    {
        bool& denied = target ? context->labTargetOpenDenied : context->labSourceOpenDenied;
        injected = !denied;
        denied = true;
    }
    else if (length && length < _countof(mode) &&
        (_wcsicmp(mode, L"both") == 0 || _wcsicmp(mode, target ? L"target" : L"source") == 0))
    {
        static volatile LONG sourceInjected = 0;
        static volatile LONG targetInjected = 0;
        injected = InterlockedCompareExchange(target ? &targetInjected : &sourceInjected, 1, 0) == 0;
    }
    if (injected)
        ThinCopyTestSignalPreserve(target ? L"SAM_UAC_TEST_TARGET_DENIED_EVENT" :
                                           L"SAM_UAC_TEST_SOURCE_DENIED_EVENT");
    SetLastError(savedError);
    return injected;
}

// Exercise the native overwrite path with an asInvoker laboratory peer. The
// actual target remains writable by that peer; no ACL or production behavior
// is changed. Inject before CREATE_ALWAYS so the original object stays intact.
static bool ThinCopyTestDenyOverwrite(CThinCopyWorker* context)
{
    if (!context || !context->active)
        return false;
    const DWORD savedError = GetLastError();
    wchar_t lab[2]{}, enabled[2]{};
    const bool selected = GetEnvironmentVariableW(L"SAM_UAC_THIN_UNELEVATED_TEST", lab, _countof(lab)) == 1 &&
                          lab[0] == L'1' &&
                          GetEnvironmentVariableW(L"SAM_UAC_TEST_DENY_OVERWRITE", enabled, _countof(enabled)) == 1 &&
                          enabled[0] == L'1';
    static volatile LONG injected = 0;
    const bool deny = selected && InterlockedCompareExchange(&injected, 1, 0) == 0;
    if (deny)
        ThinCopyTestSignalPreserve(L"SAM_UAC_TEST_OVERWRITE_DENIED_EVENT");
    SetLastError(savedError);
    return deny;
}

// Force a retry-only denial without changing fixture ACLs: the separate
// asInvoker test peer must still be able to inspect the source fixture.
static bool ThinCopyTestDenyReopen(CThinCopyWorker* context, bool target)
{
    if (!context || !context->active)
        return false;
    wchar_t mode[16]{};
    const DWORD length = GetEnvironmentVariableW(L"SAM_UAC_TEST_DENY_REOPEN", mode, _countof(mode));
    return length && length < _countof(mode) &&
        (_wcsicmp(mode, L"both") == 0 || _wcsicmp(mode, target ? L"target" : L"source") == 0);
}

#else
static bool ThinCopyTestDenyOpen(CThinCopyWorker*, bool) { return false; }
static bool ThinCopyTestDenyOverwrite(CThinCopyWorker*) { return false; }
static bool ThinCopyTestDenyReopen(CThinCopyWorker*, bool) { return false; }
#endif

static HANDLE ThinCopyTestDeniedHandle()
{
    SetLastError(ERROR_ACCESS_DENIED);
    return INVALID_HANDLE_VALUE;
}

// A local target previously created by this worker must never be recreated
// before its captured identity has been checked. OPEN_ALWAYS could create a
// new unrelated file while masquerading as a harmless reopen.
static HANDLE ThinCopyOpenLocalRetry(CThinCopyWorker* context, bool overlapped)
{
    const auto& op = context->operation;
    return ThinCopyOpened(context,
        ThinCopyTestDenyReopen(context, true) ? ThinCopyTestDeniedHandle() :
        HANDLES_Q(CreateFileW(WorkerOperationPathW(op.TargetName, op.TargetNameWValid ? op.TargetNameW.c_str() : NULL).c_str(),
                              GENERIC_WRITE | GENERIC_READ, 0, NULL, OPEN_EXISTING,
                              FILE_FLAG_SEQUENTIAL_SCAN | (overlapped ? FILE_FLAG_OVERLAPPED : 0), NULL)),
        Uac::ThinOpenKind::TargetRetry, overlapped, ThinOpenPhase::Retry);
}

#define THIN_REMEMBER_SOURCE(ctx, file) do { if (ctx) (ctx)->RememberSource((file), true); } while (0)
#define THIN_SCOPED_TARGET(ctx) ((ctx)->ScopedTarget())
#define THIN_REMEMBER_TARGET(ctx, file) do { if (ctx) (ctx)->RememberTarget((file), true); } while (0)
#define THIN_OPEN_SOURCE(ctx, local, overlapped) ThinCopyOpened((ctx), ThinCopyTestDenyOpen((ctx), false) ? ThinCopyTestDeniedHandle() : (local), Uac::ThinOpenKind::Source, (overlapped), ThinOpenPhase::Initial)
#define THIN_OPEN_TARGET_CREATE(ctx, local, overlapped) ThinCopyOpened((ctx), (local), Uac::ThinOpenKind::TargetCreate, (overlapped), ThinOpenPhase::Initial)
#define THIN_OPEN_TARGET_OVERWRITE(ctx, local, overlapped) ThinCopyOpened((ctx), (local), Uac::ThinOpenKind::TargetOverwrite, (overlapped), ThinOpenPhase::Initial)
#define THIN_OPEN_SOURCE_RETRY(ctx, local, overlapped) ThinCopyOpened((ctx), ThinCopyTestDenyReopen((ctx), false) ? ThinCopyTestDeniedHandle() : (local), Uac::ThinOpenKind::Source, (overlapped), ThinOpenPhase::Retry)
#define THIN_OPEN_TARGET_RETRY(ctx, local, overlapped) \
    ((ctx) && (ctx)->NativeTarget() ? (local) : \
    ((ctx) && (ctx)->targetCreatedByBroker ? \
        ThinCopyOpenRetry((ctx), (overlapped)) : \
        ((ctx) && ((ctx)->request || (ctx)->session) ? ThinCopyOpenLocalRetry((ctx), (overlapped)) : \
        ThinCopyOpened((ctx), ThinCopyTestDenyReopen((ctx), true) ? ThinCopyTestDeniedHandle() : (local), Uac::ThinOpenKind::TargetRetry, (overlapped), ThinOpenPhase::Retry))))
#define THIN_OPEN_TARGET_PROBE(ctx, local) ThinCopyOpened((ctx), (local), Uac::ThinOpenKind::TargetProbe, false, ThinOpenPhase::Probe)
#define THIN_TARGET_ATTRIBUTES(ctx, local, attempted) ThinCopyTargetAttributes((ctx), (local), (attempted))
#define THIN_DELETE_TARGET(ctx, local) \
    ((ctx) && (ctx)->NativeTarget() ? (local) : \
    ((ctx) && (ctx)->suppressLocalCleanup ? (ctx)->RefuseUnsafeTargetCleanup() : \
        ((ctx) && (ctx)->targetCreatedByBroker ? (ctx)->DiscardTarget() : \
        ((ctx) && ((ctx)->request || (ctx)->session) ? (ctx)->RefuseUnsafeTargetCleanup() : (local)))))
#else
#define THIN_REMEMBER_SOURCE(ctx, file) ((void)0)
#define THIN_SCOPED_TARGET(ctx) false
#define THIN_REMEMBER_TARGET(ctx, file) ((void)0)
#define THIN_OPEN_SOURCE(ctx, local, overlapped) (local)
#define THIN_OPEN_SOURCE_RETRY(ctx, local, overlapped) (local)
#define THIN_OPEN_TARGET_CREATE(ctx, local, overlapped) (local)
#define THIN_OPEN_TARGET_OVERWRITE(ctx, local, overlapped) (local)
#define THIN_OPEN_TARGET_RETRY(ctx, local, overlapped) (local)
#define THIN_OPEN_TARGET_PROBE(ctx, local) (local)
#define THIN_TARGET_ATTRIBUTES(ctx, local, attempted) (local)
#define THIN_DELETE_TARGET(ctx, local) (local)
#endif

static BOOL ValidateInjectedTargetIdentity(COperation* operation, CProgressDlgData& dialogData);
static BOOL ValidateInjectedLegacyIdentity(COperation* operation, CProgressDlgData& dialogData)
{
    DWORD volume = 0;
    ULONGLONG index = 0;
    const std::wstring path = SalPathAddExtendedPrefixW(GetParallelCopyPathW(operation, FALSE).c_str());
    if (!GetParallelFileIdentity(path, volume, index)) return FALSE;
    const bool matches = volume == dialogData.InjectedTargetVolumeSerial && index == dialogData.InjectedTargetFileIndex;
    if (!matches) SetLastError(ERROR_FILE_INVALID);
    return matches;
}
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
static BOOL ThinValidateInjectedTarget(CThinCopyWorker* thin, COperation* operation,
                                       CProgressDlgData& dialogData, bool legacyOnly)
{
    if (thin) thin->scanProbeError = false;
    if (!dialogData.ConflictDecisionInjected || !dialogData.InjectedTargetIdentityValid) return TRUE;
    if (!legacyOnly)
    {
        SetLastError(ERROR_SUCCESS);
        if (ValidateInjectedTargetIdentity(operation, dialogData)) return TRUE;
        if (GetLastError() != ERROR_ACCESS_DENIED || !thin || !thin->active) return FALSE;
    }
    else
    {
        SetLastError(ERROR_SUCCESS);
        if (ValidateInjectedLegacyIdentity(operation, dialogData)) return TRUE;
        if (GetLastError() != ERROR_ACCESS_DENIED || !thin || !thin->active) return FALSE;
    }
    SetLastError(ERROR_ACCESS_DENIED);
    HANDLE probe = ThinCopyOpened(thin, INVALID_HANDLE_VALUE, Uac::ThinOpenKind::TargetProbe,
                                  false, ThinOpenPhase::Probe);
    if (probe == INVALID_HANDLE_VALUE)
    {
        const DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND)
        {
            SetLastError(ERROR_FILE_INVALID);
            return FALSE; // The previously observed target is gone.
        }
        thin->scanProbeError = true;
        return FALSE;
    }
    bool matches = false, read = false;
    if (!legacyOnly && operation->ScannedTargetRevision.attributes)
    {
        Uac::ArchiveRevision current{};
        read = Uac::CaptureOverwriteRevision(probe, current);
        matches = read && Uac::SameFileRevision(operation->ScannedTargetRevision, current);
    }
    else
    {
        BY_HANDLE_FILE_INFORMATION info{};
        read = GetFileInformationByHandle(probe, &info) != FALSE;
        const ULONGLONG index = (static_cast<ULONGLONG>(info.nFileIndexHigh) << 32) | info.nFileIndexLow;
        matches = read && info.dwVolumeSerialNumber == dialogData.InjectedTargetVolumeSerial &&
                  index == dialogData.InjectedTargetFileIndex;
    }
    const DWORD error = read ? ERROR_SUCCESS : GetLastError();
    HANDLES(CloseHandle(probe));
    if (!read)
    {
        thin->scanProbeError = true;
        SetLastError(error ? error : ERROR_GEN_FAILURE);
    }
    return matches;
}
#define THIN_VALIDATE_SCAN(ctx, op, dialog, legacy) ThinValidateInjectedTarget((ctx), (op), (dialog), (legacy))
#define THIN_SCAN_PROBE_ERROR(ctx) ((ctx)->scanProbeError)
#define THIN_SCAN_TERMINAL(ctx) ((ctx)->terminal)
#else
#define THIN_VALIDATE_SCAN(ctx, op, dialog, legacy) ((legacy) ? ValidateInjectedLegacyIdentity((op), (dialog)) : ValidateInjectedTargetIdentity((op), (dialog)))
#define THIN_SCAN_PROBE_ERROR(ctx) false
#define THIN_SCAN_TERMINAL(ctx) false
#endif

struct CProgressOwnedData
{
    CProgressData Data;
    char Text[1];
};

CProgressData* AllocateProgressMessage(const CProgressData& source)
{
    const char* text[4] = {source.Operation != NULL ? source.Operation : "",
                           source.Source != NULL ? source.Source : "",
                           source.Preposition != NULL ? source.Preposition : "",
                           source.Target != NULL ? source.Target : ""};
    size_t lengths[4];
    size_t textSize = 0;
    for (int index = 0; index < 4; ++index)
    {
        lengths[index] = strlen(text[index]) + 1;
        if (lengths[index] > (size_t)-1 - textSize)
            return NULL;
        textSize += lengths[index];
    }
    const size_t headerSize = sizeof(CProgressOwnedData) - sizeof(char);
    if (textSize > (size_t)-1 - headerSize)
        return NULL;
#ifdef new
#undef new
#define RESTORE_REGULAR_PROGRESS_DEBUG_NEW_MACRO
#endif
    BYTE* storage = new (std::nothrow) BYTE[headerSize + textSize];
#ifdef RESTORE_REGULAR_PROGRESS_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_REGULAR_PROGRESS_DEBUG_NEW_MACRO
#endif
    if (storage == NULL)
        return NULL;
    CProgressOwnedData* owned = reinterpret_cast<CProgressOwnedData*>(storage);
    char* next = owned->Text;
    const char** fields[4] = {&owned->Data.Operation, &owned->Data.Source,
                              &owned->Data.Preposition, &owned->Data.Target};
    for (int index = 0; index < 4; ++index)
    {
        memcpy(next, text[index], lengths[index]);
        *fields[index] = next;
        next += lengths[index];
    }
    return &owned->Data;
}

void FreeProgressMessage(CProgressData* data)
{
    delete[] reinterpret_cast<BYTE*>(data);
}

void SetProgressDialog(HWND hProgressDlg, CProgressData* data, CProgressDlgData& dlgData)
{                                                              // wait for the response; the dialog must be updated
    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
    if (!*dlgData.CancelWorker)                                // we need to stop the main thread
    {
        if (dlgData.AsyncProgressPublication)
        {
            CProgressData* posted = AllocateProgressMessage(*data);
            if (posted != NULL && !PostMessage(hProgressDlg, WM_USER_SETDIALOG,
                                               (WPARAM)posted, 3))
                FreeProgressMessage(posted);
        }
        else
            SendMessage(hProgressDlg, WM_USER_SETDIALOG, (WPARAM)data, 0);
    }
}

int CaclProg(const CQuadWord& progressCurrent, const CQuadWord& progressTotal)
{
    constexpr ULONGLONG scale = 1000;
    const ULONGLONG current = progressCurrent.Value;
    const ULONGLONG total = progressTotal.Value;
    if (!total)
        return 0;
    if (current >= total)
        return static_cast<int>(scale);
    if (current <= MAXULONGLONG / scale)
        return static_cast<int>(current * scale / total);

    // Find the greatest bar value whose rounded-up byte threshold has been reached.
    const ULONGLONG quotient = total / scale;
    const ULONGLONG remainder = total % scale;
    ULONGLONG low = 0;
    ULONGLONG high = scale;
    while (high - low > 1)
    {
        const ULONGLONG middle = (low + high) / 2;
        const ULONGLONG threshold = quotient * middle + (remainder * middle + scale - 1) / scale;
        if (current >= threshold)
            low = middle;
        else
            high = middle;
    }
    return static_cast<int>(low);
}

void SetProgress(HWND hProgressDlg, int operation, int summary, CProgressDlgData& dlgData)
{                                                              // notify about the change and continue without waiting for a reply
    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
    if (!*dlgData.CancelWorker &&
        (*dlgData.OperationProgress != operation || *dlgData.SummaryProgress != summary))
    {
        *dlgData.OperationProgress = operation;
        *dlgData.SummaryProgress = summary;
        if (dlgData.AsyncProgressPublication)
            PostMessage(hProgressDlg, WM_USER_SETDIALOG, 0, 0);
        else
            SendMessage(hProgressDlg, WM_USER_SETDIALOG, 0, 0);
    }
}

void SetProgressWithoutSuspend(HWND hProgressDlg, int operation, int summary, CProgressDlgData& dlgData)
{ // notify about the change and continue without waiting for a reply
    if (!*dlgData.CancelWorker &&
        (*dlgData.OperationProgress != operation || *dlgData.SummaryProgress != summary))
    {
        *dlgData.OperationProgress = operation;
        *dlgData.SummaryProgress = summary;
        if (dlgData.AsyncProgressPublication)
            PostMessage(hProgressDlg, WM_USER_SETDIALOG, 0, 0);
        else
            SendMessage(hProgressDlg, WM_USER_SETDIALOG, 0, 0);
    }
}

BOOL GetDirTime(const char* dirName, FILETIME* ftModified);
BOOL DoCopyDirTime(HWND hProgressDlg, const char* targetName, FILETIME* modified, CProgressDlgData& dlgData, BOOL quiet);

void GetFileOverwriteInfo(char* buff, int buffLen, HANDLE file, const char* fileName, FILETIME* fileTime, BOOL* getTimeFailed)
{
    FILETIME lastWrite;
    SYSTEMTIME st;
    FILETIME ft;
    char date[50], time[50];
    if (file == NULL || file == INVALID_HANDLE_VALUE ||
        !GetFileTime(file, NULL, NULL, &lastWrite) ||
        !FileTimeToLocalFileTime(&lastWrite, &ft) ||
        !FileTimeToSystemTime(&ft, &st))
    {
        if (getTimeFailed != NULL)
            *getTimeFailed = TRUE;
        date[0] = 0;
        time[0] = 0;
    }
    else
    {
        if (fileTime != NULL)
            *fileTime = ft;
        if (GetTimeFormat(LOCALE_USER_DEFAULT, 0, &st, NULL, time, 50) == 0)
            sprintf(time, "%u:%02u:%02u", st.wHour, st.wMinute, st.wSecond);
        if (GetDateFormat(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, NULL, date, 50) == 0)
            sprintf(date, "%u.%u.%u", st.wDay, st.wMonth, st.wYear);
    }

    char attr[30];
    lstrcpy(attr, ", ");
    BY_HANDLE_FILE_INFORMATION handleInfo;
    DWORD attrs = file != NULL && file != INVALID_HANDLE_VALUE && GetFileInformationByHandle(file, &handleInfo) ? handleInfo.dwFileAttributes :
                                                               SalGetFileAttributes(fileName);
    if (attrs != 0xFFFFFFFF)
        GetAttrsString(attr + 2, attrs);
    if (strlen(attr) == 2)
        attr[0] = 0;

    char number[50];
    CQuadWord size;
    DWORD err;
    if (file != NULL && file != INVALID_HANDLE_VALUE && SalGetFileSize(file, size, err))
        NumberToStr(number, size);
    else
        number[0] = 0; // error - size unknown

    _snprintf_s(buff, buffLen, _TRUNCATE, "%s, %s, %s%s", number, date, time, attr);
}

// A parent listing can provide a complete approved revision even when opening
// the child for attributes is denied. Show those same facts in the native
// overwrite dialog; the broker independently rechecks the revision.
static void GetOverwriteRevisionInfo(char* buff, int buffLen, const Uac::ArchiveRevision& revision)
{
    ULARGE_INTEGER value{};
    value.QuadPart = static_cast<ULONGLONG>(revision.modified);
    const FILETIME lastWrite{value.LowPart, value.HighPart};
    FILETIME local{};
    SYSTEMTIME system{};
    char date[50]{}, time[50]{}, number[50]{}, attr[30] = ", ";
    if (FileTimeToLocalFileTime(&lastWrite, &local) && FileTimeToSystemTime(&local, &system))
    {
        if (!GetTimeFormat(LOCALE_USER_DEFAULT, 0, &system, nullptr, time, 50))
            sprintf(time, "%u:%02u:%02u", system.wHour, system.wMinute, system.wSecond);
        if (!GetDateFormat(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &system, nullptr, date, 50))
            sprintf(date, "%u.%u.%u", system.wDay, system.wMonth, system.wYear);
    }
    GetAttrsString(attr + 2, revision.attributes);
    if (strlen(attr) == 2)
        attr[0] = 0;
    CQuadWord size;
    size.Value = static_cast<unsigned __int64>(revision.size);
    NumberToStr(number, size);
    _snprintf_s(buff, buffLen, _TRUNCATE, "%s, %s, %s%s", number, date, time, attr);
}

void GetDirInfo(char* buffer, const char* dir)
{
    const char* dirFindFirst = dir;
    char dirFindFirstCopy[3 * MAX_PATH];
    MakeCopyWithBackslashIfNeeded(dirFindFirst, dirFindFirstCopy);

    BOOL ok = FALSE;
    FILETIME lastWrite;
    if (NameEndsWithBackslash(dirFindFirst))
    { // FindFirstFile fails for a dir ending with a backslash (used for invalid directory names),
        // so in this situation we handle it through CreateFile and GetFileTime
        HANDLE file = HANDLES_Q(CreateFile(dirFindFirst, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                           NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL));
        if (file != INVALID_HANDLE_VALUE)
        {
            if (GetFileTime(file, NULL, NULL, &lastWrite))
                ok = TRUE;
            HANDLES(CloseHandle(file));
        }
    }
    else
    {
        WIN32_FIND_DATA data;
        HANDLE find = HANDLES_Q(FindFirstFile(dirFindFirst, &data));
        if (find != INVALID_HANDLE_VALUE)
        {
            HANDLES(FindClose(find));
            lastWrite = data.ftLastWriteTime;
            ok = TRUE;
        }
    }
    if (ok)
    {
        SYSTEMTIME st;
        FILETIME ft;
        if (FileTimeToLocalFileTime(&lastWrite, &ft) &&
            FileTimeToSystemTime(&ft, &st))
        {
            char date[50], time[50];
            if (GetTimeFormat(LOCALE_USER_DEFAULT, 0, &st, NULL, time, 50) == 0)
                sprintf(time, "%u:%02u:%02u", st.wHour, st.wMinute, st.wSecond);
            if (GetDateFormat(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, NULL, date, 50) == 0)
                sprintf(date, "%u.%u.%u", st.wDay, st.wMonth, st.wYear);

            sprintf(buffer, "%s, %s", date, time);
        }
        else
            sprintf(buffer, "%s, %s", LoadStr(IDS_INVALID_DATEORTIME), LoadStr(IDS_INVALID_DATEORTIME));
    }
    else
        buffer[0] = 0;
}

BOOL IsDirectoryEmpty(const char* name) // directories/subdirectories contain no files
{
    char dir[MAX_PATH + 5];
    int len = (int)strlen(name);
    memcpy(dir, name, len);
    if (dir[len - 1] != '\\')
        dir[len++] = '\\';
    char* end = dir + len;
    strcpy(end, "*");

    WIN32_FIND_DATA fileData;
    HANDLE search;
    search = HANDLES_Q(FindFirstFile(dir, &fileData));
    if (search != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (fileData.cFileName[0] == 0 ||
                fileData.cFileName[0] == '.' && (fileData.cFileName[1] == 0 ||
                                                 fileData.cFileName[1] == '.' && fileData.cFileName[2] == 0))
                continue;

            if (fileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            {
                strcpy(end, fileData.cFileName);
                if (!IsDirectoryEmpty(dir)) // the subdirectory is not empty
                {
                    HANDLES(FindClose(search));
                    return FALSE;
                }
            }
            else
            {
                HANDLES(FindClose(search)); // a file exists here
                return FALSE;
            }
        } while (FindNextFile(search, &fileData));
        HANDLES(FindClose(search));
    }
    return TRUE;
}

BOOL CurrentProcessTokenUserValid = FALSE;
char CurrentProcessTokenUserBuf[200];
TOKEN_USER* CurrentProcessTokenUser = (TOKEN_USER*)CurrentProcessTokenUserBuf;

void GainWriteOwnerAccess()
{
    static BOOL firstCall = TRUE;
    if (firstCall)
    {
        firstCall = FALSE;

        HANDLE tokenHandle;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &tokenHandle))
        {
            TRACE_E("GainWriteOwnerAccess(): OpenProcessToken failed!");
            return;
        }

        DWORD reqSize;
        if (GetTokenInformation(tokenHandle, TokenUser, CurrentProcessTokenUser, 200, &reqSize))
            CurrentProcessTokenUserValid = TRUE;

        int i;
        for (i = 0; i < 3; i++)
        {
            const char* privName = NULL;
            switch (i)
            {
            case 0:
                privName = SE_RESTORE_NAME;
                break;
            case 1:
                privName = SE_TAKE_OWNERSHIP_NAME;
                break;
            case 2:
                privName = SE_SECURITY_NAME;
                break;
            }

            LUID value;
            if (privName != NULL && LookupPrivilegeValue(NULL, privName, &value))
            {
                TOKEN_PRIVILEGES tokenPrivileges;
                tokenPrivileges.PrivilegeCount = 1;
                tokenPrivileges.Privileges[0].Luid = value;
                tokenPrivileges.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

                AdjustTokenPrivileges(tokenHandle, FALSE, &tokenPrivileges, sizeof(tokenPrivileges), NULL, NULL);
                if (GetLastError() != NO_ERROR)
                {
                    DWORD err = GetLastError();
                    TRACE_E("GainWriteOwnerAccess(): AdjustTokenPrivileges(" << privName << ") failed! error: " << GetErrorText(err));
                }
                else
                {
                    if (i == 0)
                        HaveWriteOwnerRight = TRUE; // successfully obtained SE_RESTORE_NAME, WRITE_OWNER is guaranteed
                }
            }
            else
            {
                DWORD err = GetLastError();
                TRACE_E("GainWriteOwnerAccess(): LookupPrivilegeValue(" << (privName != NULL ? privName : "null") << ") failed! error: " << GetErrorText(err));
            }
        }
        CloseHandle(tokenHandle);
    }
}
/*
//  Purpose:    Determines if the user is a member of the administrators group.
//  Return:     TRUE if user is a admin
//              FALSE if not
#define STATUS_SUCCESS          ((NTSTATUS)0x00000000L) // ntsubauth
#define STATUS_BUFFER_TOO_SMALL ((NTSTATUS)0xC0000023L)
#define NT_SUCCESS(Status) ((NTSTATUS)(Status) >= 0)
typedef NTSTATUS (WINAPI *FNtQueryInformationToken)(
    HANDLE TokenHandle,                             // IN
    TOKEN_INFORMATION_CLASS TokenInformationClass,  // IN
    PVOID TokenInformation,                         // OUT
    ULONG TokenInformationLength,                   // IN
    PULONG ReturnLength                             // OUT
    );


BOOL IsUserAdmin()
{
  if (NtDLL == NULL)
    return TRUE;

  GainWriteOwnerAccess();

  FNtQueryInformationToken DynNTNtQueryInformationToken = (FNtQueryInformationToken)GetProcAddress(NtDLL, "NtQueryInformationToken"); // has no header
  if (DynNTNtQueryInformationToken == NULL)
  {
    TRACE_E("Getting NtQueryInformationToken export failed!");
    return FALSE;
  }

  static int fIsUserAnAdmin = -1;  // cache

  if (-1 == fIsUserAnAdmin)
  {
    SID_IDENTIFIER_AUTHORITY authNT = SECURITY_NT_AUTHORITY;
    NTSTATUS                 Status;
    ULONG                    InfoLength;
    PTOKEN_GROUPS            TokenGroupList;
    ULONG                    GroupIndex;
    BOOL                     FoundAdmins;
    PSID                     AdminsDomainSid;
    HANDLE                   hUserToken;

    // Open the user's token
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hUserToken))
        return FALSE;

    // Create Admins domain sid.
    Status = AllocateAndInitializeSid(
               &authNT,
               2,
               SECURITY_BUILTIN_DOMAIN_RID,
               DOMAIN_ALIAS_RID_ADMINS,
               0, 0, 0, 0, 0, 0,
               &AdminsDomainSid
               );

    // Test if user is in the Admins domain

    // Get a list of groups in the token
    Status = DynNTNtQueryInformationToken(
                 hUserToken,               // Handle
                 TokenGroups,              // TokenInformationClass
                 NULL,                     // TokenInformation
                 0,                        // TokenInformationLength
                 &InfoLength               // ReturnLength
                 );

    if ((Status != STATUS_SUCCESS) && (Status != STATUS_BUFFER_TOO_SMALL))
    {
      FreeSid(AdminsDomainSid);
      CloseHandle(hUserToken);
      return FALSE;
    }

    TokenGroupList = (PTOKEN_GROUPS)GlobalAlloc(GPTR, InfoLength);

    if (TokenGroupList == NULL)
    {
      FreeSid(AdminsDomainSid);
      CloseHandle(hUserToken);
      return FALSE;
    }

    Status = DynNTNtQueryInformationToken(
                 hUserToken,        // Handle
                 TokenGroups,              // TokenInformationClass
                 TokenGroupList,           // TokenInformation
                 InfoLength,               // TokenInformationLength
                 &InfoLength               // ReturnLength
                 );

    if (!NT_SUCCESS(Status))
    {
      GlobalFree(TokenGroupList);
      FreeSid(AdminsDomainSid);
      CloseHandle(hUserToken);
      return FALSE;
    }


    // Search group list for Admins alias
    FoundAdmins = FALSE;

    for (GroupIndex=0; GroupIndex < TokenGroupList->GroupCount; GroupIndex++ )
    {
      if (EqualSid(TokenGroupList->Groups[GroupIndex].Sid, AdminsDomainSid))
      {
        FoundAdmins = TRUE;
        break;
      }
    }

    // Tidy up
    GlobalFree(TokenGroupList);
    FreeSid(AdminsDomainSid);
    CloseHandle(hUserToken);

    fIsUserAnAdmin = FoundAdmins ? 1 : 0;
  }

  return (BOOL)fIsUserAnAdmin;
}

*/

/* according to http://vcfaq.mvps.org/sdk/21.htm */
#define BUFF_SIZE 1024
BOOL IsUserAdmin()
{
    HANDLE hToken = NULL;
    PSID pAdminSid = NULL;
    BYTE buffer[BUFF_SIZE];
    PTOKEN_GROUPS pGroups = (PTOKEN_GROUPS)buffer;
    DWORD dwSize; // buffer size
    DWORD i;
    BOOL bSuccess;
    SID_IDENTIFIER_AUTHORITY siaNtAuth = SECURITY_NT_AUTHORITY;

    // get token handle
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken))
        return FALSE;

    bSuccess = GetTokenInformation(hToken, TokenGroups, (LPVOID)pGroups, BUFF_SIZE, &dwSize);
    CloseHandle(hToken);
    if (!bSuccess)
        return FALSE;

    if (!AllocateAndInitializeSid(&siaNtAuth, 2,
                                  SECURITY_BUILTIN_DOMAIN_RID,
                                  DOMAIN_ALIAS_RID_ADMINS,
                                  0, 0, 0, 0, 0, 0, &pAdminSid))
        return FALSE;

    bSuccess = FALSE;
    for (i = 0; (i < pGroups->GroupCount) && !bSuccess; i++)
    {
        if (EqualSid(pAdminSid, pGroups->Groups[i].Sid))
            bSuccess = TRUE;
    }
    FreeSid(pAdminSid);

    return bSuccess;
}

struct CSrcSecurity // helper structure for keeping security info for MoveFile (the source disappears after the operation, its security info must be stored beforehand)
{
    PSID SrcOwner;
    PSID SrcGroup;
    PACL SrcDACL;
    PSECURITY_DESCRIPTOR SrcSD;
    DWORD SrcError;

    CSrcSecurity() { Clear(); }
    ~CSrcSecurity()
    {
        if (SrcSD != NULL)
            LocalFree(SrcSD);
    }
    void Clear()
    {
        SrcOwner = NULL;
        SrcGroup = NULL;
        SrcDACL = NULL;
        SrcSD = NULL;
        SrcError = NO_ERROR;
    }
};

BOOL DoCopySecurity(const char* sourceName, const char* targetName, DWORD* err, CSrcSecurity* srcSecurity)
{
    // if the path ends with a space or dot, we must append '\\', otherwise
    // GetNamedSecurityInfo (and others) trim the spaces/dots and then work
    // with a different path
    const char* sourceNameSec = sourceName;
    char sourceNameSecCopy[3 * MAX_PATH];
    MakeCopyWithBackslashIfNeeded(sourceNameSec, sourceNameSecCopy);
    const char* targetNameSec = targetName;
    char targetNameSecCopy[3 * MAX_PATH];
    MakeCopyWithBackslashIfNeeded(targetNameSec, targetNameSecCopy);

    PSID srcOwner = NULL;
    PSID srcGroup = NULL;
    PACL srcDACL = NULL;
    PSECURITY_DESCRIPTOR srcSD = NULL;
    if (srcSecurity != NULL) // MoveFile: simply take over the security info
    {
        srcOwner = srcSecurity->SrcOwner;
        srcGroup = srcSecurity->SrcGroup;
        srcDACL = srcSecurity->SrcDACL;
        srcSD = srcSecurity->SrcSD;
        *err = srcSecurity->SrcError;
        srcSecurity->Clear();
    }
    else // obtain the security info from the source
    {
        *err = GetNamedSecurityInfo((char*)sourceNameSec, SE_FILE_OBJECT,
                                    DACL_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | OWNER_SECURITY_INFORMATION,
                                    &srcOwner, &srcGroup, &srcDACL, NULL, &srcSD);
    }
    BOOL ret = *err == ERROR_SUCCESS;

    if (ret)
    {
        SECURITY_DESCRIPTOR_CONTROL srcSDControl;
        DWORD srcSDRevision;
        if (!GetSecurityDescriptorControl(srcSD, &srcSDControl, &srcSDRevision))
        {
            *err = GetLastError();
            ret = FALSE;
        }
        else
        {
            BOOL inheritedDACL = /*(srcSDControl & SE_DACL_AUTO_INHERITED) != 0 &&*/ (srcSDControl & SE_DACL_PROTECTED) == 0; // SE_DACL_AUTO_INHERITED unfortunately is not always set (for example Total Commander clears it after moving a file, so we ignore it)
            DWORD attr = GetFileAttributes(targetNameSec);
            *err = SetNamedSecurityInfo((char*)targetNameSec, SE_FILE_OBJECT,
                                        DACL_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | OWNER_SECURITY_INFORMATION |
                                            (inheritedDACL ? UNPROTECTED_DACL_SECURITY_INFORMATION : PROTECTED_DACL_SECURITY_INFORMATION),
                                        srcOwner, srcGroup, srcDACL, NULL);
            ret = *err == ERROR_SUCCESS;

            if (!ret)
            {
                // if the owner and group cannot be changed (we do not have the rights in the directory - for example we only have "change" rights),
                // check whether the owner and group are already set (that would not be an error)
                PSID tgtOwner = NULL;
                PSID tgtGroup = NULL;
                PACL tgtDACL = NULL;
                PSECURITY_DESCRIPTOR tgtSD = NULL;
                BOOL tgtRead = GetNamedSecurityInfo((char*)targetNameSec, SE_FILE_OBJECT,
                                                    DACL_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | OWNER_SECURITY_INFORMATION,
                                                    &tgtOwner, &tgtGroup, &tgtDACL, NULL, &tgtSD) == ERROR_SUCCESS;
                // if the owner of the target file is not the current user, try to set it ("take ownership") - only
                // provided we have the right to write the owner so that we can write back the original owner afterwards
                BOOL ownerOfFile = FALSE;
                if (!tgtRead ||         // if the security info cannot be read from the target, the owner is most likely not the current user (the owner has unblocked read rights)
                    tgtOwner == NULL || // probably nonsense, the file must have some owner; if it happens, try to set the owner to the current user
                    CurrentProcessTokenUserValid && CurrentProcessTokenUser->User.Sid != NULL &&
                        !EqualSid(tgtOwner, CurrentProcessTokenUser->User.Sid))
                {
                    if (HaveWriteOwnerRight &&
                        CurrentProcessTokenUserValid && CurrentProcessTokenUser->User.Sid != NULL &&
                        SetNamedSecurityInfo((char*)targetNameSec, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION,
                                             CurrentProcessTokenUser->User.Sid, NULL, NULL, NULL) == ERROR_SUCCESS)
                    { // setting succeeded; we must retrieve 'tgtSD' again
                        ownerOfFile = TRUE;
                        if (tgtSD != NULL)
                            LocalFree(tgtSD);
                        tgtOwner = NULL;
                        tgtGroup = NULL;
                        tgtDACL = NULL;
                        tgtSD = NULL;
                        tgtRead = GetNamedSecurityInfo((char*)targetNameSec, SE_FILE_OBJECT,
                                                       DACL_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | OWNER_SECURITY_INFORMATION,
                                                       &tgtOwner, &tgtGroup, &tgtDACL, NULL, &tgtSD) == ERROR_SUCCESS;
                    }
                }
                else
                {
                    ownerOfFile = tgtRead && tgtOwner != NULL && CurrentProcessTokenUserValid &&
                                  CurrentProcessTokenUser->User.Sid != NULL;
                }
                BOOL daclOK = FALSE;
                BOOL ownerOK = FALSE;
                BOOL groupOK = FALSE;
                if (ownerOfFile && CurrentProcessTokenUserValid && CurrentProcessTokenUser->User.Sid != NULL)
                { // we are the file owner -> the DACL can be written; try to allow owner/group/DACL write and set the required values
                    int allowChPermDACLSize = sizeof(ACL) + sizeof(ACCESS_ALLOWED_ACE) - sizeof(ACCESS_ALLOWED_ACE().SidStart) +
                                              GetLengthSid(CurrentProcessTokenUser->User.Sid) + 200 /* +200 bytes is just paranoia */;
                    char buff3[500];
                    PACL allowChPermDACL;
                    if (allowChPermDACLSize > 500)
                        allowChPermDACL = (PACL)malloc(allowChPermDACLSize);
                    else
                        allowChPermDACL = (PACL)buff3;
                    if (allowChPermDACL != NULL && InitializeAcl(allowChPermDACL, allowChPermDACLSize, ACL_REVISION) &&
                        AddAccessAllowedAce(allowChPermDACL, ACL_REVISION, READ_CONTROL | WRITE_DAC | WRITE_OWNER,
                                            CurrentProcessTokenUser->User.Sid) &&
                        SetNamedSecurityInfo((char*)targetNameSec, SE_FILE_OBJECT,
                                             DACL_SECURITY_INFORMATION | PROTECTED_DACL_SECURITY_INFORMATION,
                                             NULL, NULL, allowChPermDACL, NULL) == ERROR_SUCCESS)
                    {
                        ownerOK = SetNamedSecurityInfo((char*)targetNameSec, SE_FILE_OBJECT,
                                                       OWNER_SECURITY_INFORMATION,
                                                       srcOwner, NULL, NULL, NULL) == ERROR_SUCCESS;
                        groupOK = SetNamedSecurityInfo((char*)targetNameSec, SE_FILE_OBJECT,
                                                       GROUP_SECURITY_INFORMATION,
                                                       NULL, srcGroup, NULL, NULL) == ERROR_SUCCESS;
                        daclOK = SetNamedSecurityInfo((char*)targetNameSec, SE_FILE_OBJECT, DACL_SECURITY_INFORMATION | (inheritedDACL ? UNPROTECTED_DACL_SECURITY_INFORMATION : PROTECTED_DACL_SECURITY_INFORMATION),
                                                      NULL, NULL, srcDACL, NULL) == ERROR_SUCCESS;
                    }
                    if (allowChPermDACL != (PACL)buff3 && allowChPermDACL != NULL)
                        free(allowChPermDACL);
                }
                if (!ownerOK &&
                    (SetNamedSecurityInfo((char*)targetNameSec, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION,
                                          srcOwner, NULL, NULL, NULL) == ERROR_SUCCESS ||
                     tgtRead && (srcOwner == NULL && tgtOwner == NULL || // if the owner is already set, ignore a potential error while setting
                                 srcOwner != NULL && tgtOwner != NULL && EqualSid(srcOwner, tgtOwner))))
                {
                    ownerOK = TRUE;
                }
                if (!groupOK &&
                    (SetNamedSecurityInfo((char*)targetNameSec, SE_FILE_OBJECT, GROUP_SECURITY_INFORMATION,
                                          NULL, srcGroup, NULL, NULL) == ERROR_SUCCESS ||
                     tgtRead && (srcGroup == NULL && tgtGroup == NULL || // if the group is already set, ignore a potential error while setting
                                 srcGroup != NULL && tgtGroup != NULL && EqualSid(srcGroup, tgtGroup))))
                {
                    groupOK = TRUE;
                }
                if (!daclOK && // the DACL must be set last because it depends on the owner (CREATOR OWNER is replaced with the real owner, etc.)
                    SetNamedSecurityInfo((char*)targetNameSec, SE_FILE_OBJECT, DACL_SECURITY_INFORMATION | (inheritedDACL ? UNPROTECTED_DACL_SECURITY_INFORMATION : PROTECTED_DACL_SECURITY_INFORMATION),
                                         NULL, NULL, srcDACL, NULL) == ERROR_SUCCESS)
                {
                    daclOK = TRUE;
                }
                if (ownerOK && groupOK && daclOK)
                {
                    ret = TRUE; // all three components are OK -> the whole thing is OK
                    *err = NO_ERROR;
                }
                if (tgtSD != NULL)
                    LocalFree(tgtSD);
            }
            if (attr != INVALID_FILE_ATTRIBUTES)
                SetFileAttributes(targetNameSec, attr);
        }
    }
    if (srcSD != NULL)
        LocalFree(srcSD);
    return ret;
}

DWORD CompressFile(char* fileName, DWORD attrs, const wchar_t* exactName = NULL)
{
    DWORD ret = ERROR_SUCCESS;
    if (attrs & FILE_ATTRIBUTE_COMPRESSED)
        return ret; // already compressed

    // if the path ends with a space or dot, we must append '\\', otherwise CreateFile
    // trims the spaces/dots and works with a different path
    std::wstring fileNameCrFile = WorkerOperationPathW(fileName, exactName);

    BOOL attrsChange = FALSE;
    if (attrs & FILE_ATTRIBUTE_READONLY)
    {
        attrsChange = TRUE;
        if (!SetFileAttributesW(fileNameCrFile.c_str(), attrs & ~FILE_ATTRIBUTE_READONLY))
            return GetLastError();
    }
    HANDLE file = HANDLES_Q(CreateFileW(fileNameCrFile.c_str(), FILE_READ_DATA | FILE_WRITE_DATA,
                                       FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                       OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS,
                                       NULL));
    if (file == INVALID_HANDLE_VALUE)
        ret = GetLastError();
    else
    {
        USHORT state = COMPRESSION_FORMAT_DEFAULT;
        ULONG length;
        if (!DeviceIoControl(file, FSCTL_SET_COMPRESSION, &state,
                             sizeof(USHORT), NULL, 0, &length, FALSE))
            ret = GetLastError();
        HANDLES(CloseHandle(file));
    }
    if (attrsChange && !SetFileAttributesW(fileNameCrFile.c_str(), attrs) && ret == ERROR_SUCCESS)
        ret = GetLastError(); // Restore must not hide an earlier failure or report false success.
    return ret;
}

DWORD UncompressFile(char* fileName, DWORD attrs, const wchar_t* exactName = NULL)
{
    DWORD ret = ERROR_SUCCESS;
    if ((attrs & FILE_ATTRIBUTE_COMPRESSED) == 0)
        return ret; // not compressed

    // if the path ends with a space or dot, we must append '\\', otherwise CreateFile
    // trims the spaces/dots and works with a different path
    std::wstring fileNameCrFile = WorkerOperationPathW(fileName, exactName);

    BOOL attrsChange = FALSE;
    if (attrs & FILE_ATTRIBUTE_READONLY)
    {
        attrsChange = TRUE;
        if (!SetFileAttributesW(fileNameCrFile.c_str(), attrs & ~FILE_ATTRIBUTE_READONLY))
            return GetLastError();
    }

    HANDLE file = HANDLES_Q(CreateFileW(fileNameCrFile.c_str(), FILE_READ_DATA | FILE_WRITE_DATA,
                                       FILE_SHARE_READ | FILE_SHARE_WRITE,
                                       NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS,
                                       NULL));
    if (file == INVALID_HANDLE_VALUE)
        ret = GetLastError();
    else
    {
        USHORT state = COMPRESSION_FORMAT_NONE;
        ULONG length;
        if (!DeviceIoControl(file, FSCTL_SET_COMPRESSION, &state,
                             sizeof(USHORT), NULL, 0, &length, FALSE))
            ret = GetLastError();
        HANDLES(CloseHandle(file));
    }
    if (attrsChange && !SetFileAttributesW(fileNameCrFile.c_str(), attrs) && ret == ERROR_SUCCESS)
        ret = GetLastError(); // Restore must not hide an earlier failure or report false success.
    return ret;
}

DWORD MyEncryptFile(HWND hProgressDlg, char* fileName, DWORD attrs, DWORD finalAttrs,
                    CProgressDlgData& dlgData, BOOL& cancelOper, BOOL preserveDate, const wchar_t* exactName = NULL)
{
    DWORD retEnc = ERROR_SUCCESS;
    cancelOper = FALSE;
    if (attrs & FILE_ATTRIBUTE_ENCRYPTED)
        return retEnc; // already encrypted

    // if the path ends with a space or dot, we must append '\\', otherwise CreateFile
    // trims the spaces/dots and works with a different path
    std::wstring fileNameCrFile = WorkerOperationPathW(fileName, exactName);

    // if the file has the SYSTEM attribute, the EncryptFile API function reports "access denied"; handle it:
    if ((attrs & FILE_ATTRIBUTE_SYSTEM) && (finalAttrs & FILE_ATTRIBUTE_SYSTEM))
    { // if it has and will keep the SYSTEM attribute, ask the user whether they really mean it
        if (!dlgData.EncryptSystemAll)
        {
            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
                return retEnc;

            if (dlgData.SkipAllEncryptSystem)
                return retEnc;

            int ret = IDCANCEL;
            char* data[4];
            data[0] = (char*)&ret;
            data[1] = LoadStr(IDS_CONFIRMSFILEENCRYPT);
            data[2] = fileName;
            data[3] = LoadStr(IDS_ENCRYPTSFILE);
            SendMessage(hProgressDlg, WM_USER_DIALOG, 2, (LPARAM)data);
            switch (ret)
            {
            case IDB_ALL:
                dlgData.EncryptSystemAll = TRUE;
            case IDYES:
                break;

            case IDB_SKIPALL:
                dlgData.SkipAllEncryptSystem = TRUE;
            case IDB_SKIP:
                return retEnc;

            case IDCANCEL:
            {
                cancelOper = TRUE;
                return retEnc;
            }
            }
        }
    }

    BOOL attrsChange = FALSE;
    if (attrs & (FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_READONLY))
    {
        attrsChange = TRUE;
        if (!SetFileAttributesW(fileNameCrFile.c_str(), attrs & ~(FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_READONLY)))
            return GetLastError();
    }
    if (preserveDate)
    {
        HANDLE file;
        file = HANDLES_Q(CreateFileW(fileNameCrFile.c_str(), GENERIC_READ,
                                    FILE_SHARE_READ | FILE_SHARE_WRITE,
                                    NULL, OPEN_EXISTING,
                                    (attrs & FILE_ATTRIBUTE_DIRECTORY) ? FILE_FLAG_BACKUP_SEMANTICS : 0,
                                    NULL));
        if (file != INVALID_HANDLE_VALUE)
        {
            FILETIME ftCreated, /*ftAccessed,*/ ftModified;
            // A failed read cannot supply timestamps for a later restore.
            if (!GetFileTime(file, &ftCreated, NULL /*&ftAccessed*/, &ftModified))
            {
                retEnc = GetLastError();
                HANDLES(CloseHandle(file));
            }
            else
            {
                HANDLES(CloseHandle(file));
                if (!EncryptFileW(fileNameCrFile.c_str()))
                    retEnc = GetLastError();
                file = HANDLES_Q(CreateFileW(fileNameCrFile.c_str(), GENERIC_WRITE,
                                            FILE_SHARE_READ | FILE_SHARE_WRITE,
                                            NULL, OPEN_EXISTING,
                                            (attrs & FILE_ATTRIBUTE_DIRECTORY) ? FILE_FLAG_BACKUP_SEMANTICS : 0,
                                            NULL));
                if (file != INVALID_HANDLE_VALUE)
                {
                    if (!SetFileTime(file, &ftCreated, NULL /*&ftAccessed*/, &ftModified) && retEnc == ERROR_SUCCESS)
                        retEnc = GetLastError();
                    HANDLES(CloseHandle(file));
                }
                else if (retEnc == ERROR_SUCCESS)
                    retEnc = GetLastError();
            }
        }
        else
            retEnc = GetLastError();
    }
    else
    {
        if (!EncryptFileW(fileNameCrFile.c_str()))
            retEnc = GetLastError();
    }
    if (attrsChange && !SetFileAttributesW(fileNameCrFile.c_str(), attrs) && retEnc == ERROR_SUCCESS)
        retEnc = GetLastError(); // Restore must not hide an earlier failure or report false success.
    return retEnc;
}

DWORD MyDecryptFile(char* fileName, DWORD attrs, BOOL preserveDate, const wchar_t* exactName = NULL)
{
    DWORD ret = ERROR_SUCCESS;
    if ((attrs & FILE_ATTRIBUTE_ENCRYPTED) == 0)
        return ret; // not encrypted

    // if the path ends with a space or dot, we must append '\\', otherwise CreateFile
    // trims the spaces/dots and works with a different path
    std::wstring fileNameCrFile = WorkerOperationPathW(fileName, exactName);

    BOOL attrsChange = FALSE;
    if (attrs & FILE_ATTRIBUTE_READONLY)
    {
        attrsChange = TRUE;
        if (!SetFileAttributesW(fileNameCrFile.c_str(), attrs & ~FILE_ATTRIBUTE_READONLY))
            return GetLastError();
    }
    if (preserveDate)
    {
        HANDLE file;
        file = HANDLES_Q(CreateFileW(fileNameCrFile.c_str(), GENERIC_READ,
                                    FILE_SHARE_READ | FILE_SHARE_WRITE,
                                    NULL, OPEN_EXISTING,
                                    (attrs & FILE_ATTRIBUTE_DIRECTORY) ? FILE_FLAG_BACKUP_SEMANTICS : 0,
                                    NULL));
        if (file != INVALID_HANDLE_VALUE)
        {
            FILETIME ftCreated, /*ftAccessed,*/ ftModified;
            // A failed read cannot supply timestamps for a later restore.
            if (!GetFileTime(file, &ftCreated, NULL /*&ftAccessed*/, &ftModified))
            {
                ret = GetLastError();
                HANDLES(CloseHandle(file));
            }
            else
            {
                HANDLES(CloseHandle(file));
                if (!DecryptFileW(fileNameCrFile.c_str(), 0))
                    ret = GetLastError();
                file = HANDLES_Q(CreateFileW(fileNameCrFile.c_str(), GENERIC_WRITE,
                                            FILE_SHARE_READ | FILE_SHARE_WRITE,
                                            NULL, OPEN_EXISTING,
                                            (attrs & FILE_ATTRIBUTE_DIRECTORY) ? FILE_FLAG_BACKUP_SEMANTICS : 0,
                                            NULL));
                if (file != INVALID_HANDLE_VALUE)
                {
                    if (!SetFileTime(file, &ftCreated, NULL /*&ftAccessed*/, &ftModified) && ret == ERROR_SUCCESS)
                        ret = GetLastError();
                    HANDLES(CloseHandle(file));
                }
                else if (ret == ERROR_SUCCESS)
                    ret = GetLastError();
            }
        }
        else
            ret = GetLastError();
    }
    else
    {
        if (!DecryptFileW(fileNameCrFile.c_str(), 0))
            ret = GetLastError();
    }
    if (attrsChange && !SetFileAttributesW(fileNameCrFile.c_str(), attrs) && ret == ERROR_SUCCESS)
        ret = GetLastError(); // Restore must not hide an earlier failure or report false success.
    return ret;
}

BOOL CheckFileOrDirADS(const char* fileName, BOOL isDir, CQuadWord* adsSize, wchar_t*** streamNames,
                       int* streamNamesCount, BOOL* lowMemory, DWORD* winError,
                       DWORD bytesPerCluster, CQuadWord* adsOccupiedSpace,
                       BOOL* onlyDiscardableStreams)
{
    if (adsSize != NULL)
        adsSize->SetUI64(0);
    if (adsOccupiedSpace != NULL)
        adsOccupiedSpace->SetUI64(0);
    if (streamNames != NULL)
        *streamNames = NULL;
    if (streamNamesCount != NULL)
        *streamNamesCount = 0;
    if (lowMemory != NULL)
        *lowMemory = FALSE;
    if (winError != NULL)
        *winError = NO_ERROR;
    if (onlyDiscardableStreams != NULL)
        *onlyDiscardableStreams = TRUE;

    if (DynNtQueryInformationFile != NULL) // "always true"
    {
        HANDLE file = HANDLES_Q(CreateFileW(WorkerOperationPathW(fileName, NULL).c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                              NULL, OPEN_EXISTING,
                                              isDir ? FILE_FLAG_BACKUP_SEMANTICS : 0, NULL));
        if (file == INVALID_HANDLE_VALUE)
        {
            if (winError != NULL)
                *winError = GetLastError();
            return FALSE;
        }

        // get stream info
        NTSTATUS uStatus;
        IO_STATUS_BLOCK ioStatus;
        BYTE buffer[65535]; // Windows XP cannot handle more than 65535 (no idea why)
        uStatus = DynNtQueryInformationFile(file, &ioStatus, buffer, sizeof(buffer), FileStreamInformation);
        HANDLES(CloseHandle(file));
        if (uStatus != 0 /* anything other than success is an error (including warnings) */)
        {
            if (winError != NULL)
            {
                if (uStatus == STATUS_BUFFER_OVERFLOW)
                    *winError = ERROR_INSUFFICIENT_BUFFER;
                else
                    *winError = LsaNtStatusToWinError(uStatus);
            }
            return FALSE;
        }

        TDirectArray<wchar_t*>* streamNamesAux = NULL;
        if (streamNames != NULL)
        {
            streamNamesAux = new TDirectArray<wchar_t*>(10, 100);
            if (streamNamesAux == NULL)
            {
                if (lowMemory != NULL)
                    *lowMemory = TRUE;
                TRACE_E(LOW_MEMORY);
                return FALSE;
            }
        }

        // iterate through the streams
        PFILE_STREAM_INFORMATION psi = (PFILE_STREAM_INFORMATION)buffer;
        BOOL ret = FALSE;
        BOOL lowMem = FALSE;
        if (ioStatus.Information > 0) // check whether we obtained any data at all
        {
            while (1)
            {
                if (psi->NameLength != 7 * 2 || _memicmp(psi->Name, L"::$DATA", 7 * 2)) // ignore default stream
                {
                    ret = TRUE;
                    if (adsSize != NULL)
                        *adsSize += CQuadWord(psi->Size.LowPart, psi->Size.HighPart); // sum of the total size of all alternate data streams
                    if (adsOccupiedSpace != NULL && bytesPerCluster != 0)
                    {
                        CQuadWord fileSize(psi->Size.LowPart, psi->Size.HighPart);
                        *adsOccupiedSpace += fileSize - ((fileSize - CQuadWord(1, 0)) % CQuadWord(bytesPerCluster, 0)) +
                                             CQuadWord(bytesPerCluster - 1, 0);
                    }

                    if (onlyDiscardableStreams != NULL)
                    {                                                                                                                      // if an ADS appears that is unknown or indispensable, switch 'onlyDiscardableStreams' to FALSE
                        if ((psi->NameLength < 29 * 2 || _memicmp(psi->Name, L":\x05Q30lsldxJoudresxAaaqpcawXc:", 29 * 2) != 0) &&         // Win2K thumbnail in an ADS: 5952 bytes (depends on JPEG compression)
                            (psi->NameLength < 40 * 2 || _memicmp(psi->Name, L":{4c8cc155-6c1e-11d1-8e41-00c04fb9386d}:", 40 * 2) != 0) && // Win2K thumbnail in an ADS: 0 bytes
                            (psi->NameLength < 9 * 2 || _memicmp(psi->Name, L":KAVICHS:", 9 * 2) != 0))                                    // Kaspersky antivirus: 36/68 bytes
                        {
                            *onlyDiscardableStreams = FALSE;
                        }
                    }

                    if (streamNamesAux != NULL) // collecting Unicode names of alternate data streams
                    {
                        wchar_t* str = (wchar_t*)malloc(psi->NameLength + 2);
                        if (str != NULL)
                        {
                            memcpy(str, psi->Name, psi->NameLength);
                            str[psi->NameLength / 2] = 0;
                            streamNamesAux->Add(str);
                            if (!streamNamesAux->IsGood())
                            {
                                free(str);
                                streamNamesAux->ResetState();
                                if (lowMemory != NULL)
                                    *lowMemory = TRUE;
                                lowMem = TRUE;
                                break;
                            }
                        }
                        else
                        {
                            if (lowMemory != NULL)
                                *lowMemory = TRUE;
                            lowMem = TRUE;
                            TRACE_E(LOW_MEMORY);
                            break;
                        }
                    }
                    else
                    {
                        if (adsSize == NULL && adsOccupiedSpace == NULL && onlyDiscardableStreams == NULL)
                            break; // nothing else to find out (no names, stream sizes, or only-discardable-streams collected)
                    }
                }
                if (psi->NextEntry == 0)
                    break;
                psi = (PFILE_STREAM_INFORMATION)((BYTE*)psi + psi->NextEntry); // move to next item
            }
        }
        if (streamNamesAux != NULL)
        {
            if (lowMem || !ret) // lack of memory or no ADS, release all names
            {
                int i;
                for (i = 0; i < streamNamesAux->Count; i++)
                    free(streamNamesAux->At(i));
            }
            else // everything OK, pass the names to the caller
            {
                if (streamNamesCount != NULL)
                    *streamNamesCount = streamNamesAux->Count;
                *streamNames = streamNamesAux->GetData();
                streamNamesAux->DetachArray();
            }
            delete streamNamesAux;
        }
        return ret;
    }
    return FALSE;
}

BOOL DeleteAllADS(HANDLE file, const char* fileName)
{
    if (DynNtQueryInformationFile != NULL) // "always true"
    {
        // get stream info
        NTSTATUS uStatus;
        IO_STATUS_BLOCK ioStatus;
        BYTE buffer[65535]; // Windows XP cannot handle more than 65535 (no idea why)
        uStatus = DynNtQueryInformationFile(file, &ioStatus, buffer, sizeof(buffer), FileStreamInformation);
        if (uStatus != 0 /* anything other than success is an error (including warnings) */)
        {
            DWORD err;
            if (uStatus == STATUS_BUFFER_OVERFLOW)
                err = ERROR_INSUFFICIENT_BUFFER;
            else
                err = LsaNtStatusToWinError(uStatus);
            TRACE_I("DeleteAllADS(" << fileName << "): NtQueryInformationFile failed: " << GetErrorText(err));
            return FALSE;
        }

        // iterate through the streams
        PFILE_STREAM_INFORMATION psi = (PFILE_STREAM_INFORMATION)buffer;
        if (ioStatus.Information > 0) // verify that we received any data at all
        {
            const std::wstring baseName = WorkerOperationPathW(fileName);
            while (1)
            {
                if (psi->NameLength != 7 * 2 || _memicmp(psi->Name, L"::$DATA", 7 * 2)) // ignore default stream
                {
                    WCHAR* start = (WCHAR*)psi->Name;
                    WCHAR* nameEnd = (WCHAR*)((char*)psi->Name + psi->NameLength);
                    if (start < nameEnd && *start == L':')
                        start++;
                    WCHAR* end = start;
                    while (end < nameEnd && *end != L':')
                        end++;
                    if (end > start)
                    {
                        const std::wstring adsFullName = baseName + L":" + std::wstring(start, end);
                        if (!DeleteFileW(adsFullName.c_str()))
                        {
                            DWORD err = GetLastError();
                            TRACE_IW(L"DeleteAllADS(" << adsFullName.c_str() << L"): DeleteFile has failed: " << GetErrorTextW(err));
                            return FALSE;
                        }
                    }
                }
                if (psi->NextEntry == 0)
                    break;
                psi = (PFILE_STREAM_INFORMATION)((BYTE*)psi + psi->NextEntry); // move to next item
            }
        }
    }
    return TRUE;
}

void MyStrCpyNW(wchar_t* s1, wchar_t* s2, int maxChars)
{
    if (maxChars == 0)
        return;
    while (--maxChars && *s2 != 0)
        *s1++ = *s2++;
    *s1 = 0;
}

void CutADSNameSuffix(char* s)
{
    char* end = strrchr(s, ':');
    if (end != NULL && stricmp(end, ":$DATA") == 0)
        *end = 0;
}

// conversion to the extended-path variant, see the MSDN article "File Name Conventions"
void DoLongName(char* buf, const char* name, int bufSize)
{
    if (*name == '\\')
        _snprintf_s(buf, bufSize, _TRUNCATE, "\\\\?\\UNC%s", name + 1); // UNC
    else
        _snprintf_s(buf, bufSize, _TRUNCATE, "\\\\?\\%s", name); // standard path
}

BOOL SalSetFilePointer(HANDLE file, const CQuadWord& offset)
{
    LONG lo = offset.LoDWord;
    LONG hi = offset.HiDWord;
    lo = SetFilePointer(file, lo, &hi, FILE_BEGIN);
    return (lo != INVALID_SET_FILE_POINTER || GetLastError() == NO_ERROR) &&
           lo == (LONG)offset.LoDWord && hi == (LONG)offset.HiDWord;
}

#define RETRYCOPY_TAIL_MINSIZE (32 * 1024) // at least two blocks of this size are verified at the end of the file tested in CheckTailOfOutFile(); afterwards the block size grows up to ASYNC_COPY_BUF_SIZE (if reading is fast enough); NOTE: must be <= ASYNC_COPY_BUF_SIZE
#define RETRYCOPY_TESTINGTIME 3000         // duration of the CheckTailOfOutFile() test in [ms]

void CheckTailOfOutFileShowErr(const char* txt)
{
    DWORD err = GetLastError();
    TRACE_I("CheckTailOfOutFile(): " << txt << " Error: " << GetErrorText(err));
}

BOOL CheckTailOfOutFile(CAsyncCopyParams* asyncPar, HANDLE in, HANDLE out, const CQuadWord& offset,
                        const CQuadWord& curInOffset, BOOL ignoreReadErrOnOut)
{
    char* bufIn = (char*)malloc(ASYNC_COPY_BUF_SIZE);
    char* bufOut = (char*)malloc(ASYNC_COPY_BUF_SIZE);

    DWORD startTime = GetTickCount();
    DWORD rutineStartTime = startTime;
    CQuadWord lastOffset = offset;
    int roundNum = 1;
    DWORD curBufSize = RETRYCOPY_TAIL_MINSIZE;
    DWORD lastRoundStartTime = 0;
    DWORD lastRoundBufSize = 0;
    BOOL searchLongLastingBlock = TRUE;
    BOOL ok;
    while (1)
    {
        DWORD roundStartTime = GetTickCount();
        ok = FALSE;
        CQuadWord start;
        start.Value = lastOffset.Value > curBufSize ? lastOffset.Value - curBufSize : 0;
        DWORD size = (DWORD)(lastOffset.Value - start.Value);
        if (size == 0)
        {
            ok = TRUE;
            break; // nothing to verify
        }
#ifdef WORKER_COPY_DEBUG_MSG
        TRACE_I("CheckTailOfOutFile(): check: " << start.Value << " - " << lastOffset.Value << ", size: " << size);
#endif // WORKER_COPY_DEBUG_MSG
        if (asyncPar == NULL)
        {
            if (SalSetFilePointer(in, start))
            { // set the 'start' offset in the input
                if (SalSetFilePointer(out, start))
                { // set the 'start' offset in the output
                    DWORD read;
                    if (ReadFile(out, bufOut, size, &read, NULL) && read == size)
                    { // read 'size' bytes into the output buffer (fails if opened without read access)
                        if (ReadFile(in, bufIn, size, &read, NULL) && read == size)
                        {                                         // read 'size' bytes into the input buffer
                            if (memcmp(bufIn, bufOut, size) == 0) // compare whether the input/output buffers match
                                ok = TRUE;
                            else
                                TRACE_I("CheckTailOfOutFile(): tail of target file is different from source file, tail without differences: " << (offset.Value - lastOffset.Value));
                        }
                        else
                            CheckTailOfOutFileShowErr("Unable to read IN file.");
                    }
                    else
                    {
                        if (ignoreReadErrOnOut) // if the input file failed earlier, ignore that we cannot read the output (input was reopened, output has remained open)
                        {
                            CheckTailOfOutFileShowErr("Unable to read OUT file, but it was not broken, so it's no problem.");
                            ok = TRUE;
                            break;
                        }
                        else
                            CheckTailOfOutFileShowErr("Unable to read OUT file.");
                    }
                }
                else
                    CheckTailOfOutFileShowErr("Unable to set file pointer to start offset in OUT file.");
            }
            else
                CheckTailOfOutFileShowErr("Unable to set file pointer to start offset in IN file.");
        }
        else
        {
            // asynchronously read the block starting at 'start' of length 'size' bytes from in and out, then compare
            DWORD readOut;
            if ((ReadFile(out, bufOut, size, NULL,
                          asyncPar->InitOverlappedWithOffset(0, start)) ||
                 GetLastError() == ERROR_IO_PENDING) &&
                GetOverlappedResult(out, asyncPar->GetOverlapped(0), &readOut, TRUE))
            {
                DWORD readIn;
                if ((ReadFile(in, bufIn, size, NULL,
                              asyncPar->InitOverlappedWithOffset(1, start)) ||
                     GetLastError() == ERROR_IO_PENDING) &&
                    GetOverlappedResult(in, asyncPar->GetOverlapped(1), &readIn, TRUE))
                {
                    if (readOut != size || readIn != size ||
                        memcmp(bufIn, bufOut, size) != 0) // compare whether the input/output buffers match
                    {
                        TRACE_I("CheckTailOfOutFile(): tail of target file is different from source file (async), tail without differences: " << (offset.Value - lastOffset.Value));
                    }
                    else
                        ok = TRUE;
                }
                else
                    CheckTailOfOutFileShowErr("Unable to read IN file (async).");
            }
            else
            {
                if (ignoreReadErrOnOut) // if the input file failed earlier, ignore that we cannot read the output (input was reopened, output has remained open)
                {
                    CheckTailOfOutFileShowErr("Unable to read OUT file (async), but it was not broken, so it's no problem.");
                    ok = TRUE;
                    break;
                }
                else
                    CheckTailOfOutFileShowErr("Unable to read OUT file (async).");
            }
        }
        if (!ok)
            break;
        lastOffset = start;
        DWORD curBufSizeBackup = curBufSize;
        if (roundNum > 1)
        {
            DWORD ti = GetTickCount();
            if (searchLongLastingBlock)
            {
                DWORD t1 = roundStartTime - lastRoundStartTime;
                DWORD t2 = ti - roundStartTime;
                if (roundNum == 2 && t1 > 300 && 10 * t2 < t1) // first iteration waits for the disk/network to be ready, shift the start time (so we spend the configured time reading instead of just waiting)
                {
#ifdef WORKER_COPY_DEBUG_MSG
                    TRACE_I("CheckTailOfOutFile(): detected long lasting first block, start time shifted by " << ((roundStartTime - startTime) / 1000.0) << " secs.");
#endif // WORKER_COPY_DEBUG_MSG
                    startTime = roundStartTime;
                }
                else
                {
                    if (t2 > 1000 && ((curBufSize * 10) / lastRoundBufSize) * t1 < t2)
                    { // unexpectedly long block read, likely waiting for disk "verification" or similar; ignore this block once so the overall check still behaves normally
                        searchLongLastingBlock = FALSE;
                        DWORD sh = t2 - ((unsigned __int64)curBufSize * t1) / lastRoundBufSize;
#ifdef WORKER_COPY_DEBUG_MSG
                        TRACE_I("CheckTailOfOutFile(): detected long lasting block, start time shifted by " << (sh / 1000.0) << " secs.");
#endif // WORKER_COPY_DEBUG_MSG
                        startTime += sh;
                    }
                }
            }
            if (ti - startTime > RETRYCOPY_TESTINGTIME)
                break; // we have been reading long enough; stop after the mandatory two rounds
            if (ti - roundStartTime < 300 && curBufSize < ASYNC_COPY_BUF_SIZE)
            { // when reading is fast enough, enlarge the buffer to avoid excessive reverse seeking (toward the beginning of the file)
                curBufSize *= 2;
                if (curBufSize > ASYNC_COPY_BUF_SIZE)
                    curBufSize = ASYNC_COPY_BUF_SIZE;
            }
        }
        roundNum++;
        lastRoundStartTime = roundStartTime;
        lastRoundBufSize = curBufSizeBackup;
    }

    if (ok && asyncPar == NULL) // reposition input/output to required offsets
    {
        if (!SalSetFilePointer(in, curInOffset))
        {
            CheckTailOfOutFileShowErr("Unable to set file pointer back to current offset in IN file.");
            ok = FALSE;
        }
        if (ok && !SalSetFilePointer(out, offset))
        {
            CheckTailOfOutFileShowErr("Unable to set file pointer back to current offset in OUT file.");
            ok = FALSE;
        }
    }
#ifdef WORKER_COPY_DEBUG_MSG
    if (!ok)
        TRACE_I("CheckTailOfOutFile(): aborting Retry...");
    else
    {
        TRACE_I("CheckTailOfOutFile(): " << (offset.Value - lastOffset.Value) / 1024.0 << " KB tested in " << (GetTickCount() - rutineStartTime) / 1000.0 << " secs (clear read time: " << (GetTickCount() - startTime) / 1000.0 << " secs).");
    }
#endif // WORKER_COPY_DEBUG_MSG
    free(bufIn);
    free(bufOut);
    return ok;
}

// copies ADS into the newly created file/directory
// returns FALSE only when cancelled; success + Skip both return TRUE; Skip sets 'skip'
// (when not NULL) to TRUE
BOOL DoCopyADS(HWND hProgressDlg, const char* sourceName, BOOL isDir, const char* targetName,
               CQuadWord const& totalDone, CQuadWord& operDone, CQuadWord const& operTotal,
               CProgressDlgData& dlgData, COperations* script, BOOL* skip, void* buffer)
{
    BOOL doCopyADSRet = TRUE;
    BOOL lowMemory;
    DWORD adsWinError;
    wchar_t** streamNames;
    int streamNamesCount;
    BOOL skipped = FALSE;
    CQuadWord lastTransferredFileSize, finalTransferredFileSize;
    script->GetTFSandResetTrSpeedIfNeeded(&lastTransferredFileSize);
    finalTransferredFileSize = lastTransferredFileSize;
    if (operTotal > operDone) // it should always be at least equal, but we play it safe...
        finalTransferredFileSize += (operTotal - operDone);

COPY_ADS_AGAIN:

    if (CheckFileOrDirADS(sourceName, isDir, NULL, &streamNames, &streamNamesCount,
                          &lowMemory, &adsWinError, 0, NULL, NULL) &&
        !lowMemory && streamNames != NULL)
    {                                  // we have the list of ADS, let's try to copy them to the target file/directory
        std::wstring sourceBase = WorkerOperationPathW(sourceName);
        std::wstring targetBase = WorkerOperationPathW(targetName);
        if (!sourceBase.empty() && sourceBase.back() == L'\\') sourceBase.pop_back();
        if (!targetBase.empty() && targetBase.back() == L'\\') targetBase.pop_back();

        int bufferSize = script->RemovableSrcDisk || script->RemovableTgtDisk ? REMOVABLE_DISK_COPY_BUFFER : OPERATION_BUFFER;

        char nameBuf[2 * MAX_PATH];
        BOOL endProcessing = FALSE;
        CQuadWord operationDone;
        int i;
        for (i = 0; i < streamNamesCount; i++)
        {
            const std::wstring sourceStream = sourceBase + streamNames[i];
            const std::wstring targetStream = targetBase + streamNames[i];
            const wchar_t* srcName = sourceStream.c_str();
            const wchar_t* tgtName = targetStream.c_str();

        COPY_AGAIN_ADS:

            operationDone = CQuadWord(0, 0);
            int limitBufferSize = bufferSize;
            script->SetTFSandProgressSize(lastTransferredFileSize, totalDone + operDone, &limitBufferSize, bufferSize);

            BOOL doNextFile = FALSE;
            while (1)
            {
                HANDLE in = CreateFileW(srcName, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                        OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
                HANDLES_ADD_EX(__otQuiet, in != INVALID_HANDLE_VALUE, __htFile,
                               __hoCreateFile, in, GetLastError(), TRUE);
                if (in != INVALID_HANDLE_VALUE)
                {
                    CQuadWord fileSize;
                    fileSize.LoDWord = GetFileSize(in, &fileSize.HiDWord);
                    if (fileSize.LoDWord == INVALID_FILE_SIZE && GetLastError() != NO_ERROR)
                    {
                        DWORD err = GetLastError();
                        TRACE_E("GetFileSize(some ADS of " << sourceName << "): unexpected error: " << GetErrorText(err));
                        fileSize.SetUI64(0);
                    }

                    while (1)
                    {
                        HANDLE out = CreateFileW(tgtName, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
                        HANDLES_ADD_EX(__otQuiet, out != INVALID_HANDLE_VALUE, __htFile,
                                       __hoCreateFile, out, GetLastError(), TRUE);

                        BOOL canOverwriteMACADSs = TRUE;

                    COPY_OVERWRITE:

                        if (out != INVALID_HANDLE_VALUE)
                        {
                            canOverwriteMACADSs = FALSE;

                            // if possible, pre-allocate the required space (avoids disk fragmentation and smooths writes to floppies)
                            BOOL wholeFileAllocated = FALSE;
                            if (fileSize > CQuadWord(limitBufferSize, 0) && // pointless to pre-allocate below the copy buffer size
                                fileSize < CQuadWord(0, 0x80000000))        // file size must be positive (otherwise seeking fails – values above 8 EB, so practically never)
                            {
                                BOOL fatal = TRUE;
                                BOOL ignoreErr = FALSE;
                                if (SalSetFilePointer(out, fileSize))
                                {
                                    if (SetEndOfFile(out))
                                    {
                                        if (SetFilePointer(out, 0, NULL, FILE_BEGIN) == 0)
                                        {
                                            fatal = FALSE;
                                            wholeFileAllocated = TRUE;
                                        }
                                    }
                                    else
                                    {
                                        if (GetLastError() == ERROR_DISK_FULL)
                                            ignoreErr = TRUE; // low disk space
                                    }
                                }
                                if (fatal)
                                {
                                    if (!ignoreErr)
                                    {
                                        DWORD err = GetLastError();
                                        TRACE_E("DoCopyADS(): unable to allocate whole file size before copy operation, please report under what conditions this occurs! GetLastError(): " << GetErrorText(err));
                                    }

                                    // try truncating the file to zero so closing it does not trigger unnecessary writes
                                    SetFilePointer(out, 0, NULL, FILE_BEGIN);
                                    SetEndOfFile(out);

                                    HANDLES(CloseHandle(out));
                                    out = INVALID_HANDLE_VALUE;
                                    if (DeleteFileW(tgtName))
                                    {
                                        out = CreateFileW(tgtName, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
                                        HANDLES_ADD_EX(__otQuiet, out != INVALID_HANDLE_VALUE, __htFile,
                                                       __hoCreateFile, out, GetLastError(), TRUE);
                                        if (out == INVALID_HANDLE_VALUE)
                                            goto CREATE_ERROR_ADS;
                                    }
                                    else
                                        goto CREATE_ERROR_ADS;
                                }
                            }

                            DWORD read;
                            DWORD written;
                            while (1)
                            {
                                if (ReadFile(in, buffer, limitBufferSize, &read, NULL))
                                {
                                    if (read == 0)
                                        break;                                                     // EOF
                                    if (!script->ChangeSpeedLimit)                                 // if the speed limit can change, this is not a "suitable" place to wait
                                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                    if (*dlgData.CancelWorker)
                                    {
                                    COPY_ERROR_ADS:

                                        if (in != NULL)
                                            HANDLES(CloseHandle(in));
                                        if (out != NULL)
                                        {
                                            if (wholeFileAllocated)
                                                SetEndOfFile(out); // otherwise on a floppy the remaining bytes would be written
                                            HANDLES(CloseHandle(out));
                                        }
                                        DeleteFileW(tgtName);
                                        doCopyADSRet = FALSE;
                                        endProcessing = TRUE;
                                        break;
                                    }

                                    while (1)
                                    {
                                        if (WriteFile(out, buffer, read, &written, NULL) && read == written)
                                            break;

                                    WRITE_ERROR_ADS:

                                        DWORD err;
                                        err = GetLastError();

                                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                        if (*dlgData.CancelWorker)
                                            goto COPY_ERROR_ADS;

                                        if (dlgData.SkipAllFileADSWrite)
                                            goto SKIP_COPY_ADS;

                                        int ret;
                                        ret = IDCANCEL;
                                        char* data[4];
                                        data[0] = (char*)&ret;
                                        data[1] = LoadStr(IDS_ERRORWRITINGADS);
                                        WideCharToMultiByte(CP_ACP, 0, tgtName, -1, nameBuf, 2 * MAX_PATH, NULL, NULL);
                                        nameBuf[2 * MAX_PATH - 1] = 0;
                                        CutADSNameSuffix(nameBuf);
                                        data[2] = nameBuf;
                                        if (err == NO_ERROR && read != written)
                                            err = ERROR_DISK_FULL;
                                        data[3] = GetErrorText(err);
                                        SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                                        switch (ret)
                                        {
                                        case IDRETRY: // on a network we must reopen the handle; local access would not allow sharing
                                        {
                                            if (in == NULL && out == NULL)
                                            {
                                                DeleteFileW(tgtName);
                                                goto COPY_AGAIN_ADS;
                                            }
                                            if (out != NULL)
                                            {
                                                if (wholeFileAllocated)
                                                    SetEndOfFile(out);     // otherwise on a floppy the remaining bytes would be written
                                                HANDLES(CloseHandle(out)); // close the invalid handle
                                            }
                                            out = CreateFileW(tgtName, GENERIC_WRITE | GENERIC_READ, 0, NULL, OPEN_ALWAYS,
                                                              FILE_FLAG_SEQUENTIAL_SCAN, NULL);
                                            HANDLES_ADD_EX(__otQuiet, out != INVALID_HANDLE_VALUE, __htFile,
                                                           __hoCreateFile, out, GetLastError(), TRUE);
                                            if (out != INVALID_HANDLE_VALUE) // opened successfully; now adjust the offset
                                            {
                                                LONG lo, hi;
                                                lo = GetFileSize(out, (DWORD*)&hi);
                                                if (lo == INVALID_FILE_SIZE && GetLastError() != NO_ERROR ||
                                                    CQuadWord(lo, hi) < operationDone ||
                                                    !CheckTailOfOutFile(NULL, in, out, operationDone, operationDone + CQuadWord(read, 0), FALSE))
                                                { // cannot determine the size or the file is too small; restart the entire copy
                                                    HANDLES(CloseHandle(in));
                                                    HANDLES(CloseHandle(out));
                                                    DeleteFileW(tgtName);
                                                    goto COPY_AGAIN_ADS;
                                                }
                                            }
                                            else // still cannot open; problem persists
                                            {
                                                out = NULL;
                                                goto WRITE_ERROR_ADS;
                                            }
                                            break;
                                        }

                                        case IDB_SKIPALL:
                                            dlgData.SkipAllFileADSWrite = TRUE;
                                        case IDB_SKIP:
                                        {
                                        SKIP_COPY_ADS:

                                            if (in != NULL)
                                                HANDLES(CloseHandle(in));
                                            if (out != NULL)
                                            {
                                                if (wholeFileAllocated)
                                                    SetEndOfFile(out); // otherwise on a floppy the remaining bytes would be written
                                                HANDLES(CloseHandle(out));
                                            }
                                            DeleteFileW(tgtName);
                                            if (skip != NULL)
                                                *skip = TRUE;
                                            skipped = TRUE;
                                            endProcessing = TRUE;
                                            break;
                                        }

                                        case IDCANCEL:
                                            goto COPY_ERROR_ADS;
                                        }
                                        if (endProcessing)
                                            break;
                                    }
                                    if (endProcessing)
                                        break;
                                    if (!script->ChangeSpeedLimit)                                 // when the speed limit can change, this is not a suitable wait point
                                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                    if (*dlgData.CancelWorker)
                                        goto COPY_ERROR_ADS;

                                    script->AddBytesToSpeedMetersAndTFSandPS(read, FALSE, bufferSize, &limitBufferSize);

                                    if (!script->ChangeSpeedLimit)                                 // when the speed limit can change, this is not a suitable wait point
                                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                    operationDone += CQuadWord(read, 0);
                                    SetProgressWithoutSuspend(hProgressDlg, CaclProg(operDone + operationDone, operTotal),
                                                              CaclProg(totalDone + operDone + operationDone, script->TotalSize),
                                                              dlgData);

                                    if (script->ChangeSpeedLimit)                                  // speed limit may change; this is the right place to wait until the
                                    {                                                              // worker resumes and fetch a fresh copy buffer size
                                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                        script->GetNewBufSize(&limitBufferSize, bufferSize);
                                    }
                                }
                                else
                                {
                                READ_ERROR_ADS:

                                    DWORD err;
                                    err = GetLastError();
                                    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                    if (*dlgData.CancelWorker)
                                        goto COPY_ERROR_ADS;

                                    if (dlgData.SkipAllFileADSRead)
                                        goto SKIP_COPY_ADS;

                                    int ret = IDCANCEL;
                                    char* data[4];
                                    data[0] = (char*)&ret;
                                    data[1] = LoadStr(IDS_ERRORREADINGADS);
                                    WideCharToMultiByte(CP_ACP, 0, srcName, -1, nameBuf, 2 * MAX_PATH, NULL, NULL);
                                    nameBuf[2 * MAX_PATH - 1] = 0;
                                    CutADSNameSuffix(nameBuf);
                                    data[2] = nameBuf;
                                    data[3] = GetErrorText(err);
                                    SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                                    switch (ret)
                                    {
                                    case IDRETRY:
                                    {
                                        if (in != NULL)
                                            HANDLES(CloseHandle(in)); // close the invalid handle

                                        in = CreateFileW(srcName, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                                         OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
                                        HANDLES_ADD_EX(__otQuiet, in != INVALID_HANDLE_VALUE, __htFile,
                                                       __hoCreateFile, in, GetLastError(), TRUE);
                                        if (in != INVALID_HANDLE_VALUE) // opened successfully; now adjust the offset
                                        {
                                            LONG lo, hi;
                                            lo = GetFileSize(in, (DWORD*)&hi);
                                            if (lo == INVALID_FILE_SIZE && GetLastError() != NO_ERROR ||
                                                CQuadWord(lo, hi) < operationDone ||
                                                !CheckTailOfOutFile(NULL, in, out, operationDone, operationDone, TRUE))
                                            { // cannot obtain size or the file is too small; restart the entire operation
                                                HANDLES(CloseHandle(in));
                                                if (wholeFileAllocated)
                                                    SetEndOfFile(out); // otherwise on a floppy the remaining bytes would be written
                                                HANDLES(CloseHandle(out));
                                                DeleteFileW(tgtName);
                                                goto COPY_AGAIN_ADS;
                                            }
                                        }
                                        else // still cannot open; problem persists
                                        {
                                            in = NULL;
                                            goto READ_ERROR_ADS;
                                        }
                                        break;
                                    }
                                    case IDB_SKIPALL:
                                        dlgData.SkipAllFileADSRead = TRUE;
                                    case IDB_SKIP:
                                        goto SKIP_COPY_ADS;
                                    case IDCANCEL:
                                        goto COPY_ERROR_ADS;
                                    }
                                }
                            }
                            if (endProcessing)
                                break;

                            if (wholeFileAllocated &&     // the entire target layout was pre-allocated
                                operationDone < fileSize) // and the source file shrank
                            {
                                if (!SetEndOfFile(out)) // trim it here
                                {
                                    written = read = 0;
                                    goto WRITE_ERROR_ADS;
                                }
                            }

                            // commented out because it sets the time of the file/directory that owns the ADS instead of the ADS timestamps
                            //              FILETIME creation, lastAccess, lastWrite;
                            //              GetFileTime(in, NULL /*&creation*/, NULL /*&lastAccess*/, &lastWrite);
                            //              SetFileTime(out, NULL /*&creation*/, NULL /*&lastAccess*/, &lastWrite);

                            HANDLES(CloseHandle(in));
                            if (!HANDLES(CloseHandle(out))) // even after a failed call we assume the handle is closed,
                            {                               // see https://forum.altap.cz/viewtopic.php?f=6&t=8455
                                in = out = NULL;            // (reports that the target file can be deleted, so its handle was not left open)
                                written = read = 0;
                                goto WRITE_ERROR_ADS;
                            }

                            // commented out because it sets the attributes of the file/directory that owns the ADS instead of the ADS attributes
                            //              DWORD attr = DynGetFileAttributesW(srcName);
                            //              if (attr != INVALID_FILE_ATTRIBUTES) DynSetFileAttributesW(tgtName, attr);

                            operDone += operationDone;
                            lastTransferredFileSize += operationDone;
                            doNextFile = TRUE;
                        }
                        else
                        {
                        CREATE_ERROR_ADS:

                            DWORD err = GetLastError();

                            // Macintosh compatibility: NTFS automatically creates ADS entries myFile:Afp_Resource and myFile:Afp_AfpInfo,
                            // overwrite them silently with the versions from the source file
                            if (canOverwriteMACADSs &&
                                (err == ERROR_FILE_EXISTS || err == ERROR_ALREADY_EXISTS) &&
                                (_wcsnicmp(streamNames[i], L":Afp_Resource", 13) == 0 &&
                                     (streamNames[i][13] == 0 || streamNames[i][13] == L':') ||
                                 _wcsnicmp(streamNames[i], L":Afp_AfpInfo", 12) == 0 &&
                                     (streamNames[i][12] == 0 || streamNames[i][12] == L':')))
                            {
                                out = CreateFileW(tgtName, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                                                  FILE_FLAG_SEQUENTIAL_SCAN, NULL);
                                HANDLES_ADD_EX(__otQuiet, out != INVALID_HANDLE_VALUE, __htFile,
                                               __hoCreateFile, out, GetLastError(), TRUE);

                                canOverwriteMACADSs = FALSE;
                                goto COPY_OVERWRITE;
                            }

                            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                            if (*dlgData.CancelWorker)
                                goto CANCEL_OPEN2_ADS;

                            if (dlgData.SkipAllFileADSOpenOut)
                                goto SKIP_OPEN_OUT_ADS;

                            if (dlgData.IgnoreAllADSOpenOutErr)
                                goto IGNORE_OPENOUTADS;

                            int ret;
                            ret = IDCANCEL;
                            char* data[4];
                            data[0] = (char*)&ret;
                            data[1] = LoadStr(IDS_ERROROPENINGADS);
                            WideCharToMultiByte(CP_ACP, 0, tgtName, -1, nameBuf, 2 * MAX_PATH, NULL, NULL);
                            nameBuf[2 * MAX_PATH - 1] = 0;
                            CutADSNameSuffix(nameBuf);
                            data[2] = nameBuf;
                            data[3] = GetErrorText(err);
                            SendMessage(hProgressDlg, WM_USER_DIALOG, 8, (LPARAM)data);
                            switch (ret)
                            {
                            case IDRETRY:
                                break;

                            case IDB_IGNOREALL:
                                dlgData.IgnoreAllADSOpenOutErr = TRUE; // break is intentionally omitted here
                            case IDB_IGNORE:
                            {
                            IGNORE_OPENOUTADS:

                                HANDLES(CloseHandle(in));
                                operDone += fileSize;
                                lastTransferredFileSize += fileSize;
                                script->SetTFSandProgressSize(lastTransferredFileSize, totalDone + operDone);
                                doNextFile = TRUE;
                                break;
                            }

                            case IDB_SKIPALL:
                                dlgData.SkipAllFileADSOpenOut = TRUE;
                            case IDB_SKIP:
                            {
                            SKIP_OPEN_OUT_ADS:

                                HANDLES(CloseHandle(in));
                                if (skip != NULL)
                                    *skip = TRUE;
                                skipped = TRUE;
                                endProcessing = TRUE;
                                break;
                            }

                            case IDCANCEL:
                            {
                            CANCEL_OPEN2_ADS:

                                HANDLES(CloseHandle(in));
                                doCopyADSRet = FALSE;
                                endProcessing = TRUE;
                                break;
                            }
                            }
                        }
                        if (doNextFile || endProcessing)
                            break;
                    }
                }
                else
                {
                    DWORD err = GetLastError();
                    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                    if (*dlgData.CancelWorker)
                    {
                        doCopyADSRet = FALSE;
                        endProcessing = TRUE;
                        break;
                    }

                    if (dlgData.SkipAllFileADSOpenIn)
                        goto SKIP_OPEN_IN_ADS;

                    int ret;
                    ret = IDCANCEL;
                    char* data[4];
                    data[0] = (char*)&ret;
                    data[1] = LoadStr(IDS_ERROROPENINGADS);
                    WideCharToMultiByte(CP_ACP, 0, srcName, -1, nameBuf, 2 * MAX_PATH, NULL, NULL);
                    nameBuf[2 * MAX_PATH - 1] = 0;
                    CutADSNameSuffix(nameBuf);
                    data[2] = nameBuf;
                    data[3] = GetErrorText(err);
                    SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                    switch (ret)
                    {
                    case IDRETRY:
                        break;

                    case IDB_SKIPALL:
                        dlgData.SkipAllFileADSOpenIn = TRUE;
                    case IDB_SKIP:
                    {
                    SKIP_OPEN_IN_ADS:

                        if (skip != NULL)
                            *skip = TRUE;
                        skipped = TRUE;
                        endProcessing = TRUE;
                        break;
                    }

                    case IDCANCEL:
                    {
                        doCopyADSRet = FALSE;
                        endProcessing = TRUE;
                        break;
                    }
                    }
                }
                if (doNextFile || endProcessing)
                    break;
            }
            if (endProcessing)
                break;
        }

        for (i = 0; i < streamNamesCount; i++)
            free(streamNames[i]);
        free(streamNames);
    }
    else
    {
        if (adsWinError != NO_ERROR) // display the Windows error (low-memory warning goes only to TRACE_E)
        {
            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
                return FALSE;

            if (dlgData.IgnoreAllADSReadErr)
                goto IGNORE_ADS;

            int ret;
            ret = IDCANCEL;
            char* data[3];
            data[0] = (char*)&ret;
            data[1] = (char*)sourceName;
            data[2] = GetErrorText(adsWinError);
            SendMessage(hProgressDlg, WM_USER_DIALOG, 6, (LPARAM)data);
            switch (ret)
            {
            case IDRETRY:
                goto COPY_ADS_AGAIN;

            case IDB_IGNOREALL:
                dlgData.IgnoreAllADSReadErr = TRUE; // break is intentionally omitted here
            case IDB_IGNORE:
            {
            IGNORE_ADS:

                script->SetTFSandProgressSize(finalTransferredFileSize, totalDone + operTotal);

                SetProgress(hProgressDlg, 0, CaclProg(totalDone + operTotal, script->TotalSize), dlgData);
                return TRUE;
            }

            case IDCANCEL:
                return FALSE;
            }
        }
        if (lowMemory)
            doCopyADSRet = FALSE; // lack of memory -> cancel the operation
    }
    if (doCopyADSRet && skipped)
    {
        script->SetTFSandProgressSize(finalTransferredFileSize, totalDone + operTotal);

        SetProgress(hProgressDlg, 0, CaclProg(totalDone + operTotal, script->TotalSize), dlgData);
    }
    return doCopyADSRet;
}

HANDLE SalCreateFileEx(const char* fileName, DWORD desiredAccess,
                       DWORD shareMode, DWORD flagsAndAttributes, BOOL* encryptionNotSupported)
{
    HANDLE out = NOHANDLES(WorkerOpenFile(fileName, NULL, desiredAccess, shareMode, NULL,
                                      CREATE_NEW, flagsAndAttributes, NULL));
    if (out == INVALID_HANDLE_VALUE)
    {
        DWORD err = GetLastError();
        if (encryptionNotSupported != NULL && (flagsAndAttributes & FILE_ATTRIBUTE_ENCRYPTED))
        { // when the target disk cannot create an Encrypted file (observed on NTFS network disk (tested on share from XP) while logged in under a different username than we have in the system (on the current console) - the remote machine has a same-named user without a password, so it cannot be used over the network)
            out = NOHANDLES(WorkerOpenFile(fileName, NULL, desiredAccess, shareMode, NULL,
                                       CREATE_NEW, (flagsAndAttributes & ~(FILE_ATTRIBUTE_ENCRYPTED | FILE_ATTRIBUTE_READONLY)), NULL));
            if (out != INVALID_HANDLE_VALUE)
            {
                *encryptionNotSupported = TRUE;
                NOHANDLES(CloseHandle(out));
                out = INVALID_HANDLE_VALUE;
                if (!DeleteFileW(WorkerOperationPathW(fileName).c_str())) // XP and Vista ignore this scenario, so do the same (at worst warn user that a zero-length file was added on disk and cannot be deleted)
                    TRACE_I("Unable to delete testing target file: " << fileName);
            }
        }
        if (err == ERROR_FILE_EXISTS || // check whether this is merely overwriting the DOS name
            err == ERROR_ALREADY_EXISTS ||
            err == ERROR_ACCESS_DENIED)
        {
            WIN32_FIND_DATA data;
            HANDLE find = HANDLES_Q(FindFirstFile(fileName, &data));
            if (find != INVALID_HANDLE_VALUE)
            {
                HANDLES(FindClose(find));
                if (err != ERROR_ACCESS_DENIED || (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                {
                    const char* tgtName = SalPathFindFileName(fileName);
                    if (StrICmp(tgtName, data.cAlternateFileName) == 0 && // match only for DOS name
                        StrICmp(tgtName, data.cFileName) != 0)            // (full name differs)
                    {
                        // rename ("tidy up") the file/directory with the conflicting DOS name to a temporary 8.3 name (no extra DOS name needed)
                        char tmpName[MAX_PATH + 20];
                        lstrcpyn(tmpName, fileName, MAX_PATH);
                        CutDirectory(tmpName);
                        SalPathAddBackslash(tmpName, MAX_PATH + 20);
                        char* tmpNamePart = tmpName + strlen(tmpName);
                        char origFullName[MAX_PATH];
                        if (SalPathAppend(tmpName, data.cFileName, MAX_PATH))
                        {
                            strcpy(origFullName, tmpName);
                            DWORD num = (GetTickCount() / 10) % 0xFFF;
                            DWORD origFullNameAttr = SalGetFileAttributes(origFullName);
                            while (1)
                            {
                                sprintf(tmpNamePart, "sal%03X", num++);
                                if (SalMoveFile(origFullName, tmpName))
                                    break;
                                DWORD e = GetLastError();
                                if (e != ERROR_FILE_EXISTS && e != ERROR_ALREADY_EXISTS)
                                {
                                    tmpName[0] = 0;
                                    break;
                                }
                            }
                            if (tmpName[0] != 0) // if we successfully "tidied" the conflicting file, try creating
                            {                    // the target file again, then restore the original name
                                out = NOHANDLES(WorkerOpenFile(fileName, NULL, desiredAccess, shareMode, NULL,
                                                           CREATE_NEW, flagsAndAttributes, NULL));
                                if (out == INVALID_HANDLE_VALUE && encryptionNotSupported != NULL &&
                                    (flagsAndAttributes & FILE_ATTRIBUTE_ENCRYPTED))
                                { // when the target disk cannot create an Encrypted file (observed on NTFS network disk (tested on share from XP) while logged in under a different username than we have in the system (on the current console) - the remote machine has a same-named user without a password, so it cannot be used over the network)
                                    out = NOHANDLES(WorkerOpenFile(fileName, NULL, desiredAccess, shareMode, NULL,
                                                               CREATE_NEW, (flagsAndAttributes & ~(FILE_ATTRIBUTE_ENCRYPTED | FILE_ATTRIBUTE_READONLY)), NULL));
                                    if (out != INVALID_HANDLE_VALUE)
                                    {
                                        *encryptionNotSupported = TRUE;
                                        NOHANDLES(CloseHandle(out));
                                        out = INVALID_HANDLE_VALUE;
                                        if (!DeleteFileW(WorkerOperationPathW(fileName).c_str())) // XP and Vista ignore this scenario, so do the same (at worst warn user that a zero-length file was added on disk and cannot be deleted)
                                            TRACE_E("Unable to delete testing target file: " << fileName);
                                    }
                                }
                                if (!SalMoveFile(tmpName, origFullName))
                                { // this apparently can happen; inexplicably, Windows creates a file named origFullName instead of fileName (the DOS name)
                                    TRACE_I("Unexpected situation in SalCreateFileEx(): unable to rename file from tmp-name to original long file name! " << origFullName);

                                    if (out != INVALID_HANDLE_VALUE)
                                    {
                                        NOHANDLES(CloseHandle(out));
                                        out = INVALID_HANDLE_VALUE;
                                        DeleteFileW(WorkerOperationPathW(fileName).c_str());
                                        if (!SalMoveFile(tmpName, origFullName))
                                            TRACE_E("Fatal unexpected situation in SalCreateFileEx(): unable to rename file from tmp-name to original long file name! " << origFullName);
                                    }
                                }
                                else
                                {
                                    if ((origFullNameAttr & FILE_ATTRIBUTE_ARCHIVE) == 0)
                                        SetFileAttributes(origFullName, origFullNameAttr); // leave without extra handling or retry; not critical (normally toggles unpredictably)
                                }
                            }
                        }
                        else
                            TRACE_E("SalCreateFileEx(): Original full file name is too long, unable to bypass only-dos-name-overwrite problem!");
                    }
                }
            }
        }
        if (out == INVALID_HANDLE_VALUE)
            SetLastError(err);
    }
    return out;
}

BOOL SyncOrAsyncDeviceIoControl(CAsyncCopyParams* asyncPar, HANDLE hDevice, DWORD dwIoControlCode,
                                LPVOID lpInBuffer, DWORD nInBufferSize, LPVOID lpOutBuffer,
                                DWORD nOutBufferSize, LPDWORD lpBytesReturned, DWORD* err)
{
    if (asyncPar->UseAsyncAlg) // asynchronous variant
    {
        if (!DeviceIoControl(hDevice, dwIoControlCode, lpInBuffer, nInBufferSize, lpOutBuffer,
                             nOutBufferSize, NULL, asyncPar->InitOverlapped(0)) &&
                GetLastError() != ERROR_IO_PENDING ||
            !GetOverlappedResult(hDevice, asyncPar->GetOverlapped(0), lpBytesReturned, TRUE))
        { // error, return FALSE
            *err = GetLastError();
            return FALSE;
        }
    }
    else // synchronous variant
    {
        if (!DeviceIoControl(hDevice, dwIoControlCode, lpInBuffer, nInBufferSize, lpOutBuffer,
                             nOutBufferSize, lpBytesReturned, NULL))
        { // error, return FALSE
            *err = GetLastError();
            return FALSE;
        }
    }
    *err = NO_ERROR;
    return TRUE;
}

void SetCompressAndEncryptedAttrs(const char* name, DWORD attr, HANDLE* out, BOOL openAlsoForRead,
                                  BOOL* encryptionNotSupported, CAsyncCopyParams* asyncPar, bool scopedTarget = false)
{
    const std::wstring nameW = WorkerOperationPathW(name);
    if (*out != INVALID_HANDLE_VALUE)
    {
        DWORD err = NO_ERROR;
        DWORD curAttr = INVALID_FILE_ATTRIBUTES;
        if (scopedTarget)
        {
            FILE_BASIC_INFO basic{};
            if (GetFileInformationByHandleEx(*out, FileBasicInfo, &basic, sizeof(basic)))
                curAttr = basic.FileAttributes;
        }
        else
            curAttr = GetFileAttributesW(nameW.c_str());
        if ((curAttr == INVALID_FILE_ATTRIBUTES ||
             (attr & FILE_ATTRIBUTE_COMPRESSED) != (curAttr & FILE_ATTRIBUTE_COMPRESSED)) &&
            (attr & FILE_ATTRIBUTE_COMPRESSED) == 0)
        {
            USHORT state = COMPRESSION_FORMAT_NONE;
            ULONG length;
            if (!SyncOrAsyncDeviceIoControl(asyncPar, *out, FSCTL_SET_COMPRESSION, &state,
                                            sizeof(USHORT), NULL, 0, &length, &err))
            {
                TRACE_I("SetCompressAndEncryptedAttrs(): Unable to set Compressed attribute for " << name << "! error=" << GetErrorText(err));
            }
        }
        if (!scopedTarget && (curAttr == INVALID_FILE_ATTRIBUTES ||
            (attr & FILE_ATTRIBUTE_ENCRYPTED) != (curAttr & FILE_ATTRIBUTE_ENCRYPTED)))
        { // SalCreateFileEx above likely failed
            err = NO_ERROR;
            HANDLES(CloseHandle(*out)); // close the file; otherwise we cannot change its encrypted attribute
            if (attr & FILE_ATTRIBUTE_ENCRYPTED)
            {
                if (!EncryptFileW(nameW.c_str()))
                {
                    err = GetLastError();
                    if (encryptionNotSupported != NULL)
                        *encryptionNotSupported = TRUE;
                }
            }
            else
            {
                if (!DecryptFileW(nameW.c_str(), 0))
                    err = GetLastError();
            }
            if (err != NO_ERROR)
                TRACE_I("SetCompressAndEncryptedAttrs(): Unable to set Encrypted attribute for " << name << "! error=" << GetErrorText(err));
            // reopen the existing file to continue writing
            *out = HANDLES_Q(CreateFileW(WorkerOperationPathW(name, nameW.c_str()).c_str(), GENERIC_WRITE | (openAlsoForRead ? GENERIC_READ : 0), 0, NULL, OPEN_ALWAYS,
                                        asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN, NULL));
            if (openAlsoForRead && *out == INVALID_HANDLE_VALUE) // problem: reopening failed, try write-only
            {
                *out = HANDLES_Q(CreateFileW(WorkerOperationPathW(name, nameW.c_str()).c_str(), GENERIC_WRITE, 0, NULL, OPEN_ALWAYS,
                                            asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN, NULL));
            }
            if (*out == INVALID_HANDLE_VALUE) // still a problem: cannot reopen; delete it + report an error
            {
                err = GetLastError();
                DeleteFileW(nameW.c_str());
                SetLastError(err);
            }
        }
        if (*out != INVALID_HANDLE_VALUE && // only when reopening succeeded (and we did not delete the file)
            (curAttr == INVALID_FILE_ATTRIBUTES ||
             (attr & FILE_ATTRIBUTE_COMPRESSED) != (curAttr & FILE_ATTRIBUTE_COMPRESSED)) &&
            (attr & FILE_ATTRIBUTE_COMPRESSED) != 0)
        {
            USHORT state = COMPRESSION_FORMAT_DEFAULT;
            ULONG length;
            if (!SyncOrAsyncDeviceIoControl(asyncPar, *out, FSCTL_SET_COMPRESSION, &state,
                                            sizeof(USHORT), NULL, 0, &length, &err))
            {
                TRACE_I("SetCompressAndEncryptedAttrs(): Unable to set Compressed attribute for " << name << "! error=" << GetErrorText(err));
            }
        }
    }
}

void CorrectCaseOfTgtName(char* tgtName, BOOL dataRead, WIN32_FIND_DATA* data)
{
    if (!dataRead)
    {
        HANDLE find = HANDLES_Q(FindFirstFile(tgtName, data));
        if (find != INVALID_HANDLE_VALUE)
            HANDLES(FindClose(find));
        else
            return; // failed to read data for the target file; abort
    }
    int len = (int)strlen(data->cFileName);
    int tgtNameLen = (int)strlen(tgtName);
    if (tgtNameLen >= len && StrICmp(tgtName + tgtNameLen - len, data->cFileName) == 0)
        memcpy(tgtName + tgtNameLen - len, data->cFileName, len);
}

void SetTFSandPSforSkippedFile(COperation* op, CQuadWord& lastTransferredFileSize,
                               COperations* script, const CQuadWord& pSize)
{
    if (op->FileSize < COPY_MIN_FILE_SIZE)
    {
        lastTransferredFileSize += op->FileSize;                      // file size
        if (op->Size > COPY_MIN_FILE_SIZE)                            // should always be at least COPY_MIN_FILE_SIZE, but be safe...
            lastTransferredFileSize += op->Size - COPY_MIN_FILE_SIZE; // add the ADS size
    }
    else
        lastTransferredFileSize += op->Size; // file size + ADS
    script->SetTFSandProgressSize(lastTransferredFileSize, pSize);
}

// The acceptance build uses the original copy implementation. Its opt-in
// hooks merely select the existing I/O mode, signal entry and inject one I/O
// failure; ordinary builds contain neither environment reads nor fault logic.
#ifdef SAM_UAC_THIN_COPY_TEST
static void ThinCopyTestSignal(const wchar_t* variable)
{
    wchar_t name[256]{};
    DWORD length = GetEnvironmentVariableW(variable, name, _countof(name));
    if (!length || length >= _countof(name))
        return;
    HANDLE event = OpenEventW(EVENT_MODIFY_STATE, FALSE, name);
    if (event)
    {
        SetEvent(event);
        CloseHandle(event);
    }
}

// Event observation must not change the error consumed by the worker.
static void ThinCopyTestSignalPreserve(const wchar_t* variable)
{
    const DWORD savedError = GetLastError();
    ThinCopyTestSignal(variable);
    SetLastError(savedError);
}

// Test-only scheduling window: the real UI may cancel before the worker
// takes ownership. Never wait indefinitely or ignore its cancel event.
static void ThinCopyTestHandleGate(Uac::ThinOpenKind kind, HANDLE cancel)
{
    wchar_t role[16]{};
    const DWORD roleLength = GetEnvironmentVariableW(L"SAM_UAC_TEST_HANDLE_ROLE", role, _countof(role));
    if (!roleLength || roleLength >= _countof(role))
        return;
    const bool matches = kind == Uac::ThinOpenKind::Source ? _wcsicmp(role, L"source") == 0 :
        (kind == Uac::ThinOpenKind::TargetCreate || kind == Uac::ThinOpenKind::TargetRetry || kind == Uac::ThinOpenKind::TargetReopenWrite ||
         kind == Uac::ThinOpenKind::TargetOverwrite) &&
        _wcsicmp(role, L"target") == 0;
    if (!matches)
        return;
    wchar_t name[256]{};
    const DWORD length = GetEnvironmentVariableW(L"SAM_UAC_TEST_HANDLE_RELEASE", name, _countof(name));
    if (!length || length >= _countof(name))
        return;
    HANDLE gate = OpenEventW(SYNCHRONIZE, FALSE, name);
    if (!gate)
        return;
    ThinCopyTestSignal(L"SAM_UAC_TEST_HANDLE_EVENT");
    HANDLE handles[] = {gate, cancel};
    WaitForMultipleObjects(cancel ? 2 : 1, handles, FALSE, 30000);
    CloseHandle(gate);
}

// Deterministic test-only race window after the old handle is closed.
static void ThinCopyTestRetryGate(const wchar_t* expected, HANDLE cancel)
{
    wchar_t role[16]{};
    const DWORD roleLength = GetEnvironmentVariableW(L"SAM_UAC_TEST_RETRY_ROLE", role, _countof(role));
    if (!roleLength || roleLength >= _countof(role) || _wcsicmp(role, expected) != 0)
        return;
    wchar_t name[256]{};
    const DWORD length = GetEnvironmentVariableW(L"SAM_UAC_TEST_RETRY_RELEASE", name, _countof(name));
    if (!length || length >= _countof(name))
        return;
    HANDLE gate = OpenEventW(SYNCHRONIZE, FALSE, name);
    if (!gate)
        return;
    ThinCopyTestSignal(L"SAM_UAC_TEST_RETRY_EVENT");
    HANDLE handles[] = {gate, cancel};
    WaitForMultipleObjects(cancel ? 2 : 1, handles, FALSE, 30000);
    CloseHandle(gate);
}

static bool ThinCopyTestFailure(const wchar_t* expected, volatile LONG* once)
{
    const DWORD savedError = GetLastError();
    wchar_t mode[32]{};
    DWORD length = GetEnvironmentVariableW(L"SAM_UAC_TEST_FAIL", mode, _countof(mode));
    const bool failed = length && length < _countof(mode) && _wcsicmp(mode, expected) == 0 &&
                        InterlockedCompareExchange(once, 1, 0) == 0;
    SetLastError(savedError);
    return failed;
}

// Observation must not change the error seen by the existing I/O state machine.
static void ThinCopyTestObserve(const wchar_t* name)
{
    const DWORD error = GetLastError();
    ThinCopyTestSignal(name);
    SetLastError(error);
}

// A completed nonzero write arms post-write faults in either I/O direction.
// This flag is test-only and must not treat an issued request as completion.
static volatile LONG thinTestWriteCompleted = 0;

static BOOL ThinCopyTestReadFile(HANDLE file, void* buffer, DWORD size, DWORD* read, OVERLAPPED* overlapped)
{
    static volatile LONG failed = 0;
    if (ThinCopyTestFailure(L"read", &failed) ||
        (InterlockedCompareExchange(&thinTestWriteCompleted, 0, 0) != 0 &&
         ThinCopyTestFailure(L"read-after-write", &failed)))
    {
        SetLastError(ERROR_READ_FAULT);
        ThinCopyTestObserve(overlapped ? L"SAM_UAC_TEST_ASYNC_READ_FAULT_EVENT" :
                                      L"SAM_UAC_TEST_SYNC_READ_FAULT_EVENT");
        return FALSE;
    }
    const BOOL result = ReadFile(file, buffer, size, read, overlapped);
    const DWORD error = GetLastError();
    if (!overlapped && result && read && *read != 0)
        ThinCopyTestObserve(L"SAM_UAC_TEST_SYNC_READ_COMPLETED_EVENT");
    if (overlapped && (result || error == ERROR_IO_PENDING))
    {
        ThinCopyTestObserve(L"SAM_UAC_TEST_ASYNC_READ_ISSUED_EVENT");
        ThinCopyTestObserve(result ? L"SAM_UAC_TEST_ASYNC_READ_INLINE_EVENT" :
                                   L"SAM_UAC_TEST_ASYNC_READ_PENDING_EVENT");
    }
    SetLastError(error);
    return result;
}

// This marker describes a full nonzero write completed by the operating
// system, never just an issued or pending asynchronous request. It is
// process-wide: acceptance needs a fresh process and one copy operation.
// Async writes can complete out of order; the marker does not establish
// a contiguous prefix or that all other outstanding I/O has drained.
static void ThinCopyTestMarkWriteCompleted(bool overlapped)
{
    const DWORD savedError = GetLastError();
    InterlockedExchange(&thinTestWriteCompleted, 1);
    ThinCopyTestObserve(overlapped ? L"SAM_UAC_TEST_ASYNC_WRITE_COMPLETED_EVENT" :
                                    L"SAM_UAC_TEST_SYNC_WRITE_COMPLETED_EVENT");
    SetLastError(savedError);
}

static BOOL ThinCopyTestWriteFile(HANDLE file, const void* buffer, DWORD size, DWORD* written, OVERLAPPED* overlapped)
{
    static volatile LONG failed = 0;
    if (ThinCopyTestFailure(L"write", &failed) ||
        (InterlockedCompareExchange(&thinTestWriteCompleted, 0, 0) != 0 &&
         ThinCopyTestFailure(L"write-after-completion", &failed)))
    {
        SetLastError(ERROR_WRITE_FAULT);
        ThinCopyTestObserve(L"SAM_UAC_TEST_WRITE_FAULT_EVENT");
        return FALSE;
    }
    const BOOL result = WriteFile(file, buffer, size, written, overlapped);
    const DWORD error = GetLastError();
    if (!overlapped && result && written && size != 0 && *written == size)
        ThinCopyTestMarkWriteCompleted(false);
    if (overlapped && (result || error == ERROR_IO_PENDING))
    {
        ThinCopyTestObserve(L"SAM_UAC_TEST_ASYNC_WRITE_ISSUED_EVENT");
        ThinCopyTestObserve(result ? L"SAM_UAC_TEST_ASYNC_WRITE_INLINE_EVENT" :
                                   L"SAM_UAC_TEST_ASYNC_WRITE_PENDING_EVENT");
    }
    SetLastError(error);
    return result;
}
#define THIN_COPY_READ ThinCopyTestReadFile
#define THIN_COPY_WRITE ThinCopyTestWriteFile
#else
#ifdef SAM_UAC_NATIVE_TREE_COPY
static void ThinCopyTestSignal(const wchar_t*) {}
static void ThinCopyTestSignalPreserve(const wchar_t*) {}
static void ThinCopyTestHandleGate(Uac::ThinOpenKind, HANDLE) {}
static void ThinCopyTestRetryGate(const wchar_t*, HANDLE) {}
static void ThinCopyTestObserve(const wchar_t*) {}
static void ThinCopyTestMarkWriteCompleted(bool) {}
#endif
#define THIN_COPY_READ ReadFile
#define THIN_COPY_WRITE WriteFile
#endif

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
#define THIN_SYNC_PAUSE(ctx, data, failure) do { \
    const DWORD pauseError = (ctx) ? (ctx)->WaitTransferResume() : \
        (WaitForSingleObject((data).WorkerNotSuspended, INFINITE), ERROR_SUCCESS); \
    if (pauseError != ERROR_SUCCESS) { \
        if (pauseError != ERROR_CANCELLED) (ctx)->ReportTransferLoss(pauseError, IDS_ERRORREADINGFILE); \
        (failure) = TRUE; return; \
    } \
} while (0)
#else
#define THIN_SYNC_PAUSE(ctx, data, failure) WaitForSingleObject((data).WorkerNotSuspended, INFINITE)
#endif

void DoCopyFileLoopOrig(HANDLE& in, HANDLE& out, void* buffer, int& limitBufferSize,
                        COperations* script, CProgressDlgData& dlgData, BOOL wholeFileAllocated,
                        COperation* op, const CQuadWord& totalDone, BOOL& copyError, BOOL& skipCopy,
                        HWND hProgressDlg, CQuadWord& operationDone, CQuadWord& fileSize,
                        int bufferSize, int& allocWholeFileOnStart, BOOL& copyAgain
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        , CThinCopyWorker* thin
#endif
                        )
{
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    ThinCopyTestSignal(L"SAM_UAC_TEST_SYNC_EVENT");
#endif
    int autoRetryAttemptsSNAP = 0;
    DWORD read;
    DWORD written;
    while (1)
    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        if (thin)
        {
            const DWORD error = thin->CheckTransferConnection();
            if (error != ERROR_SUCCESS)
            {
                thin->ReportTransferLoss(error, IDS_ERRORREADINGFILE);
                copyError = TRUE;
                return;
            }
        }
#endif
        if (THIN_COPY_READ(in, buffer, limitBufferSize, &read, NULL))
        {
            autoRetryAttemptsSNAP = 0;
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
            if (thin)
            {
                const DWORD error = thin->CheckTransferConnection();
                if (error != ERROR_SUCCESS)
                {
                    thin->ReportTransferLoss(error, IDS_ERRORREADINGFILE);
                    copyError = TRUE;
                    return;
                }
            }
#endif
            if (read == 0)
                break;                                                     // EOF
            if (!script->ChangeSpeedLimit)                                 // when the speed limit can change, this is not a suitable wait point
                THIN_SYNC_PAUSE(thin, dlgData, copyError); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
            {
                copyError = TRUE; // goto COPY_ERROR
                return;
            }

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
            if (thin)
            {
                const DWORD error = thin->CheckTransferConnection();
                if (error != ERROR_SUCCESS)
                {
                    thin->ReportTransferLoss(error, IDS_ERRORREADINGFILE);
                    copyError = TRUE;
                    return;
                }
            }
#endif

            while (1)
            {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                // Retry can return from a user dialog after the broker has
                // exited. Recheck before every write, not only before the
                // initial attempt, while the transferred handles still work.
                if (thin)
                {
                    const DWORD error = thin->CheckTransferConnection();
                    if (error != ERROR_SUCCESS)
                    {
                        thin->ReportTransferLoss(error, IDS_ERRORWRITINGFILE);
                        copyError = TRUE;
                        return;
                    }
                }
#endif
                if (THIN_COPY_WRITE(out, buffer, read, &written, NULL) &&
                    read == written)
                {
                    break;
                }

            WRITE_ERROR:
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                if (thin && thin->terminal)
                {
                    copyError = TRUE;
                    return;
                }
#endif
                DWORD err;
                err = GetLastError();

                THIN_SYNC_PAUSE(thin, dlgData, copyError); // if we should be in suspend mode, wait ...
                if (*dlgData.CancelWorker)
                {
                    copyError = TRUE; // goto COPY_ERROR
                    return;
                }

                if (dlgData.SkipAllFileWrite)
                {
                    skipCopy = TRUE; // goto SKIP_COPY
                    return;
                }

                int ret;
                ret = IDCANCEL;
                char* data[4];
                data[0] = (char*)&ret;
                data[1] = LoadStr(IDS_ERRORWRITINGFILE);
                data[2] = op->TargetName;
                if (err == NO_ERROR && read != written)
                    err = ERROR_DISK_FULL;
                data[3] = GetErrorText(err);
                SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                switch (ret)
                {
                case IDRETRY: // on a network we must reopen the handle; local access forbids it due to sharing
                {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                    if (thin)
                    {
                        const DWORD connectionError = thin->CheckTransferConnection();
                        if (connectionError != ERROR_SUCCESS)
                        {
                            thin->ReportTransferLoss(connectionError, IDS_ERRORWRITINGFILE);
                            copyError = TRUE;
                            return;
                        }
                    }
#endif
                    if (out != NULL)
                    {
                        THIN_REMEMBER_TARGET(thin, out);
                        if (wholeFileAllocated)
                            SetEndOfFile(out);     // otherwise on a floppy the remaining bytes would be written
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (thin && thin->ScopedTarget())
                        {
                            if (!thin->CloseScopedTarget(out)) { copyError = TRUE; return; }
                        }
                        else
#endif
                            HANDLES(CloseHandle(out)); // close the invalid handle
                    }
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                    ThinCopyTestRetryGate(L"target", dlgData.CancelWorkerEvent);
#endif
                    out = THIN_OPEN_TARGET_RETRY(thin, HANDLES_Q(CreateFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), GENERIC_WRITE | GENERIC_READ, 0, NULL,
                                               OPEN_ALWAYS, FILE_FLAG_SEQUENTIAL_SCAN, NULL)), false);
                    if (out != INVALID_HANDLE_VALUE) // opened successfully; now adjust the offset
                    {
                        LONG lo, hi;
                        lo = GetFileSize(out, (DWORD*)&hi);
                        if (lo == INVALID_FILE_SIZE && GetLastError() != NO_ERROR || // cannot obtain the size
                            CQuadWord(lo, hi) < operationDone ||                     // file is too small
                            wholeFileAllocated && CQuadWord(lo, hi) > fileSize &&
                                CQuadWord(lo, hi) > operationDone + CQuadWord(read, 0) || // pre-allocated file is too large (beyond the reserved size and beyond the written portion including the current block) = extra bytes were appended (allocWholeFileOnStart should be 0 /* need-test */)
                            !CheckTailOfOutFile(NULL, in, out, operationDone, operationDone + CQuadWord(read, 0), FALSE))
                        { // restart the whole operation
                            HANDLES(CloseHandle(in));
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                            if (thin && thin->ScopedTarget())
                            {
                                in = NULL;
                                if (!thin->CloseScopedTarget(out)) { copyError = TRUE; return; }
                            }
                            else
#endif
                                HANDLES(CloseHandle(out));
                            const bool discarded = THIN_DELETE_TARGET(thin, DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()));
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                            if (!discarded && thin && thin->terminal)
                            {
                                in = out = NULL;
                                copyError = TRUE;
                                return;
                            }
#else
                            (void)discarded;
#endif
                            copyAgain = TRUE; // goto COPY_AGAIN;
                            return;
                        }
                    }
                    else // still cannot open; problem persists
                    {
                        out = NULL;
                        goto WRITE_ERROR;
                    }
                    break;
                }

                case IDB_SKIPALL:
                    dlgData.SkipAllFileWrite = TRUE;
                case IDB_SKIP:
                {
                    skipCopy = TRUE; // goto SKIP_COPY
                    return;
                }

                case IDCANCEL:
                {
                    copyError = TRUE; // goto COPY_ERROR
                    return;
                }
                }
            }
            if (!script->ChangeSpeedLimit)                                 // when the speed limit can change, this is not a suitable wait point
                THIN_SYNC_PAUSE(thin, dlgData, copyError); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
            {
                copyError = TRUE; // goto COPY_ERROR
                return;
            }

            script->AddBytesToSpeedMetersAndTFSandPS(read, FALSE, bufferSize, &limitBufferSize);

            if (!script->ChangeSpeedLimit)                                 // when the speed limit can change, this is not a suitable wait point
                THIN_SYNC_PAUSE(thin, dlgData, copyError); // if we should be in suspend mode, wait ...
            operationDone += CQuadWord(read, 0);
            SetProgressWithoutSuspend(hProgressDlg, CaclProg(operationDone, op->Size),
                                      CaclProg(totalDone + operationDone, script->TotalSize), dlgData);

            if (script->ChangeSpeedLimit)                                  // speed limit may change; this is the right place to wait until the
            {                                                              // worker resumes and fetches a fresh copy buffer size
                THIN_SYNC_PAUSE(thin, dlgData, copyError); // if we should be in suspend mode, wait ...
                script->GetNewBufSize(&limitBufferSize, bufferSize);
            }
        }
        else
        {
        READ_ERROR:
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
            if (thin && thin->terminal)
            {
                copyError = TRUE;
                return;
            }
#endif
            DWORD err;
            err = GetLastError();
            THIN_SYNC_PAUSE(thin, dlgData, copyError); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
            {
                copyError = TRUE; // goto COPY_ERROR
                return;
            }

            if (dlgData.SkipAllFileRead)
            {
                skipCopy = TRUE; // goto SKIP_COPY
                return;
            }

            if (err == ERROR_NETNAME_DELETED && ++autoRetryAttemptsSNAP <= 3)
            { // on SNAP server reading sometimes randomly fails with ERROR_NETNAME_DELETED; Retry button reportedly helps, so trigger it automatically
                Sleep(100);
                goto RETRY_COPY;
            }

            int ret;
            ret = IDCANCEL;
            char* data[4];
            data[0] = (char*)&ret;
            data[1] = LoadStr(IDS_ERRORREADINGFILE);
            data[2] = op->SourceName;
            data[3] = GetErrorText(err);
            SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
            switch (ret)
            {
            case IDRETRY:
            {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                if (err == ERROR_READ_FAULT)
                    ThinCopyTestObserve(L"SAM_UAC_TEST_SYNC_READ_RETRY_EVENT");
#endif
            RETRY_COPY:

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                if (thin)
                {
                    const DWORD connectionError = thin->CheckTransferConnection();
                    if (connectionError != ERROR_SUCCESS)
                    {
                        thin->ReportTransferLoss(connectionError, IDS_ERRORREADINGFILE);
                        copyError = TRUE;
                        return;
                    }
                }
#endif
                if (in != NULL)
                {
                    THIN_REMEMBER_SOURCE(thin, in);
                    HANDLES(CloseHandle(in)); // close the invalid handle
                    in = NULL;
                }
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                THIN_REMEMBER_TARGET(thin, out);
                ThinCopyTestRetryGate(L"source", dlgData.CancelWorkerEvent);
#endif
                in = THIN_OPEN_SOURCE_RETRY(thin, HANDLES_Q(CreateFileW(WorkerOperationPathW(op->SourceName, op->SourceNameWValid ? op->SourceNameW.c_str() : NULL).c_str(), GENERIC_READ,
                                          FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                          OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL)), false);
                if (in != INVALID_HANDLE_VALUE) // opened successfully; now adjust the offset
                {
                    LONG lo, hi;
                    lo = GetFileSize(in, (DWORD*)&hi);
                    if (lo == INVALID_FILE_SIZE && GetLastError() != NO_ERROR ||
                        CQuadWord(lo, hi) < operationDone ||
                        !CheckTailOfOutFile(NULL, in, out, operationDone, operationDone, TRUE))
                    { // cannot obtain the size or the file is too small; restart the whole operation
                        HANDLES(CloseHandle(in));
                        if (wholeFileAllocated)
                            SetEndOfFile(out); // otherwise on a floppy the remaining bytes would be written
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (thin && thin->ScopedTarget())
                        {
                            in = NULL;
                            if (!thin->CloseScopedTarget(out)) { copyError = TRUE; return; }
                        }
                        else
#endif
                            HANDLES(CloseHandle(out));
                        const bool discarded = THIN_DELETE_TARGET(thin, DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()));
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (!discarded && thin && thin->terminal)
                        {
                            in = out = NULL;
                            copyError = TRUE;
                            return;
                        }
#else
                        (void)discarded;
#endif
                        copyAgain = TRUE; // goto COPY_AGAIN;
                        return;
                    }
                }
                else // still cannot open; problem persists
                {
                    in = NULL;
                    goto READ_ERROR;
                }
                break;
            }

            case IDB_SKIPALL:
                dlgData.SkipAllFileRead = TRUE;
            case IDB_SKIP:
            {
                skipCopy = TRUE; // goto SKIP_COPY
                return;
            }

            case IDCANCEL:
            {
                copyError = TRUE; // goto COPY_ERROR
                return;
            }
            }
        }
    }

    if (wholeFileAllocated) // we pre-allocated the complete file layout (meaning the allocation was useful; for example, the file cannot be empty)
    {
        if (operationDone < fileSize) // and the source file shrank
        {
            if (!SetEndOfFile(out)) // trim it here
            {
                written = read = 0;
                goto WRITE_ERROR;
            }
        }

        if (allocWholeFileOnStart == 0 /* need-test */)
        {
            CQuadWord curFileSize;
            curFileSize.LoDWord = GetFileSize(out, &curFileSize.HiDWord);
            BOOL getFileSizeSuccess = (curFileSize.LoDWord != INVALID_FILE_SIZE || GetLastError() == NO_ERROR);
            if (getFileSizeSuccess && curFileSize == operationDone)
            { // verify that no extra bytes were appended at the end and that truncation works
                allocWholeFileOnStart = 1 /* yes */;
            }
            else
            {
#ifdef _DEBUG
                if (getFileSizeSuccess)
                {
                    char num1[50];
                    char num2[50];
                    TRACE_E("DoCopyFileLoopOrig(): unable to allocate whole file size before copy operation, please report "
                            "under what conditions this occurs! Error: different file sizes: target="
                            << NumberToStr(num1, curFileSize) << " bytes, source=" << NumberToStr(num2, operationDone) << " bytes");
                }
                else
                {
                    DWORD err = GetLastError();
                    TRACE_E("DoCopyFileLoopOrig(): unable to test result of allocation of whole file size before copy operation, please report "
                            "under what conditions this occurs! GetFileSize("
                            << op->TargetName << ") error: " << GetErrorText(err));
                }
#endif
                allocWholeFileOnStart = 2 /* no */; // skip further attempts on this target disk

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                if (thin && thin->ScopedTarget())
                {
                    if (!thin->CloseScopedTarget(out) || !THIN_DELETE_TARGET(thin, FALSE))
                    {
                        copyError = TRUE;
                        return;
                    }
                    HANDLES(CloseHandle(in));
                    in = NULL;
                    copyAgain = TRUE;
                    return;
                }
#endif
                HANDLES(CloseHandle(out));
                out = NULL;
                WorkerClearReadOnlyW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL)); // if it somehow became read-only (should never happen), so we know how to handle it
                if (DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()))
                {
                    HANDLES(CloseHandle(in));
                    copyAgain = TRUE; // goto COPY_AGAIN;
                    return;
                }
                else
                {
                    written = read = 0;
                    goto WRITE_ERROR;
                }
            }
        }
    }
}

enum CCopy_BlkState
{
    cbsFree,       // block not in use
    cbsRead,       // reading source file blocks - completed (waiting to be written)
    cbsInProgress, // --- states below mean "waiting for the operation to finish" (completed states are above)
    cbsReading,    // reading source file blocks - requested (in progress)
    cbsTestingEOF, // checking the end of the source file
    cbsWriting,    // writing the block to the target file
    cbsDiscarded,  // attempted to read beyond the end of the source file (should only return error: EOF)
};

enum CCopy_ForceOp
{
    fopNotUsed, // free to read or write as needed
    fopReading, // forced to read
    fopWriting  // forced to write
};

// The original asynchronous block scheduler also owns I/O issued through
// delegated handles; their buffers and OVERLAPPED state remain valid until
// pending operations have completed or cancellation has been drained.
struct CCopy_Context
{
    CAsyncCopyParams* AsyncPar;

    CCopy_ForceOp ForceOp;        // TRUE = must read now, FALSE = must write now
    BOOL ReadingDone;             // TRUE = the source file has been fully read
    CCopy_BlkState BlockState[8]; // block state
    DWORD BlockDataLen[8];        // for each block: expected data (cbsReading + cbsTestingEOF), valid data (cbsWriting)
    CQuadWord BlockOffset[8];     // for each block: block offset in the source/target file (also stored in the 'AsyncPar' OVERLAPPED)
    DWORD BlockTime[8];           // for each block: "time" when the last async operation in this block started
    DWORD CurTime;                // "time" counter for 'BlockTime', handles wrap-around (though unlikely)
    int FreeBlocks;               // current number of free blocks (cbsFree)
    int FreeBlockIndex;           // candidate index of a free block (cbsFree); must be verified
    int ReadingBlocks;            // current number of blocks being read(cbsReading and cbsTestingEOF)
    int WritingBlocks;            // current number of blocks being written (cbsWriting)
    CQuadWord ReadOffset;         // offset for reading the next block from the source file (previous one is already in progress)
    CQuadWord WriteOffset;        // offset for writing the next block to the target file (previous one is already in progress)
    int AutoRetryAttemptsSNAP;    // number of automatic Retry attempts (max 3): SNAP servers sporadically return ERROR_NETNAME_DELETED while reading, Retry button reportedly helps, so trigger it automatically

    // selected DoCopyFileLoopAsync parameters to avoid passing a long argument list everywhere
    CProgressDlgData* DlgData;
    COperation* Op;
    HWND HProgressDlg;
    HANDLE* In;
    HANDLE* Out;
    BOOL WholeFileAllocated;
    COperations* Script;
    CQuadWord* OperationDone;
    const CQuadWord* TotalDone;
    const CQuadWord* LastTransferredFileSize;
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    CThinCopyWorker* Thin;
    DWORD PauseFailure = ERROR_SUCCESS;
#endif

    CCopy_Context(CAsyncCopyParams* asyncPar, int numOfBlocks, CProgressDlgData* dlgData, COperation* op,
                  HWND hProgressDlg, HANDLE* in, HANDLE* out, BOOL wholeFileAllocated, COperations* script,
                  CQuadWord* operationDone, const CQuadWord* totalDone, const CQuadWord* lastTransferredFileSize
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                  , CThinCopyWorker* thin
#endif
                  )
    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        Thin = thin;
#endif
        AsyncPar = asyncPar;
        ForceOp = fopNotUsed;
        ReadingDone = FALSE;
        CurTime = 0;
        for (int i = 0; i < _countof(BlockState); i++)
            BlockState[i] = cbsFree;
        memset(BlockDataLen, 0, sizeof(BlockDataLen));
        memset(BlockOffset, 0, sizeof(BlockOffset));
        memset(BlockTime, 0, sizeof(BlockTime));
        FreeBlocks = numOfBlocks;
        FreeBlockIndex = 0;
        ReadingBlocks = 0;
        WritingBlocks = 0;
        ReadOffset.SetUI64(0);
        WriteOffset.SetUI64(0);
        AutoRetryAttemptsSNAP = 0;

        DlgData = dlgData;
        Op = op;
        HProgressDlg = hProgressDlg;
        In = in;
        Out = out;
        WholeFileAllocated = wholeFileAllocated;
        Script = script;
        OperationDone = operationDone;
        TotalDone = totalDone;
        LastTransferredFileSize = lastTransferredFileSize;
    }

    BOOL IsOperationDone(int numOfBlocks)
    {
        return ReadingDone && FreeBlocks == numOfBlocks;
    }

    BOOL StartReading(int blkIndex, DWORD readSize, DWORD* err, BOOL testEOF);
    BOOL StartWriting(int blkIndex, DWORD* err);
    int FindBlock(CCopy_BlkState state);
    void FreeBlock(int blkIndex);
    void DiscardBlocksBehindEOF(const CQuadWord& fileSize, int excludeIndex);
    void GetNewFileSize(const char* fileName, HANDLE file, CQuadWord* fileSize, const CQuadWord& minFileSize);

    BOOL HandleReadingErr(int blkIndex, DWORD err, BOOL* copyError, BOOL* skipCopy, BOOL* copyAgain);
    BOOL HandleWritingErr(int blkIndex, DWORD err, BOOL* copyError, BOOL* skipCopy, BOOL* copyAgain,
                          const CQuadWord& allocFileSize, const CQuadWord& maxWriteOffset);

    // interrupts any pending asynchronous operations
    void CancelOpPhase1();
    // ensures that all asynchronous operations have really finished + positions the pointer at the end of the contiguous
    // portion of the target file so the file is truncated correctly (before a possible closing and deletion)
    // WARNING: frees unnecessary blocks; only those with data read from the input file remain, and they still
    //          follow WriteOffset (usable for retry)
    void CancelOpPhase2(int errBlkIndex);
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    BOOL FinishPauseFailure(BOOL* copyError, int caption);
#endif
    BOOL RetryCopyReadErr(DWORD* err, BOOL* copyAgain, BOOL* errAgain);
    BOOL RetryCopyWriteErr(DWORD* err, BOOL* copyAgain, BOOL* errAgain, const CQuadWord& allocFileSize,
                           const CQuadWord& maxWriteOffset);
    BOOL HandleSuspModeAndCancel(BOOL* copyError, BOOL forceWait = FALSE);
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    BOOL WaitForPendingTransfer(HANDLE file, OVERLAPPED* overlapped, DWORD* bytes, BOOL* copyError);
#endif
};

BOOL DisableLocalBuffering(CAsyncCopyParams* asyncPar, HANDLE file, DWORD* err)
{
    CALL_STACK_MESSAGE1("DisableLocalBuffering()");
    if (DynNtFsControlFile != NULL) // "always true"
    {
        IO_STATUS_BLOCK ioStatus;
        ResetEvent(asyncPar->Overlapped[0].hEvent);
        ULONG status = DynNtFsControlFile(file, asyncPar->Overlapped[0].hEvent, NULL,
                                          0, &ioStatus, 0x00140390 /* IOCTL_LMR_DISABLE_LOCAL_BUFFERING */,
                                          NULL, 0, NULL, 0);
        if (status == STATUS_PENDING) // must wait for the operation to finish; it runs asynchronously
        {
            CALL_STACK_MESSAGE1("DisableLocalBuffering(): STATUS_PENDING");
            WaitForSingleObject(asyncPar->Overlapped[0].hEvent, INFINITE);
            status = ioStatus.Status;
        }
        if (status == 0 /* STATUS_SUCCESS */)
            return TRUE;
        *err = LsaNtStatusToWinError(status);
    }
    else
        *err = ERROR_INVALID_FUNCTION;
    return FALSE;
}

BOOL CCopy_Context::StartReading(int blkIndex, DWORD readSize, DWORD* err, BOOL testEOF)
{
#ifdef ASYNC_COPY_DEBUG_MSG
    char sss[1000];
    sprintf(sss, "ReadFile: %d 0x%08X 0x%08X", blkIndex, ReadOffset.LoDWord, readSize);
    TRACE_I(sss);
#endif // ASYNC_COPY_DEBUG_MSG

    if (!THIN_COPY_READ(*In, AsyncPar->Buffers[blkIndex], readSize, NULL,
                  AsyncPar->InitOverlappedWithOffset(blkIndex, ReadOffset)) &&
        GetLastError() != ERROR_IO_PENDING)
    { // a read error occurred; handle it
        *err = GetLastError();
        if (*err == ERROR_HANDLE_EOF) // synchronously reported EOF; convert it to an asynchronously reported EOF
            AsyncPar->SetOverlappedToEOF(blkIndex, ReadOffset);
        else
            return FALSE;
    }
    // if the read was completed synchronously (or via cache, which we cannot detect),
    // we must write something now; otherwise writing may idle and slow down the whole operation
    BOOL opCompleted = HasOverlappedIoCompleted(AsyncPar->GetOverlapped(blkIndex));
    ForceOp = opCompleted ? fopWriting : fopNotUsed;

#ifdef ASYNC_COPY_DEBUG_MSG
    TRACE_I("ReadFile result: " << (opCompleted ? "DONE" : "ASYNC"));
#endif // ASYNC_COPY_DEBUG_MSG

    // Once issued, even a pending request must be visible to the cancel
    // drain before we can return. Its OVERLAPPED and buffer remain in use.
    BlockOffset[blkIndex] = ReadOffset;
    BlockDataLen[blkIndex] = readSize;
    if (!testEOF) // block was cbsFree before calling this method
    {
        ReadOffset.Value += readSize;
        BlockState[blkIndex] = cbsReading;
    }
    else
        BlockState[blkIndex] = cbsTestingEOF;
    BlockTime[blkIndex] = CurTime++;
    FreeBlocks--;
    ReadingBlocks++;
    if (opCompleted && !Script->ChangeSpeedLimit)                   // when the speed limit can change, this is not a suitable wait point
    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        if (Thin)
        {
            const DWORD pauseError = Thin->WaitTransferResume();
            if (pauseError != ERROR_SUCCESS)
            {
                PauseFailure = pauseError;
                *err = pauseError;
                return FALSE; // request is tracked; the caller must drain it
            }
        }
        else
#endif
            WaitForSingleObject(DlgData->WorkerNotSuspended, INFINITE);
    }
    if (*DlgData->CancelWorker)
    {
        *err = ERROR_CANCELLED;
        return FALSE; // cancellation will be handled in the error-handling
    }
    return TRUE;
}

BOOL CCopy_Context::StartWriting(int blkIndex, DWORD* err)
{
#ifdef ASYNC_COPY_DEBUG_MSG
    char sss[1000];
    sprintf(sss, "WriteFile: %d 0x%08X 0x%08X", blkIndex, WriteOffset.LoDWord, BlockDataLen[blkIndex]);
    TRACE_I(sss);
#endif // ASYNC_COPY_DEBUG_MSG

    if (!THIN_COPY_WRITE(*Out, AsyncPar->Buffers[blkIndex], BlockDataLen[blkIndex], NULL,
                   AsyncPar->InitOverlappedWithOffset(blkIndex, WriteOffset)) &&
        GetLastError() != ERROR_IO_PENDING)
    { // a write error occurred; handle it
        *err = GetLastError();
        return FALSE;
    }
    // if the write was completed synchronously (or via cache, which we cannot detect),
    // we must read something now; otherwise reading may idle and slow down the whole operation
    BOOL opCompleted = HasOverlappedIoCompleted(AsyncPar->GetOverlapped(blkIndex));
    ForceOp = !ReadingDone && opCompleted ? fopReading : fopNotUsed;

#ifdef ASYNC_COPY_DEBUG_MSG
    TRACE_I("WriteFile result: " << (opCompleted ? "DONE" : "ASYNC"));
#endif // ASYNC_COPY_DEBUG_MSG

    // Track the request before cancellation can divert control to the drain.
    WriteOffset.Value += BlockDataLen[blkIndex];
    BlockState[blkIndex] = cbsWriting; // block was cbsRead before calling this method
    BlockTime[blkIndex] = CurTime++;
    WritingBlocks++;
    if (opCompleted && !Script->ChangeSpeedLimit)                   // when the speed limit can change, this is not a suitable wait point
    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        if (Thin)
        {
            const DWORD pauseError = Thin->WaitTransferResume();
            if (pauseError != ERROR_SUCCESS)
            {
                PauseFailure = pauseError;
                *err = pauseError;
                return FALSE; // request is tracked; the caller must drain it
            }
        }
        else
#endif
            WaitForSingleObject(DlgData->WorkerNotSuspended, INFINITE);
    }
    if (*DlgData->CancelWorker)
    {
        *err = ERROR_CANCELLED;
        return FALSE; // cancellation will be handled in the error-handling
    }
    return TRUE;
}

int CCopy_Context::FindBlock(CCopy_BlkState state)
{
    for (int i = 0; i < _countof(BlockState); i++)
        if (BlockState[i] == state)
            return i;
    TRACE_C("CCopy_Context::FindBlock(): unable to find block with required state (" << (int)state << ").");
    return -1; // dead code, only for the compiler
}

void CCopy_Context::FreeBlock(int blkIndex)
{
    if (BlockState[blkIndex] == cbsReading || BlockState[blkIndex] == cbsTestingEOF)
        ReadingBlocks--;
    if (BlockState[blkIndex] == cbsWriting)
        WritingBlocks--;
    BlockState[blkIndex] = cbsFree;
    FreeBlockIndex = blkIndex;
    FreeBlocks++;
}

void CCopy_Context::DiscardBlocksBehindEOF(const CQuadWord& fileSize, int excludeIndex)
{
    for (int i = 0; i < _countof(BlockState); i++)
    {
        if (i == excludeIndex)
            continue;
        CCopy_BlkState st = BlockState[i];
        if ((st == cbsRead || st == cbsReading) && BlockOffset[i] >= fileSize)
        {
            if (st == cbsRead) // discard data read beyond the end of the file; they are useless
                FreeBlock(i);
            else
            {
                BlockState[i] = cbsDiscarded; // reading past the end of the file is pointless; no reason to adjust BlockTime
                ReadingBlocks--;
            }
        }
    }
}

void CCopy_Context::GetNewFileSize(const char* fileName, HANDLE file, CQuadWord* fileSize, const CQuadWord& minFileSize)
{
    fileSize->LoDWord = GetFileSize(file, &fileSize->HiDWord);
    if (fileSize->LoDWord == INVALID_FILE_SIZE && GetLastError() != NO_ERROR)
    {
        DWORD err = GetLastError();
        TRACE_E("CCopy_Context::GetNewFileSize(): GetFileSize(" << fileName << "): unexpected error: " << GetErrorText(err));
        *fileSize = minFileSize;
    }
    else
    {
        if (*fileSize < minFileSize) // if GetFileSize happened to return a shorter length than already read
            *fileSize = minFileSize;
    }
}

void CCopy_Context::CancelOpPhase1()
{
    if (!CancelIo(*In))
    {
        DWORD err = GetLastError();
        TRACE_E("CCopy_Context::CancelOpPhase1(): CancelIo(IN) failed, error: " << GetErrorText(err));
    }
    if (*Out != NULL && !CancelIo(*Out))
    {
        DWORD err = GetLastError();
        TRACE_E("CCopy_Context::CancelOpPhase1(): CancelIo(OUT) failed, error: " << GetErrorText(err));
    }
}

void CCopy_Context::CancelOpPhase2(int errBlkIndex)
{
    // NOTE: errBlkIndex == -1 for errors when issuing an async reading (no block assigned),
    //       for errors while truncating the file after the main copy loop finished (no block assigned),
    //       or for Cancel in the progress dialog (no block assigned)

    DWORD bytes;
    for (int i = 0; i < _countof(BlockState); i++)
    {
        if (BlockState[i] > cbsInProgress)
        { // GetOverlappedResult should return results immediately because CancelIo() was called for both files
            if (GetOverlappedResult(BlockState[i] == cbsWriting ? *Out : *In, AsyncPar->GetOverlapped(i), &bytes, TRUE))
            {
                if (BlockState[i] == cbsReading && BlockDataLen[i] == bytes) // fully read -> convert to cbsRead block
                {
                    BlockState[i] = cbsRead;
                    ReadingBlocks--;
                }
                else
                {
                    if (BlockState[i] == cbsWriting && BlockDataLen[i] == bytes) // fully written -> convert to cbsRead block (might write again, so keep it)
                    {
                        BlockState[i] = cbsRead;
                        WritingBlocks--;
                    }
                }
            }
            else
            {
                DWORD err = GetLastError();
                if (i != errBlkIndex &&             // already reporting the error for this block; no need to repeat it in TRACE
                    err != ERROR_OPERATION_ABORTED) // not an error, merely reports cancellation (CancelIo() call)
                {                                   // log issues in other blocks, usually harmless and best ignored
                    TRACE_I("CCopy_Context::CancelOpPhase2(): GetOverlappedResult(" << (BlockState[i] == cbsWriting ? "OUT" : "IN") << ", " << i << ") returned error: " << GetErrorText(err));
                }
            }
            switch (BlockState[i])
            {
            case cbsReading:    // not fully read
            case cbsTestingEOF: // EOF test not finished
            case cbsDiscarded:
                FreeBlock(i);
                break;

            case cbsWriting:                      // unwritten block
                if (WriteOffset > BlockOffset[i]) // lower WriteOffset if needed
                    WriteOffset = BlockOffset[i];
                BlockState[i] = cbsRead; // not fully written but already read -> convert to cbsRead block (might write again, so keep it)
                WritingBlocks--;
                break;
            }
        }
    }

    ReadOffset = WriteOffset; // determine how far we have contiguous data from the offset where writing should resume
    for (int i = 0; i < _countof(BlockState); i++)
    {
        if (BlockState[i] == cbsRead && BlockOffset[i] == ReadOffset) // block read directly after ReadOffset
        {
            ReadOffset.Value += BlockDataLen[i];
            i = -1; // start the search from the beginning again (with 8 blocks this is affordable, max 36 loop iterations)
        }
    }

    // drop blocks that are already written or too far ahead (not contiguous)
    // so they can be read again later
    for (int i = 0; i < _countof(BlockState); i++)
        if (BlockState[i] == cbsRead && (BlockOffset[i] < WriteOffset || BlockOffset[i] > ReadOffset))
            FreeBlock(i);

    // when deleting the target file, set the file pointer to the end of the written portion;
    // the caller will truncate it with SetEndOfFile before deletion (otherwise zeroes might be written
    // from the end of the written part to the end of the pre-allocated file - pre-allocation is 
    // used to prevent fragmentation)
    if (*Out != NULL) // only if the target file was not closed meanwhile
    {
        if (!SalSetFilePointer(*Out, WriteOffset))
        {
            DWORD err = GetLastError();
            TRACE_E("CCopy_Context::CancelOpPhase2(): unable to set file pointer in OUT file, error: " << GetErrorText(err));
        }
    }
}

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
BOOL CCopy_Context::FinishPauseFailure(BOOL* copyError, int caption)
{
    if (!Thin || PauseFailure == ERROR_SUCCESS) return FALSE;
    const DWORD pauseError = PauseFailure;
    PauseFailure = ERROR_SUCCESS;
    CancelOpPhase2(-1);
    if (pauseError != ERROR_CANCELLED) Thin->ReportTransferLoss(pauseError, caption);
    *copyError = TRUE;
    return TRUE;
}
#endif

BOOL CCopy_Context::RetryCopyReadErr(DWORD* err, BOOL* copyAgain, BOOL* errAgain)
{
    if (*In != NULL)
    {
        THIN_REMEMBER_SOURCE(Thin, *In);
        HANDLES(CloseHandle(*In)); // close the invalid handle
        *In = NULL;
    }
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    THIN_REMEMBER_TARGET(Thin, *Out);
    ThinCopyTestRetryGate(L"source", DlgData->CancelWorkerEvent);
#endif
    *In = THIN_OPEN_SOURCE_RETRY(Thin, HANDLES_Q(CreateFileW(WorkerOperationPathW(Op->SourceName, Op->SourceNameWValid ? Op->SourceNameW.c_str() : NULL).c_str(), GENERIC_READ,
                               FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                               OPEN_EXISTING, AsyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN, NULL)), AsyncPar->UseAsyncAlg != FALSE);
    if (*In != INVALID_HANDLE_VALUE) // opened successfully; now adjust the offset
    {
        CQuadWord size;
        size.LoDWord = GetFileSize(*In, (DWORD*)&size.HiDWord);
        if ((size.LoDWord != INVALID_FILE_SIZE || GetLastError() == NO_ERROR) && size >= ReadOffset)
        { // size obtained and the file is large enough
            // if the source is on a network: disable local client-side in-memory caching
            // http://msdn.microsoft.com/en-us/library/ee210753%28v=vs.85%29.aspx
            //
            // using Overlapped[0].hEvent from AsyncPar is OK; nothing is "in-progress" now, the event is unused
            // (but WARNING: for example Buffers[0] from AsyncPar may still be in use)
            if ((Op->OpFlags & OPFL_SRCPATH_IS_NET) && !DisableLocalBuffering(AsyncPar, *In, err))
                TRACE_E("CCopy_Context::RetryCopyReadErr(): IOCTL_LMR_DISABLE_LOCAL_BUFFERING failed for network source file: " << Op->SourceName << ", error: " << GetErrorText(*err));
            // using Overlapped[0 and 1].hEvent and Overlapped[0 and 1] from AsyncPar is OK; nothing is
            // "in-progress", the event nor the overlapped structures are used (but WARNING: for example Buffers[0]
            // from AsyncPar may still be in use)
            if (CheckTailOfOutFile(AsyncPar, *In, *Out, WriteOffset, WriteOffset, TRUE))
            {
                ForceOp = ReadOffset > WriteOffset ? fopWriting : fopNotUsed; // if the read side is ahead, resume with writing
                *OperationDone = WriteOffset;
                Script->SetTFSandProgressSize(*LastTransferredFileSize + *OperationDone, *TotalDone + *OperationDone);
                SetProgressWithoutSuspend(HProgressDlg, CaclProg(*OperationDone, Op->Size),
                                          CaclProg(*TotalDone + *OperationDone, Script->TotalSize), *DlgData);
                return TRUE; // success: proceed with retry
            }
        }
        // cannot obtain the size, the file is too small, or the last written part differs from the source -> restart from scratch
        HANDLES(CloseHandle(*In));
        if (WholeFileAllocated)
            SetEndOfFile(*Out); // otherwise on a floppy the remaining bytes would be written
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        if (Thin && Thin->ScopedTarget())
        {
            *In = NULL;
            if (!Thin->CloseScopedTarget(*Out)) { *errAgain = TRUE; return FALSE; }
        }
        else
#endif
            HANDLES(CloseHandle(*Out));
        const bool discarded = THIN_DELETE_TARGET(Thin, DeleteFileW(WorkerOperationPathW(Op->TargetName, Op->TargetNameWValid ? Op->TargetNameW.c_str() : NULL).c_str()));
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        if (!discarded && Thin && Thin->terminal)
        {
            *In = *Out = NULL;
            *errAgain = TRUE;
            return FALSE;
        }
#else
        (void)discarded;
#endif
        *copyAgain = TRUE; // goto COPY_AGAIN;
        return FALSE;
    }
    else // still cannot open; problem persists
    {
        *err = GetLastError();
        *In = NULL;
        *errAgain = TRUE; // goto READ_ERROR;
        return FALSE;
    }
}

BOOL CCopy_Context::HandleReadingErr(int blkIndex, DWORD err, BOOL* copyError, BOOL* skipCopy, BOOL* copyAgain)
{
    // NOTE: blkIndex == -1 when the async read request failed (no block assigned)

    CancelOpPhase1();

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    if (FinishPauseFailure(copyError, IDS_ERRORREADINGFILE)) return FALSE;
#endif

    while (1)
    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        if (Thin)
        {
            const DWORD pauseError = Thin->WaitTransferResume();
            if (pauseError != ERROR_SUCCESS)
            {
                CancelOpPhase2(blkIndex);
                if (pauseError != ERROR_CANCELLED) Thin->ReportTransferLoss(pauseError, IDS_ERRORREADINGFILE);
                *copyError = TRUE;
                return FALSE;
            }
        }
        else
#endif
            WaitForSingleObject(DlgData->WorkerNotSuspended, INFINITE);
        if (*DlgData->CancelWorker)
        {
            CancelOpPhase2(blkIndex);
            *copyError = TRUE; // goto COPY_ERROR
            return FALSE;
        }

        if (DlgData->SkipAllFileRead)
        {
            CancelOpPhase2(blkIndex);
            *skipCopy = TRUE; // goto SKIP_COPY
            return FALSE;
        }

        int ret = IDCANCEL;
        if (err == ERROR_NETNAME_DELETED && ++AutoRetryAttemptsSNAP <= 3)
        { // SNAP servers occasionally return ERROR_NETNAME_DELETED while reading; Retry button reportedly helps, so trigger it automatically
            Sleep(100);
            ret = IDRETRY;
        }
        else
        {
            char* data[4];
            data[0] = (char*)&ret;
            data[1] = LoadStr(IDS_ERRORREADINGFILE);
            data[2] = Op->SourceName;
            data[3] = GetErrorText(err);
            SendMessage(HProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
        }
        CancelOpPhase2(blkIndex);
        BOOL errAgain = FALSE;
        switch (ret)
        {
        case IDRETRY:
        {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
            if (Thin)
            {
                const DWORD connectionError = Thin->CheckTransferConnection();
                if (connectionError != ERROR_SUCCESS)
                {
                    Thin->ReportTransferLoss(connectionError, IDS_ERRORREADINGFILE);
                    *copyError = TRUE;
                    return FALSE;
                }
            }
#endif
            if (RetryCopyReadErr(&err, copyAgain, &errAgain))
                return TRUE; // retry
            else
            {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                if (errAgain && Thin && Thin->terminal)
                {
                    *copyError = TRUE;
                    return FALSE;
                }
#endif
                if (errAgain)
                    break;    // same problem again; repeat the message
                return FALSE; // copyAgain==TRUE, goto COPY_AGAIN;
            }
        }

        case IDB_SKIPALL:
            DlgData->SkipAllFileRead = TRUE;
        case IDB_SKIP:
        {
            *skipCopy = TRUE; // goto SKIP_COPY
            return FALSE;
        }

        case IDCANCEL:
        {
            *copyError = TRUE; // goto COPY_ERROR
            return FALSE;
        }
        }
        if (errAgain)
            continue; // IDRETRY: same problem again; repeat the message
        TRACE_C("CCopy_Context::HandleReadingErr(): unexpected result of WM_USER_DIALOG(0).");
        return TRUE;
    }
}

BOOL CCopy_Context::RetryCopyWriteErr(DWORD* err, BOOL* copyAgain, BOOL* errAgain,
                                      const CQuadWord& allocFileSize, const CQuadWord& maxWriteOffset)
{
    if (*Out != NULL)
    {
        THIN_REMEMBER_TARGET(Thin, *Out);
        if (WholeFileAllocated)
            SetEndOfFile(*Out);     // otherwise on a floppy the remaining bytes would be written
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        if (Thin && Thin->ScopedTarget())
        {
            if (!Thin->CloseScopedTarget(*Out)) { *errAgain = TRUE; return FALSE; }
        }
        else
#endif
            HANDLES(CloseHandle(*Out)); // close the invalid handle
    }
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    ThinCopyTestRetryGate(L"target", DlgData->CancelWorkerEvent);
#endif
    *Out = THIN_OPEN_TARGET_RETRY(Thin, HANDLES_Q(CreateFileW(WorkerOperationPathW(Op->TargetName, Op->TargetNameWValid ? Op->TargetNameW.c_str() : NULL).c_str(), GENERIC_WRITE | GENERIC_READ, 0, NULL,
                                OPEN_ALWAYS, AsyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN, NULL)), AsyncPar->UseAsyncAlg != FALSE);
    if (*Out != INVALID_HANDLE_VALUE) // opened successfully; now adjust the offset
    {
        BOOL ok = TRUE;
        CQuadWord size;
        size.LoDWord = GetFileSize(*Out, (DWORD*)&size.HiDWord);
        if (size.LoDWord == INVALID_FILE_SIZE && GetLastError() != NO_ERROR ||   // cannot obtain the size
            size < WriteOffset ||                                                // file is too small
            WholeFileAllocated && size > allocFileSize && size > maxWriteOffset) // pre-allocated file is too large (greater than the pre-allocated size and the written portion including the current block) = extra bytes appended (allocWholeFileOnStart should be 0 /* need-test */)
        {                                                                        // restart the entire thing
            ok = FALSE;
        }
        // success (file size matches what we need)
        // if the target is on a network: disable local client-side in-memory caching
        // http://msdn.microsoft.com/en-us/library/ee210753%28v=vs.85%29.aspx
        //
        // using Overlapped[0].hEvent from AsyncPar is OK; nothing is "in-progress" now, the event is unused
        // (but WARNING: for example Buffers[0] from AsyncPar may still be in use)
        if (ok && (Op->OpFlags & OPFL_TGTPATH_IS_NET) && !DisableLocalBuffering(AsyncPar, *Out, err))
            TRACE_E("CCopy_Context::RetryCopyWriteErr(): IOCTL_LMR_DISABLE_LOCAL_BUFFERING failed for network target file: " << Op->TargetName << ", error: " << GetErrorText(*err));
        // using Overlapped[0 and 1].hEvent and Overlapped[0 and 1] from AsyncPar is OK; nothing is
        // "in-progress", the event nor the overlapped structures are used (but WARNING: for example Buffers[0]
        // from AsyncPar may still be in use)
        if (!ok || !CheckTailOfOutFile(AsyncPar, *In, *Out, WriteOffset, WriteOffset, FALSE))
        {
            HANDLES(CloseHandle(*In));
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
            if (Thin && Thin->ScopedTarget())
            {
                *In = NULL;
                if (!Thin->CloseScopedTarget(*Out)) { *errAgain = TRUE; return FALSE; }
            }
            else
#endif
                HANDLES(CloseHandle(*Out));
            const bool discarded = THIN_DELETE_TARGET(Thin, DeleteFileW(WorkerOperationPathW(Op->TargetName, Op->TargetNameWValid ? Op->TargetNameW.c_str() : NULL).c_str()));
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
            if (!discarded && Thin && Thin->terminal)
            {
                *In = *Out = NULL;
                *errAgain = TRUE;
                return FALSE;
            }
#else
            (void)discarded;
#endif
            *copyAgain = TRUE; // goto COPY_AGAIN;
            return FALSE;
        }
        ForceOp = ReadOffset > WriteOffset ? fopWriting : fopNotUsed; // if the read side is ahead, resume with writing
        *OperationDone = WriteOffset;
        Script->SetTFSandProgressSize(*LastTransferredFileSize + *OperationDone, *TotalDone + *OperationDone);
        SetProgressWithoutSuspend(HProgressDlg, CaclProg(*OperationDone, Op->Size),
                                  CaclProg(*TotalDone + *OperationDone, Script->TotalSize), *DlgData);
        return TRUE; // success: proceed with retry
    }
    else // still cannot open; problem persists
    {
        *err = GetLastError();
        *Out = NULL;
        *errAgain = TRUE; // goto WRITE_ERROR;
        return FALSE;
    }
}

BOOL CCopy_Context::HandleWritingErr(int blkIndex, DWORD err, BOOL* copyError, BOOL* skipCopy, BOOL* copyAgain,
                                     const CQuadWord& allocFileSize, const CQuadWord& maxWriteOffset)
{
    // NOTE: blkIndex == -1 for an error while truncating the file after the main copy loop finishes (it has no assigned block)

    CancelOpPhase1();

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    if (FinishPauseFailure(copyError, IDS_ERRORWRITINGFILE)) return FALSE;
#endif

    while (1)
    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        if (Thin)
        {
            const DWORD pauseError = Thin->WaitTransferResume();
            if (pauseError != ERROR_SUCCESS)
            {
                CancelOpPhase2(blkIndex);
                if (pauseError != ERROR_CANCELLED) Thin->ReportTransferLoss(pauseError, IDS_ERRORWRITINGFILE);
                *copyError = TRUE;
                return FALSE;
            }
        }
        else
#endif
            WaitForSingleObject(DlgData->WorkerNotSuspended, INFINITE);
        if (*DlgData->CancelWorker)
        {
            CancelOpPhase2(blkIndex);
            *copyError = TRUE; // goto COPY_ERROR
            return FALSE;
        }

        if (DlgData->SkipAllFileWrite)
        {
            CancelOpPhase2(blkIndex);
            *skipCopy = TRUE; // goto SKIP_COPY
            return FALSE;
        }

        int ret = IDCANCEL;
        std::wstring lockPath = WorkerOperationPathW(Op->TargetName, Op->TargetNameWValid ? Op->TargetNameW.c_str() : NULL);
        if (IsLockRecoveryError(err))
        {
            CFileLockRecoveryDialogData data = { &ret, LoadStr(IDS_ERRORWRITINGFILE), Op->TargetName,
                                                GetErrorText(err), lockPath.c_str() };
            SendMessage(HProgressDlg, WM_USER_DIALOG, 13, (LPARAM)&data);
        }
        else
        {
            char* data[4] = { (char*)&ret, LoadStr(IDS_ERRORWRITINGFILE), Op->TargetName, GetErrorText(err) };
            SendMessage(HProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
        }
        CancelOpPhase2(blkIndex);
        BOOL errAgain = FALSE;
        switch (ret)
        {
        case IDRETRY:
        {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
            if (Thin)
            {
                const DWORD connectionError = Thin->CheckTransferConnection();
                if (connectionError != ERROR_SUCCESS)
                {
                    Thin->ReportTransferLoss(connectionError, IDS_ERRORWRITINGFILE);
                    *copyError = TRUE;
                    return FALSE;
                }
            }
#endif
            if (RetryCopyWriteErr(&err, copyAgain, &errAgain, allocFileSize, maxWriteOffset))
                return TRUE; // retry
            else
            {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                if (errAgain && Thin && Thin->terminal)
                {
                    *copyError = TRUE;
                    return FALSE;
                }
#endif
                if (errAgain)
                    break;    // same problem again, repeat the message
                return FALSE; // copyAgain==TRUE, goto COPY_AGAIN;
            }
        }

        case IDB_SKIPALL:
            DlgData->SkipAllFileWrite = TRUE;
        case IDB_SKIP:
        {
            *skipCopy = TRUE; // goto SKIP_COPY
            return FALSE;
        }

        case IDCANCEL:
        {
            *copyError = TRUE; // goto COPY_ERROR
            return FALSE;
        }
        }
        if (errAgain)
            continue; // IDRETRY: same problem again, repeat the message
        TRACE_C("CCopy_Context::HandleWritingErr(): unexpected result of WM_USER_DIALOG(0).");
        return TRUE;
    }
}

BOOL CCopy_Context::HandleSuspModeAndCancel(BOOL* copyError, BOOL forceWait)
{
    if (!Script->ChangeSpeedLimit || forceWait)
    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        if (Thin)
        {
            const DWORD pauseError = Thin->WaitTransferResume();
            if (pauseError != ERROR_SUCCESS)
            {
                CancelOpPhase1();
                CancelOpPhase2(-1);
                if (pauseError != ERROR_CANCELLED) Thin->ReportTransferLoss(pauseError, IDS_ERRORREADINGFILE);
                *copyError = TRUE;
                return TRUE;
            }
        }
        else
#endif
            WaitForSingleObject(DlgData->WorkerNotSuspended, INFINITE); // native pause when no handle was elevated
    }
    if (*DlgData->CancelWorker)
    {
        CancelOpPhase1();
        CancelOpPhase2(-1);
        *copyError = TRUE; // goto COPY_ERROR
        return TRUE;
    }
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    if (Thin)
    {
        const DWORD connectionError = Thin->CheckTransferConnection();
        if (connectionError != ERROR_SUCCESS)
        {
            CancelOpPhase1();
            CancelOpPhase2(-1);
            Thin->ReportTransferLoss(connectionError, IDS_ERRORREADINGFILE);
            *copyError = TRUE;
            return TRUE;
        }
    }
#endif
    return FALSE;
}

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
BOOL CCopy_Context::WaitForPendingTransfer(HANDLE file, OVERLAPPED* overlapped, DWORD* bytes, BOOL* copyError)
{
    if (!Thin || !Thin->Scoped() || !Thin->brokerHandleDelivered)
    {
        GetOverlappedResult(file, overlapped, bytes, TRUE);
        return FALSE;
    }
    for (;;)
    {
        if (HasOverlappedIoCompleted(overlapped))
        {
            GetOverlappedResult(file, overlapped, bytes, TRUE);
            return FALSE;
        }
        const DWORD wait = WaitForSingleObject(overlapped->hEvent, 200);
        if (*DlgData->CancelWorker)
        {
            CancelOpPhase1();
            CancelOpPhase2(-1);
            *copyError = TRUE;
            return TRUE;
        }
        DWORD error = wait == WAIT_OBJECT_0 || wait == WAIT_TIMEOUT ? Thin->CheckTransferConnection() :
            wait == WAIT_FAILED ? GetLastError() : ERROR_GEN_FAILURE;
        if (wait != WAIT_OBJECT_0 && wait != WAIT_TIMEOUT && error == ERROR_SUCCESS) error = ERROR_GEN_FAILURE;
        if (error != ERROR_SUCCESS)
        {
            CancelOpPhase1();
            CancelOpPhase2(-1);
            Thin->ReportTransferLoss(error, IDS_ERRORREADINGFILE);
            *copyError = TRUE;
            return TRUE;
        }
        // A stale signalled event must not turn the poll into a busy loop.
        if (wait == WAIT_OBJECT_0 && !HasOverlappedIoCompleted(overlapped)) Sleep(1);
    }
}
#endif

void DoCopyFileLoopAsync(CAsyncCopyParams* asyncPar, HANDLE& in, HANDLE& out, void* buffer, int& limitBufferSize,
                         COperations* script, CProgressDlgData& dlgData, BOOL wholeFileAllocated, COperation* op,
                         const CQuadWord& totalDone, BOOL& copyError, BOOL& skipCopy, HWND hProgressDlg,
                         CQuadWord& operationDone, CQuadWord& fileSize, int bufferSize,
                         int& allocWholeFileOnStart, BOOL& copyAgain, const CQuadWord& lastTransferredFileSize
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                         , CThinCopyWorker* thin
#endif
                         )
{
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    ThinCopyTestSignal(L"SAM_UAC_TEST_ASYNC_EVENT");
#endif
    CQuadWord allocFileSize = fileSize;
    DWORD err = NO_ERROR;
    DWORD bytes = 0; // helper DWORD - how many bytes were read/written in the block

    // if the source/target is on the network: disable local client-side in-memory caching
    // http://msdn.microsoft.com/en-us/library/ee210753%28v=vs.85%29.aspx
    if ((op->OpFlags & OPFL_SRCPATH_IS_NET) && !DisableLocalBuffering(asyncPar, in, &err))
        TRACE_E("DoCopyFileLoopAsync(): IOCTL_LMR_DISABLE_LOCAL_BUFFERING failed for network source file: " << op->SourceName << ", error: " << GetErrorText(err));
    if ((op->OpFlags & OPFL_TGTPATH_IS_NET) && !DisableLocalBuffering(asyncPar, out, &err))
        TRACE_E("DoCopyFileLoopAsync(): IOCTL_LMR_DISABLE_LOCAL_BUFFERING failed for network target file: " << op->TargetName << ", error: " << GetErrorText(err));

    // copy loop parameters
    int numOfBlocks = 8;

    // Copy operation context (prevents passing heaps of parameters to helper functions, now context methods)
    CCopy_Context ctx(asyncPar, numOfBlocks, &dlgData, op, hProgressDlg, &in, &out, wholeFileAllocated, script,
                      &operationDone, &totalDone, &lastTransferredFileSize
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                      , thin
#endif
                      );
    BOOL doCopy = TRUE;
    while (doCopy)
    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
        if (thin)
        {
            const DWORD connectionError = thin->CheckTransferConnection();
            if (connectionError != ERROR_SUCCESS)
            {
                ctx.CancelOpPhase1();
                ctx.CancelOpPhase2(-1);
                thin->ReportTransferLoss(connectionError, IDS_ERRORREADINGFILE);
                copyError = TRUE;
                return;
            }
        }
#endif
        if (ctx.ForceOp != fopWriting && ctx.FreeBlocks > 0 && !ctx.ReadingDone && ctx.ReadingBlocks < (numOfBlocks + 1) / 2) // read in parallel at most up to half of the blocks
        {
            DWORD toRead = ctx.ReadOffset + CQuadWord(limitBufferSize, 0) <= fileSize ? limitBufferSize : (fileSize - ctx.ReadOffset).LoDWord;
            BOOL testEOF = toRead == 0;
            if (!testEOF || ctx.ReadingBlocks == 0) // data read or EOF test (the EOF test runs only when all reads are finished)
            {
                if (ctx.BlockState[ctx.FreeBlockIndex] != cbsFree)
                    ctx.FreeBlockIndex = ctx.FindBlock(cbsFree);
                // EOF test = read the entire block, otherwise read the usual 'toRead'
                if (ctx.StartReading(ctx.FreeBlockIndex, testEOF ? limitBufferSize : toRead, &err, testEOF))
                    continue; // success (asynchronous read started), try to start another read
                else
                { // error (starting asynchronous read)
                    if (!ctx.HandleReadingErr(-1, err, &copyError, &skipCopy, &copyAgain))
                        return; // cancel/skip(skip-all)/retry-complete
                    continue;   // retry-resume
                }
            }
        }
        // reading has already been issued or is unnecessary, check whether something is completed
        BOOL shouldWait = TRUE; // TRUE = nothing else can be queued asynchronously, we must wait for some pending operation to finish
        BOOL retryCopy = FALSE; // TRUE = after an error we should run Retry = start over from the beginning of the "doCopy" loop
        // two passes are needed only for synchronous writes (we want to mark it
        // completed immediately and not after another read, mainly for progress reporting)
        for (int afterWriting = 0; afterWriting < 2; afterWriting++)
        {
            for (int i = 0; i < _countof(ctx.BlockState); i++)
            {
                if (ctx.BlockState[i] > cbsInProgress && HasOverlappedIoCompleted(asyncPar->GetOverlapped(i)))
                {
                    shouldWait = FALSE; // in the spirit of "keep it simple" (there are situations where it could remain TRUE, but we ignore them)
                    switch (ctx.BlockState[i])
                    {
                    case cbsReading:    // reading the source file into a block - requested (in progress)
                    case cbsTestingEOF: // testing for the end of the source file
                    {
                        BOOL testingEOF = ctx.BlockState[i] == cbsTestingEOF;

#ifdef ASYNC_COPY_DEBUG_MSG
                        TRACE_I("READ done: " << i);
#endif // ASYNC_COPY_DEBUG_MSG

                        BOOL res = GetOverlappedResult(in, asyncPar->GetOverlapped(i), &bytes, TRUE);
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (res && bytes != 0)
                            ThinCopyTestObserve(L"SAM_UAC_TEST_ASYNC_READ_COMPLETED_EVENT");
#endif
                        if (testingEOF && res && bytes == 0)
                        {
                            res = FALSE; // MSDN says it should return FALSE and ERROR_HANDLE_EOF at EOF, so enforce that (Novell Netware 6.5 disk returns TRUE)
                            SetLastError(ERROR_HANDLE_EOF);
                        }
                        if (res || GetLastError() == ERROR_HANDLE_EOF)
                        {
                            ctx.AutoRetryAttemptsSNAP = 0;
                            if (!res) // EOF at the beginning of the block (for cbsReading only: EOF can also be before this block and will be handled later in a block with a lower offset)
                            {
                                // when GetOverlappedResult() returns FALSE it does not have to return bytes==0 
                                // (TRACE_C existed for that and crashes happened), so zero the bytes explicitly
                                bytes = 0;
                                if (testingEOF)
                                    ctx.ReadingDone = TRUE; // confirmed end of the source file, stop reading further
                                // we must not force fopWriting (we have not read anything, there is nothing to write), unless this is an EOF test,
                                // let the other asynchronous reads finish, then perform the EOF test, and only then continue with writing
                                ctx.ForceOp = fopNotUsed;
                            }
                            if (bytes < ctx.BlockDataLen[i]) // the file is shorter than expected -> set the new file size
                            {
                                if (!testingEOF || bytes != 0)
                                    ctx.ReadOffset = fileSize = ctx.BlockOffset[i] + CQuadWord(bytes, 0);
                                if (!testingEOF)
                                    ctx.DiscardBlocksBehindEOF(fileSize, i);
                                if (bytes == 0) // EOF = no data, free the block
                                {
                                    ctx.FreeBlock(i);
                                    if (testingEOF)
                                        doCopy = !ctx.IsOperationDone(numOfBlocks); // verify whether this finished the copy
                                }
                                else
                                    ctx.BlockDataLen[i] = bytes; // pretend we intended to read exactly this much
                            }
                            else
                            {
                                if (testingEOF) // we were looking for EOF and read a full block; the file probably grew significantly, determine the new size
                                {
                                    ctx.ReadOffset = ctx.BlockOffset[i] + CQuadWord(bytes, 0);
                                    ctx.GetNewFileSize(op->SourceName, in, &fileSize, ctx.ReadOffset);
                                }
                            }
                            if (ctx.BlockState[i] == cbsReading || ctx.BlockState[i] == cbsTestingEOF)
                            {
                                ctx.ReadingBlocks--;
                                ctx.BlockState[i] = cbsRead;
                            }
                        }
                        else // error
                        {
                            if (!ctx.HandleReadingErr(i, GetLastError(), &copyError, &skipCopy, &copyAgain))
                                return;       // cancel/skip(skip-all)/retry-complete
                            retryCopy = TRUE; // retry-resume
                        }
                        break;
                    }

                    case cbsWriting: // writing a block to the target file
                    {
#ifdef ASYNC_COPY_DEBUG_MSG
                        TRACE_I("WRITE done: " << i);
#endif // ASYNC_COPY_DEBUG_MSG

                        BOOL res = GetOverlappedResult(out, asyncPar->GetOverlapped(i), &bytes, TRUE);
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (res && bytes != 0 && bytes == ctx.BlockDataLen[i])
                            ThinCopyTestMarkWriteCompleted(true);
#endif
                        if (!res || bytes != ctx.BlockDataLen[i]) // error
                        {
                            err = GetLastError();
                            if (err == NO_ERROR && bytes != ctx.BlockDataLen[i])
                                err = ERROR_DISK_FULL;
                            CQuadWord maxWriteOffset = ctx.WriteOffset;
                            if (!ctx.HandleWritingErr(i, err, &copyError, &skipCopy, &copyAgain, allocFileSize, maxWriteOffset))
                                return;       // cancel/skip(skip-all)/retry-complete
                            retryCopy = TRUE; // retry-resume
                            break;
                        }

                        if (ctx.HandleSuspModeAndCancel(&copyError))
                            return; // cancel

                        script->AddBytesToSpeedMetersAndTFSandPS(bytes, FALSE, bufferSize, &limitBufferSize);

                        if (!script->ChangeSpeedLimit)                                 // if the speed limit can change, this is not a "suitable" place to wait
                        {
                            if (ctx.HandleSuspModeAndCancel(&copyError, TRUE)) return;
                        }
                        operationDone += CQuadWord(bytes, 0);
                        SetProgressWithoutSuspend(hProgressDlg, CaclProg(operationDone, op->Size),
                                                  CaclProg(totalDone + operationDone, script->TotalSize), dlgData);

                        if (script->ChangeSpeedLimit)                                  // the speed limit is likely to change, this is a "suitable" place to wait until the
                        {                                                              // worker resumes so we can get the buffer size for copying again
                            if (ctx.HandleSuspModeAndCancel(&copyError, TRUE)) return;
                            script->GetNewBufSize(&limitBufferSize, bufferSize);
                        }

                        // break; // the break is intentionally missing here...
                    }
                    case cbsDiscarded: // reading the source file beyond its end (should only return the EOF error)
                    {
                        ctx.FreeBlock(i);
                        doCopy = !ctx.IsOperationDone(numOfBlocks);
                        break;
                    }
                    }
                }
                if (!doCopy || retryCopy)
                    break;
            }
            if (!doCopy || retryCopy)
                break;

            // we have read data into blocks, check whether they can be written to the target file;
            // written/discarded blocks were freed (we will read into them again at the top of the loop)
            CQuadWord nextReadBlkOffset; // lowest offset of a skipped cbsRead block
            do
            {
                nextReadBlkOffset.SetUI64(0);
                // write in parallel at most up to half of the blocks
                for (int i = 0; ctx.ForceOp != fopReading && i < _countof(ctx.BlockState) && ctx.WritingBlocks < (numOfBlocks + 1) / 2; i++)
                {
                    if (ctx.BlockState[i] == cbsRead)
                    {
                        if (ctx.WriteOffset == ctx.BlockOffset[i])
                        {
                            if (!ctx.StartWriting(i, &err))
                            { // error (asynchronous write)
                                CQuadWord maxWriteOffset = ctx.WriteOffset + CQuadWord(ctx.BlockDataLen[i], 0);
                                if (!ctx.HandleWritingErr(i, err, &copyError, &skipCopy, &copyAgain, allocFileSize, maxWriteOffset))
                                    return;       // cancel/skip(skip-all)/retry-complete
                                retryCopy = TRUE; // retry-resume
                                break;
                            }
                        }
                        else
                        {
                            if (nextReadBlkOffset.Value == 0 || ctx.BlockOffset[i] < nextReadBlkOffset)
                                nextReadBlkOffset = ctx.BlockOffset[i];
                        }
                    }
                } // we have another cbsRead block adjoining the written portion of the target file -> keep writing
            } while (!retryCopy && ctx.ForceOp != fopReading && nextReadBlkOffset.Value != 0 && nextReadBlkOffset == ctx.WriteOffset &&
                     ctx.WritingBlocks < (numOfBlocks + 1) / 2); // write in parallel at most up to half of the blocks
            if (retryCopy || ctx.ForceOp != fopReading)
                break; // we are going to Retry or the write was not synchronous (finished in about 0 ms) or we only write now, so two passes are pointless
        }
        if (!doCopy || retryCopy)
            continue;

        if (shouldWait) // another pass through the loop is pointless, no chance to start a new read or write, wait
        {               // for the oldest asynchronous operation to finish
            DWORD oldestBlockTime = 0;
            int oldestBlockIndex = -1;
            for (int i = 0; i < _countof(ctx.BlockState); i++)
            {
                if (ctx.BlockState[i] > cbsInProgress)
                {
                    DWORD ti = ctx.CurTime - ctx.BlockTime[i];
                    if (oldestBlockTime < ti)
                    {
                        oldestBlockTime = ti;
                        oldestBlockIndex = i;
                    }
                }
            }
            if (oldestBlockIndex == -1)
                TRACE_C("DoCopyFileLoopAsync(): unexpected situation: unable to find any block with operation in progress!");

#ifdef ASYNC_COPY_DEBUG_MSG
            TRACE_I("wait: GetOverlappedResult: " << oldestBlockIndex << (ctx.BlockState[oldestBlockIndex] == cbsWriting ? " WRITE" : " READ"));
#endif // ASYNC_COPY_DEBUG_MSG

            // wait for the oldest pending asynchronous operation to complete here
            // for the source file ('in') this covers: cbsReading, cbsTestingEOF, and cbsDiscarded
            // for the target file ('out') this covers only cbsWriting
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
            if (ctx.WaitForPendingTransfer(ctx.BlockState[oldestBlockIndex] == cbsWriting ? out : in,
                                           asyncPar->GetOverlapped(oldestBlockIndex), &bytes, &copyError))
                return;
#else
            GetOverlappedResult(ctx.BlockState[oldestBlockIndex] == cbsWriting ? out : in,
                                asyncPar->GetOverlapped(oldestBlockIndex), &bytes, TRUE);
#endif

#ifdef ASYNC_COPY_DEBUG_MSG
            char sss[1000];
            sprintf(sss, "wait done: 0x%08X 0x%08X", ctx.BlockOffset[oldestBlockIndex].LoDWord, bytes);
            TRACE_I(sss);
#endif // ASYNC_COPY_DEBUG_MSG

            if (ctx.HandleSuspModeAndCancel(&copyError))
                return; // cancel
        }
    }
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    if (thin)
    {
        const DWORD connectionError = thin->CheckTransferConnection();
        if (connectionError != ERROR_SUCCESS)
        {
            ctx.CancelOpPhase1();
            ctx.CancelOpPhase2(-1);
            thin->ReportTransferLoss(connectionError, IDS_ERRORREADINGFILE);
            copyError = TRUE;
            return;
        }
    }
#endif
    if (ctx.ReadOffset != ctx.WriteOffset || operationDone != ctx.WriteOffset)
        TRACE_C("DoCopyFileLoopAsync(): unexpected situation after copy: ReadOffset != WriteOffset || operationDone != ctx.WriteOffset");

    if (wholeFileAllocated) // we allocated the full size of the file (meaning the allocation made sense, e.g. the file cannot be empty)
    {
        if (operationDone < allocFileSize) // and the source file shrank, trim it here
        {
            while (1)
            {
                CQuadWord off = ctx.WriteOffset;
                off.LoDWord = SetFilePointer(out, off.LoDWord, (LONG*)&(off.HiDWord), FILE_BEGIN);
                if (off.LoDWord == INVALID_SET_FILE_POINTER && GetLastError() != NO_ERROR ||
                    off != ctx.WriteOffset ||
                    !SetEndOfFile(out))
                {
                    DWORD err2 = GetLastError();
                    if ((off.LoDWord != INVALID_SET_FILE_POINTER || err2 == NO_ERROR) && off != ctx.WriteOffset)
                        err2 = ERROR_INVALID_FUNCTION; // successful SetFilePointer, but off != ctx.WriteOffset: will probably never happen, included for completeness
                    if (!ctx.HandleWritingErr(-1, err2, &copyError, &skipCopy, &copyAgain, allocFileSize, CQuadWord(0, 0)))
                        return; // cancel/skip(skip-all)/retry-complete
                                // retry-resume
                }
                else
                    break; // success
            }
        }

        if (allocWholeFileOnStart == 0 /* need-test */)
        {
            CQuadWord curFileSize;
            curFileSize.LoDWord = GetFileSize(out, &curFileSize.HiDWord);
            BOOL getFileSizeSuccess = (curFileSize.LoDWord != INVALID_FILE_SIZE || GetLastError() == NO_ERROR);
            if (getFileSizeSuccess && curFileSize == operationDone)
            { // verify that no extra bytes were appended to the end of the file + that we can truncate the file
                allocWholeFileOnStart = 1 /* yes */;
            }
            else
            {
#ifdef _DEBUG
                if (getFileSizeSuccess)
                {
                    char num1[50];
                    char num2[50];
                    TRACE_E("DoCopyFileLoopAsync(): unable to allocate whole file size before copy operation, please report "
                            "under what conditions this occurs! Error: different file sizes: target="
                            << NumberToStr(num1, curFileSize) << " bytes, source=" << NumberToStr(num2, operationDone) << " bytes");
                }
                else
                {
                    DWORD err2 = GetLastError();
                    TRACE_E("DoCopyFileLoopAsync(): unable to test result of allocation of whole file size before copy operation, please report "
                            "under what conditions this occurs! GetFileSize("
                            << op->TargetName << ") error: " << GetErrorText(err2));
                }
#endif
                allocWholeFileOnStart = 2 /* no */; // skip further attempts on this target disk

                while (1)
                {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                    if (thin && thin->ScopedTarget())
                    {
                        if (!thin->CloseScopedTarget(out) || !THIN_DELETE_TARGET(thin, FALSE))
                        {
                            copyError = TRUE;
                            return;
                        }
                        HANDLES(CloseHandle(in));
                        in = NULL;
                        copyAgain = TRUE;
                        return;
                    }
#endif
                    HANDLES(CloseHandle(out));
                    out = NULL;
                    WorkerClearReadOnlyW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL)); // in case it was created as read-only (should never happen) so we can handle it
                    if (DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()))
                    {
                        HANDLES(CloseHandle(in));
                        copyAgain = TRUE; // goto COPY_AGAIN;
                        return;
                    }
                    else
                    {
                        if (!ctx.HandleWritingErr(-1, GetLastError(), &copyError, &skipCopy, &copyAgain, allocFileSize, CQuadWord(0, 0)))
                            return; // cancel/skip(skip-all)/retry-complete
                                    // retry-resume
                    }
                }
            }
        }
    }
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    bool allBlocksFree = true;
    for (const auto state : ctx.BlockState)
        allBlocksFree = allBlocksFree && state == cbsFree;
    if (ctx.IsOperationDone(numOfBlocks) && allBlocksFree && ctx.ReadingBlocks == 0 && ctx.WritingBlocks == 0 &&
        !copyError && !skipCopy && !copyAgain && !*dlgData.CancelWorker &&
        ctx.ReadOffset == ctx.WriteOffset && operationDone == ctx.WriteOffset)
        ThinCopyTestObserve(L"SAM_UAC_TEST_ASYNC_DRAINED_EVENT");
#endif
}

// Broker transfers report through the existing progress dialog so cancellation
// and visible progress remain coordinated with the native worker.
static Uac::Result ExecuteWithNativeTransferProgress(const Uac::PreparedTransfer& request, HWND progress,
                                                       HANDLE cancel, Uac::TransferJobSession* job,
                                                       const COperation& op, COperations& script,
                                                       CProgressDlgData& dlgData, const CQuadWord& totalDone)
{
    struct NativeTransferProgress
    {
        HWND dialog;
        const COperation& operation;
        COperations& script;
        CProgressDlgData& data;
        CQuadWord completed;
        bool verifyingMove;
        CQuadWord transferred{0, 0};
        bool shown = false;
    } state{progress, op, script, dlgData, totalDone, request.IsMoveCompletion()};
    script.GetTFS(&state.transferred);
    const auto updateProgress = [](void* context, ULONGLONG bytes, ULONGLONG total) {
        auto& state = *static_cast<NativeTransferProgress*>(context);
        if (state.verifyingMove)
        {
            // The normal copy already contributed these bytes to the job.
            const auto& size = state.operation.FileSize;
            const auto checked = CQuadWord().SetUI64((std::min)(bytes, size.Value));
            SetProgressWithoutSuspend(state.dialog, (std::min)(999, CaclProg(checked, size)),
                                      CaclProg(state.completed, state.script.TotalSize), state.data);
            state.shown = true;
            return;
        }
        const ULONGLONG operationSize = state.operation.Size.Value;
        CQuadWord current = CQuadWord().SetUI64((std::min)(bytes, operationSize));
        int item = CaclProg(current, state.operation.Size);
        if (total)
        {
            // A tree's work unit and the raw encrypted stream's byte count
            // differ from the ordinary logical byte counter.
            const double fraction = static_cast<double>(bytes) / static_cast<double>(total);
            item = static_cast<int>(1000 * fraction);
            current.SetUI64(static_cast<ULONGLONG>(operationSize * fraction));
        }
        else
            state.script.SetTFSandProgressSize(state.transferred + current, state.completed + current);
        item = (std::min)(999, item);
        const int summary = state.operation.Opcode == ocCopyProtectedTree ? item
            : (std::min)(999, CaclProg(state.completed + current, state.script.TotalSize));
        SetProgressWithoutSuspend(state.dialog, item, summary, state.data);
        state.shown = true;
    };
    const auto result = request.Execute(progress, cancel, job, updateProgress, &state, NotifyNativeBrokerActivity);
    if (state.shown)
    {
        // Advisory progress must not count as completed work or be added twice.
        if (!state.verifyingMove)
            script.SetTFSandProgressSize(state.transferred, totalDone);
        if (state.verifyingMove || result.error != ERROR_SUCCESS || result.unknown)
            SetProgressWithoutSuspend(progress, 0, CaclProg(totalDone, script.TotalSize), dlgData);
    }
    return result;
}

struct CreateOnlySourceReceipt
{
    Uac::MoveFileIdentity source{}, parent{};
    Uac::TransferJobSession* session = nullptr;
    ULONGLONG opening = 0;
};

// Reuse only a compatible job-scoped broker session and keep its lifetime in
// the operation script, rather than granting the whole application elevation.
static bool ExecuteWorkerTransfer(HWND progress, const COperation& op, COperations& script,
                                  CQuadWord& totalDone, CProgressDlgData& dlgData, BOOL& success,
                                  Uac::PreparedTransfer& request, DWORD& error, bool targetDenied = false,
                                  CreateOnlySourceReceipt* receipt = nullptr)
{
    if (receipt) *receipt = {};
    const bool moving = request.IsMove();
    success = FALSE;
    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE);
    if (*dlgData.CancelWorker)
        return true;
    if (script.CopySource && script.CopySource->ElevationDeclined)
        return false; // Keep the original error after Windows refused this copy job.
    const auto sourceDisplay = SalPathRemoveExtendedPrefixW(op.SourceNameW.c_str());
    const auto targetDisplay = SalPathRemoveExtendedPrefixW(op.TargetNameW.c_str());
    const auto sourceText = SalWideToMultiBytePath(sourceDisplay.c_str(), CP_UTF8);
    const auto targetText = SalWideToMultiBytePath(targetDisplay.c_str(), CP_UTF8);
    // Keep the create-only job for the supported single-file F5 probe: a
    // racing existing target must be reviewed on this same scoped session.
    const bool singleProbeJob = script.Count == 1 && op.Opcode == ocCopyFile &&
        (op.OpFlags & OPFL_UAC_TRANSFER_ELIGIBLE) && !(op.OpFlags & OPFL_AS_ENCRYPTED) &&
        !(op.Attr & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) &&
        Uac::IsNativePlainCopyFile(op.Attr) && !request.IsOverwrite() && !request.IsTree() &&
        !request.IsDirectoryCopyEntry() && !request.PreservesSecurity() && !request.PreservesCompression() &&
        !request.PreservesEncryption() && !script.OverwriteOlder && !script.CopySecurity && !script.CopyAttrs &&
        script.CopyMoveConflictMode != CMCM_SCAN_AHEAD && dlgData.CnfrmFileOver &&
        !dlgData.OverwriteAll && !dlgData.SkipAllOverwrite && !dlgData.ConflictDecisionInjected;
    const bool shareJob = (script.Count > 1 || request.HasDeferredTarget() || request.IsDirectoryCopyEntry() ||
                           singleProbeJob) && request.CanShareJob();
    auto& jobs = dlgData.TransferJobs;
    auto existing = shareJob ? std::find_if(jobs.begin(), jobs.end(), [&](const auto& job) { return request.IsInJob(job); })
                             : jobs.end();
    auto* planned = script.CopySource && script.CopySource->Session ? script.CopySource->Session.get() : nullptr;
    if (moving && script.MoveBatchSession)
        planned = script.MoveBatchSession.get();
    if (planned && (!planned->IsOpen() || !request.IsInJob(*planned)))
    {
        error = planned->IsOpen() ? ERROR_FILE_INVALID : ERROR_BROKEN_PIPE;
        return false;
    }
    const bool merge = !planned && existing == jobs.end() && (op.OpFlags & OPFL_UAC_TREE_ENTRY) &&
                       !(op.OpFlags & OPFL_UAC_TREE_ROOT);
    auto& pending = dlgData.PendingTreeMerge;
    if (merge && (!shareJob || !pending || !pending->Request.AllowsTreeEntry(request)))
        return false; // Descendants cannot widen the tree or reopen an ended session.
    if (!planned && existing == jobs.end())
    {
        Uac::TransferPrompt prompt{merge ? pending->Request : request,
            merge ? pending->Source.c_str() : sourceText.c_str(),
            merge ? pending->Target.c_str() : targetText.c_str(), !merge && targetDenied};
        SendMessage(progress, WM_USER_DIALOG, WORKER_DIALOG_UAC_TRANSFER, reinterpret_cast<LPARAM>(&prompt));
        if (*dlgData.CancelWorker)
        {
            jobs.clear();
            error = ERROR_CANCELLED;
            return true;
        }
        const DWORD promptWait = dlgData.CancelWorkerEvent ? WaitForSingleObject(dlgData.CancelWorkerEvent, 0) : WAIT_FAILED;
        const DWORD promptWaitError = !dlgData.CancelWorkerEvent ? ERROR_INVALID_HANDLE :
            promptWait == WAIT_FAILED ? GetLastError() : ERROR_INVALID_HANDLE;
        if (promptWait == WAIT_OBJECT_0)
        {
            jobs.clear();
            error = ERROR_CANCELLED;
            return true;
        }
        if (promptWait != WAIT_TIMEOUT)
        {
            error = promptWaitError ? promptWaitError : ERROR_INVALID_HANDLE;
            return false;
        }
        if (prompt.promptError != ERROR_SUCCESS)
        {
            error = prompt.promptError;
            return false;
        }
        if (!prompt.approved)
        {
            jobs.clear();
            error = ERROR_CANCELLED;
            return true;
        }
    }
    const HANDLE cancel = dlgData.CancelWorkerEvent;
    if (WaitForSingleObject(cancel, 0) == WAIT_OBJECT_0)
    {
        jobs.clear();
        return true;
    }
    if (!planned && shareJob && existing == jobs.end())
        existing = jobs.emplace(jobs.end());
    const auto result = [&] {
        if (merge)
        {
            const auto opened = pending->Request.Execute(progress, cancel, &*existing, nullptr, nullptr, NotifyNativeBrokerActivity);
            pending.reset();
            // Opening scope makes no filesystem changes. Never launch an item
            // separately if that session did not open or does not contain it.
            if (opened.error || opened.unknown || !request.IsInJob(*existing))
                return Uac::Result{opened.error ? opened.error : ERROR_BROKEN_PIPE, false};
        }
        return ExecuteWithNativeTransferProgress(request, progress, cancel,
            planned ? planned : existing != jobs.end() ? &*existing : nullptr, op, script, dlgData, totalDone);
    }();
    const bool cancelled = WaitForSingleObject(cancel, 0) == WAIT_OBJECT_0 ||
                           *dlgData.CancelWorker || result.error == ERROR_CANCELLED;
    if (cancelled || result.unknown)
    {
        jobs.clear();
        existing = jobs.end();
        if (planned)
            planned->Close();
    }
    else if (existing != jobs.end() && !existing->IsOpen())
    {
        jobs.erase(existing);
        existing = jobs.end();
    }
    if (result.unknown)
    {
        const WPARAM message = request.NeedsDiskRecoveryWarning(result) ?
            WORKER_DIALOG_UAC_DISK_RECOVERY_UNKNOWN : WORKER_DIALOG_UAC_TRANSFER_UNKNOWN;
        SendMessage(progress, WM_USER_DIALOG, message, moving);
        return true;
    }
    if (result.error != ERROR_SUCCESS)
    {
        error = cancelled ? ERROR_CANCELLED : result.error;
        if (!cancelled && receipt && singleProbeJob && (error == ERROR_FILE_EXISTS || error == ERROR_ALREADY_EXISTS))
        {
            auto* used = planned ? planned : existing != jobs.end() ? &*existing : nullptr;
            if (used && used->OpeningGeneration() && request.IsInJob(*used))
            {
                request.SourceIdentities(receipt->source, receipt->parent);
                receipt->session = used;
                receipt->opening = used->OpeningGeneration();
            }
        }
        if (error == ERROR_FILE_INVALID && request.IsOverwrite() && dlgData.ConflictDecisionInjected)
        {
            dlgData.ConflictTargetChanged = TRUE;
            success = TRUE; // Dispatch requeues the conflict without accounting for a completed file.
            return true;
        }
        return error == ERROR_CANCELLED || *dlgData.CancelWorker != FALSE;
    }
    if (request.IsMoveCompletion() || request.IsDirectoryCopyEntry())
    {
        success = TRUE; // The owning worker path accounts for the item.
        return true;
    }
    totalDone += op.Size;
    if (!moving || request.IsCrossVolumeMove())
    {
        const CQuadWord mainWork = max(op.FileSize, COPY_MIN_FILE_SIZE);
        const CQuadWord namedBytes = (op.OpFlags & OPFL_COPY_ADS) != 0 && op.Size > mainWork ? op.Size - mainWork : CQuadWord(0, 0);
        script.AddBytesToTFSandSetProgressSize(op.FileSize + namedBytes, totalDone);
    }
    SetProgress(progress, 0, CaclProg(totalDone, script.TotalSize), dlgData);
    success = TRUE;
    return true;
}

// The UI-side listing records a request per source path. Reuse that exact
// request on the worker thread without passing the panel's listing pipe here.
static const COperations::ProtectedFileSource* ListedTransferSource(const COperation& op, const COperations& script)
{
    if (!(op.OpFlags & OPFL_UAC_TRANSFER_LISTED) || !script.ProtectedFileSources)
        return nullptr;
    const auto& sources = *script.ProtectedFileSources;
    const auto listed = sources.find(op.SourceNameW);
    return listed != sources.end() ? &listed->second : nullptr;
}

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
bool CThinCopyWorker::Configure(bool isMove, bool copyADS, bool encrypted)
{
    // This check performs no allocation or I/O: ordinary copies should not
    // become dependent on preparing an elevation request.
    const bool treeMove = isMove && script.MoveTreeTransfer && script.CopySource && script.CopySource->Session &&
                          (operation.OpFlags & OPFL_UAC_TREE_ENTRY);
    active = (!isMove || treeMove) && !copyADS && !encrypted && !script.CopySecurity &&
#ifndef SAM_UAC_THIN_REOPEN_PROTOTYPE
        !script.CopyAttrs &&
#endif
        !script.IgnoreTransferAds && !script.OverwriteOlder && !script.DeferredTransferTarget &&
        (operation.OpFlags & OPFL_UAC_TRANSFER_ELIGIBLE) &&
        !(operation.OpFlags & OPFL_AS_ENCRYPTED) && operation.SourceNameWValid &&
        operation.TargetNameWValid && (Uac::IsNativePlainCopyFile(operation.Attr) ||
            (script.CopyAttrs && Uac::IsNativeCompressedCopyFile(operation.Attr))) &&
        !(script.CopySource && script.CopySource->ElevationDeclined);
#ifdef SAM_UAC_NATIVE_TREE_COPY
    active = active && (operation.OpFlags & OPFL_UAC_TREE_ENTRY) &&
             script.CopySource && script.CopySource->Session;
#endif
    return active;
}

bool CThinCopyWorker::SourceContinuityAllowsElevation() const
{
    if (sourceContinuityLost || (earlierSourceRequired && !earlierSourceKnown))
    {
        SetLastError(ERROR_FILE_INVALID);
        return false;
    }
    return true;
}

bool CThinCopyWorker::TargetContinuityAllowsElevation() const
{
    if (targetContinuityLost)
    {
        SetLastError(ERROR_FILE_INVALID);
        return false;
    }
    return true;
}

bool CThinCopyWorker::EnsurePrepared()
{
    if (terminal || cleanupUncertain)
    {
        SetLastError(ERROR_OPERATION_ABORTED);
        return false;
    }
    // A failed metadata query is not a substitution. Recheck the currently
    // open source before applying the gate, including on an existing request.
    if (sourceHandle && *sourceHandle && *sourceHandle != INVALID_HANDLE_VALUE &&
        !RememberSource(*sourceHandle, true))
        return false;
    if (!SourceContinuityAllowsElevation() || !TargetContinuityAllowsElevation())
        return false;
    if (request)
        return true;
    try
    {
        const auto* listed = ListedTransferSource(operation, script);
        if ((operation.OpFlags & OPFL_UAC_TRANSFER_LISTED) && (!listed || !listed->Request))
        {
            SetLastError(ERROR_FILE_INVALID);
            return false;
        }
        std::optional<Uac::ListedTransferTarget> treeTarget;
        if ((operation.OpFlags & OPFL_UAC_TREE_ENTRY) && script.CopySource && script.CopySource->Session)
        {
            Uac::ListedTransferTarget targetParent;
            bool matches = false;
            const DWORD status = script.CopySource->Session->CaptureTreeTarget(
                operation.SourceNameW, operation.TargetNameW, targetParent, matches);
            if (status || !matches)
            {
                SetLastError(status ? status : ERROR_FILE_INVALID);
                return false;
            }
            treeTarget.emplace(std::move(targetParent));
        }
        auto candidate = std::make_unique<Uac::PreparedTransfer>();
        if (!candidate->Prepare(operation.SourceNameW, operation.TargetNameW, operation.FileSize.Value,
                                Uac::Operation::Copy, listed ? listed->Request.get() : nullptr, nullptr,
                                treeTarget ? &*treeTarget : nullptr))
        {
            SetLastError(ERROR_FILE_INVALID);
            return false;
        }
        if (earlierSourceKnown)
        {
            Uac::MoveFileIdentity expected{}, parent{};
            candidate->SourceIdentities(expected, parent);
            sourceVerified = earlierSource.serial == expected.serial &&
                             std::memcmp(earlierSource.id, expected.id, sizeof(expected.id)) == 0;
            if (!sourceVerified)
            {
                sourceContinuityLost = true;
                SetLastError(ERROR_FILE_INVALID);
                return false;
            }
        }
        // Publish only a completely prepared and identity-checked request.
        request = std::move(candidate);
        return true;
    }
    catch (const std::bad_alloc&)
    {
        SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        return false;
    }
}

HANDLE CThinCopyWorker::Open(Uac::ThinOpenKind kind, bool overlapped)
{
    if (!active || terminal)
    {
        SetLastError(ERROR_OPERATION_ABORTED);
        return INVALID_HANDLE_VALUE;
    }
    if (script.MoveTreeTransfer && kind == Uac::ThinOpenKind::Source)
    {
        SetLastError(ERROR_ACCESS_DENIED);
        return INVALID_HANDLE_VALUE;
    }
    if (!WaitBeforeElevation())
        return INVALID_HANDLE_VALUE;
    if (!EnsurePrepared())
        return INVALID_HANDLE_VALUE;
    if (session && !session->IsOpen() && !(pendingConsent && !scopeMayHaveStarted))
    {
        terminal = true;
        SetLastError(ERROR_BROKEN_PIPE);
        return INVALID_HANDLE_VALUE;
    }
    // The source handle observed by the worker must be the exact object in
    // the request, including when an overwrite dialog temporarily closed it.
    if (kind != Uac::ThinOpenKind::Source &&
        (!sourceVerified || !sourceHandle || !*sourceHandle || *sourceHandle == INVALID_HANDLE_VALUE))
    {
        SetLastError(ERROR_FILE_INVALID);
        return INVALID_HANDLE_VALUE;
    }
    if (kind == Uac::ThinOpenKind::TargetRetry && !targetKnown)
    {
        SetLastError(ERROR_FILE_INVALID);
        return INVALID_HANDLE_VALUE;
    }
#if defined(SAM_UAC_THIN_PLANNED_PROTOTYPE) || defined(SAM_UAC_NATIVE_TREE_COPY)
    if (!session)
    {
        if (claimedAnchor && (!script.CopySource || script.CopySource->ThinAnchor != claimedAnchor))
        {
            SetLastError(ERROR_FILE_INVALID);
            return INVALID_HANDLE_VALUE;
        }
        if (claimedAnchor && script.CopySource->Session)
        {
            try
            {
                if (!plannedSession.TakePlanned(script.CopySource->Session, *request))
                {
                    SetLastError(ERROR_FILE_INVALID);
                    return INVALID_HANDLE_VALUE;
                }
            }
            catch (const std::bad_alloc&)
            {
                SetLastError(ERROR_NOT_ENOUGH_MEMORY);
                return INVALID_HANDLE_VALUE;
            }
            plannedTaken = true;
            session = &plannedSession;
            scopeMayHaveStarted = true;
        }
    }
#endif
#ifdef SAM_UAC_NATIVE_TREE_COPY
    if (!session)
    {
        SetLastError(ERROR_BROKEN_PIPE);
        return INVALID_HANDLE_VALUE;
    }
#else
    if (!session)
    {
        auto& sessions = dialog.ThinCopyJobs;
        decltype(sessions.begin()) it;
        try
        {
            it = std::find_if(sessions.begin(), sessions.end(),
                [&](const Uac::ThinCopySession& item) { return item.IsOpen() && item.Matches(*request); });
        }
        catch (const std::bad_alloc&)
        {
            SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return INVALID_HANDLE_VALUE;
        }
        bool newlyApproved = false;
        if (it == sessions.end())
        {
            try { it = sessions.emplace(sessions.end()); }
            catch (const std::bad_alloc&) { SetLastError(ERROR_NOT_ENOUGH_MEMORY); return INVALID_HANDLE_VALUE; }
            auto* planned = script.CopySource && script.CopySource->Session
                ? script.CopySource->Session.get() : nullptr;
            if (planned && (!planned->IsOpen() || !it->Attach(*planned, *request)))
            {
                sessions.erase(it);
                SetLastError(ERROR_FILE_INVALID);
                return INVALID_HANDLE_VALUE;
            }
            if (!planned)
            {
                if (!WaitBeforeElevation())
                {
                    const DWORD waitError = GetLastError();
                    sessions.erase(it);
                    SetLastError(waitError);
                    return INVALID_HANDLE_VALUE;
                }
                try
                {
                    if (dialog.PendingThinConsent)
                    {
                        const bool eligible = script.Count > 1 && request->CanShareJob() && !request->IsScopedTree();
                        const bool matches = eligible && dialog.PendingThinConsent->Matches(request->ThinBatchScope());
                        // Never carry consent across a different scope.
                        dialog.PendingThinConsent.reset();
                        if (matches)
                        {
                            batchScopeApproved = true;
                            newlyApproved = true;
                        }
                    }
                    if (!newlyApproved)
                    {
                        const auto source = SalWideToMultiBytePath(
                            SalPathRemoveExtendedPrefixW(operation.SourceNameW.c_str()).c_str(), CP_UTF8);
                        const auto targetPath = SalWideToMultiBytePath(
                            SalPathRemoveExtendedPrefixW(operation.TargetNameW.c_str()).c_str(), CP_UTF8);
                        Uac::TransferPrompt prompt{*request, source.c_str(), targetPath.c_str(),
                            kind != Uac::ThinOpenKind::Source};
                        prompt.kind = Uac::TransferPromptKind::ThinPlainCopy;
                        SendMessage(progress, WM_USER_DIALOG, WORKER_DIALOG_UAC_TRANSFER,
                                    reinterpret_cast<LPARAM>(&prompt));
                        if (CancelBeforeElevation())
                        {
                            sessions.erase(it);
                            SetLastError(ERROR_CANCELLED);
                            return INVALID_HANDLE_VALUE;
                        }
                        const DWORD consentWait = dialog.CancelWorkerEvent ? WaitForSingleObject(dialog.CancelWorkerEvent, 0) : WAIT_FAILED;
                        const DWORD consentWaitError = !dialog.CancelWorkerEvent ? ERROR_INVALID_HANDLE :
                            consentWait == WAIT_FAILED ? GetLastError() : ERROR_INVALID_HANDLE;
                        if (consentWait == WAIT_OBJECT_0)
                        {
                            sessions.erase(it);
                            terminal = true;
                            SetLastError(ERROR_CANCELLED);
                            return INVALID_HANDLE_VALUE;
                        }
                        if (consentWait != WAIT_TIMEOUT)
                        {
                            sessions.erase(it);
                            SetLastError(consentWaitError ? consentWaitError : ERROR_INVALID_HANDLE);
                            return INVALID_HANDLE_VALUE;
                        }
                        if (prompt.promptError != ERROR_SUCCESS)
                        {
                            sessions.erase(it);
                            SetLastError(prompt.promptError);
                            return INVALID_HANDLE_VALUE;
                        }
                        if (!prompt.approved)
                        {
                            sessions.erase(it);
                            terminal = true;
                            SetLastError(ERROR_CANCELLED);
                            return INVALID_HANDLE_VALUE;
                        }
                        batchScopeApproved = prompt.batchScopeShownAndApproved;
                        newlyApproved = true;
                    }
                }
                catch (const std::bad_alloc&)
                {
                    // No broker has been started for this new entry. Preserve
                    // other batch sessions and report allocation failure.
                    dialog.PendingThinConsent.reset();
                    sessions.erase(it);
                    SetLastError(ERROR_NOT_ENOUGH_MEMORY);
                    return INVALID_HANDLE_VALUE;
                }
            }
        }
        session = &*it;
        pendingConsent = newlyApproved;
        if (!newlyApproved)
            scopeMayHaveStarted = true;
    }
#endif
    // Pause or cancellation may arrive while the native dialog is open.
    // Do not start the broker until the worker is resumed and not cancelled.
    if (!WaitBeforeElevation())
        return INVALID_HANDLE_VALUE;
    const HANDLE openedSource = kind == Uac::ThinOpenKind::Source
        ? INVALID_HANDLE_VALUE : *sourceHandle;
    const bool hadStarted = scopeMayHaveStarted;
    // From this point on a launch may have happened. A matching approval can
    // be restored only for an explicitly proven pre-probe failure below.
    dialog.PendingThinConsent.reset();
    scopeMayHaveStarted = true;
    pendingConsent = false;
    Uac::ThinScanEvidence scan{};
    const bool scanOverwrite = kind == Uac::ThinOpenKind::TargetOverwrite &&
                               dialog.ConflictDecisionInjected && dialog.InjectedTargetIdentityValid;
    if (scanOverwrite)
    {
        if (operation.ScannedTargetRevision.attributes)
        {
            scan.kind = Uac::ThinScanEvidence::Kind::Revision;
            scan.revision = operation.ScannedTargetRevision;
        }
        else
        {
            scan.kind = Uac::ThinScanEvidence::Kind::LegacyIdentity;
            scan.legacyVolume = dialog.InjectedTargetVolumeSerial;
            scan.legacyIndex = dialog.InjectedTargetFileIndex;
        }
    }
    const bool copyAttrsOpen = script.CopyAttrs && (kind == Uac::ThinOpenKind::TargetCreate ||
                                                     kind == Uac::ThinOpenKind::TargetOverwrite);
    auto result = session->Open(progress, *request, kind, overlapped, copyAttrsOpen,
        (kind == Uac::ThinOpenKind::TargetRetry || kind == Uac::ThinOpenKind::TargetReopenWrite) ? &target : nullptr,
        Uac::ThinOpenedSource{openedSource}, Uac::ThinCancelEvent{dialog.CancelWorkerEvent},
        scanOverwrite ? &scan : nullptr);
    // Native CREATE_NEW retries without read access when it was requested
    // only for attributes. Do not retry a declined or uncertain request.
    if (copyAttrsOpen && kind == Uac::ThinOpenKind::TargetCreate &&
        result.error == ERROR_ACCESS_DENIED && !result.unknown && !result.declined && session->IsOpen())
        result = session->Open(progress, *request, kind, overlapped, false, nullptr,
            Uac::ThinOpenedSource{openedSource}, Uac::ThinCancelEvent{dialog.CancelWorkerEvent}, nullptr);
    if (!hadStarted && !brokerHandleDelivered && !targetCreatedByBroker &&
        result.preProbeFailure && result.error != ERROR_SUCCESS && result.error != ERROR_CANCELLED &&
        result.file == INVALID_HANDLE_VALUE &&
        !result.unknown && !result.declined && !session->IsOpen())
    {
        if (CancelBeforeElevation())
            return INVALID_HANDLE_VALUE;
        const DWORD pendingWait = dialog.CancelWorkerEvent ? WaitForSingleObject(dialog.CancelWorkerEvent, 0) : WAIT_FAILED;
        const DWORD pendingWaitError = !dialog.CancelWorkerEvent ? ERROR_INVALID_HANDLE :
            pendingWait == WAIT_FAILED ? GetLastError() : ERROR_INVALID_HANDLE;
        if (pendingWait == WAIT_OBJECT_0)
        {
            terminal = true;
            SetLastError(ERROR_CANCELLED);
            return INVALID_HANDLE_VALUE;
        }
        if (pendingWait != WAIT_TIMEOUT)
        {
            SetLastError(pendingWaitError ? pendingWaitError : ERROR_INVALID_HANDLE);
            return INVALID_HANDLE_VALUE;
        }
        scopeMayHaveStarted = false;
        pendingConsent = true;
        if (batchScopeApproved && script.Count > 1 && request->CanShareJob() && !request->IsScopedTree())
        {
            try { dialog.PendingThinConsent = request->ThinBatchScope(); }
            catch (const std::bad_alloc&) { dialog.PendingThinConsent.reset(); }
        }
    }
    if (result.unknown)
    {
        // A lost reply can also mean the broker created the target. Preserve
        // it and report an unknown result rather than guessing cleanup is safe.
        ReportTargetFailure(ERROR_PARTIAL_COPY);
        SetLastError(ERROR_PARTIAL_COPY);
        return INVALID_HANDLE_VALUE;
    }
    if (result.declined || result.error == ERROR_CANCELLED)
    {
        terminal = true;
        SetLastError(ERROR_CANCELLED);
        return INVALID_HANDLE_VALUE;
    }
    if (result.error != ERROR_SUCCESS || result.file == INVALID_HANDLE_VALUE)
    {
        SetLastError(result.error ? result.error : ERROR_INVALID_HANDLE);
        return INVALID_HANDLE_VALUE;
    }
    brokerHandleDelivered = true;
    if (kind == Uac::ThinOpenKind::TargetCreate || kind == Uac::ThinOpenKind::TargetRetry || kind == Uac::ThinOpenKind::TargetReopenWrite ||
        kind == Uac::ThinOpenKind::TargetOverwrite)
    {
        // The broker returns the created target identity or the same
        // previously recorded identity after a successful reopen.
        target = result.targetIdentity;
        targetKnown = true;
        targetCreatedByBroker = true;
        if (kind == Uac::ThinOpenKind::TargetOverwrite)
            nativeTargetOverwrite = false;
    }
    // A valid handle may arrive while cancellation is being signalled. Until
    // it is returned, this method owns it and must release it exactly once.
    ThinCopyTestHandleGate(kind, dialog.CancelWorkerEvent);
    const DWORD cancelWait = dialog.CancelWorkerEvent ? WaitForSingleObject(dialog.CancelWorkerEvent, 0) : WAIT_FAILED;
    const DWORD cancelError = !dialog.CancelWorkerEvent ? ERROR_INVALID_HANDLE :
        cancelWait == WAIT_FAILED ? GetLastError() : ERROR_INVALID_HANDLE;
    if (*dialog.CancelWorker || cancelWait != WAIT_TIMEOUT)
    {
        const DWORD reason = *dialog.CancelWorker || cancelWait == WAIT_OBJECT_0 ? ERROR_CANCELLED :
                             cancelError ? cancelError : ERROR_INVALID_HANDLE;
        return CancelReceivedHandle(kind, result.file, reason);
    }
    ThinCopyAcceptedTarget(dataTransferStarted, kind);
    return result.file;
}

HANDLE CThinCopyWorker::CancelReceivedHandle(Uac::ThinOpenKind kind, HANDLE received, DWORD reason)
{
    // This handle has not yet been registered with HANDLES. Close it exactly
    // once before deciding whether it was the worker's target itself.
    if (!CloseHandle(received))
    {
        const DWORD closeError = GetLastError();
        ReportTargetFailure(closeError);
        SetLastError(ERROR_PARTIAL_COPY);
        return INVALID_HANDLE_VALUE;
    }
    const bool receivedWasTarget = kind == Uac::ThinOpenKind::TargetCreate ||
                                   kind == Uac::ThinOpenKind::TargetRetry || kind == Uac::ThinOpenKind::TargetReopenWrite ||
                                   kind == Uac::ThinOpenKind::TargetOverwrite;
    // During a source reopen, or metadata probe, the copy worker can still
    // own an exclusive writable output. Its COPY_ERROR path must close it and
    // then perform the identity-bound cleanup; do not race that live handle.
    const bool discarded = !receivedWasTarget || !targetCreatedByBroker || DiscardTarget();
    terminal = true;
    SetLastError(discarded ? reason : ERROR_PARTIAL_COPY);
    return INVALID_HANDLE_VALUE;
}

bool CThinCopyWorker::RememberSource(HANDLE file, bool force)
{
    sourceVerified = false;
    if (!active || !file || file == INVALID_HANDLE_VALUE || (!force && !request))
        return !sourceContinuityLost;
    if (force)
        earlierSourceRequired = true;
    Uac::MoveFileIdentity actual{};
    if (!Uac::CaptureMoveFileIdentity(file, actual))
        return false;
    if (earlierSourceKnown && (actual.serial != earlierSource.serial ||
        std::memcmp(actual.id, earlierSource.id, sizeof(actual.id)) != 0))
        sourceContinuityLost = true;
    if (sourceContinuityLost)
    {
        SetLastError(ERROR_FILE_INVALID);
        return false;
    }
    earlierSource = actual;
    earlierSourceKnown = true;
    if (!request)
        return true;
    Uac::MoveFileIdentity expected{}, parent{};
    request->SourceIdentities(expected, parent);
    sourceVerified = earlierSource.serial == expected.serial &&
                     std::memcmp(earlierSource.id, expected.id, sizeof(expected.id)) == 0;
    if (!sourceVerified)
    {
        sourceContinuityLost = true;
        SetLastError(ERROR_FILE_INVALID);
    }
    return sourceVerified;
}

void CThinCopyWorker::RememberTarget(HANDLE file, bool force)
{
    if (active && file && file != INVALID_HANDLE_VALUE && !targetCreatedByBroker && !NativeTarget() &&
        (force || request))
    {
        Uac::MoveFileIdentity actual{};
        if (!Uac::CaptureMoveFileIdentity(file, actual))
        {
            if (request || session) suppressLocalCleanup = true;
            return; // keep the last verified identity, never an empty result
        }
        if (targetKnown && (actual.serial != target.serial ||
            std::memcmp(actual.id, target.id, sizeof(actual.id)) != 0))
            targetContinuityLost = true;
        if (targetContinuityLost)
        {
            if (request || session) suppressLocalCleanup = true;
            return; // a known replacement cannot become the new authority
        }
        targetKnown = true;
        target = actual;
        if (!terminal && !cleanupUncertain) suppressLocalCleanup = false;
    }
}

bool CThinCopyWorker::ValidateRetriedTarget(HANDLE file)
{
    Uac::MoveFileIdentity actual{};
    if (!targetKnown)
    {
        suppressLocalCleanup = true;
        SetLastError(ERROR_FILE_INVALID);
        return false;
    }
    if (!Uac::CaptureMoveFileIdentity(file, actual))
    {
        suppressLocalCleanup = true;
        return false; // Retry may still prove the unchanged recorded object
    }
    if (actual.serial != target.serial || std::memcmp(actual.id, target.id, sizeof(target.id)) != 0)
        targetContinuityLost = true;
    if (targetContinuityLost || terminal || cleanupUncertain)
    {
        suppressLocalCleanup = true;
        SetLastError(targetContinuityLost ? ERROR_FILE_INVALID : ERROR_OPERATION_ABORTED);
        return false;
    }
    suppressLocalCleanup = false;
    return true;
}

bool CThinCopyWorker::ReportTargetFailure(DWORD error, int caption)
{
    if (cleanupUncertain) return false;
    cleanupUncertain = true;
    terminal = true;
    const bool cancelled = *dialog.CancelWorker ||
        (dialog.CancelWorkerEvent && WaitForSingleObject(dialog.CancelWorkerEvent, 0) == WAIT_OBJECT_0);
    // No request may follow a terminal uncertainty. Drop all broker-owned
    // pins even when the failure occurred before a discard was accepted.
    // Host duplicates, if any, retain their independent lifetime.
    if (session) session->Close();
    if (error == ERROR_PARTIAL_COPY || cancelled)
    {
        // Ordinary errors are suppressed after cancellation; always deliver
        // the native unknown-result warning when cleanup is uncertain.
        SendMessage(progress, WM_USER_DIALOG, WORKER_DIALOG_UAC_TRANSFER_UNKNOWN, FALSE);
    }
    else
    {
        const CThinTerminalFileError details{error == ERROR_SUCCESS || error == ERROR_CANCELLED
                                                ? ERROR_GEN_FAILURE : error,
                                            caption, operation.TargetName, true};
        SendMessage(progress, WM_USER_DIALOG, WORKER_DIALOG_UAC_THIN_TERMINAL,
                    reinterpret_cast<LPARAM>(&details));
    }
    return false;
}

bool CThinCopyWorker::ReportTransferLoss(DWORD error, int caption)
{
    if (!NativeTarget()) return ReportTargetFailure(error, caption);
    if (terminal) return false;
    terminal = true;
    if (session) session->Close();
    const bool cancelled = *dialog.CancelWorker ||
        (dialog.CancelWorkerEvent && WaitForSingleObject(dialog.CancelWorkerEvent, 0) == WAIT_OBJECT_0);
    if (!cancelled)
    {
        const CThinTerminalFileError details{error == ERROR_SUCCESS || error == ERROR_CANCELLED
                                                ? ERROR_GEN_FAILURE : error,
                                            caption, operation.TargetName, false};
        SendMessage(progress, WM_USER_DIALOG, WORKER_DIALOG_UAC_THIN_TERMINAL,
                    reinterpret_cast<LPARAM>(&details));
    }
    return false;
}

bool CThinCopyWorker::CloseScopedTarget(HANDLE& file)
{
    const bool closed = HANDLES(CloseHandle(file)) != FALSE;
    const DWORD error = closed ? ERROR_SUCCESS : GetLastError();
    // A failing CloseHandle cannot safely be reused, closed twice or used as
    // authority to unlink a pathname. Leave any uncertain object untouched.
    file = NULL;
    return closed || ReportTargetFailure(error);
}

bool CThinCopyWorker::RefuseUnsafeTargetCleanup()
{
    return ReportTargetFailure(ERROR_FILE_INVALID);
}

bool CThinCopyWorker::DiscardTarget()
{
    if (cleanupUncertain) return false;
    if (!targetCreatedByBroker)
        return true;
    const DWORD error = session && request && targetKnown ? session->DiscardTarget(*request, target) : ERROR_PARTIAL_COPY;
    if (error != ERROR_SUCCESS)
    {
        return ReportTargetFailure(error);
    }
    targetCreatedByBroker = false;
    targetKnown = false;
    return true;
}

void CThinCopyWorker::ReleaseTargetPin()
{
    if (!targetCreatedByBroker || !targetKnown)
        return;
    const DWORD error = session && request ? session->ReleaseTarget(*request, target) : ERROR_BROKEN_PIPE;
    // Releasing the broker's reference does not revoke host duplicates.
    // A lost reply is resolved by closing the job, without retrying by name.
    if (error && session)
        session->Close();
    targetCreatedByBroker = false;
    targetKnown = false;
}
#endif

// A denied native transfer can be retried only when the source, destination,
// options, and any listing-derived identity fit a supported broker operation.
static bool TryTransferWithBroker(HWND progress, const COperation& op, COperations& script,
                              CQuadWord& totalDone, CProgressDlgData& dlgData, BOOL& success, DWORD& error,
                              HANDLE* input = nullptr, bool targetDenied = false, CreateOnlySourceReceipt* receipt = nullptr)
{
    if (receipt) *receipt = {};
    const bool directory = op.Opcode == ocMoveDir;
    const bool directoryCopy = op.Opcode == ocCreateDir;
    const bool moving = op.Opcode == ocMoveFile || directory;
    const bool eligibleMove = directory
        ? (op.Attr & FILE_ATTRIBUTE_DIRECTORY) && !(op.Attr & FILE_ATTRIBUTE_REPARSE_POINT) &&
              !script.CopyAttrs && !script.CopySecurity
        : Uac::IsEligibleMoveFile(op.Attr, script.CopyAttrs, script.CopySecurity);
    const bool encrypted = !moving && Uac::IsEncryptedCopyFile(op.Attr);
    if (!(op.OpFlags & OPFL_UAC_TRANSFER_ELIGIBLE) || script.OverwriteOlder || dlgData.ConflictDecisionInjected ||
        ((op.OpFlags & OPFL_AS_ENCRYPTED) != 0 && !encrypted) ||
        !op.SourceNameWValid || !op.TargetNameWValid ||
        (directoryCopy ? (!Uac::IsNativeCopyDirectory(op.Attr) || (op.OpFlags & OPFL_COPY_ADS) ||
                          ((op.Attr & FILE_ATTRIBUTE_READONLY) && !(script.ClearReadonlyMask & FILE_ATTRIBUTE_READONLY))) :
         moving ? !eligibleMove
                : (!Uac::IsEligibleFileCopy(op.Attr, script.CopyAttrs, script.IgnoreTransferAds, script.CopySecurity) ||
                   op.FileSize.Value > (encrypted ? Uac::maxBoundedCopyBytes : Uac::maxNativeCopyBytes))))
        return false;

    BOOL limited = FALSE;
    DWORD limit = 0;
    script.GetSpeedLimit(&limited, &limit);
    if (limited)
        return false;

    const Uac::PreparedLeaf* listedSource = nullptr;
    if (op.OpFlags & OPFL_UAC_TRANSFER_LISTED)
    {
        const auto* listed = ListedTransferSource(op, script);
        if (!listed || !listed->Request)
        {
            error = listed ? listed->Error : ERROR_FILE_INVALID;
            return false;
        }
        listedSource = listed->Request.get();
    }
    const auto* deferred = script.DeferredTransferTarget ? &*script.DeferredTransferTarget : nullptr;
    // The panel snapshot identifies the destination; it is not write consent.
    const auto* listedTarget = script.ListedTransferTarget ? &*script.ListedTransferTarget : nullptr;
    std::optional<Uac::ListedTransferTarget> treeTarget;
    if ((op.OpFlags & OPFL_UAC_TREE_ENTRY) && !(op.OpFlags & OPFL_UAC_TREE_ROOT))
    {
        // A newly created parent may itself be inaccessible to the host. Ask
        // only its existing scoped tree job for the exact parent identity.
        auto capture = [&](Uac::TransferJobSession& job) {
            Uac::ListedTransferTarget captured;
            bool matches = false;
            const DWORD status = job.CaptureTreeTarget(op.SourceNameW, op.TargetNameW, captured, matches);
            if (!matches) return false;
            if (status) error = status;
            else treeTarget = std::move(captured);
            return true;
        };
        bool matched = script.CopySource && script.CopySource->Session && capture(*script.CopySource->Session);
        if (!matched)
            for (auto& job : dlgData.TransferJobs)
                if ((matched = capture(job))) break;
        if (matched && !treeTarget) return false;
        if (treeTarget) listedTarget = &*treeTarget;
    }
    const bool plannedRoot = (op.OpFlags & OPFL_UAC_TREE_ROOT) && script.CopySource &&
                             script.CopySource->Session && script.CopySource->Session->NeedsTreeRoot();
    if (!deferred && !plannedRoot)
    {
        const std::wstring targetPath = WorkerOperationPathW(op.TargetName, op.TargetNameW.c_str());
        if (GetFileAttributesW(targetPath.c_str()) != INVALID_FILE_ATTRIBUTES)
        {
            if (listedSource)
                error = ERROR_ALREADY_EXISTS;
            return false;
        }
        const DWORD targetError = GetLastError();
        if (targetError != ERROR_FILE_NOT_FOUND && targetError != ERROR_ACCESS_DENIED)
            return false;
    }

    auto operation = Uac::FileTransferOperation(op.Attr, moving, script.CopyAttrs,
                                                 script.IgnoreTransferAds, script.CopySecurity);
    if (directoryCopy)
        operation = Uac::Operation::CopyDirectoryEntry;
    else if (directory)
        operation = Uac::Operation::MoveDirectory;
    Uac::PreparedTransfer request;
    const ULONGLONG expectedSize = directoryCopy ? 0 : op.FileSize.Value;
    if (!request.Prepare(op.SourceNameW, op.TargetNameW, expectedSize, operation, listedSource, deferred, listedTarget) ||
        (moving && !directory && !request.IsCrossVolumeMove() && !listedSource &&
         !Uac::IsNativePlainCopyFile(op.Attr)))
    {
        if (listedSource || deferred || listedTarget)
            error = ERROR_NOT_SUPPORTED;
        return false;
    }
    if ((encrypted || request.IsCrossVolumeMove()) && input && *input != INVALID_HANDLE_VALUE)
    {
        // Raw export and the sealed source guard need the ordinary copy
        // handle closed before the elevated operation starts.
        HANDLES(CloseHandle(*input));
        *input = INVALID_HANDLE_VALUE;
    }
    return ExecuteWorkerTransfer(progress, op, script, totalDone, dlgData, success, request, error, targetDenied, receipt);
}

// Capture the target for the native conflict decision before asking a broker
// to replace it; access approval is not itself an overwrite confirmation.
static bool PrepareWorkerOverwrite(const COperation& op, COperations& script,
                                   const CProgressDlgData& dlgData, Uac::PreparedTransfer& request)
{
    if ((op.Opcode != ocCopyFile && op.Opcode != ocMoveFile) || !(op.OpFlags & OPFL_UAC_TRANSFER_ELIGIBLE) ||
        script.OverwriteOlder || script.CopySecurity || script.CopyAttrs ||
        (script.IgnoreTransferAds && op.Opcode != ocCopyFile) ||
        (dlgData.ConflictDecisionInjected &&
         (dlgData.InjectedConflictType != cmctFileExists || !op.ScannedTargetRevision.attributes)) ||
        !op.SourceNameWValid || !op.TargetNameWValid ||
        (op.OpFlags & OPFL_AS_ENCRYPTED) || !Uac::IsNativePlainCopyFile(op.Attr))
        return false;
    BOOL limited = FALSE;
    DWORD limit = 0;
    script.GetSpeedLimit(&limited, &limit);
    const auto* listed = ListedTransferSource(op, script);
    if ((op.OpFlags & OPFL_UAC_TRANSFER_LISTED) && (!listed || !listed->Request))
        return false;
    return !limited && request.PrepareOverwrite(op.SourceNameW, op.TargetNameW, op.FileSize.Value,
                                                 listed ? listed->Request.get() : nullptr, op.Opcode == ocMoveFile,
                                                 script.IgnoreTransferAds != FALSE) &&
           (!dlgData.ConflictDecisionInjected ||
            Uac::SameFileRevision(op.ScannedTargetRevision, request.Approval().revision));
}

enum class SourceOverwriteResult { Unavailable, Failed, Finished, Skipped, Cancelled };

static SourceOverwriteResult ConfirmBrokerOverwriteAttributes(HWND progress, const COperation& op,
                                                              CProgressDlgData& data, DWORD attributes);

// This path handles one ordinary F5 item, with no scan-ahead or operation-wide
// decisions. The broker observes the exact target before the native choice.
struct SingleProbedOverwritePrompt
{
    HWND window;
    BOOL* cancel;
    HANDLE cancelEvent, workerNotSuspended;
    std::string sourceName, targetName;
    DWORD waitError = ERROR_SUCCESS;
    CProgressDlgData* treeData = nullptr;
    const COperation* treeOp = nullptr;
};

static Uac::ProbedOverwriteDecision PromptSingleProbedOverwrite(void* raw, const Uac::OverwriteProbeReply& reply)
{
    auto& context = *static_cast<SingleProbedOverwritePrompt*>(raw);
    using Decision = Uac::ProbedOverwriteDecision;
    if (*context.cancel) return Decision::Cancel;
    if (!IsWindow(context.window)) return Decision::Disconnected;
    const bool tree = context.treeData && context.treeOp;
    // Read-only replacements remain unavailable until their native behavior is verified.
    if (reply.target.attributes & FILE_ATTRIBUTE_READONLY)
        return Decision::Unavailable;
    if (!tree && (reply.target.attributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)))
        return Decision::Unavailable;
    if (tree && context.treeData->SkipAllOverwrite)
        return Decision::SkipAll;

    Decision decision = Decision::Yes;
    if (!tree || (!context.treeData->OverwriteAll && context.treeData->CnfrmFileOver))
    {
        CUacOverwriteProbePrompt prompt{};
        prompt.singleItem = tree ? FALSE : TRUE;
        prompt.sourceName = context.sourceName;
        prompt.targetName = context.targetName;
        char sourceInfo[101], targetInfo[101];
        GetOverwriteRevisionInfo(sourceInfo, _countof(sourceInfo), reply.source);
        GetOverwriteRevisionInfo(targetInfo, _countof(targetInfo), reply.target);
        prompt.sourceInfo = sourceInfo;
        prompt.targetInfo = targetInfo;
        SendMessage(context.window, WM_USER_DIALOG, WORKER_DIALOG_UAC_OVERWRITE_PROBE, reinterpret_cast<LPARAM>(&prompt));
        if (*context.cancel) return Decision::Cancel;
        if (!IsWindow(context.window)) return Decision::Disconnected;
        if (prompt.error) { context.waitError = prompt.error; return Decision::Failed; }
        if (prompt.result == IDB_ALL) decision = Decision::All;
        else if (prompt.result == IDB_SKIPALL) return Decision::SkipAll;
        else if (prompt.result == IDNO || prompt.result == IDB_SKIP) return Decision::Skip;
        else if (prompt.result != IDYES) return Decision::Cancel;
    }
    if (tree)
    {
        // Preserve the native extra confirmation for protected hidden/system targets.
        const auto attributes = ConfirmBrokerOverwriteAttributes(context.window, *context.treeOp,
                                                                  *context.treeData, reply.target.attributes);
        if (attributes == SourceOverwriteResult::Skipped) return Decision::Skip;
        if (attributes != SourceOverwriteResult::Finished) return Decision::Cancel;
    }
    HANDLE waits[2] = {context.cancelEvent, context.workerNotSuspended};
    const DWORD wait = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
    if (wait == WAIT_OBJECT_0 || *context.cancel) return Decision::Cancel;
    if (wait != WAIT_OBJECT_0 + 1)
    {
        context.waitError = wait == WAIT_FAILED ? GetLastError() : ERROR_INVALID_HANDLE;
        return Decision::Failed;
    }
    return IsWindow(context.window) ? decision : Decision::Disconnected;
}

static SourceOverwriteResult TrySingleProbedOverwrite(HWND progress, COperation& op, COperations& script,
                                                       CQuadWord& totalDone, CProgressDlgData& data,
                                                       const Uac::OverwriteApproval& prior, DWORD& error,
                                                       bool targetDenied, bool previousUserDecision, const CreateOnlySourceReceipt* receipt = nullptr)
{
    using Outcome = SourceOverwriteResult;
    const bool tree = (op.OpFlags & OPFL_UAC_TREE_ENTRY) && !(op.OpFlags & OPFL_UAC_TREE_ROOT);
    if (!targetDenied || previousUserDecision || prior.captured || script.CopyMoveConflictMode == CMCM_SCAN_AHEAD ||
        data.ConflictDecisionInjected || op.Opcode != ocCopyFile || !(op.OpFlags & OPFL_UAC_TRANSFER_ELIGIBLE) ||
        !op.SourceNameWValid || !op.TargetNameWValid || script.OverwriteOlder || script.CopySecurity || script.CopyAttrs ||
        (op.OpFlags & OPFL_AS_ENCRYPTED) || !Uac::IsNativePlainCopyFile(op.Attr) ||
        (tree && script.IgnoreTransferAds)) return Outcome::Unavailable;
    if (!tree && (!data.CnfrmFileOver || script.Count != 1 || data.OverwriteAll || data.SkipAllOverwrite ||
                  data.OverwriteHiddenAll || data.SkipAllSystemOrHidden ||
                  (op.Attr & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)))) return Outcome::Unavailable;
    if (tree && data.SkipAllOverwrite) return Outcome::Skipped;
    HANDLE waits[2] = {data.CancelWorkerEvent, data.WorkerNotSuspended};
    const DWORD waitResult = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
    if (waitResult == WAIT_OBJECT_0 || *data.CancelWorker) { error = ERROR_CANCELLED; return Outcome::Cancelled; }
    if (waitResult != WAIT_OBJECT_0 + 1) { error = waitResult == WAIT_FAILED ? GetLastError() : ERROR_INVALID_HANDLE; return Outcome::Failed; }
    if (script.CopySource && script.CopySource->ElevationDeclined) return Outcome::Unavailable;
    BOOL limited = FALSE; DWORD limit = 0; script.GetSpeedLimit(&limited, &limit);
    if (limited) return Outcome::Unavailable;
    const auto* listed = ListedTransferSource(op, script);
    if ((op.OpFlags & OPFL_UAC_TRANSFER_LISTED) && (!listed || !listed->Request)) return Outcome::Unavailable;
    try
    {
        // An existing tree job must identify this exact target parent; it is
        // never replaced by a newly approved, broader overwrite session.
        Uac::ListedTransferTarget treeTarget;
        Uac::TransferJobSession* treeJob = nullptr;
        if (tree)
        {
            auto capture = [&](Uac::TransferJobSession& job) {
                bool matches = false;
                const DWORD status = job.CaptureTreeTarget(op.SourceNameW, op.TargetNameW, treeTarget, matches);
                if (!matches) return false;
                if (status) error = status;
                else treeJob = &job;
                return true;
            };
            bool matched = script.CopySource && script.CopySource->Session && capture(*script.CopySource->Session);
            if (!matched)
                for (auto& job : data.TransferJobs)
                    if ((matched = capture(job))) break;
            if (!treeJob)
            {
                if (matched) return Outcome::Failed;
                return Outcome::Unavailable;
            }
        }
        Uac::PreparedTransfer request;
        if (!request.PrepareOverwriteProbe(op.SourceNameW, op.TargetNameW, op.FileSize.Value,
                                           listed ? listed->Request.get() : nullptr, script.IgnoreTransferAds != FALSE,
                                           tree ? &treeTarget : nullptr))
        {
            if (receipt) { error = ERROR_FILE_INVALID; return Outcome::Failed; }
            return Outcome::Unavailable;
        }
        if (receipt && !request.MatchesSourceIdentity(receipt->source, receipt->parent))
        {
            error = ERROR_FILE_INVALID;
            return Outcome::Failed;
        }
        auto& jobs = data.TransferJobs;
        auto existing = std::find_if(jobs.begin(), jobs.end(), [&](const auto& job) { return request.IsInJob(job); });
        auto* planned = script.CopySource && script.CopySource->Session ? script.CopySource->Session.get() : nullptr;
        if (receipt)
        {
            auto* current = planned ? planned : existing != jobs.end() ? &*existing : nullptr;
            if (!current || current != receipt->session || !receipt->opening ||
                current->OpeningGeneration() != receipt->opening || !request.IsInJob(*current))
            {
                error = ERROR_FILE_INVALID;
                return Outcome::Failed;
            }
        }
        if (planned && (!planned->IsOpen() || !request.IsInJob(*planned)))
        {
            if (tree) { error = ERROR_BROKEN_PIPE; return Outcome::Failed; }
            return Outcome::Unavailable;
        }
        if (tree && (planned ? planned : existing != jobs.end() ? &*existing : nullptr) != treeJob)
        {
            error = ERROR_FILE_INVALID;
            return Outcome::Failed;
        }
        const auto sourceDisplay = SalPathRemoveExtendedPrefixW(op.SourceNameW.c_str());
        const auto targetDisplay = SalPathRemoveExtendedPrefixW(op.TargetNameW.c_str());
        const auto sourceText = SalWideToMultiBytePath(sourceDisplay.c_str(), CP_UTF8);
        const auto targetText = SalWideToMultiBytePath(targetDisplay.c_str(), CP_UTF8);
        if (!planned && existing == jobs.end())
        {
            if (tree) { error = ERROR_BROKEN_PIPE; return Outcome::Failed; }
            Uac::TransferPrompt consent{request, sourceText.c_str(), targetText.c_str(), true};
            SendMessage(progress, WM_USER_DIALOG, WORKER_DIALOG_UAC_TRANSFER, reinterpret_cast<LPARAM>(&consent));
            if (*data.CancelWorker)
            { error = ERROR_CANCELLED; return Outcome::Cancelled; }
            const DWORD consentWait = data.CancelWorkerEvent ? WaitForSingleObject(data.CancelWorkerEvent, 0) : WAIT_FAILED;
            const DWORD consentWaitError = !data.CancelWorkerEvent ? ERROR_INVALID_HANDLE :
                consentWait == WAIT_FAILED ? GetLastError() : ERROR_INVALID_HANDLE;
            if (consentWait == WAIT_OBJECT_0) { error = ERROR_CANCELLED; return Outcome::Cancelled; }
            if (consentWait != WAIT_TIMEOUT)
            { error = consentWaitError ? consentWaitError : ERROR_INVALID_HANDLE; return Outcome::Failed; }
            if (consent.promptError != ERROR_SUCCESS) { error = consent.promptError; return Outcome::Failed; }
            if (!consent.approved) { error = ERROR_CANCELLED; return Outcome::Cancelled; }
            existing = jobs.emplace(jobs.end());
        }
        auto* job = planned ? planned : &*existing;
        SingleProbedOverwritePrompt prompt{progress, data.CancelWorker, data.CancelWorkerEvent, data.WorkerNotSuspended,
                                          op.SourceName ? op.SourceName : "", op.TargetName ? op.TargetName : ""};
        if (tree) { prompt.treeData = &data; prompt.treeOp = &op; }
        struct Progress
        {
            HWND dialog; COperations& script; CProgressDlgData& data; const COperation& op;
            CQuadWord completed, transferred; bool shown = false;
        } state{progress, script, data, op, totalDone, CQuadWord(0, 0)};
        script.GetTFS(&state.transferred);
        const auto update = [](void* raw, ULONGLONG bytes, ULONGLONG total)
        {
            auto& value = *static_cast<Progress*>(raw);
            CQuadWord current = CQuadWord().SetUI64((std::min)(bytes, value.op.Size.Value));
            int item = CaclProg(current, value.op.Size);
            if (total)
            {
                const double fraction = static_cast<double>(bytes) / static_cast<double>(total);
                item = static_cast<int>(1000 * fraction);
                current.SetUI64(static_cast<ULONGLONG>(value.op.Size.Value * fraction));
            }
            else value.script.SetTFSandProgressSize(value.transferred + current, value.completed + current);
            const int summary = (std::min)(999, CaclProg(value.completed + current, value.script.TotalSize));
            SetProgressWithoutSuspend(value.dialog, (std::min)(999, item), summary, value.data);
            value.shown = true;
        };
        const auto outcome = request.ExecuteProbedOverwrite(progress, *job, PromptSingleProbedOverwrite, &prompt,
            data.CancelWorkerEvent, update, &state, NotifyNativeBrokerActivity);
        if (state.shown)
        {
            script.SetTFSandProgressSize(state.transferred, totalDone);
            if (outcome.transfer.error || outcome.transfer.unknown)
                SetProgressWithoutSuspend(progress, 0, CaclProg(totalDone, script.TotalSize), data);
        }
        if (!planned && existing != jobs.end() && !existing->IsOpen()) jobs.erase(existing);
        if (outcome.transfer.unknown)
        {
            SendMessage(progress, WM_USER_DIALOG, WORKER_DIALOG_UAC_DISK_RECOVERY_UNKNOWN, FALSE);
            return Outcome::Cancelled;
        }
        if (outcome.decision == Uac::ProbedOverwriteDecision::Unavailable && !outcome.transfer.error)
            return Outcome::Unavailable;
        if (outcome.decision == Uac::ProbedOverwriteDecision::Skip && !outcome.transfer.error)
        {
            if (tree && outcome.requestSkipAll) data.SkipAllOverwrite = TRUE;
            return Outcome::Skipped;
        }
        if (outcome.transfer.error)
        {
            error = prompt.waitError ? prompt.waitError : outcome.transfer.error;
            return error == ERROR_CANCELLED ? Outcome::Cancelled : Outcome::Failed;
        }
        if (outcome.decision != Uac::ProbedOverwriteDecision::Yes) return Outcome::Cancelled;
        if (tree && outcome.requestApplyAll) data.OverwriteAll = TRUE;
        totalDone += op.Size;
        const CQuadWord mainWork = max(op.FileSize, COPY_MIN_FILE_SIZE);
        const CQuadWord namedBytes = (op.OpFlags & OPFL_COPY_ADS) != 0 && op.Size > mainWork ? op.Size - mainWork : CQuadWord(0, 0);
        script.AddBytesToTFSandSetProgressSize(op.FileSize + namedBytes, totalDone);
        SetProgress(progress, 0, CaclProg(totalDone, script.TotalSize), data);
        return Outcome::Finished;
    }
    catch (const std::bad_alloc&) { error = ERROR_NOT_ENOUGH_MEMORY; return Outcome::Failed; }
}

// Use the existing Hidden/System conflict dialog for both ordinary targets and
// identity-bound broker replacements. No elevated operation skips this choice.
static SourceOverwriteResult ConfirmBrokerOverwriteAttributes(HWND progress, const COperation& op,
                                                              CProgressDlgData& data, DWORD attributes)
{
    using Outcome = SourceOverwriteResult;
    if (!(attributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) ||
        data.OverwriteHiddenAll || !data.CnfrmSHFileOver)
        return Outcome::Finished;
    WaitForSingleObject(data.WorkerNotSuspended, INFINITE);
    if (*data.CancelWorker)
        return Outcome::Cancelled;
    if (data.SkipAllSystemOrHidden)
        return Outcome::Skipped;
    int answer = IDCANCEL;
    char* details[] = {reinterpret_cast<char*>(&answer), LoadStr(IDS_CONFIRMFILEOVERWRITING),
                      op.TargetName, LoadStr(IDS_WANTOVERWRITESHFILE)};
    SendMessage(progress, WM_USER_DIALOG, 2, reinterpret_cast<LPARAM>(details));
    if (answer == IDB_ALL)
        data.OverwriteHiddenAll = TRUE;
    if (answer == IDYES || answer == IDB_ALL)
        return Outcome::Finished;
    if (answer == IDB_SKIPALL)
        data.SkipAllSystemOrHidden = TRUE;
    return answer == IDB_SKIP || answer == IDB_SKIPALL ? Outcome::Skipped : Outcome::Cancelled;
}

// A denied source still uses the native overwrite and attribute decisions;
// only an identity-bound approved replacement is passed to the helper.
static SourceOverwriteResult TryOverwriteDeniedSource(HWND progress, COperation& op, COperations& script,
                                                      CQuadWord& totalDone, CProgressDlgData& dlgData,
                                                      Uac::OverwriteApproval& approval, DWORD& error, bool targetDenied = false,
                                                      bool previousUserDecision = false)
{
    using Outcome = SourceOverwriteResult;
    if (dlgData.SkipAllFileOpenOut)
        return Outcome::Unavailable;
    if (dlgData.ConflictDecisionInjected && op.ScannedTargetRevision.attributes &&
        !ValidateInjectedTargetIdentity(&op, dlgData))
    {
        dlgData.ConflictTargetChanged = TRUE;
        return Outcome::Finished; // The coordinator requeues this item without advancing progress.
    }

    Uac::PreparedTransfer overwrite;
    if (!PrepareWorkerOverwrite(op, script, dlgData, overwrite))
        return TrySingleProbedOverwrite(progress, op, script, totalDone, dlgData, approval, error, targetDenied, previousUserDecision);
    if (!dlgData.ConflictDecisionInjected && dlgData.SkipAllOverwrite)
        return Outcome::Skipped;

    const bool targetChanged = approval.captured && !overwrite.MatchesApproval(approval);
    if (targetChanged || (!approval.captured && !dlgData.OverwriteAll && dlgData.CnfrmFileOver))
    {
        const auto targetPath = WorkerOperationPathW(op.TargetName, op.TargetNameW.c_str());
        HANDLE target = HANDLES_Q(CreateFileW(targetPath.c_str(), FILE_READ_ATTRIBUTES,
                                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                              OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
        char targetInfo[101];
        if (target == INVALID_HANDLE_VALUE)
        {
            if (GetLastError() != ERROR_ACCESS_DENIED)
                return Outcome::Unavailable;
            GetOverwriteRevisionInfo(targetInfo, _countof(targetInfo), overwrite.Approval().revision);
        }
        else
        {
            const bool sameTarget = overwrite.MatchesOverwriteTarget(target);
            if (!sameTarget)
            {
                HANDLES(CloseHandle(target));
                return Outcome::Unavailable;
            }
            GetFileOverwriteInfo(targetInfo, _countof(targetInfo), target, op.TargetName, nullptr, nullptr);
            HANDLES(CloseHandle(target));
        }

        const auto sourcePath = WorkerOperationPathW(op.SourceName, op.SourceNameW.c_str());
        HANDLE source = HANDLES_Q(CreateFileW(sourcePath.c_str(), FILE_READ_ATTRIBUTES,
                                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                              OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
        char sourceInfo[101];
        GetFileOverwriteInfo(sourceInfo, _countof(sourceInfo), source, op.SourceName, nullptr, nullptr);
        if (source != INVALID_HANDLE_VALUE)
            HANDLES(CloseHandle(source));

        int answer = IDCANCEL;
        char* details[] = {reinterpret_cast<char*>(&answer), op.TargetName, targetInfo, op.SourceName, sourceInfo};
        SendMessage(progress, WM_USER_DIALOG, 1, reinterpret_cast<LPARAM>(details));
        if (answer == IDB_SKIPALL)
            dlgData.SkipAllOverwrite = TRUE;
        if (answer == IDB_SKIPALL || answer == IDB_SKIP)
            return Outcome::Skipped;
        if (answer != IDYES && answer != IDB_ALL)
            return Outcome::Cancelled;
        if (answer == IDB_ALL)
            dlgData.OverwriteAll = TRUE;
    }

    if (!approval.captured || targetChanged)
    {
        const auto attributes = ConfirmBrokerOverwriteAttributes(progress, op, dlgData, overwrite.Approval().revision.attributes);
        if (attributes != Outcome::Finished)
            return attributes;
    }
    approval = overwrite.Approval();
    BOOL success = FALSE;
    if (!ExecuteWorkerTransfer(progress, op, script, totalDone, dlgData, success, overwrite, error, targetDenied))
        return Outcome::Failed;
    return success ? Outcome::Finished : Outcome::Cancelled;
}

struct MoveCopyReceipt
{
    Uac::MoveFileIdentity source{}, target{};
    bool sourceCaptured = false;
    bool captured = false;
};

// Scan Ahead retries this operation after a conflict changes. Release the
// source first, including a handle delegated by the elevated helper.
static BOOL ReturnCopyConflictChanged(HANDLE& input, CProgressDlgData& dialog)
{
    if (input && input != INVALID_HANDLE_VALUE)
        HANDLES(CloseHandle(input));
    input = NULL;
    dialog.ConflictTargetChanged = TRUE;
    return TRUE;
}

static BOOL CopyCancelRequested(void* context)
{
    CProgressDlgData* dialog = static_cast<CProgressDlgData*>(context);
    return dialog != NULL && dialog->CancelWorker != NULL && *dialog->CancelWorker;
}

static void JournalFileItem(const char* kind, COperation* operation, BOOL error)
{
    if (operation == NULL || operation->SourceName == NULL || operation->SourceName[0] == 0)
        return;
    const char* target = operation->TargetName != NULL ? operation->TargetName : "";
    const char* state = OperationJournalCurrent(operation->SourceName, target);
    if (state != NULL && strcmp(state, "pending") != 0)
        return;
    OperationJournalRecord(kind, operation->SourceName, target, error ? "failed" : "committed");
}

struct MoveTreeTargetCloser
{
    void operator()(HANDLE handle) const { HANDLES(CloseHandle(handle)); }
};
using MoveTreeTarget = std::unique_ptr<void, MoveTreeTargetCloser>;

struct MoveTreeSourceRevision
{
    Uac::MoveFileIdentity Identity{};
    LONGLONG LastWrite = 0, Changed = 0;
    ULONGLONG Size = 0;
};

static bool CaptureMoveTreeSource(HANDLE file, MoveTreeSourceRevision& revision)
{
    FILE_BASIC_INFO times{};
    LARGE_INTEGER size{};
    if (!Uac::CaptureMoveFileIdentity(file, revision.Identity) ||
        !GetFileInformationByHandleEx(file, FileBasicInfo, &times, sizeof(times)) ||
        !GetFileSizeEx(file, &size))
        return false;
    revision.LastWrite = times.LastWriteTime.QuadPart;
    revision.Changed = times.ChangeTime.QuadPart;
    revision.Size = static_cast<ULONGLONG>(size.QuadPart);
    return true;
}

static bool SameMoveTreeSource(HANDLE file, const MoveTreeSourceRevision& revision)
{
    MoveTreeSourceRevision current;
    return CaptureMoveTreeSource(file, current) &&
           current.Identity.serial == revision.Identity.serial &&
           !std::memcmp(current.Identity.id, revision.Identity.id, sizeof(revision.Identity.id)) &&
           current.LastWrite == revision.LastWrite && current.Changed == revision.Changed &&
           current.Size == revision.Size;
}

struct MoveTreeCopy
{
    std::optional<MoveTreeSourceRevision> Source;
    MoveTreeTarget Target;
};

// Retire only the exact ordinary source under the host's token. Request
// attribute write access only for ReadOnly objects and recheck the new handle.
static DWORD RetireTreeMoveSource(const std::wstring& path, const Uac::MoveFileIdentity& identity, bool directory,
                                 const MoveTreeSourceRevision* revision = nullptr)
{
    const auto open = [&](DWORD extraAccess) {
        return HANDLES_Q(CreateFileW(path.c_str(), DELETE | FILE_READ_ATTRIBUTES | extraAccess |
                                    (revision ? GENERIC_READ : 0), 0, NULL, OPEN_EXISTING,
                                    FILE_FLAG_OPEN_REPARSE_POINT | (directory ? FILE_FLAG_BACKUP_SEMANTICS : 0), NULL));
    };
    HANDLE file = open(0);
    if (file == INVALID_HANDLE_VALUE)
        return GetLastError();
    FILE_BASIC_INFO attributes{};
    DWORD error = ERROR_SUCCESS;
    if (!GetFileInformationByHandleEx(file, FileBasicInfo, &attributes, sizeof(attributes)))
        error = GetLastError();
    if (!error && (attributes.FileAttributes & FILE_ATTRIBUTE_READONLY))
    {
        HANDLES(CloseHandle(file));
        file = open(FILE_WRITE_ATTRIBUTES);
        if (file == INVALID_HANDLE_VALUE)
            return GetLastError();
    }
    if (!error)
        error = revision && !SameMoveTreeSource(file, *revision) ? ERROR_FILE_INVALID :
            Uac::DeleteLocalMoveTreeSource(file, identity, directory);
    HANDLES(CloseHandle(file));
    return error;
}

static BOOL CrossVolumeDestinationMatches(COperation* operation)
{
    if (operation == NULL || operation->SourceName == NULL || operation->TargetName == NULL)
        return FALSE;
    const std::wstring source = WorkerOperationPathW(
        operation->SourceName, operation->SourceNameWValid ? operation->SourceNameW.c_str() : NULL);
    const std::wstring target = WorkerOperationPathW(
        operation->TargetName, operation->TargetNameWValid ? operation->TargetNameW.c_str() : NULL);
    WIN32_FILE_ATTRIBUTE_DATA sourceInfo;
    WIN32_FILE_ATTRIBUTE_DATA targetInfo;
    if (source.empty() || target.empty() ||
        !GetFileAttributesExW(source.c_str(), GetFileExInfoStandard, &sourceInfo) ||
        !GetFileAttributesExW(target.c_str(), GetFileExInfoStandard, &targetInfo))
        return FALSE;
    if ((sourceInfo.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 ||
        (targetInfo.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
        return FALSE;
    ULARGE_INTEGER sourceSize;
    ULARGE_INTEGER targetSize;
    sourceSize.LowPart = sourceInfo.nFileSizeLow;
    sourceSize.HighPart = sourceInfo.nFileSizeHigh;
    targetSize.LowPart = targetInfo.nFileSizeLow;
    targetSize.HighPart = targetInfo.nFileSizeHigh;
    return sourceSize.QuadPart == targetSize.QuadPart &&
           sourceSize.QuadPart == operation->FileSize.Value;
}

BOOL DoCopyFile(COperation* op, HWND hProgressDlg, void* buffer,
                COperations* script, CQuadWord& totalDone,
                DWORD clearReadonlyMask, BOOL* skip, BOOL lantasticCheck,
                int& mustDeleteFileBeforeOverwrite, int& allocWholeFileOnStart,
                CProgressDlgData& dlgData, BOOL copyADS, BOOL copyAsEncrypted,
                BOOL isMove, CAsyncCopyParams*& asyncPar, MoveCopyReceipt* moveReceipt = nullptr,
                MoveTreeCopy* moveTreeCopy = nullptr)
{
    if (script->CopyAttrs && copyAsEncrypted)
        TRACE_E("DoCopyFile(): unexpected parameter value: copyAsEncrypted is TRUE when script->CopyAttrs is TRUE!");

    // if the path ends with a space/dot, it is invalid and we must not copy it,
    // CreateFile would trim the spaces/dots and copy a different file or under a different name
    BOOL invalidSrcName = FileNameIsInvalid(op->SourceName, TRUE);
    BOOL invalidTgtName = FileNameIsInvalid(op->TargetName, TRUE);

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    HANDLE in = INVALID_HANDLE_VALUE;
    CThinCopyWorker thin(*op, *script, dlgData, hProgressDlg, &in);
    thin.Configure(isMove != FALSE, copyADS != FALSE, copyAsEncrypted != FALSE);
#if defined(SAM_UAC_THIN_PLANNED_PROTOTYPE) || defined(SAM_UAC_NATIVE_TREE_COPY)
    if (thin.active ? !thin.ClaimPlan() : !thin.PlanAvailableForOriginal())
    {
        return FALSE;
    }
#endif
    ThinCopyTestSignal(L"SAM_UAC_TEST_ENTER_EVENT");
#ifdef SAM_UAC_NATIVE_TREE_COPY
    const bool originalTransfer = !thin.active &&
        (!script->CopySource || !script->CopySource->Session || !(op->OpFlags & OPFL_UAC_TREE_ENTRY));
#else
    const bool originalTransfer = !thin.active;
#endif
#else
    const bool originalTransfer = true;
#endif
    Uac::OverwriteApproval approvedOverwrite{};
    CreateOnlySourceReceipt createOnlyReceipt{};
    bool previousNativeOverwriteConfirmed = false;
    // The source may already be known only through a protected panel, or the
    // destination may still need privileged creation. Either case must enter
    // the scoped transfer path before the ordinary worker opens those names.
    const bool deferred = script->DeferredTransferTarget.has_value();
    if (originalTransfer && (deferred || (op->OpFlags & OPFL_UAC_TRANSFER_SOURCE) != 0))
    {
        BOOL& skipAll = deferred ? dlgData.SkipAllFileOpenOut : dlgData.SkipAllFileOpenIn;
        int answer;
        do
        {
            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE);
            if (*dlgData.CancelWorker)
                return FALSE;
            if (skipAll)
                break;
            const bool listedSource = (op->OpFlags & OPFL_UAC_TRANSFER_LISTED) != 0;
            const auto* preparedSource = ListedTransferSource(*op, *script);
            // Preserve a recorded preparation failure; otherwise listed or
            // deferred paths start with an internal 50 fallback that the
            // subsequent broker attempt can replace with its actual error.
            DWORD error = listedSource && preparedSource && preparedSource->Error ? preparedSource->Error :
                          (listedSource || deferred ? ERROR_NOT_SUPPORTED : ERROR_ACCESS_DENIED);
            if (!invalidSrcName && !invalidTgtName)
            {
                const auto outcome = !deferred && !copyAsEncrypted
                    ? TryOverwriteDeniedSource(hProgressDlg, *op, *script, totalDone, dlgData, approvedOverwrite, error)
                    : SourceOverwriteResult::Unavailable;
                if (outcome == SourceOverwriteResult::Finished || outcome == SourceOverwriteResult::Cancelled)
                {
                    if (outcome == SourceOverwriteResult::Finished && isMove && skip)
                        *skip = TRUE; // Includes a requeued conflict; never retire the source here.
                    return outcome == SourceOverwriteResult::Finished;
                }
                if (outcome == SourceOverwriteResult::Skipped)
                    break;
                BOOL success = FALSE;
                if (outcome == SourceOverwriteResult::Unavailable &&
                    TryTransferWithBroker(hProgressDlg, *op, *script, totalDone, dlgData, success, error, nullptr, deferred))
                {
                    if (success && isMove && skip)
                        *skip = TRUE; // The broker already removed the source.
                    return success;
                }
            }
            answer = IDCANCEL;
            char* data[] = {reinterpret_cast<char*>(&answer), LoadStr(isMove ? IDS_ERRORMOVE : IDS_ERRORCOPY),
                            deferred || error == ERROR_ALREADY_EXISTS ? op->TargetName : op->SourceName, GetErrorText(error)};
            SendMessage(hProgressDlg, WM_USER_DIALOG, 0, reinterpret_cast<LPARAM>(data));
            if (answer == IDCANCEL)
                return FALSE;
            if (answer == IDB_SKIPALL)
                skipAll = TRUE;
        } while (answer == IDRETRY);

        CQuadWord transferred;
        script->GetTFSandResetTrSpeedIfNeeded(&transferred);
        totalDone += op->Size;
        SetTFSandPSforSkippedFile(op, transferred, script, totalDone);
        SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
        if (skip != NULL)
            *skip = TRUE;
        return TRUE;
    }

    // optimization: skipping all "older and identical" files is about 4x faster,
    // slowing down when the file is newer is 5%, so it should be well worth it
    // (it is safe to assume the user enables "Overwrite Older" when the skips occur)
    BOOL tgtNameCaseCorrected = FALSE; // TRUE = the letter case in the target name was already adjusted to match the existing target file (so overwriting does not change it)
    WIN32_FIND_DATA dataIn, dataOut;
    if ((op->OpFlags & OPFL_OVERWROLDERALRTESTED) == 0 &&
        !invalidSrcName && !invalidTgtName && script->OverwriteOlder)
    {
        HANDLE find;
        find = HANDLES_Q(FindFirstFile(op->TargetName, &dataOut));
        if (find != INVALID_HANDLE_VALUE)
        {
            HANDLES(FindClose(find));

            CorrectCaseOfTgtName(op->TargetName, TRUE, &dataOut);
            tgtNameCaseCorrected = TRUE;

            const char* tgtName = SalPathFindFileName(op->TargetName);
            if (StrICmp(tgtName, dataOut.cFileName) == 0 &&                 // ensure it is not just a DOS-name match (that would change the DOS-name instead of overwriting)
                (dataOut.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) // ensure it is not a directory (overwrite-older cannot help there)
            {
                find = HANDLES_Q(FindFirstFile(op->SourceName, &dataIn));
                if (find != INVALID_HANDLE_VALUE)
                {
                    HANDLES(FindClose(find));

                    // truncate times to seconds (different file systems store timestamps with different precision, leading to "differences" even between "identical" times)
                    *(unsigned __int64*)&dataIn.ftLastWriteTime = *(unsigned __int64*)&dataIn.ftLastWriteTime - (*(unsigned __int64*)&dataIn.ftLastWriteTime % 10000000);
                    *(unsigned __int64*)&dataOut.ftLastWriteTime = *(unsigned __int64*)&dataOut.ftLastWriteTime - (*(unsigned __int64*)&dataOut.ftLastWriteTime % 10000000);

                    if ((dataIn.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0 &&             // verify the source is still a file
                        CompareFileTime(&dataIn.ftLastWriteTime, &dataOut.ftLastWriteTime) <= 0) // source file is not newer than the target file - skip the copy operation
                    {
                        CQuadWord fileSize(op->FileSize);
                        if (fileSize < COPY_MIN_FILE_SIZE)
                        {
                            if (op->Size > COPY_MIN_FILE_SIZE)             // should always be at least COPY_MIN_FILE_SIZE, but play it safe...
                                fileSize += op->Size - COPY_MIN_FILE_SIZE; // add the size of ADS streams
                        }
                        else
                            fileSize = op->Size;
                        totalDone += op->Size;
                        script->AddBytesToTFSandSetProgressSize(fileSize, totalDone);

                        SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                        if (skip != NULL)
                            *skip = TRUE;
                        return TRUE;
                    }
                }
            }
        }
    }

    // decide which algorithm to use for copying: the ancient synchronous one or
    // the asynchronous one inspired by the Windows 7 CopyFileEx version:
    // - under Vista it misbehaved badly; forget Vista, it is almost dead anyway, and
    //   when using the old algorithm against Win7 over the network I saw no speed difference
    //   for uploads, and downloads were only 15% slower (acceptable)
    // - the asynchronous algorithm makes sense only over the network + when source/target is fast or network-based
    // - with the old algorithm, copying on Win7 over the network is easily 2x-3x slower for downloads,
    //   almost 2x slower for uploads, and about 30% slower for network-to-network copies
    BOOL useAsyncAlg = Windows7AndLater && Configuration.UseAsyncCopyAlg &&
                       op->FileSize.Value > 0 && // empty files are copied synchronously (no data)
                       ((op->OpFlags & OPFL_SRCPATH_IS_NET) && ((op->OpFlags & OPFL_TGTPATH_IS_NET) ||
                                                                (op->OpFlags & OPFL_TGTPATH_IS_FAST)) ||
                        (op->OpFlags & OPFL_TGTPATH_IS_NET) && (op->OpFlags & OPFL_SRCPATH_IS_FAST));
#ifdef SAM_UAC_THIN_COPY_TEST
    wchar_t testMode[16]{};
    const DWORD testModeLength = GetEnvironmentVariableW(L"SAM_UAC_TEST_COPY_MODE", testMode, _countof(testMode));
    if (testModeLength && testModeLength < _countof(testMode))
    {
        if (_wcsicmp(testMode, L"sync") == 0)
            useAsyncAlg = FALSE;
        else if (_wcsicmp(testMode, L"async") == 0 && op->FileSize.Value > 0)
            useAsyncAlg = TRUE;
    }
#endif

    if (asyncPar == NULL)
        asyncPar = new CAsyncCopyParams;

    asyncPar->Init(useAsyncAlg);
    script->EnableProgressBufferLimit(useAsyncAlg);
    struct CDisableProgressBufferLimit // ensure Script->EnableProgressBufferLimit(FALSE) is called on every exit from this function
    {
        COperations* Script;
        CDisableProgressBufferLimit(COperations* script) { Script = script; }
        ~CDisableProgressBufferLimit() { Script->EnableProgressBufferLimit(FALSE); }
    } DisableProgressBufferLimit(script);

    CQuadWord operationDone;
    CQuadWord lastTransferredFileSize;
    script->GetTFSandResetTrSpeedIfNeeded(&lastTransferredFileSize);

COPY_AGAIN:
        if (moveReceipt)
            *moveReceipt = {};
    if (moveTreeCopy)
        *moveTreeCopy = {};

    operationDone = CQuadWord(0, 0);
#if !defined(SAM_UAC_THIN_COPY_TEST) && !defined(SAM_UAC_NATIVE_TREE_COPY)
    HANDLE in;
#else
    in = INVALID_HANDLE_VALUE;
#endif

    if (skip != NULL)
        *skip = FALSE;

    int bufferSize;
    if (useAsyncAlg)
    {
        if (op->FileSize.Value <= 512 * 1024)
            bufferSize = ASYNC_COPY_BUF_SIZE_512KB;
        else if (op->FileSize.Value <= 2 * 1024 * 1024)
            bufferSize = ASYNC_COPY_BUF_SIZE_2MB;
        else if (op->FileSize.Value <= 8 * 1024 * 1024)
            bufferSize = ASYNC_COPY_BUF_SIZE_8MB;
        else
            bufferSize = ASYNC_COPY_BUF_SIZE;
    }
    else
        bufferSize = script->RemovableSrcDisk || script->RemovableTgtDisk ? REMOVABLE_DISK_COPY_BUFFER : OPERATION_BUFFER;

    int limitBufferSize = bufferSize;
    script->SetTFSandProgressSize(lastTransferredFileSize, totalDone, &limitBufferSize, bufferSize);

    while (1)
    {
        if (!invalidSrcName && !asyncPar->Failed())
        {
            in = THIN_OPEN_SOURCE(&thin, HANDLES_Q(CreateFileW(WorkerOperationPathW(op->SourceName, op->SourceNameWValid ? op->SourceNameW.c_str() : NULL).c_str(),
                                          GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                          OPEN_EXISTING, asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN, NULL)), asyncPar->UseAsyncAlg != FALSE);
        }
        else
        {
            in = INVALID_HANDLE_VALUE;
        }
        if (in != INVALID_HANDLE_VALUE)
        {
            if (moveTreeCopy)
            {
                MoveTreeSourceRevision revision;
                if (CaptureMoveTreeSource(in, revision) && revision.Size == op->FileSize.Value)
                    moveTreeCopy->Source = revision;
                else
                    moveTreeCopy->Source.reset();
            }
            CQuadWord fileSize = op->FileSize;

            HANDLE out;
            DWORD transferError;
            BOOL lossEncryptionAttr = FALSE;
            BOOL skipAllocWholeFileOnStart = FALSE;
            while (1)
            {
            OPEN_TGT_FILE:

                transferError = ERROR_SUCCESS;

                BOOL encryptionNotSupported = FALSE;
                DWORD fileAttrs = asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN |
                                  (!lossEncryptionAttr && copyAsEncrypted ? FILE_ATTRIBUTE_ENCRYPTED : 0) |
                                  (script->CopyAttrs ? (op->Attr & (FILE_ATTRIBUTE_COMPRESSED | (lossEncryptionAttr ? 0 : FILE_ATTRIBUTE_ENCRYPTED))) : 0);
                if (!invalidTgtName)
                {
                    // GENERIC_READ for 'out' slows asynchronous copying from disk to network (measured 95 MB/s instead of 111 MB/s on Win7 x64 GLAN)
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                    // The denial must precede either real CREATE_NEW path: a
                    // locally-created file or handle must never be discarded.
                    if (thin.active && ThinCopyTestDenyOpen(&thin, true))
                        out = ThinCopyTestDeniedHandle();
                    else
#endif
                    if (op->TargetNameWValid)
                    {
                        // Both branches register out once in HANDLES_ADD_EX below.
                        out = NOHANDLES(CreateFileW(op->TargetNameW.c_str(), GENERIC_WRITE | (script->CopyAttrs ? GENERIC_READ : 0), 0, NULL, CREATE_NEW, fileAttrs, NULL));
                        if (script->CopyAttrs && out == INVALID_HANDLE_VALUE)
                            out = NOHANDLES(CreateFileW(op->TargetNameW.c_str(), GENERIC_WRITE, 0, NULL, CREATE_NEW, fileAttrs, NULL));
                    }
                    else
                    {
                        out = SalCreateFileEx(op->TargetName, GENERIC_WRITE | (script->CopyAttrs ? GENERIC_READ : 0), 0, fileAttrs, &encryptionNotSupported);
                        if (!encryptionNotSupported && script->CopyAttrs && out == INVALID_HANDLE_VALUE) // in case read access to the directory is not allowed (we added it only for setting the Compressed attribute), try creating a write-only file
                            out = SalCreateFileEx(op->TargetName, GENERIC_WRITE, 0, fileAttrs, &encryptionNotSupported);
                    }

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                    if (thin.active)
                    {
                        out = THIN_OPEN_TARGET_CREATE(&thin, out, asyncPar->UseAsyncAlg != FALSE);
                        if (thin.terminal)
                        {
                            if (in != INVALID_HANDLE_VALUE)
                                HANDLES(CloseHandle(in));
                            return FALSE;
                        }
                    }
#endif
                    // Only a denied destination enters the scoped helper path;
                    // all other open failures retain the native error handling.
                    if (originalTransfer && out == INVALID_HANDLE_VALUE && !invalidTgtName &&
                        (!copyAsEncrypted || Uac::IsEncryptedCopyFile(op->Attr)) &&
                        !dlgData.SkipAllFileOpenOut && GetLastError() == ERROR_ACCESS_DENIED)
                    {
                        BOOL success = FALSE;
                        if (TryTransferWithBroker(hProgressDlg, *op, *script, totalDone, dlgData, success, transferError, &in, true, &createOnlyReceipt))
                        {
                            if (in != INVALID_HANDLE_VALUE)
                                HANDLES(CloseHandle(in));
                            if (success && isMove && skip)
                                *skip = TRUE; // The broker already removed the source.
                            return success;
                        }
                        if (transferError)
                            goto CREATE_ERROR;
                        SetLastError(ERROR_ACCESS_DENIED);
                    }

                    if (out == INVALID_HANDLE_VALUE && encryptionNotSupported && dlgData.FileOutLossEncrAll && !lossEncryptionAttr)
                    { // the user agreed to lose the Encrypted attribute for all problematic files, so make that happen here
                        lossEncryptionAttr = TRUE;
                        continue;
                    }
                    HANDLES_ADD_EX(__otQuiet, out != INVALID_HANDLE_VALUE, __htFile,
                                   __hoCreateFile, out, GetLastError(), TRUE);
                    if (script->CopyAttrs)
                    {
                        fileAttrs = lossEncryptionAttr ? (op->Attr & ~FILE_ATTRIBUTE_ENCRYPTED) : op->Attr;
                        SetCompressAndEncryptedAttrs(op->TargetName, fileAttrs, &out, TRUE, NULL, asyncPar, THIN_SCOPED_TARGET(&thin));
                    }

                    if (out != INVALID_HANDLE_VALUE && (fileAttrs & FILE_ATTRIBUTE_ENCRYPTED))
                    { // verify that the Encrypted attribute is really set (on FAT it is simply ignored, the system does not return an error (for CreateFile specifically))
                        DWORD attrs;
                        attrs = GetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str());
                        if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_ENCRYPTED) == 0)
                        { // unable to apply the Encrypted attribute, ask the user what to do...
                            if (dlgData.FileOutLossEncrAll)
                                lossEncryptionAttr = TRUE;
                            else
                            {
                                WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                if (*dlgData.CancelWorker)
                                    goto CANCEL_ENCNOTSUP;

                                if (dlgData.SkipAllFileOutLossEncr)
                                    goto SKIP_ENCNOTSUP;

                                int ret;
                                ret = IDCANCEL;
                                char* data[4];
                                data[0] = (char*)&ret;
                                data[1] = (char*)TRUE;
                                data[2] = op->TargetName;
                                data[3] = (char*)(INT_PTR)isMove;
                                SendMessage(hProgressDlg, WM_USER_DIALOG, 12, (LPARAM)data);
                                switch (ret)
                                {
                                case IDB_ALL:
                                    dlgData.FileOutLossEncrAll = TRUE; // the break; is intentionally missing here
                                case IDYES:
                                    lossEncryptionAttr = TRUE;
                                    break;

                                case IDB_SKIPALL:
                                    dlgData.SkipAllFileOutLossEncr = TRUE;
                                case IDB_SKIP:
                                {
                                SKIP_ENCNOTSUP:

                                    HANDLES(CloseHandle(out));
                                    DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str());
                                    goto SKIP_OPEN_OUT;
                                }

                                case IDCANCEL:
                                {
                                CANCEL_ENCNOTSUP:

                                    HANDLES(CloseHandle(out));
                                    DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str());
                                    goto CANCEL_OPEN2;
                                }
                                }
                            }
                        }
                    }
                }
                else
                {
                    out = INVALID_HANDLE_VALUE;
                }

                if (out != INVALID_HANDLE_VALUE)
                {

                COPY:

                    // if possible, allocate the required space for the file (prevents disk fragmentation + smoother writes to floppies)
                    BOOL wholeFileAllocated = FALSE;
                    if (!skipAllocWholeFileOnStart &&               // last time failed, so the same would probably happen now
                        allocWholeFileOnStart != 2 /* no */ &&      // allocating the whole file is not forbidden
                        fileSize > CQuadWord(limitBufferSize, 0) && // allocation is pointless below the copy buffer size
                        fileSize < CQuadWord(0, 0x80000000))        // file size is positive number (otherwise seeking is impossible - numbers above 8EB, so likely never happens)
                    {
                        BOOL fatal = TRUE;
                        BOOL ignoreErr = FALSE;
                        if (SalSetFilePointer(out, fileSize))
                        {
                            if (SetEndOfFile(out))
                            {
                                if (SetFilePointer(out, 0, NULL, FILE_BEGIN) == 0)
                                {
                                    fatal = FALSE;
                                    wholeFileAllocated = TRUE;
                                }
                            }
                            else
                            {
                                if (GetLastError() == ERROR_DISK_FULL)
                                    ignoreErr = TRUE; // not enough space on the disk
                            }
                        }
                        if (fatal)
                        {
                            if (!ignoreErr)
                            {
                                DWORD err = GetLastError();
                                TRACE_E("DoCopyFile(): unable to allocate whole file size before copy operation, please report under what conditions this occurs! GetLastError(): " << GetErrorText(err));
                                allocWholeFileOnStart = 2 /* no */; // we will forego further attempts on this target disk
                            }

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                            if (thin.ScopedTarget())
                            {
                                // Reuse only before data reaches this freshly
                                // created target. Keep its exact handle; require
                                // verified reset and no cancellation.
                                bool cancelled = thin.CancelBeforeElevation();
                                bool reset = false;
                                if (!thin.dataTransferStarted && !cancelled)
                                {
                                    reset = ThinCopyResetFailedPreallocation(out);
                                    cancelled = thin.CancelBeforeElevation();
                                }
                                if (reset && !cancelled)
                                    skipAllocWholeFileOnStart = TRUE;
                                else
                                {
                                    // A successful discard removes only the verified
                                    // owned object. Retry through the ordinary target
                                    // open, which must handle a new conflict again.
                                    const bool closed = thin.CloseScopedTarget(out);
                                    const bool discarded = closed && THIN_DELETE_TARGET(&thin, FALSE);
                                    if (discarded && !cancelled && !thin.CancelBeforeElevation())
                                    {
                                        skipAllocWholeFileOnStart = TRUE;
                                        goto OPEN_TGT_FILE;
                                    }
                                    HANDLES(CloseHandle(in));
                                    return FALSE;
                                }
                            }
                            else
#endif
                            {
                                // try truncating the file to zero so closing it does not trigger any unnecessary writes
                                SetFilePointer(out, 0, NULL, FILE_BEGIN);
                                SetEndOfFile(out);
                                HANDLES(CloseHandle(out));
                                out = INVALID_HANDLE_VALUE;
                                WorkerClearReadOnlyW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL)); // in case it was created as read-only (should never happen) so we can handle it
                                if (DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()))
                                {
                                    skipAllocWholeFileOnStart = TRUE;
                                    goto OPEN_TGT_FILE;
                                }
                                else
                                    goto CREATE_ERROR;
                            }
                        }
                    }

                    script->SetFileStartParams();

                    BOOL copyError = FALSE;
                    BOOL skipCopy = FALSE;
                    BOOL copyAgain = FALSE;
                    BOOL blockCloned = FALSE;
                    BOOL useSpeedLimit = FALSE;
                    DWORD speedLimit = 0;
                    script->GetSpeedLimit(&useSpeedLimit, &speedLimit);
                    if (!copyAsEncrypted && !useSpeedLimit &&
                        TryRefsBlockClone(in, out, fileSize.Value, CopyCancelRequested, &dlgData))
                    {
                        blockCloned = TRUE;
                        operationDone = fileSize;
                        unsigned __int64 remaining = fileSize.Value;
                        while (remaining > 0)
                        {
                            const DWORD chunk = remaining > 0x40000000 ? 0x40000000 : static_cast<DWORD>(remaining);
                            script->AddBytesToSpeedMetersAndTFSandPS(chunk, FALSE, bufferSize, &limitBufferSize);
                            remaining -= chunk;
                        }
                        SetProgressWithoutSuspend(hProgressDlg, CaclProg(operationDone, op->Size),
                                                  CaclProg(totalDone + operationDone, script->TotalSize), dlgData);
                    }
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                    // Reuse is permitted only before the first transfer to
                    // this particular broker-created target.
                    thin.dataTransferStarted = true;
#endif
                    if (!blockCloned && useAsyncAlg)
                    {
                        DoCopyFileLoopAsync(asyncPar, in, out, buffer, limitBufferSize, script, dlgData, wholeFileAllocated, op,
                                            totalDone, copyError, skipCopy, hProgressDlg, operationDone, fileSize,
                                            bufferSize, allocWholeFileOnStart, copyAgain, lastTransferredFileSize
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                            , &thin
#endif
                                            );
                        // NOTE: neither 'in' nor 'out' has the file pointer (SetFilePointer) positioned at the end of the file,
                        //       'out' has it set only when (copyError || skipCopy)
                    }
                    else if (!blockCloned)
                    {
                        DoCopyFileLoopOrig(in, out, buffer, limitBufferSize, script, dlgData, wholeFileAllocated, op,
                                           totalDone, copyError, skipCopy, hProgressDlg, operationDone, fileSize,
                                           bufferSize, allocWholeFileOnStart, copyAgain
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                           , &thin
#endif
                                           );
                    }

                    if (copyError)
                    {
                    COPY_ERROR:

                        if (in != NULL)
                            HANDLES(CloseHandle(in));
                        if (out != NULL)
                        {
                            if (wholeFileAllocated
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                && (!thin.terminal || thin.NativeTarget())
#endif
                                )
                                SetEndOfFile(out); // otherwise on a floppy the remaining part of the file would be written
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                            if (thin.ScopedTarget())
                            {
                                if (!thin.CloseScopedTarget(out)) return FALSE;
                            }
                            else
#endif
                                HANDLES(CloseHandle(out));
                        }
                        THIN_DELETE_TARGET(&thin, DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()));
                        return FALSE;
                    }
                    if (skipCopy)
                    {
                    SKIP_COPY:

                        totalDone += op->Size;
                        SetTFSandPSforSkippedFile(op, lastTransferredFileSize, script, totalDone);

                        if (in != NULL)
                            HANDLES(CloseHandle(in));
                        if (out != NULL)
                        {
                            if (wholeFileAllocated
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                && (!thin.terminal || thin.NativeTarget())
#endif
                                )
                                SetEndOfFile(out); // otherwise on a floppy the remaining part of the file would be written
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                            if (thin.ScopedTarget())
                            {
                                if (!thin.CloseScopedTarget(out)) return FALSE;
                            }
                            else
#endif
                                HANDLES(CloseHandle(out));
                        }
                        const bool discarded = THIN_DELETE_TARGET(&thin, DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()));
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (!discarded && thin.terminal)
                            return FALSE;
#else
                        (void)discarded;
#endif
                        SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                        if (skip != NULL)
                            *skip = TRUE;
                        return TRUE;
                    }
                    if (copyAgain)
                    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (thin.terminal)
                            return FALSE;
#endif
                        goto COPY_AGAIN;
                    }

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                    if (!thin.CheckCompletionConnection(IDS_ERRORREADINGFILE))
                        goto COPY_ERROR;
#endif
                    if (lantasticCheck)
                    {
                        CQuadWord inSize, outSize;
                        inSize.LoDWord = GetFileSize(in, &inSize.HiDWord);
                        outSize.LoDWord = GetFileSize(out, &outSize.HiDWord);
                        if (inSize != outSize)
                        {                                                              // Lantastic 7.0: everything seems fine, but the result is wrong
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                            if (!thin.WaitCompletionResume(IDS_ERRORWRITINGFILE))
                                goto COPY_ERROR;
#else
                            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE);
#endif
                            if (*dlgData.CancelWorker)
                                goto COPY_ERROR;

                            if (dlgData.SkipAllFileWrite)
                                goto SKIP_COPY;

                            int ret = IDCANCEL;
                            char* data[4];
                            data[0] = (char*)&ret;
                            data[1] = LoadStr(IDS_ERRORWRITINGFILE);
                            data[2] = op->TargetName;
                            data[3] = GetErrorText(ERROR_DISK_FULL);
                            SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                            switch (ret)
                            {
                            case IDRETRY:
                            {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                if (!thin.CheckCompletionConnection(IDS_ERRORWRITINGFILE))
                                    goto COPY_ERROR;
#endif
                                operationDone = CQuadWord(0, 0);
                                script->SetTFSandProgressSize(lastTransferredFileSize, totalDone);
                                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                                SetFilePointer(in, 0, NULL, FILE_BEGIN);  // read again
                                SetFilePointer(out, 0, NULL, FILE_BEGIN); // write again
                                SetEndOfFile(out);                        // truncate the output file
                                goto COPY;
                            }

                            case IDB_SKIPALL:
                                dlgData.SkipAllFileWrite = TRUE;
                            case IDB_SKIP:
                                goto SKIP_COPY;

                            case IDCANCEL:
                                goto COPY_ERROR;
                            }
                        }
                    }

                    FILETIME /*creation, lastAccess,*/ lastWrite;
                    BOOL ignoreGetFileTimeErr = FALSE;
                    while (!ignoreGetFileTimeErr)
                    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (!thin.CheckCompletionConnection(IDS_ERRORGETTINGFILETIME))
                            goto COPY_ERROR;
#endif
                        if (GetFileTime(in, NULL /*&creation*/, NULL /*&lastAccess*/, &lastWrite))
                            break;
                        DWORD err = GetLastError();

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (!thin.WaitCompletionResume(IDS_ERRORGETTINGFILETIME))
                            goto COPY_ERROR;
#else
                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE);
#endif
                        if (*dlgData.CancelWorker)
                            goto COPY_ERROR;

                        if (dlgData.SkipAllGetFileTime)
                            goto SKIP_COPY;

                        if (dlgData.IgnoreAllGetFileTimeErr)
                            goto IGNORE_GETFILETIME;

                        int ret;
                        ret = IDCANCEL;
                        char* data[4];
                        data[0] = (char*)&ret;
                        data[1] = LoadStr(IDS_ERRORGETTINGFILETIME);
                        data[2] = op->SourceName;
                        data[3] = GetErrorText(err);
                        SendMessage(hProgressDlg, WM_USER_DIALOG, 8, (LPARAM)data);
                        switch (ret)
                        {
                        case IDRETRY:
                            break;

                        case IDB_IGNOREALL:
                            dlgData.IgnoreAllGetFileTimeErr = TRUE; // the break; is intentionally missing here
                        case IDB_IGNORE:
                        {
                        IGNORE_GETFILETIME:

                            ignoreGetFileTimeErr = TRUE;
                            break;
                        }

                        case IDB_SKIPALL:
                            dlgData.SkipAllGetFileTime = TRUE;
                        case IDB_SKIP:
                            goto SKIP_COPY;

                        case IDCANCEL:
                            goto COPY_ERROR;
                        }
                    }

                    if (moveReceipt)
                        moveReceipt->sourceCaptured = Uac::CaptureMoveFileIdentity(in, moveReceipt->source, true);
                    if (moveTreeCopy && moveTreeCopy->Source && !SameMoveTreeSource(in, *moveTreeCopy->Source))
                        moveTreeCopy->Source.reset();
                    HANDLES(CloseHandle(in));
                    in = NULL;

                    if (operationDone < COPY_MIN_FILE_SIZE) // zero/small files take at least as long as files of size COPY_MIN_FILE_SIZE
                        script->AddBytesToSpeedMetersAndTFSandPS((DWORD)(COPY_MIN_FILE_SIZE - operationDone).Value, TRUE, 0, NULL, MAX_OP_FILESIZE);

                    DWORD attr = op->Attr & clearReadonlyMask;
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                    DWORD scopedFinishedAttrs = INVALID_FILE_ATTRIBUTES;
                    bool scopedFinishedTarget = false;
#endif
                    if (copyADS) // copy ADS streams if needed
                    {
                        SetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), FILE_ATTRIBUTE_ARCHIVE); // probably unnecessary, it hardly slows copying; reason: the file must not be read-only to work with it
                        CQuadWord operDone = operationDone;                        // the file is already copied
                        if (operDone < COPY_MIN_FILE_SIZE)
                            operDone = COPY_MIN_FILE_SIZE; // zero/small files take at least as long as files of size COPY_MIN_FILE_SIZE
                        BOOL adsSkip = FALSE;
                        if (!DoCopyADS(hProgressDlg, op->SourceName, FALSE, op->TargetName, totalDone,
                                       operDone, op->Size, dlgData, script, &adsSkip, buffer) ||
                            adsSkip) // user hit cancel or skipped at least one ADS
                        {
                            if (out != NULL)
                                HANDLES(CloseHandle(out));
                            out = NULL;
                            if (DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()) == 0)
                            {
                                DWORD err = GetLastError();
                                TRACE_E("DoCopyFile(): Unable to remove newly created file: " << op->TargetName << ", error: " << GetErrorText(err));
                            }
                            if (!adsSkip)
                                return FALSE; // cancel the entire operation
                            if (skip != NULL)
                                *skip = TRUE; // it is a Skip, must report higher up (Move must not delete the source file)
                        }
                    }

                    if (out != NULL)
                    {
                        BOOL ignoreSetFileTimeErr = FALSE;
                        if (!ignoreGetFileTimeErr) // only if we did not ignore the error while reading the file time (nothing to set otherwise)
                        {
                            while (!ignoreSetFileTimeErr)
                            {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                if (!thin.CheckCompletionConnection(IDS_ERRORSETTINGFILETIME))
                                    goto COPY_ERROR;
#endif
                                if (SetFileTime(out, NULL /*&creation*/, NULL /*&lastAccess*/, &lastWrite))
                                    break;
                                DWORD err = GetLastError();

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                if (!thin.WaitCompletionResume(IDS_ERRORSETTINGFILETIME))
                                    goto COPY_ERROR;
#else
                                WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE);
#endif
                                if (*dlgData.CancelWorker)
                                    goto COPY_ERROR;

                                if (dlgData.SkipAllSetFileTime)
                                    goto SKIP_COPY;

                                if (dlgData.IgnoreAllSetFileTimeErr)
                                    goto IGNORE_SETFILETIME;

                                int ret;
                                ret = IDCANCEL;
                                char* data[4];
                                data[0] = (char*)&ret;
                                data[1] = LoadStr(IDS_ERRORSETTINGFILETIME);
                                data[2] = op->TargetName;
                                data[3] = GetErrorText(err);
                                SendMessage(hProgressDlg, WM_USER_DIALOG, 8, (LPARAM)data);
                                switch (ret)
                                {
                                case IDRETRY:
                                    break;

                                case IDB_IGNOREALL:
                                    dlgData.IgnoreAllSetFileTimeErr = TRUE; // the break; is intentionally missing here
                                case IDB_IGNORE:
                                {
                                IGNORE_SETFILETIME:

                                    ignoreSetFileTimeErr = TRUE;
                                    break;
                                }

                                case IDB_SKIPALL:
                                    dlgData.SkipAllSetFileTime = TRUE;
                                case IDB_SKIP:
                                    goto SKIP_COPY;

                                case IDCANCEL:
                                    goto COPY_ERROR;
                                }
                            }
                        }
                        // The newly supported Overwrite Older retry cannot
                        // prove a deliberately ignored timestamp outcome.
                        if (moveReceipt && moveReceipt->sourceCaptured &&
                            (!script->OverwriteOlder || (!ignoreGetFileTimeErr && !ignoreSetFileTimeErr)))
                            moveReceipt->captured = Uac::CaptureMoveFileIdentity(out, moveReceipt->target, true);
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (!thin.CheckCompletionConnection(IDS_ERRORCHANGINGATTRS))
                            goto COPY_ERROR;
                        const bool thinScopedAttributes = thin.ScopedTarget();
                        scopedFinishedTarget = thinScopedAttributes;
                        if (thinScopedAttributes)
                        {
                            // Set metadata on the still-open exact object;
                            // never follow the pathname after closing it.
                            FILE_BASIC_INFO basic{};
                            // Zero means "leave unchanged" for FileBasicInfo,
                            // while SetFileAttributesW(path, 0) clears the
                            // displayed attributes and yields NORMAL.
                            basic.FileAttributes = script->CopyAttrs ? (attr ? attr : FILE_ATTRIBUTE_NORMAL) :
                                                                      (attr | FILE_ATTRIBUTE_ARCHIVE);
                            SetFileInformationByHandle(out, FileBasicInfo, &basic, sizeof(basic));
                            if (script->CopyAttrs)
                            {
                                FILE_BASIC_INFO actual{};
                                if (GetFileInformationByHandleEx(out, FileBasicInfo, &actual, sizeof(actual)))
                                    scopedFinishedAttrs = actual.FileAttributes;
                            }
                            // For an ordinary copy the original pathname attribute
                            // update below deliberately ignores failure. Preserve
                            // that behavior while addressing the exact opened object.
                        }
#endif
                        if (moveTreeCopy && moveTreeCopy->Source)
                        {
                            const auto& input = moveTreeCopy->Source->Identity;
                            Uac::MoveFileIdentity output{};
                            LARGE_INTEGER targetSize{};
                            HANDLE pin = nullptr;
                            // Keep the exact, non-delete-sharing output open
                            // until the ordinary source deletion finishes.
                            if (Uac::CaptureMoveFileIdentity(out, output) &&
                                (input.serial != output.serial || std::memcmp(input.id, output.id, sizeof(input.id))) &&
                                GetFileSizeEx(out, &targetSize) &&
                                static_cast<ULONGLONG>(targetSize.QuadPart) == moveTreeCopy->Source->Size &&
                                HANDLES_Q(DuplicateHandle(GetCurrentProcess(), out, GetCurrentProcess(), &pin,
                                                          0, FALSE, DUPLICATE_SAME_ACCESS)))
                                moveTreeCopy->Target.reset(pin);
                        }
                        if (!HANDLES(CloseHandle(out)))
                        {
                            out = NULL;
                            DWORD err = GetLastError();
                            if (moveTreeCopy)
                                moveTreeCopy->Target.reset();
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                            if (thinScopedAttributes)
                            {
                                // A failed close leaves ownership uncertain;
                                // never delete or restart using the name.
                                thin.ReportTargetFailure(err);
                                return FALSE;
                            }
#endif
                            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                            if (*dlgData.CancelWorker)
                                goto COPY_ERROR;

                            if (dlgData.SkipAllFileWrite)
                                goto SKIP_COPY;

                            int ret = IDCANCEL;
                            char* data[4];
                            data[0] = (char*)&ret;
                            data[1] = LoadStr(IDS_ERRORWRITINGFILE);
                            data[2] = op->TargetName;
                            data[3] = GetErrorText(err);
                            SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                            switch (ret)
                            {
                            case IDRETRY:
                            {
                                if (DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()) == 0)
                                {
                                    DWORD err2 = GetLastError();
                                    TRACE_E("DoCopyFile(): Unable to remove newly created file: " << op->TargetName << ", error: " << GetErrorText(err2));
                                }
                                goto COPY_AGAIN;
                            }

                            case IDB_SKIPALL:
                                dlgData.SkipAllFileWrite = TRUE;
                            case IDB_SKIP:
                                goto SKIP_COPY;

                            case IDCANCEL:
                                goto COPY_ERROR;
                            }
                        }

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (!script->CopyAttrs)
                            thin.ReleaseTargetPin();
#endif

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        if (!thinScopedAttributes)
#endif
                            SetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), script->CopyAttrs ? attr : (attr | FILE_ATTRIBUTE_ARCHIVE));
                    }

                    if (script->CopyAttrs) // verify whether the source file attributes were preserved
                    {
                        DWORD curAttrs;
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                        curAttrs = scopedFinishedTarget ? scopedFinishedAttrs :
#else
                        curAttrs =
#endif
                            GetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str());
                        if (curAttrs == INVALID_FILE_ATTRIBUTES || (curAttrs & DISPLAYED_ATTRIBUTES) != (attr & DISPLAYED_ATTRIBUTES))
                        {                                                              // attributes probably were not preserved, warn the user
                            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                            if (*dlgData.CancelWorker)
                                goto COPY_ERROR_2;

                            int ret;
                            ret = IDCANCEL;
                            if (dlgData.IgnoreAllSetAttrsErr)
                                ret = IDB_IGNORE;
                            else
                            {
                                char* data[4];
                                data[0] = (char*)&ret;
                                data[1] = op->TargetName;
                                data[2] = (char*)(DWORD_PTR)(attr & DISPLAYED_ATTRIBUTES);
                                data[3] = (char*)(DWORD_PTR)(curAttrs == INVALID_FILE_ATTRIBUTES ? 0 : (curAttrs & DISPLAYED_ATTRIBUTES));
                                SendMessage(hProgressDlg, WM_USER_DIALOG, 9, (LPARAM)data);
                            }
                            switch (ret)
                            {
                            case IDB_IGNOREALL:
                                dlgData.IgnoreAllSetAttrsErr = TRUE; // break is intentional here; nothing is missing
                            case IDB_IGNORE:
                                break;

                            case IDCANCEL:
                            {
                            COPY_ERROR_2:

                                if (!THIN_SCOPED_TARGET(&thin))
                                    WorkerClearReadOnlyW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL));
                                THIN_DELETE_TARGET(&thin, DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()));
                                return FALSE;
                            }
                            }
                        }
                    }

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                    if (script->CopyAttrs)
                        thin.ReleaseTargetPin();
#endif

                    if (script->CopySecurity) // should we copy NTFS security permissions?
                    {
                        DWORD err;
                        if (!DoCopySecurity(op->SourceName, op->TargetName, &err, NULL))
                        {
                            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                            if (*dlgData.CancelWorker)
                                goto COPY_ERROR_2;

                            int ret;
                            ret = IDCANCEL;
                            if (dlgData.IgnoreAllCopyPermErr)
                                ret = IDB_IGNORE;
                            else
                            {
                                char* data[4];
                                data[0] = (char*)&ret;
                                data[1] = op->SourceName;
                                data[2] = op->TargetName;
                                data[3] = (char*)(DWORD_PTR)err;
                                SendMessage(hProgressDlg, WM_USER_DIALOG, 10, (LPARAM)data);
                            }
                            switch (ret)
                            {
                            case IDB_IGNOREALL:
                                dlgData.IgnoreAllCopyPermErr = TRUE; // the break; is intentionally missing here
                            case IDB_IGNORE:
                                break;

                            case IDCANCEL:
                                goto COPY_ERROR_2;
                            }
                        }
                    }

                    totalDone += op->Size;
                    script->SetProgressSize(totalDone);
                    return TRUE;
                }
                else
                {
                    if (!invalidTgtName && encryptionNotSupported)
                    {
                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                        if (*dlgData.CancelWorker)
                            goto CANCEL_OPEN2;

                        if (dlgData.SkipAllFileOutLossEncr)
                            goto SKIP_OPEN_OUT;

                        int ret;
                        ret = IDCANCEL;
                        char* data[4];
                        data[0] = (char*)&ret;
                        data[1] = (char*)TRUE;
                        data[2] = op->TargetName;
                        data[3] = (char*)(INT_PTR)isMove;
                        SendMessage(hProgressDlg, WM_USER_DIALOG, 12, (LPARAM)data);
                        switch (ret)
                        {
                        case IDB_ALL:
                            dlgData.FileOutLossEncrAll = TRUE; // the break; is intentionally missing here
                        case IDYES:
                            lossEncryptionAttr = TRUE;
                            break;

                        case IDB_SKIPALL:
                            dlgData.SkipAllFileOutLossEncr = TRUE;
                        case IDB_SKIP:
                        {
                        SKIP_OPEN_OUT:

                            totalDone += op->Size;
                            SetTFSandPSforSkippedFile(op, lastTransferredFileSize, script, totalDone);

                            if (in != INVALID_HANDLE_VALUE)
                                HANDLES(CloseHandle(in));
                            SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                            if (skip != NULL)
                                *skip = TRUE;
                            return TRUE;
                        }

                        case IDCANCEL:
                        {
                        CANCEL_OPEN2:

                            if (in != INVALID_HANDLE_VALUE)
                                HANDLES(CloseHandle(in));
                            return FALSE;
                        }
                        }
                    }
                    else
                    {
                    CREATE_ERROR:

                        DWORD err = transferError ? transferError : GetLastError();
                        if (invalidTgtName)
                            err = ERROR_INVALID_NAME;
                        BOOL errDeletingFile = FALSE;
                        Uac::PreparedTransfer overwrite;
                        const bool targetExists = err == ERROR_FILE_EXISTS || err == ERROR_ALREADY_EXISTS;
                        // A broker copy to a free name never authorizes a newly found target.
                        const bool brokerTargetAppeared = transferError && targetExists && !isMove && in != INVALID_HANDLE_VALUE;
                        if (brokerTargetAppeared)
                            transferError = ERROR_SUCCESS;
                        bool canElevateOverwrite = originalTransfer && !transferError && !isMove && !copyAsEncrypted && !dlgData.SkipAllFileOpenOut &&
                                                   mustDeleteFileBeforeOverwrite != 1 &&
                                                   (targetExists || err == ERROR_ACCESS_DENIED) &&
                                                   PrepareWorkerOverwrite(*op, *script, dlgData, overwrite);
                        const DWORD existingAttributes = isMove && targetExists && op->TargetNameWValid
                            ? GetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameW.c_str()).c_str())
                            : INVALID_FILE_ATTRIBUTES;
                        const bool protectedExistingMoveTarget = isMove && targetExists && op->TargetNameWValid &&
                            ((existingAttributes != INVALID_FILE_ATTRIBUTES && (existingAttributes & FILE_ATTRIBUTE_READONLY) &&
                              ProbeLocalElevationAccess(op->TargetNameW, FILE_WRITE_ATTRIBUTES, false) == ERROR_ACCESS_DENIED) ||
                             (existingAttributes != INVALID_FILE_ATTRIBUTES && !(existingAttributes & FILE_ATTRIBUTE_READONLY) &&
                              ProbeLocalElevationAccess(op->TargetNameW, FILE_WRITE_DATA, false) == ERROR_ACCESS_DENIED &&
                              ProbeLocalElevationAccess(op->TargetNameW, DELETE, false) == ERROR_ACCESS_DENIED));
                        const bool protectedExistingMove = isMove && targetExists &&
                            (protectedExistingMoveTarget || (op->SourceNameWValid &&
                             ProbeLocalElevationAccess(op->SourceNameW,
                                 DELETE | ((op->Attr & FILE_ATTRIBUTE_READONLY) ? FILE_WRITE_ATTRIBUTES : 0), false) == ERROR_ACCESS_DENIED));
                        if (originalTransfer && !transferError && !copyAsEncrypted && (err == ERROR_ACCESS_DENIED || protectedExistingMove) && !dlgData.SkipAllFileOpenOut)
                        {
                            // F6 needs an exclusive source seal, so release the ordinary read
                            // handle before the one transaction that replaces and retires it.
                            if (isMove && in != INVALID_HANDLE_VALUE)
                            {
                                HANDLES(CloseHandle(in));
                                in = INVALID_HANDLE_VALUE;
                            }
                            const auto outcome = TryOverwriteDeniedSource(hProgressDlg, *op, *script, totalDone,
                                                                          dlgData, approvedOverwrite, err,
                                                                          err == ERROR_ACCESS_DENIED || protectedExistingMoveTarget,
                                                                          previousNativeOverwriteConfirmed);
                            if (outcome == SourceOverwriteResult::Finished || outcome == SourceOverwriteResult::Cancelled)
                            {
                                if (in != INVALID_HANDLE_VALUE)
                                    HANDLES(CloseHandle(in));
                                if (outcome == SourceOverwriteResult::Finished && isMove && skip)
                                    *skip = TRUE;
                                return outcome == SourceOverwriteResult::Finished;
                            }
                            if (outcome == SourceOverwriteResult::Skipped)
                            {
                                if (in != INVALID_HANDLE_VALUE)
                                    HANDLES(CloseHandle(in));
                                goto SKIP_OPEN;
                            }
                            if (outcome == SourceOverwriteResult::Failed || isMove)
                                goto NORMAL_ERROR;
                        }
                        if (transferError)
                            goto NORMAL_ERROR;
                        if (dlgData.ConflictDecisionInjected && op->ScannedTargetRevision.attributes &&
                            !THIN_VALIDATE_SCAN(&thin, op, dlgData, false))
                        {
                            if (THIN_SCAN_PROBE_ERROR(&thin))
                            {
                                err = GetLastError();
                                if (THIN_SCAN_TERMINAL(&thin))
                                {
                                    if (in != NULL && in != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(in));
                                    return FALSE;
                                }
                                goto NORMAL_ERROR;
                            }
                            return ReturnCopyConflictChanged(in, dlgData);
                        }
                        if (targetExists || canElevateOverwrite)
                        {
                            if (brokerTargetAppeared ||
                                (!dlgData.OverwriteAll && (dlgData.CnfrmFileOver || script->OverwriteOlder) &&
                                 (!canElevateOverwrite || !overwrite.MatchesApproval(approvedOverwrite))))
                            {
                                char sAttr[101], tAttr[101];
                                BOOL getTimeFailed;
                                getTimeFailed = FALSE;
                                FILETIME sFileTime, tFileTime;
                                GetFileOverwriteInfo(sAttr, _countof(sAttr), in, op->SourceName, &sFileTime, &getTimeFailed);
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                if (!thin.active)
#endif
                                {
                                    HANDLES(CloseHandle(in));
                                    in = NULL;
                                }
                                out = THIN_OPEN_TARGET_PROBE(&thin, HANDLES_Q(CreateFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                                           OPEN_EXISTING, 0, NULL)));
                                if (out != INVALID_HANDLE_VALUE)
                                {
                                    canElevateOverwrite = canElevateOverwrite && overwrite.MatchesOverwriteTarget(out);
                                    GetFileOverwriteInfo(tAttr, _countof(tAttr), out, op->TargetName, &tFileTime, &getTimeFailed);
                                    HANDLES(CloseHandle(out));
                                }
                                else
                                {
                                    const DWORD targetOpenError = GetLastError();
                                    // CREATE_NEW can report FILE_EXISTS before checking the
                                    // existing file's ACL. Only the actual metadata open's
                                    // denial justifies the scoped, pre-dialog broker probe.
                                    if (originalTransfer && targetExists && !transferError && !isMove && !copyAsEncrypted &&
                                        targetOpenError == ERROR_ACCESS_DENIED &&
                                        (!brokerTargetAppeared || createOnlyReceipt.opening))
                                    {
                                        DWORD probeError = ERROR_SUCCESS;
                                        const auto result = TrySingleProbedOverwrite(hProgressDlg, *op, *script,
                                            totalDone, dlgData, approvedOverwrite, probeError, true,
                                            previousNativeOverwriteConfirmed,
                                            brokerTargetAppeared ? &createOnlyReceipt : nullptr);
                                        if (result == SourceOverwriteResult::Finished)
                                            return TRUE;
                                        if (result == SourceOverwriteResult::Skipped)
                                            goto SKIP_OPEN;
                                        if (result == SourceOverwriteResult::Cancelled)
                                            goto CANCEL_OPEN;
                                        if (result == SourceOverwriteResult::Failed)
                                        {
                                            in = INVALID_HANDLE_VALUE; // the source handle was already closed
                                            err = probeError;
                                            goto NORMAL_ERROR;
                                        }
                                    }
                                    canElevateOverwrite = false;
                                    getTimeFailed = TRUE;
                                    strcpy(tAttr, LoadStr(IDS_ERR_FILEOPEN));
                                }
                                out = NULL;
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                if (thin.active && in != NULL && in != INVALID_HANDLE_VALUE)
                                {
                                    THIN_REMEMBER_SOURCE(&thin, in);
                                    HANDLES(CloseHandle(in));
                                    in = NULL;
                                }
                                if (thin.terminal)
                                    return FALSE;
#endif
                                WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                if (*dlgData.CancelWorker)
                                    goto CANCEL_OPEN;

                                if (dlgData.SkipAllOverwrite)
                                    goto SKIP_OPEN;

                                int ret;
                                ret = IDCANCEL;

                                if (!getTimeFailed && script->OverwriteOlder) // option from the Copy/Move dialog
                                {
                                    // trim times to seconds (different file systems store times with different precision, so "differences" occurred even between "identical" times)
                                    *(unsigned __int64*)&sFileTime = *(unsigned __int64*)&sFileTime - (*(unsigned __int64*)&sFileTime % 10000000);
                                    *(unsigned __int64*)&tFileTime = *(unsigned __int64*)&tFileTime - (*(unsigned __int64*)&tFileTime % 10000000);

                                    if (CompareFileTime(&sFileTime, &tFileTime) > 0)
                                        ret = IDYES; // overwrite older files without asking
                                    else
                                        ret = IDB_SKIP; // skip other existing files
                                }
                                else
                                {
                                    // show the prompt
                                    char* data[5];
                                    data[0] = (char*)&ret;
                                    data[1] = op->TargetName;
                                    data[2] = tAttr;
                                    data[3] = op->SourceName;
                                    data[4] = sAttr;
                                    SendMessage(hProgressDlg, WM_USER_DIALOG, 1, (LPARAM)data);
                                }
                                switch (ret)
                                {
                                case IDB_ALL:
                                    dlgData.OverwriteAll = TRUE;
                                case IDYES:
                                    previousNativeOverwriteConfirmed = true;
                                default: // for safety (to prevent exiting this block with the 'in' handle closed)
                                {
                                    in = THIN_OPEN_SOURCE(&thin, HANDLES_Q(CreateFileW(WorkerOperationPathW(op->SourceName, op->SourceNameWValid ? op->SourceNameW.c_str() : NULL).c_str(), GENERIC_READ,
                                                              FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                                              OPEN_EXISTING, asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN, NULL)), asyncPar->UseAsyncAlg != FALSE);
                                    if (in == INVALID_HANDLE_VALUE)
                                        goto OPEN_IN_ERROR;
                                    break;
                                }

                                case IDB_SKIPALL:
                                    dlgData.SkipAllOverwrite = TRUE;
                                case IDB_SKIP:
                                {
                                SKIP_OPEN:

                                    totalDone += op->Size;
                                    SetTFSandPSforSkippedFile(op, lastTransferredFileSize, script, totalDone);

                                    SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                                    if (skip != NULL)
                                        *skip = TRUE;
                                    return TRUE;
                                }

                                case IDCANCEL:
                                {
                                CANCEL_OPEN:

                                    return FALSE;
                                }
                                }
                            }

                            if (!targetExists)
                            {
                                // CREATE_NEW denied access before the ordinary conflict path.
                                if (!canElevateOverwrite)
                                    goto NORMAL_ERROR;
                                const auto decision = ConfirmBrokerOverwriteAttributes(hProgressDlg, *op, dlgData,
                                                                                       overwrite.Approval().revision.attributes);
                                if (decision != SourceOverwriteResult::Finished)
                                {
                                    HANDLES(CloseHandle(in));
                                    if (decision == SourceOverwriteResult::Skipped)
                                        goto SKIP_OPEN;
                                    goto CANCEL_OPEN;
                                }
                                BOOL success = FALSE;
                                if (ExecuteWorkerTransfer(hProgressDlg, *op, *script, totalDone, dlgData, success, overwrite, err, true))
                                {
                                    HANDLES(CloseHandle(in));
                                    return success;
                                }
                                approvedOverwrite = overwrite.Approval();
                                goto NORMAL_ERROR;
                            }

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                            bool attributeProbeAttempted = false;
#endif
                            DWORD attr = THIN_TARGET_ATTRIBUTES(&thin, GetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()), attributeProbeAttempted);
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                            if (attributeProbeAttempted && attr == INVALID_FILE_ATTRIBUTES && GetLastError() != ERROR_FILE_NOT_FOUND &&
                                GetLastError() != ERROR_PATH_NOT_FOUND)
                            {
                                err = GetLastError();
                                if (thin.terminal) goto CANCEL_OPEN;
                                goto NORMAL_ERROR;
                            }
#endif
                            if (dlgData.ConflictDecisionInjected && dlgData.InjectedConflictType == cmctFileExists &&
                                dlgData.InjectedTargetIdentityValid)
                            {
                                if (!THIN_VALIDATE_SCAN(&thin, op, dlgData, true))
                                {
                                    if (THIN_SCAN_PROBE_ERROR(&thin))
                                    {
                                        err = GetLastError();
                                        if (THIN_SCAN_TERMINAL(&thin))
                                        {
                                            if (in != NULL && in != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(in));
                                            return FALSE;
                                        }
                                        goto NORMAL_ERROR;
                                    }
                                    return ReturnCopyConflictChanged(in, dlgData);
                                }
                            }
                            if (attr != INVALID_FILE_ATTRIBUTES && (attr & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)))
                            {
                                if (!dlgData.OverwriteHiddenAll && dlgData.CnfrmSHFileOver) // ignore script->OverwriteOlder here; user wants to see that this is a SYSTEM or HIDDEN file even with the option enabled
                                {
                                    THIN_REMEMBER_SOURCE(&thin, in);
                                    HANDLES(CloseHandle(in));
                                    in = NULL;

                                    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                    if (*dlgData.CancelWorker)
                                        goto CANCEL_OPEN;

                                    if (dlgData.SkipAllSystemOrHidden)
                                        goto SKIP_OPEN;

                                    int ret = IDCANCEL;
                                    char* data[4];
                                    data[0] = (char*)&ret;
                                    data[1] = LoadStr(IDS_CONFIRMFILEOVERWRITING);
                                    data[2] = op->TargetName;
                                    data[3] = LoadStr(IDS_WANTOVERWRITESHFILE);
                                    SendMessage(hProgressDlg, WM_USER_DIALOG, 2, (LPARAM)data);
                                    switch (ret)
                                    {
                                    case IDB_ALL:
                                        dlgData.OverwriteHiddenAll = TRUE;
                                    case IDYES:
                                    default: // for safety (to prevent exiting this block with the 'in' handle closed)
                                    {
                                        in = THIN_OPEN_SOURCE(&thin, HANDLES_Q(CreateFileW(WorkerOperationPathW(op->SourceName, op->SourceNameWValid ? op->SourceNameW.c_str() : NULL).c_str(), GENERIC_READ,
                                                                  FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                                                  OPEN_EXISTING, asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN, NULL)), asyncPar->UseAsyncAlg != FALSE);
                                        if (in == INVALID_HANDLE_VALUE)
                                            goto OPEN_IN_ERROR;
                                        attr = THIN_TARGET_ATTRIBUTES(&thin, GetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()), attributeProbeAttempted); // refresh attributes in case the user changed them
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                        if (attributeProbeAttempted && attr == INVALID_FILE_ATTRIBUTES && GetLastError() != ERROR_FILE_NOT_FOUND &&
                                            GetLastError() != ERROR_PATH_NOT_FOUND)
                                        {
                                            err = GetLastError();
                                            if (thin.terminal) goto CANCEL_OPEN;
                                            goto NORMAL_ERROR;
                                        }
#endif
                                        break;
                                    }

                                    case IDB_SKIPALL:
                                        dlgData.SkipAllSystemOrHidden = TRUE;
                                    case IDB_SKIP:
                                        goto SKIP_OPEN;

                                    case IDCANCEL:
                                        goto CANCEL_OPEN;
                                    }
                                }
                            }

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                            if (thin.Scoped())
                            {
                                // Continue only with the original worker's
                                // ordinary-token target operations. Broker-created
                                // or uncertain targets keep the fail-closed path.
                                thin.nativeTargetOverwrite = true;
                                if (!thin.NativeOverwrite())
                                {
                                    if (in != NULL && in != INVALID_HANDLE_VALUE)
                                        HANDLES(CloseHandle(in));
                                    in = NULL;
                                    thin.ReportTargetFailure(ERROR_NOT_SUPPORTED, IDS_ERROROPENINGFILE);
                                    return FALSE;
                                }
                            }
#endif
                            BOOL targetCannotOpenForWrite = FALSE;
                            while (1)
                            {
                                if (targetCannotOpenForWrite || mustDeleteFileBeforeOverwrite == 1 /* yes */)
                                { // the file must be deleted first
                                    if (!THIN_VALIDATE_SCAN(&thin, op, dlgData, false))
                                    {
                                        if (THIN_SCAN_PROBE_ERROR(&thin))
                                        {
                                            err = GetLastError();
                                            if (THIN_SCAN_TERMINAL(&thin))
                                            {
                                                if (in != NULL && in != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(in));
                                                return FALSE;
                                            }
                                            goto NORMAL_ERROR;
                                        }
                                        return ReturnCopyConflictChanged(in, dlgData);
                                    }
                                    BOOL chAttr = WorkerClearReadOnlyW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL), attr);

                                    if (!tgtNameCaseCorrected)
                                    {
                                        CorrectCaseOfTgtName(op->TargetName, FALSE, &dataOut);
                                        tgtNameCaseCorrected = TRUE;
                                    }

                                    if (DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()))
                                        goto OPEN_TGT_FILE; // if it is read-only (clearing the attribute may have failed), it can be deleted only on Samba with "delete readonly" enabled
                                    else                    // cannot delete either, end with an error...
                                    {
                                        err = GetLastError();
                                        if (chAttr)
                                            SetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), attr);
                                        if (originalTransfer && err == ERROR_ACCESS_DENIED && !copyAsEncrypted && !dlgData.SkipAllFileOpenOut)
                                        {
                                            // A successful attribute clear invalidates the earlier
                                            // revision. Prepare it again after restoring attributes;
                                            // a changed target still requires the native confirmation.
                                            if (isMove && in != INVALID_HANDLE_VALUE)
                                            {
                                                HANDLES(CloseHandle(in));
                                                in = INVALID_HANDLE_VALUE;
                                            }
                                            const auto outcome = TryOverwriteDeniedSource(hProgressDlg, *op, *script, totalDone,
                                                                                          dlgData, approvedOverwrite, err, true, true);
                                            if (outcome == SourceOverwriteResult::Finished || outcome == SourceOverwriteResult::Cancelled)
                                            {
                                                if (in != INVALID_HANDLE_VALUE)
                                                    HANDLES(CloseHandle(in));
                                                if (outcome == SourceOverwriteResult::Finished && isMove && skip)
                                                    *skip = TRUE;
                                                return outcome == SourceOverwriteResult::Finished;
                                            }
                                            if (outcome == SourceOverwriteResult::Skipped)
                                            {
                                                if (in != INVALID_HANDLE_VALUE)
                                                    HANDLES(CloseHandle(in));
                                                goto SKIP_OPEN;
                                            }
                                        }
                                        errDeletingFile = TRUE;
                                        goto NORMAL_ERROR;
                                    }
                                }
                                else // overwrite the file in place
                                {
                                    // if we have not yet tested truncating the file to zero, obtain the current file size
                                    CQuadWord origFileSize(0, 0); // file size before truncation
                                    if (mustDeleteFileBeforeOverwrite == 0 /* need test */)
                                    {
                                        out = HANDLES_Q(CreateFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                                                   OPEN_EXISTING, 0, NULL));
                                        if (out != INVALID_HANDLE_VALUE)
                                        {
                                            origFileSize.LoDWord = GetFileSize(out, &origFileSize.HiDWord);
                                            if (origFileSize.LoDWord == INVALID_FILE_SIZE && GetLastError() == NO_ERROR)
                                                origFileSize.Set(0, 0); // error => set the size to zero and test it on another file
                                            HANDLES(CloseHandle(out));
                                        }
                                    }

                                    // open the file with ADS removal and truncation to zero
                                    BOOL chAttr = FALSE;
                                    if (attr != INVALID_FILE_ATTRIBUTES &&
                                        (attr & (FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)))
                                    { // CREATE_ALWAYS does not play well with read-only, hidden, or system attributes, so drop them if needed
                                        if (!THIN_VALIDATE_SCAN(&thin, op, dlgData, false))
                                        {
                                            if (THIN_SCAN_PROBE_ERROR(&thin))
                                            {
                                                err = GetLastError();
                                                if (THIN_SCAN_TERMINAL(&thin))
                                                {
                                                    if (in != NULL && in != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(in));
                                                    return FALSE;
                                                }
                                                goto NORMAL_ERROR;
                                            }
                                            return ReturnCopyConflictChanged(in, dlgData);
                                        }
                                        chAttr = SetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), 0);
                                        if (chAttr)
                                            canElevateOverwrite = false; // A successful metadata change invalidates the captured revision.
                                    }
                                    // GENERIC_READ for 'out' slows asynchronous copying from disk to network (measured 95 MB/s instead of 111 MB/s on Win7 x64 GLAN)
                                    DWORD access = GENERIC_WRITE | (script->CopyAttrs ? GENERIC_READ : 0);
                                    fileAttrs = asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN |
                                                (!lossEncryptionAttr && copyAsEncrypted ? FILE_ATTRIBUTE_ENCRYPTED : 0) | // setting attributes during CREATE_ALWAYS works since XP and is the only way to apply Encrypted attribute when the file denies read access
                                                (script->CopyAttrs ? (op->Attr & (FILE_ATTRIBUTE_COMPRESSED | (lossEncryptionAttr ? 0 : FILE_ATTRIBUTE_ENCRYPTED))) : 0);
                                    if (!THIN_VALIDATE_SCAN(&thin, op, dlgData, false))
                                    {
                                        if (THIN_SCAN_PROBE_ERROR(&thin))
                                        {
                                            err = GetLastError();
                                            if (THIN_SCAN_TERMINAL(&thin))
                                            {
                                                if (in != NULL && in != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(in));
                                                return FALSE;
                                            }
                                            goto NORMAL_ERROR;
                                        }
                                        return ReturnCopyConflictChanged(in, dlgData);
                                    }
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                    if (thin.active && !thin.targetCreatedByBroker)
                                        thin.nativeTargetOverwrite = true;
#endif
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                    out = ThinCopyTestDenyOverwrite(&thin) ? ThinCopyTestDeniedHandle() :
#else
                                    out =
#endif
                                        HANDLES_Q(CreateFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), access, 0, NULL, CREATE_ALWAYS, fileAttrs, NULL));
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                    if (thin.active && out == INVALID_HANDLE_VALUE && GetLastError() == ERROR_ACCESS_DENIED)
                                    {
                                        out = THIN_OPEN_TARGET_OVERWRITE(&thin, out, asyncPar->UseAsyncAlg != FALSE);
                                        if (out == INVALID_HANDLE_VALUE)
                                        {
                                            err = GetLastError();
                                            if (err == ERROR_REVISION_MISMATCH && dlgData.ConflictDecisionInjected)
                                            {
                                                return ReturnCopyConflictChanged(in, dlgData);
                                            }
                                            if (thin.terminal)
                                            {
                                                HANDLES(CloseHandle(in));
                                                return FALSE;
                                            }
                                            goto NORMAL_ERROR;
                                        }
                                    }
#endif
                                    if (out == INVALID_HANDLE_VALUE && fileAttrs != (asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN))
                                    {
                                        if (!THIN_VALIDATE_SCAN(&thin, op, dlgData, false))
                                        {
                                            if (THIN_SCAN_PROBE_ERROR(&thin))
                                            {
                                                err = GetLastError();
                                                if (THIN_SCAN_TERMINAL(&thin))
                                                {
                                                    if (in != NULL && in != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(in));
                                                    return FALSE;
                                                }
                                                goto NORMAL_ERROR;
                                            }
                                            return ReturnCopyConflictChanged(in, dlgData);
                                        }
                                        // The target disk may reject creation with the requested encryption attributes.
                                        out = HANDLES_Q(CreateFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), access, 0, NULL, CREATE_ALWAYS, asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN, NULL));
                                    }
                                    if (script->CopyAttrs && out == INVALID_HANDLE_VALUE)
                                    { // if read access to the directory is denied (we added it only for setting the Compressed attribute), try opening the file for write only
                                        access = GENERIC_WRITE;
                                        if (!THIN_VALIDATE_SCAN(&thin, op, dlgData, false))
                                        {
                                            if (THIN_SCAN_PROBE_ERROR(&thin))
                                            {
                                                err = GetLastError();
                                                if (THIN_SCAN_TERMINAL(&thin))
                                                {
                                                    if (in != NULL && in != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(in));
                                                    return FALSE;
                                                }
                                                goto NORMAL_ERROR;
                                            }
                                            return ReturnCopyConflictChanged(in, dlgData);
                                        }
                                        out = HANDLES_Q(CreateFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), access, 0, NULL, CREATE_ALWAYS, fileAttrs, NULL));
                                        if (out == INVALID_HANDLE_VALUE && fileAttrs != (asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN))
                                        {
                                            if (!THIN_VALIDATE_SCAN(&thin, op, dlgData, false))
                                            {
                                                if (THIN_SCAN_PROBE_ERROR(&thin))
                                                {
                                                    err = GetLastError();
                                                    if (THIN_SCAN_TERMINAL(&thin))
                                                    {
                                                        if (in != NULL && in != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(in));
                                                        return FALSE;
                                                    }
                                                    goto NORMAL_ERROR;
                                                }
                                                return ReturnCopyConflictChanged(in, dlgData);
                                            }
                                            // Retry without optional creation attributes, still against the authorized identity.
                                            out = HANDLES_Q(CreateFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), access, 0, NULL, CREATE_ALWAYS, asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN, NULL));
                                        }
                                    }
                                    if (out == INVALID_HANDLE_VALUE) // target file cannot be opened for writing, so delete it and create it again
                                    {
                                        // handles the situation when a Samba file must be overwritten:
                                        // the file has mode 440+different_owner and sits in a directory where the current user has write access
                                        // (deletion works, but direct overwrite does not (cannot open for writing) - workaround:
                                        //  delete and recreate the file)
                                        // (Samba can allow deleting read-only files, which enables deleting them,
                                        //  otherwise Windows cannot delete a read-only file and we cannot drop 
                                        //  the "read-only" attribute because the current user is not the owner)
                                        if (chAttr)
                                        {
                                            if (!THIN_VALIDATE_SCAN(&thin, op, dlgData, false))
                                            {
                                                if (THIN_SCAN_PROBE_ERROR(&thin))
                                                {
                                                    err = GetLastError();
                                                    if (THIN_SCAN_TERMINAL(&thin))
                                                    {
                                                        if (in != NULL && in != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(in));
                                                        return FALSE;
                                                    }
                                                    goto NORMAL_ERROR;
                                                }
                                                return ReturnCopyConflictChanged(in, dlgData);
                                            }
                                            SetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), attr);
                                        }
                                        targetCannotOpenForWrite = TRUE;
                                        continue;
                                    }

                                    canElevateOverwrite = false;
                                    // on target paths that support ADS also delete ADS on the target file (CREATE_ALWAYS should remove them, but on home W2K and XP they simply stay; no idea why, W2K and XP in VMWare delete ADS normally)
                                    if (script->TargetPathSupADS && !DeleteAllADS(out, op->TargetName))
                                    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                        if (thin.targetCreatedByBroker)
                                        {
                                            err = GetLastError();
                                            if (!thin.CloseScopedTarget(out) || !thin.DiscardTarget())
                                            {
                                                HANDLES(CloseHandle(in));
                                                return FALSE;
                                            }
                                            if (!err) err = ERROR_GEN_FAILURE;
                                            goto NORMAL_ERROR;
                                        }
#endif
                                        HANDLES(CloseHandle(out));
                                        out = INVALID_HANDLE_VALUE;
                                        if (chAttr)
                                        {
                                            if (!THIN_VALIDATE_SCAN(&thin, op, dlgData, false))
                                            {
                                                if (THIN_SCAN_PROBE_ERROR(&thin))
                                                {
                                                    err = GetLastError();
                                                    if (THIN_SCAN_TERMINAL(&thin))
                                                    {
                                                        if (in != NULL && in != INVALID_HANDLE_VALUE) HANDLES(CloseHandle(in));
                                                        return FALSE;
                                                    }
                                                    goto NORMAL_ERROR;
                                                }
                                                return ReturnCopyConflictChanged(in, dlgData);
                                            }
                                            SetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), attr);
                                        }
                                        targetCannotOpenForWrite = TRUE;
                                        continue;
                                    }

                                    // if we have not yet tested truncating the file to zero, obtain the new file size
                                    if (mustDeleteFileBeforeOverwrite == 0 /* need test */)
                                    {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                        if (thin.targetCreatedByBroker)
                                        {
                                            if (!thin.CloseScopedTarget(out))
                                            {
                                                HANDLES(CloseHandle(in));
                                                return FALSE;
                                            }
                                            out = thin.Open(Uac::ThinOpenKind::TargetReopenWrite, asyncPar->UseAsyncAlg != FALSE);
                                            if (out != INVALID_HANDLE_VALUE)
                                            {
                                                const DWORD openError = GetLastError();
                                                HANDLES_ADD_EX(__otQuiet, TRUE, __htFile, __hoCreateFile, out, openError, TRUE);
                                                SetLastError(openError);
                                            }
                                            else
                                            {
                                                err = GetLastError();
                                                if (!thin.DiscardTarget() || thin.terminal)
                                                {
                                                    HANDLES(CloseHandle(in));
                                                    return FALSE;
                                                }
                                                goto NORMAL_ERROR;
                                            }
                                        }
                                        else
#endif
                                        {
                                        HANDLES(CloseHandle(out));
                                        out = HANDLES_Q(CreateFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), access, 0, NULL, OPEN_ALWAYS, asyncPar->GetOverlappedFlag() | FILE_FLAG_SEQUENTIAL_SCAN, NULL));
                                        }
                                        if (out == INVALID_HANDLE_VALUE) // cannot reopen the target file we just opened, unlikely, try deleting and recreating it
                                        {
                                            targetCannotOpenForWrite = TRUE;
                                            continue;
                                        }
                                        CQuadWord newFileSize(0, 0); // file size after truncation
                                        newFileSize.LoDWord = GetFileSize(out, &newFileSize.HiDWord);
                                        if ((newFileSize.LoDWord != INVALID_FILE_SIZE || GetLastError() == NO_ERROR) && // we have the new size
                                            newFileSize == CQuadWord(0, 0))                                             // file really has 0 bytes
                                        {
                                            if (origFileSize != CQuadWord(0, 0))            // truncation can only be tested on a non-zero file
                                                mustDeleteFileBeforeOverwrite = 2; /* no */ // success (not a SNAP server - NSA drive, truncation does not work there)
                                        }
                                        else
                                        {
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
                                            if (thin.targetCreatedByBroker)
                                            {
                                                err = ERROR_WRITE_FAULT;
                                                if (!thin.CloseScopedTarget(out) || !thin.DiscardTarget())
                                                {
                                                    HANDLES(CloseHandle(in));
                                                    return FALSE;
                                                }
                                                goto NORMAL_ERROR;
                                            }
#endif
                                            HANDLES(CloseHandle(out));
                                            out = INVALID_HANDLE_VALUE;
                                            mustDeleteFileBeforeOverwrite = 1 /* yes */; // on error or when the size is non-zero, play it safe...
                                            continue;
                                        }
                                    }

                                    if (script->CopyAttrs || !lossEncryptionAttr && copyAsEncrypted)
                                    {
                                        encryptionNotSupported = FALSE;
                                        SetCompressAndEncryptedAttrs(op->TargetName, (!lossEncryptionAttr && copyAsEncrypted ? FILE_ATTRIBUTE_ENCRYPTED : 0) | (script->CopyAttrs ? (op->Attr & (FILE_ATTRIBUTE_COMPRESSED | (lossEncryptionAttr ? 0 : FILE_ATTRIBUTE_ENCRYPTED))) : 0),
                                                                     &out, script->CopyAttrs, &encryptionNotSupported, asyncPar, THIN_SCOPED_TARGET(&thin));
                                        if (encryptionNotSupported) // unable to apply the Encrypted attribute, ask the user what to do...
                                        {
                                            if (dlgData.FileOutLossEncrAll)
                                                lossEncryptionAttr = TRUE;
                                            else
                                            {
                                                WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                                if (*dlgData.CancelWorker)
                                                    goto CANCEL_ENCNOTSUP;

                                                if (dlgData.SkipAllFileOutLossEncr)
                                                    goto SKIP_ENCNOTSUP;

                                                int ret;
                                                ret = IDCANCEL;
                                                char* data[4];
                                                data[0] = (char*)&ret;
                                                data[1] = (char*)TRUE;
                                                data[2] = op->TargetName;
                                                data[3] = (char*)(INT_PTR)isMove;
                                                SendMessage(hProgressDlg, WM_USER_DIALOG, 12, (LPARAM)data);
                                                switch (ret)
                                                {
                                                case IDB_ALL:
                                                    dlgData.FileOutLossEncrAll = TRUE; // the break; is intentionally missing here
                                                case IDYES:
                                                    lossEncryptionAttr = TRUE;
                                                    break;

                                                case IDB_SKIPALL:
                                                    dlgData.SkipAllFileOutLossEncr = TRUE;
                                                case IDB_SKIP:
                                                    goto SKIP_ENCNOTSUP;

                                                case IDCANCEL:
                                                    goto CANCEL_ENCNOTSUP;
                                                }
                                            }
                                        }
                                    }
                                }
                                break;
                            }

                            goto COPY;
                        }
                        else // regular error
                        {
                        NORMAL_ERROR:

                            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                            if (*dlgData.CancelWorker)
                                goto CANCEL_OPEN2;

                            if (dlgData.SkipAllFileOpenOut)
                                goto SKIP_OPEN_OUT;

                            int ret;
                            ret = IDCANCEL;
                            std::wstring lockPath = WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL);
                            char* caption = LoadStr(errDeletingFile ? IDS_ERRORDELETINGFILE : IDS_ERROROPENINGFILE);
                            const DWORD encryption = op->Attr | (copyAsEncrypted ? FILE_ATTRIBUTE_ENCRYPTED : 0);
                            const bool efsUnsupported = !isMove && !errDeletingFile && Uac::IsEfsCopyFailure(encryption, err);
                            if (!efsUnsupported && IsLockRecoveryError(err))
                            {
                                CFileLockRecoveryDialogData data = { &ret, caption, op->TargetName,
                                                                    GetErrorText(err), lockPath.c_str() };
                                SendMessage(hProgressDlg, WM_USER_DIALOG, 13, (LPARAM)&data);
                            }
                            else
                            {
                                std::string message = efsUnsupported ? LoadStr(IDS_UAC_COPY_EFS_UNSUPPORTED) : GetErrorText(err);
                                char* data[4] = { (char*)&ret, caption, op->TargetName, message.data() };
                                SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                            }
                            switch (ret)
                            {
                            case IDRETRY:
                                if (in == INVALID_HANDLE_VALUE)
                                    goto COPY_AGAIN;
                                break;

                            case IDB_SKIPALL:
                                dlgData.SkipAllFileOpenOut = TRUE;
                            case IDB_SKIP:
                                goto SKIP_OPEN_OUT;

                            case IDCANCEL:
                                goto CANCEL_OPEN2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
        OPEN_IN_ERROR:

            DWORD err = GetLastError();
            if (invalidSrcName)
                err = ERROR_INVALID_NAME;
            if (asyncPar->Failed())
                err = ERROR_NOT_ENOUGH_MEMORY;                         // cannot create the synchronization event = lack of resources (will probably never happens, so we do not bother)
            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
                return FALSE;

#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
            if (thin.terminal)
                return FALSE;
#endif
            if (originalTransfer && !invalidTgtName && !dlgData.SkipAllFileOpenIn &&
                ((!copyAsEncrypted && err == ERROR_ACCESS_DENIED) ||
                 (!isMove && Uac::IsEncryptedCopyFile(op->Attr) && Uac::IsEfsCopyFailure(op->Attr, err))))
            {
                const auto outcome = !copyAsEncrypted
                    ? TryOverwriteDeniedSource(hProgressDlg, *op, *script, totalDone, dlgData, approvedOverwrite, err)
                    : SourceOverwriteResult::Unavailable;
                if (outcome == SourceOverwriteResult::Finished || outcome == SourceOverwriteResult::Cancelled)
                {
                    if (outcome == SourceOverwriteResult::Finished && isMove && skip)
                        *skip = TRUE; // Includes a requeued conflict; never retire the source here.
                    return outcome == SourceOverwriteResult::Finished;
                }
                if (outcome == SourceOverwriteResult::Skipped)
                    goto SKIP_OPEN_IN;
                BOOL success = FALSE;
                if (outcome == SourceOverwriteResult::Unavailable &&
                    TryTransferWithBroker(hProgressDlg, *op, *script, totalDone, dlgData, success, err))
                {
                    if (success && isMove && skip)
                        *skip = TRUE; // The broker already removed the source.
                    return success;
                }
            }

            if (dlgData.SkipAllFileOpenIn)
                goto SKIP_OPEN_IN;

            int ret;
            ret = IDCANCEL;
            {
                char* data[4];
                data[0] = (char*)&ret;
                std::string message = !isMove && Uac::IsEfsCopyFailure(op->Attr, err)
                                          ? LoadStr(IDS_UAC_COPY_EFS_UNSUPPORTED) : GetErrorText(err);
                data[1] = LoadStr(IDS_ERROROPENINGFILE);
                data[2] = op->SourceName;
                data[3] = message.data();
                SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
            }
            switch (ret)
            {
            case IDRETRY:
                break;

            case IDB_SKIPALL:
                dlgData.SkipAllFileOpenIn = TRUE;
            case IDB_SKIP:
            {
            SKIP_OPEN_IN:

                totalDone += op->Size;
                SetTFSandPSforSkippedFile(op, lastTransferredFileSize, script, totalDone);

                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                if (skip != NULL)
                    *skip = TRUE;
                return TRUE;
            }

            case IDCANCEL:
                return FALSE;
            }
        }
    }
}

static BOOL FinishMoveTreeFile(const COperation& op, HWND progress, COperations& script, CProgressDlgData& dialog,
                               const MoveTreeCopy& copied)
{
    const auto source = WorkerOperationPathW(op.SourceName, op.SourceNameW.c_str());
    for (;;)
    {
        WaitForSingleObject(dialog.WorkerNotSuspended, INFINITE);
        if (*dialog.CancelWorker)
            return FALSE;

        const auto* session = script.CopySource ? script.CopySource->Session.get() : nullptr;
        const DWORD error = !session || !session->IsOpen() ? ERROR_BROKEN_PIPE :
            copied.Source && copied.Target ? RetireTreeMoveSource(source, copied.Source->Identity, false, &*copied.Source) :
                                            ERROR_FILE_INVALID;
        if (!error)
            return TRUE;

        int answer = IDB_SKIP;
        if (!dialog.SkipAllDeleteErr)
        {
            answer = IDCANCEL;
            char* data[] = {reinterpret_cast<char*>(&answer), LoadStr(IDS_ERRORDELETINGFILE), op.SourceName,
                            GetErrorText(error)};
            SendMessage(progress, WM_USER_DIALOG, 0, reinterpret_cast<LPARAM>(data));
        }
        if (answer == IDRETRY)
            continue;
        if (answer == IDB_SKIPALL)
            dialog.SkipAllDeleteErr = TRUE;
        if (answer == IDB_SKIP || answer == IDB_SKIPALL)
        {
            OperationJournalRecord("move", op.SourceName, op.TargetName, "skipped");
            return TRUE;
        }
        return FALSE;
    }
}

BOOL DoMoveFile(COperation* op, HWND hProgressDlg, void* buffer,
                COperations* script, CQuadWord& totalDone, BOOL dir,
                DWORD clearReadonlyMask, BOOL* novellRenamePatch, BOOL lantasticCheck,
                int& mustDeleteFileBeforeOverwrite, int& allocWholeFileOnStart,
                CProgressDlgData& dlgData, BOOL copyADS, BOOL copyAsEncrypted,
                BOOL* setDirTimeAfterMove, CAsyncCopyParams*& asyncPar,
                BOOL ignInvalidName)
{
    if (script->CopyAttrs && copyAsEncrypted)
        TRACE_E("DoMoveFile(): unexpected parameter value: copyAsEncrypted is TRUE when script->CopyAttrs is TRUE!");

    // if the path ends with a space/dot, it is invalid and we must not move it,
    // MoveFile would trim the spaces/dots and move a different file or under a different name,
    // directories fare better: appending a backslash helps there, we block the move
    // only when a new directory name would be invalid (when moving under the old
    // name, 'ignInvalidName' is TRUE)
    BOOL invalidName = FileNameIsInvalid(op->SourceName, TRUE, dir) ||
                       FileNameIsInvalid(op->TargetName, TRUE, dir && ignInvalidName);

    // A directory merge must complete the original copy before retiring
    // its source, including when both trees are on the same volume.
    if (!dir && script->MoveTreeTransfer && (op->OpFlags & OPFL_UAC_TREE_ENTRY))
    {
        BOOL skip = FALSE;
        MoveTreeCopy copied;
        if (!DoCopyFile(op, hProgressDlg, buffer, script, totalDone, clearReadonlyMask, &skip,
                        lantasticCheck, mustDeleteFileBeforeOverwrite, allocWholeFileOnStart,
                        dlgData, copyADS, copyAsEncrypted, TRUE, asyncPar, nullptr, &copied))
            return FALSE;
        if (!skip)
            return FinishMoveTreeFile(*op, hProgressDlg, *script, dlgData, copied);
        OperationJournalRecord("move", op->SourceName, op->TargetName, "skipped");
        return TRUE;
    }

    // A listing-derived source cannot be reopened by the ordinary path, so the
    // worker routes it through the shared protected-transfer error handling.
    if (script->DeferredTransferTarget ||
        (!dir && (op->OpFlags & OPFL_UAC_TRANSFER_LISTED)))
        return DoCopyFile(op, hProgressDlg, buffer, script, totalDone, clearReadonlyMask, nullptr,
                          lantasticCheck, mustDeleteFileBeforeOverwrite, allocWholeFileOnStart,
                          dlgData, copyADS, copyAsEncrypted, TRUE, asyncPar);

    if (!copyAsEncrypted && !script->SameRootButDiffVolume && HasTheSameRootPath(op->SourceName, op->TargetName))
    {
        // if the path ends with a space or dot, we must append '\\', otherwise GetNamedSecurityInfo,
        // GetDirTime, SetFileAttributes, and MoveFile trim the spaces/dots and operate on a different path
        const char* sourceNameMvDir = op->SourceName;
        char sourceNameMvDirCopy[3 * MAX_PATH];
        MakeCopyWithBackslashIfNeeded(sourceNameMvDir, sourceNameMvDirCopy);
        const char* targetNameMvDir = op->TargetName;
        char targetNameMvDirCopy[3 * MAX_PATH];
        MakeCopyWithBackslashIfNeeded(targetNameMvDir, targetNameMvDirCopy);

        int autoRetryAttempts = 0;
        Uac::OverwriteApproval approvedMoveOverwrite{};
        CSrcSecurity srcSecurity;
        BOOL srcSecurityErr = FALSE;
        if (!invalidName && script->CopySecurity) // should we copy NTFS security permissions?
        {
            srcSecurity.SrcError = GetNamedSecurityInfo(sourceNameMvDir, SE_FILE_OBJECT,
                                                        DACL_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | OWNER_SECURITY_INFORMATION,
                                                        &srcSecurity.SrcOwner, &srcSecurity.SrcGroup, &srcSecurity.SrcDACL,
                                                        NULL, &srcSecurity.SrcSD);
            if (srcSecurity.SrcError != ERROR_SUCCESS) // failed to read security info from the source file -> nothing to apply on the target
            {
                srcSecurityErr = TRUE;
                WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                if (*dlgData.CancelWorker)
                    return FALSE;

                int ret;
                ret = IDCANCEL;
                if (dlgData.IgnoreAllCopyPermErr)
                    ret = IDB_IGNORE;
                else
                {
                    char* data[4];
                    data[0] = (char*)&ret;
                    data[1] = op->SourceName;
                    data[2] = op->TargetName;
                    data[3] = (char*)(DWORD_PTR)srcSecurity.SrcError;
                    SendMessage(hProgressDlg, WM_USER_DIALOG, 10, (LPARAM)data);
                }
                switch (ret)
                {
                case IDB_IGNOREALL:
                    dlgData.IgnoreAllCopyPermErr = TRUE; // the break; is intentionally missing here
                case IDB_IGNORE:
                    break;

                case IDCANCEL:
                    return FALSE;
                }
            }
        }
        FILETIME dirTimeModified;
        BOOL dirTimeModifiedIsValid = FALSE;
        if (!invalidName && dir && !*novellRenamePatch && *setDirTimeAfterMove != 2 /* no */) // the issue apparently does not apply to Novell Netware, so ignore it there (affects e.g. Samba)
            dirTimeModifiedIsValid = GetDirTime(sourceNameMvDir, &dirTimeModified);
        while (1)
        {
            BOOL moveSucceeded = FALSE;
            if (!invalidName && !*novellRenamePatch)
            {
                std::wstring sourceNameMvDirW = op->SourceNameWValid ? op->SourceNameW : SalMultiByteToWidePath(sourceNameMvDir, GetACP() == CP_UTF8 ? CP_UTF8 : CP_ACP);
                std::wstring targetNameMvDirW = op->TargetNameWValid ? op->TargetNameW : SalMultiByteToWidePath(targetNameMvDir, GetACP() == CP_UTF8 ? CP_UTF8 : CP_ACP);
                if (!sourceNameMvDirW.empty() && !targetNameMvDirW.empty())
                {
                    std::wstring sourceCmpW = SalPathRemoveExtendedPrefixW(sourceNameMvDirW.c_str());
                    std::wstring targetCmpW = SalPathRemoveExtendedPrefixW(targetNameMvDirW.c_str());
                    if ((op->OpFlags & OPFL_ALLOW_CASE_ONLY_RENAME) == 0 &&
                        CompareStringW(LOCALE_USER_DEFAULT, NORM_IGNORECASE, sourceCmpW.c_str(), -1, targetCmpW.c_str(), -1) == CSTR_EQUAL)
                        SetLastError(ERROR_ALREADY_EXISTS);
                    else
                    {
                        if (sourceNameMvDirW.length() >= MAX_PATH)
                            sourceNameMvDirW = SalPathAddExtendedPrefixW(sourceNameMvDirW.c_str());
                        if (targetNameMvDirW.length() >= MAX_PATH)
                            targetNameMvDirW = SalPathAddExtendedPrefixW(targetNameMvDirW.c_str());
                        if (dir && dlgData.ConflictDecisionInjected &&
                            !ValidateInjectedTargetIdentity(op, dlgData))
                        {
                            dlgData.ConflictTargetChanged = TRUE;
                            return TRUE;
                        }
                        moveSucceeded = MoveFileW(sourceNameMvDirW.c_str(), targetNameMvDirW.c_str());
                    }
                }
                else
                {
                    if (dir && dlgData.ConflictDecisionInjected && !ValidateInjectedTargetIdentity(op, dlgData))
                    {
                        dlgData.ConflictTargetChanged = TRUE;
                        return TRUE;
                    }
                    moveSucceeded = MoveFile(sourceNameMvDir, targetNameMvDir);
                }
            }
            if (moveSucceeded)
            {
                if (script->CopyAttrs && (op->Attr & FILE_ATTRIBUTE_ARCHIVE) == 0) // Archive attribute was not set, MoveFile turned it on, clear it again
                    SetFileAttributes(targetNameMvDir, op->Attr);                  // leave without handling or retry, not important (it normally toggles chaotically)

            OPERATION_DONE:

                if (script->CopyAttrs) // check whether the source file attributes were preserved
                {
                    DWORD curAttrs;
                    curAttrs = SalGetFileAttributes(targetNameMvDir);
                    if (curAttrs == INVALID_FILE_ATTRIBUTES || (curAttrs & DISPLAYED_ATTRIBUTES) != (op->Attr & DISPLAYED_ATTRIBUTES))
                    {                                                              // attributes probably were not preserved, warn the user
                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                        if (*dlgData.CancelWorker)
                            goto MOVE_ERROR_2;

                        int ret;
                        ret = IDCANCEL;
                        if (dlgData.IgnoreAllSetAttrsErr)
                            ret = IDB_IGNORE;
                        else
                        {
                            char* data[4];
                            data[0] = (char*)&ret;
                            data[1] = op->TargetName;
                            data[2] = (char*)(DWORD_PTR)(op->Attr & DISPLAYED_ATTRIBUTES);
                            data[3] = (char*)(DWORD_PTR)(curAttrs == INVALID_FILE_ATTRIBUTES ? 0 : (curAttrs & DISPLAYED_ATTRIBUTES));
                            SendMessage(hProgressDlg, WM_USER_DIALOG, 9, (LPARAM)data);
                        }
                        switch (ret)
                        {
                        case IDB_IGNOREALL:
                            dlgData.IgnoreAllSetAttrsErr = TRUE; // the break; is intentionally missing here
                        case IDB_IGNORE:
                            break;

                        case IDCANCEL:
                        {
                        MOVE_ERROR_2:

                            return FALSE; // the file was moved to the target + cancel occurred; but we would rather not move it back, nobody should mind much
                        }
                        }
                    }
                }

                if (script->CopySecurity && !srcSecurityErr) // should we copy NTFS security permissions?
                {
                    DWORD err;
                    if (!DoCopySecurity(sourceNameMvDir, targetNameMvDir, &err, &srcSecurity))
                    {
                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                        if (*dlgData.CancelWorker)
                            goto MOVE_ERROR_2;

                        int ret;
                        ret = IDCANCEL;
                        if (dlgData.IgnoreAllCopyPermErr)
                            ret = IDB_IGNORE;
                        else
                        {
                            char* data[4];
                            data[0] = (char*)&ret;
                            data[1] = op->SourceName;
                            data[2] = op->TargetName;
                            data[3] = (char*)(DWORD_PTR)err;
                            SendMessage(hProgressDlg, WM_USER_DIALOG, 10, (LPARAM)data);
                        }
                        switch (ret)
                        {
                        case IDB_IGNOREALL:
                            dlgData.IgnoreAllCopyPermErr = TRUE; // the break; is intentionally missing here
                        case IDB_IGNORE:
                            break;

                        case IDCANCEL:
                            goto MOVE_ERROR_2;
                        }
                    }
                }

                if (dir && dirTimeModifiedIsValid && *setDirTimeAfterMove != 2 /* no */)
                {
                    FILETIME movedDirTimeModified;
                    if (GetDirTime(targetNameMvDir, &movedDirTimeModified))
                    {
                        if (CompareFileTime(&dirTimeModified, &movedDirTimeModified) == 0)
                        {
                            if (*setDirTimeAfterMove == 0 /* need test */)
                                *setDirTimeAfterMove = 2 /* no */;
                        }
                        else
                        {
                            if (*setDirTimeAfterMove == 0 /* need test */)
                                *setDirTimeAfterMove = 1 /* yes */;
                            DoCopyDirTime(hProgressDlg, targetNameMvDir, &dirTimeModified, dlgData, TRUE); // ignore any failure, this is just a hack (we already ignore time read errors from the directory); MoveFile should not change times
                        }
                    }
                }

                script->AddBytesToSpeedMetersAndTFSandPS((DWORD)op->Size.Value, TRUE, 0, NULL, MAX_OP_FILESIZE);

                totalDone += op->Size;
                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                return TRUE;
            }
            else
            {
                DWORD err = GetLastError();
                if (invalidName)
                    err = ERROR_INVALID_NAME;
                bool elevatedAttemptFailed = false;
                if (script->MoveBatchSession)
                {
                    if (err == ERROR_ACCESS_DENIED && op->SelectedMoveIndex >= 0 &&
                        !invalidName && !*novellRenamePatch && !dlgData.SkipAllMoveErrors &&
                        ProbeLocalElevationAccess(script->MoveBatchTargetDirectory,
                            dir ? FILE_ADD_SUBDIRECTORY : FILE_ADD_FILE, true) == ERROR_ACCESS_DENIED)
                    {
                        const auto index = static_cast<size_t>(op->SelectedMoveIndex);
                        DWORD transferError = ERROR_FILE_INVALID;
                        BOOL success = FALSE;
                        if (index < script->MoveBatchRequests.size() &&
                            ExecuteWorkerTransfer(hProgressDlg, *op, *script, totalDone, dlgData, success,
                                                  *script->MoveBatchRequests[index], transferError, true))
                            return success;
                        if (transferError)
                        {
                            elevatedAttemptFailed = true;
                            err = transferError;
                        }
                    }
                    // A planned move is one existing object into an absent
                    // destination. A later collision stays in Retry / Skip.
                    goto NORMAL_ERROR;
                }
                if (!dir && !invalidName && !*novellRenamePatch && !dlgData.SkipAllMoveErrors &&
                    (err == ERROR_ACCESS_DENIED ||
                     ((err == ERROR_FILE_EXISTS || err == ERROR_ALREADY_EXISTS) && op->TargetNameWValid && op->SourceNameWValid &&
                      (ProbeLocalElevationAccess(op->TargetNameW, DELETE, false) == ERROR_ACCESS_DENIED ||
                       ProbeLocalElevationAccess(op->SourceNameW, DELETE, false) == ERROR_ACCESS_DENIED))))
                {
                    const auto outcome = TryOverwriteDeniedSource(hProgressDlg, *op, *script, totalDone, dlgData,
                                                                   approvedMoveOverwrite, err, true);
                    if (outcome == SourceOverwriteResult::Finished || outcome == SourceOverwriteResult::Cancelled)
                        return outcome == SourceOverwriteResult::Finished;
                    if (outcome == SourceOverwriteResult::Skipped)
                        goto SKIP_OPEN;
                    if (outcome == SourceOverwriteResult::Failed)
                    {
                        elevatedAttemptFailed = true;
                        goto NORMAL_ERROR;
                    }
                }
                // Retry an eligible denied move through the scoped helper,
                // retaining the worker's cancellation and Skip All decisions.
                if (err == ERROR_ACCESS_DENIED && !invalidName && !*novellRenamePatch && !dlgData.SkipAllMoveErrors)
                {
                    DWORD transferError = ERROR_SUCCESS;
                    BOOL success = FALSE;
                    const bool sourceCanMove = (op->OpFlags & OPFL_UAC_TRANSFER_ELIGIBLE) && op->SourceNameWValid &&
                        ProbeLocalElevationAccess(op->SourceNameW, DELETE, dir != FALSE) == ERROR_SUCCESS;
                    if (TryTransferWithBroker(hProgressDlg, *op, *script, totalDone, dlgData, success, transferError,
                                              nullptr, sourceCanMove))
                        return success;
                    if (transferError)
                    {
                        elevatedAttemptFailed = true;
                        err = transferError;
                        goto NORMAL_ERROR;
                    }
                }
                // Novell patch - before calling MoveFile we need to drop the read-only attribute
                if (!invalidName && *novellRenamePatch || err == ERROR_ACCESS_DENIED)
                {
                    DWORD attr = SalGetFileAttributes(sourceNameMvDir);
                    BOOL setAttr = ClearReadOnlyAttr(sourceNameMvDir, attr);
                    if (MoveFile(sourceNameMvDir, targetNameMvDir))
                    {
                        if (!*novellRenamePatch)
                            *novellRenamePatch = TRUE; // the next operations will go straight through here
                        if (setAttr || script->CopyAttrs && (attr & FILE_ATTRIBUTE_ARCHIVE) == 0)
                            SetFileAttributes(targetNameMvDir, attr);

                        goto OPERATION_DONE;
                    }
                    err = GetLastError();
                    if (setAttr)
                        SetFileAttributes(sourceNameMvDir, attr);
                }

                if (StrICmp(op->SourceName, op->TargetName) != 0 && // provided this is not just a change of case
                    (err == ERROR_FILE_EXISTS ||                    // verify whether this is only overwriting the DOS name of the file/directory
                     err == ERROR_ALREADY_EXISTS) &&
                    targetNameMvDir == op->TargetName) // no invalid names are allowed here
                {
                    WIN32_FIND_DATA findData;
                    HANDLE find = HANDLES_Q(FindFirstFile(op->TargetName, &findData));
                    if (find != INVALID_HANDLE_VALUE)
                    {
                        HANDLES(FindClose(find));
                        const char* tgtName = SalPathFindFileName(op->TargetName);
                        if (StrICmp(tgtName, findData.cAlternateFileName) == 0 && // match only on the DOS name
                            StrICmp(tgtName, findData.cFileName) != 0)            // (the full name is different)
                        {
                            // rename ("tidy up") the file/directory with the conflicting DOS name to a temporary 8.3 name (does not need an extra DOS name)
                            char tmpName[MAX_PATH + 20];
                            lstrcpyn(tmpName, op->TargetName, MAX_PATH);
                            CutDirectory(tmpName);
                            SalPathAddBackslash(tmpName, MAX_PATH + 20);
                            char* tmpNamePart = tmpName + strlen(tmpName);
                            char origFullName[MAX_PATH];
                            if (SalPathAppend(tmpName, findData.cFileName, MAX_PATH))
                            {
                                strcpy(origFullName, tmpName);
                                DWORD num = (GetTickCount() / 10) % 0xFFF;
                                DWORD origFullNameAttr = SalGetFileAttributes(origFullName);
                                while (1)
                                {
                                    sprintf(tmpNamePart, "sal%03X", num++);
                                    if (SalMoveFile(origFullName, tmpName))
                                        break;
                                    DWORD e = GetLastError();
                                    if (e != ERROR_FILE_EXISTS && e != ERROR_ALREADY_EXISTS)
                                    {
                                        tmpName[0] = 0;
                                        break;
                                    }
                                }
                                if (tmpName[0] != 0) // if we managed to "tidy up" the conflicting file/directory, try moving it again
                                {                    // then restore the original name of the "tidied" file/directory
                                    BOOL moveDone = SalMoveFile(sourceNameMvDir, op->TargetName);
                                    if (script->CopyAttrs && (op->Attr & FILE_ATTRIBUTE_ARCHIVE) == 0) // the Archive attribute was not set; MoveFile turned it on, clear it again
                                        SetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), op->Attr);                   // leave without handling or retry, not important (it normally toggles chaotically)
                                    if (!SalMoveFile(tmpName, origFullName))
                                    { // this apparently can happen; inexplicably, Windows creates a file named origFullName instead of op->TargetName (the DOS name)
                                        TRACE_I("DoMoveFile(): Unexpected situation: unable to rename file/dir from tmp-name to original long file name! " << origFullName);
                                        if (moveDone)
                                        {
                                            if (SalMoveFile(op->TargetName, sourceNameMvDir))
                                                moveDone = FALSE;
                                            if (!SalMoveFile(tmpName, origFullName))
                                                TRACE_E("DoMoveFile(): Fatal unexpected situation: unable to rename file/dir from tmp-name to original long file name! " << origFullName);
                                        }
                                    }
                                    else
                                    {
                                        if ((origFullNameAttr & FILE_ATTRIBUTE_ARCHIVE) == 0)
                                            SetFileAttributes(origFullName, origFullNameAttr); // leave without handling or retry, not important (it normally toggles chaotically)
                                    }

                                    if (moveDone)
                                        goto OPERATION_DONE;
                                }
                            }
                            else
                                TRACE_E("DoMoveFile(): Original full file/dir name is too long, unable to bypass only-dos-name-overwrite problem!");
                        }
                    }
                }

                if ((err == ERROR_ALREADY_EXISTS || // theoretically can happen for directories; prevent that (overwrite prompt is only for files)
                     err == ERROR_FILE_EXISTS) &&
                    !dir && StrICmp(op->SourceName, op->TargetName) != 0 &&
                    sourceNameMvDir == op->SourceName && targetNameMvDir == op->TargetName) // no invalid names allowed here (files only, and their names are validated)
                {
                    HANDLE in, out;
                    in = HANDLES_Q(CreateFileW(WorkerOperationPathW(op->SourceName, op->SourceNameWValid ? op->SourceNameW.c_str() : NULL).c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL));
                    if (in == INVALID_HANDLE_VALUE)
                    {
                        err = GetLastError();
                        goto NORMAL_ERROR;
                    }
                    out = HANDLES_Q(CreateFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL));
                    if (out == INVALID_HANDLE_VALUE)
                    {
                        err = GetLastError();
                        HANDLES(CloseHandle(in));
                        goto NORMAL_ERROR;
                    }

                    if (!dlgData.OverwriteAll && (dlgData.CnfrmFileOver || script->OverwriteOlder))
                    {
                        char sAttr[101], tAttr[101];
                        BOOL getTimeFailed;
                        getTimeFailed = FALSE;
                        FILETIME sFileTime, tFileTime;
                        GetFileOverwriteInfo(sAttr, _countof(sAttr), in, op->SourceName, &sFileTime, &getTimeFailed);
                        GetFileOverwriteInfo(tAttr, _countof(tAttr), out, op->TargetName, &tFileTime, &getTimeFailed);
                        HANDLES(CloseHandle(in));
                        HANDLES(CloseHandle(out));

                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                        if (*dlgData.CancelWorker)
                            goto CANCEL_OPEN;

                        if (dir)
                            TRACE_E("Error in script.");

                        if (dlgData.SkipAllOverwrite)
                            goto SKIP_OPEN;

                        int ret;
                        ret = IDCANCEL;

                        if (!getTimeFailed && script->OverwriteOlder) // option from the Copy/Move dialog
                        {
                            // trim timestamps to seconds (different file systems store times with different precision, leading to "differences" even between "matching" times)
                            *(unsigned __int64*)&sFileTime = *(unsigned __int64*)&sFileTime - (*(unsigned __int64*)&sFileTime % 10000000);
                            *(unsigned __int64*)&tFileTime = *(unsigned __int64*)&tFileTime - (*(unsigned __int64*)&tFileTime % 10000000);

                            if (CompareFileTime(&sFileTime, &tFileTime) > 0)
                                ret = IDYES; // older ones should be overwritten without asking
                            else
                                ret = IDB_SKIP; // skip the other existing ones
                        }
                        else
                        {
                            // display the prompt
                            char* data[5];
                            data[0] = (char*)&ret;
                            data[1] = op->TargetName;
                            data[2] = tAttr;
                            data[3] = op->SourceName;
                            data[4] = sAttr;
                            SendMessage(hProgressDlg, WM_USER_DIALOG, 1, (LPARAM)data);
                        }
                        switch (ret)
                        {
                        case IDB_ALL:
                            dlgData.OverwriteAll = TRUE;
                        case IDYES:
                            break;

                        case IDB_SKIPALL:
                            dlgData.SkipAllOverwrite = TRUE;
                        case IDB_SKIP:
                        {
                        SKIP_OPEN:

                            totalDone += op->Size;
                            script->SetProgressSize(totalDone);
                            SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                            return TRUE;
                        }

                        case IDCANCEL:
                        {
                        CANCEL_OPEN:

                            return FALSE;
                        }
                        }
                    }
                    else
                    {
                        HANDLES(CloseHandle(in));
                        if (dlgData.ConflictDecisionInjected && dlgData.InjectedConflictType == cmctFileExists &&
                            dlgData.InjectedTargetIdentityValid)
                        {
                            BY_HANDLE_FILE_INFORMATION openedInfo;
                            if (!GetFileInformationByHandle(out, &openedInfo) ||
                                openedInfo.dwVolumeSerialNumber != dlgData.InjectedTargetVolumeSerial ||
                                (((ULONGLONG)openedInfo.nFileIndexHigh << 32) | openedInfo.nFileIndexLow) != dlgData.InjectedTargetFileIndex)
                            {
                                HANDLES(CloseHandle(out));
                                dlgData.ConflictTargetChanged = TRUE;
                                return TRUE;
                            }
                        }
                        HANDLES(CloseHandle(out));
                    }

                    DWORD attr = GetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str());
                    if (attr != INVALID_FILE_ATTRIBUTES && (attr & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)))
                    {
                        if (!dlgData.OverwriteHiddenAll && dlgData.CnfrmSHFileOver) // ignore script->OverwriteOlder here; user wants to see that this is a SYSTEM or HIDDEN file even with the option enabled
                        {
                            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                            if (*dlgData.CancelWorker)
                                goto CANCEL_OPEN;

                            if (dir)
                                TRACE_E("Error in script.");

                            if (dlgData.SkipAllSystemOrHidden)
                                goto SKIP_OPEN;

                            int ret = IDCANCEL;
                            char* data[4];
                            data[0] = (char*)&ret;
                            data[1] = LoadStr(IDS_CONFIRMFILEOVERWRITING);
                            data[2] = op->TargetName;
                            data[3] = LoadStr(IDS_WANTOVERWRITESHFILE);
                            SendMessage(hProgressDlg, WM_USER_DIALOG, 2, (LPARAM)data);
                            switch (ret)
                            {
                            case IDB_ALL:
                                dlgData.OverwriteHiddenAll = TRUE;
                            case IDYES:
                                break;

                            case IDB_SKIPALL:
                                dlgData.SkipAllSystemOrHidden = TRUE;
                            case IDB_SKIP:
                                goto SKIP_OPEN;

                            case IDCANCEL:
                                goto CANCEL_OPEN;
                            }
                            attr = GetFileAttributesW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()); // may also fail (returns INVALID_FILE_ATTRIBUTES)
                        }
                    }

                    if (!ValidateInjectedTargetIdentity(op, dlgData))
                    {
                        dlgData.ConflictTargetChanged = TRUE;
                        return TRUE;
                    }
                    Uac::PreparedTransfer moveOverwrite;
                    if (PrepareWorkerOverwrite(*op, *script, dlgData, moveOverwrite))
                        approvedMoveOverwrite = moveOverwrite.Approval();
                    WorkerClearReadOnlyW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL), attr); // make sure it can be deleted ...
                    while (1)
                    {
                        if (!ValidateInjectedTargetIdentity(op, dlgData))
                        {
                            dlgData.ConflictTargetChanged = TRUE;
                            return TRUE;
                        }
                        if (DeleteFileW(WorkerOperationPathW(op->TargetName, op->TargetNameWValid ? op->TargetNameW.c_str() : NULL).c_str()))
                            break;
                        else
                        {
                            DWORD err2 = GetLastError();
                            if (err2 == ERROR_ACCESS_DENIED && !dlgData.SkipAllOverwriteErr)
                            {
                                const auto outcome = TryOverwriteDeniedSource(hProgressDlg, *op, *script, totalDone, dlgData,
                                                                               approvedMoveOverwrite, err2, true);
                                if (outcome == SourceOverwriteResult::Finished || outcome == SourceOverwriteResult::Cancelled)
                                    return outcome == SourceOverwriteResult::Finished;
                                if (outcome == SourceOverwriteResult::Skipped)
                                    goto SKIP_OVERWRITE_ERROR;
                                if (outcome == SourceOverwriteResult::Failed)
                                    elevatedAttemptFailed = true;
                            }
                            if (err2 == ERROR_FILE_NOT_FOUND)
                                break; // if the user already deleted the file manually, everything is fine

                            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                            if (*dlgData.CancelWorker)
                                return FALSE;

                            if (dir)
                                TRACE_E("Error in script.");

                            if (dlgData.SkipAllOverwriteErr)
                                goto SKIP_OVERWRITE_ERROR;

                            int ret;
                            ret = IDCANCEL;
                            char* data[4];
                            data[0] = (char*)&ret;
                            data[1] = LoadStr(IDS_ERROROVERWRITINGFILE);
                            data[2] = op->TargetName;
                            data[3] = GetErrorText(err2);
                            SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                            switch (ret)
                            {
                            case IDRETRY:
                                break;

                            case IDB_SKIPALL:
                                dlgData.SkipAllOverwriteErr = TRUE;
                            case IDB_SKIP:
                            {
                            SKIP_OVERWRITE_ERROR:

                                totalDone += op->Size;
                                script->SetProgressSize(totalDone);
                                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                                return TRUE;
                            }

                            case IDCANCEL:
                                return FALSE;
                            }
                        }
                    }
                }
                else
                {
                NORMAL_ERROR:

                    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                    if (*dlgData.CancelWorker)
                        return FALSE;

                    if (dlgData.SkipAllMoveErrors)
                        goto SKIP_MOVE_ERROR;

                    if (!elevatedAttemptFailed && err == ERROR_SHARING_VIOLATION && ++autoRetryAttempts <= 2)
                    {               // auto-retry added to handle move errors while directory icons are being read (SHGetFileInfo running in parallel with MoveFile)
                        Sleep(100); // wait a moment before the next attempt
                    }
                    else
                    {
                        int ret;
                        ret = IDCANCEL;
                        char* data[4];
                        data[0] = (char*)&ret;
                        data[1] = op->SourceName;
                        data[2] = op->TargetName;
                        data[3] = GetErrorText(err);
                        SendMessage(hProgressDlg, WM_USER_DIALOG, dir ? 4 : 3, (LPARAM)data);
                        switch (ret)
                        {
                        case IDRETRY:
                            break;

                        case IDB_SKIPALL:
                            dlgData.SkipAllMoveErrors = TRUE;
                        case IDB_SKIP:
                        {
                        SKIP_MOVE_ERROR:

                            totalDone += op->Size;
                            script->SetProgressSize(totalDone);
                            SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                            return TRUE;
                        }

                        case IDCANCEL:
                            return FALSE;
                        }
                    }
                }
            }
        }
    }
    else
    {
        if (dir)
        {
            TRACE_E("Error in script.");
            return FALSE;
        }

        if (!copyAsEncrypted && (op->Attr & FILE_ATTRIBUTE_READONLY) && op->SourceNameWValid &&
            ProbeLocalElevationAccess(op->SourceNameW, DELETE | FILE_WRITE_ATTRIBUTES, false) == ERROR_ACCESS_DENIED &&
            !dlgData.SkipAllMoveErrors)
        {
            DWORD error = ERROR_ACCESS_DENIED;
            Uac::OverwriteApproval approval{};
            const auto outcome = TryOverwriteDeniedSource(hProgressDlg, *op, *script, totalDone, dlgData, approval, error);
            if (outcome == SourceOverwriteResult::Finished || outcome == SourceOverwriteResult::Cancelled)
                return outcome == SourceOverwriteResult::Finished;
            BOOL success = FALSE;
            if (outcome == SourceOverwriteResult::Unavailable &&
                TryTransferWithBroker(hProgressDlg, *op, *script, totalDone, dlgData, success, error))
                return success;
            if (outcome != SourceOverwriteResult::Unavailable)
            {
                if (outcome == SourceOverwriteResult::Skipped)
                {
                    totalDone += op->Size;
                    script->SetProgressSize(totalDone);
                    SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                    return TRUE;
                }
                // An attempted transaction must never fall through to an ordinary
                // copy followed by deletion of an unverified source.
                SendMessage(hProgressDlg, WM_USER_DIALOG, WORKER_DIALOG_UAC_TRANSFER_UNKNOWN, TRUE);
                return FALSE;
            }
        }
        BOOL skip;
        MoveCopyReceipt receipt;
        const bool capture = (op->OpFlags & OPFL_UAC_TRANSFER_ELIGIBLE) && !script->CopyAttrs && !script->CopySecurity &&
                             !copyADS && !copyAsEncrypted &&
                             !(op->OpFlags & (OPFL_SRCPATH_IS_NET | OPFL_TGTPATH_IS_NET)) &&
                             op->SourceNameWValid && op->TargetNameWValid && Uac::IsPlainDeleteFile(op->Attr) &&
                             op->FileSize.Value <= Uac::maxCrossVolumeMoveBytes;
        BOOL notError = DoCopyFile(op, hProgressDlg, buffer, script, totalDone,
                                   clearReadonlyMask, &skip, lantasticCheck,
                                   mustDeleteFileBeforeOverwrite, allocWholeFileOnStart,
                                   dlgData, copyADS, copyAsEncrypted, TRUE, asyncPar, capture ? &receipt : nullptr);
        if (notError && !skip) // still need to clean up the file from the source
        {
            // A cross-volume move keeps the source until the destination has the
            // same size. An incomplete destination is not a successful move.
            if (!CrossVolumeDestinationMatches(op))
            {
                OperationJournalRecord("move", op->SourceName, op->TargetName, "failed");
                int mismatchAnswer = IDCANCEL;
                char* mismatch[4];
                mismatch[0] = (char*)&mismatchAnswer;
                mismatch[1] = LoadStr(IDS_OPJOURNAL_DEST_TITLE);
                mismatch[2] = op->TargetName;
                mismatch[3] = LoadStr(IDS_OPJOURNAL_DEST_MISMATCH);
                SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)mismatch);
                return FALSE;
            }
            OperationJournalRecord("move", op->SourceName, op->TargetName, "copied");
            const auto sourcePath = WorkerOperationPathW(op->SourceName, op->SourceNameWValid ? op->SourceNameW.c_str() : NULL);
            const bool verified = receipt.captured && receipt.source.serial != receipt.target.serial;
            // Overwrite Older did not previously use the receipt on the local
            // path. Preserve that path and use the receipt only after denial.
            const bool verifyLocalDeletion = verified && !script->OverwriteOlder;
            if (!verifyLocalDeletion)
                WorkerClearReadOnlyW(sourcePath);
            bool protectedCompletion = false;
            bool sourceRemoved = false;
            while (1)
            {
                DWORD err = ERROR_ACCESS_DENIED;
                if (!protectedCompletion)
                {
                    if (verifyLocalDeletion)
                        err = Uac::DeleteCopiedMoveSource(sourcePath, WorkerOperationPathW(op->TargetName, op->TargetNameW.c_str()),
                                                            receipt.source, receipt.target);
                    else
                        err = DeleteFileW(sourcePath.c_str()) ? ERROR_SUCCESS : GetLastError();
                    if (!err)
                    {
                        sourceRemoved = true;
                        break;
                    }
                }
                {
                    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                    if (*dlgData.CancelWorker)
                        return FALSE;

                    if (dlgData.SkipAllDeleteErr)
                        return TRUE;

                    if (err == ERROR_ACCESS_DENIED && receipt.captured)
                    {
                        Uac::PreparedTransfer request;
                        if (request.PrepareMoveCompletion(op->SourceNameW, op->TargetNameW, op->FileSize.Value,
                                                          receipt.source, receipt.target))
                        {
                            // A retry must recheck both files. Do not delete a name
                            // that might now refer to a different source.
                            protectedCompletion = true;
                            BOOL success = FALSE;
                            if (ExecuteWorkerTransfer(hProgressDlg, *op, *script, totalDone, dlgData, success, request, err))
                                return success;
                        }
                        else if (protectedCompletion || receipt.source.serial != receipt.target.serial)
                            err = ERROR_FILE_INVALID;
                    }
                    if (err == ERROR_FILE_INVALID && verified)
                    {
                        SendMessage(hProgressDlg, WM_USER_DIALOG, WORKER_DIALOG_UAC_TRANSFER_UNKNOWN, TRUE);
                        return FALSE;
                    }
                    int ret = IDCANCEL;
                    char* data[4];
                    data[0] = (char*)&ret;
                    data[1] = LoadStr(IDS_ERRORDELETINGFILE);
                    data[2] = op->SourceName;
                    data[3] = GetErrorText(err);
                    SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                    switch (ret)
                    {
                    case IDRETRY:
                        break;
                    case IDB_SKIPALL:
                        dlgData.SkipAllDeleteErr = TRUE;
                    case IDB_SKIP:
                        return TRUE;
                    case IDCANCEL:
                        return FALSE;
                    }
                }
            }
            if (sourceRemoved)
                OperationJournalRecord("move", op->SourceName, op->TargetName, "committed");
        }
        return notError;
    }
}

static bool TryDeleteVerifiedLeaf(HWND progress, const COperation& op, COperations& script,
                                  CProgressDlgData& dlgData, BOOL& success, bool* nonEmptyDirectory = nullptr,
                                  bool accessDenied = false);

enum class FileDeleteDecision { Proceed, Skip, Cancel };

static FileDeleteDecision ConfirmDeleteFileAttributes(HWND progress, char* name, DWORD attr,
                                                       CProgressDlgData& dlgData)
{
    if (!(attr & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) ||
        dlgData.DeleteHiddenAll || !dlgData.CnfrmSHFileDel)
        return FileDeleteDecision::Proceed;
    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE);
    if (*dlgData.CancelWorker)
        return FileDeleteDecision::Cancel;
    if (dlgData.SkipAllSystemOrHidden)
        return FileDeleteDecision::Skip;
    int result = IDCANCEL;
    char* data[4] = {reinterpret_cast<char*>(&result), LoadStr(IDS_CONFIRMSHFILEDELETE),
                     name, LoadStr(IDS_DELETESHFILE)};
    SendMessage(progress, WM_USER_DIALOG, 2, reinterpret_cast<LPARAM>(data));
    switch (result)
    {
    case IDB_ALL:
        dlgData.DeleteHiddenAll = TRUE;
        return FileDeleteDecision::Proceed;
    case IDYES:
        return FileDeleteDecision::Proceed;
    case IDB_SKIPALL:
        dlgData.SkipAllSystemOrHidden = TRUE;
        return FileDeleteDecision::Skip;
    case IDB_SKIP:
        return FileDeleteDecision::Skip;
    default:
        return FileDeleteDecision::Cancel;
    }
}

BOOL DoDeleteFile(HWND hProgressDlg, char* name, const CQuadWord& size, COperations* script,
                  CQuadWord& totalDone, DWORD attr, CProgressDlgData& dlgData, const wchar_t* exactName,
                  const COperation* branchRow = nullptr)
{
    // if the path ends with a space/dot it is invalid and we must not delete it,
    // DeleteFile would trim the spaces/dots and remove a different file
    BOOL invalidName = FileNameIsInvalid(name, TRUE);

    std::wstring nameW = WorkerOperationPathW(name, exactName);
    DWORD err;
    while (1)
    {
        if (!invalidName)
        {
            switch (ConfirmDeleteFileAttributes(hProgressDlg, name, attr, dlgData))
            {
            case FileDeleteDecision::Skip: goto SKIP_DELETE;
            case FileDeleteDecision::Cancel: return FALSE;
            case FileDeleteDecision::Proceed: break;
            }
            WorkerClearReadOnlyW(nameW, attr); // ensure it can be deleted

            err = ERROR_SUCCESS;
            BOOL useRecycleBin = TRUE; // Unknown configuration must never imply permanent deletion.
            switch (dlgData.UseRecycleBin)
            {
            case 0:
                useRecycleBin = script->CanUseRecycleBin && script->InvertRecycleBin;
                break;
            case 1:
                useRecycleBin = script->CanUseRecycleBin && !script->InvertRecycleBin;
                break;
            case 2:
            {
                if (!script->CanUseRecycleBin || script->InvertRecycleBin)
                    useRecycleBin = FALSE;
                else
                {
                    const char* fileName = strrchr(name, '\\');
                    if (fileName != NULL) // "always true"
                    {
                        fileName++;
                        int tmpLen = lstrlen(fileName);
                        const char* ext = fileName + tmpLen;
                        //            while (ext > fileName && *ext != '.') ext--;
                        while (--ext >= fileName && *ext != '.')
                            ;
                        //            if (ext == fileName)   // ".cvspass" is treated as an extension in Windows ...
                        if (ext < fileName)
                            ext = fileName + tmpLen;
                        else
                            ext++;
                        useRecycleBin = dlgData.AgreeRecycleMasks(fileName, ext);
                    }
                    else
                    {
                        useRecycleBin = TRUE; // choose the safe option on error and delete via the Recycle Bin
                        TRACE_E("DoDeleteFile(): unexpected situation: filename does not contain backslash: " << name);
                    }
                }
                break;
            }
            }
            // Recycle through the Shell so it uses the caller's bin; only the
            // permanent-delete branch may retry an eligible denied item through the broker.
            if (useRecycleBin)
            {
                CShellExecuteWnd shellExecuteWnd;
                const HWND owner = shellExecuteWnd.Create(hProgressDlg, "SEW: DoDeleteFile");
                err = RecycleOperationFileW(owner, WorkerOperationPathW(name, exactName));
            }
            else
            {
                if (DeleteFileW(nameW.c_str()) == 0)
                {
                    err = GetLastError();
                    BOOL verifiedOrSkipped = FALSE;
                    if (err == ERROR_ACCESS_DENIED && branchRow &&
                        TryDeleteVerifiedLeaf(hProgressDlg, *branchRow, *script, dlgData, verifiedOrSkipped, nullptr, true))
                    {
                        if (!verifiedOrSkipped)
                            return FALSE;
                        err = ERROR_SUCCESS;
                    }
                }
            }
        }
        else
        {
            err = ERROR_INVALID_NAME;
        }
        if (err == ERROR_SUCCESS)
        {
            totalDone += size;
            SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
            return TRUE;
        }
        else
        {
            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
                return FALSE;

            if (dlgData.SkipAllDeleteErr)
                goto SKIP_DELETE;

            int ret;
            ret = IDCANCEL;
            if (IsLockRecoveryError(err))
            {
                CFileLockRecoveryDialogData data = { &ret, LoadStr(IDS_ERRORDELETINGFILE), name,
                                                    GetErrorText(err), nameW.c_str() };
                SendMessage(hProgressDlg, WM_USER_DIALOG, 13, (LPARAM)&data);
            }
            else
            {
                char* data[4] = { (char*)&ret, LoadStr(IDS_ERRORDELETINGFILE), name, GetErrorText(err) };
                SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
            }
            switch (ret)
            {
            case IDRETRY:
                break;

            case IDB_SKIPALL:
                dlgData.SkipAllDeleteErr = TRUE;
            case IDB_SKIP:
            {
            SKIP_DELETE:

                totalDone += size;
                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                return TRUE;
            }

            case IDCANCEL:
                return FALSE;
            }
        }
        if (!invalidName)
        {
            DWORD attr2 = GetFileAttributesW(nameW.c_str()); // get the current attribute state
            if (attr2 != INVALID_FILE_ATTRIBUTES)
                attr = attr2;
        }
    }
}

BOOL SalCreateDirectoryEx(const char* name, DWORD* err)
{
    return WorkerCreateDirectory(name, err);
}

BOOL GetDirTime(const char* dirName, FILETIME* ftModified)
{
    HANDLE dir;
    dir = HANDLES_Q(CreateFile(dirName, GENERIC_READ,
                               FILE_SHARE_READ | FILE_SHARE_WRITE,
                               NULL, OPEN_EXISTING,
                               FILE_FLAG_BACKUP_SEMANTICS,
                               NULL));
    if (dir != INVALID_HANDLE_VALUE)
    {
        BOOL ret = GetFileTime(dir, NULL /*ftCreated*/, NULL /*ftAccessed*/, ftModified);
        HANDLES(CloseHandle(dir));
        return ret;
    }
    return FALSE;
}

BOOL DoCopyDirTime(HWND hProgressDlg, const char* targetName, FILETIME* modified, CProgressDlgData& dlgData, BOOL quiet)
{
    // if the path ends with a space/dot, we must append '\\', otherwise CreateFile
    // trims the spaces/dots and works with a different path
    const char* targetNameCrFile = targetName;
    char targetNameCrFileCopy[3 * MAX_PATH];
    MakeCopyWithBackslashIfNeeded(targetNameCrFile, targetNameCrFileCopy);

    BOOL showError = !quiet;
    DWORD error = NO_ERROR;
    DWORD attr = GetFileAttributes(targetNameCrFile);
    BOOL setAttr = FALSE;
    if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_READONLY))
    {
        SetFileAttributes(targetNameCrFile, attr & ~FILE_ATTRIBUTE_READONLY);
        setAttr = TRUE;
    }
    HANDLE file;
    file = HANDLES_Q(CreateFile(targetNameCrFile, GENERIC_WRITE,
                                FILE_SHARE_READ | FILE_SHARE_WRITE,
                                NULL, OPEN_EXISTING,
                                FILE_FLAG_BACKUP_SEMANTICS,
                                NULL));
    if (file != INVALID_HANDLE_VALUE)
    {
        if (SetFileTime(file, NULL /*&ftCreated*/, NULL /*&ftAccessed*/, modified))
            showError = FALSE; // success!
        else
            error = GetLastError();
        HANDLES(CloseHandle(file));
    }
    else
        error = GetLastError();
    if (setAttr)
        SetFileAttributes(targetNameCrFile, attr);

    if (showError)
    {
        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
        if (*dlgData.CancelWorker)
            return FALSE;

        int ret;
        ret = IDCANCEL;
        if (dlgData.IgnoreAllCopyDirTimeErr)
            ret = IDB_IGNORE;
        else
        {
            char* data[4];
            data[0] = (char*)&ret;
            data[1] = (char*)targetNameCrFile;
            data[2] = (char*)(DWORD_PTR)error;
            SendMessage(hProgressDlg, WM_USER_DIALOG, 11, (LPARAM)data);
        }
        switch (ret)
        {
        case IDB_IGNOREALL:
            dlgData.IgnoreAllCopyDirTimeErr = TRUE; // break intentionally omitted here
        case IDB_IGNORE:
            break;

        case IDCANCEL:
            return FALSE;
        }
    }
    return TRUE;
}

static void PrepareWorkerTreeMerge(const COperation& op, CProgressDlgData& dlgData)
{
    if (!(op.OpFlags & OPFL_UAC_TREE_ROOT))
        return;
    auto& pending = dlgData.PendingTreeMerge;
    pending.emplace();
    if (!pending->Request.PrepareTreeMerge(op.SourceNameW, op.TargetNameW))
    {
        pending.reset();
        return;
    }
    pending->Source = SalWideToMultiBytePath(SalPathRemoveExtendedPrefixW(op.SourceNameW.c_str()).c_str(), CP_UTF8);
    pending->Target = SalWideToMultiBytePath(SalPathRemoveExtendedPrefixW(op.TargetNameW.c_str()).c_str(), CP_UTF8);
}

BOOL DoCreateDir(HWND hProgressDlg, char* name, DWORD attr,
                 DWORD clearReadonlyMask, CProgressDlgData& dlgData,
                 CQuadWord& totalDone, CQuadWord& operTotal,
                 const char* sourceDir, BOOL adsCopy, COperations* script,
                 void* buffer, BOOL& skip, BOOL& alreadyExisted,
                 BOOL createAsEncrypted, BOOL ignInvalidName, const COperation& op)
{
    if (script->CopyAttrs && createAsEncrypted)
        TRACE_E("DoCreateDir(): unexpected parameter value: createAsEncrypted is TRUE when script->CopyAttrs is TRUE!");

    skip = FALSE;
    alreadyExisted = FALSE;
    CQuadWord lastTransferredFileSize;
    script->GetTFS(&lastTransferredFileSize);

    BOOL invalidName = FileNameIsInvalid(name, TRUE, ignInvalidName);

    // if the path ends with a space/dot, we must append '\\'; otherwise SetFileAttributes
    // and RemoveDirectory trim the spaces/dots and operate on a different path
    const wchar_t* exactName = op.TargetNameWValid ? op.TargetNameW.c_str() : nullptr;
    std::wstring nameCrDirW = WorkerOperationPathW(name, exactName);
    const bool treeEntry = (op.OpFlags & OPFL_UAC_TREE_ENTRY) != 0;
    const bool standaloneCopy = (op.OpFlags & OPFL_UAC_TRANSFER_ELIGIBLE) &&
        !script->AllowTreeTransfer && !script->CopySource && !script->TransferFromProtectedListing;

    while (1)
    {
        // A planned root or listing-derived source must use the verified copy
        // scope rather than creating its destination through the local path.
        const bool plannedRoot = (op.OpFlags & OPFL_UAC_TREE_ROOT) && script->CopySource &&
                                 script->CopySource->Session && script->CopySource->Session->NeedsTreeRoot();
        const bool reviewedSource = (op.OpFlags & OPFL_UAC_TRANSFER_LISTED) &&
                                    script->CopySource && script->CopySource->Session;
        // A live merge job has already pinned the exact existing destination;
        // still run the ordinary directory-conflict decision below.
        const bool verifiedMerge = (op.OpFlags & OPFL_UAC_TREE_ROOT) && script->CopySource &&
            script->CopySource->Session && op.SourceNameWValid && op.TargetNameWValid &&
            script->CopySource->Root == SalPathRemoveExtendedPrefixW(op.SourceNameW.c_str()) &&
            script->CopySource->Destination == SalPathRemoveExtendedPrefixW(op.TargetNameW.c_str()) &&
            (script->CopySource->Session->IsBatchTreeMerge() ||
             (script->ListedTreeMergeTarget &&
              script->ListedTreeMergeTarget->directory == script->CopySource->Destination &&
              script->CopySource->Session->HasVerifiedTreeMergeTarget(*script->ListedTreeMergeTarget)));
        DWORD err = verifiedMerge ? ERROR_ALREADY_EXISTS : ERROR_ACCESS_DENIED;
        if (!invalidName && !reviewedSource && !plannedRoot && !verifiedMerge && WorkerCreateDirectory(name, &err, exactName))
        {
            script->AddBytesToSpeedMetersAndTFSandPS((DWORD)CREATE_DIR_SIZE.Value, TRUE, 0, NULL, MAX_OP_FILESIZE); // directory already created

            DWORD newAttr = attr & clearReadonlyMask;
            if (sourceDir != NULL && adsCopy) // copy ADS when required
            {
                CQuadWord operDone = CREATE_DIR_SIZE; // directory already created
                BOOL adsSkip = FALSE;
                if (!DoCopyADS(hProgressDlg, sourceDir, TRUE, name, totalDone,
                               operDone, operTotal, dlgData, script, &adsSkip, buffer) ||
                    adsSkip) // user cancelled or skipped at least one ADS
                {
                    if (RemoveDirectoryW(nameCrDirW.c_str()) == 0)
                    {
                        DWORD err2 = GetLastError();
                        TRACE_E("Unable to remove newly created directory: " << name << ", error: " << GetErrorText(err2));
                    }
                    if (!adsSkip)
                        return FALSE; // cancel the entire operation (Skip must return TRUE)
                    skip = TRUE;
                    newAttr = -1; // the directory should no longer exist, so do not apply attributes
                }
            }
            if (newAttr != -1)
            {
                if (script->CopyAttrs || createAsEncrypted) // set Compressed & Encrypted attributes based on the source directory
                {
                    if (createAsEncrypted)
                    {
                        newAttr &= ~FILE_ATTRIBUTE_COMPRESSED;
                        newAttr |= FILE_ATTRIBUTE_ENCRYPTED;
                    }
                    DWORD changeAttrErr = NO_ERROR;
                    DWORD currentAttrs = GetFileAttributesW(nameCrDirW.c_str());
                    if (currentAttrs != INVALID_FILE_ATTRIBUTES)
                    {
                        if ((newAttr & FILE_ATTRIBUTE_COMPRESSED) != (currentAttrs & FILE_ATTRIBUTE_COMPRESSED) &&
                            (newAttr & FILE_ATTRIBUTE_COMPRESSED) == 0)
                        {
                            changeAttrErr = UncompressFile(name, currentAttrs);
                        }
                        if (changeAttrErr == NO_ERROR &&
                            (newAttr & FILE_ATTRIBUTE_ENCRYPTED) != (currentAttrs & FILE_ATTRIBUTE_ENCRYPTED))
                        {
                            BOOL dummyCancelOper = FALSE;
                            if (newAttr & FILE_ATTRIBUTE_ENCRYPTED)
                            {
                                changeAttrErr = MyEncryptFile(hProgressDlg, name, currentAttrs, 0 /* allow encrypting directories with the SYSTEM attribute */,
                                                              dlgData, dummyCancelOper, FALSE);

                                if ( //(WindowsVistaAndLater || script->TargetPathSupEFS) &&  // complain regardless of OS version and EFS support; originally directories on FAT could not be encrypted before Vista, we behave the same (to match Explorer, the Encrypted attribute is not that important)
                                    !dlgData.DirCrLossEncrAll && changeAttrErr != ERROR_SUCCESS)
                                {                                                              // failed to set the Encrypted attribute on the directory, ask the user what to do
                                    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                    if (*dlgData.CancelWorker)
                                        goto CANCEL_CRDIR;

                                    int ret;
                                    if (dlgData.SkipAllDirCrLossEncr)
                                        ret = IDB_SKIP;
                                    else
                                    {
                                        ret = IDCANCEL;
                                        char* data[4];
                                        data[0] = (char*)&ret;
                                        data[1] = (char*)FALSE;
                                        data[2] = name;
                                        data[3] = (char*)(!script->IsCopyOperation);
                                        SendMessage(hProgressDlg, WM_USER_DIALOG, 12, (LPARAM)data);
                                    }
                                    switch (ret)
                                    {
                                    case IDB_ALL:
                                        dlgData.DirCrLossEncrAll = TRUE; // break intentionally omitted here
                                    case IDYES:
                                        break;

                                    case IDB_SKIPALL:
                                        dlgData.SkipAllDirCrLossEncr = TRUE;
                                    case IDB_SKIP:
                                    {
                                        WorkerClearReadOnlyW(nameCrDirW); // remove read-only attribute so the file can be deleted
                                        RemoveDirectoryW(nameCrDirW.c_str());
                                        script->SetTFS(lastTransferredFileSize); // add TFS only after the directory is fully outside; ProgressSize will be synced outside (no point in adjusting it here)
                                        skip = TRUE;
                                        return TRUE;
                                    }

                                    case IDCANCEL:
                                        goto CANCEL_CRDIR;
                                    }
                                }
                            }
                            else
                                changeAttrErr = MyDecryptFile(name, currentAttrs, FALSE);
                        }
                        if (changeAttrErr == NO_ERROR &&
                            (newAttr & FILE_ATTRIBUTE_COMPRESSED) != (currentAttrs & FILE_ATTRIBUTE_COMPRESSED) &&
                            (newAttr & FILE_ATTRIBUTE_COMPRESSED) != 0)
                        {
                            changeAttrErr = CompressFile(name, currentAttrs);
                        }
                    }
                    else
                        changeAttrErr = GetLastError();
                    if (changeAttrErr != NO_ERROR)
                    {
                        TRACE_I("DoCreateDir(): Unable to set Encrypted or Compressed attributes for " << name << "! error=" << GetErrorText(changeAttrErr));
                    }
                }
                SetFileAttributesW(nameCrDirW.c_str(), newAttr);

                if (script->CopyAttrs) // verify whether the source file attributes were preserved
                {
                    DWORD curAttrs;
                    curAttrs = GetFileAttributesW(nameCrDirW.c_str());
                    if (curAttrs == INVALID_FILE_ATTRIBUTES || (curAttrs & DISPLAYED_ATTRIBUTES) != (newAttr & DISPLAYED_ATTRIBUTES))
                    {                                                              // attributes probably did not transfer; warn the user
                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                        if (*dlgData.CancelWorker)
                            goto CANCEL_CRDIR;

                        int ret;
                        ret = IDCANCEL;
                        if (dlgData.IgnoreAllSetAttrsErr)
                            ret = IDB_IGNORE;
                        else
                        {
                            char* data[4];
                            data[0] = (char*)&ret;
                            data[1] = name;
                            data[2] = (char*)(DWORD_PTR)(newAttr & DISPLAYED_ATTRIBUTES);
                            data[3] = (char*)(DWORD_PTR)(curAttrs == INVALID_FILE_ATTRIBUTES ? 0 : (curAttrs & DISPLAYED_ATTRIBUTES));
                            SendMessage(hProgressDlg, WM_USER_DIALOG, 9, (LPARAM)data);
                        }
                        switch (ret)
                        {
                        case IDB_IGNOREALL:
                            dlgData.IgnoreAllSetAttrsErr = TRUE; // break intentionally omitted here
                        case IDB_IGNORE:
                            break;

                        case IDCANCEL:
                        {
                        CANCEL_CRDIR:

                            WorkerClearReadOnlyW(nameCrDirW); // remove read-only so the file can be deleted
                            RemoveDirectoryW(nameCrDirW.c_str());
                            return FALSE;
                        }
                        }
                    }
                }

                if (sourceDir != NULL && script->CopySecurity) // should NTFS security permissions be copied?
                {
                    DWORD err2;
                    if (!DoCopySecurity(sourceDir, name, &err2, NULL))
                    {
                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                        if (*dlgData.CancelWorker)
                            goto CANCEL_CRDIR;

                        int ret;
                        ret = IDCANCEL;
                        if (dlgData.IgnoreAllCopyPermErr)
                            ret = IDB_IGNORE;
                        else
                        {
                            char* data[4];
                            data[0] = (char*)&ret;
                            data[1] = (char*)sourceDir;
                            data[2] = name;
                            data[3] = (char*)(DWORD_PTR)err2;
                            SendMessage(hProgressDlg, WM_USER_DIALOG, 10, (LPARAM)data);
                        }
                        switch (ret)
                        {
                        case IDB_IGNOREALL:
                            dlgData.IgnoreAllCopyPermErr = TRUE; // break intentionally omitted here
                        case IDB_IGNORE:
                            break;

                        case IDCANCEL:
                            goto CANCEL_CRDIR;
                        }
                    }
                }
            }
            if (!skip)
                PrepareWorkerTreeMerge(op, dlgData);
            return TRUE;
        }
        else
        {
            if (invalidName)
                err = ERROR_INVALID_NAME;
            bool verifiedMergeChild = false;
            if (!plannedRoot && (err == ERROR_ACCESS_DENIED || err == ERROR_ALREADY_EXISTS || err == ERROR_FILE_EXISTS) &&
                (treeEntry || standaloneCopy))
            {
                const DWORD attrs = GetFileAttributesW(nameCrDirW.c_str());
                const DWORD attrError = attrs == INVALID_FILE_ATTRIBUTES ? GetLastError() : ERROR_SUCCESS;
                if (attrError == ERROR_ACCESS_DENIED && treeEntry && !(op.OpFlags & OPFL_UAC_TREE_ROOT) &&
                    script->CopySource && script->CopySource->Session && op.SourceNameWValid && op.TargetNameWValid)
                {
                    Uac::ListedTransferTarget existingDirectory;
                    bool matches = false;
                    const DWORD status = script->CopySource->Session->CaptureTreeTarget(
                        op.SourceNameW, op.TargetNameW, existingDirectory, matches, true);
                    verifiedMergeChild = matches && !status;
                    if (matches && status != ERROR_FILE_NOT_FOUND && status != ERROR_PATH_NOT_FOUND && status)
                        err = status;
                }
                if (verifiedMergeChild || (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY)))
                    err = ERROR_ALREADY_EXISTS;
            }
            // The helper verifies the exact source and destination. An
            // independent copy may ask only after the local create was denied.
            if (err == ERROR_ACCESS_DENIED && (treeEntry || standaloneCopy) && !dlgData.SkipAllDirCreateErr)
            {
                BOOL success = FALSE;
                if (TryTransferWithBroker(hProgressDlg, op, *script, totalDone, dlgData, success, err, nullptr, true))
                {
                    if (success)
                        script->AddBytesToSpeedMetersAndTFSandPS(static_cast<DWORD>(CREATE_DIR_SIZE.Value),
                                                                 TRUE, 0, NULL, MAX_OP_FILESIZE);
                    return success;
                }
                if (reviewedSource && err == ERROR_ACCESS_DENIED)
                    err = ERROR_NOT_SUPPORTED;
            }
            if (!plannedRoot && (err == ERROR_ALREADY_EXISTS || err == ERROR_FILE_EXISTS))
            {
                const DWORD attr2 = GetFileAttributesW(nameCrDirW.c_str());
                if (verifiedMerge || verifiedMergeChild || (attr2 != INVALID_FILE_ATTRIBUTES && (attr2 & FILE_ATTRIBUTE_DIRECTORY))) // "directory overwrite"
                {
                    // Freeze the identity shown before the user answers.
                    if (!verifiedMerge)
                        PrepareWorkerTreeMerge(op, dlgData);
                    if (dlgData.CnfrmDirOver && !dlgData.DirOverwriteAll) // should we ask the user about overwriting the directory?
                    {
                        char sAttr[101], tAttr[101];
                        GetDirInfo(sAttr, sourceDir);
                        GetDirInfo(tAttr, name);

                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                        if (*dlgData.CancelWorker)
                            return FALSE;

                        if (dlgData.SkipAllDirOver)
                            goto SKIP_CREATE_ERROR;

                        int ret = IDCANCEL;
                        char* data[5];
                        data[0] = (char*)&ret;
                        data[1] = name;
                        data[2] = tAttr;
                        data[3] = (char*)sourceDir;
                        data[4] = sAttr;
                        SendMessage(hProgressDlg, WM_USER_DIALOG, 7, (LPARAM)data);
                        switch (ret)
                        {
                        case IDB_ALL:
                            dlgData.DirOverwriteAll = TRUE;
                        case IDYES:
                            break;

                        case IDB_SKIPALL:
                            dlgData.SkipAllDirOver = TRUE;
                        case IDB_SKIP:
                            goto SKIP_CREATE_ERROR;

                        case IDCANCEL:
                            return FALSE;
                        }
                    }
                    alreadyExisted = TRUE;
                    return TRUE; // o.k.
                }

                WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                if (*dlgData.CancelWorker)
                    return FALSE;

                if (dlgData.SkipAllDirCreate)
                    goto SKIP_CREATE_ERROR;

                int ret = IDCANCEL;
                char* data[4];
                data[0] = (char*)&ret;
                data[1] = LoadStr(IDS_ERRORCREATINGDIR);
                data[2] = name;
                data[3] = LoadStr(IDS_NAMEALREADYUSED);
                SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                switch (ret)
                {
                case IDRETRY:
                    break;

                case IDB_SKIPALL:
                    dlgData.SkipAllDirCreate = TRUE;
                case IDB_SKIP:
                    goto SKIP_CREATE_ERROR;

                case IDCANCEL:
                    return FALSE;
                }
                continue;
            }

            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
                return FALSE;

            if (dlgData.SkipAllDirCreateErr)
                goto SKIP_CREATE_ERROR;

            int ret;
            ret = IDCANCEL;
            char* data[4];
            data[0] = (char*)&ret;
            data[1] = LoadStr(IDS_ERRORCREATINGDIR);
            data[2] = name;
            data[3] = GetErrorText(err);
            SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
            switch (ret)
            {
            case IDRETRY:
                break;

            case IDB_SKIPALL:
                dlgData.SkipAllDirCreateErr = TRUE;
            case IDB_SKIP:
            {
            SKIP_CREATE_ERROR:

                if (op.OpFlags & OPFL_UAC_TREE_ROOT)
                    dlgData.PendingTreeMerge.reset();
                skip = TRUE; // this is a skip (all operations within the directory must be skipped)
                return TRUE;
            }
            case IDCANCEL:
                return FALSE;
            }
        }
    }
}

BOOL DoDeleteDir(HWND hProgressDlg, char* name, const CQuadWord& size, COperations* script,
                 CQuadWord& totalDone, DWORD attr, BOOL dontUseRecycleBin, CProgressDlgData& dlgData,
                 const COperation& operation)
{
    DWORD err;
    int AutoRetryCounter = 0;
    DWORD startTime = GetTickCount();

    // if the path ends with a space/dot, we must append '\\'; otherwise SetFileAttributes
    // and RemoveDirectory trim the spaces/dots and operate on a different path
    const bool treeMove = script->MoveTreeTransfer && (operation.OpFlags & OPFL_UAC_TREE_ENTRY);
    const bool exactDelete = script->AllowPermanentDeleteBroker && dontUseRecycleBin && operation.SourceNameWValid;
    const auto exactName = treeMove || exactDelete ? WorkerOperationPathW(name, operation.SourceNameW.c_str()) :
                                                    std::wstring{};
    DWORD treeError = ERROR_SUCCESS;
    if (treeMove)
    {
        const auto* plan = script->CopySource ? &*script->CopySource : nullptr;
        if (!operation.SourceNameWValid || !operation.MoveTreeSourceIdentity || !plan || !plan->Session)
            treeError = ERROR_FILE_INVALID;
        else if (!plan->Session->IsOpen())
            treeError = ERROR_BROKEN_PIPE;
        else if (operation.OpFlags & OPFL_UAC_TREE_ROOT)
        {
            // Complete the exact root before removing its source directory.
            // The broker must release its pins, but retains the other roots.
            treeError = plan->Root == SalPathRemoveExtendedPrefixW(exactName.c_str())
                ? plan->Session->ReleaseTreeRoot() : ERROR_FILE_INVALID;
        }
    }
    const char* nameRmDir = name;
    char nameRmDirCopy[3 * MAX_PATH];
    if (!exactDelete)
        MakeCopyWithBackslashIfNeeded(nameRmDir, nameRmDirCopy);

    while (1)
    {
        if (!treeMove)
        {
            if (exactDelete)
                WorkerClearReadOnlyW(exactName, attr);
            else
                ClearReadOnlyAttr(nameRmDir, attr);
        }

        err = ERROR_SUCCESS;
        if (treeMove)
        {
            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE);
            if (*dlgData.CancelWorker)
                return FALSE;
            err = treeError ? treeError : RetireTreeMoveSource(exactName, *operation.MoveTreeSourceIdentity, true);
        }
        else if (script->CanUseRecycleBin && !dontUseRecycleBin &&
            (script->InvertRecycleBin && dlgData.UseRecycleBin == 0 ||
             !script->InvertRecycleBin && dlgData.UseRecycleBin == 1) &&
            IsDirectoryEmpty(name)) // subdirectory must not contain any files!!!
        {
            char nameList[MAX_PATH + 1];
            int l = (int)strlen(name) + 1;
            memmove(nameList, name, l);
            nameList[l] = 0;
            if (!PathContainsValidComponents(nameList, FALSE))
            {
                err = ERROR_INVALID_NAME;
            }
            else
            {
                CShellExecuteWnd shellExecuteWnd;
                SHFILEOPSTRUCT opCode;
                memset(&opCode, 0, sizeof(opCode));

                opCode.hwnd = shellExecuteWnd.Create(hProgressDlg, "SEW: DoDeleteDir");

                opCode.wFunc = FO_DELETE;
                opCode.pFrom = nameList;
                opCode.fFlags = FOF_ALLOWUNDO | FOF_SILENT | FOF_NOCONFIRMATION;
                opCode.lpszProgressTitle = "";
                err = SHFileOperation(&opCode);
            }
        }
        else
        {
            const BOOL removed = exactDelete ? RemoveDirectoryW(exactName.c_str()) : RemoveDirectory(nameRmDir);
            if (!removed)
                err = GetLastError();
        }

        BOOL elevated = FALSE;
        if (!treeMove && err == ERROR_ACCESS_DENIED &&
            TryDeleteVerifiedLeaf(hProgressDlg, operation, *script, dlgData, elevated, nullptr, true))
        {
            if (!elevated)
                return FALSE;
            err = ERROR_SUCCESS;
        }

        if (err == ERROR_SUCCESS)
        {
            script->AddBytesToSpeedMetersAndTFSandPS((DWORD)size.Value, TRUE, 0, NULL, MAX_OP_FILESIZE);

            totalDone += size;
            SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
            return TRUE;
        }
        else
        {
            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
                return FALSE;

            if (dlgData.SkipAllDeleteErr)
                goto SKIP_DELETE;

            if (AutoRetryCounter < 4 && GetTickCount() - startTime + (AutoRetryCounter + 1) * 100 <= 2000 &&
                (err == ERROR_DIR_NOT_EMPTY || err == ERROR_SHARING_VIOLATION))
            { // add auto-retry to handle this case: I have directories 1\2\3, deleting 1 including subdirectories while 3 is shown in a panel (watching for changes) -> removing 2 reports "directory not empty" because 3 stays in a transitional state due to change notifications (it is deleted, so it cannot be listed, but it still exists on disk briefly; quite a mess)
                //        TRACE_I("DoDeleteDir(): err: " << GetErrorText(err));
                AutoRetryCounter++;
                Sleep(AutoRetryCounter * 100);
                //        TRACE_I("DoDeleteDir(): " << AutoRetryCounter << ". retry, delay is " << AutoRetryCounter * 100 << "ms");
            }
            else
            {
                int ret;
                ret = IDCANCEL;
                char* data[4];
                data[0] = (char*)&ret;
                data[1] = LoadStr(IDS_ERRORDELETINGDIR);
                data[2] = (char*)nameRmDir;
                data[3] = GetErrorText(err);
                SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                switch (ret)
                {
                case IDRETRY:
                    break;

                case IDB_SKIPALL:
                    dlgData.SkipAllDeleteErr = TRUE;
                case IDB_SKIP:
                {
                SKIP_DELETE:

                    totalDone += size;
                    script->SetProgressSize(totalDone);
                    SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                    return TRUE;
                }

                case IDCANCEL:
                    return FALSE;
                }
            }
        }

        if (!treeMove)
        {
            const DWORD attr2 = exactDelete ? GetFileAttributesW(exactName.c_str()) : SalGetFileAttributes(nameRmDir);
            if (attr2 != INVALID_FILE_ATTRIBUTES)
                attr = attr2;
        }
    }
}

#define FSCTL_GET_REPARSE_POINT CTL_CODE(FILE_DEVICE_FILE_SYSTEM, 42, METHOD_BUFFERED, FILE_ANY_ACCESS)        // REPARSE_DATA_BUFFER
#define FSCTL_DELETE_REPARSE_POINT CTL_CODE(FILE_DEVICE_FILE_SYSTEM, 43, METHOD_BUFFERED, FILE_SPECIAL_ACCESS) // REPARSE_DATA_BUFFER,

#define IO_REPARSE_TAG_SYMLINK (0xA000000CL)

/*  This code copies a junction point into an empty directory (the directory must be created in
    advance – to keep it simple we always use "D:\\ZUMPA\\link" here).

  People sometimes want to copy the contents of the junction, sometimes they want to copy only the junction as a link,
  and sometimes they want to skip it (unclear whether that should create an empty junction directory)...
  if we ever implement it properly, the script builder will need a comprehensive dialog asking what to do.

#define FSCTL_SET_REPARSE_POINT     CTL_CODE(FILE_DEVICE_FILE_SYSTEM, 41, METHOD_BUFFERED, FILE_SPECIAL_ACCESS) // REPARSE_DATA_BUFFER,
#define FSCTL_GET_REPARSE_POINT     CTL_CODE(FILE_DEVICE_FILE_SYSTEM, 42, METHOD_BUFFERED, FILE_ANY_ACCESS) // REPARSE_DATA_BUFFER

// Structure for FSCTL_SET_REPARSE_POINT, FSCTL_GET_REPARSE_POINT, and
// FSCTL_DELETE_REPARSE_POINT.
// This version of the reparse data buffer is only for Microsoft tags.

struct TMN_REPARSE_DATA_BUFFER
{
  DWORD ReparseTag;
  WORD  ReparseDataLength;
  WORD  Reserved;
  WORD  SubstituteNameOffset;
  WORD  SubstituteNameLength;
  WORD  PrintNameOffset;
  WORD  PrintNameLength;
  WCHAR PathBuffer[1];
};

#define IO_REPARSE_TAG_VALID_VALUES 0xE000FFFF
#define IsReparseTagValid(x) (!((x)&~IO_REPARSE_TAG_VALID_VALUES)&&((x)>IO_REPARSE_TAG_RESERVED_RANGE))
#define MAXIMUM_REPARSE_DATA_BUFFER_SIZE      ( 16 * 1024 )


  HANDLE srcDir = HANDLES_Q(CreateFile(name, GENERIC_READ, 0, 0, OPEN_EXISTING,
                                       FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, NULL));
  if (srcDir != INVALID_HANDLE_VALUE)
  {
    HANDLE tgtDir = HANDLES_Q(CreateFile("D:\\ZUMPA\\link", GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_EXISTING,
                                         FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, NULL));
    if (tgtDir != INVALID_HANDLE_VALUE)
    {
      char szBuff[MAXIMUM_REPARSE_DATA_BUFFER_SIZE];
      TMN_REPARSE_DATA_BUFFER& rdb = *(TMN_REPARSE_DATA_BUFFER*)szBuff;

      DWORD dwBytesReturned;
      if (DeviceIoControl(srcDir, FSCTL_GET_REPARSE_POINT, NULL, 0, (LPVOID)&rdb,
                          MAXIMUM_REPARSE_DATA_BUFFER_SIZE, &dwBytesReturned, 0) &&
          IsReparseTagValid(rdb.ReparseTag))
      {
        DWORD dwBytesReturnedDummy;
        if (DeviceIoControl(tgtDir, FSCTL_SET_REPARSE_POINT, (LPVOID)&rdb, dwBytesReturned,
                            NULL, 0, &dwBytesReturnedDummy, 0))
        {
          TRACE_I("eureka?");
        }
      }
      HANDLES(CloseHandle(tgtDir));
    }
    HANDLES(CloseHandle(srcDir));
  }
  return FALSE;
*/

BOOL DoDeleteDirLinkAux(const char* nameDelLink, DWORD* err)
{
    // remove the reparse point from directory 'nameDelLink'
    if (err != NULL)
        *err = ERROR_SUCCESS;
    BOOL ok = FALSE;
    DWORD attr = GetFileAttributes(nameDelLink);
    if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_REPARSE_POINT))
    {
        HANDLE dir = HANDLES_Q(CreateFile(nameDelLink, GENERIC_WRITE /* | GENERIC_READ */, 0, 0, OPEN_EXISTING,
                                          FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, NULL));
        if (dir != INVALID_HANDLE_VALUE)
        {
            DWORD dummy;
            char buf[MAXIMUM_REPARSE_DATA_BUFFER_SIZE];
            REPARSE_GUID_DATA_BUFFER* juncData = (REPARSE_GUID_DATA_BUFFER*)buf;
            if (DeviceIoControl(dir, FSCTL_GET_REPARSE_POINT, NULL, 0, juncData,
                                MAXIMUM_REPARSE_DATA_BUFFER_SIZE, &dummy, NULL) == 0)
            {
                if (err != NULL)
                    *err = GetLastError();
            }
            else
            {
                if (juncData->ReparseTag != IO_REPARSE_TAG_MOUNT_POINT &&
                    juncData->ReparseTag != IO_REPARSE_TAG_SYMLINK)
                { // if this is not a volume mount point, junction, or symlink, report an error (we could probably delete it, but better refuse than break something...)
                    TRACE_E("DoDeleteDirLinkAux(): Unknown type of reparse point (tag is 0x" << std::hex << juncData->ReparseTag << std::dec << "): " << nameDelLink);
                    if (err != NULL)
                        *err = 4394 /* ERROR_REPARSE_TAG_MISMATCH */;
                }
                else
                {
                    REPARSE_GUID_DATA_BUFFER rgdb = {0};
                    rgdb.ReparseTag = juncData->ReparseTag;

                    DWORD dwBytes;
                    if (DeviceIoControl(dir, FSCTL_DELETE_REPARSE_POINT, &rgdb, REPARSE_GUID_DATA_BUFFER_HEADER_SIZE,
                                        NULL, 0, &dwBytes, 0) != 0)
                    {
                        ok = TRUE;
                    }
                    else
                    {
                        if (err != NULL)
                            *err = GetLastError();
                    }
                }
            }
            HANDLES(CloseHandle(dir));
        }
        else
        {
            if (err != NULL)
                *err = GetLastError();
        }
    }
    else
        ok = TRUE; // the reparse point is apparently gone; all that remains is to delete the empty directory...
    // remove the empty directory (that remained after deleting the reparse point)
    if (ok)
        ClearReadOnlyAttr(nameDelLink, attr); // ensure it can be deleted even with the read-only attribute
    if (ok && !RemoveDirectory(nameDelLink))
    {
        ok = FALSE;
        if (err != NULL)
            *err = GetLastError();
    }
    return ok;
}

BOOL DeleteDirLink(const char* name, DWORD* err)
{
    // if the path ends with a space/dot, we must append '\\'; otherwise CreateFile
    // and RemoveDirectory trim the spaces/dots and operate on a different path
    const char* nameDelLink = name;
    char nameDelLinkCopy[3 * MAX_PATH];
    MakeCopyWithBackslashIfNeeded(nameDelLink, nameDelLinkCopy);

    return DoDeleteDirLinkAux(nameDelLink, err);
}

BOOL DoDeleteDirLink(HWND hProgressDlg, char* name, const CQuadWord& size, COperations* script,
                     CQuadWord& totalDone, CProgressDlgData& dlgData)
{
    // if the path ends with a space/dot, we must append '\\'; otherwise CreateFile
    // and RemoveDirectory trim the spaces/dots and operate on a different path
    const char* nameDelLink = name;
    char nameDelLinkCopy[3 * MAX_PATH];
    MakeCopyWithBackslashIfNeeded(nameDelLink, nameDelLinkCopy);

    while (1)
    {
        DWORD err;
        BOOL ok = DoDeleteDirLinkAux(nameDelLink, &err);

        if (ok)
        {
            script->AddBytesToSpeedMetersAndTFSandPS((DWORD)size.Value, TRUE, 0, NULL, MAX_OP_FILESIZE);

            totalDone += size;
            SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
            return TRUE;
        }
        else
        {
            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
                return FALSE;

            if (dlgData.SkipAllDeleteErr)
                goto SKIP_DELETE_LINK;

            int ret;
            ret = IDCANCEL;
            char* data[4];
            data[0] = (char*)&ret;
            data[1] = LoadStr(IDS_ERRORDELETINGDIRLINK);
            data[2] = (char*)nameDelLink;
            data[3] = GetErrorText(err);
            SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
            switch (ret)
            {
            case IDRETRY:
                break;

            case IDB_SKIPALL:
                dlgData.SkipAllDeleteErr = TRUE;
            case IDB_SKIP:
            {
            SKIP_DELETE_LINK:

                totalDone += size;
                script->SetProgressSize(totalDone);
                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                return TRUE;
            }

            case IDCANCEL:
                return FALSE;
            }
        }
    }
}

// a) create a temporary file in the same directory as file 'name'
// b) transfer the contents of 'name' into the temporary file while applying the
//    conversions specified by convertData.CodeType and convertData.EOFType
// c) overwrite file 'name' with the temporary file
//
// convertData.EOFType  - determines how line endings are replaced
//            CR, LF, and CRLF are all considered end-of-line markers
//            0: leave line endings unchanged
//            1: replace line endings with CRLF (DOS, Windows, OS/2)
//            2: replace line endings with LF (UNIX)
//            3: replace line endings with CR (MAC)
BOOL DoConvert(HWND hProgressDlg, char* name, char* sourceBuffer, char* targetBuffer,
               const CQuadWord& size, COperations* script, CQuadWord& totalDone,
               CConvertData& convertData, CProgressDlgData& dlgData)
{
    // if the path ends with a space/dot it is invalid and we must not run the conversion,
    // CreateFile would trim the spaces/dots and convert a different file
    BOOL invalidName = FileNameIsInvalid(name, TRUE);

CONVERT_AGAIN:

    CQuadWord operationDone;
    operationDone = CQuadWord(0, 0);
    while (1)
    {
        // attempt to open the source file
        HANDLE hSource;
        if (!invalidName)
        {
            hSource = HANDLES_Q(CreateFile(name, GENERIC_READ,
                                           FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                           OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL));
        }
        else
        {
            hSource = INVALID_HANDLE_VALUE;
        }
        if (hSource != INVALID_HANDLE_VALUE)
        {
            // derive the path for the temporary file
            char tmpPath[MAX_PATH];
            strcpy(tmpPath, name);
            char* terminator = strrchr(tmpPath, '\\');
            if (terminator == NULL)
            {
                // sanity check
                TRACE_E("Parameter 'name' must be full path to file (including path)");
                HANDLES(CloseHandle(hSource));
                return FALSE;
            }
            *(terminator + 1) = 0;

            // find a name for the temporary file and let the system create it
            char tmpFileName[MAX_PATH];
            BOOL tmpFileExists = FALSE;
            while (1)
            {
                if (SalGetTempFileName(tmpPath, "cnv", tmpFileName, TRUE))
                {
                    tmpFileExists = TRUE;

                    // align the temp file attributes with the source file
                    DWORD srcAttrs = SalGetFileAttributes(name);
                    DWORD tgtAttrs = SalGetFileAttributes(tmpFileName);
                    BOOL changeAttrs = FALSE;
                    if (srcAttrs != INVALID_FILE_ATTRIBUTES && tgtAttrs != INVALID_FILE_ATTRIBUTES && srcAttrs != tgtAttrs)
                    {
                        changeAttrs = TRUE; // SetFileAttributes will be called later...
                        // does the NTFS compression flag differ?
                        if ((srcAttrs & FILE_ATTRIBUTE_COMPRESSED) != (tgtAttrs & FILE_ATTRIBUTE_COMPRESSED) &&
                            (srcAttrs & FILE_ATTRIBUTE_COMPRESSED) == 0)
                        {
                            UncompressFile(tmpFileName, tgtAttrs);
                        }
                        if ((srcAttrs & FILE_ATTRIBUTE_ENCRYPTED) != (tgtAttrs & FILE_ATTRIBUTE_ENCRYPTED))
                        {
                            BOOL cancelOper = FALSE;
                            if (srcAttrs & FILE_ATTRIBUTE_ENCRYPTED)
                            {
                                MyEncryptFile(hProgressDlg, tmpFileName, tgtAttrs, 0 /* allow encrypting files with the SYSTEM attribute */,
                                              dlgData, cancelOper, FALSE);
                            }
                            else
                                MyDecryptFile(tmpFileName, tgtAttrs, FALSE);
                            if (*dlgData.CancelWorker || cancelOper)
                            {
                                HANDLES(CloseHandle(hSource));
                                ClearReadOnlyAttr(tmpFileName); // ensure it can be deleted
                                DeleteFile(tmpFileName);
                                return FALSE;
                            }
                        }
                        if ((srcAttrs & FILE_ATTRIBUTE_COMPRESSED) != (tgtAttrs & FILE_ATTRIBUTE_COMPRESSED) &&
                            (srcAttrs & FILE_ATTRIBUTE_COMPRESSED) != 0)
                        {
                            CompressFile(tmpFileName, tgtAttrs);
                        }
                    }

                    // open the empty temporary file
                    HANDLE hTarget = HANDLES_Q(CreateFile(tmpFileName, GENERIC_WRITE, 0, NULL,
                                                          OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL));
                    if (hTarget != INVALID_HANDLE_VALUE)
                    {
                        DWORD read;
                        BOOL crlfBreak = FALSE;
                        while (1)
                        {
                            if (ReadFile(hSource, sourceBuffer, OPERATION_BUFFER, &read, NULL))
                            {
                                DWORD written;
                                if (read == 0)
                                    break;                                                 // EOF
                                WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                if (*dlgData.CancelWorker)
                                {
                                CONVERT_ERROR:

                                    if (hSource != NULL)
                                        HANDLES(CloseHandle(hSource));
                                    if (hTarget != NULL)
                                        HANDLES(CloseHandle(hTarget));
                                    ClearReadOnlyAttr(tmpFileName); // ensure it can be deleted
                                    DeleteFile(tmpFileName);
                                    return FALSE;
                                }

                                // translate sourceBuffer -> targetBuffer
                                char* sourceIterator;
                                char* targetIterator;
                                sourceIterator = sourceBuffer;
                                targetIterator = targetBuffer;
                                while (sourceIterator - sourceBuffer < (int)read)
                                {
                                    // lastChar is TRUE when sourceIterator points to the final character in the buffer
                                    BOOL lastChar = (sourceIterator - sourceBuffer == (int)read - 1);

                                    if (convertData.EOFType != 0)
                                    {
                                        if (crlfBreak && sourceIterator == sourceBuffer && *sourceIterator == '\n')
                                        {
                                            // we already processed this CRLF, leave the LF as is now
                                            crlfBreak = FALSE;
                                        }
                                        else
                                        {
                                            if (*sourceIterator == '\r' || *sourceIterator == '\n')
                                            {
                                                switch (convertData.EOFType)
                                                {
                                                case 2:
                                                    *targetIterator++ = convertData.CodeTable['\n'];
                                                    break;
                                                case 3:
                                                    *targetIterator++ = convertData.CodeTable['\r'];
                                                    break;
                                                default:
                                                {
                                                    *targetIterator++ = convertData.CodeTable['\r'];
                                                    *targetIterator++ = convertData.CodeTable['\n'];
                                                    break;
                                                }
                                                }
                                                // capture CRLF which splits across the buffer boundary
                                                if (lastChar && *sourceIterator == '\r')
                                                    crlfBreak = TRUE;
                                                // capture CRLF that is contiguous – skip the LF
                                                if (!lastChar &&
                                                    *sourceIterator == '\r' && *(sourceIterator + 1) == '\n')
                                                    sourceIterator++;
                                            }
                                            else
                                            {
                                                *targetIterator = convertData.CodeTable[*sourceIterator];
                                                targetIterator++;
                                            }
                                        }
                                    }
                                    else
                                    {
                                        *targetIterator = convertData.CodeTable[*sourceIterator];
                                        targetIterator++;
                                    }
                                    sourceIterator++;
                                }

                                // write the data to the temp file
                                while (1)
                                {
                                    if (WriteFile(hTarget, targetBuffer, (DWORD)(targetIterator - targetBuffer), &written, NULL) &&
                                        targetIterator - targetBuffer == (int)written)
                                        break;

                                WRITE_ERROR_CONVERT:

                                    DWORD err;
                                    err = GetLastError();

                                    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                    if (*dlgData.CancelWorker)
                                        goto CONVERT_ERROR;

                                    if (dlgData.SkipAllFileWrite)
                                        goto SKIP_CONVERT;

                                    int ret;
                                    ret = IDCANCEL;
                                    char* data[4];
                                    data[0] = (char*)&ret;
                                    data[1] = LoadStr(IDS_ERRORWRITINGFILE);
                                    data[2] = tmpFileName;
                                    if (hTarget != NULL && err == NO_ERROR && targetIterator - targetBuffer != (int)written)
                                        err = ERROR_DISK_FULL;
                                    data[3] = GetErrorText(err);
                                    SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                                    switch (ret)
                                    {
                                    case IDRETRY:
                                    {
                                        if (hSource == NULL && hTarget == NULL)
                                        {
                                            ClearReadOnlyAttr(tmpFileName); // ensure it can be deleted
                                            DeleteFile(tmpFileName);
                                            SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                                            goto CONVERT_AGAIN;
                                        }
                                        break;
                                    }

                                    case IDB_SKIPALL:
                                        dlgData.SkipAllFileWrite = TRUE;
                                    case IDB_SKIP:
                                    {
                                    SKIP_CONVERT:

                                        totalDone += size;
                                        if (hSource != NULL)
                                            HANDLES(CloseHandle(hSource));
                                        if (hTarget != NULL)
                                            HANDLES(CloseHandle(hTarget));
                                        ClearReadOnlyAttr(tmpFileName); // ensure it can be deleted
                                        DeleteFile(tmpFileName);
                                        SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                                        return TRUE;
                                    }

                                    case IDCANCEL:
                                        goto CONVERT_ERROR;
                                    }
                                }
                                WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                if (*dlgData.CancelWorker)
                                    goto CONVERT_ERROR;

                                operationDone += CQuadWord(read, 0);
                                SetProgress(hProgressDlg,
                                            CaclProg(operationDone, size),
                                            CaclProg(totalDone + operationDone, script->TotalSize), dlgData);
                            }
                            else
                            {
                                DWORD err = GetLastError();
                                WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                if (*dlgData.CancelWorker)
                                    goto CONVERT_ERROR;

                                if (dlgData.SkipAllFileRead)
                                    goto SKIP_CONVERT;

                                int ret = IDCANCEL;
                                char* data[4];
                                data[0] = (char*)&ret;
                                data[1] = LoadStr(IDS_ERRORREADINGFILE);
                                data[2] = name;
                                data[3] = GetErrorText(err);
                                SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                                switch (ret)
                                {
                                case IDRETRY:
                                    break;
                                case IDB_SKIPALL:
                                    dlgData.SkipAllFileRead = TRUE;
                                case IDB_SKIP:
                                    goto SKIP_CONVERT;
                                case IDCANCEL:
                                    goto CONVERT_ERROR;
                                }
                            }
                        }
                        // close the files and update the global progress
                        // do not reuse operationDone so the progress stays correct even if the file changes "under our feet"
                        HANDLES(CloseHandle(hSource));
                        if (!HANDLES(CloseHandle(hTarget))) // even after a failed call we assume the handle is closed,
                        {                                   // see https://forum.altap.cz/viewtopic.php?f=6&t=8455
                            hSource = hTarget = NULL;       // (it states that the target file can be deleted, so the handle was not left open)
                            goto WRITE_ERROR_CONVERT;
                        }
                        totalDone += size;
                        // restore attributes (write operations have trouble with read-only)
                        if (changeAttrs)
                            SetFileAttributes(tmpFileName, srcAttrs);
                        // overwrite the original file with the temp file
                        while (1)
                        {
                            ClearReadOnlyAttr(name); // ensure it can be deleted
                            if (DeleteFile(name))
                            {
                                while (1)
                                {
                                    if (SalMoveFile(tmpFileName, name))
                                        return TRUE; // success
                                    else
                                    {
                                        DWORD err = GetLastError();

                                        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                        if (*dlgData.CancelWorker)
                                            return FALSE;

                                        if (dlgData.SkipAllMoveErrors)
                                            return TRUE;

                                        int ret = IDCANCEL;
                                        char* data[4];
                                        data[0] = (char*)&ret;
                                        data[1] = tmpFileName;
                                        data[2] = name;
                                        data[3] = GetErrorText(err);
                                        SendMessage(hProgressDlg, WM_USER_DIALOG, 3, (LPARAM)data);
                                        switch (ret)
                                        {
                                        case IDRETRY:
                                            break;

                                        case IDB_SKIPALL:
                                            dlgData.SkipAllMoveErrors = TRUE;
                                        case IDB_SKIP:
                                            return TRUE;

                                        case IDCANCEL:
                                            return FALSE;
                                        }
                                    }
                                }
                            }
                            else
                            {
                                DWORD err = GetLastError();

                                WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                                if (*dlgData.CancelWorker)
                                {
                                CANCEL_CONVERT:

                                    ClearReadOnlyAttr(tmpFileName); // ensure it can be deleted
                                    DeleteFile(tmpFileName);
                                    return FALSE;
                                }

                                if (dlgData.SkipAllOverwriteErr)
                                    goto SKIP_OVERWRITE_ERROR;

                                int ret;
                                ret = IDCANCEL;
                                char* data[4];
                                data[0] = (char*)&ret;
                                data[1] = LoadStr(IDS_ERROROVERWRITINGFILE);
                                data[2] = name;
                                data[3] = GetErrorText(err);
                                SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                                switch (ret)
                                {
                                case IDRETRY:
                                    break;

                                case IDB_SKIPALL:
                                    dlgData.SkipAllOverwriteErr = TRUE;
                                case IDB_SKIP:
                                {
                                SKIP_OVERWRITE_ERROR:

                                    ClearReadOnlyAttr(tmpFileName); // ensure it can be deleted
                                    DeleteFile(tmpFileName);
                                    return TRUE;
                                }

                                case IDCANCEL:
                                    goto CANCEL_CONVERT;
                                }
                            }
                        }
                    }
                    else
                        goto TMP_OPEN_ERROR;
                }
                else
                {
                TMP_OPEN_ERROR:

                    DWORD err = GetLastError();

                    char fakeName[MAX_PATH]; // name of the temp file that cannot be created/opened
                    if (tmpFileExists)
                    {
                        strcpy(fakeName, tmpFileName);
                        ClearReadOnlyAttr(tmpFileName); // ensure it can be deleted
                        DeleteFile(tmpFileName);        // the temp file exists, try to remove it
                        tmpFileExists = FALSE;
                    }
                    else
                    {
                        // assemble a fictitious temp-file name for the failed creation attempt
                        char* s = tmpPath + strlen(tmpPath);
                        if (s > tmpPath && *(s - 1) == '\\')
                            s--;
                        memcpy(fakeName, tmpPath, s - tmpPath);
                        strcpy(fakeName + (s - tmpPath), "\\cnv0000.tmp");
                    }

                    WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
                    if (*dlgData.CancelWorker)
                        goto CANCEL_OPEN2;

                    if (dlgData.SkipAllFileOpenOut)
                        goto SKIP_OPEN_OUT;

                    int ret;
                    ret = IDCANCEL;
                    char* data[4];
                    data[0] = (char*)&ret;
                    data[1] = LoadStr(IDS_ERRORCREATINGTMPFILE);
                    data[2] = fakeName;
                    data[3] = GetErrorText(err);
                    SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
                    switch (ret)
                    {
                    case IDRETRY:
                        break;

                    case IDB_SKIPALL:
                        dlgData.SkipAllFileOpenOut = TRUE;
                    case IDB_SKIP:
                    {
                    SKIP_OPEN_OUT:

                        HANDLES(CloseHandle(hSource));
                        totalDone += size;
                        SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                        return TRUE;
                    }

                    case IDCANCEL:
                    {
                    CANCEL_OPEN2:

                        HANDLES(CloseHandle(hSource));
                        return FALSE;
                    }
                    }
                }
            }
        }
        else
        {
            DWORD err = GetLastError();
            if (invalidName)
                err = ERROR_INVALID_NAME;
            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
                return FALSE;

            if (dlgData.SkipAllFileOpenIn)
                goto SKIP_OPEN_IN;

            int ret;
            ret = IDCANCEL;
            char* data[4];
            data[0] = (char*)&ret;
            data[1] = LoadStr(IDS_ERROROPENINGFILE);
            data[2] = name;
            data[3] = GetErrorText(err);
            SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
            switch (ret)
            {
            case IDRETRY:
                break;

            case IDB_SKIPALL:
                dlgData.SkipAllFileOpenIn = TRUE;
            case IDB_SKIP:
            {
            SKIP_OPEN_IN:

                totalDone += size;
                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                return TRUE;
            }

            case IDCANCEL:
                return FALSE;
            }
        }
    }
}

static LONGLONG MetadataFileTime(const FILETIME& time)
{
    ULARGE_INTEGER value{};
    value.LowPart = time.dwLowDateTime;
    value.HighPart = time.dwHighDateTime;
    return static_cast<LONGLONG>(value.QuadPart);
}

// Metadata and delete retries use a prepared object identity so an accepted
// dialog cannot silently act on a different entry that replaced the selection.
static BOOL ExecuteVerifiedWorkerLeaf(HWND progress, const COperation& op, const Uac::PreparedLeaf* request,
                                      CProgressDlgData& dlgData, WPARAM promptKind, int errorTitle,
                                      bool shieldedOk = false, bool* nonEmptyDirectory = nullptr,
                                      DWORD preparationError = ERROR_SUCCESS)
{
    bool retryDeclined = false;
    for (;;)
    {
        WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE);
        if (*dlgData.CancelWorker)
            return FALSE;
        DWORD error = request ? request->ExecuteLocal() : preparationError;
        BOOL& skipAll = promptKind == WORKER_DIALOG_UAC_DELETE ? dlgData.SkipAllDeleteErr : dlgData.SkipAllChangeAttrs;
        if (error != ERROR_SUCCESS && skipAll)
            return TRUE;
        if (request && error == ERROR_ACCESS_DENIED)
        {
            const std::wstring display = SalPathRemoveExtendedPrefixW(op.SourceNameW.c_str());
            const std::string path = SalWideToMultiBytePath(display.c_str(), CP_UTF8);
            const bool acceptedShield = shieldedOk;
            Uac::LeafPrompt prompt{*request, path.c_str(), shieldedOk};
            prompt.retryDeclined = retryDeclined;
            shieldedOk = false;
            SendMessage(progress, WM_USER_DIALOG, promptKind, reinterpret_cast<LPARAM>(&prompt));
            if (prompt.result.unknown)
                return FALSE;
            error = prompt.result.error;
            if (promptKind == WORKER_DIALOG_UAC_DELETE && acceptedShield && error == ERROR_CANCELLED)
                return FALSE;
        }
        if (nonEmptyDirectory && error == ERROR_DIR_NOT_EMPTY)
        {
            *nonEmptyDirectory = true;
            return TRUE;
        }
        if (error == ERROR_SUCCESS)
            return TRUE;
        if (*dlgData.CancelWorker)
            return FALSE;
        int answer = IDCANCEL;
        char* data[] = {reinterpret_cast<char*>(&answer), LoadStr(errorTitle), op.SourceName, GetErrorText(error)};
        SendMessage(progress, WM_USER_DIALOG, 0, reinterpret_cast<LPARAM>(data));
        if (answer == IDB_SKIPALL)
            skipAll = TRUE;
        if (answer != IDRETRY)
            return answer == IDB_SKIP || answer == IDB_SKIPALL;
        retryDeclined = true;
    }
}

// Retry eligible permanent deletions against the selected or listing-derived
// identity; ordinary and incomplete directory paths keep their native flow.
static bool TryDeleteVerifiedLeaf(HWND progress, const COperation& op, COperations& script,
                                  CProgressDlgData& dlgData, BOOL& success, bool* nonEmptyDirectory,
                                  bool accessDenied)
{
    // Recheck the worker's actual policy in case it changed after building the script.
    const bool permanent = (dlgData.UseRecycleBin == 0 && !script.InvertRecycleBin) ||
                           ((dlgData.UseRecycleBin == 1 || dlgData.UseRecycleBin == 2) && script.InvertRecycleBin);
    if (!script.AllowPermanentDeleteBroker || !permanent || !op.SourceNameWValid ||
        FileNameIsInvalid(op.SourceName, TRUE))
        return false;

    if (op.Opcode == ocDeleteDir && static_cast<DWORD>(reinterpret_cast<DWORD_PTR>(op.TargetName)) == MAXDWORD)
        return false; // never retry a finalizer marked incomplete

    const std::wstring path = SalPathRemoveExtendedPrefixW(op.SourceNameW.c_str());
    const bool selected = script.PreparedDeleteRequest && path == script.PreparedDeletePath;
    const COperations::ProtectedFileSource* listed = nullptr;
    if (!selected && script.ProtectedFileSources)
    {
        const auto found = script.ProtectedFileSources->find(path);
        if (found != script.ProtectedFileSources->end())
            listed = &found->second;
    }
    if (op.Opcode == ocDeleteDir && !selected && !listed && !accessDenied)
        return false; // keep the ordinary RemoveDirectory path and its retry behavior
    Uac::PreparedLeaf localRequest;
    const Uac::PreparedLeaf* request = script.PreparedDeleteRequest.get();
    bool shielded = false;
    DWORD preparationError = ERROR_SUCCESS;
    if (selected)
    {
        if (op.Attr != script.PreparedDeleteAttrs)
        {
            success = FALSE;
            return true;
        }
        shielded = script.DeleteShieldAccepted;
        script.DeleteShieldAccepted = false;
    }
    else
    {
        request = nullptr;
        if (listed)
        {
            request = listed->Request.get();
            preparationError = listed->Error;
        }
        if (!request && !preparationError)
        {
            if ((op.OpFlags & OPFL_UAC_BRANCH_DELETE) && !accessDenied)
                return false; // keep the normal worker and its lock-recovery dialog
            if (!localRequest.PrepareDeleteLeaf(op.SourceNameW, op.Attr))
                return false;
            request = &localRequest;
        }
    }
    // The ordinary worker already confirmed H/S on a late access-denied retry.
    // Direct verified deletion must honor the same choice before any mutation.
    if (!accessDenied && op.Opcode == ocDeleteFile)
    {
        const auto decision = ConfirmDeleteFileAttributes(progress, op.SourceName, op.Attr, dlgData);
        if (decision != FileDeleteDecision::Proceed)
        {
            success = decision == FileDeleteDecision::Skip;
            return true;
        }
    }
    const int errorTitle = op.Opcode == ocDeleteDirLink ? IDS_ERRORDELETINGDIRLINK :
                           op.Opcode == ocDeleteDir ? IDS_ERRORDELETINGDIR : IDS_ERRORDELETINGFILE;
    success = ExecuteVerifiedWorkerLeaf(progress, op, request, dlgData, WORKER_DIALOG_UAC_DELETE,
                                        errorTitle, shielded, nonEmptyDirectory, preparationError);
    return true;
}

bool BuildBasicMetadataChange(DWORD expected, DWORD desired, const CChangeAttrsData& input,
                              Uac::MetadataChange& change)
{
    constexpr DWORD allowed = Uac::basicAttributes | FILE_ATTRIBUTE_NORMAL | FILE_ATTRIBUTE_DIRECTORY;
    const bool specialTimes = input.AllowSpecialMetadataTimes && Uac::IsSpecialTimestampFile(expected) &&
        expected == desired && !input.BasicMetadataSet && !input.BasicMetadataClear &&
        (input.ChangeTimeCreated || input.ChangeTimeAccessed || input.ChangeTimeModified);
    if (!input.AllowBasicMetadataBroker || (!specialTimes && ((expected | desired) & ~allowed) != 0) ||
        ((expected ^ desired) & FILE_ATTRIBUTE_DIRECTORY) != 0)
        return false;

    change = {};
    change.expectedAttributes = expected;
    const DWORD desiredBasic = desired & Uac::basicAttributes;
    if (desiredBasic != (expected & Uac::basicAttributes))
        change.attributes = desiredBasic ? desiredBasic : FILE_ATTRIBUTE_NORMAL;
    if (input.ChangeTimeCreated)
        change.created = MetadataFileTime(input.TimeCreated);
    if (input.ChangeTimeAccessed)
        change.accessed = MetadataFileTime(input.TimeAccessed);
    if (input.ChangeTimeModified)
        change.modified = MetadataFileTime(input.TimeModified);
    if ((input.ChangeTimeCreated && !change.created) || (input.ChangeTimeAccessed && !change.accessed) ||
        (input.ChangeTimeModified && !change.modified))
        return false;
    return true;
}

// Only eligible basic attributes and times are retried through the helper;
// unsupported metadata remains on the original error and retry path.
static bool TryChangeBasicMetadata(HWND progress, COperation& op, const CChangeAttrsData& input,
                                   CProgressDlgData& dlgData, BOOL& success, Uac::PreparedLeaf* protectedRequest)
{
    Uac::MetadataChange change{};
    const DWORD desired = static_cast<DWORD>(reinterpret_cast<DWORD_PTR>(op.TargetName));
    if (!op.SourceNameWValid || !BuildBasicMetadataChange(op.Attr, desired, input, change))
    {
        // A prepared protected request must never fall through to the legacy path-based mutation.
        success = FALSE;
        return protectedRequest != nullptr;
    }

    if (protectedRequest != nullptr)
    {
        success = ExecuteVerifiedWorkerLeaf(progress, op, protectedRequest, dlgData,
                                             WORKER_DIALOG_UAC_METADATA, IDS_ERRORCHANGINGATTRS, input.MetadataShieldedOk);
        return true;
    }

    Uac::PreparedLeaf request;
    if (!request.PrepareMetadata(op.SourceNameW, change, {input.BasicMetadataSet, input.BasicMetadataClear}))
        return false;
    success = ExecuteVerifiedWorkerLeaf(progress, op, &request, dlgData,
                                         WORKER_DIALOG_UAC_METADATA, IDS_ERRORCHANGINGATTRS, input.MetadataShieldedOk);
    return true;
}

BOOL DoChangeAttrs(HWND hProgressDlg, char* name, const CQuadWord& size, DWORD attrs,
                   COperations* script, CQuadWord& totalDone,
                   FILETIME* timeModified, FILETIME* timeCreated, FILETIME* timeAccessed,
                   BOOL& changeCompression, BOOL& changeEncryption, DWORD fileAttr,
                   CProgressDlgData& dlgData, const wchar_t* exactName)
{
    // if the path ends with a space/dot, we must append '\\'; otherwise
    // SetFileAttributes (and others) trims the spaces/dots and operates
    // on a different path
    std::wstring nameSetAttrs = WorkerOperationPathW(name, exactName);

    while (1)
    {
        DWORD error = ERROR_SUCCESS;
        BOOL showCompressErr = FALSE;
        BOOL showEncryptErr = FALSE;
        char* errTitle = NULL;
        if (changeCompression && (attrs & FILE_ATTRIBUTE_COMPRESSED) == 0)
        {
            error = UncompressFile(name, fileAttr, exactName);
            if (error != ERROR_SUCCESS)
            {
                errTitle = LoadStr(IDS_ERRORCOMPRESSING);
                if (error == ERROR_INVALID_FUNCTION)
                    showCompressErr = TRUE; // not supported
            }
        }
        if (error == ERROR_SUCCESS && changeEncryption && (attrs & FILE_ATTRIBUTE_ENCRYPTED) == 0)
        {
            error = MyDecryptFile(name, fileAttr, TRUE, exactName);
            if (error != ERROR_SUCCESS)
            {
                errTitle = LoadStr(IDS_ERRORENCRYPTING);
                if (error == ERROR_INVALID_FUNCTION)
                    showEncryptErr = TRUE; // not supported
            }
        }
        if (error == ERROR_SUCCESS && changeCompression && (attrs & FILE_ATTRIBUTE_COMPRESSED))
        {
            error = CompressFile(name, fileAttr, exactName);
            if (error != ERROR_SUCCESS)
            {
                errTitle = LoadStr(IDS_ERRORCOMPRESSING);
                if (error == ERROR_INVALID_FUNCTION)
                    showCompressErr = TRUE; // not supported
            }
        }
        if (error == ERROR_SUCCESS && changeEncryption && (attrs & FILE_ATTRIBUTE_ENCRYPTED))
        {
            BOOL cancelOper = FALSE;
            error = MyEncryptFile(hProgressDlg, name, fileAttr, attrs, dlgData, cancelOper, TRUE, exactName);
            if (*dlgData.CancelWorker || cancelOper)
                return FALSE;
            if (error != ERROR_SUCCESS)
            {
                errTitle = LoadStr(IDS_ERRORENCRYPTING);
                if (error == ERROR_INVALID_FUNCTION)
                    showEncryptErr = TRUE; // not supported
            }
        }
        if (showCompressErr || showEncryptErr)
        {
            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
                return FALSE;

            if (showCompressErr)
                changeCompression = FALSE;
            if (showEncryptErr)
                changeEncryption = FALSE;
            char* data[3];
            data[0] = LoadStr((showCompressErr && (attrs & FILE_ATTRIBUTE_COMPRESSED) || !showEncryptErr) ? IDS_ERRORCOMPRESSING : IDS_ERRORENCRYPTING);
            data[1] = name;
            data[2] = LoadStr((showCompressErr && (attrs & FILE_ATTRIBUTE_COMPRESSED) || !showEncryptErr) ? IDS_COMPRNOTSUPPORTED : IDS_ENCRYPNOTSUPPORTED);
            SendMessage(hProgressDlg, WM_USER_DIALOG, 5, (LPARAM)data);
            error = ERROR_SUCCESS;
        }
        if (error == ERROR_SUCCESS && SetFileAttributesW(nameSetAttrs.c_str(), attrs))
        {
            BOOL isDir = ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0);
            // if any of the timestamps need to be set
            if (timeModified != NULL || timeCreated != NULL || timeAccessed != NULL)
            {
                HANDLE file;
                if (attrs & FILE_ATTRIBUTE_READONLY)
                    SetFileAttributesW(nameSetAttrs.c_str(), attrs & (~FILE_ATTRIBUTE_READONLY));
                file = HANDLES_Q(CreateFileW(nameSetAttrs.c_str(), GENERIC_READ | GENERIC_WRITE,
                                            FILE_SHARE_READ | FILE_SHARE_WRITE,
                                            NULL, OPEN_EXISTING, isDir ? FILE_FLAG_BACKUP_SEMANTICS : 0, NULL));
                if (file != INVALID_HANDLE_VALUE)
                {
                    FILETIME ftCreated, ftAccessed, ftModified;
                    // Preserve the Windows failure before CloseHandle/attribute restore.
                    // A failed read must never feed uninitialized times to SetFileTime.
                    if (!GetFileTime(file, &ftCreated, &ftAccessed, &ftModified))
                        error = GetLastError();
                    else
                    {
                        if (timeCreated != NULL)
                            ftCreated = *timeCreated;
                        if (timeAccessed != NULL)
                            ftAccessed = *timeAccessed;
                        if (timeModified != NULL)
                            ftModified = *timeModified;
                        if (!SetFileTime(file, &ftCreated, &ftAccessed, &ftModified))
                            error = GetLastError();
                    }
                    HANDLES(CloseHandle(file));
                    if ((attrs & FILE_ATTRIBUTE_READONLY) &&
                        !SetFileAttributesW(nameSetAttrs.c_str(), attrs) && error == ERROR_SUCCESS)
                        error = GetLastError();
                    if (error != ERROR_SUCCESS)
                        goto SHOW_ERROR;
                }
                else
                {
                    error = GetLastError();
                    if (attrs & FILE_ATTRIBUTE_READONLY)
                        SetFileAttributesW(nameSetAttrs.c_str(), attrs);
                    goto SHOW_ERROR;
                }
            }
            totalDone += size;
            SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
            return TRUE;
        }
        else
        {
        SHOW_ERROR:

            if (error == ERROR_SUCCESS)
                error = GetLastError();
            if (errTitle == NULL)
                errTitle = LoadStr(IDS_ERRORCHANGINGATTRS);

            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE); // if we should be in suspend mode, wait ...
            if (*dlgData.CancelWorker)
                return FALSE;

            if (dlgData.SkipAllChangeAttrs)
                goto SKIP_ATTRS_ERROR;

            int ret;
            ret = IDCANCEL;
            char* data[4];
            data[0] = (char*)&ret;
            data[1] = errTitle;
            data[2] = name;
            data[3] = GetErrorText(error);
            SendMessage(hProgressDlg, WM_USER_DIALOG, 0, (LPARAM)data);
            switch (ret)
            {
            case IDRETRY:
                break;

            case IDB_SKIPALL:
                dlgData.SkipAllChangeAttrs = TRUE;
            case IDB_SKIP:
            {
            SKIP_ATTRS_ERROR:

                totalDone += size;
                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                return TRUE;
            }

            case IDCANCEL:
                return FALSE;
            }
        }
    }
}

// Parallel streams deliberately use direct wide-handle I/O only for the narrow, safe fast path:
// regular default data streams whose targets are new or whose replacement was authorized before
// the batch starts. Operations that can prompt, preserve security, copy ADS, or move data retain
// the established sequential DoCopyFile/DoMoveFile path below.
struct CParallelCopyBatch;

struct CParallelCopyTask
{
    CParallelCopyBatch* Batch;
    int ScriptIndex;
    COperation* Operation;
    std::wstring Source;
    std::wstring Target;
    HANDLE Input;
    HANDLE Thread;
    volatile LONG Cancel;
    BOOL Success;
    BOOL Finished;
    BOOL ReplaceTarget;
    BOOL DeleteOnFailure;
    BOOL SourceIdentityValid;
    DWORD SourceVolumeSerial;
    ULONGLONG SourceFileIndex;
    DWORD TargetVolumeSerial;
    ULONGLONG TargetFileIndex;
    BOOL OutputIdentityValid;
    DWORD OutputVolumeSerial;
    ULONGLONG OutputFileIndex;
    DWORD FinalAttributes;
    int Progress;
    BOOL ProgressCompensated;
    ULONGLONG LeaseGeneration;

    CParallelCopyTask() : Batch(NULL), ScriptIndex(-1), Operation(NULL), Input(INVALID_HANDLE_VALUE), Thread(NULL), Cancel(0), Success(FALSE), Finished(FALSE), ReplaceTarget(FALSE), DeleteOnFailure(FALSE), SourceIdentityValid(FALSE), SourceVolumeSerial(0), SourceFileIndex(0), TargetVolumeSerial(0), TargetFileIndex(0), OutputIdentityValid(FALSE), OutputVolumeSerial(0), OutputFileIndex(0), FinalAttributes(0), Progress(0), ProgressCompensated(FALSE), LeaseGeneration(0) {}
};

struct CParallelCopyBatch
{
    HWND ProgressDialog;
    CProgressDlgData* DialogData;
    int SlotCount;
    CParallelCopyTask* ActiveTasks[COPYMOVE_MAX_PARALLEL_STREAMS];
    int DisplayCount;
    BOOL ResetSlots;
    COperations* Script;
    CQuadWord BaseDone;
    CQuadWord CompletedDone;
    CRITICAL_SECTION CS;
    char OperationText[50];
    char PrepositionText[50];
};

static BOOL ParallelHandleHasNamedStreams(HANDLE file, BOOL& hasNamedStreams);


struct CParallelProgressOwnedData
{
    CParallelProgressData Data; // first: FreeParallelProgressMessage recovers this owner
    std::string Text[COPYMOVE_MAX_PARALLEL_STREAMS][4];
};

CParallelProgressData* AllocateParallelProgressMessage(const CParallelProgressData& source)
{
#ifdef new
#undef new
#define RESTORE_PARALLEL_PROGRESS_DEBUG_NEW_MACRO
#endif
    CParallelProgressOwnedData* owned = new (std::nothrow) CParallelProgressOwnedData;
#ifdef RESTORE_PARALLEL_PROGRESS_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_PARALLEL_PROGRESS_DEBUG_NEW_MACRO
#endif
    if (owned == NULL)
        return NULL;
    owned->Data = source;
    owned->Data.Owner = owned;
    for (int slot = 0; slot < COPYMOVE_MAX_PARALLEL_STREAMS; ++slot)
    {
        owned->Text[slot][0] = source.Streams[slot].Operation != NULL ? source.Streams[slot].Operation : "";
        owned->Text[slot][1] = source.Streams[slot].Source != NULL ? source.Streams[slot].Source : "";
        owned->Text[slot][2] = source.Streams[slot].Preposition != NULL ? source.Streams[slot].Preposition : "";
        owned->Text[slot][3] = source.Streams[slot].Target != NULL ? source.Streams[slot].Target : "";
        owned->Data.Streams[slot].Operation = owned->Text[slot][0].c_str();
        owned->Data.Streams[slot].Source = owned->Text[slot][1].c_str();
        owned->Data.Streams[slot].Preposition = owned->Text[slot][2].c_str();
        owned->Data.Streams[slot].Target = owned->Text[slot][3].c_str();
    }
    return &owned->Data;
}

void FreeParallelProgressMessage(CParallelProgressData* data)
{
    if (data != NULL)
        delete static_cast<CParallelProgressOwnedData*>(data->Owner);
}

static void UpdateParallelCopyProgress(CParallelCopyBatch* batch)
{
    CParallelProgressData progress;
    memset(&progress, 0, sizeof(progress));
    CQuadWord progressDone = batch->BaseDone;
    HANDLES(EnterCriticalSection(&batch->CS));
    progress.DisplayCount = batch->DisplayCount;
    progress.ResetSlots = batch->ResetSlots;
    batch->ResetSlots = FALSE;
    progress.ActiveCount = batch->SlotCount;
    for (int slot = 0; slot < batch->SlotCount; slot++)
    {
        CParallelCopyTask& task = *batch->ActiveTasks[slot];
        CParallelProgressStreamData& stream = progress.Streams[slot];
        if (task.Thread != NULL && !task.Finished)
        {
            stream.Active = TRUE;
            stream.Operation = batch->OperationText;
            stream.Source = task.Operation->SourceName;
            stream.Preposition = batch->PrepositionText;
            stream.Target = task.Operation->TargetName;
            stream.Progress = task.Progress;
            progressDone += (task.Operation->Size * CQuadWord((DWORD)task.Progress, 0)) / CQuadWord(1000, 0);
        }
        else if (task.Finished && task.Success)
        {
            progressDone += task.Operation->Size;
            progress.ResetSlots = TRUE;
        }
    }
    progressDone += batch->CompletedDone;
    HANDLES(LeaveCriticalSection(&batch->CS));

    // Scan-ahead must never wait for a modal progress-thread dialog. Publish an
    // owned immutable snapshot; the dialog releases it on delivery or teardown.
    *batch->DialogData->OperationProgress = 0;
    *batch->DialogData->SummaryProgress = CaclProg(progressDone, batch->Script->TotalSize);
    if (batch->Script->CopyMoveConflictMode == CMCM_SCAN_AHEAD)
    {
        CParallelProgressData* posted = AllocateParallelProgressMessage(progress);
        if (posted != NULL && !PostMessage(batch->ProgressDialog, WM_USER_SETDIALOG,
                                           (WPARAM)posted, 2))
            FreeParallelProgressMessage(posted);
    }
    else
        SendMessage(batch->ProgressDialog, WM_USER_SETDIALOG, (WPARAM)&progress, 1);
}

struct ParallelCloneCancel
{
    CParallelCopyBatch* Batch;
    CParallelCopyTask* Task;
};

static BOOL ParallelCloneCancelled(void* context)
{
    ParallelCloneCancel* cancel = static_cast<ParallelCloneCancel*>(context);
    return cancel == NULL || cancel->Batch == NULL || cancel->Batch->DialogData == NULL ||
           cancel->Batch->DialogData->CancelWorker == NULL ||
           *cancel->Batch->DialogData->CancelWorker ||
           (cancel->Task != NULL && InterlockedCompareExchange(&cancel->Task->Cancel, 0, 0) != 0);
}

static BOOL ParallelCopyFileW(CParallelCopyTask* task)
{
    if (task == NULL || task->Batch == NULL)
        return FALSE;
    CParallelCopyBatch* batch = task->Batch;
    HANDLE input = task->Input;
    task->Input = INVALID_HANDLE_VALUE;
    if (input == INVALID_HANDLE_VALUE)
        return FALSE;
    struct CScopedParallelHandle
    {
        HANDLE Value;
        explicit CScopedParallelHandle(HANDLE value) : Value(value) {}
        ~CScopedParallelHandle() { Close(); }
        BOOL Close()
        {
            if (Value == INVALID_HANDLE_VALUE) return TRUE;
            HANDLE value = Value;
            Value = INVALID_HANDLE_VALUE;
            return HANDLES(CloseHandle(value));
        }
    } inputOwner(input);
    BY_HANDLE_FILE_INFORMATION inputInfo;
    if (task->SourceIdentityValid &&
        (!GetFileInformationByHandle(input, &inputInfo) ||
         inputInfo.dwVolumeSerialNumber != task->SourceVolumeSerial ||
         (((ULONGLONG)inputInfo.nFileIndexHigh << 32) | inputInfo.nFileIndexLow) !=
             task->SourceFileIndex))
    {
        inputOwner.Close();
        return FALSE;
    }
    while (WaitForSingleObject(batch->DialogData->WorkerNotSuspended, 100) == WAIT_TIMEOUT)
    {
        if (*batch->DialogData->CancelWorker ||
            InterlockedCompareExchange(&task->Cancel, 0, 0) != 0 ||
            batch->Script->IsParallelCopyDisabled())
        {
            inputOwner.Close();
            return FALSE;
        }
    }
    if (*batch->DialogData->CancelWorker ||
        InterlockedCompareExchange(&task->Cancel, 0, 0) != 0 ||
        batch->Script->IsParallelCopyDisabled())
    {
        inputOwner.Close();
        return FALSE;
    }
    // Allocate before opening or truncating the destination: allocation
    // failure can then stop without damaging an existing target.
    const DWORD bufferSize = 1024 * 1024;
    struct CScopedCopyBuffer
    {
        BYTE* Data;
        explicit CScopedCopyBuffer(DWORD size) : Data((BYTE*)malloc(size)) {}
        ~CScopedCopyBuffer() { free(Data); }
    } allocation(bufferSize);
    BYTE* buffer = allocation.Data;
    if (buffer == NULL)
    {
        inputOwner.Close();
        return FALSE;
    }
    // Allocation may take time. Recheck cancellation and pause, then perform
    // the scan-ahead lease check before touching the target. This does not
    // atomically exclude a later state change.
    while (WaitForSingleObject(batch->DialogData->WorkerNotSuspended, 100) == WAIT_TIMEOUT)
    {
        if (*batch->DialogData->CancelWorker ||
            InterlockedCompareExchange(&task->Cancel, 0, 0) != 0 ||
            batch->Script->IsParallelCopyDisabled())
        {
            inputOwner.Close();
            return FALSE;
        }
    }
    if (*batch->DialogData->CancelWorker ||
        InterlockedCompareExchange(&task->Cancel, 0, 0) != 0 ||
        batch->Script->IsParallelCopyDisabled())
    {
        inputOwner.Close();
        return FALSE;
    }
    try
    {
        if (batch->Script->CopyMoveConflictMode == CMCM_SCAN_AHEAD &&
            !batch->Script->ValidateParallelCopyLeaseForSideEffect(task->ScriptIndex, task->LeaseGeneration))
            return FALSE;
    }
    catch (const std::bad_alloc&)
    {
        // No destination handle has been opened yet. The batch handles this
        // as an ordinary failed task and releases its outstanding lease.
        return FALSE;
    }
    HANDLE output = HANDLES_Q(CreateFileW(task->Target.c_str(), GENERIC_WRITE | FILE_READ_ATTRIBUTES,
                                          0, NULL,
                                          task->ReplaceTarget ? OPEN_EXISTING : CREATE_NEW,
                                          FILE_FLAG_SEQUENTIAL_SCAN, NULL));
    if (output == INVALID_HANDLE_VALUE)
    {
        inputOwner.Close();
        return FALSE;
    }
    CScopedParallelHandle outputOwner(output);
    BY_HANDLE_FILE_INFORMATION outputInfo;
    if (!GetFileInformationByHandle(output, &outputInfo) ||
        task->ReplaceTarget &&
            (outputInfo.dwVolumeSerialNumber != task->TargetVolumeSerial ||
             (((ULONGLONG)outputInfo.nFileIndexHigh << 32) | outputInfo.nFileIndexLow) !=
                 task->TargetFileIndex))
    {
        outputOwner.Close();
        inputOwner.Close();
        return FALSE;
    }
    if (!task->ReplaceTarget)
    {
        task->DeleteOnFailure = TRUE;
        task->OutputIdentityValid = TRUE;
        task->OutputVolumeSerial = outputInfo.dwVolumeSerialNumber;
        task->OutputFileIndex = ((ULONGLONG)outputInfo.nFileIndexHigh << 32) |
                                outputInfo.nFileIndexLow;
    }
    else
    {
        BOOL hasNamedStreams = TRUE;
        if ((outputInfo.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_READONLY |
                                             FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) != 0 ||
            !ParallelHandleHasNamedStreams(output, hasNamedStreams) || hasNamedStreams)
        {
            outputOwner.Close();
            inputOwner.Close();
            return FALSE;
        }
        LARGE_INTEGER zero;
        zero.QuadPart = 0;
        if (!SetFilePointerEx(output, zero, NULL, FILE_BEGIN) || !SetEndOfFile(output))
        {
            outputOwner.Close();
            inputOwner.Close();
            return FALSE;
        }
        task->DeleteOnFailure = TRUE;
        task->OutputIdentityValid = TRUE;
        task->OutputVolumeSerial = outputInfo.dwVolumeSerialNumber;
        task->OutputFileIndex = ((ULONGLONG)outputInfo.nFileIndexHigh << 32) |
                                outputInfo.nFileIndexLow;
    }

    BOOL success = TRUE;
    CQuadWord copied(0, 0);
    BOOL useSpeedLimit = FALSE;
    DWORD speedLimit = 0;
    batch->Script->GetSpeedLimit(&useSpeedLimit, &speedLimit);
    ParallelCloneCancel cancelContext;
    cancelContext.Batch = batch;
    cancelContext.Task = task;
    const BOOL blockCloned = !useSpeedLimit && task->Operation != NULL &&
                             TryRefsBlockClone(input, output, task->Operation->FileSize.Value,
                                               ParallelCloneCancelled, &cancelContext);
    if (blockCloned)
    {
        copied = task->Operation->FileSize;
        unsigned __int64 remaining = copied.Value;
        while (remaining > 0)
        {
            const DWORD chunk = remaining > 0x40000000 ? 0x40000000 : static_cast<DWORD>(remaining);
            batch->Script->AddParallelCopyBytes(chunk, bufferSize);
            remaining -= chunk;
        }
        HANDLES(EnterCriticalSection(&batch->CS));
        task->Progress = 999;
        HANDLES(LeaveCriticalSection(&batch->CS));
    }
    while (success && !blockCloned)
    {
        while (WaitForSingleObject(batch->DialogData->WorkerNotSuspended, 100) == WAIT_TIMEOUT)
        {
            if (*batch->DialogData->CancelWorker ||
                InterlockedCompareExchange(&task->Cancel, 0, 0) != 0 ||
                batch->Script->IsParallelCopyDisabled())
            {
                success = FALSE;
                break;
            }
        }
        if (!success)
            break;
        if (*batch->DialogData->CancelWorker ||
            InterlockedCompareExchange(&task->Cancel, 0, 0) != 0)
        {
            success = FALSE;
            break;
        }
        BOOL useSpeedLimit;
        DWORD speedLimit;
        batch->Script->GetSpeedLimit(&useSpeedLimit, &speedLimit);
        if (useSpeedLimit)
        {
            success = FALSE; // retry through the aggregate legacy limiter
            break;
        }
        DWORD read = 0;
        if (!ReadFile(input, buffer, bufferSize, &read, NULL))
        {
            success = FALSE;
            break;
        }
        if (read == 0)
            break;
        DWORD writtenTotal = 0;
        while (writtenTotal < read)
        {
            DWORD written = 0;
            if (!WriteFile(output, buffer + writtenTotal, read - writtenTotal, &written, NULL) || written == 0)
            {
                success = FALSE;
                break;
            }
            writtenTotal += written;
            copied += CQuadWord(written, 0);
            batch->Script->AddParallelCopyBytes(written, bufferSize);
            int progress = task->Operation->FileSize.Value != 0
                               ? (int)((copied * CQuadWord(1000, 0) / task->Operation->FileSize).Value)
                               : 0;
            HANDLES(EnterCriticalSection(&batch->CS));
            task->Progress = progress >= 1000 ? 999 : progress;
            HANDLES(LeaveCriticalSection(&batch->CS));
        }
    }
    if (success && copied != task->Operation->FileSize)
        success = FALSE;
    FILETIME lastWrite;
    if (success && (!GetFileTime(input, NULL, NULL, &lastWrite) ||
                    !SetFileTime(output, NULL, NULL, &lastWrite)))
        success = FALSE;
    if (success)
    {
        FILE_BASIC_INFO basicInfo;
        if (!GetFileInformationByHandleEx(output, FileBasicInfo, &basicInfo, sizeof(basicInfo)))
            success = FALSE;
        else
        {
            basicInfo.FileAttributes = task->FinalAttributes;
            if (!SetFileInformationByHandle(output, FileBasicInfo, &basicInfo, sizeof(basicInfo)))
                success = FALSE;
        }
    }
    if (!outputOwner.Close())
        success = FALSE;
    inputOwner.Close();
    return success;
}

static void DeleteParallelCopyOutput(CParallelCopyTask& task)
{
    if (!task.DeleteOnFailure || !task.OutputIdentityValid ||
        task.ReplaceTarget && task.Success)
        return;
    HANDLE file = HANDLES_Q(CreateFileW(task.Target.c_str(), DELETE | FILE_READ_ATTRIBUTES,
                                        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                        NULL, OPEN_EXISTING, 0, NULL));
    if (file == INVALID_HANDLE_VALUE)
        return;
    BY_HANDLE_FILE_INFORMATION info;
    if (GetFileInformationByHandle(file, &info))
    {
        ULONGLONG fileIndex = ((ULONGLONG)info.nFileIndexHigh << 32) | info.nFileIndexLow;
        if (info.dwVolumeSerialNumber == task.OutputVolumeSerial &&
            fileIndex == task.OutputFileIndex)
        {
            FILE_BASIC_INFO basicInfo;
            if (GetFileInformationByHandleEx(file, FileBasicInfo, &basicInfo, sizeof(basicInfo)) &&
                (basicInfo.FileAttributes & FILE_ATTRIBUTE_READONLY) != 0)
            {
                basicInfo.FileAttributes &= ~FILE_ATTRIBUTE_READONLY;
                SetFileInformationByHandle(file, FileBasicInfo, &basicInfo, sizeof(basicInfo));
            }
            FILE_DISPOSITION_INFO disposition;
            disposition.DeleteFile = TRUE;
            SetFileInformationByHandle(file, FileDispositionInfo, &disposition, sizeof(disposition));
        }
    }
    HANDLES(CloseHandle(file));
}

static BOOL OpenParallelCopyInput(CParallelCopyTask& task)
{
    HANDLE input = HANDLES_Q(CreateFileW(task.Source.c_str(), GENERIC_READ,
                                         FILE_SHARE_READ,
                                         NULL, OPEN_EXISTING,
                                         FILE_FLAG_SEQUENTIAL_SCAN, NULL));
    if (input == INVALID_HANDLE_VALUE)
        return FALSE;
    BY_HANDLE_FILE_INFORMATION info;
    if (!GetFileInformationByHandle(input, &info) ||
        !task.SourceIdentityValid ||
        info.dwVolumeSerialNumber != task.SourceVolumeSerial ||
        (((ULONGLONG)info.nFileIndexHigh << 32) | info.nFileIndexLow) !=
            task.SourceFileIndex)
    {
        HANDLES(CloseHandle(input));
        return FALSE;
    }
    task.Input = input;
    return TRUE;
}

static void CloseUnusedParallelCopyInputs(std::deque<CParallelCopyTask>& tasks)
{
    for (std::deque<CParallelCopyTask>::iterator task = tasks.begin();
         task != tasks.end(); ++task)
        if (task->Input != INVALID_HANDLE_VALUE)
        {
            HANDLES(CloseHandle(task->Input));
            task->Input = INVALID_HANDLE_VALUE;
        }
}

BOOL COperations::IsParallelCopyDisabled()
{
    HANDLES(EnterCriticalSection(&StatusCS));
    BOOL disabled = ParallelCopyDisabled;
    HANDLES(LeaveCriticalSection(&StatusCS));
    return disabled;
}

static DWORD WINAPI ParallelCopyThreadProc(LPVOID parameter)
{
    CParallelCopyTask* task = (CParallelCopyTask*)parameter;
    if (task->Operation != NULL)
        OperationJournalRecord("copy", task->Operation->SourceName, task->Operation->TargetName, "pending");
    const BOOL success = ParallelCopyFileW(task);
    if (task->Operation != NULL)
        JournalFileItem("copy", task->Operation, !success);
    HANDLES(EnterCriticalSection(&task->Batch->CS));
    task->Success = success;
    task->Progress = success ? 1000 : task->Progress;
    task->Finished = TRUE;
    HANDLES(LeaveCriticalSection(&task->Batch->CS));
    return 0;
}

static BOOL CanUseParallelCopy(const COperations* script, const COperation* operation)
{
    return script->IsCopyOperation && !script->DeferredTransferTarget &&
           (!(operation->OpFlags & OPFL_UAC_TREE_ENTRY) || !script->CopySource || !script->CopySource->Session) &&
           script->CopyMoveTransferMode == CMS_STORAGE_AWARE &&
           !script->CopySecurity && !script->CopyAttrs && !script->OverwriteOlder &&
           operation->Opcode == ocCopyFile &&
           (operation->OpFlags & (OPFL_COPY_ADS | OPFL_AS_ENCRYPTED | OPFL_UAC_TRANSFER_SOURCE)) == 0 &&
           !FileNameIsInvalid(operation->SourceName, TRUE) && !FileNameIsInvalid(operation->TargetName, TRUE);
}

// Scan-ahead decisions must still refer to the same target before a worker
// applies an injected overwrite decision to a broker-mediated operation.
static BOOL ValidateInjectedTargetIdentity(COperation* operation, CProgressDlgData& dialogData)
{
    if (!dialogData.ConflictDecisionInjected || !dialogData.InjectedTargetIdentityValid) return TRUE;
    std::wstring target = GetParallelCopyPathW(operation, FALSE);
    if (target.empty()) return FALSE;
    target = SalPathAddExtendedPrefixW(target.c_str());
    if (operation->ScannedTargetRevision.attributes)
    {
        HANDLE file = HANDLES_Q(CreateFileW(target.c_str(), FILE_READ_ATTRIBUTES,
                                            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                            OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
        if (file == INVALID_HANDLE_VALUE)
            return FALSE;
        Uac::ArchiveRevision current;
        const bool captured = Uac::CaptureOverwriteRevision(file, current);
        const DWORD error = captured ? ERROR_SUCCESS : GetLastError();
        const bool matches = captured && Uac::SameFileRevision(operation->ScannedTargetRevision, current);
        HANDLES(CloseHandle(file));
        if (!captured) SetLastError(error ? error : ERROR_GEN_FAILURE);
        else if (!matches) SetLastError(ERROR_FILE_INVALID);
        return matches;
    }
    DWORD volumeSerial;
    ULONGLONG fileIndex;
    if (!GetParallelFileIdentity(target, volumeSerial, fileIndex)) return FALSE;
    const bool matches = volumeSerial == dialogData.InjectedTargetVolumeSerial &&
                         fileIndex == dialogData.InjectedTargetFileIndex;
    if (!matches) SetLastError(ERROR_FILE_INVALID);
    return matches;
}

static BOOL CanPrepareParallelDirectory(const COperations* script, const COperation* operation);

static int GetParallelCopyLimit(const COperations* script)
{
    int limit = StorageUse_GetParallelFileLimit(&script->StorageUse,
                                                Configuration.CopyMoveSsdParallelFiles,
                                                Configuration.CopyMoveNvmeParallelFiles);
    return limit > COPYMOVE_MAX_PARALLEL_STREAMS ? COPYMOVE_MAX_PARALLEL_STREAMS : limit;
}

int GetCopyOperationStreamDemand(COperations* script, int ssdLimit, int nvmeLimit)
{
    if (script == NULL || script->IsParallelCopyDisabled())
        return 1;
    int limit = StorageUse_GetParallelFileLimit(&script->StorageUse, ssdLimit, nvmeLimit);
    if (limit < 2)
        return 1;
    if (limit > COPYMOVE_MAX_PARALLEL_STREAMS)
        limit = COPYMOVE_MAX_PARALLEL_STREAMS;

    // Scan-ahead reserves operation capability, not the currently contiguous
    // admission window. Directory preparation and unresolved conflicts affect
    // ready leases, but do not reduce the operation-latched stream geometry.
    if (script->CopyMoveConflictMode == CMCM_SCAN_AHEAD)
    {
        int eligible = 0;
        for (int index = 0; index < script->Count && eligible < limit; ++index)
            if (CanUseParallelCopy(script, &script->At(index)))
                ++eligible;
        return eligible >= 2 ? eligible : 1;
    }

    int demand = 1;
    for (int first = 0; first < script->Count; first++)
    {
        if (script->At(first).Opcode != ocCopyFile)
            continue;
        int count = 0;
        for (int index = first; index < script->Count && count < limit; index++)
        {
            COperation* operation = &script->At(index);
            if (operation->Opcode == ocCopyFile)
            {
                if (!CanUseParallelCopy(script, operation))
                    break;
                count++;
            }
            else if (operation->Opcode == ocCreateDir)
            {
                if (!CanPrepareParallelDirectory(script, operation))
                    break;
            }
            else if (operation->Opcode != ocCopyDirTime &&
                     operation->Opcode != ocLabelForSkipOfCreateDir)
                break;
        }
        if (count >= 2 && count > demand)
            demand = count;
    }
    return demand;
}

static std::wstring GetParallelCopyPathW(const COperation* operation, BOOL source)
{
    const std::wstring& widePath = source ? operation->SourceNameW : operation->TargetNameW;
    if (source ? operation->SourceNameWValid : operation->TargetNameWValid)
        return widePath;
    const char* narrowPath = source ? operation->SourceName : operation->TargetName;
    if (narrowPath == NULL || narrowPath[0] == 0)
        return std::wstring();
    int chars = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, narrowPath, -1, NULL, 0);
    UINT codePage = CP_UTF8;
    if (chars == 0 && GetACP() != CP_UTF8)
    {
        codePage = CP_ACP;
        chars = MultiByteToWideChar(codePage, 0, narrowPath, -1, NULL, 0);
    }
    if (chars == 0)
        return std::wstring();
    std::wstring converted(chars, L'\0');
    if (MultiByteToWideChar(codePage, codePage == CP_UTF8 ? MB_ERR_INVALID_CHARS : 0,
                            narrowPath, -1, &converted[0], chars) == 0)
        return std::wstring();
    converted.resize(chars - 1);
    return converted;
}

static BOOL CanReplaceInParallel(DWORD attributes, const CProgressDlgData& dialogData)
{
    if (!dialogData.OverwriteAll && dialogData.CnfrmFileOver)
        return FALSE;
    // Keep special targets on DoCopyFile, which owns their confirmations and
    // read-only/hidden/system attribute handling.
    return (attributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_READONLY |
                          FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) == 0;
}

static BOOL ParallelHandleHasNamedStreams(HANDLE file, BOOL& hasNamedStreams)
{
    hasNamedStreams = TRUE;
    if (DynNtQueryInformationFile == NULL)
        return FALSE;
    const ULONG bufferSize = 65535;
    BYTE* buffer = (BYTE*)malloc(bufferSize);
    if (buffer == NULL)
        return FALSE;
    IO_STATUS_BLOCK ioStatus;
    NTSTATUS status = DynNtQueryInformationFile(file, &ioStatus, buffer,
                                                bufferSize, FileStreamInformation);
    if (status == 0)
    {
        hasNamedStreams = FALSE;
        PFILE_STREAM_INFORMATION stream = (PFILE_STREAM_INFORMATION)buffer;
        if (ioStatus.Information > 0)
        {
            while (1)
            {
                if (stream->NameLength != 7 * sizeof(wchar_t) ||
                    _memicmp(stream->Name, L"::$DATA", 7 * sizeof(wchar_t)) != 0)
                {
                    hasNamedStreams = TRUE;
                    break;
                }
                if (stream->NextEntry == 0)
                    break;
                stream = (PFILE_STREAM_INFORMATION)((BYTE*)stream + stream->NextEntry);
            }
        }
    }
    free(buffer);
    return status == 0;
}

static BOOL GetParallelFileIdentity(const std::wstring& path, DWORD& volumeSerial,
                                    ULONGLONG& fileIndex)
{
    HANDLE file = HANDLES_Q(CreateFileW(path.c_str(), FILE_READ_ATTRIBUTES,
                                        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                        NULL, OPEN_EXISTING, 0, NULL));
    if (file == INVALID_HANDLE_VALUE)
        return FALSE;
    BY_HANDLE_FILE_INFORMATION info;
    BOOL success = GetFileInformationByHandle(file, &info);
    const DWORD error = success ? ERROR_SUCCESS : GetLastError();
    HANDLES(CloseHandle(file));
    if (success)
    {
        volumeSerial = info.dwVolumeSerialNumber;
        fileIndex = ((ULONGLONG)info.nFileIndexHigh << 32) | info.nFileIndexLow;
    }
    else
        SetLastError(error ? error : ERROR_GEN_FAILURE);
    return success;
}

static BOOL GetParallelDirectoryIdentity(const std::wstring& path, DWORD& volumeSerial,
                                         ULONGLONG& fileIndex)
{
    HANDLE directory = HANDLES_Q(CreateFileW(path.c_str(), FILE_READ_ATTRIBUTES,
                                             FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                             NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL));
    if (directory == INVALID_HANDLE_VALUE) return FALSE;
    BY_HANDLE_FILE_INFORMATION info;
    const BOOL queried = GetFileInformationByHandle(directory, &info);
    const DWORD error = queried ? ERROR_DIRECTORY : GetLastError();
    BOOL success = queried && (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
    HANDLES(CloseHandle(directory));
    if (success)
    {
        volumeSerial = info.dwVolumeSerialNumber;
        fileIndex = ((ULONGLONG)info.nFileIndexHigh << 32) | info.nFileIndexLow;
    }
    else
        SetLastError(error ? error : ERROR_GEN_FAILURE);
    return success;
}

static BOOL CanPrepareParallelDirectory(const COperations* script, const COperation* operation)
{
    return script != NULL && operation != NULL && operation->Opcode == ocCreateDir &&
           !script->CopyAttrs && !script->CopySecurity &&
           (operation->OpFlags & (OPFL_COPY_ADS | OPFL_AS_ENCRYPTED | OPFL_UAC_TREE_ROOT)) == 0 &&
           !FileNameIsInvalid(operation->TargetName, TRUE,
                              (operation->OpFlags & OPFL_IGNORE_INVALID_NAME) != 0);
}

struct CPreparedParallelDirectory
{
    COperation* Operation;
    DWORD OriginalAttr;
    BOOL Created;
    int ScriptIndex;
    DWORD VolumeSerial;
    ULONGLONG FileIndex;
    std::wstring Target;

    CPreparedParallelDirectory() : Operation(NULL), OriginalAttr(0), Created(FALSE), ScriptIndex(-1), VolumeSerial(0), FileIndex(0) {}
};

static BOOL TryPrepareParallelDirectory(COperations* script, COperation* operation,
                                        DWORD clearReadonlyMask,
                                        const CProgressDlgData& dialogData,
                                        BOOL& created, std::wstring& preparedTarget,
                                        DWORD& volumeSerial, ULONGLONG& fileIndex)
{
    created = FALSE;
    if (!CanPrepareParallelDirectory(script, operation))
        return FALSE;
    std::wstring target = GetParallelCopyPathW(operation, FALSE);
    if (target.empty())
        return FALSE;
    target = SalPathAddExtendedPrefixW(target.c_str());
    DWORD attributes = GetFileAttributesW(target.c_str());
    if (attributes != INVALID_FILE_ATTRIBUTES)
    {
        if ((attributes & FILE_ATTRIBUTE_DIRECTORY) == 0 ||
            dialogData.CnfrmDirOver && !dialogData.DirOverwriteAll)
            return FALSE;
        if (!GetParallelDirectoryIdentity(target, volumeSerial, fileIndex))
            return FALSE;
        operation->Attr = 0x10000000; // directory already existed
        operation->OpFlags |= OPFL_PARALLEL_DIR_PREPARED;
        preparedTarget.swap(target);
        return TRUE;
    }
    if (!CreateDirectoryW(target.c_str(), NULL))
        return FALSE;
    HANDLE directory = HANDLES_Q(CreateFileW(target.c_str(),
                                              FILE_READ_ATTRIBUTES | FILE_WRITE_ATTRIBUTES,
                                              FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                              FILE_FLAG_BACKUP_SEMANTICS, NULL));
    BY_HANDLE_FILE_INFORMATION info;
    if (directory == INVALID_HANDLE_VALUE ||
        !GetFileInformationByHandle(directory, &info))
    {
        if (directory != INVALID_HANDLE_VALUE)
            HANDLES(CloseHandle(directory));
        RemoveDirectoryW(target.c_str());
        return FALSE;
    }
    FILE_BASIC_INFO basicInfo;
    if (GetFileInformationByHandleEx(directory, FileBasicInfo, &basicInfo, sizeof(basicInfo)))
    {
        basicInfo.FileAttributes = operation->Attr & clearReadonlyMask;
        SetFileInformationByHandle(directory, FileBasicInfo, &basicInfo, sizeof(basicInfo));
    }
    volumeSerial = info.dwVolumeSerialNumber;
    fileIndex = ((ULONGLONG)info.nFileIndexHigh << 32) | info.nFileIndexLow;
    HANDLES(CloseHandle(directory));
    operation->Attr = 0x01000000; // directory was created
    operation->OpFlags |= OPFL_PARALLEL_DIR_PREPARED;
    created = TRUE;
    preparedTarget.swap(target);
    return TRUE;
}

static BOOL RollbackPreparedParallelDirectories(COperations* script,
                                                std::deque<CPreparedParallelDirectory>& prepared)
{
    BOOL invalidatedLeases = FALSE;
    for (std::deque<CPreparedParallelDirectory>::reverse_iterator directory = prepared.rbegin();
         directory != prepared.rend(); ++directory)
    {
        BOOL removed = !directory->Created &&
                       (script == NULL || script->CopyMoveConflictMode != CMCM_SCAN_AHEAD);
        if (directory->Created)
        {
            HANDLE handle = HANDLES_Q(CreateFileW(directory->Target.c_str(),
                                                   DELETE | FILE_READ_ATTRIBUTES,
                                                   FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                                   NULL, OPEN_EXISTING,
                                                   FILE_FLAG_BACKUP_SEMANTICS, NULL));
            if (handle != INVALID_HANDLE_VALUE)
            {
                BY_HANDLE_FILE_INFORMATION info;
                if (GetFileInformationByHandle(handle, &info) &&
                    info.dwVolumeSerialNumber == directory->VolumeSerial &&
                    (((ULONGLONG)info.nFileIndexHigh << 32) | info.nFileIndexLow) ==
                        directory->FileIndex)
                {
                    FILE_DISPOSITION_INFO disposition;
                    disposition.DeleteFile = TRUE;
                    removed = SetFileInformationByHandle(handle, FileDispositionInfo,
                                                         &disposition, sizeof(disposition));
                }
                HANDLES(CloseHandle(handle));
            }
        }
        if (script != NULL && script->CopyMoveConflictMode == CMCM_SCAN_AHEAD)
        {
            script->RollbackConflictDirectoryPrepared(directory->ScriptIndex, removed);
            if (removed) invalidatedLeases = TRUE;
        }
        if (removed)
        {
            directory->Operation->Attr = directory->OriginalAttr;
            directory->Operation->OpFlags &= ~OPFL_PARALLEL_DIR_PREPARED;
        }
    }
    prepared.clear();
    return invalidatedLeases;
}

// Advances over metadata that is safe to prepare while copies are active and
// pins exactly one source. FALSE leaves the current script item to the legacy path.
static BOOL PlanNextParallelCopy(COperations* script, int& scriptIndex,
                                 DWORD clearReadonlyMask,
                                 const CProgressDlgData& dialogData,
                                 std::deque<CParallelCopyTask>& tasks,
                                 std::deque<CPreparedParallelDirectory>& preparedDirectories,
                                 CParallelCopyTask* const* dependencies, int dependencyCount,
                                 CParallelCopyTask*& plannedTask, BOOL& retryLater,
                                 BOOL& initialLeaseInvalidated, BOOL coordinatorLease,
                                 int initialLeaseIndex, ULONGLONG initialLeaseGeneration)
{
    plannedTask = NULL;
    retryLater = FALSE;
    initialLeaseInvalidated = FALSE;
    while (scriptIndex < script->Count)
    {
        if (*dialogData.CancelWorker || script->IsParallelCopyDisabled())
            return FALSE;
        int leaseIndex = scriptIndex;
        ULONGLONG leaseGeneration = 0;
        COperation* operation = &script->At(scriptIndex);
        if (operation->Opcode != ocCopyFile)
        {
            if (operation->Opcode == ocCreateDir)
            {
                // Allocate the rollback record before CreateDirectoryW can have a side effect.
                preparedDirectories.push_back(CPreparedParallelDirectory());
                CPreparedParallelDirectory& prepared = preparedDirectories.back();
                prepared.Operation = operation;
                prepared.OriginalAttr = operation->Attr;
                    BOOL created;
                    std::wstring preparedTarget;
                    DWORD volumeSerial;
                    ULONGLONG fileIndex;
                    if (!TryPrepareParallelDirectory(script, operation, clearReadonlyMask,
                                                     dialogData, created, preparedTarget,
                                                     volumeSerial, fileIndex))
                {
                    preparedDirectories.pop_back();
                    return FALSE;
                }
                    prepared.Created = created;
                    prepared.ScriptIndex = scriptIndex;
                    prepared.Target.swap(preparedTarget);
                    prepared.VolumeSerial = volumeSerial;
                    prepared.FileIndex = fileIndex;
                if (coordinatorLease)
                    script->MarkConflictDirectoryPrepared(scriptIndex, created, volumeSerial, fileIndex);
                scriptIndex++;
                continue;
            }
            if (operation->Opcode == ocCopyDirTime ||
                operation->Opcode == ocLabelForSkipOfCreateDir)
            {
                scriptIndex++;
                continue;
            }
            return FALSE;
        }
        if (coordinatorLease && !(scriptIndex == initialLeaseIndex && initialLeaseGeneration != 0 &&
                                  (leaseGeneration = initialLeaseGeneration, TRUE)) &&
            !script->LeaseNextParallelCopy(leaseIndex, leaseGeneration, scriptIndex))
        {
            retryLater = !script->HasReadySerialConflictWork() &&
                         (script->IsConflictScanActive() || !script->IsConflictScanFinished());
            return FALSE;
        }
        if (coordinatorLease && leaseIndex != scriptIndex)
        {
            scriptIndex = leaseIndex;
            operation = &script->At(scriptIndex);
        }
        if (coordinatorLease && !script->RevalidatePreparedConflictAncestors(leaseIndex))
        {
            initialLeaseInvalidated = leaseIndex == initialLeaseIndex && initialLeaseGeneration != 0;
            return FALSE;
        }
        if (!CanUseParallelCopy(script, operation))
        {
            if (coordinatorLease &&
                !(leaseIndex == initialLeaseIndex && initialLeaseGeneration != 0))
                script->ReleaseParallelCopyLease(leaseIndex, leaseGeneration);
            return FALSE;
        }

        std::wstring target = GetParallelCopyPathW(operation, FALSE);
        std::wstring source = GetParallelCopyPathW(operation, TRUE);
        if (target.empty() || source.empty())
        {
            if (coordinatorLease &&
                !(leaseIndex == initialLeaseIndex && initialLeaseGeneration != 0))
                script->ReleaseParallelCopyLease(leaseIndex, leaseGeneration);
            return FALSE;
        }
        target = SalPathAddExtendedPrefixW(target.c_str());
        source = SalPathAddExtendedPrefixW(source.c_str());
        DWORD sourceVolumeSerial = 0;
        ULONGLONG sourceFileIndex = 0;
        if (!GetParallelFileIdentity(source, sourceVolumeSerial, sourceFileIndex))
        {
            if (coordinatorLease &&
                !(leaseIndex == initialLeaseIndex && initialLeaseGeneration != 0))
                script->ReleaseParallelCopyLease(leaseIndex, leaseGeneration);
            return FALSE;
        }
        const DWORD targetAttributes = GetFileAttributesW(target.c_str());
        const BOOL replaceTarget = targetAttributes != INVALID_FILE_ATTRIBUTES;
        if (replaceTarget && !CanReplaceInParallel(targetAttributes, dialogData))
        {
            if (coordinatorLease &&
                !(leaseIndex == initialLeaseIndex && initialLeaseGeneration != 0))
                script->ReleaseParallelCopyLease(leaseIndex, leaseGeneration);
            return FALSE;
        }
        DWORD targetVolumeSerial = 0;
        ULONGLONG targetFileIndex = 0;
        if (replaceTarget &&
            (!GetParallelFileIdentity(target, targetVolumeSerial, targetFileIndex) ||
             targetVolumeSerial == sourceVolumeSerial && targetFileIndex == sourceFileIndex))
        {
            if (coordinatorLease &&
                !(leaseIndex == initialLeaseIndex && initialLeaseGeneration != 0))
                script->ReleaseParallelCopyLease(leaseIndex, leaseGeneration);
            return FALSE;
        }

        for (int dependency = 0; dependency < dependencyCount; dependency++)
        {
            const CParallelCopyTask* previous = dependencies[dependency];
            if (_wcsicmp(target.c_str(), previous->Target.c_str()) == 0 ||
                _wcsicmp(source.c_str(), previous->Target.c_str()) == 0 ||
                _wcsicmp(target.c_str(), previous->Source.c_str()) == 0 ||
                replaceTarget && previous->ReplaceTarget &&
                    targetVolumeSerial == previous->TargetVolumeSerial &&
                    targetFileIndex == previous->TargetFileIndex ||
                replaceTarget && previous->SourceIdentityValid &&
                    targetVolumeSerial == previous->SourceVolumeSerial &&
                    targetFileIndex == previous->SourceFileIndex ||
                previous->ReplaceTarget &&
                    sourceVolumeSerial == previous->TargetVolumeSerial &&
                    sourceFileIndex == previous->TargetFileIndex)
            {
                retryLater = previous->Thread != NULL && !previous->Finished;
                if (coordinatorLease &&
                !(leaseIndex == initialLeaseIndex && initialLeaseGeneration != 0))
                script->ReleaseParallelCopyLease(leaseIndex, leaseGeneration);
                return FALSE;
            }
        }

        tasks.push_back(CParallelCopyTask());
        CParallelCopyTask& task = tasks.back();
        task.ScriptIndex = scriptIndex;
        task.LeaseGeneration = leaseGeneration;
        task.Operation = operation;
        task.Source.swap(source);
        task.Target.swap(target);
        task.ReplaceTarget = replaceTarget;
        task.SourceIdentityValid = TRUE;
        task.SourceVolumeSerial = sourceVolumeSerial;
        task.SourceFileIndex = sourceFileIndex;
        task.TargetVolumeSerial = targetVolumeSerial;
        task.TargetFileIndex = targetFileIndex;
        task.FinalAttributes = (operation->Attr & clearReadonlyMask) | FILE_ATTRIBUTE_ARCHIVE;
        if (!OpenParallelCopyInput(task))
        {
            tasks.pop_back();
            if (coordinatorLease &&
                !(leaseIndex == initialLeaseIndex && initialLeaseGeneration != 0))
                script->ReleaseParallelCopyLease(leaseIndex, leaseGeneration);
            return FALSE;
        }
        plannedTask = &task;
        scriptIndex++;
        return TRUE;
    }
    return FALSE;
}

// Returns a positive completed count, zero when the rolling path is not
// applicable, and -1 after an attempted run failed and needs legacy retry.
static int RunRollingParallelCopy(COperations* script, int first, int limit,
                                  HWND progressDialog, CProgressDlgData& dialogData,
                                  ULONGLONG initialLeaseGeneration, CQuadWord& totalDone, DWORD clearReadonlyMask)
{
    std::deque<CParallelCopyTask> tasks;
    std::deque<CPreparedParallelDirectory> preparedDirectories;
    int scriptIndex = first;
    CParallelCopyTask* initialDependencies[COPYMOVE_MAX_PARALLEL_STREAMS];
    int initialDependencyCount = 0;
    try
    {
        while ((int)tasks.size() < limit)
        {
            if (*dialogData.CancelWorker)
            {
                CloseUnusedParallelCopyInputs(tasks);
                RollbackPreparedParallelDirectories(script, preparedDirectories);
                return -2;
            }
            CParallelCopyTask* task = NULL;
            BOOL retryLater;
            BOOL initialLeaseInvalidated;
            if (!PlanNextParallelCopy(script, scriptIndex, clearReadonlyMask, dialogData,
                                       tasks, preparedDirectories, initialDependencies,
                                       initialDependencyCount, task, retryLater,
                                       initialLeaseInvalidated,
                                       script->CopyMoveConflictMode == CMCM_SCAN_AHEAD,
                                       first, initialLeaseGeneration))
            {
                if (*dialogData.CancelWorker)
                {
                    CloseUnusedParallelCopyInputs(tasks);
                    RollbackPreparedParallelDirectories(script, preparedDirectories);
                    return -2;
                }
                if (initialLeaseInvalidated)
                {
                    CloseUnusedParallelCopyInputs(tasks);
                    RollbackPreparedParallelDirectories(script, preparedDirectories);
                    return -3; // return to coordinator selection; never legacy-dispatch this lease
                }
                break;
            }
            initialDependencies[initialDependencyCount++] = task;
        }
    }
    catch (const std::bad_alloc&)
    {
        CloseUnusedParallelCopyInputs(tasks);
        RollbackPreparedParallelDirectories(script, preparedDirectories);
        return -1;
    }

    int initialCount = (int)tasks.size();
    while (initialCount < 2 && script->CopyMoveConflictMode == CMCM_SCAN_AHEAD &&
           (script->IsConflictScanActive() || !script->IsConflictScanFinished()) &&
           !*dialogData.CancelWorker)
    {
        script->WaitForConflictChange(100);
        try
        {
            CParallelCopyTask* task = NULL;
            BOOL retryLater = FALSE;
            BOOL initialLeaseInvalidated = FALSE;
            if (PlanNextParallelCopy(script, scriptIndex, clearReadonlyMask, dialogData,
                                     tasks, preparedDirectories, initialDependencies,
                                     initialDependencyCount, task, retryLater,
                                     initialLeaseInvalidated, TRUE,
                                     first, initialLeaseGeneration))
                initialDependencies[initialDependencyCount++] = task;
            else if (initialLeaseInvalidated)
            {
                CloseUnusedParallelCopyInputs(tasks);
                RollbackPreparedParallelDirectories(script, preparedDirectories);
                return -3;
            }
            else if (!retryLater)
                break;
        }
        catch (const std::bad_alloc&)
        {
            CloseUnusedParallelCopyInputs(tasks);
            RollbackPreparedParallelDirectories(script, preparedDirectories);
            return -1;
        }
        initialCount = (int)tasks.size();
    }
    if (initialCount < 2)
    {
        CloseUnusedParallelCopyInputs(tasks);
        const BOOL leaseInvalidated =
            RollbackPreparedParallelDirectories(script, preparedDirectories);
        return leaseInvalidated ? -3 : -1;
    }

    CParallelCopyBatch batch;
    batch.ProgressDialog = progressDialog;
    batch.DialogData = &dialogData;
    batch.SlotCount = initialCount;
    // The dialog row geometry is operation-latched before worker execution.
    // A temporarily blocked scan-ahead lease must not shrink the visible rows.
    batch.DisplayCount = script->StorageUse.StreamDemand;
    if (batch.DisplayCount < 1) batch.DisplayCount = 1;
    if (batch.DisplayCount > limit) batch.DisplayCount = limit;
    batch.ResetSlots = TRUE;
    batch.Script = script;
    batch.BaseDone = totalDone;
    batch.CompletedDone = CQuadWord(0, 0);
    lstrcpyn(batch.OperationText, LoadStr(IDS_COPYING), _countof(batch.OperationText));
    lstrcpyn(batch.PrepositionText, LoadStr(IDS_COPYINGPREP), _countof(batch.PrepositionText));
    HANDLES(InitializeCriticalSection(&batch.CS));

    CQuadWord statusTFS(0, 0);
    CQuadWord statusProgress(0, 0);
    const BOOL haveStatus = script->GetTFSandProgressSize(&statusTFS, &statusProgress);
    BOOL failed = FALSE;
    for (int slot = 0; slot < initialCount; slot++)
    {
        CParallelCopyTask& task = tasks[slot];
        batch.ActiveTasks[slot] = &task;
        task.Batch = &batch;
        task.Thread = HANDLES(CreateThread(NULL, 0, ParallelCopyThreadProc, &task, 0, NULL));
        if (task.Thread == NULL)
            failed = TRUE;
    }
    if (failed)
        for (int slot = 0; slot < initialCount; slot++)
            InterlockedExchange(&batch.ActiveTasks[slot]->Cancel, 1);

    UpdateParallelCopyProgress(&batch);
    while (1)
    {
        HANDLE handles[COPYMOVE_MAX_PARALLEL_STREAMS];
        int handleSlots[COPYMOVE_MAX_PARALLEL_STREAMS];
        int handleCount = 0;
        for (int slot = 0; slot < batch.SlotCount; slot++)
        {
            CParallelCopyTask& task = *batch.ActiveTasks[slot];
            if (task.Thread != NULL)
            {
                handles[handleCount] = task.Thread;
                handleSlots[handleCount++] = slot;
            }
        }
        if (handleCount == 0)
        {
            if (script->CopyMoveConflictMode == CMCM_SCAN_AHEAD &&
                !*dialogData.CancelWorker)
            {
                BOOL refilled = FALSE;
                for (int slot = 0; slot < batch.SlotCount && !refilled; ++slot)
                {
                    CParallelCopyTask& completed = *batch.ActiveTasks[slot];
                    if (!completed.Finished) continue;
                    CParallelCopyTask* next = NULL;
                    CParallelCopyTask* dependencies[COPYMOVE_MAX_PARALLEL_STREAMS];
                    int dependencyCount = 0;
                    try
                    {
                        BOOL retryLater = FALSE;
                        BOOL initialLeaseInvalidated = FALSE;
                        if (PlanNextParallelCopy(script, scriptIndex, clearReadonlyMask, dialogData,
                                                 tasks, preparedDirectories, dependencies,
                                                 dependencyCount, next, retryLater,
                                                 initialLeaseInvalidated, TRUE, -1, 0))
                        {
                            if (completed.Operation->Size > completed.Operation->FileSize)
                            {
                                script->AddBytesToSpeedMetersAndTFSandPS(
                                    (DWORD)(completed.Operation->Size - completed.Operation->FileSize).Value,
                                    TRUE, 0, NULL, MAX_OP_FILESIZE);
                                completed.ProgressCompensated = TRUE;
                            }
                            batch.CompletedDone += completed.Operation->Size;
                            batch.ActiveTasks[slot] = next;
                            next->Batch = &batch;
                            next->Thread = HANDLES(CreateThread(NULL, 0, ParallelCopyThreadProc, next, 0, NULL));
                            refilled = next->Thread != NULL;
                            if (!refilled) failed = TRUE;
                            batch.ResetSlots = TRUE;
                        }
                        else if (!retryLater && script->HasReadySerialConflictWork())
                            break;
                    }
                    catch (const std::bad_alloc&)
                    {
                        failed = TRUE;
                    }
                }
                if (failed) continue;
                if (refilled) continue;
            }
            break;
        }

        DWORD waitResult = WaitForMultipleObjects(handleCount, handles, FALSE, 100);
        if (waitResult == WAIT_TIMEOUT)
        {
            UpdateParallelCopyProgress(&batch);
            continue;
        }
        if (waitResult == WAIT_FAILED)
        {
            failed = TRUE;
            for (int slot = 0; slot < batch.SlotCount; slot++)
                InterlockedExchange(&batch.ActiveTasks[slot]->Cancel, 1);
            for (int handle = 0; handle < handleCount; handle++)
                WaitForSingleObject(handles[handle], INFINITE);
        }

        for (int handle = 0; handle < handleCount; handle++)
        {
            if (WaitForSingleObject(handles[handle], 0) != WAIT_OBJECT_0)
                continue;
            const int slot = handleSlots[handle];
            CParallelCopyTask& task = *batch.ActiveTasks[slot];
            HANDLES(CloseHandle(task.Thread));
            task.Thread = NULL;
            if (!task.Success)
                failed = TRUE;
        }
        if (failed)
        {
            for (int slot = 0; slot < batch.SlotCount; slot++)
                InterlockedExchange(&batch.ActiveTasks[slot]->Cancel, 1);
            continue;
        }

        for (int slot = 0; slot < batch.SlotCount; slot++)
        {
            if (batch.ActiveTasks[slot]->Thread != NULL ||
                !batch.ActiveTasks[slot]->Finished)
                continue;
            if (*dialogData.CancelWorker || script->IsParallelCopyDisabled())
            {
                failed = TRUE;
                break;
            }
            CParallelCopyTask& completed = *batch.ActiveTasks[slot];
            CParallelCopyTask* next = NULL;
            CParallelCopyTask* dependencies[COPYMOVE_MAX_PARALLEL_STREAMS];
            int dependencyCount = 0;
            for (int activeSlot = 0; activeSlot < batch.SlotCount; activeSlot++)
                if (batch.ActiveTasks[activeSlot]->Thread != NULL)
                    dependencies[dependencyCount++] = batch.ActiveTasks[activeSlot];
            try
            {
                BOOL retryLater;
                BOOL initialLeaseInvalidated = FALSE;
                if (!PlanNextParallelCopy(script, scriptIndex, clearReadonlyMask, dialogData,
                                           tasks, preparedDirectories, dependencies,
                                           dependencyCount, next, retryLater,
                                           initialLeaseInvalidated,
                                           script->CopyMoveConflictMode == CMCM_SCAN_AHEAD,
                                           -1, 0))
                {
                    if (*dialogData.CancelWorker || script->IsParallelCopyDisabled())
                    {
                        failed = TRUE;
                        break;
                    }
                    continue;
                }
            }
            catch (const std::bad_alloc&)
            {
                failed = TRUE;
                break;
            }
            if (completed.Operation->Size > completed.Operation->FileSize)
            {
                script->AddBytesToSpeedMetersAndTFSandPS(
                    (DWORD)(completed.Operation->Size - completed.Operation->FileSize).Value,
                    TRUE, 0, NULL, MAX_OP_FILESIZE);
                completed.ProgressCompensated = TRUE;
            }
            batch.CompletedDone += completed.Operation->Size;
            batch.ActiveTasks[slot] = next;
            next->Batch = &batch;
            next->Thread = HANDLES(CreateThread(NULL, 0, ParallelCopyThreadProc, next, 0, NULL));
            dependencies[dependencyCount++] = next;
            batch.ResetSlots = TRUE;
            if (next->Thread == NULL)
            {
                failed = TRUE;
                break;
            }
        }
        if (failed)
            for (int slot = 0; slot < batch.SlotCount; slot++)
                InterlockedExchange(&batch.ActiveTasks[slot]->Cancel, 1);
        UpdateParallelCopyProgress(&batch);
    }
    UpdateParallelCopyProgress(&batch);
    CloseUnusedParallelCopyInputs(tasks);
    HANDLES(DeleteCriticalSection(&batch.CS));

    if (failed)
    {
        if (haveStatus)
        {
            script->SetTFSandProgressSize(statusTFS, statusProgress);
            script->InitSpeedMeters(TRUE);
        }
        for (std::deque<CParallelCopyTask>::iterator task = tasks.begin();
             task != tasks.end(); ++task)
        {
            if (task->Finished && task->Success)
            {
                BOOL committed = script->CopyMoveConflictMode != CMCM_SCAN_AHEAD ||
                    script->CompleteParallelCopyLease(task->ScriptIndex, task->LeaseGeneration, TRUE);
                if (!committed)
                {
                    failed = TRUE;
                    DeleteParallelCopyOutput(*task);
                    continue;
                }
                task->Operation->OpFlags |= OPFL_PARALLEL_DONE;
                continue;
            }
            if (script->CopyMoveConflictMode == CMCM_SCAN_AHEAD)
                script->ReleaseParallelCopyLease(task->ScriptIndex, task->LeaseGeneration);
            if (!task->Finished || !task->Success)
                DeleteParallelCopyOutput(*task);
        }
        RollbackPreparedParallelDirectories(script, preparedDirectories);
        return *dialogData.CancelWorker ? -2 : -1;
    }

    for (std::deque<CParallelCopyTask>::iterator task = tasks.begin();
         task != tasks.end(); ++task)
    {
        if (!task->ProgressCompensated && task->Finished && task->Success &&
            task->Operation->Size > task->Operation->FileSize)
        {
            script->AddBytesToSpeedMetersAndTFSandPS(
                (DWORD)(task->Operation->Size - task->Operation->FileSize).Value,
                TRUE, 0, NULL, MAX_OP_FILESIZE);
            task->ProgressCompensated = TRUE;
        }
        totalDone += task->Operation->Size;
        BOOL committed = script->CopyMoveConflictMode != CMCM_SCAN_AHEAD ||
            script->CompleteParallelCopyLease(task->ScriptIndex, task->LeaseGeneration, TRUE);
        if (!committed)
        {
            TRACE_E("RunRollingParallelCopy(): rejected successful lease completion");
            DeleteParallelCopyOutput(*task);
            return -1;
        }
        task->Operation->OpFlags |= OPFL_PARALLEL_DONE;
    }
    script->SetProgressSize(totalDone);
    SetProgress(progressDialog, 0, CaclProg(totalDone, script->TotalSize), dialogData);
    return 1; // future non-contiguous file operations are marked as completed
}

static int RunParallelCopyBatch(COperations* script, int first, HWND progressDialog,
                                CProgressDlgData& dialogData, CQuadWord& totalDone,
                                ULONGLONG initialLeaseGeneration, DWORD clearReadonlyMask)
{
    const int limit = GetParallelCopyLimit(script);
    if (initialLeaseGeneration != 0 && script->CopyMoveConflictMode != CMCM_SCAN_AHEAD)
        return 0;
    if (limit < 2 || script->IsParallelCopyDisabled() ||
        script->At(first).ScannedTargetRevision.attributes || !CanUseParallelCopy(script, &script->At(first)))
    {
        if (initialLeaseGeneration != 0)
            script->ReleaseParallelCopyLease(first, initialLeaseGeneration);
        return 0;
    }
    BOOL useSpeedLimit;
    DWORD speedLimit;
    script->GetSpeedLimit(&useSpeedLimit, &speedLimit);
    if (useSpeedLimit)
    {
        if (initialLeaseGeneration != 0)
            script->ReleaseParallelCopyLease(first, initialLeaseGeneration);
        return 0; // the legacy path owns the aggregate operation speed limiter
    }

    const int rollingResult = RunRollingParallelCopy(script, first, limit, progressDialog,
                                                     dialogData, initialLeaseGeneration, totalDone, clearReadonlyMask);
    return rollingResult > 0 ? rollingResult :
           rollingResult == -2 ? -1 : rollingResult == -3 ? -3 : 0;
}

struct CConflictScannerData
{
    COperations* Script;
    HANDLE ChangedEvent;
    HANDLE WorkerNotSuspended;
    HANDLE CancelWorkerEvent;
    BOOL* CancelWorker;
};

static DWORD WINAPI ConflictScannerBody(void* parameter)
{
    CConflictScannerData* data = (CConflictScannerData*)parameter;
    for (int index = 0; index < data->Script->Count; index++)
    {
        HANDLE waits[2] = {data->CancelWorkerEvent, data->WorkerNotSuspended};
        if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) == WAIT_OBJECT_0) break;
        if (WaitForSingleObject(data->CancelWorkerEvent, 0) == WAIT_OBJECT_0 ||
            InterlockedCompareExchange((volatile LONG*)data->CancelWorker, FALSE, FALSE) != FALSE) break;
        COperation* op = &data->Script->At(index);
        CCopyMoveConflictType type = cmctNone;
        BOOL existed = FALSE, identityValid = FALSE;
        DWORD attributes = INVALID_FILE_ATTRIBUTES, volumeSerial = 0;
        ULONGLONG size = 0, fileIndex = 0;
        FILETIME writeTime = {};
        Uac::ArchiveRevision revision;
        BOOL inspect = op->Opcode == ocCopyFile || op->Opcode == ocMoveFile ||
                       op->Opcode == ocCreateDir;
        if (inspect)
        {
            std::wstring target = GetParallelCopyPathW(op, FALSE);
            if (!target.empty())
            {
                target = SalPathAddExtendedPrefixW(target.c_str());
                HANDLE handle = HANDLES_Q(CreateFileW(target.c_str(), FILE_READ_ATTRIBUTES,
                                                      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                                      NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL));
                if (handle != INVALID_HANDLE_VALUE)
                {
                    BY_HANDLE_FILE_INFORMATION info;
                    if (GetFileInformationByHandle(handle, &info))
                    {
                        attributes = info.dwFileAttributes;
                        size = ((ULONGLONG)info.nFileSizeHigh << 32) | info.nFileSizeLow;
                        writeTime = info.ftLastWriteTime;
                        volumeSerial = info.dwVolumeSerialNumber;
                        fileIndex = ((ULONGLONG)info.nFileIndexHigh << 32) | info.nFileIndexLow;
                        identityValid = existed = TRUE;
                        const BOOL targetIsDirectory = (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
                        if (op->Opcode == ocCopyFile || op->Opcode == ocMoveFile)
                            type = targetIsDirectory ? cmctTypeMismatch : cmctFileExists;
                        else if (op->Opcode == ocCreateDir)
                            type = targetIsDirectory ? cmctDirectoryExists : cmctTypeMismatch;
                        if ((op->OpFlags & OPFL_UAC_TRANSFER_ELIGIBLE) && op->Opcode == ocCopyFile && type == cmctFileExists)
                            CaptureScannedOverwriteRevision(target, info, revision);
                    }
                    HANDLES(CloseHandle(handle));
                }
            }
        }
        data->Script->PublishConflictScanResult(index, type, attributes, size, writeTime,
                                                volumeSerial, fileIndex, identityValid, existed, revision);
        data->Script->SignalConflictChanged();
    }
    data->Script->SetConflictScanState(FALSE,
        WaitForSingleObject(data->CancelWorkerEvent, 0) != WAIT_OBJECT_0 &&
        InterlockedCompareExchange((volatile LONG*)data->CancelWorker, FALSE, FALSE) == FALSE);
    SetEvent(data->ChangedEvent);
    return 0;
}

static BOOL JournalSourceIsParent(const std::string& parent, const std::string& child)
{
    if (parent.empty() || child.empty() || StrICmp(parent.c_str(), child.c_str()) == 0)
        return FALSE;
    std::string root = parent;
    while (root.size() > 3 && (root.back() == '\\' || root.back() == '/'))
        root.pop_back();
    if ((root.back() == '\\' || root.back() == '/') && child.size() > root.size() &&
        StrNICmp(root.c_str(), child.c_str(), (int)root.size()) == 0)
        return TRUE;
    if (root.size() >= child.size() || StrNICmp(root.c_str(), child.c_str(), (int)root.size()) != 0)
        return FALSE;
    const char separator = child[root.size()];
    return separator == '\\' || separator == '/';
}

static bool JournalRootLess(const std::pair<std::string, std::string>& left,
                            const std::pair<std::string, std::string>& right)
{
    const int compared = StrICmp(left.first.c_str(), right.first.c_str());
    if (compared != 0)
        return compared < 0;
    return StrICmp(left.second.c_str(), right.second.c_str()) < 0;
}

// The selected directory or files are stored before the worker touches them.
// A kill after this point still has a row to offer on the next start.
static std::string JournalRememberOpenOperation(COperations* script)
{
    std::string keys;
    if (script == NULL || !Configuration.OperationJournal)
        return keys;
    const char* operationKind = script->IsCopyOrMoveOperation ? (script->IsCopyOperation ? "copy" : "move") : "delete";
    std::vector<std::pair<std::string, std::string>> rows;
    std::vector<const char*> kinds;
    for (int index = 0; index < script->Count; ++index)
    {
        const COperation& operation = script->At(index);
        const BOOL deleteOperation = operation.Opcode == ocDeleteFile || operation.Opcode == ocDeleteDir ||
                                     operation.Opcode == ocDeleteDirLink;
        const BOOL copyMoveOperation = operation.Opcode == ocCopyFile || operation.Opcode == ocMoveFile ||
                                       operation.Opcode == ocMoveDir || operation.Opcode == ocCreateDir ||
                                       operation.Opcode == ocCopyProtectedTree;
        if (script->IsCopyOrMoveOperation)
        {
            if (!copyMoveOperation)
                continue;
        }
        else if (!deleteOperation)
            continue;
        if (operation.SourceName == NULL || operation.SourceName[0] == 0)
            continue;
        const char* kind = operationKind;
        if (operation.Opcode == ocMoveDir)
            kind = "move-dir";
        else if (deleteOperation)
            kind = "delete";
        rows.push_back(std::make_pair(std::string(operation.SourceName),
                                      operation.TargetName != NULL ? std::string(operation.TargetName) : std::string()));
        kinds.push_back(kind);
    }
    if (rows.empty())
        return keys;
    std::vector<size_t> order(rows.size());
    for (size_t index = 0; index < order.size(); ++index)
        order[index] = index;
    std::sort(order.begin(), order.end(), [&rows](size_t left, size_t right) {
        return JournalRootLess(rows[left], rows[right]);
    });
    std::string block;
    std::string topSource;
    for (size_t position = 0; position < order.size(); ++position)
    {
        const size_t index = order[position];
        const std::string& source = rows[index].first;
        if (!topSource.empty() &&
            (StrICmp(topSource.c_str(), source.c_str()) == 0 || JournalSourceIsParent(topSource, source)))
            continue;
        topSource = source;
        block += kinds[index];
        block += "\topen\t";
        block += source;
        block += '\t';
        block += rows[index].second;
        block += '\n';
        keys += source;
        keys += '\t';
        keys += rows[index].second;
        keys += '\n';
    }
    OperationJournalWriteOpen(block.c_str());
    return keys;
}

struct CExternalProgressSnapshot
{
    CRITICAL_SECTION Lock;
    HANDLE Closed;
    volatile LONG Finished;
    volatile LONG Cancelled;
    volatile LONG Released;
    void* PauseEvent;
    unsigned __int64 FileDone;
    unsigned __int64 FileTotal;
    unsigned __int64 TotalDone;
    unsigned __int64 TotalSize;
    std::string Operation;
    std::string Source;
    std::string Preposition;
    std::string Target;
    std::string StatusText;

    CExternalProgressSnapshot()
        : Closed(NULL), Finished(0), Cancelled(0), Released(0), PauseEvent(NULL),
          FileDone(0), FileTotal(0), TotalDone(0), TotalSize(0)
    {
        HANDLES(InitializeCriticalSection(&Lock));
        Closed = HANDLES(CreateEvent(NULL, TRUE, FALSE, NULL));
    }

    ~CExternalProgressSnapshot()
    {
        if (Closed != NULL)
            HANDLES(CloseHandle(Closed));
        HANDLES(DeleteCriticalSection(&Lock));
    }
};

static void AssignProgressText(std::string& target, const char* text)
{
    if (text == NULL)
    {
        target.clear();
        return;
    }
    size_t length = strlen(text);
    if (length > 16384)
        length = 16384;
    while (length > 0 && (static_cast<unsigned char>(text[length - 1]) & 0xC0) == 0x80)
        --length;
    target.assign(text, length);
}

static void RunExternalOperationProgress(CExternalProgressSnapshot* progress, HWND hProgressDlg,
                                         CProgressDlgData& dlgData)
{
    if (progress == NULL)
        return;
    InterlockedExchangePointer(&progress->PauseEvent, dlgData.WorkerNotSuspended);
    while (InterlockedCompareExchange(&progress->Finished, 0, 0) == 0 &&
           (dlgData.CancelWorker == NULL || !*dlgData.CancelWorker))
    {
        std::string operation;
        std::string source;
        std::string preposition;
        std::string target;
        unsigned __int64 fileDone = 0;
        unsigned __int64 fileTotal = 0;
        unsigned __int64 totalDone = 0;
        unsigned __int64 totalSize = 0;
        HANDLES(EnterCriticalSection(&progress->Lock));
        operation = progress->Operation;
        source = progress->Source;
        preposition = progress->Preposition;
        target = progress->Target;
        fileDone = progress->FileDone;
        fileTotal = progress->FileTotal;
        totalDone = progress->TotalDone;
        totalSize = progress->TotalSize;
        HANDLES(LeaveCriticalSection(&progress->Lock));

        CQuadWord fileCurrent;
        CQuadWord fileSize;
        CQuadWord done;
        CQuadWord total;
        fileCurrent.SetUI64(fileDone);
        fileSize.SetUI64(fileTotal);
        done.SetUI64(totalDone);
        total.SetUI64(totalSize);
        const int fileProgress = fileTotal == 0 ? -1 : CaclProg(fileCurrent, fileSize);
        const int totalProgress = totalSize == 0 ? -1 : CaclProg(done, total);
        SetProgress(hProgressDlg, fileProgress, totalProgress, dlgData);
        MSG message;
        while (PeekMessage(&message, NULL, 0, 0, PM_REMOVE))
        {
            if (message.message == WM_QUIT)
            {
                PostQuitMessage(static_cast<int>(message.wParam));
                break;
            }
            if (!IsDialogMessage(hProgressDlg, &message))
            {
                TranslateMessage(&message);
                DispatchMessage(&message);
            }
        }
        if (dlgData.CancelWorker != NULL && *dlgData.CancelWorker)
            break;
        CProgressData progressData;
        progressData.Operation = operation.c_str();
        progressData.Source = source.c_str();
        progressData.Preposition = preposition.c_str();
        progressData.Target = target.c_str();
        SetProgressDialog(hProgressDlg, &progressData, dlgData);
        if (dlgData.CancelWorker != NULL && *dlgData.CancelWorker)
            break;
        if (InterlockedCompareExchange(&progress->Finished, 0, 0) != 0)
            break;
        const BOOL workerPaused = dlgData.WorkerNotSuspended != NULL &&
                                  WaitForSingleObject(dlgData.WorkerNotSuspended, 0) == WAIT_TIMEOUT;
        if (workerPaused && dlgData.CancelWorkerEvent != NULL)
        {
            HANDLE waits[2] = {dlgData.CancelWorkerEvent, dlgData.WorkerNotSuspended};
            WaitForMultipleObjects(2, waits, FALSE, 100);
        }
        else if (dlgData.CancelWorkerEvent != NULL)
        {
            // WorkerNotSuspended is signaled while the operation is running;
            // including it in this wait set would return immediately and flood
            // the progress dialog with posted updates.
            WaitForSingleObject(dlgData.CancelWorkerEvent, 100);
        }
        else
            Sleep(100);
    }
    if (dlgData.CancelWorker != NULL && *dlgData.CancelWorker)
        InterlockedExchange(&progress->Cancelled, 1);
    InterlockedExchangePointer(&progress->PauseEvent, NULL);
}

BOOL StartProgressDialog(COperations* script, const char* caption,
                         CChangeAttrsData* attrsData, CConvertData* convertData,
                         LONG* completionCode = NULL, HANDLE* dialogThread = NULL);

CExternalProgressSnapshot* OpenExternalOperationProgress(const char* title,
                                                         BOOL showStatus)
{
#pragma push_macro("new")
#undef new
    CExternalProgressSnapshot* progress = new (std::nothrow) CExternalProgressSnapshot();
    COperations* script = progress != NULL ? new (std::nothrow) COperations(1, 1, NULL, NULL, NULL) : NULL;
#pragma pop_macro("new")
    if (progress == NULL || progress->Closed == NULL || script == NULL)
    {
        delete script;
        delete progress;
        return NULL;
    }
    AssignProgressText(progress->Operation, title);
    script->ExternalProgress = progress;
    script->ShowStatus = showStatus;
    script->IsCopyOrMoveOperation = FALSE;
    if (!StartProgressDialog(script, title != NULL ? title : "", NULL, NULL))
    {
        FreeScript(script);
        delete progress;
        return NULL;
    }
    return progress;
}

BOOL UpdateExternalOperationProgress(CExternalProgressSnapshot* session, const char* operation,
                                     const char* source, const char* preposition, const char* target,
                                     unsigned __int64 fileDone, unsigned __int64 fileTotal,
                                     unsigned __int64 totalDone, unsigned __int64 totalSize)
{
    if (session == NULL || session->Closed == NULL)
        return FALSE;
    if (InterlockedCompareExchange(&session->Cancelled, 0, 0) != 0 ||
        InterlockedCompareExchange(&session->Finished, 0, 0) != 0)
        return FALSE;
    HANDLES(EnterCriticalSection(&session->Lock));
    AssignProgressText(session->Operation, operation);
    AssignProgressText(session->Source, source);
    AssignProgressText(session->Preposition, preposition);
    AssignProgressText(session->Target, target);
    session->FileDone = fileDone;
    session->FileTotal = fileTotal;
    session->TotalDone = totalDone;
    session->TotalSize = totalSize;
    HANDLES(LeaveCriticalSection(&session->Lock));
    return TRUE;
}

BOOL UpdateExternalOperationProgressStatus(CExternalProgressSnapshot* session,
                                           const char* status)
{
    if (session == NULL || session->Closed == NULL ||
        InterlockedCompareExchange(&session->Cancelled, 0, 0) != 0 ||
        InterlockedCompareExchange(&session->Finished, 0, 0) != 0)
        return FALSE;
    HANDLES(EnterCriticalSection(&session->Lock));
    AssignProgressText(session->StatusText, status);
    HANDLES(LeaveCriticalSection(&session->Lock));
    return TRUE;
}

BOOL GetExternalOperationProgressStatus(CExternalProgressSnapshot* session,
                                        char* status, DWORD statusCapacity)
{
    if (status == NULL || statusCapacity == 0)
        return FALSE;
    status[0] = '\0';
    if (session == NULL || session->Closed == NULL)
        return FALSE;
    HANDLES(EnterCriticalSection(&session->Lock));
    const std::string value = session->StatusText;
    HANDLES(LeaveCriticalSection(&session->Lock));
    if (value.empty())
        return FALSE;
    const size_t length = std::min<size_t>(value.size(), statusCapacity - 1);
    memcpy(status, value.data(), length);
    status[length] = '\0';
    return TRUE;
}

BOOL ExternalOperationProgressPaused(CExternalProgressSnapshot* session)
{
    if (session == NULL)
        return FALSE;
    HANDLE pause = static_cast<HANDLE>(InterlockedCompareExchangePointer(&session->PauseEvent, NULL, NULL));
    if (pause == NULL)
        return FALSE;
    return WaitForSingleObject(pause, 0) != WAIT_OBJECT_0;
}

BOOL ExternalOperationProgressCancelled(CExternalProgressSnapshot* session)
{
    return session != NULL && InterlockedCompareExchange(&session->Cancelled, 0, 0) != 0;
}

void CloseExternalOperationProgress(CExternalProgressSnapshot* session)
{
    if (session == NULL)
        return;
    InterlockedExchange(&session->Finished, 1);
    HANDLE pause = static_cast<HANDLE>(InterlockedCompareExchangePointer(&session->PauseEvent, NULL, NULL));
    if (pause != NULL)
        SetEvent(pause);
    while (InterlockedCompareExchange(&session->Released, 0, 0) == 0)
    {
        HANDLE closed = session->Closed;
        const DWORD wait = closed != NULL
                               ? MsgWaitForMultipleObjects(1, &closed, FALSE, 50, QS_ALLINPUT)
                               : MsgWaitForMultipleObjects(0, NULL, FALSE, 50, QS_ALLINPUT);
        if (wait == WAIT_OBJECT_0 && closed != NULL)
        {
            Sleep(1);
            continue;
        }
        MSG message;
        while (PeekMessage(&message, NULL, 0, 0, PM_REMOVE))
        {
            if (message.message == WM_QUIT)
            {
                PostQuitMessage(static_cast<int>(message.wParam));
                break;
            }
            TranslateMessage(&message);
            DispatchMessage(&message);
        }
    }
    delete session;
}

unsigned ThreadWorkerBody(void* parameter)
{
    CALL_STACK_MESSAGE1("ThreadWorkerBody()");
    SetThreadNameInVCAndTrace("Worker");
    TRACE_I("Begin");

    CWorkerData* data = (CWorkerData*)parameter;
    //--- create a local copy of the data
    HANDLE wContinue = data->WContinue;
    CProgressDlgData dlgData;
    dlgData.WorkerNotSuspended = data->WorkerNotSuspended;
    dlgData.CancelWorker = data->CancelWorker;
    dlgData.CancelWorkerEvent = data->CancelWorkerEvent;
    dlgData.OperationProgress = data->OperationProgress;
    dlgData.SummaryProgress = data->SummaryProgress;
    dlgData.OverwriteAll = dlgData.OverwriteHiddenAll = dlgData.DeleteHiddenAll =
        dlgData.SkipAllFileWrite = dlgData.SkipAllFileRead =
            dlgData.SkipAllOverwrite = dlgData.SkipAllSystemOrHidden =
                dlgData.SkipAllFileOpenIn = dlgData.SkipAllFileOpenOut =
                    dlgData.SkipAllOverwriteErr = dlgData.SkipAllMoveErrors =
                        dlgData.SkipAllDeleteErr = dlgData.SkipAllDirCreate =
                            dlgData.SkipAllDirCreateErr = dlgData.SkipAllChangeAttrs =
                                dlgData.EncryptSystemAll = dlgData.SkipAllEncryptSystem =
                                    dlgData.IgnoreAllADSReadErr = dlgData.SkipAllFileADSOpenIn =
                                        dlgData.SkipAllFileADSOpenOut = dlgData.SkipAllFileADSRead =
                                            dlgData.SkipAllFileADSWrite = dlgData.DirOverwriteAll =
                                                dlgData.SkipAllDirOver = dlgData.IgnoreAllADSOpenOutErr =
                                                    dlgData.IgnoreAllSetAttrsErr = dlgData.IgnoreAllCopyPermErr =
                                                        dlgData.IgnoreAllCopyDirTimeErr = dlgData.SkipAllFileOutLossEncr =
                                                            dlgData.FileOutLossEncrAll = dlgData.SkipAllDirCrLossEncr =
                                                                dlgData.DirCrLossEncrAll = dlgData.IgnoreAllGetFileTimeErr =
                                                                    dlgData.IgnoreAllSetFileTimeErr = dlgData.SkipAllGetFileTime =
                                                                        dlgData.SkipAllSetFileTime = FALSE;
    dlgData.ConflictDecisionInjected = FALSE;
    dlgData.InjectedConflictType = cmctNone;
    dlgData.InjectedTargetVolumeSerial = 0;
    dlgData.InjectedTargetFileIndex = 0;
    dlgData.InjectedTargetIdentityValid = FALSE;
    dlgData.ConflictTargetChanged = FALSE;
    dlgData.CnfrmFileOver = Configuration.CnfrmFileOver;
    dlgData.CnfrmDirOver = Configuration.CnfrmDirOver;
    dlgData.CnfrmSHFileOver = Configuration.CnfrmSHFileOver;
    dlgData.CnfrmSHFileDel = Configuration.CnfrmSHFileDel;
    dlgData.UseRecycleBin = Configuration.UseRecycleBin;
    dlgData.RecycleMasks.SetMasksString(Configuration.RecycleMasks.GetMasksString(),
                                        Configuration.RecycleMasks.GetExtendedMode());
    int errorPos;
    if (dlgData.UseRecycleBin == 2 &&
        !dlgData.PrepareRecycleMasks(errorPos))
        TRACE_E("Error in recycle-bin group mask.");
    COperations* script = data->Script;
    CExternalProgressSnapshot* external = script != NULL ? script->ExternalProgress : NULL;
    const std::string journalOpenKeys = JournalRememberOpenOperation(script);
    dlgData.AsyncProgressPublication =
        external != NULL || script->CopyMoveConflictMode == CMCM_SCAN_AHEAD;
    HANDLE conflictScanner = NULL;
    HANDLE conflictChanged = NULL;
    CConflictScannerData conflictScannerData;
    if (script->CopyMoveConflictMode == CMCM_SCAN_AHEAD && script->IsCopyOrMoveOperation)
    {
        script->InitializeConflictDependencies();
        conflictChanged = HANDLES(CreateEvent(NULL, FALSE, FALSE, NULL));
        script->SetConflictChangedEvent(conflictChanged);
        if (conflictChanged != NULL)
        {
            conflictScannerData.Script = script;
            conflictScannerData.ChangedEvent = conflictChanged;
            conflictScannerData.WorkerNotSuspended = data->WorkerNotSuspended;
            conflictScannerData.CancelWorkerEvent = data->CancelWorkerEvent;
            conflictScannerData.CancelWorker = data->CancelWorker;
            script->SetConflictProgressWindow(data->HProgressDlg);
            if (!script->BeginConflictScan())
                script->FailConflictScan();
            DWORD scannerID;
            conflictScanner = HANDLES(CreateThread(NULL, 0, ConflictScannerBody,
                                                   &conflictScannerData, 0, &scannerID));
            if (conflictScanner == NULL)
                script->FailConflictScan();
        }
    }
    if (script->TotalSize == CQuadWord(0, 0))
    {
        script->TotalSize = CQuadWord(1, 0); // guard against division by zero
                                             // TRACE_E("ThreadWorkerBody(): script->TotalSize may not be zero!");  // when building the script we do not set the "synchronizing one", which caused issues in Calculate Occupied Space
    }

    if (script->CopySecurity)
        GainWriteOwnerAccess();

    HWND hProgressDlg = data->HProgressDlg;
    const HANDLE cancelWorkerEvent = data->CancelWorkerEvent;
    void* buffer = data->Buffer;
    BOOL bufferIsAllocated = data->BufferIsAllocated;
    CChangeAttrsData* attrsData = (CChangeAttrsData*)data->Buffer;
    DWORD clearReadonlyMask = data->ClearReadonlyMask;
    CConvertData convertData;
    if (data->ConvertData != NULL) // make a copy of the data for Convert
    {
        convertData = *data->ConvertData;
    }
    SetEvent(wContinue); // data ready; resume the main thread or the progress-dialog thread
                         //---
    SetProgress(hProgressDlg, 0, 0, dlgData);
    script->InitSpeedMeters(FALSE);
    if (external != NULL)
        RunExternalOperationProgress(external, hProgressDlg, dlgData);

    char lastLantasticCheckRoot[MAX_PATH]; // last path root checked for Lantastic ("" = nothing checked yet)
    lastLantasticCheckRoot[0] = 0;
    BOOL lastIsLantasticPath = FALSE;                                                                                  // result of checking root lastLantasticCheckRoot
    int mustDeleteFileBeforeOverwrite = 0; /* need test */                                                             // (added for SNAP server - NSA drive - SetEndOfFile fails - 0/1/2 = need-test/yes/no
    int allocWholeFileOnStart = 0; /* need test */                                                                     // safety measure (e.g. SNAP servers - NSA drives - may fail); cannot risk a broken Copy - 0/1/2 = need-test/yes/no
    int setDirTimeAfterMove = script->PreserveDirTime && script->SourcePathIsNetwork ? 0 /* need test */ : 2 /* no */; // e.g. on Samba, moving/renaming a directory changes its date and time - 0/1/2 = need-test/yes/no

    BOOL Error = FALSE;
    CQuadWord totalDone;
    totalDone = CQuadWord(0, 0);
    CProgressData pd;
    BOOL novellRenamePatch = FALSE; // TRUE when the read-only attribute must be cleared before MoveFile (required on Novell)
    char* tgtBuffer = NULL;         // conversion buffer for ocConvert
    CAsyncCopyParams* asyncPar = NULL;
    if (external == NULL && buffer != NULL)
    {
        // prefetch strings so we do not load them for every operation individually (fills the LoadStr buffer quickly + throttles)
        char opStrCopying[50];
        lstrcpyn(opStrCopying, LoadStr(IDS_COPYING), 50);
        char opStrCopyingPrep[50];
        lstrcpyn(opStrCopyingPrep, LoadStr(IDS_COPYINGPREP), 50);
        char opStrMoving[50];
        lstrcpyn(opStrMoving, LoadStr(IDS_MOVING), 50);
        char opStrMovingPrep[50];
        lstrcpyn(opStrMovingPrep, LoadStr(IDS_MOVINGPREP), 50);
        char opStrCreatingDir[50];
        lstrcpyn(opStrCreatingDir, LoadStr(IDS_CREATINGDIR), 50);
        char opStrDeleting[50];
        lstrcpyn(opStrDeleting, LoadStr(IDS_DELETING), 50);
        char opStrConverting[50];
        lstrcpyn(opStrConverting, LoadStr(IDS_CONVERTING), 50);
        char opChangAttrs[50];
        lstrcpyn(opChangAttrs, LoadStr(IDS_CHANGINGATTRS), 50);

        int i = 0;
        if (script->DeleteShieldAccepted && script->PreparedDeleteRequest &&
            script->PreparedDeleteRequest->IsDirectoryDelete() && script->Count > 1)
        {
            // A selected protected directory is the final postorder operation.
            // Its empty-only preattempt obtains consent before any child changes.
            const COperation& directory = script->At(script->Count - 1);
            if (directory.Opcode == ocDeleteDir && directory.SourceNameWValid &&
                SalPathRemoveExtendedPrefixW(directory.SourceNameW.c_str()) == script->PreparedDeletePath)
            {
                pd.Operation = opStrDeleting;
                pd.Source = directory.SourceName;
                pd.Preposition = "";
                pd.Target = "";
                SetProgressDialog(hProgressDlg, &pd, dlgData);
                bool nonEmpty = false;
                BOOL removedOrSkipped = FALSE;
                if (!TryDeleteVerifiedLeaf(hProgressDlg, directory, *script, dlgData, removedOrSkipped, &nonEmpty) ||
                    !nonEmpty)
                {
                    Error = !removedOrSkipped;
                    i = script->Count; // the selected directory was removed, skipped, or cancelled
                }
            }
            else
                Error = TRUE; // do not change descendants without the verified selected directory
        }
        while (!Error && !*dlgData.CancelWorker)
        {
            CCopyMoveConflictDecision conflictDecision = cmcdNone;
            int conflictSubtreeEnd = -1;
            ULONGLONG conflictLeaseGeneration = 0;
            BOOL skipCleanup = FALSE;
            CCopyMoveConflictType executionConflictType = cmctNone;
            if (conflictScanner != NULL)
            {
                if (!script->GetNextConflictReadyItem(i, conflictLeaseGeneration))
                {
                    if (script->IsConflictCoordinatorComplete())
                        break;
                    WaitForSingleObject(conflictChanged, 100);
                    continue;
                }
                script->GetConflictExecutionInfo(i, conflictDecision, conflictSubtreeEnd, skipCleanup);
                if (!script->RevalidatePreparedConflictAncestors(i))
                {
                    SetEvent(conflictChanged);
                    continue;
                }
                // This is the last coordinator check before legacy dispatch. The legacy routines
                // reopen by pathname and re-run CREATE_NEW/MoveFile conflict handling, so a target
                // replacement is not silently accepted. Windows still permits a narrow pathname
                // race between this identity check and that open; eliminating it requires carrying
                // the verified handle through the legacy copy/move implementation.
                if (conflictDecision == cmcdOverwrite && !script->RevalidateConflictItem(i, executionConflictType))
                {
                    SetEvent(conflictChanged);
                    continue;
                }
                if (conflictDecision == cmcdSkip)
                {
                    int through = script->At(i).Opcode == ocCreateDir ? conflictSubtreeEnd : i;
                    for (int skipped = i; skipped <= through; skipped++) totalDone += script->At(skipped).Size;
                    script->SetProgressSize(totalDone);
                    script->CompleteConflictItem(i, TRUE, through);
                    SetEvent(conflictChanged);
                    continue;
                }
                if (!script->IsCopyOperation && skipCleanup &&
                    (script->At(i).Opcode == ocDeleteFile || script->At(i).Opcode == ocDeleteDir ||
                     script->At(i).Opcode == ocDeleteDirLink))
                {
                    totalDone += script->At(i).Size;
                    script->SetProgressSize(totalDone);
                    script->CompleteConflictItem(i, TRUE);
                    SetEvent(conflictChanged);
                    continue;
                }
            }
            else if (i >= script->Count)
                break;

            COperation* op = &script->At(i);
            if ((op->Opcode == ocCreateDir || op->Opcode == ocCopyFile) &&
                (op->OpFlags & OPFL_UAC_TREE_ROOT) &&
                script->CopySource && !script->CopySource->BatchRoots.empty())
            {
                const DWORD status = script->CopySource->SelectRoot(
                    SalPathRemoveExtendedPrefixW(op->SourceNameW.c_str()),
                    SalPathRemoveExtendedPrefixW(op->TargetNameW.c_str()));
                if (status)
                {
                    int answer = IDCANCEL;
                    char* data[] = {reinterpret_cast<char*>(&answer), LoadStr(IDS_ERRORCOPY),
                                    op->TargetName, GetErrorText(status)};
                    SendMessage(hProgressDlg, WM_USER_DIALOG, 0, reinterpret_cast<LPARAM>(data));
                    Error = TRUE;
                    break;
                }
            }
            BOOL injectConflictDecision = conflictScanner != NULL && conflictDecision == cmcdOverwrite &&
                                          executionConflictType != cmctNone;
            BOOL savedOverwriteAll = FALSE;
            BOOL savedDirOverwriteAll = FALSE;
            if (injectConflictDecision)
            {
                savedOverwriteAll = dlgData.OverwriteAll;
                savedDirOverwriteAll = dlgData.DirOverwriteAll;
                dlgData.ConflictDecisionInjected = TRUE;
                dlgData.InjectedConflictType = executionConflictType;
                dlgData.InjectedTargetVolumeSerial = op->ScannedTargetVolumeSerial;
                dlgData.InjectedTargetFileIndex = op->ScannedTargetFileIndex;
                dlgData.InjectedTargetIdentityValid = op->ScannedTargetIdentityValid;
                if (executionConflictType == cmctFileExists) dlgData.OverwriteAll = TRUE;
                if (executionConflictType == cmctDirectoryExists) dlgData.DirOverwriteAll = TRUE;
            }

            switch (op->Opcode)
            {
            // A protected tree request obtains its own consent and reports
            // completion or uncertainty through the existing progress dialog.
            case ocCopyProtectedTree:
            {
                WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE);
                if (*dlgData.CancelWorker)
                {
                    Error = TRUE;
                    break;
                }
                pd.Operation = opStrCopying;
                pd.Source = op->SourceName;
                pd.Preposition = opStrCopyingPrep;
                pd.Target = op->TargetName;
                SetProgressDialog(hProgressDlg, &pd, dlgData);

                Uac::TransferPrompt prompt{*script->ProtectedTreeTransfer, op->SourceName, op->TargetName, true};
                SendMessage(hProgressDlg, WM_USER_DIALOG, WORKER_DIALOG_UAC_TRANSFER, reinterpret_cast<LPARAM>(&prompt));
                const DWORD promptWait = WaitForSingleObject(cancelWorkerEvent, 0);
                DWORD promptWaitError = promptWait == WAIT_FAILED ? GetLastError() : ERROR_INVALID_HANDLE;
                if (promptWait != WAIT_TIMEOUT && promptWait != WAIT_OBJECT_0 && promptWaitError == ERROR_SUCCESS)
                    promptWaitError = ERROR_INVALID_HANDLE;
                if (!*dlgData.CancelWorker && promptWait != WAIT_OBJECT_0 &&
                    (promptWait != WAIT_TIMEOUT || prompt.promptError != ERROR_SUCCESS))
                {
                    prompt.result = {promptWait == WAIT_TIMEOUT ? prompt.promptError : promptWaitError, false};
                    SendMessage(hProgressDlg, WM_USER_DIALOG, WORKER_DIALOG_UAC_TRANSFER_PROMPT_ERROR, prompt.result.error);
                }
                else if (!*dlgData.CancelWorker && prompt.approved && promptWait == WAIT_TIMEOUT)
                {
                    prompt.result = ExecuteWithNativeTransferProgress(prompt.request, hProgressDlg,
                        cancelWorkerEvent, nullptr, *op, *script, dlgData, totalDone);
                    SendMessage(hProgressDlg, WM_USER_DIALOG, WORKER_DIALOG_UAC_TREE_RESULT, reinterpret_cast<LPARAM>(&prompt.result));
                }
                Error = prompt.result.unknown || prompt.result.error != ERROR_SUCCESS;
                if (!Error)
                {
                    totalDone += op->Size;
                    SetProgress(hProgressDlg, 1000, CaclProg(totalDone, script->TotalSize), dlgData);
                }
                break;
            }
            case ocCopyFile:
            {
                if ((op->OpFlags & OPFL_PARALLEL_DONE) != 0)
                    break;
                int parallelCount = RunParallelCopyBatch(script, i, hProgressDlg, dlgData,
                                                         totalDone, conflictLeaseGeneration, clearReadonlyMask);
                if (parallelCount == -3)
                    continue; // initial lease was reblocked; select coordinator work again
                if (parallelCount < 0)
                {
                    Error = TRUE;
                    break;
                }
                if (parallelCount > 0)
                {
                    i += parallelCount - 1;
                    break;
                }
                pd.Operation = opStrCopying;
                pd.Source = op->SourceName;
                pd.Preposition = opStrCopyingPrep;
                pd.Target = op->TargetName;
                SetProgressDialog(hProgressDlg, &pd, dlgData);

                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);

                BOOL lantasticCheck = IsLantasticDrive(op->TargetName, lastLantasticCheckRoot, lastIsLantasticPath);

                OperationJournalRecord("copy", op->SourceName, op->TargetName, "pending");
                Error = !DoCopyFile(op, hProgressDlg, buffer, script, totalDone,
                                    clearReadonlyMask, NULL, lantasticCheck, mustDeleteFileBeforeOverwrite,
                                    allocWholeFileOnStart, dlgData,
                                    (op->OpFlags & OPFL_COPY_ADS) != 0,
                                    (op->OpFlags & OPFL_AS_ENCRYPTED) != 0,
                                    FALSE, asyncPar);
                JournalFileItem("copy", op, Error);
                break;
            }

            case ocMoveDir:
            case ocMoveFile:
            {
                pd.Operation = opStrMoving;
                pd.Source = op->SourceName;
                pd.Preposition = opStrMovingPrep;
                pd.Target = op->TargetName;
                SetProgressDialog(hProgressDlg, &pd, dlgData);

                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);

                BOOL lantasticCheck = IsLantasticDrive(op->TargetName, lastLantasticCheckRoot, lastIsLantasticPath);
                BOOL ignInvalidName = op->Opcode == ocMoveDir && (op->OpFlags & OPFL_IGNORE_INVALID_NAME) != 0;

                std::wstring sourceBeforeMove = GetParallelCopyPathW(op, TRUE);
                OperationJournalRecord(op->Opcode == ocMoveDir ? "move-dir" : "move",
                                       op->SourceName, op->TargetName, "pending");
                Error = !DoMoveFile(op, hProgressDlg, buffer, script, totalDone,
                                    op->Opcode == ocMoveDir, clearReadonlyMask, &novellRenamePatch,
                                    lantasticCheck, mustDeleteFileBeforeOverwrite,
                                    allocWholeFileOnStart, dlgData,
                                    (op->OpFlags & OPFL_COPY_ADS) != 0,
                                    (op->OpFlags & OPFL_AS_ENCRYPTED) != 0,
                                    &setDirTimeAfterMove, asyncPar, ignInvalidName);
                if (!Error && conflictScanner != NULL && !sourceBeforeMove.empty())
                {
                    sourceBeforeMove = SalPathAddExtendedPrefixW(sourceBeforeMove.c_str());
                    if (GetFileAttributesW(sourceBeforeMove.c_str()) != INVALID_FILE_ATTRIBUTES)
                        script->MarkConflictItemSkipped(i);
                }
                JournalFileItem(op->Opcode == ocMoveDir ? "move-dir" : "move", op, Error);
                break;
            }

            case ocCreateDir:
            {
                BOOL copyADS = (op->OpFlags & OPFL_COPY_ADS) != 0;
                BOOL crAsEncrypted = (op->OpFlags & OPFL_AS_ENCRYPTED) != 0;
                BOOL ignInvalidName = (op->OpFlags & OPFL_IGNORE_INVALID_NAME) != 0;
                pd.Operation = opStrCreatingDir;
                pd.Source = op->TargetName;
                pd.Preposition = "";
                pd.Target = "";
                SetProgressDialog(hProgressDlg, &pd, dlgData);

                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);

                if ((op->OpFlags & OPFL_PARALLEL_DIR_PREPARED) != 0)
                {
                    script->AddBytesToSpeedMetersAndTFSandPS((DWORD)op->Size.Value, TRUE,
                                                             0, NULL, MAX_OP_FILESIZE);
                    totalDone += op->Size;
                    script->SetProgressSize(totalDone);
                    SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                    break;
                }

                BOOL skip, alreadyExisted;
                Error = !DoCreateDir(hProgressDlg, op->TargetName, op->Attr, clearReadonlyMask, dlgData,
                                     totalDone, op->Size, op->SourceName, copyADS, script, buffer, skip,
                                     alreadyExisted, crAsEncrypted, ignInvalidName, *op);
                if (!Error)
                {
                    if (skip) // skip directory creation
                    {
                        // skip all script operations up to the label that closes this directory
                        CQuadWord skipTotal(0, 0);
                        int createDirIndex = i;
                        while (++i < script->Count)
                        {
                            COperation* oper = &script->At(i);
                            if (oper->Opcode == ocLabelForSkipOfCreateDir && (int)oper->Attr == createDirIndex)
                            {
                                script->AddBytesToTFS(CQuadWord((DWORD)(DWORD_PTR)oper->SourceName, (DWORD)(DWORD_PTR)oper->TargetName));
                                break;
                            }
                            skipTotal += oper->Size;
                        }
                        if (i == script->Count)
                        {
                            i = createDirIndex;
                            TRACE_E("ThreadWorkerBody(): unable to find end-label for dir-create operation: opcode=" << op->Opcode << ", index=" << i);
                        }
                        else
                        {
                            totalDone += skipTotal;
                            if (conflictScanner != NULL)
                                script->CompleteConflictItem(createDirIndex, TRUE, i);
                        }
                    }
                    else
                    {
                        if (alreadyExisted)
                            op->Attr = 0x10000000 /* dir already existed */;
                        else
                            op->Attr = 0x01000000 /* dir was created */;
                    }
                    totalDone += op->Size;
                    script->SetProgressSize(totalDone);
                    SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                }
                break;
            }

            case ocCopyDirTime:
            {
                BOOL skipSetDirTime = FALSE;
                // locate the skip-label; it stores the index of the create-dir operation along with
                // whether the target directory already existed or was created (date/time are copied
                // only when we created the directory)
                COperation* skipLabel = NULL;
                if (i + 1 < script->Count && script->At(i + 1).Opcode == ocLabelForSkipOfCreateDir)
                    skipLabel = &script->At(i + 1);
                else
                {
                    if (i + 2 < script->Count && script->At(i + 2).Opcode == ocLabelForSkipOfCreateDir)
                        skipLabel = &script->At(i + 2);
                }
                if (skipLabel != NULL)
                {
                    if (skipLabel->Attr < (DWORD)script->Count)
                    {
                        COperation* crDir = &script->At(skipLabel->Attr);
                        if (crDir->Opcode == ocCreateDir && (crDir->OpFlags & OPFL_AS_ENCRYPTED) == 0)
                        {
                            if (crDir->Attr == 0x10000000 /* dir already existed */)
                                skipSetDirTime = TRUE;
                            else
                            {
                                if (crDir->Attr != 0x01000000 /* dir was created */)
                                    TRACE_E("ThreadWorkerBody(): unexpected value of Attr in create-dir operation (not 'existed' nor 'created')!");
                            }
                        }
                        else
                            TRACE_E("ThreadWorkerBody(): unexpected opcode or flags of create-dir operation! Opcode=" << crDir->Opcode << ", OpFlags=" << crDir->OpFlags);
                    }
                    else
                        TRACE_E("ThreadWorkerBody(): unexpected index of create-dir operation! index=" << skipLabel->Attr);
                }
                else
                    TRACE_E("ThreadWorkerBody(): unable to find end-label for dir-create operation (not in first following item nor in second following item)!");

                if (!skipSetDirTime)
                {
                    pd.Operation = opChangAttrs;
                    pd.Source = op->TargetName;
                    pd.Preposition = "";
                    pd.Target = "";
                    SetProgressDialog(hProgressDlg, &pd, dlgData);

                    SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);

                    FILETIME modified;
                    modified.dwLowDateTime = (DWORD)(DWORD_PTR)op->SourceName;
                    modified.dwHighDateTime = op->Attr;
                    Error = !DoCopyDirTime(hProgressDlg, op->TargetName, &modified, dlgData, FALSE);
                }
                if (!Error)
                {
                    script->AddBytesToSpeedMetersAndTFSandPS((DWORD)op->Size.Value, TRUE, 0, NULL, MAX_OP_FILESIZE);

                    totalDone += op->Size;
                    SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                }
                break;
            }

            case ocDeleteFile:
            case ocDeleteDir:
            case ocDeleteDirLink:
            {
                pd.Operation = opStrDeleting;
                pd.Source = op->SourceName;
                pd.Preposition = "";
                pd.Target = "";
                SetProgressDialog(hProgressDlg, &pd, dlgData);

                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);

                // Use a prepared protected identity when available; otherwise
                // keep the original delete worker and its retry decisions.
                if (op->Opcode == ocDeleteFile || op->Opcode == ocDeleteDir)
                    OperationJournalRecord("delete", op->SourceName, "", "pending");
                BOOL deletedOrSkipped = FALSE;
                if (TryDeleteVerifiedLeaf(hProgressDlg, *op, *script, dlgData, deletedOrSkipped))
                {
                    Error = !deletedOrSkipped;
                    if (deletedOrSkipped)
                    {
                        totalDone += op->Size;
                        SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                    }
                    JournalFileItem("delete", op, Error);
                    break;
                }
                if (op->Opcode == ocDeleteFile)
                {
                    Error = !DoDeleteFile(hProgressDlg, op->SourceName, op->Size,
                                          script, totalDone, op->Attr, dlgData, op->SourceNameWValid ? op->SourceNameW.c_str() : NULL,
                                          (op->OpFlags & OPFL_UAC_BRANCH_DELETE) ? op : nullptr);
                }
                else
                {
                    if (op->Opcode == ocDeleteDir)
                    {
                        Error = !DoDeleteDir(hProgressDlg, op->SourceName, op->Size,
                                             script, totalDone, op->Attr, (DWORD)(DWORD_PTR)op->TargetName != -1,
                                             dlgData, *op);
                    }
                    else
                    {
                        Error = !DoDeleteDirLink(hProgressDlg, op->SourceName, op->Size,
                                                 script, totalDone, dlgData);
                    }
                }
                JournalFileItem("delete", op, Error);
                break;
            }

            case ocConvert:
            {
                // output buffer - the conversion will be performed in it (in the worst case,
                // when the input file contains only CR or LF and we translate them to CRLF,
                // this buffer is twice the size of sourceBuffer) and afterwards we will write from it
                // to the temporary file
                if (tgtBuffer == NULL) // first pass?
                {
                    tgtBuffer = (char*)malloc(OPERATION_BUFFER * 2);
                    if (tgtBuffer == NULL)
                    {
                        TRACE_E(LOW_MEMORY);
                        Error = TRUE;
                        break; // error ...
                    }
                }
                pd.Operation = opStrConverting;
                pd.Source = op->SourceName;
                pd.Preposition = "";
                pd.Target = "";
                SetProgressDialog(hProgressDlg, &pd, dlgData);

                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);

                Error = !DoConvert(hProgressDlg, op->SourceName, (char*)buffer, tgtBuffer, op->Size, script,
                                   totalDone, convertData, dlgData);
                break;
            }

            case ocChangeAttrs:
            {
                pd.Operation = opChangAttrs;
                pd.Source = op->SourceName;
                pd.Preposition = "";
                pd.Target = "";
                SetProgressDialog(hProgressDlg, &pd, dlgData);

                SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);

                // Apply an eligible protected metadata request through its
                // verified identity, falling back to the original worker otherwise.
                BOOL metadataSuccess = FALSE;
                if (TryChangeBasicMetadata(hProgressDlg, *op, *attrsData, dlgData, metadataSuccess,
                                            script->ProtectedMetadataRequest.get()))
                {
                    Error = !metadataSuccess;
                    if (metadataSuccess)
                    {
                        totalDone += op->Size;
                        SetProgress(hProgressDlg, 0, CaclProg(totalDone, script->TotalSize), dlgData);
                    }
                    break;
                }
                Error = !DoChangeAttrs(hProgressDlg, op->SourceName, op->Size, (DWORD)(DWORD_PTR)op->TargetName,
                                       script, totalDone,
                                       attrsData->ChangeTimeModified ? &attrsData->TimeModified : NULL,
                                       attrsData->ChangeTimeCreated ? &attrsData->TimeCreated : NULL,
                                       attrsData->ChangeTimeAccessed ? &attrsData->TimeAccessed : NULL,
                                       attrsData->ChangeCompression, attrsData->ChangeEncryption,
                                       op->Attr, dlgData, op->SourceNameWValid ? op->SourceNameW.c_str() : NULL);
                break;
            }

            case ocLabelForSkipOfCreateDir:
                break; // no action
            }
            if (injectConflictDecision)
            {
                dlgData.OverwriteAll = savedOverwriteAll;
                dlgData.DirOverwriteAll = savedDirOverwriteAll;
                dlgData.ConflictDecisionInjected = FALSE;
                dlgData.InjectedConflictType = cmctNone;
                dlgData.InjectedTargetIdentityValid = FALSE;
            }
            if (!Error && conflictScanner != NULL && dlgData.ConflictTargetChanged)
            {
                dlgData.ConflictTargetChanged = FALSE;
                script->RequeueChangedConflictItem(i);
                SetEvent(conflictChanged);
                continue;
            }
            if (!Error && conflictScanner != NULL)
            {
                if (op->Opcode == ocCreateDir)
                {
                    std::wstring preparedTarget = GetParallelCopyPathW(op, FALSE);
                    DWORD preparedVolume = 0;
                    ULONGLONG preparedIndex = 0;
                    if (!preparedTarget.empty())
                    {
                        preparedTarget = SalPathAddExtendedPrefixW(preparedTarget.c_str());
                        if (GetParallelDirectoryIdentity(preparedTarget, preparedVolume, preparedIndex))
                            script->MarkConflictDirectoryPrepared(i,
                                op->Attr == 0x01000000, preparedVolume, preparedIndex);
                    }
                }
                script->CompleteConflictItem(i, FALSE);
                SetEvent(conflictChanged);
            }
            else if (conflictScanner == NULL)
                i++;
            if (Error) break;
            WaitForSingleObject(dlgData.WorkerNotSuspended, INFINITE);
        }
        if (!Error && !*dlgData.CancelWorker && i == script->Count && totalDone != script->TotalSize &&
            (totalDone != CQuadWord(0, 0) || script->TotalSize != CQuadWord(1, 0))) // intentional change of script->TotalSize to one (prevents division by zero)
        {
            TRACE_E("ThreadWorkerBody(): operation done: totalDone != script->TotalSize (" << totalDone.Value << " != " << script->TotalSize.Value << ")");
        }
        CQuadWord transferredFileSize, progressSize;
        if (!Error && !*dlgData.CancelWorker && i == script->Count &&
            script->GetTFSandProgressSize(&transferredFileSize, &progressSize) &&
            (transferredFileSize != script->TotalFileSize ||
             progressSize != script->TotalSize &&
                 (progressSize != CQuadWord(0, 0) || script->TotalSize != CQuadWord(1, 0)))) // intentional change of script->TotalSize to one (prevents division by zero)
        {
            if (transferredFileSize != script->TotalFileSize)
            {
                TRACE_E("ThreadWorkerBody(): operation done: transferredFileSize != script->TotalFileSize (" << transferredFileSize.Value << " != " << script->TotalFileSize.Value << ")");
            }
            if (progressSize != script->TotalSize &&
                (progressSize != CQuadWord(0, 0) || script->TotalSize != CQuadWord(1, 0)))
            {
                TRACE_E("ThreadWorkerBody(): operation done: progressSize != script->TotalSize (" << progressSize.Value << " != " << script->TotalSize.Value << ")");
            }
        }
    }
    if (conflictScanner != NULL)
    {
        // A worker can stop on a refused UAC request without a Cancel command from the dialog.
        if (Error)
            SetEvent(cancelWorkerEvent);
        if (*dlgData.CancelWorker)
            SetEvent(dlgData.WorkerNotSuspended);
        WaitForSingleObject(conflictScanner, INFINITE);
        HANDLES(CloseHandle(conflictScanner));
    }
    if (conflictChanged != NULL)
    {
        script->SetConflictProgressWindow(NULL);
        script->SetConflictChangedEvent(NULL);
        HANDLES(CloseHandle(conflictChanged));
    }
    if (asyncPar != NULL)
        delete asyncPar;
    if (tgtBuffer != NULL)
        free(tgtBuffer);
    if (bufferIsAllocated)
        free(buffer);
#if defined(SAM_UAC_THIN_COPY_TEST) || defined(SAM_UAC_NATIVE_TREE_COPY)
    // Thin sessions may borrow either kind of job below.
    dlgData.ThinCopyJobs.clear();
#endif
    dlgData.TransferJobs.clear();
    if (script->CopySource)
        script->CopySource->Session.reset();
    if (!Error && !*dlgData.CancelWorker && !journalOpenKeys.empty())
        OperationJournalCommitOpen(journalOpenKeys.c_str());
    OperationJournalSeal();
    *dlgData.CancelWorker = Error;                  // if this was triggered by Cancel, make that obvious ...
    SendMessage(hProgressDlg, WM_COMMAND, IDOK, 0); // we're done ...
    WaitForSingleObject(wContinue, INFINITE);       // we need to stop the main thread
    if (external != NULL && external->Closed != NULL)
        SetEvent(external->Closed);
    if (external != NULL)
        InterlockedExchange(&external->Released, 1); // Close may delete the snapshot after this returns

    FreeScript(script); // calls delete, so the main thread cannot be running

    TRACE_I("End");
    return 0;
}

unsigned ThreadWorkerEH(void* param)
{
#ifndef CALLSTK_DISABLE
    __try
    {
#endif // CALLSTK_DISABLE
        return ThreadWorkerBody(param);
#ifndef CALLSTK_DISABLE
    }
    __except (CCallStack::HandleException(GetExceptionInformation()))
    {
        TRACE_I("Thread Worker: calling ExitProcess(1).");
        //    ExitProcess(1);
        TerminateProcess(GetCurrentProcess(), 1); // harsher exit (this one still invokes something)
        return 1;
    }
#endif // CALLSTK_DISABLE
}

DWORD WINAPI ThreadWorker(void* param)
{
    CCallStack stack;
    return ThreadWorkerEH(param);
}

HANDLE StartWorker(COperations* script, HWND hDlg, CChangeAttrsData* attrsData,
                   CConvertData* convertData, HANDLE wContinue, HANDLE workerNotSuspended,
                   HANDLE cancelWorkerEvent, BOOL* cancelWorker, int* operationProgress,
                   int* summaryProgress)
{
    CWorkerData data;
    data.WorkerNotSuspended = workerNotSuspended;
    data.CancelWorkerEvent = cancelWorkerEvent;
    data.CancelWorker = cancelWorker;
    data.OperationProgress = operationProgress;
    data.SummaryProgress = summaryProgress;
    data.WContinue = wContinue;
    data.ConvertData = convertData;
    data.Script = script;
    data.HProgressDlg = hDlg;
    data.ClearReadonlyMask = script->ClearReadonlyMask;
    if (attrsData != NULL)
    {
        data.Buffer = attrsData;
        data.BufferIsAllocated = FALSE;
    }
    else
    {
        data.BufferIsAllocated = TRUE;
        data.Buffer = malloc(max(REMOVABLE_DISK_COPY_BUFFER, OPERATION_BUFFER));
        if (data.Buffer == NULL)
        {
            TRACE_E(LOW_MEMORY);
            return NULL;
        }
    }
    DWORD threadID;
    ResetEvent(wContinue);
    *cancelWorker = FALSE;

    // if (Worker != NULL) HANDLES(CloseHandle(Worker));  // was probably unnecessary
    HANDLE worker = HANDLES(CreateThread(NULL, 0, ThreadWorker, &data, 0, &threadID));
    if (worker == NULL)
    {
        if (data.BufferIsAllocated)
            free(data.Buffer);
        TRACE_E("Unable to start Worker thread.");
        return NULL;
    }
    //  SetThreadPriority(Worker, THREAD_PRIORITY_HIGHEST);
    WaitForSingleObject(wContinue, INFINITE); // wait until it copies the data (they are on the stack)
    return worker;
}

void FreeScript(COperations* script)
{
    if (script == NULL)
        return;
    int i;
    for (i = 0; i < script->Count; i++)
    {
        COperation* op = &script->At(i);
        if (op->SourceName != NULL && op->Opcode != ocCopyDirTime && op->Opcode != ocLabelForSkipOfCreateDir)
            free(op->SourceName);
        if (op->TargetName != NULL && op->Opcode != ocChangeAttrs && op->Opcode != ocLabelForSkipOfCreateDir)
            free(op->TargetName);
    }
    if (script->WaitInQueueSubject != NULL)
        free(script->WaitInQueueSubject);
    if (script->WaitInQueueFrom != NULL)
        free(script->WaitInQueueFrom);
    if (script->WaitInQueueTo != NULL)
        free(script->WaitInQueueTo);
    delete script;
}

BOOL COperationsQueue::AddOperation(HWND dlg, int schedulingPolicy, int operationOverride,
                                    BOOL* startPaused, int* waitReason,
                                    const COperationStorageUse* storageUse)
{
    CALL_STACK_MESSAGE1("COperationsQueue::AddOperation()");

    HANDLES(EnterCriticalSection(&QueueCritSect));

    int i;
    for (i = 0; i < OperDlgs.Count; i++) // ensure uniqueness (an operation can be added only once)
        if (OperDlgs[i] == dlg)
            break;

    BOOL ret = FALSE;
    if (i == OperDlgs.Count) // the operation can be added
    {
        COperationStorageUse use;
        StorageUse_Reset(&use);
        if (storageUse != NULL && storageUse->ClaimCount > 0)
            use = *storageUse;
        else
        {
            CStorageClaim unknown;
            memset(&unknown, 0, sizeof(unknown));
            unknown.Kind = SRES_GLOBAL_UNKNOWN;
            unknown.Access = SACCESS_READWRITE;
            StorageUse_AddClaim(&use, &unknown);
        }

        if (schedulingPolicy != COSP_STORAGE_AWARE && schedulingPolicy != COSP_GLOBAL_SEQUENTIAL &&
            schedulingPolicy != COSP_ASK)
            schedulingPolicy = COSP_STORAGE_AWARE;
        if (operationOverride != COSO_DEFAULT && operationOverride != COSO_START_NOW &&
            operationOverride != COSO_WAIT_ALL)
            operationOverride = COSO_DEFAULT;

        CStorageOpView runningViews[64];
        int runningCount = 0;
        int anyOtherActive = OperDlgs.Count > 0;
        BOOL runningViewsOverflow = FALSE;
        int j;
        for (j = 0; j < OperPaused.Count; j++)
        {
            if (OperPaused[j] == 0 && runningCount < 64)
            {
                runningViews[runningCount].Claims = OperStorage[j].Claims;
                runningViews[runningCount].Count = OperStorage[j].ClaimCount;
                runningViews[runningCount].StreamDemand = OperStorage[j].StreamDemand;
                runningCount++;
            }
            else if (OperPaused[j] == 0)
                runningViewsOverflow = TRUE;
        }

        CStorageOpView candidate;
        candidate.Claims = use.Claims;
        candidate.Count = use.ClaimCount;
        candidate.StreamDemand = use.StreamDemand;
        BOOL hasFifoBarrier = FALSE;
        for (j = 0; j < OperDlgs.Count; j++)
            if (StorageOperationIsFifoBarrier(OperPolicies[j], OperOverrides[j]))
            {
                hasFifoBarrier = TRUE;
                break;
            }
        int reason = StorageOperationGetWaitReason(schedulingPolicy, operationOverride,
                                                   anyOtherActive, hasFifoBarrier, &candidate,
                                                   runningViews, runningCount,
                                                   Configuration.CopyMoveSsdParallelFiles,
                                                   Configuration.CopyMoveNvmeParallelFiles);
        if (reason == CSWR_NONE && runningViewsOverflow &&
            schedulingPolicy == COSP_STORAGE_AWARE && operationOverride == COSO_DEFAULT)
            reason = CSWR_UNKNOWN_FALLBACK;
        *startPaused = reason != CSWR_NONE;
        if (waitReason != NULL)
            *waitReason = reason;

        OperDlgs.Add(dlg);
        if (OperDlgs.IsGood())
        {
            OperPaused.Add(*startPaused ? 1 /* auto-paused */ : 0 /* running */);
            if (OperPaused.IsGood())
            {
                OperStorage.Add(use);
                if (OperStorage.IsGood())
                {
                    const int policyCount = OperPolicies.Count;
                    const int overrideCount = OperOverrides.Count;
                    const int reasonCount = OperWaitReasons.Count;
                    OperPolicies.Add(schedulingPolicy);
                    if (OperPolicies.IsGood())
                        OperOverrides.Add(operationOverride);
                    if (OperPolicies.IsGood() && OperOverrides.IsGood())
                        OperWaitReasons.Add(reason);
                    if (OperPolicies.IsGood() && OperOverrides.IsGood() && OperWaitReasons.IsGood())
                        ret = TRUE;
                    else
                    {
                        if (OperWaitReasons.Count > reasonCount) OperWaitReasons.Delete(reasonCount);
                        if (OperOverrides.Count > overrideCount) OperOverrides.Delete(overrideCount);
                        if (OperPolicies.Count > policyCount) OperPolicies.Delete(policyCount);
                        OperWaitReasons.ResetState();
                        OperOverrides.ResetState();
                        OperPolicies.ResetState();
                        OperStorage.Delete(OperStorage.Count - 1);
                        if (!OperStorage.IsGood()) OperStorage.ResetState();
                        OperPaused.Delete(OperPaused.Count - 1);
                        if (!OperPaused.IsGood()) OperPaused.ResetState();
                        OperDlgs.Delete(OperDlgs.Count - 1);
                        if (!OperDlgs.IsGood()) OperDlgs.ResetState();
                    }
                }
                else
                {
                    OperStorage.ResetState();
                    OperPaused.Delete(OperPaused.Count - 1);
                    if (!OperPaused.IsGood())
                        OperPaused.ResetState();
                    OperDlgs.Delete(OperDlgs.Count - 1);
                    if (!OperDlgs.IsGood())
                        OperDlgs.ResetState();
                }
            }
            else
            {
                OperPaused.ResetState();
                OperDlgs.Delete(OperDlgs.Count - 1);
                if (!OperDlgs.IsGood())
                    OperDlgs.ResetState();
            }
        }
        else
            OperDlgs.ResetState();
    }
    else
        TRACE_E("COperationsQueue::AddOperation(): this operation has already been added!");

    HANDLES(LeaveCriticalSection(&QueueCritSect));

    return ret;
}

BOOL COperationsQueue::AddOperation(HWND dlg, BOOL startOnIdle, BOOL* startPaused,
                                    const COperationStorageUse* storageUse)
{
    return AddOperation(dlg, COSP_STORAGE_AWARE,
                        CopyMoveGetSchedulingOverride(CMS_SEQUENTIAL, startOnIdle),
                        startPaused, NULL, storageUse);
}

int COperationsQueue::GetWaitReasonForIndex(int index)
{
    CStorageOpView runningViews[64];
    int runningCount = 0;
    // Explicit waiting depends only on unfinished predecessors, not operations
    // started later. Resource scheduling still sees every running operation.
    int anyEarlierActive = index > 0;
    BOOL runningViewsOverflow = FALSE;
    BOOL hasFifoBarrier = FALSE;
    for (int j = 0; j < OperDlgs.Count; j++)
    {
        if (j == index)
            continue;
        if (j < index && StorageOperationIsFifoBarrier(OperPolicies[j], OperOverrides[j]))
            hasFifoBarrier = TRUE;
        if (OperPaused[j] == 0 && runningCount < 64)
        {
            runningViews[runningCount].Claims = OperStorage[j].Claims;
            runningViews[runningCount].Count = OperStorage[j].ClaimCount;
            runningViews[runningCount].StreamDemand = OperStorage[j].StreamDemand;
            runningCount++;
        }
        else if (OperPaused[j] == 0)
            runningViewsOverflow = TRUE;
    }

    CStorageOpView candidate;
    candidate.Claims = OperStorage[index].Claims;
    candidate.Count = OperStorage[index].ClaimCount;
    candidate.StreamDemand = OperStorage[index].StreamDemand;
    int reason = StorageOperationGetWaitReason(OperPolicies[index], OperOverrides[index],
                                               anyEarlierActive, hasFifoBarrier, &candidate,
                                               runningViews, runningCount,
                                               Configuration.CopyMoveSsdParallelFiles,
                                               Configuration.CopyMoveNvmeParallelFiles);
    if (reason == CSWR_NONE && runningViewsOverflow &&
        OperPolicies[index] == COSP_STORAGE_AWARE && OperOverrides[index] == COSO_DEFAULT)
        reason = CSWR_UNKNOWN_FALLBACK;
    return reason;
}

void COperationsQueue::TryResumeCompatible(HWND* foregroundWnd)
{
    for (int i = 0; i < OperDlgs.Count; i++)
    {
        if (OperPaused[i] != 1)
            continue;
        int reason = GetWaitReasonForIndex(i);
        if (OperWaitReasons[i] != (DWORD)reason)
        {
            OperWaitReasons[i] = reason;
            PostMessage(OperDlgs[i], WM_USER_PROGRDLG_QUEUE_REASON, reason, 0);
        }
        if (reason == CSWR_NONE)
        {
            OperPaused[i] = 0;
            PostMessage(OperDlgs[i], WM_COMMAND, CM_RESUMEOPER, 0);
            if (foregroundWnd != NULL && *foregroundWnd == NULL)
                *foregroundWnd = OperDlgs[i];
        }
    }
}

void COperationsQueue::OperationEnded(HWND dlg, BOOL doNotResume, HWND* foregroundWnd)
{
    CALL_STACK_MESSAGE1("COperationsQueue::OperationEnded()");
    HANDLES(EnterCriticalSection(&QueueCritSect));
    int i;
    for (i = 0; i < OperDlgs.Count; i++)
        if (OperDlgs[i] == dlg)
            break;
    if (i == OperDlgs.Count)
        TRACE_E("COperationsQueue::OperationEnded(): unexpected situation: operation was not found!");
    else
    {
        OperDlgs.Delete(i); OperPaused.Delete(i); OperStorage.Delete(i);
        OperPolicies.Delete(i); OperOverrides.Delete(i); OperWaitReasons.Delete(i);
        if (!OperDlgs.IsGood()) OperDlgs.ResetState();
        if (!OperPaused.IsGood()) OperPaused.ResetState();
        if (!OperStorage.IsGood()) OperStorage.ResetState();
        if (!OperPolicies.IsGood()) OperPolicies.ResetState();
        if (!OperOverrides.IsGood()) OperOverrides.ResetState();
        if (!OperWaitReasons.IsGood()) OperWaitReasons.ResetState();
        if (!doNotResume)
        {
            HWND firstResumed = NULL;
            TryResumeCompatible(&firstResumed);
            if (foregroundWnd != NULL && firstResumed != NULL && GetForegroundWindow() == dlg)
                *foregroundWnd = firstResumed;
        }
    }
    HANDLES(LeaveCriticalSection(&QueueCritSect));
}

void COperationsQueue::SetPaused(HWND dlg, int paused)
{
    CALL_STACK_MESSAGE1("COperationsQueue::SetPaused()");
    HANDLES(EnterCriticalSection(&QueueCritSect));
    int i;
    for (i = 0; i < OperDlgs.Count; i++)
        if (OperDlgs[i] == dlg)
        {
            OperPaused[i] = paused;
            OperWaitReasons[i] = CSWR_NONE;
            break;
        }
    if (i == OperDlgs.Count)
        TRACE_E("COperationsQueue::SetPaused(): operation was not found!");
    HANDLES(LeaveCriticalSection(&QueueCritSect));
}

BOOL COperationsQueue::IsEmpty()
{
    CALL_STACK_MESSAGE1("COperationsQueue::IsEmpty()");
    HANDLES(EnterCriticalSection(&QueueCritSect));
    BOOL ret = OperDlgs.Count == 0;
    HANDLES(LeaveCriticalSection(&QueueCritSect));
    return ret;
}

void COperationsQueue::AutoPauseOperation(HWND dlg, HWND* foregroundWnd)
{
    CALL_STACK_MESSAGE1("COperationsQueue::AutoPauseOperation()");
    HANDLES(EnterCriticalSection(&QueueCritSect));
    int i;
    for (i = 0; i < OperDlgs.Count; i++)
        if (OperDlgs[i] == dlg)
        {
            HWND movedDlg = dlg;
            COperationStorageUse movedStorage = OperStorage[i];
            DWORD movedPolicy = OperPolicies[i];
            for (int j = i; j + 1 < OperDlgs.Count; j++)
            {
                OperDlgs[j] = OperDlgs[j + 1]; OperPaused[j] = OperPaused[j + 1];
                OperStorage[j] = OperStorage[j + 1]; OperPolicies[j] = OperPolicies[j + 1];
                OperOverrides[j] = OperOverrides[j + 1]; OperWaitReasons[j] = OperWaitReasons[j + 1];
            }
            int last = OperDlgs.Count - 1;
            OperDlgs[last] = movedDlg; OperPaused[last] = 1; OperStorage[last] = movedStorage;
            OperPolicies[last] = movedPolicy; OperOverrides[last] = COSO_WAIT_ALL;
            OperWaitReasons[last] = CSWR_EXPLICIT_OR_GLOBAL_WAIT;
            break;
        }
    if (i == OperDlgs.Count)
        TRACE_E("COperationsQueue::AutoPauseOperation(): operation was not found!");
    HWND firstResumed = NULL;
    TryResumeCompatible(&firstResumed);
    if (foregroundWnd != NULL && firstResumed != NULL && GetForegroundWindow() == dlg)
        *foregroundWnd = firstResumed;
    HANDLES(LeaveCriticalSection(&QueueCritSect));
}

int COperationsQueue::GetWaitReason(HWND dlg)
{
    HANDLES(EnterCriticalSection(&QueueCritSect));
    int reason = CSWR_NONE;
    for (int i = 0; i < OperDlgs.Count; i++)
        if (OperDlgs[i] == dlg)
        {
            if (OperPaused[i] == 1)
                reason = OperWaitReasons[i];
            break;
        }
    HANDLES(LeaveCriticalSection(&QueueCritSect));
    return reason;
}

int COperationsQueue::GetNumOfOperations()
{
    CALL_STACK_MESSAGE1("COperationsQueue::GetNumOfOperations()");

    HANDLES(EnterCriticalSection(&QueueCritSect));
    int c = OperDlgs.Count;
    HANDLES(LeaveCriticalSection(&QueueCritSect));
    return c;
}
