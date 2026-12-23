// src/f4staging/f4blk_141b50000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141b5b380
namespace f4m_141b5b380 {
void* FUN_141b5b130(void* object, void* key);

// src: reasoned; true when FUN_141b5b130 finds something. Name unknown.
bool FUN_141b5b380(void* object, void* key)
{
    return FUN_141b5b130(object, key) != 0;
}
}   // namespace f4m_141b5b380

// @f4 0x141b5b3a0
namespace f4m_141b5b3a0 {
enum ARCHIVE_TYPE_INDEX
{
    ARCHIVE_TYPE_INDEX_0 = 0
};

class BSHash
{
public:
    uint64_t hash;
};

class BSFileEntry : public BSHash
{
public:
    unsigned int iSize;
    unsigned int iOffset;

    bool IsGeneral() const
    {
        return (iOffset & 0x80000000) != 0;
    }
};

class ArchiveFile;
class Archive;

class NiRefObjectBase
{
public:
    virtual ~NiRefObjectBase();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&uiRefCount);
        if (count0 == 0)
            DeleteThis();
    }
};

class Archive
{
public:
    uint64_t pad00[0x36];
    NiRefObjectBase refObject;
};

extern "C" Archive* DAT_145c05310[2][9];
extern "C" ArchiveFile* FUN_141b5dc40(Archive* apArchive, BSFileEntry* apFileEntry, uint64_t auiBufferSize, char const* apFileName);

class ArchiveManager
{
public:
    static ArchiveFile* GetFileByFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, unsigned int aiBufferSize, char const* apFileName);
};

// src: PC_PDB_2019 0x141b5b3a0
ArchiveFile* ArchiveManager::GetFileByFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, unsigned int aiBufferSize, char const* apFileName)
{
    ArchiveFile* pFile = 0;
    Archive* pArchive = DAT_145c05310[apFileEntry->IsGeneral()][aeArchiveTypeIndex];
    if (pArchive)
    {
        pArchive->refObject.IncRefCount();
        pFile = FUN_141b5dc40(pArchive, apFileEntry, aiBufferSize, apFileName);
        pArchive->refObject.DecRefCount();
    }
    return pFile;
}
}   // namespace f4m_141b5b3a0

// @f4 0x141b5b420
namespace f4m_141b5b420 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefCounted_141b5b420
{
public:
    virtual void v0();
    virtual void Destroy();

    volatile long refCount;     // 0x08
};

struct Slot_141b5b420
{
    char pad00[0x1b0];
    RefCounted_141b5b420 counter;   // 0x1b0
};

extern Slot_141b5b420* DAT_145c05310[];     // two tables of 9 slots; the second is the fallback

void* FUN_141b5dda0(Slot_141b5b420* slot) throw();

void* FUN_141b5b420(int index)
{
    int64_t i = index;
    Slot_141b5b420** table = DAT_145c05310;
    Slot_141b5b420** entry = &table[i];
    if (*entry == 0)
        entry = &table[9 + i];
    Slot_141b5b420* slot = *entry;
    void* result = 0;
    if (slot)
    {
        _InterlockedIncrement(&slot->counter.refCount);
        result = FUN_141b5dda0(slot);
        RefCounted_141b5b420* counter = &slot->counter;
        if (AtomicDecrement(&counter->refCount) == 0)
            counter->Destroy();
    }
    return result;
}
}   // namespace f4m_141b5b420

// @f4 0x141b5b4a0
namespace f4m_141b5b4a0 {
extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t n, const char* src);

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class ArchiveRefCount
{
public:
    virtual ~ArchiveRefCount();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (AtomicDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

struct CriticalSectionBuf {
    uint64_t f0, f1, f2, f3, f4;
};

class BSFileEntry;

class Archive
{
public:
    char* GetFileNameForFileEntry(BSFileEntry* apFileEntry);

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8;
    ArchiveRefCount refCount;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208;
    CriticalSectionBuf criticalSection;
};

enum ARCHIVE_TYPE_INDEX { ARCHIVE_TYPE_INDEX_0 = 0 };

class ArchiveManager
{
public:
    static bool GetFileNameForFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, char* apFileName);
};
class BSFileEntry { public: uint64_t hash; uint32_t iSize; uint32_t iOffset; };
extern Archive* DAT_145c05310[2][9];
// src: PC_PDB_2019 0x141b5b4a0
bool ArchiveManager::GetFileNameForFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, char* apFileName) {
    bool result = false;
    bool bFlag = (apFileEntry->iOffset & 0x80000000) != 0;
    Archive* pArchive = DAT_145c05310[bFlag][aeArchiveTypeIndex];
    if (pArchive)
    {
        _InterlockedIncrement(&pArchive->refCount.m_uiRefCount);
        EnterCriticalSection(&pArchive->criticalSection);
        const char* pName = pArchive->GetFileNameForFileEntry(apFileEntry);
        if (pName)
        {
            strcpy_s(apFileName, 260, pName);
            result = true;
        }
        LeaveCriticalSection(&pArchive->criticalSection);
        pArchive->refCount.DecRefCount();
    }
    return result;
}
}   // namespace f4m_141b5b4a0
