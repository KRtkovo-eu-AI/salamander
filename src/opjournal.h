// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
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

// Shows the interrupted operation and offers to remove sources of verified
// copies or to leave every file unchanged.
void OperationJournalOfferRecovery(HWND parent);
