// src/f4staging/f4blk_141170000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x14117c040
namespace f4m_14117c040 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class StackRefObject {
public:
    virtual ~StackRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: holds one reference)
struct FramePushPointer {
    StackRefObject* object;

    FramePushPointer() throw() : object(0) {}
};

// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePushStack8 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    uint32_t size;        // 0C
    uint8_t unk10[0x110];
    uint32_t frame;       // 120
};

void FUN_14086c050(FramePushStack8* stack, uint32_t size);   // makes room for the new size
void FUN_14116f3b0(void* frame);                              // works on the current frame

// src: the function's name is not known. Pushes an empty pointer element onto the stack, then runs FUN_14116f3b0 on the
// current frame.
void FUN_14117c040(void* owner, FramePushStack8* stack)
{
    uint32_t size = stack->size + sizeof(FramePushPointer);
    FUN_14086c050(stack, size);
    uint32_t top = stack->size;
    stack->size = size;
    new (stack->data + top) FramePushPointer();
    FUN_14116f3b0(stack->data + stack->frame);
}
}   // namespace f4m_14117c040

// @f4 0x14117c090
namespace f4m_14117c090 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class StackRefObject {
public:
    virtual ~StackRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: holds one reference)
struct FramePushPointer {
    StackRefObject* object;

    FramePushPointer() throw() : object(0) {}
};

// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePushStack8 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    uint32_t size;        // 0C
    uint8_t unk10[0x110];
    uint32_t frame;       // 120
};

void FUN_14086c050(FramePushStack8* stack, uint32_t size);   // makes room for the new size
void FUN_14116f6a0(void* frame);                              // works on the current frame

// src: the function's name is not known. Pushes an empty pointer element onto the stack, then runs FUN_14116f6a0 on the
// current frame.
void FUN_14117c090(void* owner, FramePushStack8* stack)
{
    uint32_t size = stack->size + sizeof(FramePushPointer);
    FUN_14086c050(stack, size);
    uint32_t top = stack->size;
    stack->size = size;
    new (stack->data + top) FramePushPointer();
    FUN_14116f6a0(stack->data + stack->frame);
}
}   // namespace f4m_14117c090

// @f4 0x14117c0e0
namespace f4m_14117c0e0 {
void FUN_14086c050(void* object, int value);
void FUN_14116eb40(void* pointer);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_14117c0e0(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    FUN_14116eb40(object->base + object->unknown120);
}
}   // namespace f4m_14117c0e0

// @f4 0x14117c160
namespace f4m_14117c160 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x4];
    unsigned int m4; // +0x4
};

extern __declspec(thread) void* DAT_146a8c8f0;
Object2* FUN_1409b3c20(Object*);
void FUN_1409b3c40(void*, void*);
void FUN_1409b3c70(void*);
void FUN_1410c7de0(void*);

void FUN_14117c160(Object* apArg1)
{
    __int64 tmp;
    FUN_1409b3c40(&tmp, apArg1->m0);
    Object2* result2 = FUN_1409b3c20(apArg1);
    if ((((uint8_t)(result2->m4 >> 2) & 1)) != 0)
    {
        result2->m4 = result2->m4 & 0xfffffffb;
        FUN_1410c7de0(DAT_146a8c8f0);
    }
    FUN_1409b3c70(&tmp);
}
}   // namespace f4m_14117c160

// @f4 0x14117c220
namespace f4m_14117c220 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void FUN_1409b3c40(ObjectCallGuard* guard, void* target);  // takes the guard
void FUN_1409b3c70(ObjectCallGuard* guard);                // releases the guard
void* FUN_1409b3c20(void* owner);                          // the object to call
void FUN_14116e350(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void FUN_14117c220(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    FUN_1409b3c40(&guard, owner->target);
    FUN_14116e350(FUN_1409b3c20(owner), argument);
    FUN_1409b3c70(&guard);
}
}   // namespace f4m_14117c220

// @f4 0x14117c270
namespace f4m_14117c270 {
// FUN_14117c270: CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<...>>, virtual
// function slot 3: destroys the node's 8-byte object at the top of the behaviour stack and
// pops it.

struct WaitForEventObject
{
    void FUN_141177a80(unsigned int a_flags);

    void* data;
};

struct BehaviorStack
{
    char* data;
    unsigned int unk08;
    unsigned int top;
};

class WaitForEventNode
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void FUN_14117c270(BehaviorStack* a_stack);
};

void WaitForEventNode::FUN_14117c270(BehaviorStack* a_stack)
{
    WaitForEventObject* object = reinterpret_cast<WaitForEventObject*>(a_stack->data + (a_stack->top - 8));
    object->FUN_141177a80(0);
    a_stack->top -= 8;
}
}   // namespace f4m_14117c270

// @f4 0x14117c2a0
namespace f4m_14117c2a0 {
// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorCheckUnreachableTarget {
public:
    // The data it keeps on the behavior stack (80 bytes).  src: reasoned
    struct Context {
        // CombatBehaviorCheckUnreachableTarget::~CombatBehaviorCheckUnreachableTarget  // src: modding community (Buffout 4 PDB)
        void FUN_14116d800();

        uint8_t pad00[0x50];
    };
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>::Exit(CombatBehaviorThread* thread)
{
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorCheckUnreachableTarget::Context) + 3) & ~3u;
    CombatBehaviorCheckUnreachableTarget::Context* context = reinterpret_cast<CombatBehaviorCheckUnreachableTarget::Context*>(stack.buffer + (stack.size - popped));
    context->FUN_14116d800();
    stack.size -= popped;
}
}   // namespace f4m_14117c2a0

// @f4 0x14117c2d0
namespace f4m_14117c2d0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void FUN_14117c2d0(void* owner, PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_14117c2d0

// @f4 0x14117c310
namespace f4m_14117c310 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFindValidLocationLargeActor {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorFindValidLocationLargeActor::Exit  // src: modding community (Buffout 4 PDB)
    void FUN_14116f5d0();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorFindValidLocationLargeActor>()->FUN_14116f5d0();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorFindValidLocationLargeActor::Context) + 3) & ~3u;
    CombatBehaviorFindValidLocationLargeActor::Context* context = reinterpret_cast<CombatBehaviorFindValidLocationLargeActor::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_14117c310

// @f4 0x14117c350
namespace f4m_14117c350 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFindValidLocationOnNavmesh {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorFindValidLocationOnNavmesh::Exit  // src: modding community (Buffout 4 PDB)
    void FUN_14116f8c0();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorFindValidLocationOnNavmesh>()->FUN_14116f8c0();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorFindValidLocationOnNavmesh::Context) + 3) & ~3u;
    CombatBehaviorFindValidLocationOnNavmesh::Context* context = reinterpret_cast<CombatBehaviorFindValidLocationOnNavmesh::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_14117c350

// @f4 0x14117c390
namespace f4m_14117c390 {
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlankDistant)
// Virtual function slot 3: release the two refcounted pointers of the last
// sixteen-byte element of a byte buffer and drop that element.

struct RefObject {
    virtual void slot0();
    virtual void Release();  // vtable slot 1
    long refCount;           // +0x8
    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release();
    }
};

struct ObjectList {
    uint8_t* data;      // +0x0
    uint32_t capacity;  // +0x8
    uint32_t byteSize;  // +0xc
};

void FUN_14117c390(void*, ObjectList* list) {
    RefObject** slot = reinterpret_cast<RefObject**>(list->data + (list->byteSize - 16));
    RefObject* second = slot[1];
    if (second)
        second->DecRef();
    RefObject* first = slot[0];
    if (first)
        first->DecRef();
    list->byteSize -= 16;
}
}   // namespace f4m_14117c390

// @f4 0x14117c3f0
namespace f4m_14117c3f0 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void FUN_14117c3f0(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_14117c3f0

// @f4 0x14117c420
namespace f4m_14117c420 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void FUN_14117c420(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_14117c420

// @f4 0x14117c450
namespace f4m_14117c450 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void FUN_14117c450(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_14117c450

// @f4 0x14117c480
namespace f4m_14117c480 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void FUN_14117c480(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_14117c480

// @f4 0x14117c4b0
namespace f4m_14117c4b0 {
void FUN_1411edae0();

void FUN_14117c4b0(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_14117c4b0

// @f4 0x14117c4c0
namespace f4m_14117c4c0 {
void FUN_1411edae0();

void FUN_14117c4c0(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_14117c4c0

// @f4 0x14117c4d0
namespace f4m_14117c4d0 {
// src: reasoned layout from this function: a 40-byte array element
struct IndexedEntry40 {
    uint8_t unk00[0x28];
};

// src: reasoned layout from this function: an array (its data first)
struct IndexedEntryArray {
    IndexedEntry40* data;   // 00
};

// src: the function's name is not known. Returns the address of the element at the index.
IndexedEntry40* FUN_14117c4d0(IndexedEntryArray* array, uint32_t index)
{
    return &array->data[index];
}
}   // namespace f4m_14117c4d0

// @f4 0x14117c4e0
namespace f4m_14117c4e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14117c540(void*);

void FUN_14117c4e0(Object* apArg1)
{
    FUN_14117c540(&apArg1->m8);
}
}   // namespace f4m_14117c4e0

// @f4 0x14117c4f0
namespace f4m_14117c4f0 {
struct HashEntry1581f0 {
    uint32_t key;                  
    uint32_t unk04;                
    HashEntry1581f0* next;         
};

struct HashTable1581f0 {
    uint32_t unk00;                
    uint32_t bucketCount;          
    uint32_t unk08;                
    uint32_t unk0c;                
    HashEntry1581f0* end;          
};

HashEntry1581f0* FUN_14117c4f0(HashTable1581f0* table, HashEntry1581f0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1581f0* found = 0;
    if (buckets != 0) {
        HashEntry1581f0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_14117c4f0

// @f4 0x14117c540
namespace f4m_14117c540 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_14117c540(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_14117c540

// @f4 0x14117c5d0
namespace f4m_14117c5d0 {
void FUN_141172140();

void FUN_14117c5d0(void)
{
    FUN_141172140();
    return;
}
}   // namespace f4m_14117c5d0

// @f4 0x14117c5e0
namespace f4m_14117c5e0 {
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t FUN_14117c5e0(uint8_t *self);

extern uint32_t DAT_145a5951c;
extern uint32_t DAT_145a59520;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t FUN_14117c5e0(uint8_t *self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) {
        if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) != 0)) {
            if ((DAT_145a59520 & 1) == 0) {
                DAT_145a59520 = DAT_145a59520 | 1;
                BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
                DAT_145a5951c = home_18;
                return home_18;
            }
        }
        else if ((DAT_145a59520 & 1) == 0) {
            DAT_145a59520 = DAT_145a59520 | 1;
            BSCRC32::GenerateCRC(*(unsigned int *)(&home_10), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
            DAT_145a5951c = home_10;
            return home_10;
        }
    }
    else if ((DAT_145a59520 & 1) == 0) {
        DAT_145a59520 = DAT_145a59520 | 1;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
        DAT_145a5951c = home_8;
        return home_8;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_14117c5e0

// @f4 0x14117c6c0
namespace f4m_14117c6c0 {
extern int DAT_145ad9c70;
extern unsigned char DAT_145ad9c68[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beccc0();

void* FUN_14117c6c0()
{
    if ((DAT_145ad9c70 & 1) == 0)
    {
        DAT_145ad9c70 = DAT_145ad9c70 | 1;
        FUN_141b41d40(DAT_145ad9c68, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142beccc0);
    }
    return DAT_145ad9c68;
}
}   // namespace f4m_14117c6c0

// @f4 0x14117c720
namespace f4m_14117c720 {
struct CombatBehaviorTreeNodeObject {
    uint64_t field_0;
};

extern uint32_t DAT_145ad9c20;
extern CombatBehaviorTreeNodeObject DAT_145ad9c18;
extern void DAT_142beccd0();

void FUN_141b41d40(CombatBehaviorTreeNodeObject* object, const char* name);
void FUN_142936bcc(void (*function)());

CombatBehaviorTreeNodeObject* FUN_14117c720()
{
    if ((DAT_145ad9c20 & 1) == 0) {
        DAT_145ad9c20 |= 1;
        FUN_141b41d40(&DAT_145ad9c18, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142beccd0);
    }
    return &DAT_145ad9c18;
}
}   // namespace f4m_14117c720

// @f4 0x14117c780
namespace f4m_14117c780 {
extern int DAT_145ad9c10;
extern unsigned char DAT_145ad9c08[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becce0();

void* FUN_14117c780()
{
    if ((DAT_145ad9c10 & 1) == 0)
    {
        DAT_145ad9c10 = DAT_145ad9c10 | 1;
        FUN_141b41d40(DAT_145ad9c08, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becce0);
    }
    return DAT_145ad9c08;
}
}   // namespace f4m_14117c780

// @f4 0x14117c7e0
namespace f4m_14117c7e0 {
extern int DAT_145ad9c40;
extern unsigned char DAT_145ad9c38[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beccf0();

void* FUN_14117c7e0()
{
    if ((DAT_145ad9c40 & 1) == 0)
    {
        DAT_145ad9c40 = DAT_145ad9c40 | 1;
        FUN_141b41d40(DAT_145ad9c38, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beccf0);
    }
    return DAT_145ad9c38;
}
}   // namespace f4m_14117c7e0

// @f4 0x14117c840
namespace f4m_14117c840 {
extern int DAT_145ad9c50;
extern unsigned char DAT_145ad9c48[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becd00();

void* FUN_14117c840()
{
    if ((DAT_145ad9c50 & 1) == 0)
    {
        DAT_145ad9c50 = DAT_145ad9c50 | 1;
        FUN_141b41d40(DAT_145ad9c48, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becd00);
    }
    return DAT_145ad9c48;
}
}   // namespace f4m_14117c840

// @f4 0x14117c8a0
namespace f4m_14117c8a0 {
extern const char DAT_142d0bd58[];  // "CombatBehaviorTreeNodeObject"
extern unsigned char DAT_145ad9c58[];
extern unsigned DAT_145ad9c60;

extern void FUN_141b41d40(void* aString, const void* aSource);
extern void FUN_142936bcc(void (*aFunc)());
extern void FUN_142becd10();

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>::GetClassType // src: PDB 1.10.155
void* FUN_14117c8a0()
{
    unsigned guard = DAT_145ad9c60;
    if ((guard & 1) == 0) {
        DAT_145ad9c60 = guard | 1;
        FUN_141b41d40(DAT_145ad9c58, DAT_142d0bd58);
        FUN_142936bcc(FUN_142becd10);
    }
    return DAT_145ad9c58;
}
}   // namespace f4m_14117c8a0

// @f4 0x14117c900
namespace f4m_14117c900 {
extern int DAT_145ad9c30;
extern unsigned char DAT_145ad9c28[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becd20();

void* FUN_14117c900()
{
    if ((DAT_145ad9c30 & 1) == 0)
    {
        DAT_145ad9c30 = DAT_145ad9c30 | 1;
        FUN_141b41d40(DAT_145ad9c28, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becd20);
    }
    return DAT_145ad9c28;
}
}   // namespace f4m_14117c900

// @f4 0x14117c960
namespace f4m_14117c960 {
// CRC-style name hash, and the shared word-filling primitive it wraps.
int32_t FUN_14108a550(const char* name) throw();
void FUN_141b10470(int32_t* outHash, const char* name, int32_t mode, int32_t seed) throw();

// Cached class-name hashes and their one-word "already computed" flags.
extern int32_t DAT_145ad9ba0;
extern uint32_t DAT_145ad9ba4;
extern int32_t DAT_145a5ce58;
extern uint32_t DAT_145a5ce5c;
extern int32_t DAT_145ad9be8;
extern uint32_t DAT_145ad9bec;

// Hash of the goal policy that searches for a valid location, computed once.
static inline int32_t FindValidLocationHash()
{
    if (!(DAT_145ad9ba4 & 1)) {
        DAT_145ad9ba4 |= 1;
        int32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        DAT_145ad9ba0 = hash;
    }
    return DAT_145ad9ba0;
}

// Hash of the standard combat pathing search policy, computed once.
static inline int32_t SearchStandardHash()
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        int32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = hash;
    }
    return DAT_145a5ce58;
}

int32_t FUN_14117c960()
{
    if (!(DAT_145ad9bec & 1)) {
        DAT_145ad9bec |= 1;
        DAT_145ad9be8 = FUN_14108a550("CombatPathRequestGeneric") ^ FindValidLocationHash() ^
                        SearchStandardHash();
    }
    return DAT_145ad9be8;
}
}   // namespace f4m_14117c960

// @f4 0x14117ca40
namespace f4m_14117ca40 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ad9bc4;
extern uint32_t DAT_145ad9bc0;
extern uint32_t DAT_145ad9b9c;
extern uint32_t DAT_145ad9b98;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_14117ca40()
{
    if (!(DAT_145ad9bc4 & 1)) {
        DAT_145ad9bc4 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ad9b9c & 1)) {
            DAT_145ad9b9c |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
            DAT_145ad9b98 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ad9b98;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ad9bc0 = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ad9bc0;
}
}   // namespace f4m_14117ca40

// @f4 0x14117cb20
namespace f4m_14117cb20 {
extern uint32_t DAT_145ad9c04;
extern uint32_t DAT_145ad9c00;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14117c960();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14117cb20()
{
    if ((DAT_145ad9c04 & 1) == 0) {
        DAT_145ad9c04 |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_14117c960() ^ FUN_140872020() ^ base;
        DAT_145ad9c00 = id;
        return id;
    }
    return DAT_145ad9c00;
}
}   // namespace f4m_14117cb20

// @f4 0x14117cbb0
namespace f4m_14117cbb0 {
extern uint32_t DAT_145ad9bdc;
extern uint32_t DAT_145ad9bd8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14117ca40();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14117cbb0()
{
    if ((DAT_145ad9bdc & 1) == 0) {
        DAT_145ad9bdc |= 1;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t base = DAT_145a594f8;
        uint32_t id = FUN_14117ca40() ^ FUN_140872020() ^ base;
        DAT_145ad9bd8 = id;
        return id;
    }
    return DAT_145ad9bd8;
}
}   // namespace f4m_14117cbb0

// @f4 0x14117cc40
namespace f4m_14117cc40 {
extern uint32_t DAT_145ad9bfc;
extern uint32_t DAT_145ad9bf8;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14117c960();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14117cc40()
{
    if ((DAT_145ad9bfc & 1) == 0) {
        DAT_145ad9bfc |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_14117c960() ^ FUN_1408720a0() ^ base;
        DAT_145ad9bf8 = id;
        return id;
    }
    return DAT_145ad9bf8;
}
}   // namespace f4m_14117cc40

// @f4 0x14117ccd0
namespace f4m_14117ccd0 {
extern uint32_t DAT_145ad9bd4;
extern uint32_t DAT_145ad9bd0;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14117ca40();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14117ccd0()
{
    if ((DAT_145ad9bd4 & 1) == 0) {
        DAT_145ad9bd4 |= 1;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t base = DAT_145a594f8;
        uint32_t id = FUN_14117ca40() ^ FUN_1408720a0() ^ base;
        DAT_145ad9bd0 = id;
        return id;
    }
    return DAT_145ad9bd0;
}
}   // namespace f4m_14117ccd0

// @f4 0x14117cd60
namespace f4m_14117cd60 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ad9bf0;
extern uint32_t DAT_145ad9bf4;

uint32_t FUN_14117c960();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14117cd60()
{
    if ((DAT_145ad9bf4 & 1) == 0) {
        DAT_145ad9bf4 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ad9bf0 = FUN_14117c960() ^ value2 ^ value;
    }
    return DAT_145ad9bf0;
}
}   // namespace f4m_14117cd60

// @f4 0x14117ce10
namespace f4m_14117ce10 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ad9bc8;
extern uint32_t DAT_145ad9bcc;

uint32_t FUN_14117ca40();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14117ce10()
{
    if ((DAT_145ad9bcc & 1) == 0) {
        DAT_145ad9bcc |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145ad9bc8 = FUN_14117ca40() ^ value2 ^ value;
    }
    return DAT_145ad9bc8;
}
}   // namespace f4m_14117ce10

// @f4 0x14117cec0
namespace f4m_14117cec0 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ad9be0;
extern uint32_t DAT_145ad9be4;

uint32_t FUN_14117c960();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14117cec0()
{
    if ((DAT_145ad9be4 & 1) == 0) {
        DAT_145ad9be4 |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = FUN_14108a550("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ad9be0 = FUN_14117c960() ^ value2 ^ value;
    }
    return DAT_145ad9be0;
}
}   // namespace f4m_14117cec0

// @f4 0x14117cf70
namespace f4m_14117cf70 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ad9bb8;
extern uint32_t DAT_145ad9bbc;

uint32_t FUN_14117ca40();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14117cf70()
{
    if ((DAT_145ad9bbc & 1) == 0) {
        DAT_145ad9bbc |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = FUN_14108a550("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145ad9bb8 = FUN_14117ca40() ^ value2 ^ value;
    }
    return DAT_145ad9bb8;
}
}   // namespace f4m_14117cf70
