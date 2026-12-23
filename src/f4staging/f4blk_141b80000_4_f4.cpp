// src/f4staging/f4blk_141b80000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x141b84690
namespace f4m_141b84690 {
struct _FILETIME
{
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};
typedef _FILETIME FILETIME;

namespace BSResource {

enum ErrorCode : int
{
    EC_NONE = 0,
    EC_NOT_EXIST = 1,
    EC_INVALID_PATH = 2,
    EC_FILE_ERROR = 3,
    EC_INVALID_TYPE = 4,
    EC_MEMORY_ERROR = 5,
    EC_BUSY = 6,
    EC_INVALID_PARAM = 7,
    EC_UNSUPPORTED = 8
};

struct Info
{
    FILETIME ModifyTime;
    FILETIME CreateTime;
    unsigned __int64 uiFileSize;
};

struct Location
{
    virtual ~Location();
    bool bMounted;
};

struct LocationTraverser
{
    virtual ~LocationTraverser();
    virtual void ProcessName(const char* apPath, Location& arLocation);
};

struct TranslatedPath
{
    char Buffer[0x104];
    const char* pFileName;
    const char* pEnd;
};

struct LooseFileLocation : Location
{
    virtual ErrorCode FUN_141b84690(const char* apPath, Info& arResult, LocationTraverser* apTraverser);
    BSFixedString Prefix;
    unsigned int uiMinimumAsyncPacketSize;
    bool bAsyncSupported;
};

}

struct BSSystemFile
{
    enum ErrorCode : int
    {
        EC_NONE = 0,
        EC_INVALID_FILE = 1,
        EC_NOT_EXIST = 2,
        EC_ALREADY_EXISTS = 3,
        EC_INVALID_PATH = 4,
        EC_NO_PERMISSION = 5,
        EC_FAILED = 6
    };

    struct Info
    {
        FILETIME AccessTime;
        FILETIME ModifyTime;
        FILETIME CreateTime;
        unsigned __int64 uiFileSize;
    };

    enum AccessMode { AM_RDONLY, AM_RDWR, AM_WRONLY };
    enum OpenMode { OM_NONE, OM_APPEND, OM_CREAT, OM_TRUNC, OM_EXCL };
    BSSystemFile(const char* path, AccessMode accessMode, OpenMode openMode,
                 bool allowAsync, unsigned __int64 initialSizeHint, bool allowNoSystemCache);
    ~BSSystemFile();
    unsigned int uiFlags;
    void* hFile;
};

extern "C" BSSystemFile::ErrorCode FUN_141b47cf0(BSSystemFile* apFile, BSSystemFile::Info* apInfo);
extern "C" void FUN_141b87af0(const char* apPath, char* apBuffer, const char** appFileName,
                              const char** appEnd);

static inline unsigned int ToResourceError(int aeError)
{
    switch (aeError)
    {
    case BSSystemFile::EC_NONE:
        return BSResource::EC_NONE;
    case BSSystemFile::EC_INVALID_FILE:
        return BSResource::EC_FILE_ERROR;
    case BSSystemFile::EC_NOT_EXIST:
        return BSResource::EC_NOT_EXIST;
    case BSSystemFile::EC_INVALID_PATH:
        return BSResource::EC_INVALID_PATH;
    default:
        return BSResource::EC_FILE_ERROR;
    }
}

BSResource::ErrorCode BSResource::LooseFileLocation::FUN_141b84690(
    const char* apPath, BSResource::Info& arResult, BSResource::LocationTraverser* apTraverser)
{
    BSResource::ErrorCode resultCode;

    BSSystemFile::Info info;
    BSResource::TranslatedPath path;
    int status;

    resultCode = EC_NOT_EXIST;
    path.pFileName = apPath;
    path.pEnd = apPath;
    const char* prefix = Prefix.QString();
    strcpy_s(path.Buffer, sizeof(path.Buffer), prefix);
    FUN_141b87af0(apPath, path.Buffer + Prefix.QLength(), &path.pFileName, &path.pEnd);
    BSSystemFile file(path.Buffer, BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE, false, 0, false);

    if ((file.uiFlags & 0x3fffffffu) == 0)
    {
        status = FUN_141b47cf0(&file, &info);
        file.uiFlags = status | (file.uiFlags & 0x80000000u);
        resultCode = static_cast<BSResource::ErrorCode>(ToResourceError(status));
    }
    if (resultCode == EC_NONE)
    {
        arResult.ModifyTime = info.ModifyTime;
        arResult.CreateTime = info.CreateTime;
        arResult.uiFileSize = info.uiFileSize;
        if (apTraverser != nullptr)
            apTraverser->ProcessName(apPath, *this);
    }

    return resultCode;
}
}   // namespace f4m_141b84690
