// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-04 | Map file names and replacements using Unicode casing. | Preserve non-ASCII names and handle changes in encoded length. | https://github.com/KRtkovo-eu-AI/salamander/issues/926 | GPT-6 |

#include "precomp.h"

// ****************************************************************************
//
// CSourceFile
//

CSourceFile::CSourceFile(const CFileData* fileData,
                         const char* path, int pathLen, BOOL isDir)
    : FullName(NULL), Name(NULL), Ext(NULL), NameLen(0), IsDir(isDir ? 1 : 0), State(0)
{
    std::string fullName(path, pathLen);
    if (!fullName.empty() && fullName.back() != '\\')
        fullName += '\\';
    fullName += fileData->UseWideName() ? RenamerPaths::ToUtf8(fileData->NameW) : fileData->Name;
    SetName(fullName.c_str());
    Size = fileData->Size;
    Attr = fileData->Attr;
    FileTimeToLocalFileTime(&fileData->LastWrite, &LastWrite);
}

CSourceFile::CSourceFile(const CFileData* fileData, const char* fullName, BOOL isDir)
    : FullName(NULL), Name(NULL), Ext(NULL), NameLen(0), IsDir(isDir ? 1 : 0), State(0)
{
    SetName(fullName);
    if (FullName != NULL && Ext == Name + 1)
        Ext = FullName + NameLen; // retain the panel constructor's dotfile extension rule
    Size = fileData->Size;
    Attr = fileData->Attr;
    FileTimeToLocalFileTime(&fileData->LastWrite, &LastWrite);
}

// The SDK supplies complete, owned paths in every disk-panel view.
CSourceFile::CSourceFile(const CSalamanderDiskSelectionItem& item)
    : FullName(NULL), Name(NULL), Ext(NULL), NameLen(0), IsDir(item.IsDir ? 1 : 0), State(0)
{
    const std::string fullName = RenamerPaths::ToUtf8(item.FullPathW);
    if (fullName.empty())
    {
        SetLastError(ERROR_INVALID_NAME);
        return;
    }
    SetName(fullName.c_str());
    if (FullName != NULL && Ext == Name + 1)
        Ext = FullName + NameLen;
    Size = item.Size;
    Attr = item.Attr;
    FileTimeToLocalFileTime(&item.LastWrite, &LastWrite);
}

CSourceFile::CSourceFile(CSourceFile* orig)
    : FullName(NULL), Name(NULL), Ext(NULL), NameLen(0), IsDir(orig->IsDir), State(0)
{
    SetName(orig->FullName);
    if (FullName != NULL)
        Ext = FullName + (orig->Ext - orig->FullName);
    Size = orig->Size;
    Attr = orig->Attr;
    LastWrite = orig->LastWrite;
}

CSourceFile::CSourceFile(CSourceFile* orig, const char* newName)
    : FullName(NULL), Name(NULL), Ext(NULL), NameLen(0), IsDir(orig->IsDir), State(0)
{
    SetName(newName);
    Size = orig->Size;
    Attr = orig->Attr;
    LastWrite = orig->LastWrite;
}

CSourceFile::CSourceFile(WIN32_FIND_DATAW& fd, const char* path, int pathLen)
    : FullName(NULL), Name(NULL), Ext(NULL), NameLen(0), IsDir(FALSE), State(0)
{
    std::string fullName(path, pathLen);
    if (!fullName.empty() && fullName.back() != '\\')
        fullName += '\\';
    fullName += RenamerPaths::ToUtf8(fd.cFileName);
    SetName(fullName.c_str());
    Size = CQuadWord(fd.nFileSizeLow, fd.nFileSizeHigh);
    Attr = fd.dwFileAttributes;
    FileTimeToLocalFileTime(&fd.ftLastWriteTime, &LastWrite);
}

CSourceFile::~CSourceFile()
{
    free(FullName);
}

CSourceFile* CSourceFile::SetName(const char* name)
{
    // Allocate first: an unsuccessful undo update must not discard its identity.
    const size_t length = strlen(name);
    if (length > INT_MAX)
        return NULL;
    char* replacement = (char*)malloc(length + 1);
    if (replacement == NULL)
        return NULL;
    memcpy(replacement, name, length + 1);
    free(FullName);
    FullName = Name = replacement;
    Ext = NULL;
    char* iterator = FullName;
    while (*iterator != 0)
    {
        if (*iterator == '\\')
        {
            Name = iterator + 1;
            Ext = NULL;
        }
        if (*iterator == '.') // ".cvspass" is an extension in Windows
            Ext = iterator + 1;
        iterator++;
    }
    if (IsDir || Ext == NULL)
        Ext = iterator;
    NameLen = (int)length;
    return this;
}

// ****************************************************************************
//
// CRenamerOptions
//

const char* CONFIG_NEWNAME = "NewName";
const char* CONFIG_SEARCHFOR = "SearchFor";
const char* CONFIG_REPLACEWITH = "ReplaceWith";
const char* CONFIG_CASESENSITIVE = "CaseSensitive";
const char* CONFIG_WHOLEWORDS = "WholeWords";
const char* CONFIG_GLOBAL = "Global";
const char* CONFIG_REGEXP = "RegExp";
const char* CONFIG_EXCLUDEEXT = "ExcludeExt";
const char* CONFIG_FILECASE = "FileCase";
const char* CONFIG_EXTCASE = "ExtCase";
const char* CONFIG_INCLUDEPATH = "IncludePath";
const char* CONFIG_SPEC = "Spec";

void CRenamerOptions::Reset(BOOL soft)
{
    CALL_STACK_MESSAGE_NONE
    strcpy(NewName, "$(OriginalName)");
    SearchFor[0] = 0;
    ReplaceWith[0] = 0;
    CaseSensitive = TRUE;
    WholeWords = FALSE;
    Global = FALSE;
    RegExp = FALSE;
    ExcludeExt = FALSE;
    FileCase = ccDontChange;
    ExtCase = ccDontChange;
    IncludePath = FALSE;
    if (!soft)
        Spec = rsFileName;
}

BOOL CRenamerOptions::Load(HKEY regKey, CSalamanderRegistryAbstract* registry)
{
    CALL_STACK_MESSAGE1("CRenamerOptions::Load(, )");
    Reset(FALSE);
    registry->GetValue(regKey, CONFIG_NEWNAME, REG_SZ, NewName, 3 * MAX_PATH);
    registry->GetValue(regKey, CONFIG_SEARCHFOR, REG_SZ, SearchFor, 3 * MAX_PATH);
    registry->GetValue(regKey, CONFIG_REPLACEWITH, REG_SZ, ReplaceWith, 3 * MAX_PATH);
    registry->GetValue(regKey, CONFIG_CASESENSITIVE, REG_DWORD, &CaseSensitive, sizeof(BOOL));
    registry->GetValue(regKey, CONFIG_WHOLEWORDS, REG_DWORD, &WholeWords, sizeof(BOOL));
    registry->GetValue(regKey, CONFIG_GLOBAL, REG_DWORD, &Global, sizeof(BOOL));
    registry->GetValue(regKey, CONFIG_REGEXP, REG_DWORD, &RegExp, sizeof(BOOL));
    registry->GetValue(regKey, CONFIG_EXCLUDEEXT, REG_DWORD, &ExcludeExt, sizeof(BOOL));
    registry->GetValue(regKey, CONFIG_FILECASE, REG_DWORD, &FileCase, sizeof(int));
    registry->GetValue(regKey, CONFIG_EXTCASE, REG_DWORD, &ExtCase, sizeof(int));
    registry->GetValue(regKey, CONFIG_INCLUDEPATH, REG_DWORD, &IncludePath, sizeof(BOOL));
    registry->GetValue(regKey, CONFIG_SPEC, REG_DWORD, &Spec, sizeof(int));
    return TRUE;
}

BOOL CRenamerOptions::Save(HKEY regKey, CSalamanderRegistryAbstract* registry)
{
    CALL_STACK_MESSAGE1("CRenamerOptions::Save(, )");
    registry->SetValue(regKey, CONFIG_NEWNAME, REG_SZ, NewName, -1);
    registry->SetValue(regKey, CONFIG_SEARCHFOR, REG_SZ, SearchFor, -1);
    registry->SetValue(regKey, CONFIG_REPLACEWITH, REG_SZ, ReplaceWith, -1);
    registry->SetValue(regKey, CONFIG_CASESENSITIVE, REG_DWORD, &CaseSensitive, sizeof(BOOL));
    registry->SetValue(regKey, CONFIG_WHOLEWORDS, REG_DWORD, &WholeWords, sizeof(BOOL));
    registry->SetValue(regKey, CONFIG_GLOBAL, REG_DWORD, &Global, sizeof(BOOL));
    registry->SetValue(regKey, CONFIG_REGEXP, REG_DWORD, &RegExp, sizeof(BOOL));
    registry->SetValue(regKey, CONFIG_EXCLUDEEXT, REG_DWORD, &ExcludeExt, sizeof(BOOL));
    registry->SetValue(regKey, CONFIG_FILECASE, REG_DWORD, &FileCase, sizeof(int));
    registry->SetValue(regKey, CONFIG_EXTCASE, REG_DWORD, &ExtCase, sizeof(int));
    registry->SetValue(regKey, CONFIG_INCLUDEPATH, REG_DWORD, &IncludePath, sizeof(BOOL));
    registry->SetValue(regKey, CONFIG_SPEC, REG_DWORD, &Spec, sizeof(int));
    return TRUE;
}

// ****************************************************************************
//
// CRenamer
//

CRenamer::CRenamer(const char* root, int& rootLen)
    : Root(root), RootLen(rootLen)
{
    CALL_STACK_MESSAGE2("CRenamer::CRenamer(, %d)", rootLen);
    BMSearch = SG->AllocSalamanderBMSearchData();
    RegExp = CreateRegExp();
}

CRenamer::~CRenamer()
{
    CALL_STACK_MESSAGE1("CRenamer::~CRenamer()");
    SG->FreeSalamanderBMSearchData(BMSearch);
    ReleaseRegExp(RegExp);
}

BOOL CRenamer::SetOptions(CRenamerOptions* options)
{
    CALL_STACK_MESSAGE1("CRenamerOptions( )");
    Spec = options->Spec;
    FileCase = options->FileCase;
    ExtCase = options->ExtCase;
    IncludePath = options->IncludePath;

    if (!NewName.Compile(options->NewName, Error, ErrorPos1, ErrorPos2, NewNameVariables))
    {
        ErrorType = retNewName;
        return FALSE;
    }

    if (options->SearchFor[0] != '\0')
    {
        Substitute = TRUE;
        strcpy(ReplaceWith, options->ReplaceWith);
        ReplaceWithLen = (int)strlen(ReplaceWith);
        WholeWords = options->WholeWords;
        Global = options->Global;
        ExcludeExt = options->ExcludeExt;

        if ((UseRegExp = options->RegExp) != 0)
        {
            unsigned opts = RE_SINGLELINE;
            if (!options->CaseSensitive)
                opts |= RE_CASELES;

            if (!RegExp->RegComp(options->SearchFor, opts))
            {
                Error = GetRegExpErrorID(RegExp->GetState());
                ErrorPos1 = 0;
                ErrorPos2 = 0;
                ErrorType = retRegExp;
                return FALSE;
            }

            if (!ValidetaReplacePattern())
                return FALSE;
        }
        else
        {
            WORD flags = SASF_FORWARD;
            if (options->CaseSensitive)
                flags |= SASF_CASESENSITIVE;

            BMSearch->Set(options->SearchFor, flags);
            if (!BMSearch->IsGood())
            {
                Error = IDS_LOWMEM;
                ErrorPos1 = 0;
                ErrorPos2 = 0;
                ErrorType = retBMSearch;
                return FALSE;
            }
        }
    }
    else
        Substitute = FALSE;

    Error = 0;
    return TRUE;
}

int CRenamer::Rename(CSourceFile* file, int counter, char* newName, int capacity, char** newPart)
{
    CALL_STACK_MESSAGE_NONE
    if (!IsGood() || newName == NULL || capacity <= 0)
        return -1;

    int pathLen = 0;
    if (newPart)
    {
        switch (Spec)
        {
        case rsFileName:
        {
            pathLen = (int)(file->Name - file->FullName);
            if (pathLen >= capacity)
                return -1;
            memcpy(newName, file->FullName, pathLen);
            break;
        }
        case rsRelativePath:
        {
            pathLen = RootLen;
            if (pathLen <= 0 || pathLen >= capacity - 1)
                return -1;
            memcpy(newName, Root, pathLen);
            if (newName[pathLen - 1] != '\\')
                newName[pathLen++] = '\\';
            break;
        }
        case rsFullPath:
            break;
        }
        newName += pathLen;
        *newPart = newName;
    }

    // parameters for expanding the New Name var-string
    CExecuteNewNameParam param;
    param.Spec = Spec;
    param.File = file;
    param.Counter = counter;
    param.RootLen = RootLen;

    int l;
    if (Substitute)
    {
        TBuffer<char> temporary;
        if (!temporary.Reserve(capacity))
            return -1;
        char* tmp = temporary.Get();

        // expand the New Name into a temporary buffer
        l = NewName.Execute(tmp, capacity, &param);
        if (l < 0)
            return -1;
        // l is strlen(tmp)
        if (ExcludeExt && !file->IsDir) // extensions are searched only for files
        {
            int i = l, namel = l;
            while (--i >= 0 && tmp[i] != '\\')
            {
                if (tmp[i] == '.') // ".cvspass" is an extension in Windows
                {
                    namel = i;
                    break;
                }
            }

            // perform the requested substitution in the name
            int substl = UseRegExp ? RESubst(tmp, namel, newName, capacity - pathLen) : BMSubst(tmp, namel, newName, capacity - pathLen);

            // dokopirujeme extension
            if (substl < 0 || substl + (l - namel) >= capacity - pathLen)
                return -1;
            memcpy(newName + substl, tmp + namel, l - namel + 1);
            // calculate new name length : substed name len + appended ext len - '\0'
            l = substl + l - namel;
        }
        else
        {
            // perform the requested substitution
            l = UseRegExp ? RESubst(tmp, l, newName, capacity - pathLen) : BMSubst(tmp, l, newName, capacity - pathLen);
        }
    }
    else
    {
        // expand the New Name
        l = NewName.Execute(newName, capacity - pathLen, &param);
    }

    if (l < 0)
        return -1;

    if (FileCase != ccDontChange || ExtCase != ccDontChange)
    {
        const std::string original(newName, l);
        const size_t lastSlash = original.find_last_of('\\');
        const size_t fileStart = lastSlash == std::string::npos ? 0 : lastSlash + 1;
        size_t extension = file->IsDir ? std::string::npos : original.find_last_of('.');
        if (extension == std::string::npos || extension < fileStart)
            extension = original.size();

        const int start = IncludePath ? 0 : (int)fileStart;
        const char* input = original.c_str();
        const int available = capacity - pathLen - 1; // Reserve space for the terminator.
        const int nameLength = ChangeCase(FileCase, newName + start, available - start,
                                          input + start, input + start, (int)extension - start);
        if (nameLength < 0)
            return -1;
        const int extStart = start + nameLength;
        const int extLength = ChangeCase(ExtCase, newName + extStart, available - extStart,
                                         input + extension, input + extension, l - (int)extension);
        if (extLength < 0)
            return -1;
        l = extStart + extLength;
        newName[l] = 0;
    }

    return l;
}

int CRenamer::BMSearchForward(const char* string, int length, int offset)
{
    CALL_STACK_MESSAGE_NONE
    while (offset < length)
    {
        int ret = BMSearch->SearchForward(string, length, offset);
        if (ret == -1)
            return -1;

        if (WholeWords)
        {
            // check for a word break
            int prev = ret > 0 && IsAlnum(string[ret - 1]) > 0;
            int start = IsAlnum(string[ret]) > 0;
            int end = IsAlnum(string[ret + BMSearch->GetLength() - 1]) > 0;
            int next = ret + BMSearch->GetLength() < length &&
                       IsAlnum(string[ret + BMSearch->GetLength()]) > 0;
            if (prev != start && end != next)
                return ret;
            offset++;
        }
        else
            return ret;
    }
    return -1;
}

BOOL SafeCopy(char* dest, int max, int& pos, const char* source, int count)
{
    CALL_STACK_MESSAGE_NONE
    if (count + pos > max)
        return FALSE;
    memcpy(dest + pos, source, count);
    pos += count;
    return TRUE;
}

BOOL SafeCopy(char* dest, int max, int& pos, const char* source, int count,
              CChangeCase changeCase)
{
    CALL_STACK_MESSAGE_NONE
    const int written = ChangeCase(changeCase, dest + pos, max - pos, source, source, count);
    if (written < 0)
        return FALSE;
    pos += written;
    return TRUE;
}

int CRenamer::BMSubst(const char* source, int len, char* dest, int max)
{
    CALL_STACK_MESSAGE_NONE
    int start;
    int pos = 0;
    int offset = 0;

    while ((start = BMSearchForward(source, len, offset)) >= 0)
    {
        // copy the part before the found pattern
        if (!SafeCopy(dest, max, pos, source + offset, start - offset))
            return -1;

        // replace the found pattern with the requested substitution
        if (!SafeCopy(dest, max, pos, ReplaceWith, ReplaceWithLen))
            return -1;

        // move the offset forward
        offset = start + BMSearch->GetLength();
        if (!Global || offset >= len)
            break;
    }

    // copy the part (including the terminating NULL) after the last found string
    if (!SafeCopy(dest, max, pos, source + offset, len - offset + 1))
        return -1;

    return pos - 1; // do not count the terminating NULL
}

BOOL CRenamer::ValidetaReplacePattern()
{
    CALL_STACK_MESSAGE_NONE
    ErrorType = retReplacePattern;
    const char* replace = ReplaceWith;
    BOOL bs = FALSE;
    char paren;
    const char* numberStart;
    const char* numberEnd;
    while (*replace)
    {
        // treat '\\' as a regular character
        // if ((bs = *replace == '\\') || *replace == '$')
        if (*replace == '$')
        {
            replace++;
            paren = 0;
            if (!bs && (*replace == '(' || *replace == '{'))
            {
                paren = *replace == '(' ? ')' : '}';
                replace++;
            }
            if (IsDigit(*replace))
            {
                numberStart = replace;
                int i = 0;
                do
                {
                    i = i * 10 + *replace - '0';
                } while (IsDigit(*++replace));
                numberEnd = replace;
                CChangeCase changeCase = ccDontChange;
                if (paren)
                {
                    if (*replace == ':')
                    {
                        replace++;
                        if (SG->StrNICmp(replace, "lower", sizeof("lower") - 1) == 0)
                            replace += sizeof("lower") - 1;
                        else if (SG->StrNICmp(replace, "upper", sizeof("upper") - 1) == 0)
                            replace += sizeof("upper") - 1;
                        else if (SG->StrNICmp(replace, "mixed", sizeof("mixed") - 1) == 0)
                            replace += sizeof("mixed") - 1;
                        else if (SG->StrNICmp(replace, "stripdia", sizeof("stripdia") - 1) == 0)
                            replace += sizeof("stripdia") - 1;
                        else if (*replace != paren)
                        {
                            // expecting a closing bracket or a size definition
                            Error = IDS_REP_EXPCLOSEPAR1;
                            ErrorPos1 = ErrorPos2 = (int)(replace - ReplaceWith);
                            return FALSE;
                        }
                        if (*replace != paren)
                        {
                            // expecting a closing bracket
                            Error = IDS_REP_EXPCLOSEPAR2;
                            ErrorPos1 = ErrorPos2 = (int)(replace - ReplaceWith);
                            return FALSE;
                        }
                    }
                    else
                    {
                        if (*replace != paren)
                        {
                            // expecting a closing bracket or a colon and size definition
                            Error = IDS_REP_EXPCLOSEPAR3;
                            ErrorPos1 = ErrorPos2 = (int)(replace - ReplaceWith);
                            return FALSE;
                        }
                    }
                    replace++;
                }
                if (i >= RegExp->SubExpCount)
                {
                    // reference to an undefined subpattern
                    Error = IDS_REP_BADREF;
                    ErrorPos1 = (int)(numberStart - ReplaceWith);
                    ErrorPos2 = (int)(numberEnd - ReplaceWith);
                    return FALSE;
                }
            }
            else
            {
                if (paren)
                {
                    Error = IDS_EXP_EXPECTSUBNUM1;
                    ErrorPos1 = ErrorPos2 = (int)(replace - ReplaceWith);
                    return FALSE;
                }
                if (!bs && *replace != '$')
                {
                    Error = IDS_EXP_EXPECTSUBNUM2;
                    ErrorPos1 = ErrorPos2 = (int)(replace - ReplaceWith);
                    return FALSE;
                }
                if (*replace == 0)
                {
                    Error = IDS_EXP_EXPECTSUBNUM2;
                    ErrorPos1 = ErrorPos2 = (int)(replace - ReplaceWith);
                    return FALSE;
                }
                replace++;
            }
        }
        else
            replace++;
    }
    return TRUE;
}

BOOL CRenamer::SafeSubst(char* dest, int max, int& pos)
{
    CALL_STACK_MESSAGE_NONE
    // the ReplaceWith string must be validated; this is optimized code
    // without syntax checking
    const char* replace = ReplaceWith;
    BOOL paren;
    while (*replace)
    {
        if (pos == max)
            return FALSE;
        // treat '\\' as a regular character
        // if (*replace == '\\' || *replace == '$')
        if (*replace == '$')
        {
            paren = FALSE;
            if (*++replace == '(' || *replace == '{')
            {
                paren = TRUE;
                replace++;
            }
            if (IsDigit(*replace))
            {
                int i = 0;
                do
                {
                    i = i * 10 + *replace - '0';
                } while (IsDigit(*++replace));
                CChangeCase changeCase = ccDontChange;
                if (paren)
                {
                    if (*replace++ == ':') // skip the closing bracket or ':'
                    {
                        switch (*replace)
                        {
                        case 'l':
                            changeCase = ccLower;
                            replace += sizeof("lower") - 1 + 1;
                            break;
                        case 'u':
                            changeCase = ccUpper;
                            replace += sizeof("upper") - 1 + 1;
                            break;
                        case 'm':
                            changeCase = ccMixed;
                            replace += sizeof("mixed") - 1 + 1;
                            break;
                        case 's':
                            changeCase = ccStripDia;
                            replace += sizeof("stripdia") - 1 + 1;
                            break;
                        default: // '}' nebo ')'
                            replace++;
                            break;
                        }
                    }
                }
                if (i < RegExp->SubExpCount && RegExp->Startp[i] != NULL &&
                    !SafeCopy(dest, max, pos, RegExp->Startp[i],
                              (int)(RegExp->Endp[i] - RegExp->Startp[i]), changeCase))
                    return FALSE;
            }
            else
                dest[pos++] = *replace++;
        }
        else
            dest[pos++] = *replace++;
    }
    return TRUE;
}

int CRenamer::RESubst(const char* source, int len, char* dest, int max)
{
    CALL_STACK_MESSAGE_NONE
    int pos = 0;
    int offset = 0;
    int skipChar = 0;

    while (RegExp->RegExec((char*)source, len, offset + skipChar))
    {
        // copy the part before the found pattern
        if (!SafeCopy(dest, max, pos, source + offset,
                      (int)(RegExp->Startp[0] - source - offset)))
            return -1;

        // replace the found pattern with the requested substitution
        if (!SafeSubst(dest, max, pos))
            return -1;

        // move the offset forward
        offset = (int)(RegExp->Endp[0] - source);
        skipChar = RegExp->Endp[0] - RegExp->Startp[0] == 0 ? 1 : 0;
        if (!Global)
            break;
    }

    // copy the part (including the terminating NULL) after the last found string
    if (!SafeCopy(dest, max, pos, source + offset, len - offset + 1))
        return -1;

    return pos - 1; // do not count the terminating NULL
}

// ****************************************************************************

static std::wstring DecodeCaseText(const char* text, int length)
{
    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    int count = MultiByteToWideChar(codePage, flags, text, length, NULL, 0);
    if (count == 0 && GetACP() != CP_UTF8)
    {
        codePage = CP_ACP;
        flags = 0;
        count = MultiByteToWideChar(codePage, flags, text, length, NULL, 0);
    }
    if (count == 0)
        return {};

    std::wstring wide(count, L'\0');
    if (MultiByteToWideChar(codePage, flags, text, length, wide.data(), count) != count)
        return {};
    return wide;
}

static bool AppendMappedCase(std::wstring& result, const wchar_t* text, int length, DWORD flags)
{
    flags |= LCMAP_LINGUISTIC_CASING;
    const int count = LCMapStringEx(LOCALE_NAME_INVARIANT, flags, text, length, NULL, 0, NULL, NULL, 0);
    if (count == 0)
        return false;

    const size_t offset = result.size();
    result.resize(offset + count);
    return LCMapStringEx(LOCALE_NAME_INVARIANT, flags, text, length, result.data() + offset, count, NULL, NULL, 0) == count;
}

static bool IsCaseWordCharacter(const wchar_t* text, int length)
{
    if (length < 1 || length > 2)
        return false;
    WORD types[2] = {};
    if (GetStringTypeW(CT_CTYPE1, text, length, types) &&
        ((types[0] | types[length - 1]) & (C1_ALPHA | C1_DIGIT)) != 0)
        return true;

    // GetStringTypeW classifies surrogate units separately. Detect cased
    // supplementary letters by comparing the mapping of the whole pair.
    if (length == 2 && IS_SURROGATE_PAIR(text[0], text[1]))
    {
        wchar_t upper[8];
        wchar_t lower[8];
        const int hi = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_UPPERCASE | LCMAP_LINGUISTIC_CASING,
                                     text, length, upper, ARRAYSIZE(upper), NULL, NULL, 0);
        const int lo = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE | LCMAP_LINGUISTIC_CASING,
                                     text, length, lower, ARRAYSIZE(lower), NULL, NULL, 0);
        return hi > 0 && lo > 0 && (hi != lo || wmemcmp(upper, lower, hi) != 0);
    }
    return false;
}

static bool AppendMixedCase(std::wstring& result, const std::wstring& wide, bool inWord)
{
    for (size_t i = 0; i < wide.size();)
    {
        const wchar_t* ch = wide.data() + i;
        const int length = IS_HIGH_SURROGATE(*ch) && i + 1 < wide.size() && IS_LOW_SURROGATE(ch[1]) ? 2 : 1;
        if (IsCaseWordCharacter(ch, length))
        {
            if (!AppendMappedCase(result, ch, length, inWord ? LCMAP_LOWERCASE : LCMAP_UPPERCASE))
                return false;
            inWord = true;
        }
        else
        {
            result.append(ch, length);
            WORD types[2] = {};
            // A decomposed accent does not start a new word.
            if (!GetStringTypeW(CT_CTYPE3, ch, length, types) || !(types[0] & C3_NONSPACING))
                inWord = false;
        }
        i += length;
    }
    return true;
}

int ChangeCase(CChangeCase change, char* dest, int capacity, const char* source,
               const char* start, int length)
{
    CALL_STACK_MESSAGE_NONE
    if (length < 0 || capacity < 0)
        return -1;
    if (length == 0)
        return 0;
    if (change == ccDontChange)
    {
        if (length > capacity)
            return -1;
        memcpy(dest, start, length);
        return length;
    }

    const std::wstring wide = DecodeCaseText(start, length);
    if (wide.empty())
        return -1;

    std::wstring mapped;
    if (change == ccMixed)
    {
        bool inWord = false;
        if (start > source)
        {
            const char* previous = start - 1;
            while (previous > source && ((unsigned char)*previous & 0xC0) == 0x80)
                --previous;
            const std::wstring context = DecodeCaseText(previous, (int)(start - previous));
            if (!context.empty())
                inWord = IsCaseWordCharacter(context.data(), (int)context.size());
        }
        if (!AppendMixedCase(mapped, wide, inWord))
            return -1;
    }
    else if (change == ccStripDia)
    {
        const int lengthW = (int)wide.size();
        const int count = FoldStringW(MAP_COMPOSITE, wide.data(), lengthW, NULL, 0);
        if (count == 0)
            return -1;
        mapped.resize(count);
        if (FoldStringW(MAP_COMPOSITE, wide.data(), lengthW, mapped.data(), count) != count)
            return -1;
        size_t pos = 0;
        for (const wchar_t ch : mapped)
        {
            if (ch < 0x300 || ch > 0x36F)
                mapped[pos++] = ch;
        }
        mapped.resize(pos);
    }
    else if (!AppendMappedCase(mapped, wide.data(), (int)wide.size(),
                              change == ccLower ? LCMAP_LOWERCASE : LCMAP_UPPERCASE))
        return -1;

    const std::string encoded = RenamerPaths::ToUtf8(mapped.c_str());
    const int written = (int)encoded.size();
    if ((encoded.empty() && !mapped.empty()) || written > capacity)
        return -1;
    memcpy(dest, encoded.data(), written);
    return written;
}
