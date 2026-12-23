// src/f4staging/f4blk_141100000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14110b080
namespace f4m_14110b080 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_14110b080;

struct Flags_FUN_14110b080
{
	uint64_t bits;
};

struct MadeVtbl_FUN_14110b080
{
	void* slots[21];
	void (*Setup)(Made_FUN_14110b080* self, Flags_FUN_14110b080 flags); // 0xA8
};

struct Made_FUN_14110b080
{
	MadeVtbl_FUN_14110b080* vtbl;
};

struct Counted_FUN_14110b080
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_14110b080
{
	uint8_t pad00[0x40];
	Counted_FUN_14110b080* counted; // 0x40
};

struct Source_FUN_14110b080
{
	uint8_t pad00[0x328];
	Holder_FUN_14110b080* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_14110b080* source, Flags_FUN_14110b080 flags);
bool FUN_1411f96f0(Source_FUN_14110b080* source, Flags_FUN_14110b080 flags);
bool FUN_1403f4d70(Source_FUN_14110b080* source);
Made_FUN_14110b080* FUN_14110d5d0(void* memory, Source_FUN_14110b080* source, void* target, void* extra, Flags_FUN_14110b080 flags);
Made_FUN_14110b080* FUN_14110d850(void* memory, Source_FUN_14110b080* source, void* target, void* extra, Flags_FUN_14110b080 flags);
Made_FUN_14110b080* FUN_14110d710(void* memory, Source_FUN_14110b080* source, void* target, void* extra, Flags_FUN_14110b080 flags);
Made_FUN_14110b080* FUN_14110d990(void* memory, Source_FUN_14110b080* source, void* target, void* extra, Flags_FUN_14110b080 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_14110b080* FUN_14110b080(Source_FUN_14110b080* source, void* target, void* extra, Flags_FUN_14110b080 flags)
{
	Made_FUN_14110b080* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x1A8);
			made = memory ? FUN_14110d5d0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x150);
			made = memory ? FUN_14110d850(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x170);
			made = memory ? FUN_14110d710(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? FUN_14110d990(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_14110b080

// @f4 0x14110b260
namespace f4m_14110b260 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextFindAttackLocation;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Create();
}   // namespace f4m_14110b260

// @f4 0x14110b2d0
namespace f4m_14110b2d0 {
// A reference-counted object (count at +8).  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

// A counted pointer that starts empty.  src: reasoned name
struct RefPtr {
    RefCounted* object;
    RefPtr() : object(0) {}
    ~RefPtr()
    {
        RefCounted* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->DeleteThis(1);
    }
};

// Three words passed by value.  src: reasoned name
struct Triple {
    void* a;
    void* b;
    void* c;
};

struct Request_14110b2d0;
void FUN_14110de20(Request_14110b2d0* request) throw();
void FUN_14110e9e0(Request_14110b2d0* request) throw();

// A request object built around the caller's triple.  src: reasoned name
struct Request_14110b2d0 {
    char unknown00[0x98];
    Triple triple;

    Request_14110b2d0(const Triple& t) { FUN_14110de20(this); triple.a = t.a; triple.b = t.b; triple.c = t.c; }
    ~Request_14110b2d0() { FUN_14110e9e0(this); }
};

// The result pointer and the request it is filled from.  src: reasoned name
struct PendingCall_14110b2d0 {
    RefPtr result;
    Request_14110b2d0 request;
    PendingCall_14110b2d0(const Triple& t) : request(t) {}
};

// src: reasoned name
struct Owner_14110b2d0;
void* FUN_14110b080(Owner_14110b2d0* owner, RefPtr* out, void* arg, void* extra) throw();

// src: reasoned name
struct Owner_14110b2d0 {
    void* FUN_14110b2d0(void* unused, const Triple* triple, void* arg, void* extra);
};

// Runs the request with a fresh result pointer.
void* Owner_14110b2d0::FUN_14110b2d0(void* unused, const Triple* triple, void* arg, void* extra)
{
    PendingCall_14110b2d0 call(*triple);
    return FUN_14110b080(this, &call.result, arg, extra);
}
}   // namespace f4m_14110b2d0

// @f4 0x14110b380
namespace f4m_14110b380 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFindAllyAttackLocation;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>::Create();
}   // namespace f4m_14110b380

// @f4 0x14110b3f0
namespace f4m_14110b3f0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFindAttackLocation;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>::Create();
}   // namespace f4m_14110b3f0

// @f4 0x14110b460
namespace f4m_14110b460 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFindHoldPositionAttackLocation;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>::Create();
}   // namespace f4m_14110b460

// @f4 0x14110b4d0
namespace f4m_14110b4d0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFindLateralAttackLocation;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>::Create();
}   // namespace f4m_14110b4d0

// @f4 0x14110b540
namespace f4m_14110b540 {
struct ConstructedObject;

extern const void* const DAT_142d6b5e8[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct Object_14110b540
{
    const void* const* vtable; 
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;               
    void* unk30;               
};

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t*,size_t,uint32_t,bool);
void FUN_1410cb900(ConstructedObject*);

Object_14110b540* FUN_14110b540(void** keyA, void** keyB)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Object_14110b540* node = (Object_14110b540*)FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, 0);
    if (node)
    {
        FUN_1410cb900((ConstructedObject*)node);
        node->vtable = DAT_142d6b5e8;
        node->unk28 = *keyA;
        node->unk30 = *keyB;

        return node;
    }

    return 0;
}
}   // namespace f4m_14110b540

// @f4 0x14110b5e0
namespace f4m_14110b5e0 {
extern "C" void* FUN_141115550();

// The singleton's registered static members. // src: PDB 1.10.155
struct BlackboardMemberArray
{
    void** members;
    char pad[8];
    uint32_t count;
    char pad2[4];
    uint32_t memberSize;
};

// A registered static blackboard member. // src: PDB 1.10.155
struct StaticBlackboardMember
{
    void** vtable;
    char pad[8];
    uint32_t offset;
};

// CombatBehaviorStack  // src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* buffer;
    uint32_t bufferSize;
    uint32_t size;
};

// CombatBehaviorStack::Deallocate<CombatBehaviorContextFindAttackLocation>  // src: PDB 1.10.155
void FUN_14110b5e0(CombatBehaviorStack* stack)
{
    uint32_t step = (((BlackboardMemberArray*)FUN_141115550())->memberSize + 3) & 0xFFFFFFFC;
    step += 4;
    unsigned char* base = &stack->buffer[stack->size - step];

    BlackboardMemberArray* members = (BlackboardMemberArray*)FUN_141115550();
    uint32_t count = members->count;
    if (count != 0)
    {
        for (uint32_t i = 0; i < members->count; ++i)
        {
            StaticBlackboardMember* member = (StaticBlackboardMember*)members->members[i];
            ((void(__fastcall**)(void*, unsigned char*))member->vtable)[4](member, &base[member->offset]);
        }
    }

    stack->size -= (step + 3) & 0xFFFFFFFC;
}
}   // namespace f4m_14110b5e0

// @f4 0x14110b670
namespace f4m_14110b670 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void FUN_14110b670(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_14110b670

// @f4 0x14110b6a0
namespace f4m_14110b6a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_14110b6a0(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x18)));
    if (sub->m8 != 0)
    {
        Object3* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->mc += -0x18;
}
}   // namespace f4m_14110b6a0

// @f4 0x14110b700
namespace f4m_14110b700 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void FUN_14110b700(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_14110b700

// @f4 0x14110b730
namespace f4m_14110b730 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_14110b730(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x18)));
    if (sub->m8 != 0)
    {
        Object3* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->mc += -0x18;
}
}   // namespace f4m_14110b730

// @f4 0x14110b7a0
namespace f4m_14110b7a0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14110b7a0(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14110b7a0

// @f4 0x14110b7f0
namespace f4m_14110b7f0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14110b7f0(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14110b7f0

// @f4 0x14110b850
namespace f4m_14110b850 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_03c43929d188259af55dcdd4874c2ea2_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest03c43929d188259af55dcdd4874c2ea2 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_03c43929d188259af55dcdd4874c2ea2_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_14110b850(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_14110b850<ShapeTest03c43929d188259af55dcdd4874c2ea2>(ShapeTest03c43929d188259af55dcdd4874c2ea2& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14110b850

// @f4 0x14110b920
namespace f4m_14110b920 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_4cd50639fe2301a6d7d8390cc2904e8b_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest4cd50639fe2301a6d7d8390cc2904e8b {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_4cd50639fe2301a6d7d8390cc2904e8b_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_14110b920(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_14110b920<ShapeTest4cd50639fe2301a6d7d8390cc2904e8b>(ShapeTest4cd50639fe2301a6d7d8390cc2904e8b& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14110b920

// @f4 0x14110b9f0
namespace f4m_14110b9f0 {
extern "C" {
    void FUN_141b107a0(void* outHash, uint32_t key, int seed);
    bool FUN_14110bf80(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const void* valPtr, void* outCreated);
    void FUN_1411158a0(void* tbl);
}

struct Val_14110b9f0 {
    uint8_t data[40];
};

struct Entry_14110b9f0 {
    uint32_t key;
    uint8_t pad_kv[4];
    Val_14110b9f0 val;
    Entry_14110b9f0* next;
};

struct Table_14110b9f0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_14110b9f0* entries;

    void InsertOrGrow(const uint32_t& k, const Val_14110b9f0& v)
    {
        uint32_t h;
        bool created;
        FUN_141b107a0(&h, k, 0);
        uint32_t hh = h;
        if (!FUN_14110bf80(this, entries, hh, &k, &v, &created)) {
            do {
                FUN_1411158a0(this);
            } while (!FUN_14110bf80(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_14110b9f0 {
    uint64_t pad0;
    Table_14110b9f0 tbl;
};

struct DstWrap_14110b9f0 {
    Outer_14110b9f0* inner;
};

struct SrcTable_14110b9f0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_14110b9f0* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x14110b9f0
    void ForEachImpl_14110b9f0(DstWrap_14110b9f0* dst);
};

void SrcTable_14110b9f0::ForEachImpl_14110b9f0(DstWrap_14110b9f0* dst)
{
    Entry_14110b9f0* cur = NULL;
    Entry_14110b9f0* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_14110b9f0* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_14110b9f0

// @f4 0x14110bb80
namespace f4m_14110bb80 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char DAT_142d090b8[];
extern uint32_t DAT_145a59518;
extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath14110bb80 {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId14110bb80()
{
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, DAT_142d090b8, 0, 0);
        DAT_145a59514 = hash;
    }
    return DAT_145a59514;
}

__forceinline uint32_t GetOpenBuilderTypeId14110bb80()
{
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
    }
    return DAT_145a5951c;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId_14110bb80(CombatPath14110bb80* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId14110bb80();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId14110bb80();
    return GetOpenBuilderTypeId14110bb80();
}
}   // namespace f4m_14110bb80

// @f4 0x14110bc30
namespace f4m_14110bc30 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_14110bc30()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_14110bc30

// @f4 0x14110bc80
namespace f4m_14110bc80 {
// Hashes a string into a 32-bit id (mode 0: case-sensitive).
void FUN_141b10470(uint32_t* hash, const char* text, int mode, uint32_t seed);

extern uint32_t DAT_145ad91a4;  // guard bit of the cached type id
extern uint32_t DAT_145ad91a0;  // cached type id

class TypeIdSink
{
public:
    virtual ~TypeIdSink();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void ReceiveTypeId(uint32_t id);
};

// Hands the type id of CombatPathingGoalPolicyFindAttackLocation (its name hashed once, then cached) to the sink.
void FUN_14110bc80(TypeIdSink* sink)
{
    uint32_t hash;
    if (!(DAT_145ad91a4 & 1))
    {
        DAT_145ad91a4 |= 1;
        hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyFindAttackLocation", 0, 0);
        DAT_145ad91a0 = hash;
    }
    sink->ReceiveTypeId(DAT_145ad91a0);
}
}   // namespace f4m_14110bc80

// @f4 0x14110bda0
namespace f4m_14110bda0 {
struct UnkStruct_141115550 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_141115550* FUN_141115550();

uint32_t FUN_14110bda0()
{
    UnkStruct_141115550* ptr = FUN_141115550();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 4;
    return val;
}
}   // namespace f4m_14110bda0

// @f4 0x14110bdc0
namespace f4m_14110bdc0 {
struct UnkStruct_141115550 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_141115550* FUN_141115550();

uint32_t FUN_14110bdc0()
{
    UnkStruct_141115550* ptr = FUN_141115550();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 4;
    return val;
}
}   // namespace f4m_14110bdc0

// @f4 0x14110be80
namespace f4m_14110be80 {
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

void FUN_14110be80(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 48) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 48) = nullptr;
            }
            table += 56;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_14110be80

// @f4 0x14110bf40
namespace f4m_14110bf40 {
void FUN_14088a670(void* a, void* b, float* value);

void FUN_0x14110bf40(void* a, void* b, float (**fn)(void*, void*))
{
    float value = (*fn)(a, b);
    FUN_14088a670(a, b, &value);
}
}   // namespace f4m_14110bf40
