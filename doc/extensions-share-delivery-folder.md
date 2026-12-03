<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-02 | Explain how to use Share Link, Delivery Package, and Folder Plan. | The commands, service contract, and limits need to be visible before the packages are treated as finished. | https://github.com/KRtkovo-eu-AI/salamander/issues/878 https://github.com/KRtkovo-eu-AI/salamander/issues/879 https://github.com/KRtkovo-eu-AI/salamander/issues/883 | Grok 4.7 |
-->

# Share Link, Delivery Package, and Folder Plan

These three Salamatrix packages are installed with the PowerShell runtime. Their commands appear in the Plugins menu, the file-panel context menu, and, for the main command, the toolbar. Every window is a Salamatrix dialog: the text and buttons sit on a client the size of the form, in the same dialog units as the other Salamander windows. Editors accept Enter as a new line.

The same steps are copied into `README.md` inside each package, because an installed build receives the package directory and does not receive this `doc` file.

## Share Link

Share Link uploads exactly one file to an HTTPS service that you configure. It does not host files itself, and it does not upload a folder or a multiple selection.

1. Choose **Configure file sharing**.
2. Enter the service address, for example `https://share.example.com/upload`. A bearer token is optional and is stored with the extension.
3. The dialog states the contract the service must implement:
   - one `POST`;
   - the request body is the raw file;
   - `X-File-Name` carries the file name;
   - `Authorization: Bearer` is sent only when a token is saved;
   - the response is either `{"url":"https://..."}` or the `https` link alone.
4. Focus or select one file and choose **Share file**. The path and the service are shown, and nothing is uploaded until you confirm.
5. After a successful response, a compact dialog shows the link. **Copy link** puts it on the clipboard and then opens the QR code in the viewer. **Show QR code** opens only the code. **Close** keeps the link for **Show share QR code** later.

Cancellation and a response without an `https` link do not claim that a link exists. A link that is too long to draw can still be copied.

## Delivery Package

Delivery Package checks a folder against a reusable specification and can build a local staging folder with `CONTENTS.txt`. It does not upload the package.

Open the source in the active panel. A selection limits the scan to those files and folders. With no selection, the whole panel folder is scanned. The other panel is the destination when it is a folder outside the source. Otherwise Build asks for a folder.

**Edit delivery specification** stores one rule per line:

| Line | Meaning |
| --- | --- |
| `name:` | Title written into `CONTENTS.txt` |
| `output:` | Folder created in the destination. Relative folders such as `Client/2026` are allowed |
| `pattern:` | Regular expression that each packaged file name must match |
| `required:` | At least one match is required, and every match is packaged |
| `unique:` | Exactly one match. Several matches are a conflict |
| `optional:` | Packaged when present. A final word can require an extension, as in `optional: *.pdf pdf` |

Lines that start with `#` are comments. The editor opens with a commented example.

**Scan delivery package** lists omissions, conflicts, name violations, and format violations, plus the files that would be packaged. **Build delivery package** uses the same review. Build stays unavailable while a problem remains. After you confirm a clean review, each file is copied and hashed. `CONTENTS.txt` is written only when every copied file has the source length. **Verify delivery package**, run from the finished folder or with `CONTENTS.txt` focused, checks those SHA-256 checksums.

A folder with more than 20000 files is refused. The review lists problems and a short sample of file names; the package still includes every selected file.

## Folder Plan

Folder Plan moves files from the active panel into folders in the other panel. It does not delete empty source folders, and it does not overwrite a destination that already exists.

1. Put the source folder in the active panel and the destination folder in the other panel. The destination must be outside the source.
2. Choose **Edit folder plan** if the default rules are not the ones you want. One mapping per line, `pattern=folder`. The file keeps its name. `*.jpg=Photos` moves `holiday.jpg` to `Photos/holiday.jpg`. A pattern that contains a slash is matched against the relative path. A folder name cannot contain `..` or a drive.
3. A selection limits the plan to those files and folders. With no selection, the whole panel folder is planned.
4. **Preview folder plan** shows the source, the destination, how many files are ready, how many are blocked, and one line per destination folder. Blocked rows name a name conflict or an existing destination. Nothing is moved.
5. **Apply folder plan** shows the same review. Apply then moves every ready file, creating the destination folders as it goes. A same-volume file is moved directly. A cross-volume file is copied, the sizes are compared, and only then is the source removed. The plan is rewritten after each file to `folder-plan.json` in the destination.
6. **Reconcile folder plan** reads that file. A file counts as committed when the source is gone and the destination is present, as still pending when the source remains, and as missing when both are gone.

Apply stops when you cancel. Files already moved stay moved; run Reconcile and then Apply again for the rest. A source with more than 20000 files is refused. Blocked files are left in place.
