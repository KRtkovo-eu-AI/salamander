// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-04 | Return the byte count from case conversion. | Allow Unicode mappings with different UTF-8 lengths. | https://github.com/KRtkovo-eu-AI/salamander/issues/926 | GPT-6 |

#pragma once

struct CSourceFile
{
    char* FullName;        // allocated file name (with full path)
    char* Name;            // pointer within FullName after the last backslash or to the start of FullName
    char* Ext;             // for files: pointer in Name after the first dot from the right (except a dot at
                           // the start of the name) or to the end of Name if there is no extension;
                           // for directories: pointer to the end of Name (directories have no extensions)
    CQuadWord Size;        // file size in bytes
    DWORD Attr;            // file attributes - ORed FILE_ATTRIBUTE_XXX constants
    FILETIME LastWrite;    // time of the last write to the file (UTC-based time)
    int NameLen; // length of the FullName string (strlen(FullName))
    unsigned IsDir : 1;
    // unsigned Delete:	1; // the destructor should call free(FullName);
    unsigned State : 1; // 0 -- file not renamed (error, cancel, undo)
                        // 1 -- successfully renamed

    CSourceFile(const CFileData* fileData, const char* path, int pathLen, BOOL isDir);
    CSourceFile(const CFileData* fileData, const char* fullName, BOOL isDir);
    explicit CSourceFile(const CSalamanderDiskSelectionItem& item);
    BOOL IsGood() const { return FullName != NULL; }
    CSourceFile(CSourceFile* orig);
    CSourceFile(CSourceFile* orig, const char* newName);
    CSourceFile(WIN32_FIND_DATAW& fd, const char* path, int pathLen);
    ~CSourceFile();
    CSourceFile* SetName(const char* name);
    void SwapName(CSourceFile& other)
    {
        std::swap(FullName, other.FullName);
        std::swap(Name, other.Name);
        std::swap(Ext, other.Ext);
        std::swap(NameLen, other.NameLen);
    }
};


// CSourceFile owns malloc-backed path text. Keep the plugin's established
// non-throwing allocation contract even when a helper needs temporary strings.
#if defined(_DEBUG) && defined(_MSC_VER) && defined(new)
#undef new
#define RENAMER_RESTORE_SOURCE_NEW
#endif
template <class... Args>
CSourceFile* NewSourceFile(Args&&... args)
{
    CSourceFile* file = NULL;
    try
    {
        file = new (std::nothrow) CSourceFile(std::forward<Args>(args)...);
    }
    catch (const std::bad_alloc&)
    {
    }
    if (file != NULL && file->IsGood())
        return file;
    delete file;
    SetLastError(ERROR_NOT_ENOUGH_MEMORY);
    return NULL;
}
#ifdef RENAMER_RESTORE_SOURCE_NEW
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RENAMER_RESTORE_SOURCE_NEW
#endif

enum CChangeCase
{
    ccDontChange,
    ccLower,
    ccUpper,
    ccMixed,
    ccStripDia
};

enum CRenameSpec
{
    rsFileName,
    rsRelativePath,
    rsFullPath
};

struct CRenamerOptions
{
    char NewName[3 * MAX_PATH];
    char SearchFor[3 * MAX_PATH];
    char ReplaceWith[3 * MAX_PATH];
    BOOL CaseSensitive;
    BOOL WholeWords;
    BOOL Global;
    BOOL RegExp;
    BOOL ExcludeExt;
    CChangeCase FileCase;
    CChangeCase ExtCase;
    BOOL IncludePath;
    CRenameSpec Spec;

    CRenamerOptions() { Reset(FALSE); }
    void Reset(BOOL soft);
    BOOL Load(HKEY regKey, CSalamanderRegistryAbstract* registry);
    BOOL Save(HKEY regKey, CSalamanderRegistryAbstract* registry);
};

// ****************************************************************************

extern const char* VarOriginalName;
extern const char* VarDrive;
extern const char* VarPath;
extern const char* VarRelativePath;
extern const char* VarName;
extern const char* VarNamePart;
extern const char* VarExtPart;
extern const char* VarSize;
extern const char* VarTime;
extern const char* VarDate;
extern const char* VarCounter;

class CRenamer;

struct CExecuteNewNameParam
{
    CRenameSpec Spec;
    const CSourceFile* File;
    int Counter;
    int RootLen;
};

extern CVarString::CVariableEntry NewNameVariables[];

enum CRenamerErrorType
{
    retGenericError,
    retNewName,
    retBMSearch,
    retRegExp,
    retReplacePattern
};

// ****************************************************************************

class CRenamer
{
protected:
    const char* Root;
    int& RootLen;

    // information about the last error
    int Error, ErrorPos1, ErrorPos2;
    CRenamerErrorType ErrorType;

    CRenameSpec Spec;
    CVarString NewName;
    CChangeCase FileCase;
    CChangeCase ExtCase;
    BOOL IncludePath;

    BOOL Substitute;
    CSalamanderBMSearchData* BMSearch;
    CRegExpAbstract* RegExp;
    char ReplaceWith[3 * MAX_PATH];
    int ReplaceWithLen;
    BOOL UseRegExp;
    BOOL WholeWords;
    BOOL Global;
    BOOL ExcludeExt;

public:
    CRenamer(const char* root, int& rootLen);
    ~CRenamer();

    BOOL IsGood() { return Error == 0; }
    void GetError(int& error, int& errorPos1, int& errorPos2,
                  CRenamerErrorType& errorType)
    {
        error = Error;
        errorPos1 = ErrorPos1;
        errorPos2 = ErrorPos2;
        errorType = ErrorType;
    }

    BOOL SetOptions(CRenamerOptions* options);

    int Rename(CSourceFile* file, int counter, char* newName, int capacity,
               char** newPart);

protected:
    int BMSearchForward(const char* string, int length, int offset);
    int BMSubst(const char* source, int len, char* dest, int max);
    BOOL ValidetaReplacePattern(); // must be called before SafeSubst, but only after RegCompile
    int SafeSubst(char* dest, int max, int& pos);
    int RESubst(const char* source, int len, char* dest, int max);
};

// Returns the number of bytes written, or -1 on conversion or capacity failure.
int ChangeCase(CChangeCase change, char* dest, int capacity, const char* source,
               const char* start, int length);
