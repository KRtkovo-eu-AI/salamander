<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-02 | Describe how to scan, build, and verify a delivery package. | The specification and the destination are part of using the package. | https://github.com/KRtkovo-eu-AI/salamander/issues/879 | Grok 4.7 |
-->

# Delivery Package

Delivery Package checks a folder against a saved specification and can build a local folder with `CONTENTS.txt`. It does not upload the result.

Open the source in the active panel. A selection limits the scan to those files and folders. With nothing selected, the whole folder is scanned. When the other panel is a folder outside the source, Build uses it. Otherwise Build asks for a folder.

**Edit delivery specification** uses one rule per line:

- `name:` is the title stored in `CONTENTS.txt`.
- `output:` is the folder created in the destination. `Client/2026` is allowed.
- `pattern:` is a regular expression the file name must match.
- `required:` packages every match and demands at least one.
- `unique:` demands exactly one match. Several matches are a conflict.
- `optional:` packages matches when they exist. A final word can require an extension: `optional: *.pdf pdf`.

A line that starts with `#` is a comment. The editor opens with an example. Enter inserts a new line.

**Scan delivery package** reports missing files, conflicts, names that break the pattern, and wrong extensions. **Build delivery package** shows the same review and the destination. Build is offered only when the scan is clean. Each file is then copied and hashed. `CONTENTS.txt` is written only after every copy has the same length as its source.

Open the finished folder, or focus `CONTENTS.txt`, and choose **Verify delivery package** to check the SHA-256 checksums.

More than 20000 files is refused. The review shows the problems and a short sample of names; every selected file is still included.
