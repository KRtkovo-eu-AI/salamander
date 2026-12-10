// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-10 | Tell the dialog when a configuration file needs elevation. | The save button can show the shield before Windows asks for consent. | | Grok 4.7 |
// | 2026-12-10 | Export a configuration file through one protected replacement. | Welcome can write config.reg in Program Files after a single consent. | | Grok 4.7 |
// | 2026-12-10 | Allow file storage in a protected install directory. | Welcome and configuration saves offer one UAC consent instead of disabling the choice. | | Grok 4.7 |
// | 2026-12-08 | Expose targeted profile locking and initialization. | Protect menu imports while writing a selected profile without changing the running profile. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-07 | Declare guarded profile reads and atomic snapshot export. | Share path-safe operations between Welcome and startup configuration flows. | https://github.com/KRtkovo-eu-AI/salamander/pull/939 | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-05 | Add isolated named profile catalog and wide-path storage. | Keep each profile's portable configuration separate from the installation-wide bootstrap. | https://github.com/KRtkovo-eu-AI/salamander/issues/876 | openai/gpt-6-luna-pro |

#pragma once

#include "consts.h"
#include "reglib\src\regparse.h"
#include <string>
#include <vector>

enum CConfigurationStorageType
{
    cstRegistry,
    cstRegFile,
};

class CConfigurationStorage
{
protected:
    CConfigurationStorageType StorageType;
    CSalamanderRegistryExAbstract* Registry;
    char FilePath[SAL_MAX_PATH];
    std::wstring WideFilePath;
    BOOL UsesWideFilePath;
    BOOL SaveOnRelease;
    TDirectArray<HKEY> ActiveRegistryKeys;
    BOOL DoNotDeleteHiddenKeysAndValues;

    CSalamanderRegistryExAbstract* CreateRegistry(CConfigurationStorageType type);
    BOOL BuildRootKeyName(char* keyName, int keyNameSize);
    BOOL LoadRegFile(CSalamanderRegistryExAbstract* registry);
    BOOL LoadRegFileWide(CSalamanderRegistryExAbstract* registry);
    BOOL SaveRegFile(BOOL showError = TRUE);
    BOOL SaveRegFileWide(BOOL showError = TRUE);
    void ShowRegFileLoadError(const char* fileName, eRPE_ERROR err);
    void ShowRegFileSaveError(HWND parent);
    void DeleteStoredRegistryConfiguration(CSalamanderRegistryExAbstract* registry, const char* keyName);

public:
    CConfigurationStorage();
    ~CConfigurationStorage();

    BOOL Initialize(CConfigurationStorageType type, const char* filePath);
    BOOL InitializeWideFile(const wchar_t* filePath);
    CSalamanderRegistryExAbstract* GetRegistry();
    CConfigurationStorageType GetStorageType() const;
    BOOL SwitchStorageType(CConfigurationStorageType newType, BOOL migrateCurrentData, const char* filePath = NULL);
    BOOL Load();
    BOOL Save(BOOL showError = TRUE);
    BOOL Flush(BOOL showError = TRUE);
    void DiscardUnsavedChanges();
    void Release();

    BOOL GetPortableConfigFilePath(char* filePath, int filePathSize);
    BOOL GetStorageTypeBootstrapFilePath(char* filePath, int filePathSize);
    BOOL LoadStorageTypeBootstrap(CConfigurationStorageType& type, char* regFilePath = NULL, int regFilePathSize = 0);
    BOOL SaveStorageTypeBootstrap(CConfigurationStorageType type, const char* regFilePath = NULL);
    BOOL CanSaveStorageTypeBootstrap();
    BOOL GetRegFilePath(char* filePath, int filePathSize) const;
    BOOL GetRegFilePathWide(std::wstring& filePath) const;
    BOOL ExportCurrentConfigurationToWideFile(const wchar_t* filePath, const char* sourceRoot);
    BOOL ExportRegistryToWideFile(CSalamanderRegistryExAbstract* registry, const wchar_t* filePath,
                                  const char* clearKeyName);
    BOOL ExportRegistryFile(HWND owner, CSalamanderRegistryExAbstract* registry, const char* filePath,
                            const char* clearKeyName, DWORD* error);
    BOOL CanWriteRegFile() const;
    // Direct write, or one UAC consent when the parent directory denies an unelevated process.
    BOOL CanUpdateConfigurationFile(const char* path) const;
    // True only when the unelevated process cannot write and the broker can ask.
    BOOL ConfigurationFileNeedsElevation(const char* path) const;
    BOOL SetRegFilePath(const char* filePath);
    BOOL OpenConfigurationRootKey(HKEY& key, BOOL createKey);
    void RegisterActiveRegistryKey(HKEY key);
    void UnregisterActiveRegistryKey(HKEY key);
    BOOL UseActiveRegistryForKey(HKEY key, const char* name = NULL);

    // Sprava seznamu known file storage paths
    BOOL LoadKnownFileStoragePaths(char paths[][SAL_MAX_PATH], int* count, int maxCount);
    BOOL AddKnownFileStoragePath(const char* path);
    BOOL RemoveKnownFileStoragePath(const char* path);

    // Ulozeni/nacteni UseWindowsDarkMode z configstorage.ini (jen pro splash screen)
    BOOL SaveUseWindowsDarkMode(BOOL useDark);
    BOOL LoadUseWindowsDarkMode(BOOL& useDark);
};

extern CConfigurationStorage ConfigurationStorage;

struct CNamedProfile
{
    GUID Id;
    std::wstring Name;
    BOOL IsLegacy;
    BOOL IsUninitialized;

    CNamedProfile() : IsLegacy(FALSE), IsUninitialized(FALSE) { ZeroMemory(&Id, sizeof(Id)); }
};

struct CProfileStartupOptions
{
    BOOL HasProfile;
    BOOL UsesId;
    BOOL ShowWelcome;
    BOOL HasLegacyImport;
    GUID RequestedId;
    std::wstring RequestedName;

    CProfileStartupOptions() : HasProfile(FALSE), UsesId(FALSE), ShowWelcome(FALSE), HasLegacyImport(FALSE)
    {
        ZeroMemory(&RequestedId, sizeof(RequestedId));
    }
};

class CProfileCatalog
{
protected:
    std::vector<CNamedProfile> Profiles;
    std::wstring RootPath;
    std::wstring CatalogPath;
    GUID DefaultProfileId;
    GUID ActiveProfileId;
    BOOL AskAtStartup;
    BOOL Portable;
    BOOL Loaded;
    HANDLE ActiveProfileLock;

    BOOL ResolveRootPath();
    BOOL LoadCatalog();
    BOOL SaveCatalog();
    BOOL AcquireCatalogLock(HANDLE& lockFile) const;
    int FindIndexById(const GUID& id) const;
    BOOL IsValidProfileName(const wchar_t* name) const;

public:
    CProfileCatalog();
    ~CProfileCatalog();

    BOOL Initialize();
    BOOL EnsureLegacyDefault(BOOL legacyConfigurationExists);
    BOOL ParseStartupOptions(CProfileStartupOptions& options) const;
    BOOL ResolveStartupProfile(const CProfileStartupOptions& options, BOOL& needsSelection);
    BOOL FindProfileByName(const wchar_t* name, GUID& id) const;
    BOOL FindProfileById(const GUID& id, const CNamedProfile*& profile) const;
    BOOL GetProfileFilePath(const GUID& id, std::wstring& filePath) const;
    BOOL GetProfileDirectoryPath(const GUID& id, std::wstring& directoryPath) const;
    BOOL GetActiveProfileFilePath(std::wstring& filePath) const;
    BOOL GetActiveProfileName(std::wstring& name) const;
    BOOL GetCatalogIdentity(unsigned __int64& identity) const;
    BOOL GetAppUserModelId(std::wstring& appUserModelId) const;
    const CNamedProfile* GetProfileAt(size_t index) const;
    size_t GetProfileCount() const;
    const GUID& GetDefaultProfileId() const;
    const GUID& GetActiveProfileId() const;
    BOOL IsActiveProfileLegacy() const;
    BOOL IsActiveProfileUninitialized() const;
    BOOL IsActiveProfileSelected() const;
    BOOL IsAskAtStartup() const;
    BOOL IsPortable() const;
    BOOL SetActiveProfile(const GUID& id);
    BOOL SwitchActiveProfileForStartup(const GUID& id, DWORD& error);
    BOOL OpenProfileConfigurationForReading(const GUID& id, HANDLE& file) const;
    BOOL OpenActiveProfileConfigurationForReading(HANDLE& file) const;
    BOOL SetDefaultProfile(const GUID& id);
    BOOL SetAskAtStartup(BOOL ask);
    BOOL CreateProfile(const wchar_t* name, BOOL copyCurrentConfiguration, const char* sourceRoot,
                       const GUID* startupSourceProfileId = NULL);
    BOOL RenameProfile(const GUID& id, const wchar_t* name);
    BOOL DeleteProfile(const GUID& id);
    // The caller owns the returned handle and must close it after the profile operation.
    BOOL AcquireProfileLock(const GUID& id, HANDLE& profileLock, DWORD& error);
    BOOL AcquireActiveProfileLock(DWORD& error);
    BOOL MarkProfileInitialized(const GUID& id);
    BOOL MarkActiveProfileInitialized();
    void ReleaseActiveProfileLock();
    BOOL TryActivateRunningProfile(const struct CCommandLineParams* params, DWORD* error = NULL) const;
    BOOL IsCurrentProfileId(const GUID& id) const;
    BOOL ValidateProfileName(const wchar_t* name) const { return IsValidProfileName(name); }
};

extern CProfileCatalog ProfileCatalog;
BOOL ParseProfileStartupOptions(CProfileStartupOptions& options);
BOOL ReceiveProfileActivation(HWND targetWindow, HWND senderWindow, const COPYDATASTRUCT* copyData);
