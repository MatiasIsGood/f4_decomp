// src/f4staging/f4blk_141d90000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141d949a0
namespace f4m_141d949a0 {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
class BSScrapArrayAllocator
{
public:
    void* data;         // 0x00
    uint32_t count;     // 0x08
    uint32_t unk0C;     // 0x0C
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
};

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t FUN_141d949a0(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_141d949a0

// @f4 0x141d94a40
namespace f4m_141d94a40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

void FUN_141b114b0(Object*, unsigned char);

void FUN_141d94a40(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m8 != 0)
    {
        if (apArg2 != 0)
        {
            FUN_141b114b0(apArg1, apArg2);
        }
        apArg1->m18 = 0;
    }
}
}   // namespace f4m_141d94a40

// @f4 0x141d94a70
namespace f4m_141d94a70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

void FUN_141b114b0(Object*, unsigned char);

void FUN_141d94a70(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m8 != 0)
    {
        if (apArg2 != 0)
        {
            FUN_141b114b0(apArg1, apArg2);
        }
        apArg1->m18 = 0;
    }
}
}   // namespace f4m_141d94a70

// @f4 0x141d94b50
namespace f4m_141d94b50 {
// src: PC_PDB_2019 0x141d94b50

namespace {
class MaterialData {
public:
    unsigned int a;
    unsigned int b;
};
}

typedef struct {} BSTScatterTableDefaultKVStorage;

template <class T> struct BSTScatterTableDefaultHashPolicy {};

template <class Entry> struct BSTScatterTableScrapAllocator {};

template <class Key, class Hash, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Hash hash;
    unsigned short pad;
    BSTScatterTableEntry* next;
};

template <class Key, class Val, class Storage, class Policy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Val, Storage> EntryType;
};

template <class Traits, unsigned int N>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    unsigned int pad0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;

    Entry const* GetAt(Entry const* apTable, unsigned int aHashValue, MaterialData const& aKey) const;
};

typedef BSTScatterTableTraits<MaterialData, unsigned short, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<MaterialData>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, BSTScatterTableDefaultKVStorage> >, 8> Traits8;
typedef BSTScatterTableKernel<Traits8, 8> Kernel8;

Kernel8::Entry const* Kernel8::GetAt(Entry const* apTable, unsigned int aHashValue, MaterialData const& aKey) const
{
    Entry const* result = 0;
    if (apTable) {
        unsigned int idx = aHashValue & (uiSize - 1);
        Entry const* entry = apTable + idx;
        if (entry && entry->next) {
            do {
                if (entry->key.a == aKey.a && entry->key.b == aKey.b) { result = entry; break; }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result;
}
}   // namespace f4m_141d94b50

// @f4 0x141d94bc0
namespace f4m_141d94bc0 {
// BSTScatterTableBase<BSTScatterTableTraits<`anonymous namespace'::MaterialData,unsigned short,...> >::GetAtImpl
// src: PC_PDB_2019 0x141d94bc0
namespace BSCRC32 { void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiStart); }

struct MaterialData_141d94bc0
{
    unsigned int uiA;
    unsigned int uiB;
    bool operator==(const MaterialData_141d94bc0& rhs) const { return uiA == rhs.uiA && uiB == rhs.uiB; }
};

struct Entry_141d94bc0
{
    MaterialData_141d94bc0 key;
    unsigned short value;
    Entry_141d94bc0* pNext;
};

struct ScatterTable_141d94bc0
{
    unsigned int uiPad00;
    unsigned int uiCapacity;    // +0x04
    unsigned int uiFree;
    unsigned int uiGood;
    Entry_141d94bc0* pSentinel; // +0x10
    void* pAllocator;
    Entry_141d94bc0* pEntries;  // +0x20

    unsigned int CalculateHash(const MaterialData_141d94bc0& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *(const unsigned __int64*)&aKey, 0);
        return uiHash;
    }
    __forceinline Entry_141d94bc0* FindEntry(const MaterialData_141d94bc0& aKey) const
    {
        unsigned int uiHash = CalculateHash(aKey);
        Entry_141d94bc0* pFound = 0;
        if (pEntries)
        {
            Entry_141d94bc0* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                for (;;)
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry || pEntry == pSentinel)
                        break;
                }
            }
        }
        return pFound;
    }
    bool FUN_141d94bc0(const MaterialData_141d94bc0& aKey, unsigned short& aValue) const;
};

bool ScatterTable_141d94bc0::FUN_141d94bc0(const MaterialData_141d94bc0& aKey, unsigned short& aValue) const
{
    Entry_141d94bc0* pEntry = FindEntry(aKey);
    bool bFound = pEntry != 0;
    if (bFound)
        aValue = pEntry->value;
    return bFound;
}
}   // namespace f4m_141d94bc0

// @f4 0x141d94c70
namespace f4m_141d94c70 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

namespace
{
    // src: PC_PDB_2019 (MaterialData: the two ids a combined material is keyed by; names assumed)
    struct MaterialData
    {
        unsigned int uiMaterialID;   // 0x0
        unsigned int uiTextureID;    // 0x4

        bool operator==(const MaterialData& arOther) const { return uiMaterialID == arOther.uiMaterialID && uiTextureID == arOther.uiTextureID; }
    };

    // src: PC_PDB_2019 (BSTScatterTable<MaterialData, unsigned short>: the capacity at 0x4, the free count at 0x8, the
    // end marker at 0x10, the entries at 0x20)
    class MaterialIndexMap
    {
    public:
        struct Entry
        {
            MaterialData kKey;        // 0x00
            unsigned short usValue;   // 0x08
            Entry* pNext;             // 0x10
        };

        struct NoOpPreviousValueFunctor
        {
        };

        static unsigned int CalculateHash(const MaterialData& arKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
            return uiHash;
        }

        const Entry* Find(const MaterialData& arKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                    do
                    {
                        if (pEntry->kKey == arKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
            }
            return pFound;
        }

        bool GetAt(const MaterialData& arKey, unsigned short& arusValue) const
        {
            const Entry* pEntry = Find(arKey, CalculateHash(arKey));
            const bool bFound = pEntry != 0;
            if (bFound)
                arusValue = pEntry->usValue;
            return bFound;
        }

        unsigned int GetSize() const { return uiCapacity - uiFree; }

        bool FUN_141d91270(Entry* apEntries, unsigned int auiHash, const MaterialData& arKey, const unsigned short& arusValue,
                           NoOpPreviousValueFunctor& arFunctor);   // SetAt
        void FUN_141d95110();                                      // Rehash

        bool Insert(const MaterialData& arKey, const unsigned short& arusValue)
        {
            const unsigned int uiHash = CalculateHash(arKey);
            NoOpPreviousValueFunctor kNoOp;
            bool bInserted;
            while (!(bInserted = FUN_141d91270(pEntries, uiHash, arKey, arusValue, kNoOp)))
                FUN_141d95110();
            return bInserted;
        }

        unsigned int uiPad00;
        unsigned int uiCapacity;   // 0x04
        unsigned int uiFree;       // 0x08
        unsigned int uiLastFree;   // 0x0c
        Entry* pEndMarker;         // 0x10
        void* pAllocator;          // 0x18
        Entry* pEntries;           // 0x20
    };

    // src: PC_PDB_2019 (CombinedData: the material indices at 0x48)
    class CombinedData
    {
    public:
        unsigned short GetMaterialIndex(const MaterialData& arMaterial);

        char cData00[0x48];
        MaterialIndexMap kMaterialIndices;   // 0x48
    };
}

// The index of a material in the combined data, adding it at the end when it is new.
// src: PC_PDB_2019 0x141d94c70
unsigned short CombinedData::GetMaterialIndex(const MaterialData& arMaterial)
{
    unsigned short usIndex;
    if (!kMaterialIndices.GetAt(arMaterial, usIndex))
    {
        usIndex = static_cast<unsigned short>(kMaterialIndices.GetSize());
        const unsigned short usValue = usIndex;
        kMaterialIndices.Insert(arMaterial, usValue);
    }
    return usIndex;
}
}   // namespace f4m_141d94c70

// @f4 0x141d94da0
namespace f4m_141d94da0 {
// src: PC_PDB_2019 0x141d94da0
// BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short,
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>,
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short,
// BSTScatterTableDefaultKVStorage> >, 8> >::GetNewEntry
//
// Take the next free slot of a Havok material scatter table: walk the slot
// array backwards from the last slot taken and return the first slot whose
// link is empty, or null when the table reports no free slot.

// Key of the material table: an 8-byte material identifier.
struct MaterialData_141d94da0
{
    unsigned __int64 unk00;    // 0x00
};

// One slot: its key and mapped value first, then the link that keeps the
// bucket chain; a zero link marks a slot that was never used or was freed.
struct BSTScatterTableEntry_141d94da0
{
    MaterialData_141d94da0            key;     // 0x00
    unsigned short                    value;   // 0x08
    BSTScatterTableEntry_141d94da0*   next;    // 0x10  null while the slot is free
};

struct MaterialScatterTableKernel
{
    unsigned int                       unk00;          // 0x00
    unsigned int                       uiSize;         // 0x04  slot count, a power of two
    unsigned int                       uiFree;         // 0x08  free slot count
    unsigned int                       uiLastFree;     // 0x0c  last slot taken
    BSTScatterTableEntry_141d94da0*    pTerminator;    // 0x10

    BSTScatterTableEntry_141d94da0* GetNewEntry(BSTScatterTableEntry_141d94da0* apTable);
};

BSTScatterTableEntry_141d94da0* MaterialScatterTableKernel::GetNewEntry(BSTScatterTableEntry_141d94da0* apTable)
{
    BSTScatterTableEntry_141d94da0* pEntry = 0;
    if (uiFree)
    {
        unsigned int uiMask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & uiMask;
            if (apTable[uiLastFree].next == 0)
                pEntry = &apTable[uiLastFree];
        }
        while (pEntry == 0);
        --uiFree;
    }
    return pEntry;
}
}   // namespace f4m_141d94da0

// @f4 0x141d94e20
namespace f4m_141d94e20 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_141d94e20(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141d94e20

// @f4 0x141d94e90
namespace f4m_141d94e90 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c49db8[];
void FUN_141b10d50(void*, void*, int, int);

void FUN_141d94e90(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    FUN_141b10d50(&apArg1->m18, &tmp, apArg2, 8);
}
}   // namespace f4m_141d94e90

// @f4 0x141d94ed0
namespace f4m_141d94ed0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c49db8[];
void FUN_141b10d50(void*, void*, int, int);

void FUN_141d94ed0(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    FUN_141b10d50(&apArg1->m18, &tmp, apArg2, 0x10);
}
}   // namespace f4m_141d94ed0

// @f4 0x141d94f10
namespace f4m_141d94f10 {
// The array of AVLevel records that the Havok utilities build up, and the
// scrap-heap allocator it uses.

class ScrapHeap;

// Allocator backed by the calling thread's scrap heap.
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;    // 0x00
    void* pData;         // 0x08
    unsigned int Count;  // 0x10
};

namespace
{
// One AVLevel record: the four values of one level.
struct AVLevel
{
    float Min;
    float Max;
    float Step;
    float Scale;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

// The array base's reserve entry; not part of the shared header yet.
bool FUN_141b10d50(BSTArrayBase* pBase, const BSTArrayBase::IAllocatorFunctor& functor,
                   unsigned int maxCount, unsigned int itemSize);

// src: PC_PDB_2019 0x141d94f10
bool BSTArray<AVLevel, BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize,
                                                            unsigned int aiInitialSize)
{
    size = 0;

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    bool bResult = FUN_141b10d50(this, kFunctor,
                                 aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize,
                                 sizeof(AVLevel));
    if (bResult && aiInitialSize)
        size = aiInitialSize;
    return bResult;
}
}   // namespace f4m_141d94f10

// @f4 0x141d94f90
namespace f4m_141d94f90 {
struct Element_141d94f90
{
    void* first;
    void* second;
};

class BSScrapArrayAllocator
{
public:
    void* heap;
    Element_141d94f90* data;
    uint32_t capacity;
};

class ScrapArray_141d94f90 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;
    bool Insert(uint32_t aiIndex, const Element_141d94f90& aValue);
};

bool FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool ScrapArray_141d94f90::Insert(uint32_t aiIndex, const Element_141d94f90& aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool inserted = FUN_141b10e10(&base, functor, data, capacity, aiIndex, sizeof(Element_141d94f90));
    if (inserted)
        new (data + aiIndex) Element_141d94f90(aValue);
    return inserted;
}
}   // namespace f4m_141d94f90
