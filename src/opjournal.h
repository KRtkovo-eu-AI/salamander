// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Keep recovery off until File Operations enables it. | Discard forgets the record, and a directory path is resumed without a trailing separator. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-02 | Resume an interrupted copy from the journal. | Yes finishes the recorded files, and a new configuration does not inherit an old journal. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
// | 2026-12-02 | Record file-operation intent and completion. | An interrupted copy, move, or delete can be shown and reconciled. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |

#pragma once

// Appends one durable state for a file item. States are pending, copied,
// committed, failed, and skipped. copied means the destination matches the
// source and the source is still present.
void OperationJournalRecord(const char* kind, const char* source, const char* target,
                            const char* state);

// Returns the latest state, or NULL when the item is not in the journal.
const char* OperationJournalCurrent(const char* source, const char* target);

// Drops a finished journal. An item that is still pending, copied, or failed
// keeps the file for the next start.
void OperationJournalSeal();

// Removes the journal without prompting. A new configuration must not show a
// recovery left behind by an earlier profile.
void OperationJournalDiscard();

// Shows the interrupted operation after the main window is visible, when the
// File Operations option is enabled. Yes finishes recorded copies and moves
// and removes sources of verified copies. Discard leaves every file unchanged
// and forgets the record. Cancel keeps the record for the next start.
void OperationJournalOfferRecovery(HWND parent);
