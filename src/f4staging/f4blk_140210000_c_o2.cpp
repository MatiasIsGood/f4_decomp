// src/f4staging/f4blk_140210000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14021c1e0
namespace f4m_14021c1e0 {
// src: PC_PDB_2019 0x14021c1e0

class TESForm;
class TESObjectREFR;

extern TESForm* FUN_140152c90(uint32_t auiFormID);
extern bool FUN_1403f4070(const TESObjectREFR* apRef);

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, uint32_t Size>
class BSTObjectArena {
public:
    struct Page {
        T aData[Size];
        Page* pNext;
    };

    struct iterator {
        T* pCurrent;
        Page* pPage;

        iterator(T* apCurrent, Page* apPage)
            : pCurrent(apPage ? apCurrent : 0)
            , pPage(apPage)
        {
        }

        iterator(T* apEnd)
            : pCurrent(apEnd)
            , pPage(0)
        {
        }

        bool operator!=(const iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }

        T& operator*() const {
            return *pCurrent;
        }

        iterator& operator++() {
            ++pCurrent;
            if (pCurrent >= &pPage->aData[Size]) {
                pPage = pPage->pNext;
                if (pPage) {
                    pCurrent = pPage->aData;
                }
            }
            return *this;
        }
    };

    iterator begin() const {
        return (pFirst == pNext) ? end() : iterator(static_cast<T*>(pFirst), pHead);
    }

    iterator end() const {
        Page* pPage = pCurrentPage;
        T* pEnd = static_cast<T*>(pNext);
        if (pPage && pEnd >= &pPage->aData[Size]) {
            if (pPage->pNext) {
                pEnd = pPage->pNext->aData;
            }
        }
        return iterator(pEnd);
    }

    void* pAllocator;
    Page* pHead;
    Page* pFree;
    Page* pCurrentPage;
    uint32_t uiAllocated;
    uint32_t uiPad24;
    void* pNext;
    void* pFirst;
};

extern void* FUN_14024b470(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* apArena);

struct GridConnection {
    uint32_t uiNodeID;
    uint32_t uiFormID;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct SplineCollector {
    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* pSplines;

    ForEachResult FUN_14021c1e0(const GridConnection& arGridConnection);
};

ForEachResult SplineCollector::FUN_14021c1e0(const GridConnection& arGridConnection) {
    TESObjectREFR* pRef = reinterpret_cast<TESObjectREFR*>(FUN_140152c90(arGridConnection.uiFormID));
    if (pRef && FUN_1403f4070(pRef)) {
        typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> Arena;
        Arena* pArena = pSplines;
        int32_t iFound = -1;
        int32_t iIndex = 0;
        Arena::iterator it = pArena->begin();
        Arena::iterator itEnd = pArena->end();
        for (; it != itEnd; ++it) {
            if (*it == pRef) {
                iFound = iIndex;
                break;
            }
            ++iIndex;
        }
        if (iFound == -1) {
            void* pSlot = FUN_14024b470(pArena);
            if (pSlot) {
                *static_cast<TESObjectREFR**>(pSlot) = pRef;
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_14021c1e0

// @f4 0x14021c300
namespace f4m_14021c300 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14021c300(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14021c300

// @f4 0x14021c380
namespace f4m_14021c380 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14021c380(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14021c380

// @f4 0x14021c400
namespace f4m_14021c400 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14021c400(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14021c400

// @f4 0x14021c480
namespace f4m_14021c480 {
extern void* DAT_1458d0800;

void FUN_14010d0b0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14021c480(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14010d0b0(static_cast<char*>(DAT_1458d0800) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14021c480

// @f4 0x14021c500
namespace f4m_14021c500 {
extern void* DAT_1458cf070;

void FUN_14010ced0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14021c500(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14010ced0(static_cast<char*>(DAT_1458cf070) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14021c500

// @f4 0x14021c570
namespace f4m_14021c570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14021c570(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14021c570

// @f4 0x14021c5c0
namespace f4m_14021c5c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14021c5c0(ManagedObject* const& object)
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
}   // namespace f4m_14021c5c0

// @f4 0x14021c640
namespace f4m_14021c640 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14021c640(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14021c640

// @f4 0x14021c660
namespace f4m_14021c660 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14021c660(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14021c660

// @f4 0x14021c6d0
namespace f4m_14021c6d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14021c6d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14021c6d0

// @f4 0x14021c720
namespace f4m_14021c720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14021c720(ManagedObject* const& object)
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
}   // namespace f4m_14021c720

// @f4 0x14021c7c0
namespace f4m_14021c7c0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14021c7c0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14021c7c0

// @f4 0x14021c7e0
namespace f4m_14021c7e0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14021c7e0(void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14021c7e0

// @f4 0x14021c810
namespace f4m_14021c810 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_14021c810(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14021c810

// @f4 0x14021c830
namespace f4m_14021c830 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_14021c830(void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14021c830

// @f4 0x14021c880
namespace f4m_14021c880 {
class TESForm;
class FormEntryArray;

struct FormEntry14021c880 {
    TESForm* form;
};

struct FormTypeCollector14021c880 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry14021c880* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14021c880(FormTypeCollector14021c880* collector, const FormEntry14021c880& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14021c880

// @f4 0x14021c8c0
namespace f4m_14021c8c0 {
void FUN_1400115b0(void* apArg1);

int FUN_14021c8c0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14021c8c0

// @f4 0x14021c940
namespace f4m_14021c940 {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool FUN_1401fec90(void* instance, void* payload);
extern int FUN_1401ff200(void* context, ObjectReference* reference);
extern const void* DAT_1458e0af0;

int FUN_14021c940(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == DAT_1458e0af0 &&
          FUN_1401fec90(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return FUN_1401ff200(state->context, reference);
        return 1;
    }
    return FUN_1401ff200(state->context, reference);
}
}   // namespace f4m_14021c940

// @f4 0x14021c9c0
namespace f4m_14021c9c0 {
struct TrackedObject_14021c9c0
{
    uint64_t unk00;                    
    uint64_t unk08;                    
    void* unk10;                       
};

struct SourceHandle_14021c9c0
{
    TrackedObject_14021c9c0* object;   
};

struct ResultSlot_14021c9c0
{
    uint8_t* target;                   
};

struct ResultHolder_14021c9c0
{
    ResultSlot_14021c9c0* slot;        
};

extern void* DAT_1458d5470;

extern "C" uint8_t FUN_1401fc4e0(SourceHandle_14021c9c0* handle);

int FUN_14021c9c0(ResultHolder_14021c9c0* resultHolder, SourceHandle_14021c9c0* handle)
{
    TrackedObject_14021c9c0* object = handle->object;
    if (object->unk10 == DAT_1458d5470) {
        ResultSlot_14021c9c0* slot = resultHolder->slot;
        uint32_t compared = FUN_1401fc4e0(handle);
        *slot->target = static_cast<uint8_t>(compared);
        return *slot->target == 0;
    }
    return 1;
}
}   // namespace f4m_14021c9c0

// @f4 0x14021ca30
namespace f4m_14021ca30 {
// addr: 0x14021ca30
// src: reasoned predicate callback with two captured references

struct Item_14021ca30 {
    void* vtable;
    void* type;
    char key[8];
};

struct Closure_14021ca30 {
    void** filter;
    bool** result;
};

extern void* DAT_1458e0b00;
extern bool FUN_1401fec90(void* filter, void* key);
extern bool FUN_1401fc4e0(Item_14021ca30** item);

uint32_t FUN_14021ca30(Closure_14021ca30* self, Item_14021ca30** item)
{
    void* filter = *self->filter;
    if ((filter && (*item)->type == DAT_1458e0b00 && FUN_1401fec90(filter, (*item)->key)) || !*self->filter) {
        bool** result = self->result;
        **result = FUN_1401fc4e0(item);
        return **result == 0;
    }
    return 1;
}
}   // namespace f4m_14021ca30

// @f4 0x14021cb10
namespace f4m_14021cb10 {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool FUN_1401fec90(void* instance, void* payload);
extern int FUN_1401ff750(void* context, ObjectReference* reference);
extern const void* DAT_1458e0b10;

int FUN_14021cb10(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == DAT_1458e0b10 &&
          FUN_1401fec90(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return FUN_1401ff750(state->context, reference);
        return 1;
    }
    return FUN_1401ff750(state->context, reference);
}
}   // namespace f4m_14021cb10

// @f4 0x14021cbe0
namespace f4m_14021cbe0 {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool FUN_1401fec90(void* instance, void* payload);
extern int FUN_1401ff910(void* context, ObjectReference* reference);
extern const void* DAT_1458e0b20;

int FUN_14021cbe0(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == DAT_1458e0b20 &&
          FUN_1401fec90(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return FUN_1401ff910(state->context, reference);
        return 1;
    }
    return FUN_1401ff910(state->context, reference);
}
}   // namespace f4m_14021cbe0

// @f4 0x14021ccb0
namespace f4m_14021ccb0 {
struct Filter;
struct Collector;
struct KindTag;

// Item visited by the collector: kind tag at 0x08, payload at 0x10.
struct VisitedItem
{
    void* unk00;
    KindTag* kind;        // 0x08
    uint8_t payload[8];   // 0x10
};

extern KindTag* DAT_1458e0b30;

bool FUN_1401fec90(Filter* filter, uint8_t* payload);
uint32_t FUN_1402001f0(Collector* collector, VisitedItem** item);

// Callback state: the optional filter and the collector.
struct FilteredCollect
{
    Filter** filter;       // 0x00
    Collector* collector;  // 0x08

    uint32_t FUN_14021ccb0(VisitedItem** item);
};

// Collects the item when there is no filter, or when the filter accepts an item of the filtered kind; 1 continues.
uint32_t FilteredCollect::FUN_14021ccb0(VisitedItem** item)
{
    if ((*filter && (*item)->kind == DAT_1458e0b30 && FUN_1401fec90(*filter, (*item)->payload)) || !*filter)
        return FUN_1402001f0(collector, item);
    return 1;
}
}   // namespace f4m_14021ccb0

// @f4 0x14021cd80
namespace f4m_14021cd80 {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool FUN_1401fec90(void* instance, void* payload);
extern int FUN_140200590(void* context, ObjectReference* reference);
extern const void* DAT_1458e0b40;

int FUN_14021cd80(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == DAT_1458e0b40 &&
          FUN_1401fec90(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return FUN_140200590(state->context, reference);
        return 1;
    }
    return FUN_140200590(state->context, reference);
}
}   // namespace f4m_14021cd80

// @f4 0x14021ce00
namespace f4m_14021ce00 {
struct Inner_14021ce00 { char pad[0x10]; void* type; };
struct Item_14021ce00 { Inner_14021ce00* inner; };
struct Owner_14021ce00 { char* base; };

extern void* DAT_1458d5470;
bool FUN_1401fc4e0(Item_14021ce00* item);
void FUN_1401c8070(void* dst, Item_14021ce00* item);

struct Lambda_14021ce00 {
    Owner_14021ce00* owner;
    int FUN_14021ce00(Item_14021ce00* item);
};

int Lambda_14021ce00::FUN_14021ce00(Item_14021ce00* item)
{
    if (item->inner->type == DAT_1458d5470) {
        Owner_14021ce00* o = owner;
        if (FUN_1401fc4e0(item)) {
            FUN_1401c8070(o->base + 0x38, item);
        }
    }
    return 1;
}
}   // namespace f4m_14021ce00

// @f4 0x14021ce80
namespace f4m_14021ce80 {
extern "C" bool FUN_1401fec90(void* a, void* b);
extern "C" bool FUN_1401fc4e0(void* a);
extern "C" void FUN_1401c8070(void* a, void* b);
extern "C" void* DAT_1458e0c10;

struct Cls_14021ce80 {
    void** unk00;
    uint8_t* unk08;
};

extern "C" int FUN_14021ce80(Cls_14021ce80* self, void** arg)
{
    void* rcx = *self->unk00;
    if (rcx != nullptr) {
        void* rdx = *arg;
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdx) + 8) == DAT_1458e0c10) {
            if (FUN_1401fec90(rcx, reinterpret_cast<uint8_t*>(rdx) + 0x10)) {
                goto label_41;
            }
        }
    }
    if (*self->unk00 != nullptr) {
        goto label_60;
    }
label_41:
    {
        uint8_t* rbx = self->unk08;
        if (FUN_1401fc4e0(arg)) {
            void* rcx2 = *reinterpret_cast<void**>(rbx);
            FUN_1401c8070(reinterpret_cast<uint8_t*>(rcx2) + 0x38, arg);
        }
    }
label_60:
    return 1;
}
}   // namespace f4m_14021ce80
