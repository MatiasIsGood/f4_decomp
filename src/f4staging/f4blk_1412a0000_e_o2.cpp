// src/f4staging/f4blk_1412a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1412ae720
namespace f4m_1412ae720 {
struct FUN_1412ae720_Item
{
    uint8_t unk00[0x60];
    int32_t order; // 0x60
};

// Reasoned: three-way comparison by order (0x60).
int32_t FUN_1412ae720(const FUN_1412ae720_Item* a, const FUN_1412ae720_Item* b)
{
    if (a->order > b->order)
        return 1;
    return b->order > a->order ? -1 : 0;
}
}   // namespace f4m_1412ae720

// @f4 0x1412ae750
namespace f4m_1412ae750 {
extern "C" void FUN_142936bcc(void(*)());
extern uint32_t DAT_145adc380;
extern uint8_t DAT_145adc368[];
extern uint32_t DAT_145adc370;
extern uint8_t DAT_145adc378[];
extern uint8_t DAT_142c4a948[];
extern uint8_t DAT_142c496c8;
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
int FUN_141b10d80(void*, void*, int, int);
extern "C" void FUN_141b41d70(void* dest, const void* src);
void FUN_142bf5250();
extern "C" void* FUN_14204a830();
extern "C" void* FUN_14204ab90();
extern "C" void* FUN_14204b130();
extern "C" void* FUN_14204b7f0();
extern "C" void* FUN_14204b970();
extern "C" void* FUN_14204bc10();
extern "C" void* FUN_14204c3f0();
extern "C" void* FUN_14204c2d0();
extern "C" void* FUN_14204c570() throw();
extern "C" void* FUN_14204ca50();

void* FUN_1412ae750()
{
    uint32_t init = DAT_145adc380;
    void** vftable = (void**)&DAT_142c4a948;
    if ((init & 1) == 0) {
        DAT_145adc380 = init | 1;
        FUN_141b10fd0(&DAT_145adc368);
        FUN_141b10d00(&DAT_145adc378);
        void* functor[2];
        functor[0] = vftable;
        functor[1] = &DAT_145adc368;
        FUN_141b10d50(&DAT_145adc378, functor, 10, 8);
        FUN_142936bcc(FUN_142bf5250);
    }
    if (*(uint32_t*)&DAT_145adc378 == 0) {
        void* name;
        uint32_t index;
        void* functor[2];
        void* base;

        name = FUN_14204a830();
        functor[0] = vftable;
        functor[1] = &DAT_145adc368;
        index = FUN_141b10d80(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&DAT_145adc368 + (uint64_t)index * 8;
            if (base != nullptr) FUN_141b41d70(base, name);
        }

        name = FUN_14204ab90();
        functor[0] = vftable;
        functor[1] = &DAT_145adc368;
        index = FUN_141b10d80(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&DAT_145adc368 + (uint64_t)index * 8;
            if (base != nullptr) FUN_141b41d70(base, name);
        }

        name = FUN_14204b130();
        functor[0] = vftable;
        functor[1] = &DAT_145adc368;
        index = FUN_141b10d80(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&DAT_145adc368 + (uint64_t)index * 8;
            if (base != nullptr) FUN_141b41d70(base, name);
        }

        name = FUN_14204b7f0();
        functor[0] = vftable;
        functor[1] = &DAT_145adc368;
        index = FUN_141b10d80(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&DAT_145adc368 + (uint64_t)index * 8;
            if (base != nullptr) FUN_141b41d70(base, name);
        }

        name = FUN_14204b970();
        functor[0] = vftable;
        functor[1] = &DAT_145adc368;
        index = FUN_141b10d80(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&DAT_145adc368 + (uint64_t)index * 8;
            if (base != nullptr) FUN_141b41d70(base, name);
        }

        name = FUN_14204bc10();
        functor[0] = vftable;
        functor[1] = &DAT_145adc368;
        index = FUN_141b10d80(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&DAT_145adc368 + (uint64_t)index * 8;
            if (base != nullptr) FUN_141b41d70(base, name);
        }

        name = FUN_14204c3f0();
        functor[0] = vftable;
        functor[1] = &DAT_145adc368;
        index = FUN_141b10d80(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&DAT_145adc368 + (uint64_t)index * 8;
            if (base != nullptr) FUN_141b41d70(base, name);
        }

        name = FUN_14204c2d0();
        functor[0] = vftable;
        functor[1] = &DAT_145adc368;
        index = FUN_141b10d80(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&DAT_145adc368 + (uint64_t)index * 8;
            if (base != nullptr) FUN_141b41d70(base, name);
        }

        name = FUN_14204c570();
        functor[0] = vftable;
        functor[1] = &DAT_145adc368;
        index = FUN_141b10d80(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&DAT_145adc368 + (uint64_t)index * 8;
            if (base != nullptr) FUN_141b41d70(base, name);
        }

        name = FUN_14204ca50();
        functor[0] = vftable;
        functor[1] = &DAT_145adc368;
        index = FUN_141b10d80(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&DAT_145adc368 + (uint64_t)index * 8;
            if (base != nullptr) FUN_141b41d70(base, name);
        }
    }
    return &DAT_145adc368;
}
}   // namespace f4m_1412ae750

// @f4 0x1412aeb50
namespace f4m_1412aeb50 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412aeb50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412aeb50

// @f4 0x1412aebd0
namespace f4m_1412aebd0 {
struct Entry;
struct EntryTable;

struct Registry
{
    uint8_t registryState[0x200];
    EntryTable* GetTable()
    {
        return reinterpret_cast<EntryTable*>(this + 1);
    }
};

extern Registry* DAT_1438ccfd8;

void FUN_140006840(EntryTable* table, Entry* entry, uint32_t key);

bool FUN_1412aebd0(const uint32_t* key, Entry* const* entry)
{
    Entry* value = *entry;
    if (value)
        FUN_140006840(DAT_1438ccfd8->GetTable(), value, *key);
    return false;
}
}   // namespace f4m_1412aebd0

// @f4 0x1412aec60
namespace f4m_1412aec60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412aec60(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412aec60

// @f4 0x1412aecb0
namespace f4m_1412aecb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412aecb0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412aecb0

// @f4 0x1412aed30
namespace f4m_1412aed30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412aed30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412aed30

// @f4 0x1412aed50
namespace f4m_1412aed50 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412aed50(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412aed50

// @f4 0x1412aeea0
namespace f4m_1412aeea0 {
// FUN_1412aeea0: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void FUN_1412aeea0(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::FUN_1412aeea0(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1412aeea0

// @f4 0x1412aef60
namespace f4m_1412aef60 {
// addr: 0x140cf51f0
// src: Fallout 4 PC_PDB_2019 0x140cf51f0 (FindFirstGreaterEqualSorted, BGSSaveLoadFileEntry pointer array with a comparison function)

class BGSSaveLoadFileEntry;

struct BSTArray_140cf51f0 {
    BGSSaveLoadFileEntry** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    BGSSaveLoadFileEntry* const& operator[](uint32_t auiIndex) const { return data[auiIndex]; }
};

// Binary search of a sorted array with a three-way comparison (value against element): the index of an equal
// element, else the index where the value would be inserted.
unsigned int FUN_1412aef60(const BSTArray_140cf51f0& arArray, BGSSaveLoadFileEntry* const& arValue,
                           int (&arFunctor)(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*))
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0) {
                iLow = iMid + 1;
            } else if (iResult < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace f4m_1412aef60
