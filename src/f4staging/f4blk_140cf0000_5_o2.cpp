// src/f4staging/f4blk_140cf0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140cf5120
namespace f4m_140cf5120 {
template<class Char, int MaxLength> class DynamicMemoryManagementPol {};

template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
    void FUN_140044040(const Char*, unsigned) throw();
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        FUN_140044040(other.pString ? other.pString : "", 0);
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140cf5120
void BSTArray<String, BSScrapArrayAllocator>::ConstructItems<const String&>(
    unsigned aiStartIndex, unsigned aiCount, const String& aP0)
{
    String* next = static_cast<String*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) String(aP0);
}
}   // namespace f4m_140cf5120

// @f4 0x140cf51a0
namespace f4m_140cf51a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140cf51a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cf51a0

// @f4 0x140cf51f0
namespace f4m_140cf51f0 {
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
unsigned int FUN_140cf51f0(const BSTArray_140cf51f0& arArray, BGSSaveLoadFileEntry* const& arValue,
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
}   // namespace f4m_140cf51f0

// @f4 0x140cf5290
namespace f4m_140cf5290 {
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

// src: PC_PDB_2019 0x140cf5290
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry*, CompareSaveEntries, BSTArrayHeapAllocator, BGSSaveLoadFileEntry*>(const BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>& arArray,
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
}   // namespace f4m_140cf5290

// @f4 0x140cf5330
namespace f4m_140cf5330 {
// FUN_140cf5330: destroys every item an array points to with FUN_140cda780 and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void FUN_140cda780(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_140cf5330(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            FUN_140cda780(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_140cf5330

// @f4 0x140cf53c0
namespace f4m_140cf53c0 {
// addr: 0x140cf53c0
// src: reasoned from PC_PDB_2019 0x140cf53c0

struct TESForm_140cf53c0 { unsigned char pad[0x20]; };
struct BGSLocation : TESForm_140cf53c0 { void HandleLocationLoad(); };
struct Entry_140cf53c0 { BGSLocation* key; void* marker; };

struct Table_140cf53c0 {
    unsigned char pad0[0xc];
    unsigned int  count;
    unsigned char pad1[0x18];
    Entry_140cf53c0*        data;
};

static inline bool IsSlotUnused_140cf53c0(const Entry_140cf53c0* cur, const Entry_140cf53c0* end)
{
    return cur < end && cur->marker == 0;
}

extern "C" void FUN_140cf53c0(Table_140cf53c0* self)  // src: PC_PDB_2019 0x140cf53c0
{
    Entry_140cf53c0* last = 0;
    Entry_140cf53c0* cur = 0;
    Entry_140cf53c0* end = 0;
    if (self->data) {
        end = self->data + self->count;
        cur = self->data;
        while (IsSlotUnused_140cf53c0(cur, end))
            ++cur;
    }
    if (self->data)
        last = self->data + self->count;
    while (cur != last)
    {
        cur->key->HandleLocationLoad();
        do {
            ++cur;
        } while (cur < end && cur->marker == 0);
    }
}
}   // namespace f4m_140cf53c0

// @f4 0x140cf5450
namespace f4m_140cf5450 {
struct GridEntry_140cf5450
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry_140cf5450** FUN_1401d2d00(Grid* grid, unsigned int x, unsigned int y);
int FUN_140cf5880(GridEntry_140cf5450* entry, void* target);

int FUN_140cf5450(Grid* grid, void** target, GridEntry_140cf5450* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry_140cf5450* entry = *FUN_1401d2d00(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = FUN_140cf5880(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_140cf5450

// @f4 0x140cf5500
namespace f4m_140cf5500 {
// FUN_140cf5500: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to FUN_140cf4260
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** FUN_1401d2d00(Grid* grid, uint32_t column, uint32_t row);
uint32_t FUN_140cf4260(Visitor* visitor, Occupant* occupant);

uint32_t FUN_140cf5500(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *FUN_1401d2d00(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = FUN_140cf4260(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_140cf5500

// @f4 0x140cf55b0
namespace f4m_140cf55b0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140400bc0(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140400bc0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140cf55b0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140cf55b0

// @f4 0x140cf5640
namespace f4m_140cf5640 {
extern "C" void FUN_14037f800(uint64_t key);
struct _140cf5640_Entry {
    uint64_t key;
    _140cf5640_Entry* next;
};

struct _140cf5640_Iter {
    _140cf5640_Entry* cur;
    _140cf5640_Entry* end;

    _140cf5640_Iter(_140cf5640_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140cf5640_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140cf5640_Entry* entries;

    _140cf5640_Iter Begin() const {
        return _140cf5640_Iter(entries, cap);
    }

    _140cf5640_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140cf5640
void _140cf5640_TraverseEntries(_140cf5640_Table* table) {
    _140cf5640_Iter it = table->Begin();
    _140cf5640_Entry* end = table->End();
    while (it.cur != end) {
        FUN_14037f800(it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_140cf5640

// @f4 0x140cf56d0
namespace f4m_140cf56d0 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* DAT_145aa4288;
extern "C" int FUN_140cf5450(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* FUN_1400f5350(const TES_14053fd70* apTES);
extern "C" int FUN_140cf5880(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int FUN_140cf56d0(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)DAT_145aa4288 + 0x58);
    if (pInterior) {
        iResult = FUN_140cf5880(pInterior, arFunc);
    } else {
        iResult = FUN_140cf5450(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = FUN_1400f5350(self);
            if (pSky && pSky->cCellState == 8)
                iResult = FUN_140cf5880(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_140cf56d0

// @f4 0x140cf5760
namespace f4m_140cf5760 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 FUN_140cf5500(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 FUN_140cf4260(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 FUN_140cf5760(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* DAT_145aa4288;
TESObjectCELL_140cf5760* FUN_1400f5350(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::FUN_140cf5760(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = DAT_145aa4288->pInteriorCell;
    if (cell)
        result = FUN_140cf4260(arFunc, cell);
    else
    {
        result = FUN_140cf5500(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = FUN_1400f5350(this);
            if (cell && cell->IsAttached())
                result = FUN_140cf4260(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_140cf5760

// @f4 0x140cf57f0
namespace f4m_140cf57f0 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_50a8b7ee28d5089266454c6919cbed2f;
typedef lambda_50a8b7ee28d5089266454c6919cbed2f LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_140cf5450(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult FUN_140cf5880(const lambda_50a8b7ee28d5089266454c6919cbed2f& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x140cf57f0
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->FUN_140cf5450(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->FUN_140cf5880(arFunc);
    }
    goto done;

visitInterior:
    result = interior->FUN_140cf5880(arFunc);
done:
    return result;
}
}   // namespace f4m_140cf57f0

// @f4 0x140cf5970
namespace f4m_140cf5970 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140cf5970
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_140cf5970(HashTableHeader_140cf5970* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140cf5970

// @f4 0x140cf59e0
namespace f4m_140cf59e0 {
extern "C" void FUN_141b41ed0(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_140cf59e0(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        FUN_141b41ed0(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_140cf59e0

// @f4 0x140cf5a50
namespace f4m_140cf5a50 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_141b41ed0(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_140cf5a50(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_141b41ed0(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_140cf5a50

// @f4 0x140cf5ac0
namespace f4m_140cf5ac0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_140cf5ac0(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140cf5ac0

// @f4 0x140cf5b80
namespace f4m_140cf5b80 {
// A pooled string handle. It is one machine word wide, which is what places the two handles
// of an entry at +0x00 and +0x08 with the entry's payload right after them; only its
// destructor is called here. The type is not in include/ yet (Q5).
struct BSFixedString
{
    ~BSFixedString();

    const char* text; // +0x00
};

// One record of the table: two string handles and, at +0x10, the block that belongs to the
// pair rather than to the record.
struct NamedEntry
{
    BSFixedString first;  // +0x00
    BSFixedString second; // +0x08
    void* payload;        // +0x10
};

// The records, and the counts that go with them: how many there are at +0x04, and the two
// counts kept in step with it at +0x08 and +0x0c.
struct NamedEntryTable
{
    uint32_t gap00;       // +0x00
    uint32_t count;       // +0x04
    uint32_t field08;     // +0x08
    uint32_t field0c;     // +0x0c
    uint8_t gap10[0x10];  // +0x10
    NamedEntry* entries;  // +0x20
};

// Called for every record that still owns a block, before that block is dropped from the
// record.
typedef void (*NamedEntryVisitor)(NamedEntry* entry, BSFixedString* second);

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* self, uint32_t* state);

// Drops every record of the table: each record still holding a block is handed to `visitor`
// first, then both of its strings are released and the block is forgotten. With `release` the
// block of records itself goes back to the memory manager and the table is emptied; either
// way the two counts behind the record count end up equal to it.
void FUN_140cf5b80(NamedEntryTable* table, NamedEntryVisitor visitor, bool release)
{
    NamedEntry* entry = table->entries;

    if (entry != 0) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;

            if (entry->payload != 0) {
                visitor(entry, &entry->second);
                entry->payload = 0;
                entry->second.~BSFixedString();
                entry->first.~BSFixedString();
            }

            ++entry;
        }

        if (release) {
            void* block = table->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(block, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }

    table->field08 = table->count;
    table->field0c = table->count;
}
}   // namespace f4m_140cf5b80

// @f4 0x140cf5c70
namespace f4m_140cf5c70 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_140cf5c70()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_140cf5c70
{
public:
	virtual ~RefObject_140cf5c70();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_140cf5c70
{
	RefObject_140cf5c70* m_object;

	~RefPointer_140cf5c70()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_140cf5c70
{
	void* m_key;                        // 00
	RefPointer_140cf5c70 m_value;       // 08
	HashMapEntry_140cf5c70* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_140cf5c70
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_140cf5c70* m_entries;  // 20

	void FUN_140cf5c70(void (*a_visit)(HashMapEntry_140cf5c70*, RefPointer_140cf5c70*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_140cf5c70::FUN_140cf5c70(void (*a_visit)(HashMapEntry_140cf5c70*, RefPointer_140cf5c70*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_140cf5c70* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_140cf5c70* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_140cf5c70* entries = m_entries;
			GetMemoryManager_140cf5c70().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_140cf5c70

// @f4 0x140cf5d40
namespace f4m_140cf5d40 {
// The engine's fixed string; the table destructs one per cleared entry.
// src: RTTI/symbol (??1BSFixedString@@QEAA@XZ)
class BSFixedString {
public:
    ~BSFixedString();
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);

// One table entry: the entry's key/name string and the value handle.
// src: reasoned name (0x18-byte element cleared here)
struct ScriptTableEntry {
    uint32_t field00;      // 0x00
    uint32_t pad04;        // 0x04
    BSFixedString name;    // 0x08
    void* value;           // 0x10
};

// The table: the live count, the two counters kept in step with it, and the
// block of 0x18-byte entries.  src: reasoned name (call site; fields +4/+8/+0xC
// and +0x20)
struct ScriptTable {
    uint32_t field00;      // 0x00
    uint32_t count;        // 0x04
    uint32_t size;         // 0x08
    uint32_t capacity;     // 0x0C
    uint8_t pad10[0x10];   // 0x10
    ScriptTableEntry* data;  // 0x20
};

// Clears every entry, calling the caller's function for each live one, and
// optionally releases the entry block.  src: reasoned name (table clear)
uint32_t ScriptTable_Clear(ScriptTable* self,
                           void (*callback)(ScriptTableEntry*, BSFixedString*),
                           bool freeMemory)
{
    ScriptTableEntry* entry = self->data;
    if (entry) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (entry->value) {
                callback(entry, &entry->name);
                entry->value = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }

        if (freeMemory) {
            ScriptTableEntry* block = self->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
            self->count = 0;
            self->data = 0;
        }
    } else {
        self->count = 0;
    }

    self->size = self->count;
    self->capacity = self->count;
    return self->count;
}
}   // namespace f4m_140cf5d40

// @f4 0x140cf5e20
namespace f4m_140cf5e20 {
struct Manager140cf5e20 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140cf5e20 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140cf5e20* DAT_145a60490;
extern Source140cf5e20* DAT_1458cec18;
extern char DAT_145a604a0[];
Manager140cf5e20* FUN_140a0ba50(void* storage, void* source);
void FUN_140cface0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140cf5e20(void* item)
{
    Manager140cf5e20* manager = DAT_145a60490;
    if (manager == NULL)
    {
        manager = FUN_140a0ba50(DAT_145a604a0, DAT_1458cec18->data);
        DAT_145a60490 = manager;
    }
    FUN_140cface0(manager->items, item);
}
}   // namespace f4m_140cf5e20

// @f4 0x140cf5e70
namespace f4m_140cf5e70 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a642f0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64390;
Owner* FUN_140a57850(Pool* pool, Part* part);
void FUN_140cfafe0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140cf5e70(Item* item)
{
    if (!DAT_145a642f0)
        DAT_145a642f0 = FUN_140a57850(&DAT_145a64390, &DAT_1458cec18->part);
    FUN_140cfafe0(&DAT_145a642f0->part, item);
}
}   // namespace f4m_140cf5e70

// @f4 0x140cf5ec0
namespace f4m_140cf5ec0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_140cf5ec0(PointerArray* array, void** target)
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
}   // namespace f4m_140cf5ec0

// @f4 0x140cf5f60
namespace f4m_140cf5f60 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_140cf5f60(PointerArray* array, void** target)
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
}   // namespace f4m_140cf5f60
