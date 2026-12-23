// src/f4staging/f4blk_142410000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14241c330
namespace f4m_14241c330 {
extern "C" void __chkstk();
extern "C" void FUN_142936cc0();
extern "C" void FUN_1429377c0(void* cookie);

extern void* DAT_1438cc190;

struct Scaleform_File;
struct Scaleform_FileVTable;

struct Scaleform_File
{
    Scaleform_FileVTable* vtable;
};

struct Scaleform_FileVTable
{
    void* pad00[9];
    int (*Write)(Scaleform_File* file, const void* buffer, int count);
    int (*Read)(Scaleform_File* file, void* buffer, int count);
};

namespace Scaleform
{
class File;

class FILEFile
{
 public:
    virtual int CopyFromStream(File* pstream, int byteSize);
};
}

// src: PC_PDB_2019 0x14241c330
int Scaleform::FILEFile::CopyFromStream(Scaleform::File* pstream, int byteSize)
{
    char buff[0x4000];
    int copied = 0;

    if (byteSize != 0) {
        Scaleform_File* source = (Scaleform_File*)pstream;
        Scaleform_File* dest = (Scaleform_File*)this;

        while (true) {
            int chunk = byteSize;
            if (chunk > 0x4000)
                chunk = 0x4000;

            int readCount = source->vtable->Read(source, buff, chunk);
            int writeCount = 0;
            if (readCount > 0)
                writeCount = dest->vtable->Write(dest, buff, readCount);

            copied += writeCount;
            byteSize -= writeCount;

            if (writeCount < chunk || byteSize == 0)
                break;
        }
    }

    return copied;
}
}   // namespace f4m_14241c330

// @f4 0x14241c540
namespace f4m_14241c540 {
// src: PC_PDB_2019 0x14241c540
//
// SysFile::GetFileStat turns the UTF-8 path into wide characters, asks the CRT for the file
// status, and copies the access time, the modification time and the size into the record.
// The wide buffer comes from the global memory heap and is released before the result is
// examined.

// File status record of the C runtime the game is linked with.
struct _stat64
{
    unsigned int st_dev;      // 0x00
    unsigned short st_ino;    // 0x04
    unsigned short st_mode;   // 0x06
    short st_nlink;           // 0x08
    short st_uid;             // 0x0a
    short st_gid;             // 0x0c
    unsigned int st_rdev;     // 0x10
    __int64 st_size;          // 0x18
    __int64 st_atime;         // 0x20
    __int64 st_mtime;         // 0x28
    __int64 st_ctime;         // 0x30
};

extern "C" int __cdecl _wstat64(const wchar_t* path, struct _stat64* stat);

namespace Scaleform
{

class String
{
public:
    struct DataDesc
    {
        int RefCount;         // 0x00
        unsigned int Length;  // 0x04
        unsigned int Flags;   // 0x08
    };

    const char* ToCStr() const
    {
        return (const char*)((unsigned __int64)pData & ~(unsigned __int64)3) + sizeof(DataDesc);
    }

    DataDesc* pData;  // 0x00: low two bits carry the heap type
};

struct FileStat
{
    __int64 ModifyTime;  // 0x00
    __int64 AccessTime;  // 0x08
    __int64 FileSize;    // 0x10
};

namespace UTF8Util
{
    __int64 GetLength(const char* pstr, __int64 len);
    unsigned __int64 DecodeString(wchar_t* pdest, const char* psrc, __int64 len);
}

class GMemoryHeap
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

extern "C" GMemoryHeap* DAT_146577eb0;

class SysFile
{
public:
    static bool GetFileStat(FileStat* pfileStat, const String& path);
};

bool SysFile::GetFileStat(FileStat* pfileStat, const String& path)
{
    struct _stat64 fileStat;

    __int64 len = UTF8Util::GetLength(path.ToCStr(), -1);
    unsigned __int64 size = (unsigned __int64)(len + 1) * sizeof(wchar_t);
    wchar_t* pwpath = (wchar_t*)DAT_146577eb0->Alloc(size, 0);
    UTF8Util::DecodeString(pwpath, path.ToCStr(), -1);

    int result = _wstat64(pwpath, &fileStat);
    DAT_146577eb0->Free(pwpath);

    if (result != 0)
        return false;

    pfileStat->AccessTime = fileStat.st_atime;
    pfileStat->ModifyTime = fileStat.st_mtime;
    pfileStat->FileSize = fileStat.st_size;

    return true;
}

}  // namespace Scaleform
}   // namespace f4m_14241c540
