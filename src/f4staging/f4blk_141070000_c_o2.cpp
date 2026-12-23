// src/f4staging/f4blk_141070000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14107c050
namespace f4m_14107c050 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d338;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107c050(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d338;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107c050

// @f4 0x14107c100
namespace f4m_14107c100 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d4e8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107c100(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d4e8;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107c100

// @f4 0x14107c1b0
namespace f4m_14107c1b0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d458;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107c1b0(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d458;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107c1b0

// @f4 0x14107c260
namespace f4m_14107c260 {
struct NodePool;

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(NodePool* pool, int* initState);
void* FUN_141b0efd0(NodePool* pool, int size, int flags, int reserved);
void FUN_141069bb0(void* slot, void* object);

void FUN_14107c260(void* object)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, 0);
    if (slot != NULL)
        FUN_141069bb0(slot, object);
}
}   // namespace f4m_14107c260

// @f4 0x14107c2c0
namespace f4m_14107c2c0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d898;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107c2c0(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d898;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107c2c0

// @f4 0x14107c370
namespace f4m_14107c370 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct Object14107c370;

Object14107c370* FUN_141058b00(void* memory, void* source);

// Allocates and constructs a new object from the source; nothing when out of memory.
Object14107c370* FUN_14107c370(void* source)
{
    void* memory = FUN_141b0efd0(GetMemoryManager(), 0x30, 0, false);
    if (memory)
        return FUN_141058b00(memory, source);
    return nullptr;
}
}   // namespace f4m_14107c370

// @f4 0x14107c3d0
namespace f4m_14107c3d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141055e30(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107c3d0(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_141055e30(result, object);
    }
}
}   // namespace f4m_14107c3d0

// @f4 0x14107c430
namespace f4m_14107c430 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d938;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107c430(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d938;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107c430

// @f4 0x14107c4e0
namespace f4m_14107c4e0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d298;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107c4e0(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d298;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107c4e0

// @f4 0x14107c590
namespace f4m_14107c590 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d208;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107c590(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d208;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107c590

// @f4 0x14107c640
namespace f4m_14107c640 {
// The allocator state and the allocator instance used by this factory.
extern "C" {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142c4cc38;   // NiRefObject vftable
extern char DAT_142d5cfb8;   // CombatMagicCaster vftable
extern char DAT_142d5d758;   // CombatMagicCasterTargetEffect vftable
extern long DAT_145c08e70;
void FUN_141b0f450(void* a, void* b);
void* FUN_141b0efd0(void* allocator, unsigned int size, unsigned int flags, unsigned int extra);
}

// The owning inventory item. Its first slot pair is a reference count; the
// virtual at slot 22 yields the caster's magic effect source.
struct MagicItemOwner {
    long refCount;             // 0x08
    int unk0c;                 // 0x0c
    virtual void* slot0() = 0;
    virtual void* slot1() = 0;
    virtual void* slot2() = 0;
    virtual void* slot3() = 0;
    virtual void* slot4() = 0;
    virtual void* slot5() = 0;
    virtual void* slot6() = 0;
    virtual void* slot7() = 0;
    virtual void* slot8() = 0;
    virtual void* slot9() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void* slot12() = 0;
    virtual void* slot13() = 0;
    virtual void* slot14() = 0;
    virtual void* slot15() = 0;
    virtual void* slot16() = 0;
    virtual void* slot17() = 0;
    virtual void* slot18() = 0;
    virtual void* slot19() = 0;
    virtual void* slot20() = 0;
    virtual void* slot21() = 0;
    virtual void* GetMagicEffect() = 0;   // vtable slot 22 (0xb0)
};

// CombatMagicCasterTargetEffect instance layout.
struct TargetCaster {
    void* vftable;             // 0x00
    long refCount;             // 0x08
    int unk0c;                 // 0x0c
    MagicItemOwner* volatile owner;  // 0x10
    void* effect;              // 0x18
};

TargetCaster* FUN_14107c640(MagicItemOwner* owner) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    TargetCaster* caster = (TargetCaster*)FUN_141b0efd0(&DAT_1438cc980, 0x20u, 0u, 0u);
    if (caster) {
        caster->vftable = &DAT_142c4cc38;
        caster->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        caster->vftable = &DAT_142d5cfb8;
        caster->owner = owner;
        if (owner)
            _InterlockedIncrement(&owner->refCount);
        caster->effect = caster->owner->GetMagicEffect();
        caster->vftable = &DAT_142d5d758;
        return caster;
    }
    return 0;
}
}   // namespace f4m_14107c640

// @f4 0x14107c6f0
namespace f4m_14107c6f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141069f80(void* slot, void* object);

void FUN_14107c6f0(void* object)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = DAT_1438cc980.Allocate(0x28, 0, false);
    if (slot != NULL)
        FUN_141069f80(slot, object);
}
}   // namespace f4m_14107c6f0

// @f4 0x14107c750
namespace f4m_14107c750 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d6c8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107c750(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d6c8;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107c750

// @f4 0x14107c800
namespace f4m_14107c800 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d628;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107c800(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d628;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107c800

// @f4 0x14107c8b0
namespace f4m_14107c8b0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d588;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107c8b0(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d588;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107c8b0

// @f4 0x14107c960
namespace f4m_14107c960 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d3c8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107c960(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d3c8;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107c960

// @f4 0x14107ca10
namespace f4m_14107ca10 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d338;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107ca10(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d338;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107ca10

// @f4 0x14107cac0
namespace f4m_14107cac0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d4e8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107cac0(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d4e8;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107cac0

// @f4 0x14107cb70
namespace f4m_14107cb70 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d458;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107cb70(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d458;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107cb70

// @f4 0x14107cc20
namespace f4m_14107cc20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141069bb0(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107cc20(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_141069bb0(result, object);
    }
}
}   // namespace f4m_14107cc20

// @f4 0x14107cc80
namespace f4m_14107cc80 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d898;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107cc80(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d898;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107cc80

// @f4 0x14107cd30
namespace f4m_14107cd30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141058b00(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107cd30(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_141058b00(result, object);
    }
}
}   // namespace f4m_14107cd30

// @f4 0x14107cd90
namespace f4m_14107cd90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141055e30(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107cd90(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_141055e30(result, object);
    }
}
}   // namespace f4m_14107cd90

// @f4 0x14107cdf0
namespace f4m_14107cdf0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d938;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107cdf0(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d938;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107cdf0

// @f4 0x14107cea0
namespace f4m_14107cea0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d298;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107cea0(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d298;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107cea0

// @f4 0x14107cf50
namespace f4m_14107cf50 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d208;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107cf50(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d208;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107cf50
