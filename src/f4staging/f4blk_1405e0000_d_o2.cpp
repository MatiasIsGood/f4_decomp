// src/f4staging/f4blk_1405e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x1405ed0e0
namespace f4m_1405ed0e0 {
// Layouts from the 1.10.155 PDB (data\pdb155_types.h).  // src: PDB 1.10.155

struct TESFileContainer
{
    const void* pArray;
};

struct __declspec(align(8)) TESForm
{
    void* __vftable;                  // BaseFormComponent
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned __int16 sInGameFormFlags;
    unsigned __int8 cFormType;
};

struct BSFixedStringCS
{
    const char* data;
};

struct __declspec(align(8)) TESFullName
{
    void* __vftable;                  // BaseFormComponent
    BSFixedStringCS strFullName;
};

struct DIALOGUE_DATA
{
    unsigned int uiFlags;
};

struct TESTopicInfo : TESForm
{
    void* pParentTopic;
    void* pResetGlobal;
    void* pDataInfo;
};

struct __declspec(align(8)) TESTopic
{
    TESForm form;
    TESFullName fullName;
    DIALOGUE_DATA m_Data;
    unsigned int m_uiPriorityAndJournalIndex;
    void* pOwnerBranch;
    void* pOwnerQuest;
    void* pSubtypeKeyword;
    TESTopicInfo** pTopicInfosA;
    void* pInfoTree;
    unsigned int uiNumTopicInfos;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
    kDelete = 2
};
}

extern unsigned __int64 DAT_145a73360;
void FUN_140cdc660(unsigned __int64 saveLoadGame, TESTopicInfo* info);

// The visitor used by TESQuest::LoadAllChildData.
struct LoadTopicInfoVisitor
{
    BSContainer::ForEachResult operator()(TESTopicInfo* info) const
    {
        FUN_140cdc660(DAT_145a73360, info);
        info->iFormFlags &= ~0x200000u;
        return BSContainer::kContinue;
    }
};

static bool HasMoreTopicInfos(const TESTopic* topic, unsigned int i)
{
    const unsigned int count = topic->uiNumTopicInfos;
    if (i >= count)
        return false;
    return true;
}

// TESTopic::VisitTopicInfos<lambda>  // src: PC_PDB_2019 0x1405ed0e0
BSContainer::ForEachResult FUN_1405ed0e0(TESTopic* topic, const LoadTopicInfoVisitor& arFunc)
{
    for (unsigned int i = 0; HasMoreTopicInfos(topic, i); ++i)
    {
        if (arFunc(topic->pTopicInfosA[i]) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1405ed0e0

// @f4 0x1405ed130
namespace f4m_1405ed130 {
struct FormLoadManager;

struct LoadableForm
{
    void* dispatchTable;
    void* sourceFiles;
    uint32_t flags;
};

extern FormLoadManager* DAT_145a73360;
bool FUN_140cdc660(FormLoadManager* manager, LoadableForm* form);

struct FormCollection
{
    LoadableForm** forms;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    bool Get(uint32_t index, LoadableForm*& form) const
    {
        if (index >= count)
            return false;
        form = forms[index];
        return true;
    }
};

struct FormGroup
{
    uint8_t groupState[0x50];
    FormCollection forms;

    int32_t FUN_1405ed130();
};

int32_t FormGroup::FUN_1405ed130()
{
    const uint32_t pendingLoad = 0x00200000;
    uint32_t index = 0;
    LoadableForm* form;
    while (forms.Get(index, form))
    {
        FUN_140cdc660(DAT_145a73360, form);
        form->flags &= ~pendingLoad;
        ++index;
    }
    return 1;
}
}   // namespace f4m_1405ed130

// @f4 0x1405ed180
namespace f4m_1405ed180 {

class TESForm;

class BGSSaveLoadGame {
public:
    void UnloadForm(TESForm* form, bool flag);
};

extern BGSSaveLoadGame* DAT_145a73360;

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct TESTopic {
    char pad00[0x50];
    TESForm** topicInfos;
    char pad58[0x08];
    uint32_t numTopicInfos;
};

struct UnloadTopicInfoFunctor {
    BSContainer::ForEachResult operator()(TESForm* form) const
    {
        DAT_145a73360->UnloadForm(form, false);
        return BSContainer::kContinue;
    }
};

BSContainer::ForEachResult FUN_1405ed180(const TESTopic* self, const UnloadTopicInfoFunctor& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < self->numTopicInfos; ++i) {
        eResult = arFunc(self->topicInfos[i]);
    }
    return eResult;
}

}   // namespace f4m_1405ed180

// @f4 0x1405ed210
namespace f4m_1405ed210 {
class BGSLocation;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSLocation*>: a BSTArray<BGSLocation*, BSScrapArrayAllocator>.
class BGSLocationPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSLocationPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSLocationPtrScrapArray* BGSLocationPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BGSLocation*));
    return this;
}
}   // namespace f4m_1405ed210

// @f4 0x1405ed280
namespace f4m_1405ed280 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405ed280 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1405ed280* FUN_1405ed280();
};

extern void FUN_141b10d00(void*);

Cls1405ed280* Cls1405ed280::FUN_1405ed280()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1405ed280

// @f4 0x1405ed2b0
namespace f4m_1405ed2b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405ed2b0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1405ed2b0* FUN_1405ed2b0();
};

extern void FUN_141b10d00(void*);

Cls1405ed2b0* Cls1405ed2b0::FUN_1405ed2b0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1405ed2b0

// @f4 0x1405ed300
namespace f4m_1405ed300 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed300(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed300

// @f4 0x1405ed320
namespace f4m_1405ed320 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed320(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed320

// @f4 0x1405ed340
namespace f4m_1405ed340 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed340(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed340

// @f4 0x1405ed360
namespace f4m_1405ed360 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed360(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed360

// @f4 0x1405ed380
namespace f4m_1405ed380 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* FUN_141b10d00(uint32_t* size);
bool FUN_141b10d50(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of pointers taken from a scrap heap.
class PointerScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
PointerScrapArray* FUN_1405ed380(PointerScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    FUN_141b10d00(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    FUN_141b10d50(&array->size, &functor, capacity, 0x8);
    return array;
}
}   // namespace f4m_1405ed380

// @f4 0x1405ed3f0
namespace f4m_1405ed3f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed3f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed3f0

// @f4 0x1405ed410
namespace f4m_1405ed410 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed410(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed410

// @f4 0x1405ed430
namespace f4m_1405ed430 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed430(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed430

// @f4 0x1405ed450
namespace f4m_1405ed450 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed450(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed450

// @f4 0x1405ed470
namespace f4m_1405ed470 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405ed470 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1405ed470* FUN_1405ed470();
};

extern void FUN_141b10d00(void*);

Cls1405ed470* Cls1405ed470::FUN_1405ed470()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1405ed470

// @f4 0x1405ed4a0
namespace f4m_1405ed4a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed4a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed4a0

// @f4 0x1405ed4c0
namespace f4m_1405ed4c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed4c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed4c0

// @f4 0x1405ed4e0
namespace f4m_1405ed4e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405ed4e0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1405ed4e0* FUN_1405ed4e0();
};

extern void FUN_141b10d00(void*);

Cls1405ed4e0* Cls1405ed4e0::FUN_1405ed4e0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1405ed4e0

// @f4 0x1405ed510
namespace f4m_1405ed510 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed510(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed510

// @f4 0x1405ed530
namespace f4m_1405ed530 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed530(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed530

// @f4 0x1405ed550
namespace f4m_1405ed550 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed550(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed550

// @f4 0x1405ed570
namespace f4m_1405ed570 {
void FUN_141b10d00(void*);

void* FUN_1405ed570(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1405ed570

// @f4 0x1405ed5a0
namespace f4m_1405ed5a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405ed5a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405ed5a0

// @f4 0x1405ed770
namespace f4m_1405ed770 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1405ed770(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405ed770

// @f4 0x1405ed7c0
namespace f4m_1405ed7c0 {
struct BlockAllocatorBase;

void FUN_141b13830(BlockAllocatorBase* allocator);

// Node handed out by the allocator (0x80 bytes).
struct ListNode
{
    uint8_t pad00[0x20];
    ListNode* next;      // 0x20
    uint8_t pad28[0x68 - 0x28];
    uint32_t count;      // 0x68
    uint8_t pad6c[0x80 - 0x6c];
};

// Fixed-size block allocator (initialised by FUN_141b13830).
struct BlockAllocatorBase
{
    BlockAllocatorBase() { FUN_141b13830(this); }

    uint8_t data[8];
};

ListNode* FUN_141b138a0(BlockAllocatorBase* allocator, uint32_t size);

// List whose nodes come from its own block allocator; starts with one empty node.
struct NodeList : BlockAllocatorBase
{
    uint32_t used;      // 0x08
    uint32_t pageSize;  // 0x0c
    ListNode* head;     // 0x10
    ListNode* tail;     // 0x18

    NodeList() : used(0), pageSize(8), head(0), tail(0)
    {
        ListNode* node = FUN_141b138a0(this, sizeof(ListNode));
        node->count = 0;
        node->next = 0;
        head = node;
    }

    NodeList* FUN_1405ed7c0();
};

// Constructor.
NodeList* NodeList::FUN_1405ed7c0()
{
    this->NodeList::NodeList();
    return this;
}
}   // namespace f4m_1405ed7c0

// @f4 0x1405ed810
namespace f4m_1405ed810 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1405ed810(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405ed810

// @f4 0x1405ed860
namespace f4m_1405ed860 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_1405ed860(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1405ed860

// @f4 0x1405ed8f0
namespace f4m_1405ed8f0 {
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
struct LockedLists1405ED8F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1405ED8F0();
};

// Starts unlocked with empty lists.
LockedLists1405ED8F0::LockedLists1405ED8F0() : flag(false)
{
}
}   // namespace f4m_1405ed8f0

// @f4 0x1405ed960
namespace f4m_1405ed960 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_1405ed960 {
public:
    BSTEventSource_1405ed960();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_1405ed960::BSTEventSource_1405ed960() : notifying(false)
{
}
}   // namespace f4m_1405ed960

// @f4 0x1405eda50
namespace f4m_1405eda50 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1405eda50(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405eda50

// @f4 0x1405edaa0
namespace f4m_1405edaa0 {
struct ScratchHeap;

struct PoolBlock {
    std::aligned_storage<0x20, 8>::type header;
    PoolBlock* next;
    std::aligned_storage<0x40, 8>::type records;
    uint32_t count;
    std::aligned_storage<0x14, 4>::type allocationState;
};

struct PoolAllocator {
    ScratchHeap* heap;
    void FUN_141b13830();
    PoolBlock* FUN_141b138a0(uint32_t bytes);
};

struct BlockPool : PoolAllocator {
    uint32_t count;
    uint32_t blockCapacity;
    PoolBlock* first;
    PoolBlock* freeBlocks;

    BlockPool* FUN_1405edaa0();
};

BlockPool* BlockPool::FUN_1405edaa0() {
    FUN_141b13830();
    blockCapacity = 8;
    count = 0;
    first = 0;
    freeBlocks = 0;
    PoolBlock* block = FUN_141b138a0(sizeof(PoolBlock));
    block->count = 0;
    block->next = 0;
    first = block;
    return this;
}
}   // namespace f4m_1405edaa0

// @f4 0x1405edaf0
namespace f4m_1405edaf0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1405edaf0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1405edaf0

// @f4 0x1405edcf0
namespace f4m_1405edcf0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1405edcf0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405edcf0

// @f4 0x1405edd40
namespace f4m_1405edd40 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_1405edd40(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1405edd40

// @f4 0x1405edd90
namespace f4m_1405edd90 {
void FUN_141b10d00(void*);

void* FUN_1405edd90(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1405edd90

// @f4 0x1405ede70
namespace f4m_1405ede70 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142cbb948[];

uint64_t FUN_1405ede70(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbb948);
    FUN_140151bd0(0x50, arg1);
    return arg1;
}
}   // namespace f4m_1405ede70
