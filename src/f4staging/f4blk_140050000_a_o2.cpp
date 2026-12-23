// src/f4staging/f4blk_140050000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x14005a020
namespace f4m_14005a020 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14005a020(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14005a020

// @f4 0x14005a070
namespace f4m_14005a070 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14005a070(ManagedObject* const& object)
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
}   // namespace f4m_14005a070

// @f4 0x14005a0f0
namespace f4m_14005a0f0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14005a0f0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14005a0f0

// @f4 0x14005a110
namespace f4m_14005a110 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14005a110(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14005a110

// @f4 0x14005a160
namespace f4m_14005a160 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4cab8;
// vtable of AutoRegisterCreator<BGSMotorAction::FanMotor, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4cad8;

void* FUN_140046020();
void FUN_140059480(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSMotorAction::FanMotor, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the InitActionI
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSMotorActionFanMotor(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c4cab8;
    const void* self = creator;
    FUN_140059480(static_cast<char*>(FUN_140046020()) + 8, key, &self);
    *creator = &DAT_142c4cad8;
    return creator;
}
}   // namespace f4m_14005a160

// @f4 0x14005a1b0
namespace f4m_14005a1b0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4cab8;

void* FUN_140046020();
void FUN_140059480(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): registers the creator under its key with the InitActionI factory manager.
const void** AutoRegisterFactory_BGSMotorActionFanMotor(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c4cab8;
    const void* self = creator;
    FUN_140059480(static_cast<char*>(FUN_140046020()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_14005a1b0

// @f4 0x14005a2b0
namespace f4m_14005a2b0 {
// FanMotor vtable.  src: RTTI (??_7FanMotor@BGSMotorAction@@6B@)
extern "C" char DAT_142c4ca58[];

// The initial 16-byte vector.  src: literal data
extern "C" __m128 DAT_142c4cb10;

// The BSFixedString default constructor.  src: traced callee
extern "C" void FUN_141b41ca0(void* pString);

// The fan-motor action.  src: RTTI (FanMotor@BGSMotorAction)
struct FanMotor {
    void* m_pVTable;       // +0x00
    void* m_pField08;      // +0x08
    void* m_pField10;      // +0x10
    uint64_t m_string18;   // +0x18
    __m128 m_vField20;     // +0x20
    uint8_t m_ucField30;   // +0x30
};

// Constructs the fan-motor action.  src: RTTI (FanMotor@BGSMotorAction)
FanMotor* FUN_14005a2b0(FanMotor* self)
{
    void** pVTable = &self->m_pVTable;
    self->m_pField08 = 0;
    *pVTable = DAT_142c4ca58;
    self->m_pField10 = 0;

    FUN_141b41ca0(&self->m_string18);

    __m128* pVector = &self->m_vField20;
    *pVector = DAT_142c4cb10;
    self->m_ucField30 = 0;
    return self;
}
}   // namespace f4m_14005a2b0

// @f4 0x14005a390
namespace f4m_14005a390 {
class hkClass;

class hkReferencedObject14005a390 {
public:
    virtual ~hkReferencedObject14005a390();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005a390 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005a390 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005a390(hkReferencedObject14005a390*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005a390* object = slot;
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
}   // namespace f4m_14005a390

// @f4 0x14005a400
namespace f4m_14005a400 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
namespace BGSMotorAction
{
struct FanMotor;
struct Object2_14005a400;

struct FanMotor
{
    ~FanMotor();
    void* m0; // +0x0
    Object2_14005a400* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2_14005a400
{
    virtual void vf0(int);
};


extern unsigned char DAT_142c4c6a8[];
void* FUN_141b41e60(void*);

struct HkReferencedObject_14005a400
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference_14005a400(void* p)
{
    HkReferencedObject_14005a400* o = (HkReferencedObject_14005a400*)p;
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

// src: PC_PDB_2019 0x14005a400
FanMotor::~FanMotor()
{
    FUN_141b41e60(&this->m18);
    if (this->m10 != 0)
    {
        HkRemoveReference_14005a400(this->m10);
    }
    this->m10 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&this->m0)[0] = DAT_142c4c6a8;
    if (this->m8 != 0)
    {
        this->m8->vf0(1);
        return;
    }
}
}
}   // namespace f4m_14005a400

// @f4 0x14005a4c0
namespace f4m_14005a4c0 {
extern "C" uint32_t DAT_145b02960;
extern "C" void* (*__imp_TlsGetValue)(uint32_t index);

struct I { virtual void f1(uint32_t) = 0; virtual void f2(uint32_t) = 0; };

void FUN_14005a4c0(uint64_t a)
{
    void* tls = __imp_TlsGetValue(DAT_145b02960);
    I* p = *(I**)((char*)tls + 0x58);
    p->f2((uint32_t)a);
}
}   // namespace f4m_14005a4c0

// @f4 0x14005a4f0
namespace f4m_14005a4f0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long DAT_145b02960;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005a4f0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005a4f0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void FUN_14005a4f0(uint64_t a2);
};

void Cls14005a4f0::FUN_14005a4f0(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(DAT_145b02960);
    DispatchTarget_14005a4f0* tgt = *(DispatchTarget_14005a4f0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005a4f0

// @f4 0x14005a540
namespace f4m_14005a540 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long DAT_145b02960;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005a540 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005a540 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void FUN_14005a540(uint64_t a2);
};

void Cls14005a540::FUN_14005a540(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(DAT_145b02960);
    DispatchTarget_14005a540* tgt = *(DispatchTarget_14005a540**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005a540

// @f4 0x14005a590
namespace f4m_14005a590 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long DAT_145b02960;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005a590 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005a590 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void FUN_14005a590(uint64_t a2);
};

void Cls14005a590::FUN_14005a590(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(DAT_145b02960);
    DispatchTarget_14005a590* tgt = *(DispatchTarget_14005a590**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005a590

// @f4 0x14005a5e0
namespace f4m_14005a5e0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long DAT_145b02960;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005a5e0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005a5e0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void FUN_14005a5e0(uint64_t a2);
};

void Cls14005a5e0::FUN_14005a5e0(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(DAT_145b02960);
    DispatchTarget_14005a5e0* tgt = *(DispatchTarget_14005a5e0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005a5e0

// @f4 0x14005a630
namespace f4m_14005a630 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_14005a630(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_14005a630

// @f4 0x14005a700
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_14005a700 {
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

IBSTCreator<InitActionI>* FUN_14005a700(IBSTCreator<InitActionI>* object, unsigned int flags)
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
}   // namespace f4m_14005a700
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x14005a750
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_14005a750 {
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

IBSTCreator<InitActionI>* FUN_14005a750(IBSTCreator<InitActionI>* object, unsigned int flags)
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
}   // namespace f4m_14005a750
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x14005a7a0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_14005a7a0 {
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

IBSTCreator<InitActionI>* FUN_14005a7a0(IBSTCreator<InitActionI>* object, unsigned int flags)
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
}   // namespace f4m_14005a7a0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x14005a7f0
namespace f4m_14005a7f0 {
extern "C" char DAT_142c4a7c0[];
extern "C" uint32_t DAT_145b02960;
extern "C" void* (*__imp_TlsGetValue)(uint32_t index);

struct Self { void* vtbl; char pad[2]; uint16_t idx; };
struct I { virtual void f1() = 0; virtual void f2() = 0; virtual void f3(Self*, uint32_t) = 0; };

Self* FUN_14005a7f0(Self* self, uint32_t flag)
{
    self->vtbl = DAT_142c4a7c0;
    if (flag & 1) {
        uint32_t key = 0x40;
        uint16_t idx = self->idx;
        if (idx != 0xffff)
            key = idx;
        void* tls = __imp_TlsGetValue(DAT_145b02960);
        I* p = *(I**)((char*)tls + 0x58);
        p->f3(self, key);
    }
    return self;
}
}   // namespace f4m_14005a7f0

// @f4 0x14005a850
namespace f4m_14005a850 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_14005a400(void* object);

void* FUN_14005a850(void* object, unsigned int flags)
{
    FUN_14005a400(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14005a850

// @f4 0x14005a8b0
namespace f4m_14005a8b0 {
// The hkBaseObject vtable installed while the object is torn down.
extern char DAT_142c4a7c0[];

// The Havok memory router's TLS index.
extern unsigned int DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The allocator interface used by the memory router.
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread Havok memory router; only the heap allocator at 0x58 is used here.
struct hkMemoryRouter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap; // 0x58
};

// A Havok reference-counted object: vtable at 0, packed memory size in the
// high half of m_memSizeAndRefCount.
struct hkReferencedObject
{
    void* vtable;                      // 0x00
    unsigned int m_memSizeAndRefCount; // 0x08

    void* FUN_14005a8b0(unsigned int flags);
};

// src: PC_PDB_2019 0x14005a8b0
void* hkReferencedObject::FUN_14005a8b0(unsigned int flags)
{
    vtable = DAT_142c4a7c0;

    if (flags & 1)
    {
        int size = sizeof(hkReferencedObject);
        uint16_t memSize = (uint16_t)(m_memSizeAndRefCount >> 16);
        if (memSize != 0xFFFF)
            size = memSize;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_14005a8b0

// @f4 0x14005a910
namespace f4m_14005a910 {
// The hkBaseObject vtable installed while the object is torn down.
extern char DAT_142c4a7c0[];

// The Havok memory router's TLS index.
extern unsigned int DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The allocator interface used by the memory router.
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread Havok memory router; only the heap allocator at 0x58 is used here.
struct hkMemoryRouter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap; // 0x58
};

// A Havok action: vtable at 0, packed memory size in the high half of
// m_memSizeAndRefCount, and the action's user data at 0x10.
struct hknpAction
{
    void* vtable;                      // 0x00
    unsigned int m_memSizeAndRefCount; // 0x08
    unsigned __int64 m_userData;       // 0x10

    void* FUN_14005a910(unsigned int flags);
};

// src: PC_PDB_2019 0x14005a910
void* hknpAction::FUN_14005a910(unsigned int flags)
{
    vtable = DAT_142c4a7c0;

    if (flags & 1)
    {
        int size = sizeof(hknpAction);
        uint16_t memSize = (uint16_t)(m_memSizeAndRefCount >> 16);
        if (memSize != 0xFFFF)
            size = memSize;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_14005a910

// @f4 0x14005a970
namespace f4m_14005a970 {
// The hkBaseObject vtable installed while the object is torn down.
extern char DAT_142c4a7c0[];

// The Havok memory router's TLS index.
extern unsigned int DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The allocator interface used by the memory router.
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread Havok memory router; only the heap allocator at 0x58 is used here.
struct hkMemoryRouter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap; // 0x58
};

// A Havok reference-counted object: vtable at 0, packed memory size in the
// high half of m_memSizeAndRefCount.
struct hkReferencedObject
{
    void* vtable;                      // 0x00
    unsigned int m_memSizeAndRefCount; // 0x08
};

// A Havok action: the base reference-counted object plus user data.
struct hknpAction : hkReferencedObject
{
    unsigned __int64 m_userData; // 0x10
};

// The body identifier attached to a unary action.
struct hknpBodyId
{
    unsigned int m_value;
};

// A unary action: the action plus the body it applies to.
struct hknpUnaryAction : hknpAction
{
    hknpBodyId m_bodyId; // 0x18

    void* FUN_14005a970(unsigned int flags);
};

// src: PC_PDB_2019 0x14005a970
void* hknpUnaryAction::FUN_14005a970(unsigned int flags)
{
    vtable = DAT_142c4a7c0;

    if (flags & 1)
    {
        int size = sizeof(hknpUnaryAction);
        uint16_t memSize = (uint16_t)(m_memSizeAndRefCount >> 16);
        if (memSize != 0xFFFF)
            size = memSize;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_14005a970

// @f4 0x14005a9d0
namespace f4m_14005a9d0 {
extern __declspec(thread) unsigned char DAT_146a8d539;
void FUN_1414d50b0(__int64, __int64, __int64);
__int64 FUN_141d6d880(__int64);
void FUN_141d6d890(__int64);
void FUN_141d6d8b0(__int64);
void FUN_141d6d8f0(__int64);

int FUN_14005a9d0(__int64 obj, __int64 value)
{
    unsigned char flag;
    __int64 value2;
    unsigned int value3;
    __int64 value4;
    __int64 value5;
    flag = *(unsigned char*)((char*)obj + 0x31) == 0;
    if (flag != 0) {
        value2 = value;
        value3 = 1;
        if (DAT_146a8d539 == 0) {
            if (value == 0) goto done;
            FUN_141d6d890(value);
            goto done;
        }
        value2 = 0;
        value3 = (unsigned int)value2 + 2;
        done:
        FUN_1414d50b0(FUN_141d6d880(value), (__int64)&value4, obj);
        *(unsigned char*)((char*)obj + 0x31) = 1;
        if (value2 != 0) {
            value5 = value2;
            if (value3 == 0) {
                FUN_141d6d8f0(value5);
                goto done2;
            }
            FUN_141d6d8b0(value5);
        }
        done2:;
    }
    return (unsigned int)flag;
}
}   // namespace f4m_14005a9d0

// @f4 0x14005ab30
#pragma push_macro("InitActionI_DESTRUCTOR_DECLARED")
namespace f4m_14005ab30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef InitActionI_DESTRUCTOR_DECLARED
#define InitActionI_DESTRUCTOR_DECLARED
class InitActionI {
public:
    virtual ~InitActionI();
};
#endif

void FUN_14005ab30(void*, InitActionI* product)
{
    delete product;
}
}   // namespace f4m_14005ab30
#pragma pop_macro("InitActionI_DESTRUCTOR_DECLARED")

// @f4 0x14005ab50
namespace f4m_14005ab50 {
// src: PC_PDB_2019 0x14005ab50
// Shared/Havok/BGSMotorAction.cpp

class hknpBSWorld;
class hknpAction;

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

// Havok returns its result object through a hidden pointer.
struct hkResult
{
    int m_enum;

    hkResult(int aeResult) : m_enum(aeResult) {}
    hkResult(const hkResult& arResult) : m_enum(arResult.m_enum) {}
};

class hknpAction
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class hknpUnaryAction : public hknpAction
{
};

class hknpActionManager
{
public:
    hkResult removeAction(hknpAction* apAction); // 0x1414d5440
};

hknpActionManager* FUN_141d6d880(hknpBSWorld* apWorld); // 0x141d6d880: the world's action manager
void FUN_141d6d890(hknpBSWorld* apWorld);               // 0x141d6d890: lock the world for write
void FUN_141d6d8b0(hknpBSWorld* apWorld);               // 0x141d6d8b0: unlock the world write lock
void FUN_141d6d8f0(hknpBSWorld* apWorld);               // 0x141d6d8f0: unlock the world read lock

extern __declspec(thread) unsigned char DAT_146a8d539; // the thread's world-mark guard flag

namespace BGSMotorAction
{
    class Action : public hknpUnaryAction
    {
    public:
        bool Detach(hknpBSWorld* apWorld);

        hkVector4f VelForce; // 0x20
        bool bOn;            // 0x30
        bool bAttached;      // 0x31
    };
}

bool BGSMotorAction::Action::Detach(hknpBSWorld* apWorld)
{
    bool bAttached = this->bAttached;
    if (bAttached)
    {
        hknpBSWorld* pLockedWorld = apWorld;
        int eMarkType = 1;
        if (!DAT_146a8d539)
        {
            if (pLockedWorld)
            {
                FUN_141d6d890(pLockedWorld);
            }
        }
        else
        {
            pLockedWorld = 0;
            eMarkType = 2;
        }

        FUN_141d6d880(apWorld)->removeAction(this);
        this->bAttached = false;

        if (pLockedWorld)
        {
            if (eMarkType == 0)
            {
                FUN_141d6d8f0(pLockedWorld);
            }
            else
            {
                FUN_141d6d8b0(pLockedWorld);
            }
        }
    }
    return bAttached;
}
}   // namespace f4m_14005ab50

// @f4 0x14005ac00
namespace f4m_14005ac00 {
// FUN_14005ac00: returns the constant 1.
// src: reasoned â€” immediate-return shape.
int FUN_14005ac00(void* self) { return 1; }
}   // namespace f4m_14005ac00

// @f4 0x14005ac10
namespace f4m_14005ac10 {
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
    uint8_t pad00[0x18];
    InitActionI* upHead;    // 18
};

namespace BGSMotorAction
{
    class Action;

    // src: PC_PDB_2019 (BGSMotorAction::FanMotor)
    class FanMotor : public InitActionI
    {
    public:
        virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);

        Action* spAction;       // 10
        BSFixedString Target;   // 18
        hkVector4f VelForce;    // 20
        bool bOn;               // 30
    };
}

// src: PC_PDB_2019 0x14005ac10
void BGSMotorAction::FanMotor::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions)
{
    apLoadGameBuffer->FUN_140d06d40(Target);
    float z, x, y, w;
    apLoadGameBuffer->LoadDataEndian(&x, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&y, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&z, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&w, 4, 4);
    VelForce.set(x, y, z, w);
    apLoadGameBuffer->LoadDataEndian(&bOn, 1, 1);
}
}   // namespace f4m_14005ac10
