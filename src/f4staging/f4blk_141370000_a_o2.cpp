// src/f4staging/f4blk_141370000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14137a010
namespace f4m_14137a010 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_141379e90(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_14137a010(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_141379e90(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_14137a010

// @f4 0x14137a050
namespace f4m_14137a050 {
struct GridEntry_14137a050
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

GridEntry_14137a050** FUN_1401d2d00(Grid* grid, unsigned int x, unsigned int y);
int FUN_14137a2c0(GridEntry_14137a050* entry, void* target);

int FUN_14137a050(Grid* grid, void** target, GridEntry_14137a050* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry_14137a050* entry = *FUN_1401d2d00(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = FUN_14137a2c0(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_14137a050

// @f4 0x14137a100
namespace f4m_14137a100 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_14137f800(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_14137a100(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_14137f800(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_14137a100

// @f4 0x14137a1a0
namespace f4m_14137a1a0 {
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
extern "C" int FUN_14137a050(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* FUN_1400f5350(const TES_14053fd70* apTES);
extern "C" int FUN_14137a2c0(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int FUN_14137a1a0(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)DAT_145aa4288 + 0x58);
    if (pInterior) {
        iResult = FUN_14137a2c0(pInterior, arFunc);
    } else {
        iResult = FUN_14137a050(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = FUN_1400f5350(self);
            if (pSky && pSky->cCellState == 8)
                iResult = FUN_14137a2c0(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_14137a1a0

// @f4 0x14137a230
namespace f4m_14137a230 {
// src: PC_PDB_2019 0x14137a230
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_d9281a0a2b23aa21a9e0a0f8519828da;
typedef lambda_d9281a0a2b23aa21a9e0a0f8519828da LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_14137a050(const ForEachReferenceFunc<LoadedRefFunc>& func, TESObjectCELL* apStartCell);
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
    ForEachResult FUN_14137a2c0(const LoadedRefFunc& func);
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

// src: PC_PDB_2019 0x14137a230
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
    // Q14: End the grid callback's lifetime before visiting an individual cell.
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->FUN_14137a050(func, apStartCell);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->FUN_14137a2c0(arFunc);
    }
    goto done;

visitInterior:
    result = interior->FUN_14137a2c0(arFunc);
done:
    return result;
}
}   // namespace f4m_14137a230

// @f4 0x14137a380
namespace f4m_14137a380 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_14137a380(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_14137a380

// @f4 0x14137a3f0
namespace f4m_14137a3f0 {
extern unsigned char DAT_145add7a0[];
extern void* DAT_145add3b8;
void* FUN_1414573c0(void*, void*);

void FUN_14137a3f0(void* apArg1)
{
    if (DAT_145add3b8 == 0)
    {
        DAT_145add3b8 = FUN_1414573c0(DAT_145add7a0, apArg1);
    }
}
}   // namespace f4m_14137a3f0

// @f4 0x14137a420
namespace f4m_14137a420 {
extern unsigned char DAT_145add9c0[];
extern void* DAT_145adcc80;
void* FUN_141307660(void*, void*);

void FUN_14137a420(void* apArg1)
{
    if (DAT_145adcc80 == 0)
    {
        DAT_145adcc80 = FUN_141307660(DAT_145add9c0, apArg1);
    }
}
}   // namespace f4m_14137a420

// @f4 0x14137a450
namespace f4m_14137a450 {
extern unsigned char DAT_145adda30[];
extern void* DAT_145adcde0;
void* FUN_141326980(void*, void*);

void FUN_14137a450(void* apArg1)
{
    if (DAT_145adcde0 == 0)
    {
        DAT_145adcde0 = FUN_141326980(DAT_145adda30, apArg1);
    }
}
}   // namespace f4m_14137a450

// @f4 0x14137a480
namespace f4m_14137a480 {
extern unsigned char DAT_145addab0[];
extern void* DAT_1459da230;
void* FUN_14146c810(void*, void*);

void FUN_14137a480(void* apArg1)
{
    if (DAT_1459da230 == 0)
    {
        DAT_1459da230 = FUN_14146c810(DAT_145addab0, apArg1);
    }
}
}   // namespace f4m_14137a480

// @f4 0x14137a4b0
namespace f4m_14137a4b0 {
extern unsigned char DAT_145add7a0[];
extern void* DAT_145add3b8;
void* FUN_1414573c0(void*, void*);

void FUN_14137a4b0(void* apArg1)
{
    if (DAT_145add3b8 == 0)
    {
        DAT_145add3b8 = FUN_1414573c0(DAT_145add7a0, apArg1);
    }
}
}   // namespace f4m_14137a4b0

// @f4 0x14137a4e0
namespace f4m_14137a4e0 {
extern unsigned char DAT_145add9c0[];
extern void* DAT_145adcc80;
void* FUN_141307660(void*, void*);

void FUN_14137a4e0(void* apArg1)
{
    if (DAT_145adcc80 == 0)
    {
        DAT_145adcc80 = FUN_141307660(DAT_145add9c0, apArg1);
    }
}
}   // namespace f4m_14137a4e0

// @f4 0x14137a510
namespace f4m_14137a510 {
extern unsigned char DAT_145adda30[];
extern void* DAT_145adcde0;
void* FUN_141326980(void*, void*);

void FUN_14137a510(void* apArg1)
{
    if (DAT_145adcde0 == 0)
    {
        DAT_145adcde0 = FUN_141326980(DAT_145adda30, apArg1);
    }
}
}   // namespace f4m_14137a510

// @f4 0x14137a540
namespace f4m_14137a540 {
extern unsigned char DAT_145addab0[];
extern void* DAT_1459da230;
void* FUN_14146c810(void*, void*);

void FUN_14137a540(void* apArg1)
{
    if (DAT_1459da230 == 0)
    {
        DAT_1459da230 = FUN_14146c810(DAT_145addab0, apArg1);
    }
}
}   // namespace f4m_14137a540

// @f4 0x14137a570
namespace f4m_14137a570 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent>*, BSTEventSink<GameScript::StatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkGameScript_StatsEventEqualFunctor {
    bool operator()(const BSTEventSinkGameScript_StatsEvent* a, const BSTEventSinkGameScript_StatsEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkGameScript_StatsEventPtrArray& array, BSTEventSinkGameScript_StatsEvent*& key, BSTEventSinkGameScript_StatsEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkGameScript_StatsEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14137a570

// @f4 0x14137a5d0
namespace f4m_14137a5d0 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkGameScript_StatsEventPtrArray& array, BSTEventSinkGameScript_StatsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkGameScript_StatsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14137a5d0

// @f4 0x14137a630
namespace f4m_14137a630 {
struct ObjectPool;

struct RefSlot;
struct EntryObject_14137a630;
// src: RTTI
struct Entry;

void FUN_1426ff320(void*);
void FUN_141b0f2e0(ObjectPool*,void*,uint32_t);
void FUN_141b0f450(ObjectPool*,int32_t*);
void FUN_141b41e60(RefSlot*);

extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct EntryTable_14137a630 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

// src: RTTI
struct Entry {
    void* unk00;
    EntryObject_14137a630* object;
    int64_t unk10;
};

struct EntryObject_14137a630 {
    long refCount;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

int FUN_14137a630(EntryTable_14137a630* self, void (*callback)(Entry*, void*), bool freeAll)
{
    Entry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                callback(entry, &entry->object);
                EntryObject_14137a630* object = entry->object;
                entry->unk10 = 0;
                if (object != nullptr)
                {
                    if (_InterlockedDecrement(&object->refCount) == 0)
                    {
                        FUN_1426ff320(object);
                        FUN_141b41e60((RefSlot*)&object->unk08);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450((ObjectPool*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);
                        }
                        FUN_141b0f2e0((ObjectPool*)&DAT_1438cc980, object, 0);
                    }
                }
            }
            ++entry;
        }
        if (freeAll)
        {
            Entry* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450((ObjectPool*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);
            }
            FUN_141b0f2e0((ObjectPool*)&DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_14137a630

// @f4 0x14137a750
namespace f4m_14137a750 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void FUN_1412dc8d0(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void FUN_14137a750(EntryList* list, EntryCallback callback, bool freeStorage)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    callback(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        FUN_1412dc8d0(holder);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage)
        {
            Entry* storage = list->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace f4m_14137a750

// @f4 0x14137a860
namespace f4m_14137a860 {
extern char DAT_1412df4e0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_1412d9dc0(void* object, void* table, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void FUN_14137a860(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            FUN_1412d9dc0(&shared->payload, &DAT_1412df4e0, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14137a860

// @f4 0x14137a980
namespace f4m_14137a980 {
extern char DAT_1412df4f0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_1412d9ee0(void* object, void* table, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void FUN_14137a980(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            FUN_1412d9ee0(&shared->payload, &DAT_1412df4f0, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14137a980

// @f4 0x14137aaa0
namespace f4m_14137aaa0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void FUN_1412dca40(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void FUN_14137aaa0(EntryList* list, EntryCallback callback, bool freeStorage)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    callback(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        FUN_1412dca40(holder);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage)
        {
            Entry* storage = list->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace f4m_14137aaa0

// @f4 0x14137abb0
namespace f4m_14137abb0 {
extern char DAT_1412df4e0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_1412d9dc0(void* object, void* table, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void FUN_14137abb0(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            FUN_1412d9dc0(&shared->payload, &DAT_1412df4e0, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14137abb0

// @f4 0x14137acd0
namespace f4m_14137acd0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_14137acd0(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14137acd0

// @f4 0x14137ad90
namespace f4m_14137ad90 {
// Empties a hash table: hands every used entry to a callback, destroys its value and optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown14137ad90Object;

int FUN_1426ed210(Unknown14137ad90Object* object);
void FUN_1426ebfa0(Unknown14137ad90Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}

// Holds a reference to an Unknown14137ad90Object.
class Unknown14137ad90Ref {
public:
    ~Unknown14137ad90Ref()
    {
        Unknown14137ad90Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            FreeToEngineHeap(held);
        }
    }

    Unknown14137ad90Object* object;
};

// An 8-byte member of a table value; the class is not identified yet.
struct Unknown14137ad90Member;
void FUN_140cf8360(Unknown14137ad90Member* member);

struct Unknown14137ad90Member
{
    ~Unknown14137ad90Member() { FUN_140cf8360(this); }

    uint64_t unk00;
};

// The part of a table value that only exists for type 1.
struct Unknown14137ad90ValueData
{
    Unknown14137ad90Ref ref;
    Unknown14137ad90Member member;
};

struct Unknown14137ad90Value
{
    uint32_t type;
    uint32_t unk04;
    Unknown14137ad90ValueData data;
    uint64_t unk20;
};

struct Unknown14137ad90Entry
{
    uint64_t key;
    Unknown14137ad90Value value;
    Unknown14137ad90Entry* next;
};

class Unknown14137ad90Table
{
public:
    typedef void (*EntryCallback)(Unknown14137ad90Entry* entry, Unknown14137ad90Value* value);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown14137ad90Entry* entries;
};

void Unknown14137ad90Table::Clear(EntryCallback callback, bool freeEntries)
{
    if (entries) {
        Unknown14137ad90Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                Unknown14137ad90Value* value = &entry->value;
                callback(entry, value);
                entry->next = 0;
                if (value->type == 1) {
                    value->data.member.~Unknown14137ad90Member();
                    value->data.ref.~Unknown14137ad90Ref();
                }
            }
            ++entry;
        }
        if (freeEntries) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace f4m_14137ad90

// @f4 0x14137aec0
namespace f4m_14137aec0 {
extern void FUN_1426ff320(void* p);
extern void FUN_141b41e60(void* str);
extern void FUN_141b0f450(void* mgr, uint32_t* initState);
extern void FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_14137aec0(void* p) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, p, false);
}

struct BoundScript_14137aec0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t str;
};

struct SmallSharedArr_14137aec0 {
    uint32_t size;
    uint32_t unk04;
    BoundScript_14137aec0* ptr;

    __forceinline ~SmallSharedArr_14137aec0() {
        if (size == 1) {
            BoundScript_14137aec0* p = ptr;
            if (p && _InterlockedDecrement(&p->refCount) == 0) {
                FUN_1426ff320(p);
                FUN_141b41e60(&p->str);
                BSFree_14137aec0(p);
            }
        }
    }
};

struct ScatterEntry_14137aec0 {
    uint64_t key;
    SmallSharedArr_14137aec0 value;
    ScatterEntry_14137aec0* next;

    __forceinline ~ScatterEntry_14137aec0() {
        next = 0;
    }
};

typedef void (*Callback_14137aec0)(const uint64_t&, const SmallSharedArr_14137aec0&);

struct ScatterTableBase_14137aec0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14137aec0* sentinel;
    uint64_t unk18;
    ScatterEntry_14137aec0* entries;

    void KillTable(Callback_14137aec0 fn, bool freeMem);
};

// src: PC_PDB_2019 0x14137aec0
void ScatterTableBase_14137aec0::KillTable(Callback_14137aec0 fn, bool freeMem) {
    ScatterEntry_14137aec0* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                fn(cur->key, cur->value);
                cur->~ScatterEntry_14137aec0();
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_14137aec0(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_14137aec0

// @f4 0x14137afe0
namespace f4m_14137afe0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void FUN_141b0f2e0(void* manager, void* memory, bool aligned) throw();

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

class Owned_14137afe0
{
public:
    virtual ~Owned_14137afe0();
};

struct Entry_14137afe0
{
    BSFixedString_FUN_141b41e60 name;   // 0x00
    Owned_14137afe0* object;            // 0x08
    void* handle;                       // 0x10
};

struct Table_14137afe0
{
    char pad00[4];
    uint32_t count;             // 0x04
    uint32_t size;              // 0x08
    uint32_t size2;             // 0x0c
    char pad10[0x10];
    Entry_14137afe0* entries;   // 0x20

    void FUN_14137afe0(void* unused, bool freeMemory);
};

void Table_14137afe0::FUN_14137afe0(void* unused, bool freeMemory)
{
    Entry_14137afe0* entry = entries;
    if (entry)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (entry->handle)
                {
                    if (entry->object)
                        delete entry->object;
                    entry->handle = 0;
                    entry->name.~BSFixedString_FUN_141b41e60();
                }
                ++entry;
            } while (n != 0);
        }
        if (freeMemory)
        {
            void* memory = entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, false);
            count = 0;
            entries = 0;
        }
    }
    else
        count = 0;
    size = count;
    size2 = count;
}
}   // namespace f4m_14137afe0
