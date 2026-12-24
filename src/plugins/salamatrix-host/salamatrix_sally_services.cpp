// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Export the Salamatrix service registry from the Sally framework DLL. | Sally has no host QueryService, so runtimes look up framework services through the plugin module. | | Grok 4.7 |

#include <windows.h>
#include <string.h>
#include <map>
#include <string>

namespace
{
struct ServiceRecord
{
    DWORD Version;
    void* Interface;
    std::string ProviderName;
    void* Owner;
    int Leases;
};

CRITICAL_SECTION g_lock;
BOOL g_lockReady = FALSE;
std::map<std::string, ServiceRecord> g_services;

void EnsureLock()
{
    if (!g_lockReady)
    {
        InitializeCriticalSection(&g_lock);
        g_lockReady = TRUE;
    }
}

class Guard
{
public:
    Guard()
    {
        EnsureLock();
        EnterCriticalSection(&g_lock);
    }
    ~Guard() { LeaveCriticalSection(&g_lock); }
};
} // namespace

extern "C" BOOL WINAPI SalamatrixQueryService(const char* serviceId, DWORD minimumVersion,
                                              void** iface, DWORD* version, const char** providerName)
{
    if (iface != NULL)
        *iface = NULL;
    if (version != NULL)
        *version = 0;
    if (providerName != NULL)
        *providerName = NULL;
    if (serviceId == NULL)
        return FALSE;
    Guard guard;
    std::map<std::string, ServiceRecord>::iterator it = g_services.find(serviceId);
    if (it == g_services.end() || it->second.Version < minimumVersion)
        return FALSE;
    if (iface != NULL)
        *iface = it->second.Interface;
    if (version != NULL)
        *version = it->second.Version;
    if (providerName != NULL)
        *providerName = it->second.ProviderName.c_str();
    return TRUE;
}

extern "C" BOOL WINAPI SalamatrixRegisterServiceOwned(const char* serviceId, DWORD version, void* iface,
                                                      const char* providerName, void* owner)
{
    if (serviceId == NULL || iface == NULL)
        return FALSE;
    Guard guard;
    std::map<std::string, ServiceRecord>::iterator it = g_services.find(serviceId);
    if (it != g_services.end() && it->second.Interface != iface)
        return FALSE;
    ServiceRecord record;
    record.Version = version;
    record.Interface = iface;
    record.ProviderName = providerName != NULL ? providerName : "";
    record.Owner = owner;
    record.Leases = it != g_services.end() ? it->second.Leases : 0;
    g_services[serviceId] = record;
    return TRUE;
}

extern "C" BOOL WINAPI SalamatrixUnregisterServiceOwned(const char* serviceId, void* iface, void* owner)
{
    if (serviceId == NULL)
        return FALSE;
    Guard guard;
    std::map<std::string, ServiceRecord>::iterator it = g_services.find(serviceId);
    if (it == g_services.end())
        return FALSE;
    if (iface != NULL && it->second.Interface != iface)
        return FALSE;
    if (owner != NULL && it->second.Owner != owner)
        return FALSE;
    if (it->second.Leases > 0)
        return FALSE;
    g_services.erase(it);
    return TRUE;
}

extern "C" BOOL WINAPI SalamatrixAcquireService(const char* serviceId, void* iface, void* owner)
{
    UNREFERENCED_PARAMETER(owner);
    if (serviceId == NULL)
        return FALSE;
    Guard guard;
    std::map<std::string, ServiceRecord>::iterator it = g_services.find(serviceId);
    if (it == g_services.end())
        return FALSE;
    if (iface != NULL && it->second.Interface != iface)
        return FALSE;
    ++it->second.Leases;
    return TRUE;
}

extern "C" BOOL WINAPI SalamatrixReleaseService(const char* serviceId, void* iface, void* owner)
{
    UNREFERENCED_PARAMETER(owner);
    if (serviceId == NULL)
        return FALSE;
    Guard guard;
    std::map<std::string, ServiceRecord>::iterator it = g_services.find(serviceId);
    if (it == g_services.end())
        return FALSE;
    if (iface != NULL && it->second.Interface != iface)
        return FALSE;
    if (it->second.Leases > 0)
        --it->second.Leases;
    return TRUE;
}
