// src/f4staging/f4blk_1403d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x1403d7020
namespace f4m_1403d7020 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<NiNode*, TESObjectREFR*>: one slot of the hash table.
struct NiNodeTESObjectREFREntry {
    void* key;
    void* value;
    NiNodeTESObjectREFREntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    NiNodeTESObjectREFREntry* FUN_1403d7020(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
NiNodeTESObjectREFREntry* NiNodeTESObjectREFREntry::FUN_1403d7020(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1403d7020

// @f4 0x1403d7070
namespace f4m_1403d7070 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<bhkPhysicsSystem*, bhkPhysicsSystem*>: one slot of the hash table.
struct BhkPhysicsSystemBhkPhysicsSystemEntry {
    void* key;
    void* value;
    BhkPhysicsSystemBhkPhysicsSystemEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BhkPhysicsSystemBhkPhysicsSystemEntry* FUN_1403d7070(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BhkPhysicsSystemBhkPhysicsSystemEntry* BhkPhysicsSystemBhkPhysicsSystemEntry::FUN_1403d7070(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1403d7070

// @f4 0x1403d70c0
namespace f4m_1403d70c0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* FUN_1403d70c0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry::FUN_1403d70c0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1403d70c0

// @f4 0x1403d7110
namespace f4m_1403d7110 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* FUN_1403d7110(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry::FUN_1403d7110(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1403d7110

// @f4 0x1403d7160
namespace f4m_1403d7160 {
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

void* FUN_1403d7160(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1403d7160

// @f4 0x1403d71d0
namespace f4m_1403d71d0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

// Reference-counted object released by the holder (deleting destructor in slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();

    long refCount;
};

// Holder of one counted reference and a second pointer that is cleared on destruction.
struct RefHolder {
    RefCountedObject* object;
    void* unk08;

    RefHolder* FUN_1403d71d0(uint32_t flags);
};

// Scalar deleting destructor: clears the second pointer, drops the reference and frees the block when asked.
RefHolder* RefHolder::FUN_1403d71d0(uint32_t flags)
{
    unk08 = 0;
    RefCountedObject* current = object;
    if (current && _InterlockedDecrement(&current->refCount) == 0)
        delete current;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1403d71d0

// @f4 0x1403d7250
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1403d7250 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_1403d7250(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403d7250
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d72c0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403d72c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectCELL;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESObjectCELL, 63>* FUN_1403d72c0(ConcreteFormFactory<TESObjectCELL, 63>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403d72c0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403d7330
namespace f4m_1403d7330 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfFOCollisionListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfFOCollisionListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1403d7330

// @f4 0x1403d7370
namespace f4m_1403d7370 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* FUN_1403d7370(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1403d7370

// @f4 0x1403d73f0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1403d73f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_1403d73f0(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403d73f0
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d7460
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1403d7460 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_1403d7460(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403d7460
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d74d0
namespace f4m_1403d74d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407cb250(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403d74d0(void* object, uint32_t flags)
{
    FUN_1407cb250(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403d74d0

// @f4 0x1403d7530
namespace f4m_1403d7530 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Object made of three parts: a base block, a member at 0x40 and a member at 0x80.
struct CompositeObject
{
    uint8_t baseData[0x40];
    uint8_t middle[0x40];  // 0x40
    uint8_t tail[0x40];    // 0x80
};

void FUN_1403d49f0(void* tail);
void FUN_1403023b0(void* middle);
void FUN_1403d4b20(CompositeObject* object);

// Deleting destructor: destroys the members in reverse order, then the base, and frees the object when asked to.
CompositeObject* FUN_1403d7530(CompositeObject* object, uint32_t flags)
{
    FUN_1403d49f0(object->tail);
    FUN_1403023b0(object->middle);
    FUN_1403d4b20(object);
    if (flags & 1)
        GameHeapFree(object);
    return object;
}
}   // namespace f4m_1403d7530

// @f4 0x1403d75a0
namespace f4m_1403d75a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1403d75a0(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1403d75a0

// @f4 0x1403d75f0
namespace f4m_1403d75f0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c87358[];
    extern char DAT_142c87340[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_140434fc0(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_1403d75f0 {
    void* vptr;

    FUN_1403d75f0(int flag);
};

FUN_1403d75f0::FUN_1403d75f0(int flag)
{
    vptr = DAT_142c87358;
    FUN_140434fc0(this);
    vptr = DAT_142c87340;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1403d75f0

// @f4 0x1403d7660
namespace f4m_1403d7660 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403acb40(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403d7660(void* object, uint32_t flags)
{
    FUN_1403acb40(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403d7660

// @f4 0x1403d76c0
namespace f4m_1403d76c0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0a90;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1403d76c0(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    DAT_1458d0a90 = 0;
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
}   // namespace f4m_1403d76c0

// @f4 0x1403d7730
namespace f4m_1403d7730 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c86b00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1403d7730(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c86b00;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1403d7730

// @f4 0x1403d7780
namespace f4m_1403d7780 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403d5980(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403d7780(void* object, uint32_t flags)
{
    FUN_1403d5980(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403d7780

// @f4 0x1403d77e0
namespace f4m_1403d77e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140124690(void*);
void FUN_14074b700(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1403d77e0(void* apArg1, int apArg2)
{
    FUN_14074b700(apArg1, apArg2);
    FUN_140124690(apArg1);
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
}   // namespace f4m_1403d77e0

// @f4 0x1403d7840
namespace f4m_1403d7840 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual void Destroy();
    virtual void* Allocate(int32_t size);
    virtual void Free(void* address, int32_t size);
};

struct HavokThreadMemory
{
    HavokAllocator* GetHeap() const
    {
        const size_t heapOffset = 0x58;
        return *reinterpret_cast<HavokAllocator* const*>(
            reinterpret_cast<const char*>(this) + heapOffset);
    }
};

struct HavokSlot
{
    const void* const* vtable;
    void* object;
    void* callback;
};

extern const void* const DAT_142c86ac8[];
extern unsigned long DAT_145b02960;

HavokSlot* FUN_1403d7840(HavokSlot* slot, uint32_t deletionFlags)
{
    slot->vtable = DAT_142c86ac8;
    if (deletionFlags & 1)
    {
        HavokThreadMemory* memory = static_cast<HavokThreadMemory*>(TlsGetValue(DAT_145b02960));
        memory->GetHeap()->Free(slot, sizeof(HavokSlot));
    }
    return slot;
}
}   // namespace f4m_1403d7840

// @f4 0x1403d7880
namespace f4m_1403d7880 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403acd40(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403d7880(void* object, uint32_t flags)
{
    FUN_1403acd40(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403d7880

// @f4 0x1403d78e0
namespace f4m_1403d78e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c86ac8[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1403d78e0(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c86ac8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace f4m_1403d78e0

// @f4 0x1403d7990
namespace f4m_1403d7990 {
struct Object;

struct Entry
{
    uint8_t unknown000[0x128];
    Object** data;
    uint8_t unknown130[2];
    uint16_t count;
};

struct Inner
{
    uint8_t unknown000[0x1c0];
    Entry* entry;
};

struct Object
{
    uint8_t unknown000[0xd0];
    Inner* inner;
};

Object* FUN_1403d7990(Object* object)
{
    Inner* inner = object->inner;
    Object* result = nullptr;
    if (inner != nullptr && inner->entry != nullptr)
    {
        Entry* entry = inner->entry;
        if (0 < entry->count)
            result = entry->data[0];
    }
    return result;
}
}   // namespace f4m_1403d7990

// @f4 0x1403d79d0
namespace f4m_1403d79d0 {
struct ArrayItem;
struct ScrapAllocatorVTable;

struct ScrapArray
{
    void* scratchHeap;
    ArrayItem** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

extern const ScrapAllocatorVTable DAT_142c49db8;

struct ArrayGrowth
{
    const ScrapAllocatorVTable* vtable;
    ScrapArray* array;

    explicit ArrayGrowth(ScrapArray* owner) : vtable(&DAT_142c49db8), array(owner) {}
};

uint32_t FUN_141b10d80(uint32_t* count, ArrayGrowth* allocator, uint32_t capacity, uint32_t elementSize);

uint32_t FUN_1403d79d0(ScrapArray* array, ArrayItem* const& item)
{
    ArrayGrowth allocator(array);
    const uint32_t index = FUN_141b10d80(&array->count, &allocator, array->capacity, sizeof(ArrayItem*));
    if (index != uint32_t(-1))
    {
        new (array->entries + index) ArrayItem*(item);
    }
    return index;
}
}   // namespace f4m_1403d79d0

// @f4 0x1403d7a30
namespace f4m_1403d7a30 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_1403d7a30(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->u10 = apArg1->u10;
	v2->u14 = (unsigned char)apArg1->u14;
	}
	return v1;
}
}   // namespace f4m_1403d7a30

// @f4 0x1403d7ac0
namespace f4m_1403d7ac0 {
// `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData {
    TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(const TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::Add(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData));
    new (&static_cast<TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData*>(data)[index]) TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(static_cast<TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&&>(item));
    return index;
}
}   // namespace f4m_1403d7ac0

// @f4 0x1403d7b20
namespace f4m_1403d7b20 {
// Scrap heap allocator block.  src: RTTI (vtable name of the scrap allocator functor)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* dataBlock;
    uint32_t blockCapacity;
    uint32_t pad;

    uint32_t* data() { return static_cast<uint32_t*>(dataBlock); }
    uint32_t getCapacity() { return blockCapacity; }
};

// 32-bit value array using the scrap allocator.  src: reasoned name (field offsets from the target)
class ScrapU32Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_1403d7b20(uint32_t* value);
};

// Append a value, growing the backing block through the scrap allocator.
uint32_t ScrapU32Array::FUN_1403d7b20(uint32_t* value) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, getCapacity(), 4);
    uint32_t* dst = data() + index;
    if (dst != nullptr)
        *dst = *value;
    return index;
}
}   // namespace f4m_1403d7b20

// @f4 0x1403d7b80
namespace f4m_1403d7b80 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>
struct NiNodeNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<NiNode>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiNodeNiPtrArray::Add(const NiPointer<NiNode>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiNode>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiNode>*>(data)[index]) NiPointer<NiNode>(item);
    }
    return index;
}
}   // namespace f4m_1403d7b80

// @f4 0x1403d7bf0
namespace f4m_1403d7bf0 {
// A reference-counted engine object stored by pointer.  Only the reference
// count is touched here; it sits at 0x28 in the engine's layout.
struct RefObject {
    void* vtable;              // 0x00
    uint8_t unk08[0x20];       // 0x08
    long refCount;             // 0x28
};

// An engine array of RefObject pointers: the heap allocator first, then the
// element count.  src: reasoned from the shared BSTArray base types.
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Appends a reference and takes its own reference on it, returning the new
// element's index (or -1).  src: reasoned name
uint32_t FUN_1403d7bf0(RefArray* array, RefObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefObject*));
    if (index != static_cast<uint32_t>(-1)) {
        RefObject** slot = reinterpret_cast<RefObject**>(array->data) + index;
        if (slot) {
            *slot = item;
            RefObject* object = item;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace f4m_1403d7bf0

// @f4 0x1403d7c60
namespace f4m_1403d7c60 {
// NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const NiPoint3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiPoint3ArrayScrap::Add(const NiPoint3& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPoint3*>(data)[index]) NiPoint3(item);
    }
    return index;
}
}   // namespace f4m_1403d7c60

// @f4 0x1403d7ce0
namespace f4m_1403d7ce0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1403dd2e0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1403d7ce0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1403dd2e0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1403d7ce0

// @f4 0x1403d7d10
namespace f4m_1403d7d10 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1403dd370(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1403d7d10(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1403dd370(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1403d7d10

// @f4 0x1403d7d40
namespace f4m_1403d7d40 {
struct RefCounted
{
    uint8_t unknown000[0x28];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct Wrapper
{
    RefCounted* unknown000;
};

Wrapper* FUN_1403dd6d0();

uint32_t FUN_1403d7d40(TargetObject* object, RefCounted** source)
{
    Wrapper* wrapper = FUN_1403dd6d0();
    if (wrapper != NULL)
    {
        wrapper->unknown000 = *source;
        RefCounted* value = *source;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        wrapper->unknown000 = value;
    }
    return object->unknown038 - 1;
}
}   // namespace f4m_1403d7d40

// @f4 0x1403d7d80
namespace f4m_1403d7d80 {
struct RefCounted
{
    uint8_t unknown000[0x28];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct Wrapper
{
    RefCounted* unknown000;
};

Wrapper* FUN_1403dd760();

uint32_t FUN_1403d7d80(TargetObject* object, RefCounted** source)
{
    Wrapper* wrapper = FUN_1403dd760();
    if (wrapper != NULL)
    {
        wrapper->unknown000 = *source;
        RefCounted* value = *source;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        wrapper->unknown000 = value;
    }
    return object->unknown038 - 1;
}
}   // namespace f4m_1403d7d80

// @f4 0x1403d7df0
namespace f4m_1403d7df0 {
// Node of a BSTList; the list head is a sentinel of the same type. // src: PDB 1.10.155
struct BSTListNode
{
    BSTListNode* pNext;
    BSTListNode* pPrev;
};

// Intrusive list storing NiPointer<TESObjectREFR> values. // src: PDB 1.10.155
struct BSTList
{
    BSTListNode* pList;
};

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::CreateList // src: PDB 1.10.155
extern bool FUN_1403d9ca0(BSTList* self);

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::CreateNode // src: PDB 1.10.155
extern BSTListNode* FUN_1403d9d10(BSTList* self, const void* aValue);

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::AddBack // src: PDB 1.10.155
bool FUN_1403d7df0(BSTList* self, const void* aValue)
{
    if (self->pList != nullptr || FUN_1403d9ca0(self))
    {
        BSTListNode* node = FUN_1403d9d10(self, aValue);
        if (node != nullptr)
        {
            node->pNext = self->pList;
            node->pPrev = self->pList->pPrev;
            self->pList->pPrev->pNext = node;
            self->pList->pPrev = node;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1403d7df0

// @f4 0x1403d7eb0
namespace f4m_1403d7eb0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1403d7eb0 {
    explicit ListNode1403d7eb0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1403d7eb0* next;  // 08

    void FUN_1403d7eb0(void* const& value, ListNode1403d7eb0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1403d7eb0::FUN_1403d7eb0(void* const& value, ListNode1403d7eb0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1403d7eb0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode1403d7eb0), 0, false);
        node->next = memory ? new (memory) ListNode1403d7eb0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1403d7eb0

// @f4 0x1403d7f80
namespace f4m_1403d7f80 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct ListEntry_1403d7f80
{
    ListEntry_1403d7f80* next;   
    ListEntry_1403d7f80* prev;   
    void* value;                 
};

struct List_1403d7f80
{
    ListEntry_1403d7f80* head;   
    ListEntry_1403d7f80* tail;   
    uint32_t count;              
    uint32_t unk14;
};

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);

void FUN_1403d7f80(List_1403d7f80* list, void** value)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ListEntry_1403d7f80* entry = (ListEntry_1403d7f80*)FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);

    entry->value = *value;
    entry->next = 0;
    entry->prev = list->tail;

    if (list->tail)
    {
        list->tail->next = entry;
        ++list->count;
        list->tail = entry;
    }
    else
    {
        ++list->count;
        list->head = entry;
        list->tail = entry;
    }
}
}   // namespace f4m_1403d7f80
