// src/f4staging/f4blk_1400b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1400b0020
namespace f4m_1400b0020 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* mgr, uint32_t* initFlag);
void FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);

class BSExtraData {  // src: RTTI
public:
    virtual ~BSExtraData() {}

    static void FreeData(void* ptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    }
};

class ExtraSceneData : public BSExtraData {  // src: RTTI
public:
    virtual ~ExtraSceneData() {}
};

ExtraSceneData* FUN_1400b0020(ExtraSceneData* self, uint32_t flags) {  // src: RTTI
    self->ExtraSceneData::~ExtraSceneData();
    if (flags & 1) {
        BSExtraData::FreeData(self);
    }
    return self;
}
}   // namespace f4m_1400b0020

// @f4 0x1400b0070
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400b0070 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400b0070(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400b0070
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b00c0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400b00c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400b00c0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400b00c0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b0110
namespace f4m_1400b0110 {
class ExtraTeleport {
public:
    void* FUN_1400b0110(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400b8170(void* object);

void* ExtraTeleport::FUN_1400b0110(unsigned int flags)
{
    FUN_1400b8170(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400b0110

// @f4 0x1400b0170
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400b0170 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400b0170(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400b0170
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b01c0
namespace f4m_1400b01c0 {
extern "C" {
    void FUN_141b427e0(void* p);
    extern void* DAT_142c4bdf0;
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}
struct Obj { void* vtbl; };
Obj* FUN_1400b01c0(Obj* self, uint32_t b)
{
    FUN_141b427e0((char*)self + 0x18);
    self->vtbl = &DAT_142c4bdf0;
    if (b & 1) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400b01c0

// @f4 0x1400b0230
namespace f4m_1400b0230 {
struct BSExtraData
{
    virtual ~BSExtraData() {}
};

struct ExtraTimeLeft : BSExtraData
{
    ExtraTimeLeft* FUN_1400b0230(uint32_t deletionFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

ExtraTimeLeft* ExtraTimeLeft::FUN_1400b0230(uint32_t deletionFlags)
{
    BSExtraData::~BSExtraData();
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
}   // namespace f4m_1400b0230

// @f4 0x1400b0280
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400b0280 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400b0280(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400b0280
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b02d0
namespace f4m_1400b02d0 {
class ExtraTresPassPackage {
public:
    void* FUN_1400b02d0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400b8bf0(void* object);

void* ExtraTresPassPackage::FUN_1400b02d0(unsigned int flags)
{
    FUN_1400b8bf0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400b02d0

// @f4 0x1400b0330
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400b0330 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400b0330(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400b0330
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b0380
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400b0380 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400b0380(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400b0380
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b03d0
namespace f4m_1400b03d0 {
extern "C" {
    void FUN_1400ab450(void* p);
    extern void* DAT_142c4bdf0;
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}
struct Obj { void* vtbl; };
Obj* FUN_1400b03d0(Obj* self, uint32_t b)
{
    FUN_1400ab450((char*)self + 0x20);
    self->vtbl = &DAT_142c4bdf0;
    if (b & 1) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400b03d0

// @f4 0x1400b0440
namespace f4m_1400b0440 {
class ExtraWaterLightRefs {
public:
    void* FUN_1400b0440(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400bb830(void* object);

void* ExtraWaterLightRefs::FUN_1400b0440(unsigned int flags)
{
    FUN_1400bb830(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400b0440

// @f4 0x1400b04a0
namespace f4m_1400b04a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c51f78;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400b04a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c51f78;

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
}   // namespace f4m_1400b04a0

// @f4 0x1400b04f0
namespace f4m_1400b04f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c51f90;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400b04f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c51f90;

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
}   // namespace f4m_1400b04f0

// @f4 0x1400b0540
namespace f4m_1400b0540 {
struct AliasFunctorVTable;

struct AliasFunctor
{
    const AliasFunctorVTable* vtable;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const AliasFunctorVTable DAT_142c51f78;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

AliasFunctor* FUN_1400b0540(AliasFunctor* functor, uint32_t deletionFlags)
{
    functor->vtable = &DAT_142c51f78;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, functor, false);
    }
    return functor;
}
}   // namespace f4m_1400b0540

// @f4 0x1400b0590
namespace f4m_1400b0590 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400de830(void* object);

void* FUN_1400b0590(void* object, unsigned int flags)
{
    FUN_1400de830(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400b0590

// @f4 0x1400b05f0
namespace f4m_1400b05f0 {
class NonActorMagicCaster {
public:
    void* FUN_1400b05f0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140c77350(void* object);

void* NonActorMagicCaster::FUN_1400b05f0(unsigned int flags)
{
    FUN_140c77350(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400b05f0

// @f4 0x1400b0650
namespace f4m_1400b0650 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// Stand-in for the member type; its destructor is FUN_1400aa980.
class Part_FUN_1400aa980
{
public:
    ~Part_FUN_1400aa980() throw();

    void* data[2];
};

class Pair_1400b0650
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* FUN_1400b0650(uint32_t flags);

    Part_FUN_1400aa980 first;    // 0x00
    Part_FUN_1400aa980 second;   // 0x10
};

// Deleting destructor: destroys both parts and frees the pair when bit 0 of the flags is set.
void* Pair_1400b0650::FUN_1400b0650(uint32_t flags)
{
    this->Pair_1400b0650::~Pair_1400b0650();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1400b0650

// @f4 0x1400b06c0
namespace f4m_1400b06c0 {
struct MemoryManager;
struct SearchLinkedRefChildrenFunctor
{
    const void* vtable;

    SearchLinkedRefChildrenFunctor* FUN_1400b06c0(uint32_t deletionFlags);
};

extern const char DAT_142c51f90;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

SearchLinkedRefChildrenFunctor* SearchLinkedRefChildrenFunctor::FUN_1400b06c0(
    uint32_t deletionFlags)
{
    vtable = &DAT_142c51f90;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400b06c0

// @f4 0x1400b0710
namespace f4m_1400b0710 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ObjectState
{
    void FUN_141b41e60();
};

struct ObjectWithState
{
    void* dispatchTable;
    ObjectState state;
};

ObjectWithState* FUN_1400b0710(ObjectWithState* object, uint32_t deletionFlags)
{
    object->state.FUN_141b41e60();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400b0710

// @f4 0x1400b0770
namespace f4m_1400b0770 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c51f78;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400b0770(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c51f78;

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
}   // namespace f4m_1400b0770

// @f4 0x1400b08a0
namespace f4m_1400b08a0 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t FUN_1400b08a0(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_1400b08a0

// @f4 0x1400b0900
namespace f4m_1400b0900 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1400b0900(BGSLocationRefType* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSLocationRefTypePtrArray::FUN_1400b0900(BGSLocationRefType* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSLocationRefType*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSLocationRefType**>(data)[index]) BGSLocationRefType*(item);
    }
    return index;
}
}   // namespace f4m_1400b0900

// @f4 0x1400b0960
namespace f4m_1400b0960 {
struct NiAVObject;  // NiAVObject

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1400b0960(NiAVObject* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NiAVObjectPtrArray::FUN_1400b0960(NiAVObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NiAVObject*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiAVObject**>(data)[index]) NiAVObject*(item);
    }
    return index;
}
}   // namespace f4m_1400b0960

// @f4 0x1400b09c0
namespace f4m_1400b09c0 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1400b09c0(TESForm* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t TESFormPtrArray::FUN_1400b09c0(TESForm* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(TESForm*));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESForm**>(data)[index]) TESForm*(item);
    }
    return index;
}
}   // namespace f4m_1400b09c0

// @f4 0x1400b0a20
namespace f4m_1400b0a20 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1400b0a20(BGSKeyword* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSKeywordPtrArray::FUN_1400b0a20(BGSKeyword* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSKeyword*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSKeyword**>(data)[index]) BGSKeyword*(item);
    }
    return index;
}
}   // namespace f4m_1400b0a20

// @f4 0x1400b0a80
namespace f4m_1400b0a80 {
struct Element_1400b0a80
{
    Element_1400b0a80(const Element_1400b0a80& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

struct Array_1400b0a80 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t FUN_1400b0a80(Array_1400b0a80* array, const Element_1400b0a80* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(Element_1400b0a80));
    if (index != 0xffffffff)
        new ((Element_1400b0a80*)array->data + index) Element_1400b0a80(*item);
    return index;
}
}   // namespace f4m_1400b0a80

// @f4 0x1400b0af0
namespace f4m_1400b0af0 {
struct ArrayEntry
{
    void* object;
    uint32_t flags;
};

template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;
    union
    {
        ArrayEntry inlineEntry;
        ArrayEntry* heapEntries;
    };
};

template <class Allocator>
class BSTArrayAllocatorFunctor
{
public:
    virtual bool Allocate(uint32_t count, uint32_t elementSize);
    virtual bool Resize(uint32_t count, uint32_t copyCount, uint32_t oldOffset,
                        uint32_t newOffset, uint32_t elementSize);

    Allocator* allocator;
};

struct SmallEntryArray
{
    BSTSmallArrayHeapAllocator<16> storage;
    uint32_t count;
};

uint32_t FUN_141b10d80(uint32_t* count, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >* allocator,
                      uint32_t capacity, uint32_t elementSize);

uint32_t FUN_1400b0af0(SmallEntryArray* array, const ArrayEntry& entry)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator;
    allocator.allocator = &array->storage;
    uint32_t index = FUN_141b10d80(&array->count, &allocator,
                                     array->storage.capacityAndStorage & 0x7fffffff, sizeof(ArrayEntry));
    if (index != UINT32_MAX)
    {
        ArrayEntry* entries = array->storage.capacityAndStorage & 0x80000000
                            ? &array->storage.inlineEntry : array->storage.heapEntries;
        ArrayEntry* destination = entries + index;
        if (destination)
        {
            destination->object = entry.object;
            destination->flags = entry.flags;
        }
    }
    return index;
}
}   // namespace f4m_1400b0af0

// @f4 0x1400b0b70
namespace f4m_1400b0b70 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<16> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to two pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x18
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1400b0b70(SmallPointerArray* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_1400b0b70

// @f4 0x1400b0bf0
namespace f4m_1400b0bf0 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1400b0bf0(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_1400b0bf0

// @f4 0x1400b0c60
namespace f4m_1400b0c60 {
extern void* FUN_1400b5690();
extern void FUN_140031370(void*, void*);

struct S { char pad[0x38]; uint32_t field; };

uint32_t FUN_1400b0c60(S* self, void* arg)
{
    void* p = FUN_1400b5690();
    if (p)
        FUN_140031370(p, arg);
    return self->field - 1;
}
}   // namespace f4m_1400b0c60

// @f4 0x1400b0cd0
namespace f4m_1400b0cd0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_1400b0cd0(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1400b0cd0

// @f4 0x1400b0d70
namespace f4m_1400b0d70 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_1400b0d70(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1400b0d70

// @f4 0x1400b0e10
namespace f4m_1400b0e10 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_1400b0e10(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1400b0e10

// @f4 0x1400b0eb0
namespace f4m_1400b0eb0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ListValue;
struct NodeAllocatorContext;

struct ListNode
{
    ListValue* value;
    ListNode* next;

    explicit ListNode(ListValue* nodeValue) throw() : value(nodeValue), next(0) {}
};

typedef ListNode* (*CreateNode)(ListValue* value, NodeAllocatorContext* context);

__forceinline ListNode* AllocateNode(ListValue* const& value)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(ListNode), 0, false);
    return storage ? new (storage) ListNode(value) : 0;
}

void FUN_1400b0eb0(ListNode* head, ListValue* const& value, CreateNode create, NodeAllocatorContext* context)
{
    ListValue* inserted = value;
    if (inserted)
    {
        if (head->value)
        {
            ListNode* previous = create ? create(head->value, context) : AllocateNode(head->value);
            previous->next = head->next;
            head->next = previous;
            inserted = value;
        }
        head->value = inserted;
    }
}
}   // namespace f4m_1400b0eb0

// @f4 0x1400b0f50
namespace f4m_1400b0f50 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_1400b0f50(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1400b0f50

// @f4 0x1400b0ff0
namespace f4m_1400b0ff0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_1400b0ff0(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1400b0ff0
