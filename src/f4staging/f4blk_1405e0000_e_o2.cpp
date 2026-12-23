// src/f4staging/f4blk_1405e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <atomic>

// @f4 0x1405ee010
namespace f4m_1405ee010 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void FUN_140362210(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* FUN_1405ee010(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_140362210(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_1405ee010

// @f4 0x1405ee040
namespace f4m_1405ee040 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The reference IDs of a location.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSLocationReferenceIDArray {
public:
    BGSLocationReferenceIDArray();

    uint64_t unknown00;
    BSTArray ids;
};

// src: modding community (Buffout 4 PDB)
BGSLocationReferenceIDArray::BGSLocationReferenceIDArray()
{
}
}   // namespace f4m_1405ee040

// @f4 0x1405ee070
namespace f4m_1405ee070 {
extern const unsigned char DAT_142cbba78[];

extern "C" void FUN_14072a720(void* paramData);

struct ConditionCheckParams {
    unsigned char data[0x68];
};

struct CheckRefAgainstConditionsFunc {
    const void* vtable;                 // 0x00
    ConditionCheckParams ParamData;     // 0x08
    void* pGoodDataArray;               // 0x70
    void* pTimer;                       // 0x78
    void* pConditions;                  // 0x80
    void* pTimeOutRef;                  // 0x88
    unsigned int uiTimeOutID;           // 0x90
    bool bAllowDead;                    // 0x94
    bool bAllowDisabled;                // 0x95
    bool bAllowReserved;                // 0x96
    bool bAllowDestroyed;               // 0x97
    bool bContinued;                    // 0x98
};

// src: PDB 1.10.155 -- CheckRefAgainstConditionsFunc constructor
CheckRefAgainstConditionsFunc* FUN_1405ee070(CheckRefAgainstConditionsFunc* self)
{
    self->vtable = DAT_142cbba78;
    FUN_14072a720(&self->ParamData);
    self->pGoodDataArray = nullptr;
    self->pTimer = nullptr;
    self->pConditions = nullptr;
    self->pTimeOutRef = nullptr;
    self->uiTimeOutID = 0;
    self->bAllowDead = false;
    self->bAllowDisabled = false;
    self->bAllowReserved = false;
    self->bAllowDestroyed = false;
    self->bContinued = false;
    return self;
}
}   // namespace f4m_1405ee070

// @f4 0x1405ee1c0
namespace f4m_1405ee1c0 {
struct ConditionTarget;

struct FindRefConditionalStateData
{
    void* vftable;
    ConditionTarget* target;
    uint8_t pad[0x60];
    void* m70;
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    uint8_t m98;
    uint8_t pad99[0x7];
    BSTArrayHeapAllocator allocator1;
    uint8_t padb0[8];
    BSTArrayHeapAllocator allocator2;
    uint8_t padc8[0x8];
    void* md0;
    int32_t md8;
};

extern "C" unsigned char DAT_142cbba78[];
extern "C" void FUN_14072a720(ConditionTarget*);
extern "C" void FUN_141b10d00(void*);
extern "C" void FUN_141b10fd0(void*);

void* FUN_1405ee1c0(FindRefConditionalStateData* self)
{
    void* zero = 0;
    BSTArrayHeapAllocator* allocator1;
    BSTArrayHeapAllocator* allocator2;

    ((void**)&self->vftable)[0] = DAT_142cbba78;
    FUN_14072a720((ConditionTarget *)(&self->target));

    allocator1 = &self->allocator1;
    allocator2 = &self->allocator2;

    self->m70 = zero;
    self->m78 = zero;
    self->m80 = zero;
    self->m88 = zero;
    self->m90 = zero;
    self->m98 = (uint8_t)zero;

    FUN_141b10fd0(allocator1);
    FUN_141b10d00((uint8_t*)allocator1 + 0x10);
    FUN_141b10fd0(allocator2);
    FUN_141b10d00((uint8_t*)allocator2 + 0x10);

    self->md0 = zero;
    self->md8 = (int32_t)zero;
    self->m70 = allocator1;
    return self;
}
}   // namespace f4m_1405ee1c0

// @f4 0x1405ee2e0
namespace f4m_1405ee2e0 {
uint8_t* InitializeFields0And8And10And18And20And28And30And64And38And40And48And50And58And60(uint8_t* fields) throw();

struct RefHolder_1405ee2e0
{
    virtual void Dummy0();
    virtual void Destroy() throw();
    volatile long refCount;
};

struct Held_1405ee2e0
{
    uint8_t pad[0x20];
    RefHolder_1405ee2e0 holder;     // 0x20
    uint8_t pad2[0xd0];
    void* field100;
};

struct Held2_1405ee2e0
{
    uint8_t pad[0x100];
    void* field100;
};

Held_1405ee2e0* FUN_1405dd1d0() throw();
void FUN_140090390(void* a, void* b) throw();
void FUN_14072a820(void* a, void* b) throw();

struct Obj_1405ee2e0
{
    void* a;                        // 0x00
    void* b;                        // 0x08
    void* d;                        // 0x10
    void* c;                        // 0x18
    Held_1405ee2e0* held;           // 0x20
    uint8_t fields[0x40];           // 0x28
};

Obj_1405ee2e0* FUN_1405ee2e0(Obj_1405ee2e0* self, void* a, void* b, void* c, void* d)
{
    Held_1405ee2e0** h = &self->held;
    self->a = a;
    self->b = b;
    self->c = c;
    self->d = d;
    *h = 0;
    InitializeFields0And8And10And18And20And28And30And64And38And40And48And50And58And60(self->fields);
    Held_1405ee2e0* n = FUN_1405dd1d0();
    Held_1405ee2e0* old = self->held;
    if (old != n)
    {
        if (n)
            _InterlockedIncrement(&n->holder.refCount);
        self->held = n;
        if (old)
        {
            RefHolder_1405ee2e0* h = &old->holder;
            if (((_InterlockedExchangeAdd(&h->refCount, -1) - 1) & 0x3ff) == 0)
                h->Destroy();
        }
    }
    FUN_140090390(self->held->field100, self->c);
    *(void**)self->fields = self->held;
    FUN_14072a820(self->fields, self->d);
    return self;
}
}   // namespace f4m_1405ee2e0

// @f4 0x1405ee640
namespace f4m_1405ee640 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace  {
// Condition results shared between checks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SharedConditionCache {
public:
    SharedConditionCache();

    uint64_t unknown00;
    BSTArray results;
    BSTArray forms;
};

// src: modding community (Buffout 4 PDB)
SharedConditionCache::SharedConditionCache()
{
}
}
}   // namespace f4m_1405ee640

// @f4 0x1405ee6d0
namespace f4m_1405ee6d0 {
struct TESQuest;  // TESQuest
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESQuest*, BSScrapArrayAllocator>
struct TESQuestPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1405ee6d0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESQuestPtrArrayScrap::FUN_1405ee6d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1405ee6d0

// @f4 0x1405ee700
namespace f4m_1405ee700 {
struct TESCondition;  // TESCondition
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESCondition*, BSScrapArrayAllocator>
struct TESConditionPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1405ee700();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESConditionPtrArrayScrap::FUN_1405ee700()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1405ee700

// @f4 0x1405ee730
namespace f4m_1405ee730 {
struct Anonymous_namespace_SharedConditionCache;  // `anonymous_namespace'::SharedConditionCache
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::SharedConditionCache*, BSTArrayHeapAllocator>
struct Anonymous_namespace_SharedConditionCachePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405ee730();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_SharedConditionCachePtrArray::FUN_1405ee730()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405ee730

// @f4 0x1405ee770
namespace f4m_1405ee770 {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405ee770();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkQuestStatus_EventPtrArray::FUN_1405ee770()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405ee770

// @f4 0x1405ee7b0
namespace f4m_1405ee7b0 {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405ee7b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESQuestEvent_EventPtrArray::FUN_1405ee7b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405ee7b0

// @f4 0x1405ee7f0
namespace f4m_1405ee7f0 {
struct BGSQuestInstanceText;  // BGSQuestInstanceText
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator>
struct BGSQuestInstanceTextPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405ee7f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQuestInstanceTextPtrArray::FUN_1405ee7f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405ee7f0

// @f4 0x1405ee830
namespace f4m_1405ee830 {
struct BGSQuestObjective;  // BGSQuestObjective
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>
struct BGSQuestObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405ee830();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQuestObjectivePtrArray::FUN_1405ee830()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405ee830

// @f4 0x1405ee870
namespace f4m_1405ee870 {
struct BGSScene;  // BGSScene
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSScene*, BSTArrayHeapAllocator>
struct BGSScenePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405ee870();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSScenePtrArray::FUN_1405ee870()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405ee870

// @f4 0x1405ee8b0
namespace f4m_1405ee8b0 {
struct TESGlobal;  // TESGlobal
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESGlobal*, BSTArrayHeapAllocator>
struct TESGlobalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405ee8b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESGlobalPtrArray::FUN_1405ee8b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405ee8b0

// @f4 0x1405ee8f0
namespace f4m_1405ee8f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1405ee8f0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1405ee8f0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1405ee8f0

// @f4 0x1405ee920
namespace f4m_1405ee920 {
struct TESQuestStage;  // TESQuestStage
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>
struct TESQuestStagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405ee920();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestStagePtrArray::FUN_1405ee920()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405ee920

// @f4 0x1405ee960
namespace f4m_1405ee960 {
struct TESTopic;  // TESTopic
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESTopic*, BSTArrayHeapAllocator>
struct TESTopicPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405ee960();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESTopicPtrArray::FUN_1405ee960()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405ee960

// @f4 0x1405ee9a0
namespace f4m_1405ee9a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1405ee9a0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1405ee9a0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1405ee9a0

// @f4 0x1405ee9d0
namespace f4m_1405ee9d0 {
struct BSTTupleTESFileUint;  // BSTTuple<TESFile*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESFile*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFileUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405ee9d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESFileUintArray::FUN_1405ee9d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405ee9d0

// @f4 0x1405eea10
namespace f4m_1405eea10 {
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();

struct StoredArray_1405eea10
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_1405eea10() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

struct Element_1405eea10
{
    uint64_t key;                       // 0x00
    StoredArray_1405eea10 array;        // 0x08
};

struct Table_1405eea10
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void FUN_1405eea10();
};

void Table_1405eea10::FUN_1405eea10()
{
    Element_1405eea10* data = (Element_1405eea10*)allocator.data;
    if (data)
    {
        uint32_t n = entries.size;
        if (n)
        {
            Element_1405eea10* e = data;
            uint64_t i = n;
            do
            {
                e->array.~StoredArray_1405eea10();
                ++e;
            } while (--i);
        }
        allocator.Deallocate();
        entries.size = 0;
    }
    FUN_141b10fc0(&entries);
    FUN_141b11250(&allocator);
}
}   // namespace f4m_1405eea10

// @f4 0x1405eeaa0
namespace f4m_1405eeaa0 {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405eeaa0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_UNLOADED_NPC_DATAArray::FUN_1405eeaa0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405eeaa0

// @f4 0x1405eeae0
namespace f4m_1405eeae0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_1405eeae0();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_1405eeae0()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1405eeae0

// @f4 0x1405eeb20
namespace f4m_1405eeb20 {
// src: PC_PDB_2019 0x1405eeb20
// BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>,1>, BSTArrayHeapAllocator>::~BSTArray()
// (Shared/TESForms/Character/TESQuest.cpp): destroys the inner handle arrays, frees the heap block, then the
// BSTArrayBase and BSTArrayHeapAllocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template class BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator>;
}   // namespace f4m_1405eeb20

// @f4 0x1405eed50
namespace f4m_1405eed50 {
struct Node_1405eed50 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1405eed50* next;
    };
    uint32_t count;
};

struct Tree_1405eed50;
extern "C" void FUN_1405e5fa0(Tree_1405eed50* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_1405eed50* self, void* node);
extern "C" void FUN_141b13890(Tree_1405eed50* self);

struct Tree_1405eed50 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1405eed50* root;
    Node_1405eed50* freeList;

    void FUN_1405eed50();
};

void Tree_1405eed50::FUN_1405eed50() {
    Node_1405eed50* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_1405e5fa0(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_1405e5fa0(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1405eed50* cur = freeList; cur != nullptr; ) {
        Node_1405eed50* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_1405eed50

// @f4 0x1405eee30
namespace f4m_1405eee30 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_1405eee30();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_1405eee30()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_1405eee30

// @f4 0x1405eeed0
namespace f4m_1405eeed0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_1405eeed0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_1405eeed0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_1405eeed0

// @f4 0x1405eefc0
namespace f4m_1405eefc0 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_1405eefc0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_1405eefc0
