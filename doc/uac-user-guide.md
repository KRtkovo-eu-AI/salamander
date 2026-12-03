<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-02 | Update the administrator access guide. | Describe integrated UAC behavior separately from historical pilot evidence. | | GPT-6 |
| 2026-11-09 | Explain how to inspect a long path in the administrator dialog. | Document the scrollable path and keyboard shortcut. | | Codex |
| 2026-11-09 | Document protected Find cancellation and move verification. | Match the native progress display and verified search behavior. | | Codex |
| 2026-11-09 | Explain how to restore the selection after a cancelled F5 batch. | Use the existing panel command before deciding which items to retry. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Describe F5 recovery and the panel size command. | Explain the fresh overwrite decision and the existing shortcut for folder sizes. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Explain the source restriction for elevated security copies. | Document the protected source requirement verified in the VM. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Document the same-account Shell recycle boundary. | The Windows credential path can use a different account’s bin. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Update protected Recycle Bin acceptance after the Shell retry fix. | Record the verified original-account result and remaining restore checks. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Record protected Recycle Bin acceptance status. | Distinguish the verified cancellation from the failed approved retry. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Explain progress during elevated transfers. | Distinguish in-flight bytes from a confirmed result. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Remove fixed F6 size and time limits from the pilot. | Describe the streamed move and its remaining eligibility rules. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Describe the protected Recycle Bin pilot. | Distinguish a verified single-file recycle from permanent deletion. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Describe the protected VM staging path. | Remove the custom installer from the UAC scope. | | GPT-6.1 Sol (Codex) |
| 2026-11-09 | Document the native UAC pilot and its limits. | Explain consent, partial results and the scope of acceptance testing. | | GPT-6.1 Sol (Codex) |
-->

# Administrator access in Open Samandarin

The file manager runs with the account and permissions you normally use. If an eligible operation requires administrator access, choose **Administrator** (the shield button) to request permission for the operation shown. Windows may ask for an administrator's credentials; enter them in the Windows prompt. Some operation dialogs indicate the required elevation with a shield on their confirmation button. The application uses a matching broker from a protected installation location on a local fixed drive; see the [broker documentation](../src/uacbroker/README.md).

When the administrator dialog shows a long path in a scrollable field, click the field and press **Ctrl+End** to see the final component. **Cancel** is the default choice for F7.

## What one approval covers

- For an eligible file job, approval covers later eligible items within the same operation and the approved path scope. A new job or wider scope can require another approval. Overwriting an existing file still follows the usual conflict dialog. If the target changes while you are approving the operation, review the new conflict.
- In a protected folder panel, an approved read session can be reused for navigation, refreshing the listing, size calculation and internal **F3** within its approved scope. Changing files or launching an external program can require separate permission. An icon shield indicates that an access check found a restriction; it does not guarantee that administrator access will succeed.
- In Find, accessible results can appear while the protected scope is awaiting approval. Approving a listing does not by itself authorize content, keyword or duplicate-content checks. If access is declined, results from accessible locations remain available. Treat results as incomplete when Find reports inaccessible locations or files. **Stop** ends the current search and keeps the results already shown. Starting another search can require fresh approval.
- In the built-in ZIP panel, the approved read session covers navigation, refresh and reading eligible entries, including **F3**. **F5** extraction to a protected destination and edits to the original ZIP require separate approval. Leaving the archive ends its read session.

## Supported paths and operations

| Operation | Supported scope |
| --- | --- |
| Create, rename and change metadata | **F7** for a single folder, **F2** and Quick Rename, and **Ctrl+F2** for supported attributes and timestamps. Selected link types can be renamed without touching their targets. |
| Copy and move | **F5** and **F6** support eligible local file operations, including replacement where supported. Supported cross-volume moves stream file data and named streams. Eligibility depends on the operation, source and destination, streams, sparse allocation, compression and security metadata. Preserving explicit NTFS permissions through elevation requires a protected source file with an explicit DACL and no ordinary-user write access. |
| Copy a folder tree | **F5** supports eligible tree copies; supported source and destination combinations and limits depend on the transfer path. |
| EFS | Eligible single-file **F5** uses encrypted backup and restore on NTFS. Opening the copied file still requires the appropriate EFS key. |
| Delete | **Shift+Delete** offers elevation for eligible permanent deletion. This includes supported single symbolic links and junctions and leaves their targets intact. **Delete** uses the Windows Recycle Bin under the ordinary account. An eligible protected file can be retried with administrator access when same-account elevation is available; a retry that would use a different administrator's bin stays at the access-denied result. A confirmed result requires the file in the original user's bin. A failed recycle request never switches automatically to permanent deletion. |
| Read and inspect | Protected panel listings, size calculation with **Space**, **Ctrl+Q** or **Ctrl+Shift+F10** in a disk panel, supported **Alt+F7** Find queries, and **F3** in the internal viewer. **F4** can explicitly launch an eligible editor as administrator for the original file. |
| ZIP and ZIP64 | Listing in the ordinary archive panel, internal viewing of eligible entries, extraction, and adding, replacing or deleting eligible entries in protected archives. Protected extraction has separate limits, including 16 MiB per expanded file, 4,096 entries and a 64 MiB serialized selection. These limits are distinct from internal F3 viewing. |

Administrator operations apply to supported local paths and the built-in ZIP integration. Network shares, mapped drives and general plugin elevation are outside the documented scope. The [implementation plan](uac-implementation-plan.md) lists detailed file system and metadata combinations, limits and their verification status. Some objects can remain inaccessible even after approval; skipped or inaccessible items can make a result incomplete.

## Progress during elevated transfers

The normal Copy or Move window shows progress while the broker copies eligible files or a folder tree. A shield in the title bar marks the active administrator step. A cross-volume move can still be checking the copy or removing the source after the data has been transferred. The operation reaches completion when the broker confirms the result.

For EFS, percentages appear during import of the encrypted data. The initial export has no known total size. If the normal worker already copied the file, the broker checks that copy before removing the original. During this check, the current-file bar can move again. The overall bar and transferred-byte total keep the work already counted during copying.

## Cancellation and interrupted operations

Cancelling the Windows prompt leaves the elevated step unstarted. Changes already completed earlier in the job remain in place. After cancelling **F5**, activate the original source panel and choose **Edit → Restore Selection** to bring back the original selection. Check the destination before retrying any of those files. If Samandarin cannot confirm a result, check the source and destination before retrying. A cross-volume move can leave a complete destination and the original source. This can also happen if you cancel during verification after copying finishes. If a move into the Recycle Bin cannot be confirmed, check both the original location and the Recycle Bin. A failed recycle request never switches automatically to permanent deletion.

If a protected **F5** overwrite is interrupted while the original is held in a recovery backup, retrying the same copy can restore the original. Review the normal overwrite dialog before proceeding. Choose **Cancel** to keep the restored file. If another operation is still using the destination and Samandarin reports a sharing violation, wait for that operation to finish before retrying.
