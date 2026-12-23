// src/f4staging/f4blk_1400a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1400af080
namespace f4m_1400af080 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Base of the extra-data records kept in a reference's extra-data list.
class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint32_t flags;
    uint8_t type;
};

// Deleting destructor of an extra-data record with nothing of its own to release.
BSExtraData* FUN_1400af080(BSExtraData* extra, unsigned int flags)
{
    extra->BSExtraData::~BSExtraData();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, extra, false);
    }
    return extra;
}
}   // namespace f4m_1400af080

// @f4 0x1400af0d0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400af0d0 {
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

BSExtraData* FUN_1400af0d0(BSExtraData* object, unsigned int flags)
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
}   // namespace f4m_1400af0d0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400af120
namespace f4m_1400af120 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b111f0(void*);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
};

struct Arr {
    void* data;
    uint64_t pad;
    uint32_t size;
};

struct S : BSExtraData {
    char pad[0x10];
    Arr arr;
};

void* FUN_1400af120(S* self, uint32_t flags)
{
    if (self->arr.data) {
        FUN_141b111f0(&self->arr);
        self->arr.size = 0;
    }
    FUN_141b10fc0(&self->arr.size);
    FUN_141b11250(&self->arr);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400af120

// @f4 0x1400af1b0
namespace f4m_1400af1b0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct ExtraLargeRefOwnerCells {
    void* vtable;
    void* field_08;
    void* field_10;
    BSTArrayHeapAllocator cells;
    BSTArrayBase cellCount;
};

void* FUN_1400af1b0(ExtraLargeRefOwnerCells* extra, uint32_t flags)
{
    if (extra->cells.data) {
        extra->cells.Deallocate();
        extra->cellCount.size = 0;
    }
    FUN_141b10fc0(&extra->cellCount);
    FUN_141b11250(&extra->cells);
    extra->vtable = &DAT_142c4bdf0;

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, extra, 0);
    }
    return extra;
}
}   // namespace f4m_1400af1b0

// @f4 0x1400af240
namespace f4m_1400af240 {
struct BSExtraData
{
    const void* dispatch;
};

struct MemoryManager;

extern const char DAT_142c4bdf0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

BSExtraData* FUN_1400af240(BSExtraData* record, uint32_t flags)
{
    record->dispatch = &DAT_142c4bdf0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, record, false);
    }
    return record;
}
}   // namespace f4m_1400af240

// @f4 0x1400af290
namespace f4m_1400af290 {
struct MemoryManager;
struct ExtraData
{
    const void* vtable;
};

extern const void* DAT_142c4bdf0[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

ExtraData* FUN_1400af290(ExtraData* extra, unsigned int deleteFlags)
{
    extra->vtable = DAT_142c4bdf0;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, extra, false);
    }
    return extra;
}
}   // namespace f4m_1400af290

// @f4 0x1400af2e0
namespace f4m_1400af2e0 {
class ExtraLitWaterRefs {
public:
    void* FUN_1400af2e0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400bbcb0(void* object);

void* ExtraLitWaterRefs::FUN_1400af2e0(unsigned int flags)
{
    FUN_1400bbcb0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400af2e0

// @f4 0x1400af340
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400af340 {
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

BSExtraData* FUN_1400af340(BSExtraData* object, unsigned int flags)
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
}   // namespace f4m_1400af340
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400af390
namespace f4m_1400af390 {
class ExtraLock {
public:
    void* FUN_1400af390(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400b8010(void* object);

void* ExtraLock::FUN_1400af390(unsigned int flags)
{
    FUN_1400b8010(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400af390

// @f4 0x1400af3f0
namespace f4m_1400af3f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400af3f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bdf0;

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
}   // namespace f4m_1400af3f0

// @f4 0x1400af440
namespace f4m_1400af440 {
extern "C" {
extern const void* const DAT_142c4bdf0[];
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b11be0(void* arr);
void FUN_141b10fc0(void* alloc);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
}

struct Arr_1400af440 {
    uint32_t cap;
    uint32_t pad04;
    void* data;
    uint32_t size;

    __forceinline ~Arr_1400af440() {
        void* p = (cap & 0x80000000u) ? &data : data;
        if (p) {
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(&size);
    }
};

struct Extra_1400af440 {
    const void* vftable;
    uint8_t pad08[0x10];
    Arr_1400af440 arr;

    // Destroys ExtraData array and optionally frees this object.
    // src: PC_PDB_2019 0x1400af440
    void* ScalarDtor_1400af440(uint32_t flags);
};

void* Extra_1400af440::ScalarDtor_1400af440(uint32_t flags) {
    arr.~Arr_1400af440();
    vftable = DAT_142c4bdf0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400af440

// @f4 0x1400af4e0
namespace f4m_1400af4e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400af4e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bdf0;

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
}   // namespace f4m_1400af4e0

// @f4 0x1400af530
namespace f4m_1400af530 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400af530(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bdf0;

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
}   // namespace f4m_1400af530

// @f4 0x1400af580
namespace f4m_1400af580 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

// src: RTTI class key ??_R0?AVBSExtraData@@@8 and the vtable ??_7BSExtraData@@6B@
struct BSExtraData
{
    BSExtraData(unsigned char mode);

    virtual void unk00();
};

// A fresh extra-data object; mode bit 0 asks the pool to keep track of it as well.
BSExtraData::BSExtraData(unsigned char mode)
{
    if (mode & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1400af580

// @f4 0x1400af5d0
namespace f4m_1400af5d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142c4bdf0[];
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct BreakableArray;
void FUN_141b111f0(BreakableArray* array) throw();
void FUN_141b10fc0(uint32_t* count) throw();
void FUN_141b11250(BreakableArray* array) throw();

struct BreakableArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    __forceinline ~BreakableArray() throw()
    {
        if (entries)
        {
            FUN_141b111f0(this);
            count = 0;
        }
        FUN_141b10fc0(&count);
        FUN_141b11250(this);
    }
};

struct ExtraObjectBreakable
{
    const void* vtable;
    ExtraObjectBreakable* next;
    uint8_t type;
    uint32_t recordFlags;
    BreakableArray breakableObjects;

    ExtraObjectBreakable* FUN_1400af5d0(uint32_t flags);
};

ExtraObjectBreakable* ExtraObjectBreakable::FUN_1400af5d0(uint32_t flags)
{
    breakableObjects.BreakableArray::~BreakableArray();
    vtable = DAT_142c4bdf0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400af5d0

// @f4 0x1400af660
namespace f4m_1400af660 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400af660(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bdf0;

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
}   // namespace f4m_1400af660

// @f4 0x1400af6b0
namespace f4m_1400af6b0 {
class ExtraObjectSavedDynamicIdles {
public:
    void* FUN_1400af6b0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400ac3e0(void* object);

void* ExtraObjectSavedDynamicIdles::FUN_1400af6b0(unsigned int flags)
{
    FUN_1400ac3e0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400af6b0

// @f4 0x1400af710
namespace f4m_1400af710 {
class ExtraObjectSavedUnrecoverableSubgraphs {
public:
    void* FUN_1400af710(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400ac470(void* object);

void* ExtraObjectSavedUnrecoverableSubgraphs::FUN_1400af710(unsigned int flags)
{
    FUN_1400ac470(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400af710

// @f4 0x1400af770
namespace f4m_1400af770 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c52608[];
    extern char DAT_142c4bdf0[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_1400b21e0(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct ExtraOcclusionPlaneRefData_1400af770 {
    void* vptr;

    ExtraOcclusionPlaneRefData_1400af770(int flag);
};

ExtraOcclusionPlaneRefData_1400af770::ExtraOcclusionPlaneRefData_1400af770(int flag)
{
    vptr = DAT_142c52608;
    FUN_1400b21e0(this);
    vptr = DAT_142c4bdf0;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1400af770

// @f4 0x1400af7e0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400af7e0 {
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

BSExtraData* FUN_1400af7e0(BSExtraData* object, unsigned int flags)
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
}   // namespace f4m_1400af7e0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400af830
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400af830 {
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

BSExtraData* FUN_1400af830(BSExtraData* object, unsigned int flags)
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
}   // namespace f4m_1400af830
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400af880
namespace f4m_1400af880 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400af880(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bdf0;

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
}   // namespace f4m_1400af880

// @f4 0x1400af8d0
namespace f4m_1400af8d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}
    BSExtraData* FUN_1400af8d0(uint32_t flags);
};

BSExtraData* BSExtraData::FUN_1400af8d0(uint32_t flags)
{
    this->BSExtraData::~BSExtraData();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400af8d0

// @f4 0x1400af920
namespace f4m_1400af920 {
class ExtraPackageData {
public:
    void* FUN_1400af920(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400be080(void* object);

void* ExtraPackageData::FUN_1400af920(unsigned int flags)
{
    FUN_1400be080(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400af920

// @f4 0x1400af980
namespace f4m_1400af980 {
class ExtraPatrolRefData {
public:
    void* FUN_1400af980(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400bdc80(void* object);

void* ExtraPatrolRefData::FUN_1400af980(unsigned int flags)
{
    FUN_1400bdc80(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400af980

// @f4 0x1400af9e0
namespace f4m_1400af9e0 {
class ExtraPoison;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1400bc3f0(ExtraPoison* extra);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ExtraPoison* FUN_1400af9e0(ExtraPoison* extra, uint32_t deleteFlags)
{
    FUN_1400bc3f0(extra);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, extra, false);
    }
    return extra;
}
}   // namespace f4m_1400af9e0

// @f4 0x1400afa40
namespace f4m_1400afa40 {
extern const void* DAT_142c52628[];
extern const void* DAT_142c4bdf0[];
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void FUN_1400b2250(void* object);
extern void FUN_141b0f450(void* allocator, unsigned int* state);
extern void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// src: RTTI ExtraPortalRefData and BSExtraData; reasoned deleting-destructor name.
void* DestroyExtraPortalRefData(void* object, unsigned int flags)
{
    *static_cast<const void**>(object) = DAT_142c52628;
    FUN_1400b2250(object);
    *static_cast<const void**>(object) = DAT_142c4bdf0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400afa40

// @f4 0x1400afab0
namespace f4m_1400afab0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

class BSExtraData {
public:
    virtual void anchor() {}
    BSExtraData(uint8_t b) {
        if (b & 1) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, this, 0);
        }
    }
};

struct Obj : BSExtraData {
    char pad[0x10];
    BSTArrayHeapAllocator alloc;
    uint32_t f28;
};

Obj* FUN_1400afab0(Obj* self, uint32_t b)
{
    if (self->alloc.data) {
        self->alloc.Deallocate();
        self->f28 = 0;
    }
    FUN_141b10fc0(&self->f28);
    FUN_141b11250(&self->alloc);
    self->BSExtraData::BSExtraData((uint8_t)b);
    return self;
}
}   // namespace f4m_1400afab0

// @f4 0x1400afb40
namespace f4m_1400afb40 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_1400ab2d0(void*);

class BSExtraData {
public:
    virtual void anchor() {}
    BSExtraData(uint32_t b) {
        if (b & 1) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, this, 0);
        }
    }
};

BSExtraData* FUN_1400afb40(BSExtraData* self, uint32_t b)
{
    FUN_1400ab2d0((char*)self + 0x20);
    self->BSExtraData::BSExtraData(b);
    return self;
}
}   // namespace f4m_1400afb40

// @f4 0x1400afbb0
namespace f4m_1400afbb0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

class ExtraPrimitive {
public:
    virtual ~ExtraPrimitive() {}
    char pad[0x10];
    void* p18;
    ExtraPrimitive(uint32_t b) {
        if (p18)
            delete (ExtraPrimitive*)p18;
    }
};

class BSExtraData {
public:
    virtual void anchor() {}
    BSExtraData(uint32_t b) {
        if (b & 1) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, this, 0);
        }
    }
};

BSExtraData* FUN_1400afbb0(BSExtraData* self, uint32_t b)
{
    ((ExtraPrimitive*)self)->ExtraPrimitive::ExtraPrimitive(b);
    self->BSExtraData::BSExtraData(b);
    return self;
}
}   // namespace f4m_1400afbb0

// @f4 0x1400afc30
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400afc30 {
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

BSExtraData* FUN_1400afc30(BSExtraData* object, unsigned int flags)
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
}   // namespace f4m_1400afc30
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400afc80
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400afc80 {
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

BSExtraData* FUN_1400afc80(BSExtraData* object, unsigned int flags)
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
}   // namespace f4m_1400afc80
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400afcd0
namespace f4m_1400afcd0 {
struct MemoryManager;

struct ExtraData
{
    const void* const* vtable;
};

extern const void* const DAT_142c4bdf0[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeExtraData(ExtraData* extra)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, extra, false);
}

ExtraData* FUN_1400afcd0(ExtraData* extra, uint32_t deletionFlags)
{
    extra->vtable = DAT_142c4bdf0;
    if (deletionFlags & 1)
        FreeExtraData(extra);
    return extra;
}
}   // namespace f4m_1400afcd0

// @f4 0x1400afd20
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400afd20 {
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

BSExtraData* FUN_1400afd20(BSExtraData* object, unsigned int flags)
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
}   // namespace f4m_1400afd20
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400afd70
namespace f4m_1400afd70 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct BSExtraData
{
    virtual ~BSExtraData() {}
    virtual uint32_t GetType() const;

    BSExtraData* next;
};

struct ExtraRadius : BSExtraData
{
    float radius;

    ExtraRadius* FUN_1400afd70(uint32_t flags);
};

ExtraRadius* ExtraRadius::FUN_1400afd70(uint32_t flags)
{
    this->BSExtraData::~BSExtraData();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400afd70

// @f4 0x1400afdc0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400afdc0 {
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

BSExtraData* FUN_1400afdc0(BSExtraData* object, unsigned int flags)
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
}   // namespace f4m_1400afdc0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400afe10
namespace f4m_1400afe10 {
extern const unsigned char DAT_142c4bdf0[];  // BSExtraData vftable
extern unsigned char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;           // MemoryManager initFence

extern void FUN_141b0f450(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// ExtraRank::`scalar deleting destructor'  // src: PDB 1.10.155
void *FUN_1400afe10(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void **>(thisPtr) = DAT_142c4bdf0;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1400afe10

// @f4 0x1400afe60
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400afe60 {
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

BSExtraData* FUN_1400afe60(BSExtraData* object, unsigned int flags)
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
}   // namespace f4m_1400afe60
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400afeb0
namespace f4m_1400afeb0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void*, void*);
extern void FUN_141b0f2e0(void*, void*, void*);
extern void FUN_141b10fc0(void*);
extern void FUN_141b11250(void*);
extern char DAT_142c4bdf0;          // BSExtraData vtable (address-form binding)

// Stand-in (Q5 flagged until include/ has the class).
class Cls1400afeb0 {
public:
    void* vtbl;                 // +0x00
    char pad1[0x10];            // Q4 debt (0x08-0x17)
    BSTArrayHeapAllocator f18;  // +0x18 (data, capacity)
    uint32_t f28;               // +0x28 size

    Cls1400afeb0* FUN_1400afeb0(int flags);
};

Cls1400afeb0* Cls1400afeb0::FUN_1400afeb0(int flags)
{
    if (f18.data) {
        f18.Deallocate();
        f28 = 0;
    }
    FUN_141b10fc0(&f28);
    FUN_141b11250(&f18);
    vtbl = &DAT_142c4bdf0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1400afeb0

// @f4 0x1400aff40
namespace f4m_1400aff40 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

class BSExtraData {
public:
    virtual void anchor() {}
    BSExtraData(uint8_t b) {
        if (b & 1) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, this, 0);
        }
    }
};

struct Obj : BSExtraData {
    char pad[0x10];
    BSTArrayHeapAllocator alloc;
    uint32_t f28;
};

Obj* FUN_1400aff40(Obj* self, uint32_t b)
{
    if (self->alloc.data) {
        self->alloc.Deallocate();
        self->f28 = 0;
    }
    FUN_141b10fc0(&self->f28);
    FUN_141b11250(&self->alloc);
    self->BSExtraData::BSExtraData((uint8_t)b);
    return self;
}
}   // namespace f4m_1400aff40

// @f4 0x1400affd0
namespace f4m_1400affd0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450( void* mgr, uint32_t* initFlag );
void FUN_141b0f2e0( void* mgr, void* ptr, bool aligned );

class BSExtraData // src: RTTI
{
public:
    virtual ~BSExtraData() {}

    static void FreeData( void* ptr )
    {
        if ( DAT_1438cce00 != 2 )
        {
            FUN_141b0f450( &DAT_1438cc980, &DAT_1438cce00 );
        }
        FUN_141b0f2e0( &DAT_1438cc980, ptr, false );
    }
};

class ExtraScale : public BSExtraData // src: RTTI
{
public:
    virtual ~ExtraScale() {}
};

ExtraScale* FUN_1400affd0( ExtraScale* self, uint32_t flags )
{
    self->ExtraScale::~ExtraScale();
    if ( ( flags & 1 ) != 0 )
    {
        BSExtraData::FreeData( self );
    }
    return self;
}
}   // namespace f4m_1400affd0
