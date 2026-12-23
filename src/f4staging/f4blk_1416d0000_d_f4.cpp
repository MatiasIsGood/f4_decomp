// src/f4staging/f4blk_1416d0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dd080
namespace f4m_1416dd080 {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void bufFree(void* ptr, int numBytes);     // 0x20
};

extern hkMemoryAllocator DAT_14382a4c8;

static inline hkMemoryAllocator& hkContainerHeapAllocatorGet() { return DAT_14382a4c8; }

class hkStreamWriter
{
public:
    virtual ~hkStreamWriter();
};

class hkWin32StreamWriter : public hkStreamWriter
{
public:
    static hkWin32StreamWriter* open(const char* name, int mode);
};

template <class T>
struct hkRefNew
{
    T* m_pntr;
};

class hkStringBuf
{
public:
    hkStringBuf(const char* s);
    ~hkStringBuf()
    {
        int capacity = m_capacityAndFlags;
        m_size = 0;
        if (capacity >= 0)
            hkContainerHeapAllocatorGet().bufFree(m_data, capacity & 0x3fffffff);
    }

    char* m_data;               // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    char m_storage[0x80];
};

void FUN_1416dd5d0(hkStringBuf* path);

class hkFileSystem
{
public:
    enum OpenFlags { OPEN_DEFAULT = 0, OPEN_BINARY = 1, OPEN_TEXT = 2 };

    virtual ~hkFileSystem();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual hkRefNew<hkStreamWriter> openWriter(const char* name, OpenFlags flags);

protected:
    hkStreamWriter* _handleFlags(hkStreamWriter* writer, OpenFlags flags);
};

class hkWin32FileSystem : public hkFileSystem
{
public:
    virtual hkRefNew<hkStreamWriter> openWriter(const char* name, OpenFlags flags);
};

// src: PC_PDB_2019 0x1416dd080
hkRefNew<hkStreamWriter> hkWin32FileSystem::openWriter(const char* name, OpenFlags flags)
{
    hkStringBuf sb(name);
    FUN_1416dd5d0(&sb);
    hkStreamWriter* writer = hkWin32StreamWriter::open(sb.m_data, (flags & 2) ? 2 : 4);
    hkRefNew<hkStreamWriter> result;
    result.m_pntr = _handleFlags(writer, flags);
    return result;
}
}   // namespace f4m_1416dd080

// @f4 0x1416ddbf0
#pragma push_macro("INVALID_HANDLE_VALUE")
namespace f4m_1416ddbf0 {
typedef unsigned long DWORD;
typedef void* HANDLE;
#define INVALID_HANDLE_VALUE ((HANDLE)(hkInt64)-1)

struct FILETIME {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};

struct WIN32_FIND_DATAW {
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD dwReserved0;
    DWORD dwReserved1;
    wchar_t cFileName[260];
    wchar_t cAlternateFileName[14];
};

extern "C" {
    __declspec(dllimport) HANDLE __stdcall FindFirstFileW(const wchar_t* lpFileName, WIN32_FIND_DATAW* lpFindFileData);
    __declspec(dllimport) int __stdcall FindNextFileW(HANDLE hFindFile, WIN32_FIND_DATAW* lpFindFileData);
    __declspec(dllimport) int __stdcall FindClose(HANDLE hFindFile);
}

extern "C" void FUN_1416dd5d0(hkStringBuf* s);
extern "C" void FUN_1416dd640(void* entryOut, void* fs, const char* dir, const WIN32_FIND_DATAW* fd);

namespace hkUtf8 {
    struct WideFromUtf8 {
        hkArray<wchar_t, hkContainerTempAllocator> m_buf;
        WideFromUtf8(const char* utf8);
        operator const wchar_t*() const { return m_buf.begin(); }
    };
    struct Utf8FromWide {
        hkArray<char, hkContainerTempAllocator> m_buf;
        Utf8FromWide(const wchar_t* wide);
        operator const char*() const { return m_buf.begin(); }
    };
}

class hkFileSystem {
public:
    struct Entry {};

    class Iterator : public hkReferencedObject {
    public:
        static bool nameAcceptable(const char* name, const char* wildcard);
    };
};

class hkWin32FileSystemIterator : public hkFileSystem::Iterator {
public:
    hkFileSystem* m_fs;     // +0x10
    hkStringPtr m_dir;      // +0x18
    hkStringPtr m_wildcard; // +0x20
    HANDLE m_handle;        // +0x28

    bool next(hkFileSystem::Entry& entryOut);
};

bool hkWin32FileSystemIterator::next(hkFileSystem::Entry& entryOut) {
    WIN32_FIND_DATAW fd;
    if (m_handle == 0) {
        hkStringBuf pattern(m_dir);
        pattern.pathAppend((m_wildcard.cString() ? hkStringPtr(m_wildcard) : hkStringPtr("*")).cString(), 0, 0);
        FUN_1416dd5d0(&pattern);
        m_handle = FindFirstFileW(hkUtf8::WideFromUtf8(pattern.cString()), &fd);
        if (m_handle == INVALID_HANDLE_VALUE) {
            return false;
        }
        if (hkFileSystem::Iterator::nameAcceptable(hkUtf8::Utf8FromWide(fd.cFileName), 0)) {
            FUN_1416dd640(&entryOut, m_fs, m_dir.cString(), &fd);
            return true;
        }
    }

    if (m_handle == INVALID_HANDLE_VALUE) {
        return false;
    }

    while (FindNextFileW(m_handle, &fd)) {
        if (hkFileSystem::Iterator::nameAcceptable(hkUtf8::Utf8FromWide(fd.cFileName), 0)) {
            FUN_1416dd640(&entryOut, m_fs, m_dir.cString(), &fd);
            return true;
        }
    }

    FindClose(m_handle);
    m_handle = INVALID_HANDLE_VALUE;
    return false;
}
}   // namespace f4m_1416ddbf0
#pragma pop_macro("INVALID_HANDLE_VALUE")
