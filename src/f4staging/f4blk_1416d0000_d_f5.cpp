// src/f4staging/f4blk_1416d0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416dd640
namespace f4m_1416dd640 {
// src: PC_PDB_2019 (hkUtf8::Utf8FromWide: a temporary UTF-8 copy of a wide string)
namespace hkUtf8
{
    class Utf8FromWide
    {
    public:
        Utf8FromWide(const wchar_t* s);
        operator const char*() const { return m_utf8.begin(); }
        const char* cString() const { return m_utf8.begin(); }

    private:
        hkArray<char, hkContainerTempAllocator> m_utf8;
    };
}

// src: PC_PDB_2019 (hkFileSystem, hkFileSystem::Entry, hkFileSystem::TimeStamp; only what is used here)
class hkFileSystem
{
public:
    struct TimeStamp
    {
        TimeStamp(hkUint64 nsSinceEpoch = 0) : m_time(nsSinceEpoch) {}

        hkUint64 m_time;
    };

    class Entry
    {
    public:
        enum FlagValues
        {
            F_ISFILE = 1,
            F_ISDIR = 2,
        };
        typedef hkFlags<FlagValues, hkUint32> Flags;

        void setAll(hkFileSystem* fs, const char* fullPath, Flags flags, TimeStamp mt, hkInt64 sz);
    };
};

// Combines the two halves of a 64-bit value (a file-static helper, unnamed in the symbols).
static hkUint64 FUN_1416dd5f0(DWORD high, DWORD low)
{
    return (hkUint64(high) << 32) + low;
}

// A file time (100 ns since 1601) as nanoseconds since 1970 (a file-static helper, unnamed in the symbols).
static hkUint64 FUN_1416dd610(DWORD high, DWORD low)
{
    return ((hkUint64(high) << 32) + 0xfe624e212ac18000ULL + low) * 100;
}

// s_entryFromFindData: fills a file system entry from a Win32 find result under a directory. It is file-static in the
// game, so it carries no decorated name and keeps its placeholder name here.
// src: PC_PDB_2019 0x1416dd640
void FUN_1416dd640(hkFileSystem::Entry& e, hkFileSystem* fs, const char* top, const WIN32_FIND_DATAW& f)
{
    e.setAll(fs, hkStringBuf(top).pathAppend(hkUtf8::Utf8FromWide(f.cFileName)),
        (f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? hkFileSystem::Entry::F_ISDIR : hkFileSystem::Entry::F_ISFILE,
        FUN_1416dd610(f.ftLastWriteTime.dwHighDateTime, f.ftLastWriteTime.dwLowDateTime),
        FUN_1416dd5f0(f.nFileSizeHigh, f.nFileSizeLow));
}
}   // namespace f4m_1416dd640
