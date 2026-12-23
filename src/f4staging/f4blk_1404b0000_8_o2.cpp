// src/f4staging/f4blk_1404b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <windows.h>
#include "MemoryManager.h"

// @f4 0x1404b8000
namespace f4m_1404b8000 {
// Does nothing (an empty override or callback).
void FUN_1404b8000()
{
}
}   // namespace f4m_1404b8000

// @f4 0x1404b8010
namespace f4m_1404b8010 {
// Does nothing (an empty override or callback).
void FUN_1404b8010()
{
}
}   // namespace f4m_1404b8010

// @f4 0x1404b8020
namespace f4m_1404b8020 {
// Does nothing (an empty override or callback).
void FUN_1404b8020()
{
}
}   // namespace f4m_1404b8020

// @f4 0x1404b8030
namespace f4m_1404b8030 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void FUN_1404b8030(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_1404b8030

// @f4 0x1404b8040
namespace f4m_1404b8040 {
// Base music track.  src: RTTI
class BGSMusicTrack {
public:
    virtual ~BGSMusicTrack();

    uint32_t state; // 0x08
    void* owner; // 0x10
};

// An array of music track pointers.  src: RTTI
struct BGSMusicTrackArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A palette music track.  src: RTTI
class BGSMusicPaletteTrack : public BGSMusicTrack {
public:
    float GetDuration();

    BGSMusicTrackArray tracks0; // 0x18
    BGSMusicTrackArray tracks1; // 0x30
    BGSMusicTrackArray tracks2; // 0x48
    uint32_t trackIndex0; // 0x60
    uint32_t trackIndex1; // 0x64
    uint32_t trackIndex2; // 0x68
    float duration; // 0x6c
};

// Total playing time of the track, in seconds.  src: reasoned name
float BGSMusicPaletteTrack::GetDuration()
{
    return duration;
}
}   // namespace f4m_1404b8040

// @f4 0x1404b8050
namespace f4m_1404b8050 {
int64_t FUN_1404b8050(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_1404b8050

// @f4 0x1404b8060
namespace f4m_1404b8060 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1404b8060 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_1404b8060(Owner_1404b8060* p) { return p->value; }
}   // namespace f4m_1404b8060

// @f4 0x1404b8070
namespace f4m_1404b8070 {
// BSTScatterTableEntry<uint, IBSTCreator<BSIMusicTrack>*>: one slot of the hash table.
struct UintIBSTCreatorBSIMusicTrackEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSIMusicTrackEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BSIMusicTrack>*: the counts of a hash table.
struct UintIBSTCreatorBSIMusicTrackEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSIMusicTrackEntry* FUN_1404b8070(UintIBSTCreatorBSIMusicTrackEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBSIMusicTrackEntry* UintIBSTCreatorBSIMusicTrackEntryKernel::FUN_1404b8070(UintIBSTCreatorBSIMusicTrackEntry* entries)
{
    UintIBSTCreatorBSIMusicTrackEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1404b8070

// @f4 0x1404b80e0
namespace f4m_1404b80e0 {
extern int DAT_1459d9a60;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1404b80e0()
{
    if (DAT_1459d9a60 == 0)
    {
        FUN_141b10470(&DAT_1459d9a60, "BGSMusicPaletteTrack", 0, 0);
    }
    return DAT_1459d9a60;
}
}   // namespace f4m_1404b80e0

// @f4 0x1404b8170
namespace f4m_1404b8170 {
// Reasoned: whether the kind (virtual 0x40) is 4.
class FUN_1404b8170_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool FUN_1404b8170();
};

bool FUN_1404b8170_Object::FUN_1404b8170()
{
    return GetKind() == 4;
}
}   // namespace f4m_1404b8170

// @f4 0x1404b8190
namespace f4m_1404b8190 {
// Reasoned: whether the kind (virtual 0x40) is 3.
class FUN_1404b8190_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool FUN_1404b8190();
};

bool FUN_1404b8190_Object::FUN_1404b8190()
{
    return GetKind() == 3;
}
}   // namespace f4m_1404b8190

// @f4 0x1404b81b0
namespace f4m_1404b81b0 {
// Reasoned: whether the kind (virtual 0x40) is 2.
class FUN_1404b81b0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool FUN_1404b81b0();
};

bool FUN_1404b81b0_Object::FUN_1404b81b0()
{
    return GetKind() == 2;
}
}   // namespace f4m_1404b81b0

// @f4 0x1404b81d0
namespace f4m_1404b81d0 {
// Reasoned: whether the kind (virtual 0x40) is 1.
class FUN_1404b81d0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool FUN_1404b81d0();
};

bool FUN_1404b81d0_Object::FUN_1404b81d0()
{
    return GetKind() == 1;
}
}   // namespace f4m_1404b81d0

// @f4 0x1404b81f0
namespace f4m_1404b81f0 {
struct BSIMusicTrack;  // BSIMusicTrack

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSIMusicTrackPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSIMusicTrack*));
}
}   // namespace f4m_1404b81f0

// @f4 0x1404b8220
namespace f4m_1404b8220 {
// Does nothing (an empty override or callback).
void FUN_1404b8220()
{
}
}   // namespace f4m_1404b8220

// @f4 0x1404b8230
namespace f4m_1404b8230 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void FUN_1404b8230(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace f4m_1404b8230

// @f4 0x1404b8240
namespace f4m_1404b8240 {
// src: PC_PDB_2019 0x1404b8240
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    void Play();

protected:
    // src: reasoned from the virtual slot used by Play
    virtual void UnknownVirtual01();
    virtual void PlayImpl();

    enum MUSIC_STATUS : int;
    MUSIC_STATUS eTrackStatus;
};

// src: PC_PDB_2019 0x1404b8240
void BSIMusicTrack::Play()
{
    PlayImpl();
}
}   // namespace f4m_1404b8240

// @f4 0x1404b8250
namespace f4m_1404b8250 {
// src: PC_PDB_2019 0x1404b8250
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSIMusicTrack>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSIMusicTrack;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436ef5cc;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436ef5cc), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIMusicTrack>, 8, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1459d9a70;
extern uint32_t DAT_1459d9b68;
extern FactoryInstance DAT_1459d9a80;
void FUN_142b6bc50();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1459d9a70;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1459d9a70, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1459d9a70;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1459d9b68 & 1))
    {
        DAT_1459d9b68 |= 1;
        new (&DAT_1459d9a80) FactoryInstance;
        atexit(FUN_142b6bc50);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1459d9a70 = 2;
    }
    return DAT_1459d9a80;
}
}   // namespace f4m_1404b8250

// @f4 0x1404b8380
namespace f4m_1404b8380 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_1404b8380(Arg* first, Arg* second);
};

void FUN_1404b87a0(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_1404b8380(Arg* first, Arg* second)
{
    FUN_1404b87a0(&member, first, &second);
    return true;
}
}   // namespace f4m_1404b8380

// @f4 0x1404b83a0
namespace f4m_1404b83a0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_1404b8650(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1404b83a0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                FUN_1404b8650(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1404b83a0

// @f4 0x1404b8450
namespace f4m_1404b8450 {
void FUN_1404b8450(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1404b8450

// @f4 0x1404b84b0
namespace f4m_1404b84b0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1404b84b0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1404b84b0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1404b84b0

// @f4 0x1404b8550
namespace f4m_1404b8550 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1404b8550(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1404b8550(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1404b8550

// @f4 0x1404b85e0
namespace f4m_1404b85e0 {
struct BSIMusicTrack;  // BSIMusicTrack

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1404b85e0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSIMusicTrackPtrArray::FUN_1404b85e0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSIMusicTrack*));
    size -= count;
}
}   // namespace f4m_1404b85e0

// @f4 0x1404b8650
namespace f4m_1404b8650 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1404b8070(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1404b8650(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1404b8070(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1404b8650

// @f4 0x1404b87a0
namespace f4m_1404b87a0 {
// Retry helper: builds a key from a value, then asks the owner object to
// accept the key, advancing it once per attempt until it is accepted.

struct Unk1402cd100 {
    uint8_t pad[0xd8];
    void* field_d8;
};

extern void FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t arg);
extern bool FUN_1404b7460(Unk1402cd100* self, void* field, uint32_t key, uint32_t* value, void* extra,
                          void* result);
extern void FUN_1404b83a0(Unk1402cd100* self);

void FUN_1404b87a0(Unk1402cd100* self, uint32_t* value, void* extra)
{
    uint32_t key;
    uint8_t result;

    FUN_141b107a0(&key, *value, 0);
    uint32_t id = key;
    if (!FUN_1404b7460(self, self->field_d8, id, value, extra, &result)) {
        do {
            FUN_1404b83a0(self);
        } while (!FUN_1404b7460(self, self->field_d8, id, value, extra, &result));
    }
}
}   // namespace f4m_1404b87a0

// @f4 0x1404b88d0
namespace f4m_1404b88d0 {
extern int DAT_1459d9b70;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1404b88d0()
{
    if (DAT_1459d9b70 == 0)
    {
        FUN_141b10470(&DAT_1459d9b70, "BGSMusicSilenceTrack", 0, 0);
    }
    return DAT_1459d9b70;
}
}   // namespace f4m_1404b88d0

// @f4 0x1404b8910
namespace f4m_1404b8910 {
// Loads a silence music track from its plugin record: each subrecord the base track knows is handed to it, and the
// FLTV subrecord gives the duration.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile
{
public:
    uint32_t FUN_1401316e0();            // TESFile::GetTESChunk (src: CommonLibF4 TESFile.h, id 641361)
    bool FUN_140131730();                // moves to the next subrecord
    void FUN_1401317f0(void* data, uint32_t size);
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack
{
public:
    bool FUN_1404ba2a0(uint32_t type);
    void FUN_1404ba2b0(TESFile* file);

    unsigned char unknown000[0x18];
};

// src: RTTI (BGSMusicSilenceTrack); the field as the record format names it (xEdit: FLTV, Duration).
class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    void FUN_1404b8910(TESFile* file);

    float duration;
};

void BGSMusicSilenceTrack::FUN_1404b8910(TESFile* file)
{
    uint32_t type = file->FUN_1401316e0();
    while (type)
    {
        if (FUN_1404ba2a0(type))
            FUN_1404ba2b0(file);
        else if (type == 0x56544C46)     // 'FLTV'
            file->FUN_1401317f0(&duration, sizeof(duration));
        if (!file->FUN_140131730())
            break;
        type = file->FUN_1401316e0();
    }
}
}   // namespace f4m_1404b8910

// @f4 0x1404b89a0
namespace f4m_1404b89a0 {
extern unsigned long long (*DAT_142c17510)();


class BGSMusicSilenceTrack
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual int GetState();

    void FUN_1404b89a0();

    int state;          // 0x08
    char pad0c[0x18 - 0x0c];
    float duration;     // 0x18
    char pad1c[4];
    unsigned long long startTime;   // 0x20
};

void BGSMusicSilenceTrack::FUN_1404b89a0()
{
    uint64_t limit = (uint64_t)(int64_t)(duration * 1000.0f);
    if (GetState() == 1)
    {
        if (DAT_142c17510() - startTime > (uint32_t)limit)
            state = 4;
    }
}
}   // namespace f4m_1404b89a0

// @f4 0x1404b8a00
namespace f4m_1404b8a00 {
// Plays the silent track: resumed from a pause, its play time moves on by the paused time; otherwise it starts now. Its status becomes playing (1).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BSIMusicTrack); slots 00-08 and trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool immediate, float fadeTime);
    virtual float GetDurationImpl() const;
    virtual uint32_t GetType() const;
    virtual bool TestCanPlay() const;
    virtual int32_t GetMusicStatus() const;   // MUSIC_STATUS

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSilenceTrack); the tick count fields are named in our own words
class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    void FUN_1404b8a00();   // BGSMusicSilenceTrack's DoPlay (src: CommonLibF4 FormComponents.h, slot 02)

    unsigned char unknown010[0x10];
    ULONGLONG playTickCount;    // 020
    ULONGLONG pauseTickCount;   // 028
};

void BGSMusicSilenceTrack::FUN_1404b8a00()
{
    ULONGLONG now = GetTickCount64();
    if (GetMusicStatus() == 2)
    {
        playTickCount += now - pauseTickCount;
        trackStatus = 1;
        return;
    }
    playTickCount = now;
    trackStatus = 1;
}
}   // namespace f4m_1404b8a00

// @f4 0x1404b8a60
namespace f4m_1404b8a60 {
// Pauses the silent track: remembers the tick count at the pause and sets the status to paused (2).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BSIMusicTrack); trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSilenceTrack); the tick count field is named in our own words
class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    void FUN_1404b8a60();   // BGSMusicSilenceTrack's DoPause (src: CommonLibF4 FormComponents.h, slot 03)

    unsigned char unknown010[0x18];
    ULONGLONG pauseTickCount;   // 028
};

void BGSMusicSilenceTrack::FUN_1404b8a60()
{
    pauseTickCount = GetTickCount64();
    trackStatus = 2;
}
}   // namespace f4m_1404b8a60

// @f4 0x1404b8a90
namespace f4m_1404b8a90 {
struct Object_1404b8a90
{
    void FUN_1404b8a90();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 4.
void Object_1404b8a90::FUN_1404b8a90()
{
    value = 4;
}
}   // namespace f4m_1404b8a90

// @f4 0x1404b8aa0
namespace f4m_1404b8aa0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const DAT_142c90df8;
// vtable of AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const DAT_142c90e18;

void* FUN_1404b8250();
void FUN_1404b87a0(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the BSIMusicTrack
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSMusicSilenceTrack(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c90df8;
    const void* self = creator;
    FUN_1404b87a0(static_cast<char*>(FUN_1404b8250()) + 8, key, &self);
    *creator = &DAT_142c90e18;
    return creator;
}
}   // namespace f4m_1404b8aa0

// @f4 0x1404b8af0
namespace f4m_1404b8af0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const DAT_142c90df8;

void* FUN_1404b8250();
void FUN_1404b87a0(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// (constructor): registers the creator under its key with the BSIMusicTrack factory manager.
const void** AutoRegisterFactory_BGSMusicSilenceTrack(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c90df8;
    const void* self = creator;
    FUN_1404b87a0(static_cast<char*>(FUN_1404b8250()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1404b8af0

// @f4 0x1404b8b50
namespace f4m_1404b8b50 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned __int64 u28;
};
extern void* DAT_142c90d68[];
void FUN_1404ba1d0(Object* apThis);

Object* FUN_1404b8b50(Object* apThis)
{
	FUN_1404ba1d0(apThis);
	apThis->pVtable = DAT_142c90d68;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_1404b8b50

// @f4 0x1404b8bc0
namespace f4m_1404b8bc0 {
class BSIMusicTrack;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterCreator_BGSMusicSilenceTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1404b8bc0

// @f4 0x1404b8c10
namespace f4m_1404b8c10 {
class BSIMusicTrack;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterFactory_BSTDerivedCreator_BGSMusicSilenceTrack_BSIMusicTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* object, uint32_t flags)
{
    object->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b8c10

// @f4 0x1404b8c60
namespace f4m_1404b8c60 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

class BSIMusicTrack;

// src: RTTI
template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator() {}
    virtual T* Create() const = 0;
};

// Deleting destructor of the music-track creator: destroys it and frees it when asked to.
IBSTCreator<BSIMusicTrack>* FUN_1404b8c60(IBSTCreator<BSIMusicTrack>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1)
        FUN_141b0f2e0(GetMemoryManager(), creator, false);
    return creator;
}
}   // namespace f4m_1404b8c60

// @f4 0x1404b8cb0
namespace f4m_1404b8cb0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404ba1f0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404b8cb0(void* object, uint32_t flags)
{
    FUN_1404ba1f0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b8cb0

// @f4 0x1404b8d10
namespace f4m_1404b8d10 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSIMusicTrack;

class BSIMusicTrack_FUN_1404ba1d0
{
public:
    BSIMusicTrack_FUN_1404ba1d0() throw();
    virtual void Dummy0();

    char pad08[0x18 - 8];
};

class BGSMusicSilenceTrack : public BSIMusicTrack_FUN_1404ba1d0
{
public:
    BGSMusicSilenceTrack() throw() : field18(0), field20(0), field28(0) {}

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    virtual void Dummy0();

    uint32_t field18;
    void* field20;
    void* field28;
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* FUN_1404b8d10();
};

template <>
BSIMusicTrack* BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>::FUN_1404b8d10()
{
    return (BSIMusicTrack*)new BGSMusicSilenceTrack();
}
}   // namespace f4m_1404b8d10

// @f4 0x1404b8d80
#pragma push_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")
namespace f4m_1404b8d80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIMusicTrack_DESTRUCTOR_DECLARED
#define BSIMusicTrack_DESTRUCTOR_DECLARED
class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();
};
#endif

void FUN_1404b8d80(void*, BSIMusicTrack* product)
{
    delete product;
}
}   // namespace f4m_1404b8d80
#pragma pop_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")

// @f4 0x1404b8da0
namespace f4m_1404b8da0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    float unk18;
};

float FUN_1404b8da0(C* self)
{
    return self->unk18;
}
}   // namespace f4m_1404b8da0

// @f4 0x1404b8db0
namespace f4m_1404b8db0 {
extern int DAT_1459d9b70;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1404b8db0()
{
    if (DAT_1459d9b70 == 0)
    {
        FUN_141b10470(&DAT_1459d9b70, "BGSMusicSilenceTrack", 0, 0);
    }
    return DAT_1459d9b70;
}
}   // namespace f4m_1404b8db0

// @f4 0x1404b8df0
namespace f4m_1404b8df0 {
extern int DAT_1459d9b80;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1404b8df0()
{
    if (DAT_1459d9b80 == 0)
    {
        FUN_141b10470(&DAT_1459d9b80, "BGSMusicSingleTrack", 0, 0);
    }
    return DAT_1459d9b80;
}
}   // namespace f4m_1404b8df0

// @f4 0x1404b8ef0
namespace f4m_1404b8ef0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class FloatArray_1404b8ef0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~FloatArray_1404b8ef0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BGSMusicTrack
{
public:
    virtual ~BGSMusicTrack();
    char pad08[0x18 - 8];
};

class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    struct LoopData
    {
        static void operator delete(void* p) throw()
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
        }
        char data[16];
    };

    virtual ~BGSMusicSingleTrack();

    char pad18[0x30 - 0x18];
    FloatArray_1404b8ef0 CuePointsA;    // 0x30
    char pad48[0x58 - 0x48];
    LoopData* pLoopData;                // 0x58
    char pad60[0x70 - 0x60];
};

// src: PC_PDB_2019 0x1404b8ef0
BGSMusicSingleTrack::~BGSMusicSingleTrack()
{
    delete pLoopData;
}
}   // namespace f4m_1404b8ef0

// @f4 0x1404b8f80
namespace f4m_1404b8f80 {
enum ChunkID
{
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_LNAM = 0x4D414E4C,
};

class TESFile
{
public:
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    bool FUN_1401317f0(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_chunkSize;   // 2b8
};

class ScrapHeap
{
public:
    void* FUN_141b13f70(size_t size, uint32_t alignment);         // Allocate
    void FUN_141b14580(void* memory);                             // Deallocate
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    ScrapHeap* GetThreadScrapHeap();
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSResource
{
    // src: symbol map (BSResource::ID)
    struct ID
    {
        ID(const char* path);
        ID& operator=(const ID& other)
        {
            m_dir = other.m_dir;
            const uint64_t fileAndExt = ((uint64_t)other.m_ext << 32) | other.m_file;
            m_file = (uint32_t)fileAndExt;
            m_ext = (uint32_t)(fileAndExt >> 32);
            return *this;
        }

        uint32_t m_file;    // 00
        uint32_t m_ext;     // 04
        uint32_t m_dir;     // 08
    };
}

const char* FUN_141b7cd40(char* buffer, uint32_t size, const char* name, const char* folder);  // builds folder\name

// A resource path built into a fixed buffer.
struct ResourcePath
{
    ResourcePath(const char* name, const char* folder) : m_path(FUN_141b7cd40(m_buffer, sizeof(m_buffer), name, folder)) {}

    char m_buffer[0x104];
    const char* m_path;
};

// src: symbol map (FloatArray::SetSize)
class FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count);

    float* data_() const { return static_cast<float*>(data); }
    float& operator[](uint32_t index) { return data_()[index]; }
};

struct CuePointLess
{
    bool operator()(float a, float b) const { return a < b; }
};

uint32_t FUN_1404b98f0(FloatArray& array, const CuePointLess& less, uint32_t first, uint32_t last);  // partitions, returns the pivot
void FUN_1404b9a00(FloatArray& array, const CuePointLess& less, uint32_t first, uint32_t last);      // sorts a range

// src: reasoned name (sorts the cue points in place)
inline void SortCuePoints(FloatArray& array)
{
    const uint32_t cueCount = array.size;
    CuePointLess less = {};
    if (cueCount > 1) {
        const uint32_t last = cueCount - 1;
        if (0 < last) {
            const uint32_t pivot = FUN_1404b98f0(array, less, 0, last);
            if (pivot > 0)
                FUN_1404b9a00(array, less, 0, pivot - 1);
            if (pivot < array.size - 1)
                FUN_1404b9a00(array, less, pivot + 1, last);
        }
    }
}

struct LoopData
{
    float m_begin;          // 00
    float m_end;            // 04
    uint32_t m_count;       // 08
};

class BGSMusicTrack
{
public:
    virtual ~BGSMusicTrack();

    bool FUN_1404ba2a0(ChunkID chunk);                            // whether the chunk is a condition chunk
    void FUN_1404ba2b0(TESFile* file);                            // loads the conditions

    // src: reasoned name (loads a condition chunk if this is one)
    bool LoadCondition(ChunkID chunk, TESFile* file)
    {
        if (FUN_1404ba2a0(chunk)) {
            FUN_1404ba2b0(file);
            return true;
        }
        return false;
    }

    uint8_t pad08[0x18 - 0x08];
};

// src: RTTI (BGSMusicSingleTrack)
class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    void Load(TESFile* file);

    BSResource::ID m_trackID;       // 18 ANAM
    BSResource::ID m_finaleID;      // 24 BNAM
    FloatArray m_cuePoints;         // 30 FNAM
    uint8_t pad48[0x58 - 0x48];
    LoopData* m_loopData;           // 58 LNAM
};

// src: reasoned name (vtable slot 12 of BGSMusicSingleTrack: reads the track's chunks)
void BGSMusicSingleTrack::Load(TESFile* file)
{
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        if (!LoadCondition(chunk, file)) {
            switch (chunk) {
            case CHUNK_ANAM: {
                char name[0x104];
                if (file->FUN_1401317f0(name, sizeof(name))) {
                    m_trackID = BSResource::ID(ResourcePath(name, "music\\").m_path);
                }
                break;
            }
            case CHUNK_BNAM: {
                char name[0x104];
                if (file->FUN_1401317f0(name, sizeof(name))) {
                    m_finaleID = BSResource::ID(ResourcePath(name, "music\\").m_path);
                }
                break;
            }
            case CHUNK_FNAM: {
                const uint32_t size = file->m_chunkSize;
                const uint32_t count = size >> 2;
                m_cuePoints.SetSize(count);
                float* cuePoints = (float*)GetMemoryManager().GetThreadScrapHeap()->FUN_141b13f70(size, 8);
                file->FUN_1401317f0(cuePoints, size);
                for (uint32_t i = 0; i < count; ++i)
                    m_cuePoints.data_()[i] = cuePoints[i];
                GetMemoryManager().GetThreadScrapHeap()->FUN_141b14580(cuePoints);
                SortCuePoints(m_cuePoints);
                break;
            }
            case CHUNK_LNAM: {
                LoopData* loopData;
                void* memory = GetMemoryManager().Allocate(sizeof(LoopData), 0, false);
                if (memory) {
                    loopData = static_cast<LoopData*>(memory);
                    loopData->m_begin = 0;
                    loopData->m_end = 0;
                    loopData->m_count = 0;
                } else {
                    loopData = 0;
                }
                m_loopData = loopData;
                file->FUN_1401317f0(loopData, sizeof(LoopData));
                break;
            }
            }
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
}
}   // namespace f4m_1404b8f80
