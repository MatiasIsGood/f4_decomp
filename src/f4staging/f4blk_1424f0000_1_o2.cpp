// src/f4staging/f4blk_1424f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1424f1060
namespace f4m_1424f1060 {
extern "C" void FUN_142563bb0(void* item);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_1424f1060 {
    uint8_t data[28];

    ~Item_1424f1060() { FUN_142563bb0(this); }
};

struct Page_1424f1060 {
    Item_1424f1060 items[32];
    Page_1424f1060* next;
};

struct ChunkQueue_1424f1060 {
    uint64_t unk00;
    Page_1424f1060* head;
    Page_1424f1060** tailNext;
    Page_1424f1060* tail;
    Page_1424f1060* freeList;
    Item_1424f1060* headPtr;
    Item_1424f1060* curItem;
    uint32_t count;

    void PopFrontPage(Page_1424f1060* cur, Page_1424f1060* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_1424f1060();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1424f1060::~ChunkQueue_1424f1060() {
    while (count != 0) {
        curItem->~Item_1424f1060();
        Page_1424f1060* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1424f1060* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1424f1060

// @f4 0x1424f1180
namespace f4m_1424f1180 {
extern "C" void FUN_142563e80(void* item);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_1424f1180 {
    uint8_t data[168];
    ~Item_1424f1180() { FUN_142563e80(this); }
};

struct Page_1424f1180 {
    Item_1424f1180 items[32];
    Page_1424f1180* next;
};

struct ChunkQueue_1424f1180 {
    uint64_t unk00;
    Page_1424f1180* head;
    Page_1424f1180** tailNext;
    Page_1424f1180* tail;
    Page_1424f1180* freeList;
    Item_1424f1180* headPtr;
    Item_1424f1180* curItem;
    uint32_t count;

    void PopFrontPage(Page_1424f1180* cur, Page_1424f1180* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_1424f1180();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1424f1180::~ChunkQueue_1424f1180() {
    while (count != 0) {
        curItem->~Item_1424f1180();
        Page_1424f1180* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1424f1180* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1424f1180

// @f4 0x1424f13c0
namespace f4m_1424f13c0 {
extern "C" {
    void FUN_1424f1180(void* param);
    void FUN_1424f1060(void* param);
}

void FUN_1424f13c0(void* self) {
    FUN_1424f1180((uint8_t*)self + 0x40);
    FUN_1424f1060(self);
}
}   // namespace f4m_1424f13c0

// @f4 0x1424f13e0
namespace f4m_1424f13e0 {
// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

class BSTArray_1424f13e0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1424f13e0() throw()
    {
        if (data)
        {
            if (size != 0)
            {
                BSFixedString_FUN_141b41e60* item = (BSFixedString_FUN_141b41e60*)data;
                for (size_t n = size; n != 0; --n, ++item)
                    item->~BSFixedString_FUN_141b41e60();
            }
            Deallocate();
            size = 0;
        }
    }
};

struct MovementUpdateDataLargeDelta
{
    ~MovementUpdateDataLargeDelta() throw();
    char pad00[0x20];
    BSTArray_1424f13e0 names;
};
// src: PC_PDB_2019 0x1424f13e0
MovementUpdateDataLargeDelta::~MovementUpdateDataLargeDelta() throw()
{
}
}   // namespace f4m_1424f13e0

// @f4 0x1424f1450
namespace f4m_1424f1450 {
void FUN_1424f1180(void* member);
void FUN_1424f1060(void* member);

// Tears down the part at +0x10: first its member at +0x40 (FUN_1424f1180), then the part itself (FUN_1424f1060).
void FUN_1424f1450(char* object)
{
    char* part = object + 0x10;
    FUN_1424f1180(part + 0x40);
    FUN_1424f1060(part);
}
}   // namespace f4m_1424f1450

// @f4 0x1424f16d0
namespace f4m_1424f16d0 {
struct MovementContext;
struct MovementStage;

struct MovementStageDispatch
{
    void (*destroy)(MovementStage* stage);
    void (*initialize)(MovementStage* stage);
    void (*start)(MovementStage* stage);
    void (*stop)(MovementStage* stage);
    void (*setContext)(MovementStage* stage, MovementContext* context);
};

struct MovementStage
{
    const MovementStageDispatch* dispatch;
};

struct StageContextVisitor
{
    MovementContext* context;

    uint32_t FUN_1424f16d0(MovementStage* stage);
};

uint32_t StageContextVisitor::FUN_1424f16d0(MovementStage* stage)
{
    stage->dispatch->setContext(stage, context);
    return 1;
}
}   // namespace f4m_1424f16d0

// @f4 0x1424f16f0
namespace f4m_1424f16f0 {
struct Visitor_1424f16f0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Visit(void* value);
};

// Lets the visitor it is given visit the pointer the object holds in its first field (the visitor's fifth virtual
// function); returns 1.
uint32_t FUN_1424f16f0(void** object, Visitor_1424f16f0* visitor)
{
    visitor->Visit(*object);
    return 1;
}
}   // namespace f4m_1424f16f0

// @f4 0x1424f1710
namespace f4m_1424f1710 {
struct Visitor_1424f1710 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's sixteenth virtual function); returns 1.
uint32_t FUN_1424f1710(void* object, Visitor_1424f1710* visitor)
{
    visitor->Visit(object);
    return 1;
}
}   // namespace f4m_1424f1710

// @f4 0x1424f1730
namespace f4m_1424f1730 {
// src: PC_PDB_2019 0x1424f1730

namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Continue = 1,
        ForEachResult_Stop = 2
    };
}

template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

template <class T>
struct BSScrapArray
{
    char pad0[8];
    T* m_pData;
    char pad10[8];
    unsigned int m_uiSize;
    char pad1c[4];
};

struct MovementAgent
{
    void* m_vtable;
    volatile long m_refCount;
    char pad[4];
    void* pMovementState;
};

struct ActiveAgentSmartPtr
{
    MovementAgent* m_p;

    ActiveAgentSmartPtr(MovementAgent* p) throw() : m_p(p)
    {
        if (p)
            _InterlockedIncrement(&p->m_refCount);
    }
    ~ActiveAgentSmartPtr() throw() {}
};

static inline void releaseAgent(MovementAgent* p) throw()
{
    if (p && _InterlockedDecrement(&p->m_refCount) == 0)
        ((void (*)(MovementAgent*, int))(*(void***)p)[0])(p, 1);
}

struct ArbiterSmartPtr
{
    void* m_bits;
    void* get() const throw() { return (void*)((uintptr_t)m_bits & ~(uintptr_t)1); }
};

struct ActiveAgentArray
{
    char pad0[0x10];
    unsigned int m_uFlags;
    unsigned int m_uUnused;
    union
    {
        ArbiterSmartPtr* m_pData;
        ArbiterSmartPtr m_inline[1];
    };
};

struct AddAgentToArbiters
{
    ActiveAgentArray* m_pAgents;
    BSScrapArray<BSTTuple<unsigned int, unsigned int> >* m_pMappingArray;

    BSContainer::ForEachResult operator()(MovementAgent* apAgent) throw();
};

extern "C" unsigned int FUN_1424f3200(BSTTuple<unsigned int, unsigned int> const&);

// src: PC_PDB_2019 0x1424f1730
BSContainer::ForEachResult AddAgentToArbiters::operator()(MovementAgent* apAgent) throw()
{
    ActiveAgentSmartPtr attachAgent(apAgent);
    BSScrapArray<BSTTuple<unsigned int, unsigned int> > const& arMappingArray = *m_pMappingArray;
    ActiveAgentArray& arbiters = *m_pAgents;

    for (unsigned int i = 0; i < arMappingArray.m_uiSize; ++i)
    {
        BSTTuple<unsigned int,unsigned int> const* const tupleData = arMappingArray.m_pData;
        unsigned int index = FUN_1424f3200(tupleData[i]);
        ArbiterSmartPtr* data = (arbiters.m_uFlags & 0x80000000u)
            ? (ArbiterSmartPtr*)arbiters.m_inline : arbiters.m_pData;
        ArbiterSmartPtr& arbiter = data[index];
        void* obj = arbiter.get();
        ((void (*)(void*, ActiveAgentSmartPtr*))(*(void***)obj)[0x78 / 8])(obj, &attachAgent);
    }
    releaseAgent(attachAgent.m_p);
    return BSContainer::ForEachResult_Continue;
}
}   // namespace f4m_1424f1730

// @f4 0x1424f17f0
namespace f4m_1424f17f0 {
class Node_1424f17f0
{
public:
    virtual void v0();
    virtual void* GetKey();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15();
    virtual void Visit(void* context);
};

class Lookup_1424f17f0
{
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* Find(void* key);
};

struct Context_1424f17f0
{
    Lookup_1424f17f0* lookup;
};

uint64_t FUN_1424f17f0(Context_1424f17f0* context, Node_1424f17f0* node)
{
    Lookup_1424f17f0* lookup = context->lookup;
    if (lookup->Find(node->GetKey()))
        node->Visit(context);
    return 1;
}
}   // namespace f4m_1424f17f0

// @f4 0x1424f19a0
namespace f4m_1424f19a0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142c496c8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1424f19a0 {
    const void* const* vftable;

    EventSink1424f19a0* FUN_1424f19a0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1424f19a0* EventSink1424f19a0::FUN_1424f19a0(uint32_t flags)
{
    vftable = DAT_142c496c8;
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
}   // namespace f4m_1424f19a0

// @f4 0x1424f19f0
namespace f4m_1424f19f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424f19f0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424f19f0

// @f4 0x1424f1a60
namespace f4m_1424f1a60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424f1a60(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424f1a60

// @f4 0x1424f1ad0
namespace f4m_1424f1ad0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1424f1ad0(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_1424f1ad0

// @f4 0x1424f1b30
namespace f4m_1424f1b30 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_14160c730)(void*, int);

struct RefCounted_14160c730 {
    void** vtable;
    volatile long refCount;
};

extern "C" void* FUN_1424f1b30(uint64_t* self, int flags)
{
    *self &= 0xFFFFFFFFFFFFFFFEULL;
    RefCounted_14160c730* obj = reinterpret_cast<RefCounted_14160c730*>(*self);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_14160c730 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_14160c730>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1424f1b30

// @f4 0x1424f1ba0
namespace f4m_1424f1ba0 {
// A reference-counted object behind the holder's value word.
struct RefCounted
{
    void** vtable;     // 0x00
    long count;        // 0x08
};

// A holder whose value word is a reference-counted pointer with one low flag bit.
struct Holder
{
    uint64_t value;  // 0x00
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void*, int*);
void FUN_141b0f2e0(void*, void*, bool);

// Drops the holder's reference and, when asked to, runs the release pass.
Holder* FUN_1424f1ba0(Holder* holder, int flags)
{
    holder->value &= ~(uint64_t)1;
    RefCounted* object = (RefCounted*)holder->value;
    if (object != nullptr)
    {
        if (_InterlockedDecrement(&object->count) == 0)
            ((void (*)(RefCounted*, int))object->vtable[0])(object, 1);
    }

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
    }
    return holder;
}
}   // namespace f4m_1424f1ba0

// @f4 0x1424f1c10
namespace f4m_1424f1c10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamRead, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamRead
{
public:
	virtual ~BSPathingStreamRead() {}

	void* FUN_1424f1c10(unsigned int flags);
};

void* BSPathingStreamRead::FUN_1424f1c10(unsigned int flags)
{
	this->BSPathingStreamRead::~BSPathingStreamRead();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f1c10

// @f4 0x1424f1c60
namespace f4m_1424f1c60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMovementControllerDataTracker, vtable slot 0 is its scalar deleting destructor)
class IMovementControllerDataTracker
{
public:
	virtual ~IMovementControllerDataTracker() {}

	void* FUN_1424f1c60(unsigned int flags);
};

void* IMovementControllerDataTracker::FUN_1424f1c60(unsigned int flags)
{
	this->IMovementControllerDataTracker::~IMovementControllerDataTracker();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f1c60

// @f4 0x1424f1cb0
namespace f4m_1424f1cb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMovementControllerRegisterInterface, vtable slot 0 is its scalar deleting destructor)
class IMovementControllerRegisterInterface
{
public:
	virtual ~IMovementControllerRegisterInterface() {}

	void* FUN_1424f1cb0(unsigned int flags);
};

void* IMovementControllerRegisterInterface::FUN_1424f1cb0(unsigned int flags)
{
	this->IMovementControllerRegisterInterface::~IMovementControllerRegisterInterface();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f1cb0

// @f4 0x1424f1d00
namespace f4m_1424f1d00 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member10
{
	char data[0x20];
};

struct Member30
{
	char data[0x18];
};

struct Member48
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	Member30 k30;
	Member48 k48;
};
extern void* DAT_14302ef18[];
void FUN_1424ee750(Object* apThis);
void FUN_1424f0e40(void* apThis);
void FUN_1424f0f30(void* apThis);
void FUN_1424f0fc0(void* apThis);
extern void* DAT_14302eee0[];

Object* FUN_1424f1d00(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_14302ef18;
	FUN_1424ee750(apThis);
	FUN_1424f0e40(&apThis->k48);
	FUN_1424f0f30(&apThis->k30);
	FUN_1424f0fc0(&apThis->k10);
	apThis->pVtable = DAT_14302eee0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1424f1d00

// @f4 0x1424f1d90
namespace f4m_1424f1d90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMovementControllerDataTracker, vtable slot 0 is its scalar deleting destructor)
class IMovementControllerDataTracker
{
public:
	virtual ~IMovementControllerDataTracker() {}

	void* FUN_1424f1d90(unsigned int flags);
};

void* IMovementControllerDataTracker::FUN_1424f1d90(unsigned int flags)
{
	this->IMovementControllerDataTracker::~IMovementControllerDataTracker();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f1d90

// @f4 0x1424f1de0
namespace f4m_1424f1de0 {
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void FUN_142563bb0(void* object);
extern void FUN_141b0f450(void* allocator, unsigned int* state);
extern void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// src: reasoned name; invokes destruction and optionally frees the object.
void* DestroyAndOptionallyFreeObject(void* object, unsigned int flags)
{
    FUN_142563bb0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1424f1de0

// @f4 0x1424f1e40
namespace f4m_1424f1e40 {
extern "C" void FUN_142563e80(void* a, int b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* a, void* b, int c);

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

// FUN_1424f1e40: staged object, name unknown.
void* FUN_1424f1e40(void* thisPtr, int arg) {
    FUN_142563e80(thisPtr, arg);
    if (arg & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_1424f1e40

// @f4 0x1424f1ea0
namespace f4m_1424f1ea0 {
// BSTTuple<uint,uint>
struct BSTTupleUintUint {
    BSTTupleUintUint(const BSTTupleUintUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<uint,uint>, BSScrapArrayAllocator>
struct BSTTupleUintUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUintUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintUintArrayScrap::Add(const BSTTupleUintUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintUint*>(data)[index]) BSTTupleUintUint(item);
    }
    return index;
}
}   // namespace f4m_1424f1ea0

// @f4 0x1424f1f10
namespace f4m_1424f1f10 {
extern const void* DAT_142c4b9d0[];

struct SceneObject
{
    const void* dispatch;
    volatile long references;
};

struct TaggedReference
{
    uintptr_t value;

    TaggedReference(const TaggedReference& source)
        : value(source.value & ~uintptr_t(1))
    {
        if (value)
            _InterlockedIncrement(&reinterpret_cast<SceneObject*>(value)->references);
        value = source.value;
    }
};

struct SmallArray
{
    uint32_t capacityAndMode;
    union
    {
        TaggedReference* heapEntries;
        uintptr_t inlineEntry;
    };
    uint32_t size;

    TaggedReference* Data()
    {
        if (capacityAndMode & 0x80000000u)
            return reinterpret_cast<TaggedReference*>(&inlineEntry);
        return heapEntries;
    }
};

struct AllocationPolicy
{
    const void* dispatch;
    SmallArray* array;
};

uint32_t FUN_141b10d80(uint32_t* size, AllocationPolicy* policy, uint32_t capacity, uint32_t stride);

uint32_t FUN_1424f1f10(SmallArray* array, const TaggedReference& entry)
{
    uint32_t capacity = array->capacityAndMode & 0x7fffffffu;
    AllocationPolicy policy = { DAT_142c4b9d0, array };
    const uint32_t index = FUN_141b10d80(&array->size, &policy, capacity, sizeof(TaggedReference));
    if (index != uint32_t(-1))
        new (array->Data() + index) TaggedReference(entry);
    return index;
}
}   // namespace f4m_1424f1f10

// @f4 0x1424f1fa0
namespace f4m_1424f1fa0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* GetData() { return (capacityAndFlags & 0x80000000) ? static_cast<void*>(local) : heap; }
    __forceinline uint32_t GetCapacity() const { return capacityAndFlags & 0x7fffffff; }

    uint32_t capacityAndFlags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[N];
    };
};

inline void* operator new(size_t, void* where) { return where; }

struct RefCounted {
    uint64_t unk00;
    volatile long refCount;
};

struct TaggedPointer {
    __forceinline TaggedPointer(const TaggedPointer& other) {
        uintptr_t object = other.value & ~static_cast<uintptr_t>(1);
        value = object;
        if (object) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(object)->refCount);
        }
        value = other.value;
    }

    uintptr_t value;
};

struct TaggedPointerList {
    uint32_t FUN_1424f1fa0(const TaggedPointer* pointer);

    BSTSmallArrayHeapAllocator<16> allocator;
    BSTArrayBase base;
};

// Appends a copy of pointer; returns its index.
uint32_t TaggedPointerList::FUN_1424f1fa0(const TaggedPointer* pointer) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(TaggedPointer));
    if (index != 0xffffffff) {
        new (&static_cast<TaggedPointer*>(allocator.GetData())[index]) TaggedPointer(*pointer);
    }
    return index;
}
}   // namespace f4m_1424f1fa0
