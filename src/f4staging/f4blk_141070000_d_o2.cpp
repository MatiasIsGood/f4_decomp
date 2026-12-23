// src/f4staging/f4blk_141070000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14107d000
namespace f4m_14107d000 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d758;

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
HeldObject* FUN_14107d000(RefOwner* owner)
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
        object->vtable = &DAT_142d5d758;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107d000

// @f4 0x14107d0b0
namespace f4m_14107d0b0 {

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141069f80(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107d0b0(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 40, 0, 0);
    if (result != 0) {
        FUN_141069f80(result, object);
    }
}
}   // namespace f4m_14107d0b0

// @f4 0x14107d110
namespace f4m_14107d110 {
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
HeldObject* FUN_14107d110(RefOwner* owner)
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
}   // namespace f4m_14107d110

// @f4 0x14107d1c0
namespace f4m_14107d1c0 {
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
HeldObject* FUN_14107d1c0(RefOwner* owner)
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
}   // namespace f4m_14107d1c0

// @f4 0x14107d270
namespace f4m_14107d270 {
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
HeldObject* FUN_14107d270(RefOwner* owner)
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
}   // namespace f4m_14107d270

// @f4 0x14107d320
namespace f4m_14107d320 {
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
HeldObject* FUN_14107d320(RefOwner* owner)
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
}   // namespace f4m_14107d320

// @f4 0x14107d3d0
namespace f4m_14107d3d0 {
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
HeldObject* FUN_14107d3d0(RefOwner* owner)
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
}   // namespace f4m_14107d3d0

// @f4 0x14107d480
namespace f4m_14107d480 {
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
HeldObject* FUN_14107d480(RefOwner* owner)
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
}   // namespace f4m_14107d480

// @f4 0x14107d530
namespace f4m_14107d530 {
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
HeldObject* FUN_14107d530(RefOwner* owner)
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
}   // namespace f4m_14107d530

// @f4 0x14107d5e0
namespace f4m_14107d5e0 {

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141069bb0(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107d5e0(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_141069bb0(result, object);
    }
}
}   // namespace f4m_14107d5e0

// @f4 0x14107d640
namespace f4m_14107d640 {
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
HeldObject* FUN_14107d640(RefOwner* owner)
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
}   // namespace f4m_14107d640

// @f4 0x14107d6f0
namespace f4m_14107d6f0 {

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141058b00(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107d6f0(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_141058b00(result, object);
    }
}
}   // namespace f4m_14107d6f0

// @f4 0x14107d750
namespace f4m_14107d750 {

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141055e30(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107d750(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_141055e30(result, object);
    }
}
}   // namespace f4m_14107d750

// @f4 0x14107d7b0
namespace f4m_14107d7b0 {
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
HeldObject* FUN_14107d7b0(RefOwner* owner)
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
}   // namespace f4m_14107d7b0

// @f4 0x14107d860
namespace f4m_14107d860 {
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
HeldObject* FUN_14107d860(RefOwner* owner)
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
}   // namespace f4m_14107d860

// @f4 0x14107d910
namespace f4m_14107d910 {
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
HeldObject* FUN_14107d910(RefOwner* owner)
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
}   // namespace f4m_14107d910

// @f4 0x14107d9c0
namespace f4m_14107d9c0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d758;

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
HeldObject* FUN_14107d9c0(RefOwner* owner)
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
        object->vtable = &DAT_142d5d758;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107d9c0

// @f4 0x14107da70
namespace f4m_14107da70 {

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141069f80(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107da70(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 40, 0, 0);
    if (result != 0) {
        FUN_141069f80(result, object);
    }
}
}   // namespace f4m_14107da70

// @f4 0x14107dad0
namespace f4m_14107dad0 {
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
HeldObject* FUN_14107dad0(RefOwner* owner)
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
}   // namespace f4m_14107dad0

// @f4 0x14107db80
namespace f4m_14107db80 {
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
HeldObject* FUN_14107db80(RefOwner* owner)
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
}   // namespace f4m_14107db80

// @f4 0x14107dc30
namespace f4m_14107dc30 {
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
HeldObject* FUN_14107dc30(RefOwner* owner)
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
}   // namespace f4m_14107dc30

// @f4 0x14107dce0
namespace f4m_14107dce0 {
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
HeldObject* FUN_14107dce0(RefOwner* owner)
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
}   // namespace f4m_14107dce0

// @f4 0x14107dd90
namespace f4m_14107dd90 {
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
HeldObject* FUN_14107dd90(RefOwner* owner)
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
}   // namespace f4m_14107dd90

// @f4 0x14107de40
namespace f4m_14107de40 {
// FUN_14107de40: virtual slot 21 of CombatInventoryItemMagicT<CombatInventoryItemStaff,
// CombatMagicCasterInvisibility>; constructs a CombatMagicCasterInvisibility bound to this item.
// src: RTTI

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;

extern char DAT_142c4cc38;  // NiRefObject vtable
extern char DAT_142d5cfb8;  // CombatMagicCaster vtable
extern char DAT_142d5d4e8;  // CombatMagicCasterInvisibility vtable

extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* pool, unsigned int size, unsigned int c, unsigned int d);
extern "C" long _InterlockedIncrement(long* p);

struct CombatInventoryItemStaff {
    virtual void vfunc01() {}
    virtual void vfunc02() {}
    virtual void vfunc03() {}
    virtual void vfunc04() {}
    virtual void vfunc05() {}
    virtual void vfunc06() {}
    virtual void vfunc07() {}
    virtual void vfunc08() {}
    virtual void vfunc09() {}
    virtual void vfunc10() {}
    virtual void vfunc11() {}
    virtual void vfunc12() {}
    virtual void vfunc13() {}
    virtual void vfunc14() {}
    virtual void vfunc15() {}
    virtual void vfunc16() {}
    virtual void vfunc17() {}
    virtual void vfunc18() {}
    virtual void vfunc19() {}
    virtual void vfunc20() {}
    virtual void vfunc21() {}
    virtual void vfunc22() {}
    virtual void* getCasterData() { return nullptr; }

    long refCount;
};

struct NiRefObject {
    NiRefObject() : refCount(0) {
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual void niVfunc() {}
    long refCount;
};

struct VptrOverlay { void* vptr; };

struct CombatMagicCasterInvisibility : NiRefObject {
    CombatInventoryItemStaff* owner;
    void* data;
};

CombatMagicCasterInvisibility* FUN_14107de40(CombatInventoryItemStaff* item) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, sizeof(CombatMagicCasterInvisibility), 0, 0);
    if (mem) {
        CombatMagicCasterInvisibility* obj = (CombatMagicCasterInvisibility*)mem;
        obj->NiRefObject::NiRefObject();
        ((VptrOverlay*)obj)->vptr = &DAT_142d5cfb8;
        CombatInventoryItemStaff* CombatMagicCasterInvisibility::* pOwner = &CombatMagicCasterInvisibility::owner;
        obj->*pOwner = item;
        if (item) _InterlockedIncrement(&item->refCount);
        obj->data = obj->owner->getCasterData();
        ((VptrOverlay*)obj)->vptr = &DAT_142d5d4e8;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_14107de40

// @f4 0x14107def0
namespace f4m_14107def0 {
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
HeldObject* FUN_14107def0(RefOwner* owner)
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
}   // namespace f4m_14107def0

// @f4 0x14107dfa0
namespace f4m_14107dfa0 {

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141069bb0(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107dfa0(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_141069bb0(result, object);
    }
}
}   // namespace f4m_14107dfa0
