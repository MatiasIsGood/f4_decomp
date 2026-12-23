// src/f4staging/f4blk_140050000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include "BSFixedString.h"

// @f4 0x140058030
namespace f4m_140058030 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_1400577d0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140058030(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1400577d0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140058030(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140058030

// @f4 0x140058110
namespace f4m_140058110 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_140057570(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140058110(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140057570(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140058110(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140058110

// @f4 0x140058260
namespace f4m_140058260 {
extern "C" void FUN_1414b2700(void*);
struct S { void* field0; };
S* FUN_140058260(S* self, void* p)
{
    self->field0 = p;
    FUN_1414b2700(p);
    return self;
}
}   // namespace f4m_140058260

// @f4 0x140058280
namespace f4m_140058280 {
extern "C" void FUN_1414b2500(void*);
struct S { void* field0; };
S* FUN_140058280(S* self, void* p)
{
    self->field0 = p;
    FUN_1414b2500(p);
    return self;
}
}   // namespace f4m_140058280

// @f4 0x1400582a0
namespace f4m_1400582a0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4c768;
// vtable of AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4c788;

void* FUN_140046020();
void FUN_140059480(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the InitActionI
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSConveyorBeltConveyorBelt(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c4c768;
    const void* self = creator;
    FUN_140059480(static_cast<char*>(FUN_140046020()) + 8, key, &self);
    *creator = &DAT_142c4c788;
    return creator;
}
}   // namespace f4m_1400582a0

// @f4 0x1400582f0
namespace f4m_1400582f0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4c768;

void* FUN_140046020();
void FUN_140059480(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): registers the creator under its key with the InitActionI factory manager.
const void** AutoRegisterFactory_BGSConveyorBeltConveyorBelt(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c4c768;
    const void* self = creator;
    FUN_140059480(static_cast<char*>(FUN_140046020()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1400582f0

// @f4 0x140058430
namespace f4m_140058430 {
// src: PC_PDB_2019 0x140058430 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142c4c6e8[];

extern __m128 DAT_142c4c7e0;
void* FUN_141b41ca0(void* self);

namespace BGSConveyorBelt {
class ConveyorBelt
{
public:
    ConveyorBelt();

    void* vtable00;
    uint64_t unk08;   // 08
    struct { uint64_t unk00; } spSurfVel;   // 10 hkRefPtr<hknpLinearSurfaceVelocity>
    uint8_t Target[0x8];   // 18 BSFixedString
    struct { __m128 unk00; } LinVelLS;   // 20 hkVector4f
    bool On;   // 30
    bool Reverse;   // 31
};
}


BGSConveyorBelt::ConveyorBelt::ConveyorBelt()
{
    unk08 = 0;
    ((void**)this)[0] = (void*)DAT_142c4c6e8;
    spSurfVel.unk00 = 0;
    FUN_141b41ca0(&Target);
    (&LinVelLS.unk00)[0] = DAT_142c4c7e0;
    On = false;
    Reverse = false;
}
}   // namespace f4m_140058430

// @f4 0x140058490
namespace f4m_140058490 {
uint64_t FUN_141d6d890(uint64_t);
uint64_t FUN_141d6d8d0(uint64_t);

extern __declspec(thread) uint8_t DAT_146a8d539;

uint64_t FUN_140058490(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(arg3);
    const uint8_t value411 = DAT_146a8d539;
    if (!(value411 != 0)) {
        if (!(arg2 == 0)) {
            if (!(static_cast<uint32_t>(arg3) != 0)) {
                FUN_141d6d8d0(arg2);
            } else {
                FUN_141d6d890(arg2);
            }
        }
    } else {
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 2;
    }
    return arg1;
}
}   // namespace f4m_140058490

// @f4 0x140058590
namespace f4m_140058590 {
class hkClass;

class hkReferencedObject140058590 {
public:
    virtual ~hkReferencedObject140058590();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140058590 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140058590 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140058590(hkReferencedObject140058590*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140058590* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_140058590

// @f4 0x140058610
namespace f4m_140058610 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
};


extern unsigned char DAT_142c4c6a8[];
void* FUN_141b41e60(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_140058610(Object* apArg1)
{
    FUN_141b41e60(&apArg1->m18);
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&apArg1->m0)[0] = DAT_142c4c6a8;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf0(1);
        return;
    }
}
}   // namespace f4m_140058610

// @f4 0x1400586c0
namespace f4m_1400586c0 {
extern "C" void FUN_141d6d8f0(void*);
extern "C" void FUN_141d6d8b0(void*);
struct S { void* field0; uint32_t field8; };
void FUN_1400586c0(S* self)
{
    void* p = self->field0;
    if (p) {
        if (self->field8 == 0) FUN_141d6d8f0(p);
        else FUN_141d6d8b0(p);
        self->field0 = nullptr;
        self->field8 = 2;
    }
}
}   // namespace f4m_1400586c0

// @f4 0x140058710
namespace f4m_140058710 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_140058710(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_140058710

// @f4 0x140058760
namespace f4m_140058760 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_140058760(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_140058760

// @f4 0x140058790
namespace f4m_140058790 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag set.
void FreeAlignedAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, true);
}
}   // namespace f4m_140058790

// @f4 0x1400587e0
namespace f4m_1400587e0 {
struct RefObj {
    void** vt;
    volatile long ref;
};

struct Holder {
    RefObj* ptr;
};

void FUN_1400587e0(Holder* self, RefObj* obj)
{
    if (obj && *(uint16_t*)((char*)obj + 0xa) != 0) {
        long old, nv;
        for (;;) {
            old = obj->ref;
            nv = (long)(((((uint32_t)old + 1u) ^ (uint32_t)old) & 0xffffu) ^ (uint32_t)old);
            if (_InterlockedCompareExchange(&obj->ref, nv, old) == old)
                break;
        }
    }
    RefObj* old = self->ptr;
    if (old && *(uint16_t*)((char*)old + 0xa) != 0) {
        long o, nv;
        for (;;) {
            o = old->ref;
            nv = (long)(((((uint32_t)o - 1u) ^ (uint32_t)o) & 0xffffu) ^ (uint32_t)o);
            if (_InterlockedCompareExchange(&old->ref, nv, o) == o)
                break;
        }
        if ((uint16_t)nv == 0) {
            void** vt = old->vt;
            ((void(*)(RefObj*))vt[3])(old);
        }
    }
    self->ptr = obj;
}
}   // namespace f4m_1400587e0

// @f4 0x1400588f0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400588f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* FUN_1400588f0(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400588f0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140058940
namespace f4m_140058940 {
class InitActionI;

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

struct ConveyorBeltActionRegistrar : IBSTCreator<InitActionI>
{
    ConveyorBeltActionRegistrar* FUN_140058940(uint32_t deletionFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

ConveyorBeltActionRegistrar* ConveyorBeltActionRegistrar::FUN_140058940(uint32_t deletionFlags)
{
    IBSTCreator<InitActionI>::~IBSTCreator();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140058940

// @f4 0x140058990
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_140058990 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* FUN_140058990(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140058990
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400589e0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400589e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* FUN_1400589e0(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400589e0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140058a30
namespace f4m_140058a30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140058610(void*, int);
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void* FUN_140058a30(void* apArg1, int apArg2)
{
    FUN_140058610(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140058a30

// @f4 0x140058a90
namespace f4m_140058a90 {
// FUN_140058a90: InitActionI, virtual function slot 0 (the deleting destructor). Deletes the
// owned action, then returns the object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class OwnedAction
{
public:
    virtual ~OwnedAction();
};

class InitActionI
{
public:
    virtual ~InitActionI()
    {
        delete action;
    }

    InitActionI* FUN_140058a90(unsigned int a_flags);

    OwnedAction* action;
};

InitActionI* InitActionI::FUN_140058a90(unsigned int a_flags)
{
    this->InitActionI::~InitActionI();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140058a90

// @f4 0x140058bd0
#pragma push_macro("InitActionI_DESTRUCTOR_DECLARED")
namespace f4m_140058bd0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef InitActionI_DESTRUCTOR_DECLARED
#define InitActionI_DESTRUCTOR_DECLARED
class InitActionI {
public:
    virtual ~InitActionI();
};
#endif

void FUN_140058bd0(void*, InitActionI* product)
{
    delete product;
}
}   // namespace f4m_140058bd0
#pragma pop_macro("InitActionI_DESTRUCTOR_DECLARED")

// @f4 0x140058bf0
namespace f4m_140058bf0 {
// An object holding a pointer member at offset 0x100.
struct Object140058bf0 {
    uint8_t unk000[0x100];
    void* unk100;

    void* FUN_140058bf0();
};

// Returns the pointer stored at 0x100.
void* Object140058bf0::FUN_140058bf0()
{
    return unk100;
}
}   // namespace f4m_140058bf0

// @f4 0x140058c00
namespace f4m_140058c00 {
struct Obj_140058c00 {
    char pad[0x20];
    uint16_t flags;
};

bool FUN_140058c00(const Obj_140058c00* self, uint32_t mask)
{
    return (mask & self->flags) != 0;
}
}   // namespace f4m_140058c00

// @f4 0x140058c10
namespace f4m_140058c10 {
struct Sub58c10 {
    char pad[0x20];
    uint16_t flags;
};
struct T58c10 {
    char pad[0xf0];
    Sub58c10* sub;
};

bool FUN_140058c10(T58c10* self, uint32_t mask) {
    Sub58c10* s = self->sub;
    bool result = false;
    if (s)
        result = (mask & s->flags) != 0;
    return result;
}
}   // namespace f4m_140058c10

// @f4 0x140058c30
namespace f4m_140058c30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_140058c30(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_140058c30

// @f4 0x140058c40
namespace f4m_140058c40 {
// BSTScatterTableEntry<uint, IBSTCreator<InitActionI>*>: one slot of the hash table.
struct UintIBSTCreatorInitActionIEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorInitActionIEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<InitActionI>*: the counts of a hash table.
struct UintIBSTCreatorInitActionIEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorInitActionIEntry* FUN_140058c40(UintIBSTCreatorInitActionIEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorInitActionIEntry* UintIBSTCreatorInitActionIEntryKernel::FUN_140058c40(UintIBSTCreatorInitActionIEntry* entries)
{
    UintIBSTCreatorInitActionIEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140058c40

// @f4 0x140058cb0
namespace f4m_140058cb0 {
// FUN_140058cb0: returns the constant 2.
// src: reasoned â€” immediate-return shape.
int FUN_140058cb0(void* self) { return 2; }
}   // namespace f4m_140058cb0

// @f4 0x140058cc0
namespace f4m_140058cc0 {
class InitActionI {
public:
    uint32_t FUN_140058cc0() const;
};

uint32_t InitActionI::FUN_140058cc0() const
{
    return 0;
}
}   // namespace f4m_140058cc0

// @f4 0x140058cd0
namespace f4m_140058cd0 {
struct T58cd0 {
    char pad[4];
    uint32_t count;
};

void* FUN_140058cd0(T58cd0* self, void* base, uint32_t arg) {
    uint64_t idx = (uint64_t)(self->count - 1) & (uint64_t)arg;
    return (char*)base + idx * 24;
}
}   // namespace f4m_140058cd0

// @f4 0x140058cf0
namespace f4m_140058cf0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_140058cf0(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_140058cf0

// @f4 0x140058d10
namespace f4m_140058d10 {
// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void FUN_140d06d40(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    uint8_t pad28[0x50 - 0x28];
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }

    __m128 m_quad;
};

class ExtraInitActions;

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);   // slot 2

    uint8_t pad08[0x10 - 0x08];
};

// src: PC_PDB_2019 (ExtraInitActions)
class ExtraInitActions
{
public:
    InitActionI* Find(uint32_t type) const;
    bool Remove(InitActionI* action);

    uint8_t pad00[0x18];
    InitActionI* upHead;    // 18
};

namespace BGSConveyorBelt
{
    // src: PC_PDB_2019 (BGSConveyorBelt::ConveyorBelt)
    class ConveyorBelt : public InitActionI
    {
    public:
        virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);

        void* spSurfVel;        // 10
        BSFixedString Target;   // 18
        hkVector4f LinVelLS;    // 20
        bool On;                // 30
        bool Reverse;           // 31
    };
}

// src: PC_PDB_2019 0x140058d10
void BGSConveyorBelt::ConveyorBelt::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions)
{
    while (InitActionI* action = arActions.Find(2))
        arActions.Remove(action);
    apLoadGameBuffer->FUN_140d06d40(Target);
    float z, x, y, w;
    apLoadGameBuffer->LoadDataEndian(&x, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&y, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&z, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&w, 4, 4);
    LinVelLS.set(x, y, z, w);
    apLoadGameBuffer->LoadDataEndian(&On, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&Reverse, 1, 1);
}
}   // namespace f4m_140058d10

// @f4 0x140058e20
namespace f4m_140058e20 {
// Does nothing (an empty override or callback).
void FUN_140058e20()
{
}
}   // namespace f4m_140058e20

// @f4 0x140058e30
namespace f4m_140058e30 {
void FUN_141d6d8d0(void* p);
void FUN_141d6d890(void* p);

struct T58e30 {
    void* ptr;
    uint32_t flag;
};

void FUN_140058e30(T58e30* self) {
    void* p = self->ptr;
    if (!p)
        return;
    if (self->flag == 0)
        return FUN_141d6d8d0(p);
    return FUN_141d6d890(p);
}
}   // namespace f4m_140058e30

// @f4 0x140058e50
namespace f4m_140058e50 {
// addr: 0x140058e50
// src: public PC_PDB_2019 0x140058e50

class BSFixedString_140058e50 {
public:
    void* pData;
};

class NiAVObject_140058e50 {
public:
    virtual void unk00();
    virtual void DeleteThis() throw();
    volatile long m_refCount;  // 0x08
};

class BSFlattenedBoneRef_140058e50 {
public:
    BSFlattenedBoneRef_140058e50() : spNode(0), unk08(-1) {}
    ~BSFlattenedBoneRef_140058e50() throw()
    {
        NiAVObject_140058e50* pObject = spNode;
        if (pObject && _InterlockedDecrement(&pObject->m_refCount) == 0)
            pObject->DeleteThis();
    }

    NiAVObject_140058e50* spNode;  // 0x00
    int unk08;                     // 0x08
};

class TESObjectREFR_140058e50 {
public:
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk3A();
    virtual void unk3B();
    virtual void unk3C();
    virtual void unk3D();
    virtual void unk3E();
    virtual void unk3F();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk4A();
    virtual void unk4B();
    virtual void unk4C();
    virtual void unk4D();
    virtual void unk4E();
    virtual void unk4F();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk5A();
    virtual void unk5B();
    virtual void unk5C();
    virtual void unk5D();
    virtual void unk5E();
    virtual void unk5F();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk6A();
    virtual void unk6B();
    virtual void unk6C();
    virtual void unk6D();
    virtual void unk6E();
    virtual void unk6F();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk7A();
    virtual void unk7B();
    virtual void unk7C();
    virtual void unk7D();
    virtual void unk7E();
    virtual void unk7F();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void unk86();
    virtual void unk87();
    virtual void unk88();
    virtual void unk89();
    virtual void unk8A();
    virtual void unk8B();
    virtual NiAVObject_140058e50* Get3D() throw();
};

class ConveyorBelt_140058e50 {
public:
    unsigned int FUN_140058e50(TESObjectREFR_140058e50& arReference);
    virtual void unk00();
    virtual void unk08();
    void* unk08_pad;                       // 0x08
    void* spSurfVel;                       // 0x10
    BSFixedString_140058e50 Target;        // 0x18
    __m128 LinVelLS;                       // 0x20
    bool On;                               // 0x30
    bool Reverse;                          // 0x31
};

struct CollisionFunctor_140058e50 {
    ConveyorBelt_140058e50* pBelt;
    unsigned int* pResult;

    CollisionFunctor_140058e50(ConveyorBelt_140058e50* apBelt, unsigned int* apResult)
        : pBelt(apBelt), pResult(apResult) {}
    void operator()(NiAVObject_140058e50* apObject) const;
};

extern "C" bool FUN_141ba1420(NiAVObject_140058e50* apRoot, BSFixedString_140058e50 const& arName, BSFlattenedBoneRef_140058e50& arRef) throw();
extern "C" void FUN_140058030(NiAVObject_140058e50* apRoot, CollisionFunctor_140058e50& arFunctor) throw();

unsigned int ConveyorBelt_140058e50::FUN_140058e50(TESObjectREFR_140058e50& arReference)
{
    unsigned int res = 5;
    if (spSurfVel)
    {
        NiAVObject_140058e50* pRoot = arReference.Get3D();
        if (pRoot)
        {
            BSFlattenedBoneRef_140058e50 refData;
            if (FUN_141ba1420(pRoot, Target, refData))
            {
                CollisionFunctor_140058e50 functor(this, &res);
                FUN_140058030(refData.spNode, functor);
            }
            else
            {
                res = 2;
            }
        }
        else
        {
            res = 1;
        }
    }
    return res;
}
}   // namespace f4m_140058e50

// @f4 0x140058f10
namespace f4m_140058f10 {
struct SubData {
    uint8_t pad0[0x20];
    uint8_t flags;
};

struct Target {
    uint8_t pad0[0xf0];
    SubData* subData;
};

class Handler {
public:
    virtual void VFunc0();
    virtual void Process(Target* target);
};

static inline bool HasFlag(Target* target)
{
    SubData* sub = target->subData;
    if (sub) {
        return sub->flags & 1;
    }
    return false;
}

void FUN_140058f10(Handler* handler, Target* target)
{
    if (HasFlag(target)) {
        handler->Process(target);
    }
}
}   // namespace f4m_140058f10
