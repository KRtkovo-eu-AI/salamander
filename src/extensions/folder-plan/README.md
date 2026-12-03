<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-02 | Describe how to preview, apply, and reconcile a folder plan. | The panels, rules, and recovery file need to be stated with the command. | https://github.com/KRtkovo-eu-AI/salamander/issues/883 | Grok 4.7 |
-->

# Folder Plan

Folder Plan moves files from the active panel into folders in the other panel. Empty source folders are left in place, and an existing destination is not overwritten.

1. Open the source in the active panel and the destination in the other panel. The destination must be outside the source.
2. Choose **Edit folder plan** when the defaults are not enough. Each line is `pattern=folder`, and the file keeps its name. `*.jpg=Photos` moves `holiday.jpg` to `Photos/holiday.jpg`. A pattern that contains a slash is compared with the relative path. Enter inserts a new line.
3. A selection limits the plan to those files and folders. With nothing selected, the whole panel folder is planned.
4. **Preview folder plan** shows both paths, the number of ready and blocked files, and one line per destination folder. Blocked lines name a conflict or an existing file. Nothing is moved.
5. **Apply folder plan** uses the same review, then moves every ready file and creates the destination folders. On the same volume the file is moved. Across volumes it is copied, the sizes are compared, and the source is removed only when they match. `folder-plan.json` in the destination is updated after each file.
6. **Reconcile folder plan** reads that file. Committed means the source is gone and the destination is present. Pending means the source is still there. Missing means both are gone.

Cancel leaves the remaining files unmoved. Run Reconcile, then Apply again. More than 20000 files is refused.
