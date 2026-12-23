// src/f4staging/f4blk_1416d0000_d_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dd2c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416dd2c0 {
// src: hkWin32FileSystem::stat, rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1416dd2c0); statement shape per Havok 2014.1 SDK hkWin32FileSystem.h (class) -- the .cpp is not in the SDK folder
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkFileSystem : public hkReferencedObject
{
public:
    struct Entry;
    struct TimeStamp
    {
        unsigned __int64 m_time;   // 0x0
    };
    struct Entry
    {
        enum FlagValues { F_ISDIR = 2, F_ISFILE = 1 };
        void setAll(hkFileSystem* fs, const char* fullPath, hkFlags<FlagValues, unsigned int> flags, TimeStamp mt, __int64 sz);   // callee 0x1416de4f0
        hkFileSystem* m_fs;           // 0x0
        hkStringPtr m_path;           // 0x8
        TimeStamp m_mtime;            // 0x10
        __int64 m_size;               // 0x18
        hkFlags<FlagValues, unsigned int> m_flags;   // 0x20
    };
};

class hkWin32FileSystem : public hkFileSystem
{
public:
};

namespace hkUtf8
{
    class WideFromUtf8
    {
    public:
        WideFromUtf8(const char* s);   // callee 0x141896670
        const wchar_t* cString() const { return m_wide.begin(); }
        hkArray<wchar_t, hkContainerTempAllocator> m_wide;   // 0x0
    };
}

struct FindDataW
{
    unsigned long dwFileAttributes;
    unsigned long ftCreationLow, ftCreationHigh;
    unsigned long ftLastAccessLow, ftLastAccessHigh;
    unsigned long ftLastWriteLow, ftLastWriteHigh;
    unsigned long nFileSizeHigh;
    unsigned long nFileSizeLow;
    unsigned long dwReserved0;
    unsigned long dwReserved1;
    wchar_t cFileName[260];
    wchar_t cAlternateFileName[14];
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesW(const wchar_t* name);
extern "C" __declspec(dllimport) void* __stdcall FindFirstFileW(const wchar_t* name, FindDataW* data);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* h);
extern "C" __declspec(dllimport) int __cdecl isalpha(int c);

// Bound helpers (variadic only to keep them out of line, as in the game: their register use is known to the caller).
static void FUN_1416dd5d0(hkStringBuf& filename, ...)                                  // s_convertFileNameToNative (0x1416dd5d0)
{
    filename.replace('/', '\\');
}

static hkFileSystem::TimeStamp FUN_1416dd610(unsigned int hi, unsigned int lo, ...)    // s_convertWindowsFiletimeToUnixTime (0x1416dd610)
{
    hkFileSystem::TimeStamp ts;
    ts.m_time = (((unsigned __int64)hi << 32) + lo - 116444736000000000ULL) * 100;
    return ts;
}

static __int64 FUN_1416dd5f0(unsigned int hi, unsigned int lo, ...)                    // s_combineHiLoDwords (0x1416dd5f0)
{
    return ((__int64)hi << 32) + lo;
}
int FUN_1416dd2c0(hkWin32FileSystem* self, const char* path, hkFileSystem::Entry& entryOut)
{
    hkStringBuf sb = path; FUN_1416dd5d0(sb);
    FindDataW findData;
    while (sb.endsWith("\\"))
    {
        sb.chompEnd(1);
    }

    if (sb.getLength() == 2 && isalpha(sb[0]) && sb[1] == ':')
    {
        sb.append("\\");
        unsigned long attr = GetFileAttributesW(hkUtf8::WideFromUtf8(sb).cString());
        if (attr == 0xffffffff)
        {
            return 1;
        }
        hkFileSystem::TimeStamp zero; zero.m_time = 0;
        entryOut.setAll(self, sb, hkFileSystem::Entry::F_ISDIR, zero, 0);
        return 0;
    }

    void* h = FindFirstFileW(hkUtf8::WideFromUtf8(sb).cString(), &findData);
    if (h != (void*)-1)
    {
        entryOut.setAll(
            self,
            path,
            findData.dwFileAttributes & 0x10 ? hkFileSystem::Entry::F_ISDIR : hkFileSystem::Entry::F_ISFILE,
            FUN_1416dd610(findData.ftLastWriteHigh, findData.ftLastWriteLow),
            FUN_1416dd5f0(findData.nFileSizeHigh, findData.nFileSizeLow));
        FindClose(h);
        return 0;
    }
    return 1;
}


}   // namespace f4m_1416dd2c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
