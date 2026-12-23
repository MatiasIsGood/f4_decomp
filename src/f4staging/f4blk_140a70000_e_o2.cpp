// src/f4staging/f4blk_140a70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a7e000
namespace f4m_140a7e000 {
extern void* DAT_145a65380;
extern const void* const DAT_142c4b900[];
void FUN_140a7d350(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingVATSCritAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingVATSCritAnim(void* object, uint32_t flags) {
    FUN_140a7d350(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65380 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a7e000

// @f4 0x140a7e070
namespace f4m_140a7e070 {
extern void* DAT_145a65388;
extern const void* const DAT_142c4b900[];
void FUN_140a7d3f0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingDialogueSpeechChallengeAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingDialogueSpeechChallengeAnim(void* object, uint32_t flags) {
    FUN_140a7d3f0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65388 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a7e070

// @f4 0x140a7e0e0
namespace f4m_140a7e0e0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a65378;

struct EventSource140a7e0e0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a7e0e0* FUN_140a7e0e0(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a7d490(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a7e0e0* EventSource140a7e0e0::FUN_140a7e0e0(uint32_t flags)
{
    FUN_140a7d490(source);
    vftable = DAT_142c4b900;
    DAT_145a65378 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a7e0e0

// @f4 0x140a7e150
namespace f4m_140a7e150 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a7ad60(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a7e150(void* apArg1, int apArg2)
{
    FUN_140a7ad60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a7e150

// @f4 0x140a7e1b0
namespace f4m_140a7e1b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a7e1b0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a7e1b0

// @f4 0x140a7e210
namespace f4m_140a7e210 {
struct ArrayItem;

// A BSTArray of 8-byte items on the heap allocator.
struct ItemPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t FUN_140a7e210(ArrayItem* const& item);
};

// Appends a copy of item to the end of the array and returns its index (0xFFFFFFFF when it could not grow).
uint32_t ItemPointerArray::FUN_140a7e210(ArrayItem* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(ArrayItem*));
    if (index != 0xFFFFFFFF)
    {
        new (static_cast<ArrayItem**>(data) + index) ArrayItem*(item);
    }
    return index;
}
}   // namespace f4m_140a7e210

// @f4 0x140a7e270
namespace f4m_140a7e270 {
// The array object: the heap block first, then the element count.
struct BSTArrayObject {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one 8-byte element, returning its index or the failure value of AddUninitialized.
uint32_t FUN_140a7e270(BSTArrayObject* self, const uint64_t* item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    uint32_t index = self->base.AddUninitialized(functor, self->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        uint64_t* slot = static_cast<uint64_t*>(self->allocator.data) + index;
        if (slot) {
            *slot = *item;
        }
    }
    return index;
}
}   // namespace f4m_140a7e270

// @f4 0x140a7e2d0
namespace f4m_140a7e2d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a7e2d0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a7e2d0

// @f4 0x140a7e330
namespace f4m_140a7e330 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a7e330(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a7e330

// @f4 0x140a7e390
namespace f4m_140a7e390 {
extern "C" void* FUN_140a80bc0(void* self);
extern "C" void FUN_141b41d70(void* self, const void* other);

struct Cls_140a7e390 {
    uint8_t unk00[0x30];
    uint32_t unk30;
};

struct Node_140a7e390 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
};

extern "C" uint32_t FUN_140a7e390(Cls_140a7e390* self, const Node_140a7e390* src)
{
    Node_140a7e390* node = static_cast<Node_140a7e390*>(FUN_140a80bc0(self));
    if (node != nullptr) {
        FUN_141b41d70(node, src);
        node->unk08 = src->unk08;
        node->unk10 = src->unk10;
        node->unk11 = src->unk11;
        node->unk12 = src->unk12;
    }
    return self->unk30 - 1;
}
}   // namespace f4m_140a7e390

// @f4 0x140a7e400
namespace f4m_140a7e400 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDPerkVaultBoyDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDPerkVaultBoyData*));
}
}   // namespace f4m_140a7e400

// @f4 0x140a7e440
namespace f4m_140a7e440 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*));
}
}   // namespace f4m_140a7e440

// @f4 0x140a7e480
namespace f4m_140a7e480 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*));
}
}   // namespace f4m_140a7e480

// @f4 0x140a7e4c0
namespace f4m_140a7e4c0 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingDialogueSpeechChallengeAnim*));
}
}   // namespace f4m_140a7e4c0

// @f4 0x140a7e500
namespace f4m_140a7e500 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingVATSCritAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingVATSCritAnim*));
}
}   // namespace f4m_140a7e500

// @f4 0x140a7e540
namespace f4m_140a7e540 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Opt_a7e540 {
    uint64_t str;
    uint64_t unk08;
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t unk13[5];
    uint8_t has;
    uint8_t unk19[7];
};

struct Mgr_a7e540 {
    uint8_t unk00[0x10];
    uint8_t sub10[8];
};

struct Obj_a7e540 {
    uint8_t unk00[8];
    uint64_t str;
    uint64_t unk10;
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t unk1b[5];
    uint8_t has;
    uint8_t unk21[7];
    BSSpinLock lock;
};

extern Mgr_a7e540* DAT_145a65198;
extern uint8_t DAT_145a65220;
extern uint8_t* DAT_1458cec18;

extern "C" void __fastcall FUN_141b41d70(uint64_t* dst, uint64_t* src);
extern "C" void __fastcall FUN_141b41e60(uint64_t* s);
extern "C" Mgr_a7e540* __fastcall FUN_140a77f90(void* p1, void* p2);
extern "C" void __fastcall FUN_140a7f760(void* sub, Opt_a7e540* opt);

void __fastcall target_140a7e540(Obj_a7e540* self) {
    LockGuard guard(&self->lock);
    if (self->has) {
        Opt_a7e540 opt;
        opt.has = 0;
        FUN_141b41d70(&opt.str, &self->str);
        opt.unk08 = self->unk10;
        opt.has = 1;
        opt.b0 = self->b0;
        opt.b1 = self->b1;
        opt.b2 = self->b2;
        Mgr_a7e540* mgr = DAT_145a65198;
        if (!mgr) {
            mgr = FUN_140a77f90(&DAT_145a65220, DAT_1458cec18 + 0x10);
            DAT_145a65198 = mgr;
        }
        FUN_140a7f760(mgr->sub10, &opt);
        if (opt.has) {
            FUN_141b41e60(&opt.str);
        }
    } else {
        Opt_a7e540 opt2;
        opt2.has = 0;
        Mgr_a7e540* mgr = DAT_145a65198;
        if (!mgr) {
            mgr = FUN_140a77f90(&DAT_145a65220, DAT_1458cec18 + 0x10);
            DAT_145a65198 = mgr;
        }
        FUN_140a7f760(mgr->sub10, &opt2);
        if (opt2.has) {
            FUN_141b41e60(&opt2.str);
        }
    }
}
}   // namespace f4m_140a7e540

// @f4 0x140a7e670
namespace f4m_140a7e670 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a7e670

// @f4 0x140a7e6a0
namespace f4m_140a7e6a0 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a7e6a0

// @f4 0x140a7e6d0
namespace f4m_140a7e6d0 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a7e6d0

// @f4 0x140a7e700
namespace f4m_140a7e700 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a7e700

// @f4 0x140a7e730
namespace f4m_140a7e730 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingVATSCritAnimPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a7e730

// @f4 0x140a7e760
namespace f4m_140a7e760 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a7e760 {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage_140a7e760 {
    QueueElem_140a7e760 items[32];
    QueuePage_140a7e760* next;
};

struct PagedQueue_140a7e760 {
    QueuePage_140a7e760* headPage;
    QueuePage_140a7e760** tailNextPtr;
    QueuePage_140a7e760* tailPage;
    QueuePage_140a7e760* freePages;
    QueueElem_140a7e760* writePtr;
    QueueElem_140a7e760* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140a7e760* queue, QueuePage_140a7e760* page);

inline void PagedQueue_140a7e760::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a7e760* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear BSFixedString-keyed paged queue entries and optionally release page pool)
void ClearPagedQueue_140a7e760(PagedQueue_140a7e760* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a7e760();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140a7e760* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140a7e760

// @f4 0x140a7e8a0
namespace f4m_140a7e8a0 {
// A queued entry (0x18 bytes) whose first member is a BSFixedString.
struct QueueEntry_140a7e8a0
{
    const char* name;           // 0x00
    char pad08[0x18 - 0x8];
};

// BSFixedString destructor.
void FUN_141b41e60(QueueEntry_140a7e8a0* entry) throw();

// A queue that reads entries out of fixed blocks of 32.
class EntryQueue_140a7e8a0
{
public:
    void FUN_140a7e8a0(bool flag);

    QueueEntry_140a7e8a0* block;    // 0x00
    char pad08[0x28 - 0x8];
    QueueEntry_140a7e8a0* front;    // 0x28
    uint32_t count;                 // 0x30
};

void FUN_140a80b40(EntryQueue_140a7e8a0* queue, bool flag);

// Pops the front entry, moving to the next block when this one is used up.
void EntryQueue_140a7e8a0::FUN_140a7e8a0(bool flag)
{
    FUN_141b41e60(front);
    ++front;
    if (front >= block + 32)
        FUN_140a80b40(this, flag);
    --count;
}
}   // namespace f4m_140a7e8a0

// @f4 0x140a7e8f0
namespace f4m_140a7e8f0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void FUN_141b41e60(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x18 bytes): destroying it releases what it holds.
struct KeptSourceValue_18_141b41e60 {
    ~KeptSourceValue_18_141b41e60() { FUN_141b41e60(this); }

    char unk[0x18];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x20) under its spin lock at +0x28.
struct LockedValueSource_28_20 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_18_141b41e60> value;  // 8
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

void FUN_140a7e540(LockedValueSource_28_20* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void FUN_140a7e8f0(LockedValueSource_28_20* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    FUN_140a7e540(source);
}
}   // namespace f4m_140a7e8f0

// @f4 0x140a7ea10
namespace f4m_140a7ea10 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool FUN_140a7ea10(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a7ea10

// @f4 0x140a7ea90
namespace f4m_140a7ea90 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool FUN_140a7ea90(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a7ea90

// @f4 0x140a7eb10
namespace f4m_140a7eb10 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool FUN_140a7eb10(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a7eb10

// @f4 0x140a7eb90
namespace f4m_140a7eb90 {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoyData {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoyData* g_145a65370;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSingleton::KillSDM()
{
    if (g_145a65370) {
        g_145a65370->~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
        g_145a65370 = nullptr;
    }
}
}   // namespace f4m_140a7eb90

// @f4 0x140a7ebc0
namespace f4m_140a7ebc0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim* g_145a65390;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSingleton::KillSDM()
{
    if (g_145a65390) {
        g_145a65390->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
        g_145a65390 = nullptr;
    }
}
}   // namespace f4m_140a7ebc0

// @f4 0x140a7ebf0
namespace f4m_140a7ebf0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim* g_145a65380;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSingleton::KillSDM()
{
    if (g_145a65380) {
        g_145a65380->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
        g_145a65380 = nullptr;
    }
}
}   // namespace f4m_140a7ebf0

// @f4 0x140a7ec20
namespace f4m_140a7ec20 {
// BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim* g_145a65388;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSingleton::KillSDM()
{
    if (g_145a65388) {
        g_145a65388->~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
        g_145a65388 = nullptr;
    }
}
}   // namespace f4m_140a7ec20

// @f4 0x140a7ec50
namespace f4m_140a7ec50 {
// BSTGlobalEvent::EventSource<ShowingVATSCritAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceShowingVATSCritAnim* g_145a65378;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingVATSCritAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingVATSCritAnimSingleton::KillSDM()
{
    if (g_145a65378) {
        g_145a65378->~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
        g_145a65378 = nullptr;
    }
}
}   // namespace f4m_140a7ec50

// @f4 0x140a7ec80
namespace f4m_140a7ec80 {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoyData {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoyData* g_145a65370;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>>>>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSDMBase::KillSDM()
{
    if (g_145a65370) {
        g_145a65370->~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
        g_145a65370 = nullptr;
    }
}
}   // namespace f4m_140a7ec80

// @f4 0x140a7ecb0
namespace f4m_140a7ecb0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim* g_145a65390;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSDMBase::KillSDM()
{
    if (g_145a65390) {
        g_145a65390->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
        g_145a65390 = nullptr;
    }
}
}   // namespace f4m_140a7ecb0

// @f4 0x140a7ece0
namespace f4m_140a7ece0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim* g_145a65380;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSDMBase::KillSDM()
{
    if (g_145a65380) {
        g_145a65380->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
        g_145a65380 = nullptr;
    }
}
}   // namespace f4m_140a7ece0

// @f4 0x140a7ed10
namespace f4m_140a7ed10 {
// BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim* g_145a65388;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>>>>
struct BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSDMBase::KillSDM()
{
    if (g_145a65388) {
        g_145a65388->~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
        g_145a65388 = nullptr;
    }
}
}   // namespace f4m_140a7ed10

// @f4 0x140a7ed40
namespace f4m_140a7ed40 {
// BSTGlobalEvent::EventSource<ShowingVATSCritAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceShowingVATSCritAnim* g_145a65378;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>>>>
struct BSTGlobalEvent_EventSourceShowingVATSCritAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingVATSCritAnimSDMBase::KillSDM()
{
    if (g_145a65378) {
        g_145a65378->~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
        g_145a65378 = nullptr;
    }
}
}   // namespace f4m_140a7ed40

// @f4 0x140a7ed70
namespace f4m_140a7ed70 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDPerkVaultBoyData*));
}
}   // namespace f4m_140a7ed70

// @f4 0x140a7eda0
namespace f4m_140a7eda0 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*));
}
}   // namespace f4m_140a7eda0

// @f4 0x140a7edd0
namespace f4m_140a7edd0 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*));
}
}   // namespace f4m_140a7edd0

// @f4 0x140a7ee00
namespace f4m_140a7ee00 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkShowingDialogueSpeechChallengeAnim*));
}
}   // namespace f4m_140a7ee00

// @f4 0x140a7ee30
namespace f4m_140a7ee30 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingVATSCritAnimPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkShowingVATSCritAnim*));
}
}   // namespace f4m_140a7ee30

// @f4 0x140a7ee60
namespace f4m_140a7ee60 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a7ee60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a7ee60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a7ee60;
class Unknown140a7ee60;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a7ee60 {
public:
    virtual ~UnknownSink140a7ee60();
    virtual int ProcessEvent(const UnknownEvent140a7ee60* event, Unknown140a7ee60* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a7ee60 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a7ee60*> sinks;
    BSTArray<UnknownSink140a7ee60*> pendingRegisters;
    BSTArray<UnknownSink140a7ee60*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a7ee60(const UnknownEvent140a7ee60* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a7ee60::FUN_140a7ee60(const UnknownEvent140a7ee60* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a7ee60
