// src/f4staging/f4blk_140100000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1401010d0
namespace f4m_1401010d0 {
extern void* DAT_1459d6ef0;
struct Request1401010d0 {
    void* target;   // 00
    bool flag;      // 08
};
void FUN_140104310(void* a, const Request1401010d0* request);

void FUN_1401010d0(void* a, bool flag)
{
    Request1401010d0 request;
    request.target = DAT_1459d6ef0;
    request.flag = flag;
    FUN_140104310(a, &request);
}
}   // namespace f4m_1401010d0

// @f4 0x140101110
namespace f4m_140101110 {
struct Cell_140100670;

struct SubObject_140101110 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
};

struct Object_140101110 {
    uint8_t unk00[0x18];                        
    SubObject_140101110* sub;                   
    uint8_t unk20[0x38];                        
    void* unk58;                                
    void** unk60;                               
    uint8_t unk68[0x5a];                        
    uint8_t flagC2;                             
    uint8_t unkC3[0x15];                        
    void* unkD8;                                
};

struct Context_140101110 {
    Object_140101110* object;                   
};

extern "C" {
extern void* DAT_145a54488;

void FUN_140494d50(void* arg);
void FUN_1401d38a0(SubObject_140101110* sub, bool flag);
void FUN_1403a8010();
void FUN_1401008b0(Object_140101110* object, bool flag, int arg);
void FUN_1407c2490(void* manager, bool flag, int arg);
}
extern uint32_t DAT_1436d4870;
extern void* DAT_1458cf080;
void FUN_140113b30(void*,Cell_140100670*);
bool FUN_1403c1ff0(Cell_140100670*);

void FUN_140101110(Context_140101110* context)
{
    Object_140101110* object = context->object;
    if (object->unk58 != 0)
    {
        if (object->unkD8 != 0)
            FUN_140494d50((&object->unkD8)[0]);
        if (object->unk58 != 0 && DAT_1458cf080 != 0)
        {
            SubObject_140101110* sub = object->sub;
            FUN_1401d38a0(sub, false);
            object->sub->unk08();
            FUN_1403a8010();
            FUN_1401d38a0(sub, true);
        }
    }
    FUN_1401008b0(object, true, 0);
    uint32_t i = 0;
    for (; i < DAT_1436d4870; ++i)
    {
        if (object->unk60[i] == 0)
            continue;
        if (object->unk58 != 0 && object->unk60[i] == object->unk58)
            continue;
        if (FUN_1403c1ff0((Cell_140100670*)(object->unk60[i])))
            continue;
        FUN_140113b30(DAT_1458cf080, (Cell_140100670*)(object->unk60[i]));
        object->unk60[i] = 0;
    }
    object->flagC2 = 1;
    Object_140101110* current = context->object;
    void* manager = DAT_145a54488;
    if (current->unk58 != 0 && manager != 0)
        return FUN_1407c2490(manager, false, 0);
}
}   // namespace f4m_140101110

// @f4 0x1401012b0
namespace f4m_1401012b0 {
struct ObjectReference;
struct ExtraDataList;
struct CellData;
struct Landscape;
struct NavMeshArray;
struct AutoWater;

struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        long count = lockCount;
        long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

struct CellReferenceArray
{
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
};

struct WaterUpdateSet
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    void* endOfChain;
    void* allocator;
    void* entries;
    void* allocatorState;
};

struct Cell
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    void* nameVtable;
    const char* name;
    SpinLock grassCreateLock;
    SpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool detached;
    ExtraDataList* extraData;
    CellData* cellData;
    Landscape* landscape;
    float waterHeight;
    NavMeshArray* navMeshes;
    CellReferenceArray references;
    AutoWater* autoWater;
    WaterUpdateSet waterUpdates;
    SpinLock referenceLock;
};

void FUN_1400244d0(SpinLock* lock, uint32_t spinCount);
void FUN_1404365f0(ObjectReference** reference);

struct CellReferenceLock
{
    SpinLock* lock;

    void Enter(SpinLock* referenceLock)
    {
        lock = referenceLock;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
};

uint32_t FUN_1401012b0(void* callbackContext, Cell* cell)
{
    if (cell)
    {
        CellReferenceLock scope;
        scope.Enter(&cell->referenceLock);

        for (ptrdiff_t index = static_cast<int32_t>(cell->references.size) - 1; index >= 0; --index)
        {
            ObjectReference** reference = &cell->references.entries[index];
            if (*reference)
            {
                FUN_1404365f0(reference);
            }
        }

        scope.Leave();
    }
    return 1;
}
}   // namespace f4m_1401012b0

// @f4 0x140101370
namespace f4m_140101370 {
void FUN_1403c20f0(void*, void*);

int FUN_140101370(void* apArg1, void* apArg2)
{
    FUN_1403c20f0(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140101370

// @f4 0x140101390
namespace f4m_140101390 {
void FUN_1403c20f0();

int FUN_140101390()
{
    FUN_1403c20f0();
    return 1;
}
}   // namespace f4m_140101390

// @f4 0x1401013c0
namespace f4m_1401013c0 {
struct Context;
struct Item;
void FUN_1404365f0(Item** slot);

// Handles each filled slot; always continues.
int FUN_1401013c0(Context* context, Item** slot)
{
    if (*slot)
        FUN_1404365f0(slot);
    return 1;
}
}   // namespace f4m_1401013c0

// @f4 0x1401013f0
namespace f4m_1401013f0 {
// Reasoned: runs FUN_1404365f0 when the reference holds an object; returns 1.
struct FUN_1401013f0_Ref
{
    void* object;
    void FUN_1404365f0();
    uint32_t FUN_1401013f0();
};

uint32_t FUN_1401013f0_Ref::FUN_1401013f0()
{
    if (object)
        FUN_1404365f0();
    return 1;
}
}   // namespace f4m_1401013f0

// @f4 0x140101420
namespace f4m_140101420 {
void FUN_1403b5b00(void*, int);

int FUN_140101420(void* apArg1, void* apArg2)
{
    FUN_1403b5b00(apArg2, 0);
    return 1;
}
}   // namespace f4m_140101420

// @f4 0x140101440
namespace f4m_140101440 {
void FUN_1403b5b00(void*, int);

int FUN_140101440(void* apArg1)
{
    FUN_1403b5b00(apArg1, 0);
    return 1;
}
}   // namespace f4m_140101440

// @f4 0x140101490
namespace f4m_140101490 {
uint64_t FUN_142812a50(uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t FUN_140101490(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x68);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    *reinterpret_cast<uint32_t*>(value2 + 0x10) = 0;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x68);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value4);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value6 + 0x18);
    FUN_142812a50(value8, value10, value7, value9);
    return 1;
}
}   // namespace f4m_140101490

// @f4 0x1401014f0
namespace f4m_1401014f0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401014f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401014f0

// @f4 0x140101570
namespace f4m_140101570 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140101570(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140101570

// @f4 0x1401015f0
namespace f4m_1401015f0 {
extern void* DAT_1458d08a0;

void FUN_1400f2d90(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401015f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_1400f2d90(static_cast<char*>(DAT_1458d08a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401015f0

// @f4 0x140101670
namespace f4m_140101670 {
extern void* DAT_1458d08a8;

void FUN_1400f2bb0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140101670(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_1400f2bb0(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140101670

// @f4 0x1401016f0
namespace f4m_1401016f0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401016f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401016f0

// @f4 0x140101770
namespace f4m_140101770 {
extern void* DAT_1458d0800;

void FUN_14010d0b0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140101770(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14010d0b0(static_cast<char*>(DAT_1458d0800) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140101770

// @f4 0x1401017f0
namespace f4m_1401017f0 {
extern void* DAT_1458cf070;

void FUN_14010ced0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401017f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14010ced0(static_cast<char*>(DAT_1458cf070) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401017f0

// @f4 0x140101880
namespace f4m_140101880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140101880(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140101880

// @f4 0x1401018d0
namespace f4m_1401018d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401018d0(ManagedObject* const& object)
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
}   // namespace f4m_1401018d0

// @f4 0x140101950
namespace f4m_140101950 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140101950(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140101950

// @f4 0x140101970
namespace f4m_140101970 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140101970(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140101970

// @f4 0x1401019e0
namespace f4m_1401019e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401019e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401019e0

// @f4 0x140101a30
namespace f4m_140101a30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140101a30(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140101a30

// @f4 0x140101ad0
namespace f4m_140101ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140101ad0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140101ad0

// @f4 0x140101b20
namespace f4m_140101b20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140101b20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140101b20

// @f4 0x140101be0
namespace f4m_140101be0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140101be0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140101be0

// @f4 0x140101c30
namespace f4m_140101c30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140101c30(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140101c30

// @f4 0x140101c90
namespace f4m_140101c90 {
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140101c90(void* context, void* const& item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_140101c90

// @f4 0x140101cb0
namespace f4m_140101cb0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140101cb0(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140101cb0

// @f4 0x140101ce0
namespace f4m_140101ce0 {
extern void* DAT_1458cf070;

void FUN_140109b50(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140101ce0(void* context, void* const& item)
{
    FUN_140109b50(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_140101ce0

// @f4 0x140101d00
namespace f4m_140101d00 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140101d00(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140101d00

// @f4 0x140101db0
namespace f4m_140101db0 {
class TESForm;
class FormEntryArray;

struct FormEntry140101db0 {
    TESForm* form;
};

struct FormTypeCollector140101db0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140101db0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140101db0(FormTypeCollector140101db0* collector, const FormEntry140101db0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140101db0

// @f4 0x140101df0
namespace f4m_140101df0 {
void FUN_1400115b0(void* apArg1);

int FUN_140101df0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140101df0

// @f4 0x140101e30
namespace f4m_140101e30 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140101e30(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140101e30

// @f4 0x140101f90
namespace f4m_140101f90 {
struct TESActorBase;

// BSTTuple<TESActorBase *,unsigned short>  // src: PDB 1.10.155
struct ActorBaseTuple
{
    TESActorBase* actorBase;    // +0x00
    unsigned short slot;        // +0x08
};

// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ActorBaseTupleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    unsigned int FUN_140101f90(TESActorBase* actorBase, unsigned short slot);
};

// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>::Add<TESActorBase *,unsigned short>  // src: PDB 1.10.155
unsigned int ActorBaseTupleArray::FUN_140101f90(TESActorBase* actorBase, unsigned short slot)
{
    uint32_t allocSize = this->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, allocSize, sizeof(ActorBaseTuple));
    if (index != 0xFFFFFFFFu)
    {
        ActorBaseTuple* element =
            (ActorBaseTuple*)((char*)this->data + (uint64_t)index * sizeof(ActorBaseTuple));
        if (element != nullptr)
        {
            element->actorBase = actorBase;
            element->slot = slot;
        }
    }
    return index;
}
}   // namespace f4m_140101f90
