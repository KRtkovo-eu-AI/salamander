// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Generate Sally compat class headers and unused-method stubs. | The plugin-only Sally port implements a Samandarin-shaped host facade. | | Grok 4.7 |
// Generated declaration for CSalamatrixCompatDebug. Do not edit by hand.
#pragma once

class CSalamatrixCompatDebug : public CSalamanderDebugAbstract
{
public:
    virtual void WINAPI TraceI(const char* file, int line, const char* str);
    virtual void WINAPI TraceIW(const WCHAR* file, int line, const WCHAR* str);
    virtual void WINAPI TraceE(const char* file, int line, const char* str);
    virtual void WINAPI TraceEW(const WCHAR* file, int line, const WCHAR* str);
    virtual void WINAPI TraceAttachThread(HANDLE thread, unsigned tid);
    virtual void WINAPI TraceSetThreadName(const char* name);
    virtual void WINAPI TraceSetThreadNameW(const WCHAR* name);
    virtual unsigned WINAPI CallWithCallStack(unsigned(WINAPI* threadBody)(void*), void* param);
    virtual void WINAPI Push(const char* format, va_list args, CCallStackMsgContext* callStackMsgContext, BOOL doNotMeasureTimes);
    virtual void WINAPI Pop(CCallStackMsgContext* callStackMsgContext);
    virtual void WINAPI SetThreadNameInVC(const char* name);
    virtual void WINAPI SetThreadNameInVCAndTrace(const char* name);
    virtual void WINAPI TraceConnectToServer();
    virtual void WINAPI AddModuleWithPossibleMemoryLeaks(const char* fileName);
};
