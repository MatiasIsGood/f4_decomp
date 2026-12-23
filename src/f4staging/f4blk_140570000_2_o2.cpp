// src/f4staging/f4blk_140570000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140572040
namespace f4m_140572040 {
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
unsigned int FUN_140572040(const BSTArray_140cf51f0& arArray, BGSSaveLoadFileEntry* const& arValue,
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
}   // namespace f4m_140572040

// @f4 0x1405720e0
namespace f4m_1405720e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

class BGSSaveLoadFileEntry;
typedef int CompareSaveEntries(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

// src: PC_PDB_2019 0x1405720e0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted_1405720e0(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted_1405720e0<BGSSaveLoadFileEntry*, CompareSaveEntries, BSTArrayHeapAllocator, BGSSaveLoadFileEntry*>(const BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>& arArray,
    BGSSaveLoadFileEntry* const& arValue, CompareSaveEntries& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_1405720e0

// @f4 0x140572180
namespace f4m_140572180 {
// src: PC_PDB_2019 0x140572180

class BGSPerkEntry
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis(uint32_t auiFlags);
};

struct PerkEntryAllocator_140572180
{
    BGSPerkEntry** data;     // +0x00
    uint32_t capacity;       // +0x08
};

struct PerkEntryArray_140572180 : PerkEntryAllocator_140572180
{
    uint32_t size;           // +0x10

    BGSPerkEntry** begin()
    {
        BGSPerkEntry** first = 0;
        if (size)
            first = data;
        return first;
    }

    BGSPerkEntry** end()
    {
        BGSPerkEntry** last = 0;
        if (size)
            last = data + size;
        return last;
    }

    int FUN_140572180(void* arFunctor);
};

// Deletes every perk entry held by the array.
int PerkEntryArray_140572180::FUN_140572180(void* arFunctor)
{
    BGSPerkEntry** it = begin();
    BGSPerkEntry** last = end();
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->DeleteThis(1);
    }
    return 1;
}
}   // namespace f4m_140572180

// @f4 0x1405721e0
namespace f4m_1405721e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class Actor;

enum PERK_ENTRY_TYPE
{
    kPerkEntryQuest = 0,
    kPerkEntryAbility = 1,
    kPerkEntryEntryPoint = 2
};

// One effect of a perk rank: a quest stage, an ability or an entry point.
class BGSPerkEntry
{
public:
    virtual bool CheckConditionFilters(uint32_t auiArgCount, void** appArgs) = 0;
    virtual uint8_t GetFunction() = 0;
    virtual void* GetFunctionData() = 0;
    virtual ~BGSPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() = 0;
    // The next six slots are not called here; their names are provisional and only their positions matter.
    virtual void ReleaseReferences();
    virtual void InitItem();
    virtual void SaveEntry();
    virtual void LoadEntry();
    virtual void PostLoad();
    virtual void RemovePerkEntry(Actor* apOwner);
    virtual void ApplyPerkEntry(Actor* apOwner);

    uint8_t cRank;
    uint8_t cPriority;
};

namespace
{
    // Applies the entry points of one perk rank to an actor.
    struct ApplyPerkEntryPointsVisitor
    {
        BSContainer::ForEachResult operator()(BGSPerkEntry* apEntry)
        {
            if (apEntry && apEntry->cRank + 1 == cRank && apEntry->GetType() == kPerkEntryEntryPoint)
            {
                apEntry->ApplyPerkEntry(pOwner);
            }
            return BSContainer::kContinue;
        }

        Actor* pOwner;
        uint8_t cRank;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult FUN_1405721e0(Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1405721e0
// BSTArray<BGSPerkEntry*>::ForEach<ApplyPerkEntryPointsVisitor>: calls the functor for each element until it stops.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>::FUN_1405721e0<ApplyPerkEntryPointsVisitor>(
    ApplyPerkEntryPointsVisitor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSPerkEntry* const& rpEntry : *this)
    {
        eResult = arFunctor(rpEntry);
        if (eResult != BSContainer::kContinue)
        {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1405721e0

// @f4 0x140572270
namespace f4m_140572270 {
class Listener2 {
public:
    virtual void v00(void* a);
    virtual void v01(void* a);
    virtual void v02(void* a);
    virtual void v03(void* a);
    virtual void v04(void* a);
    virtual void v05(void* a);
    virtual void v06(void* a);
    virtual void v07(void* a);
    virtual void v08(void* a);
    virtual void v09(void* a);
    virtual void v10(void* a);
    virtual void v11(void* a);
    virtual void v12(void* a);
    virtual void v13(void* a);
};

struct Event {
    void* data;
    uint8_t kind;
    uint8_t other;
};

class ListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Listener2** begin() const { return empty() ? 0 : static_cast<Listener2**>(data); }
    Listener2** end() const { return empty() ? 0 : static_cast<Listener2**>(data) + size; }
};

class Dispatcher {
public:
    int Dispatch(Event* ev);

    ListenerArray listeners;
};

int Dispatcher::Dispatch(Event* ev)
{
    for (Listener2* l : listeners) {
        if (l) {
            uint32_t k = (uint32_t)*((uint8_t*)l + 8) + 1;
            if (k == ev->kind) {
                (*(void (**)(Listener2*, void*))(*(uint8_t**)l + 0x60))(l, ev->data);
            } else if (k == ev->other) {
                (*(void (**)(Listener2*, void*))(*(uint8_t**)l + 0x58))(l, ev->data);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140572270

// @f4 0x1405722f0
namespace f4m_1405722f0 {
class Item
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030(void* value);
};

class ItemList
{
public:
    uint32_t FUN_1405722f0(void* const& target);

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemList::FUN_1405722f0(void* const& target)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        Item* item = *begin;
        if (item)
            item->unknown030(target);
    }
    return 1;
}
}   // namespace f4m_1405722f0

// @f4 0x140572350
namespace f4m_140572350 {
struct Target {
    virtual ~Target();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C(void* value);
};

struct TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    Target** begin()
    {
        Target** first = 0;
        if (size)
            first = static_cast<Target**>(data);
        return first;
    }
    Target** end()
    {
        Target** last = 0;
        if (size)
            last = static_cast<Target**>(data) + size;
        return last;
    }
};

// Passes the value to every target in the array.
int FUN_140572350(TargetArray& targets, void* const& value)
{
    for (Target* target : targets) {
        if (target)
            target->Unk0C(value);
    }
    return 1;
}
}   // namespace f4m_140572350

// @f4 0x1405723b0
namespace f4m_1405723b0 {
class BGSPerk : public TESForm
{
public:
    bool IsDeletedFlagSet() const { return (static_cast<uint8_t>(iFormFlags >> 5) & 1) != 0; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    BGSPerk* pNextPerk;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }

        T* pCur;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

struct TESDataHandlerHeader
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* pObjectList;
};

struct PerkCycleCheckLambda
{
    const uint32_t* pMaxDepth;

    bool operator()(TESForm* apForm) const
    {
        BGSPerk* pPerk = static_cast<BGSPerk*>(apForm);
        if (pPerk && !pPerk->IsDeletedFlagSet())
        {
            BGSPerk* pCur = pPerk->pNextPerk;
            uint32_t uiDepth = 0;
            while (pCur && pCur != pPerk && uiDepth < *pMaxDepth)
            {
                pCur = pCur->pNextPerk;
                ++uiDepth;
            }
            if (uiDepth >= *pMaxDepth || (!pCur && uiDepth != 0))
            {
                pPerk->pNextPerk = 0;
            }
        }
        return true;
    }
};

class TESDataHandler
{
public:
    void ForEachFormOfType(ENUM_FORM_ID aeType, const PerkCycleCheckLambda& arFunc);

    TESDataHandlerHeader kHeader;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1405723b0
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const PerkCycleCheckLambda& arFunc)
{
    BSTArray<TESForm*>& rArray = pFormArrayA[static_cast<int32_t>(aeType)];
    BSTArray<TESForm*>::iterator it = rArray.begin();
    BSTArray<TESForm*>::iterator itEnd = rArray.end();
    for (; it != itEnd; ++it)
    {
        if (!arFunc(*it))
            break;
    }
}
}   // namespace f4m_1405723b0

// @f4 0x140572450
namespace f4m_140572450 {
// A temporary buffer of a given size, allocated and freed by the two routines.
struct ScratchBuffer {
    ScratchBuffer(uint32_t bytes) throw() : size(bytes) { FUN_141b47f50(); }
    ~ScratchBuffer() throw() { FUN_141b47fb0(); }

    void FUN_141b47f50() throw();
    void FUN_141b47fb0() throw();

    uint8_t* data;
    uint32_t size;
};

// A temporary buffer together with the position reading has reached in it.
struct ChunkReader : ScratchBuffer {
    ChunkReader(uint32_t bytes, const uint16_t& fileVersion) throw() : ScratchBuffer(bytes), cursor(data), version(fileVersion)
    {
    }

    // Copies the next bytes of the buffer into the value.
    template <class Type>
    void Read(Type& value) throw()
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (uint32_t i = 0; i < sizeof(Type); ++i) {
            bytes[i] = *cursor++;
        }
    }

    const uint8_t* cursor;
    uint16_t version;
};

// What the chunk holds: a form (stored as its id until it is resolved) and a 16-bit value.
struct ChunkData {
    void* form;
    uint16_t unk08;
};

struct File {
    bool FUN_1401317f0(void* buffer, uint32_t size) throw();
    bool FUN_140572450(ChunkData* data);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t chunkSize;
};

// Reads the current chunk into a temporary buffer and takes the form id and the 16-bit value from it. Returns whether
// the chunk could be read.
bool File::FUN_140572450(ChunkData* data)
{
    ChunkReader reader(chunkSize, version);
    bool read = FUN_1401317f0(reader.data, reader.size);
    if (read) {
        uint32_t formID = 0;
        reader.Read(formID);
        reader.Read(data->unk08);
        data->form = reinterpret_cast<void*>(static_cast<uintptr_t>(formID));
    }
    return read;
}
}   // namespace f4m_140572450

// @f4 0x140572530
namespace f4m_140572530 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140572530(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140572530

// @f4 0x140572590
namespace f4m_140572590 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140572590(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140572590

// @f4 0x1405725f0
namespace f4m_1405725f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1405725f0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405725f0

// @f4 0x140572650
namespace f4m_140572650 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    bool FUN_140572650(void* const& value) const;
};

bool PointerArray::FUN_140572650(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace f4m_140572650

// @f4 0x1405726b0
namespace f4m_1405726b0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1405726b0(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405726b0

// @f4 0x140572750
namespace f4m_140572750 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_140572750(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140572750

// @f4 0x1405727f0
namespace f4m_1405727f0 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_140572040(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_140573840(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_1405727f0(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_140572040(entries, entry, compare);
    if (index != -1)
        FUN_140573840(entries, index, entry);
    return index;
}
}   // namespace f4m_1405727f0

// @f4 0x140572840
namespace f4m_140572840 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140572840 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140572840* FUN_140572840();
};

extern void FUN_141b10d00(void*);

Cls140572840* Cls140572840::FUN_140572840()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140572840

// @f4 0x140572870
namespace f4m_140572870 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140572870(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140572870

// @f4 0x140572890
namespace f4m_140572890 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140572890(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140572890

// @f4 0x1405728b0
namespace f4m_1405728b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405728b0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1405728b0* FUN_1405728b0();
};

extern void FUN_141b10d00(void*);

Cls1405728b0* Cls1405728b0::FUN_1405728b0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1405728b0

// @f4 0x140572940
namespace f4m_140572940 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140572940 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140572940();
};

// Starts unlocked with empty lists.
LockedLists140572940::LockedLists140572940() : flag(false)
{
}
}   // namespace f4m_140572940

// @f4 0x1405729b0
namespace f4m_1405729b0 {
class TESForm;
class BGSPerk;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSPerk, 95>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(95, this);
}
}   // namespace f4m_1405729b0

// @f4 0x140572a90
namespace f4m_140572a90 {
extern "C" {
void FUN_141b114b0(void* self);
void FUN_141b10fc0(uint32_t* self);
}

struct Element {
    virtual void Destroy(uint32_t flag) = 0;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
};

struct Container {
    uint64_t f00;
    Element* elements;
    uint64_t f10;
    uint32_t count;
};

// FUN_140572a90: destroy the elements, then release the array block.
void FUN_140572a90(Container* self)
{
    Element* p = self->elements;
    if (p) {
        uint32_t c = self->count;
        if (c) {
            uint64_t n = c;
            do {
                p->Destroy(0);
                ++p;
            } while (--n);
        }
        FUN_141b114b0(self);
        self->count = 0;
    }
    FUN_141b10fc0(&self->count);
}
}   // namespace f4m_140572a90

// @f4 0x140572af0
namespace f4m_140572af0 {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140572af0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPerkAdded_EventPtrArray::FUN_140572af0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140572af0

// @f4 0x140572b30
namespace f4m_140572b30 {
struct BGSPerkEntry;  // BGSPerkEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>
struct BGSPerkEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140572b30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSPerkEntryPtrArray::FUN_140572b30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140572b30

// @f4 0x140572b70
namespace f4m_140572b70 {
struct Entry
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x20];
};

struct Object
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_140572b70(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                entry->unknown000(0);
                ++entry;
            } while (--remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_140572b70

// @f4 0x140572c30
namespace f4m_140572c30 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140572c30(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140572c30

// @f4 0x140572cd0
namespace f4m_140572cd0 {
class TESForm;
class BGSPerk;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSPerk, 95>::~ConcreteFormFactory()
{
    FUN_140151c30(95);
    FUN_140151af0(this);
}
}   // namespace f4m_140572cd0

// @f4 0x140572e30
namespace f4m_140572e30 {
struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018(int value) = 0;
};

int FUN_140572e30(void* context, Interface* target)
{
    if (target != NULL)
    {
        target->unknown018(1);
    }
    return 1;
}
}   // namespace f4m_140572e30

// @f4 0x140572e90
namespace f4m_140572e90 {
class Node_140572e90
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int32_t GetType();                 // 0x20
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Attach(void* value);          // 0x58

    uint8_t depth;              // 0x08
};

// Visit callback: attaches the value to direct children (one level deeper) of type 2.
struct AttachVisitor_140572e90
{
    uint32_t FUN_140572e90(Node_140572e90* node);

    void* value;                // 0x00
    uint8_t depth;              // 0x08
};

uint32_t AttachVisitor_140572e90::FUN_140572e90(Node_140572e90* node)
{
    if (node && node->depth + 1 == depth && node->GetType() == 2)
        node->Attach(value);
    return 1;
}
}   // namespace f4m_140572e90

// @f4 0x140572ee0
namespace f4m_140572ee0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);

uint64_t FUN_140572ee0(uint64_t *argument1,int64_t *argument2)



{

  if (argument2 != (int64_t *)0x0) {

    if (*(uint8_t *)(argument2 + 1) + 1 == (uint32_t)*(uint8_t *)(argument1 + 1)) {

      (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x60)))((uint64_t)(argument2), (uint64_t)(*argument1));

      return 1;

    }

    if (*(uint8_t *)(argument2 + 1) + 1 == (uint32_t)*(uint8_t *)((int64_t)argument1 + 9)) {

      (*reinterpret_cast<const StoredCallback2*>((*argument2 + 0x58)))((uint64_t)(argument2), (uint64_t)(*argument1));

    }

  }

  return 1;

}
}   // namespace f4m_140572ee0

// @f4 0x140572f30
namespace f4m_140572f30 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030(uint64_t value) = 0;
};

struct Source
{
    uint64_t unknown000;
};

uint32_t FUN_140572f30(Source* source, Object* object)
{
    if (object != NULL)
    {
        object->unknown030(source->unknown000);
    }
    return 1;
}
}   // namespace f4m_140572f30

// @f4 0x140572f60
namespace f4m_140572f60 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(void* value) = 0;
};

struct Owner
{
    void* unknown000;
};

int FUN_140572f60(Owner* owner, Object* object)
{
    if (object != NULL)
    {
        object->unknown060(owner->unknown000);
    }
    return 1;
}
}   // namespace f4m_140572f60

// @f4 0x140572fb0
namespace f4m_140572fb0 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;

    void* FUN_140572fb0(uint32_t flags);
};

struct StringArrayHeader
{
    int32_t count;
    uint32_t reserved;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14072aa20(FixedString* string);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeStringStorage(void* allocation)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

void* FixedString::FUN_140572fb0(uint32_t flags)
{
    if (flags & 2)
    {
        StringArrayHeader* header = reinterpret_cast<StringArrayHeader*>(this) - 1;
        int32_t count = header->count;
        FixedString* end = this + count;
        while (--count >= 0)
        {
            FUN_14072aa20(--end);
        }
        if (flags & 1)
        {
            FreeStringStorage(header);
        }
        return header;
    }

    FUN_14072aa20(this);
    if (flags & 1)
    {
        FreeStringStorage(this);
    }
    return this;
}
}   // namespace f4m_140572fb0
