// src/f4staging/f4blk_141ce0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141ce4570
namespace f4m_141ce4570 {
void FUN_141ce5000(uint64_t, uint32_t);

void FUN_141ce4570(uint64_t argument1,int64_t argument2,uint32_t argument3,uint32_t *argument4)

{
  uint32_t *destination1;
  uint64_t value2;
  int64_t value3;
  
  FUN_141ce5000((uint64_t)(argument2),(uint32_t)(argument3));
  if (argument3 != 0) {
    value3 = 0;
    value2 = (uint64_t)argument3;
    do {
      destination1 = (uint32_t *)(*(int64_t *)(argument2 + 8) + value3);
      value3 = value3 + 0x10;
      *destination1 = *argument4;
      destination1[1] = argument4[1];
      destination1[2] = argument4[2];
      destination1[3] = argument4[3];
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace f4m_141ce4570

// @f4 0x141ce45e0
namespace f4m_141ce45e0 {
struct InitializedOwner141ce45e0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141ce45e0* FUN_141ce45e0(InitializedOwner141ce45e0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141ce45e0

// @f4 0x141ce4630
namespace f4m_141ce4630 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_141ce4630(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_141ce4630

// @f4 0x141ce4850
namespace f4m_141ce4850 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141ce4850();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141ce4850()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141ce4850

// @f4 0x141ce4890
namespace f4m_141ce4890 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141ce4890();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141ce4890()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141ce4890

// @f4 0x141ce4970
namespace f4m_141ce4970 {
struct MemoryManager;
struct ManagedObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141d03be0(ManagedObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t alignment);

// Scalar deleting destructor: destroys the object and frees its memory when bit 0 of flags is set.
ManagedObject* FUN_141ce4970(ManagedObject* object, uint32_t flags)
{
    FUN_141d03be0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141ce4970

// @f4 0x141ce49d0
namespace f4m_141ce49d0 {
extern unsigned char DAT_1438cc980[];  // MemoryManager cbuffer
extern unsigned DAT_1438cce00;         // MemoryManager init fence

void FUN_141b0f450(void *cbuffer, unsigned *initFence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f2e0(void *cbuffer, void *ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155

void FUN_141d03be0(void *self);  // BSShapeConstructor::~BSShapeConstructor  // src: PDB 1.10.155

// BSArrowConstructor::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
void *FUN_141ce49d0(void *thisPtr, int shouldDeallocate)
{
    FUN_141d03be0(thisPtr);
    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_141ce49d0

// @f4 0x141ce4a30
namespace f4m_141ce4a30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d03be0(void*, int);

void* FUN_141ce4a30(void* apArg1, int apArg2)
{
    FUN_141d03be0(apArg1, apArg2);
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
}   // namespace f4m_141ce4a30

// @f4 0x141ce4a90
namespace f4m_141ce4a90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d03be0(void*, int);

void* FUN_141ce4a90(void* apArg1, int apArg2)
{
    FUN_141d03be0(apArg1, apArg2);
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
}   // namespace f4m_141ce4a90

// @f4 0x141ce4af0
namespace f4m_141ce4af0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d03be0(void*, int);

void* FUN_141ce4af0(void* apArg1, int apArg2)
{
    FUN_141d03be0(apArg1, apArg2);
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
}   // namespace f4m_141ce4af0

// @f4 0x141ce4b50
namespace f4m_141ce4b50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d03be0(void*, int);

void* FUN_141ce4b50(void* apArg1, int apArg2)
{
    FUN_141d03be0(apArg1, apArg2);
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
}   // namespace f4m_141ce4b50

// @f4 0x141ce4bb0
namespace f4m_141ce4bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d03be0(void*, int);

void* FUN_141ce4bb0(void* apArg1, int apArg2)
{
    FUN_141d03be0(apArg1, apArg2);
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
}   // namespace f4m_141ce4bb0

// @f4 0x141ce4c10
namespace f4m_141ce4c10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d03be0(void*, int);

void* FUN_141ce4c10(void* apArg1, int apArg2)
{
    FUN_141d03be0(apArg1, apArg2);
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
}   // namespace f4m_141ce4c10

// @f4 0x141ce4c70
namespace f4m_141ce4c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d03be0(void*, int);

void* FUN_141ce4c70(void* apArg1, int apArg2)
{
    FUN_141d03be0(apArg1, apArg2);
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
}   // namespace f4m_141ce4c70

// @f4 0x141ce4cd0
namespace f4m_141ce4cd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d03be0(void*, int);

void* FUN_141ce4cd0(void* apArg1, int apArg2)
{
    FUN_141d03be0(apArg1, apArg2);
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
}   // namespace f4m_141ce4cd0

// @f4 0x141ce4d30
namespace f4m_141ce4d30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d03be0(void*, int);

void* FUN_141ce4d30(void* apArg1, int apArg2)
{
    FUN_141d03be0(apArg1, apArg2);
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
}   // namespace f4m_141ce4d30

// @f4 0x141ce4d90
namespace f4m_141ce4d90 {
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

// Builds bounding spheres; its destructor runs out of line.
struct SphereConstructor
{
    void FUN_141d03be0();
    SphereConstructor* FUN_141ce4d90(uint32_t flags);
};

// Deleting destructor: destroys the constructor and frees it when asked to.
SphereConstructor* SphereConstructor::FUN_141ce4d90(uint32_t flags)
{
    FUN_141d03be0();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141ce4d90

// @f4 0x141ce4df0
namespace f4m_141ce4df0 {
void FUN_141d03700(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_141ce4df0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_141d03700(auiArg0, auiArg1, auiArg2, auiArg3, auiArg3);
}
}   // namespace f4m_141ce4df0

// @f4 0x141ce4e10
namespace f4m_141ce4e10 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141ce4e10(bool enable);
};

void NiCamera::FUN_141ce4e10(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141ce4e10

// @f4 0x141ce4e70
namespace f4m_141ce4e70 {
extern "C" void* DAT_142e32d30;
extern "C" float DAT_142c48d60;
extern "C" void FUN_141d05150(void* self);
extern "C" void FUN_141d08850(void* self, void* item);
extern "C" void FUN_141d03be0(void* self);

struct SphereConstructor_141ce4e70 {
    void* vtable;
    float radius;
    uint32_t unk0c;
};

struct List_141ce4e70 {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t count;
};

extern "C" bool FUN_141ce4e70(void* self, List_141ce4e70* list)
{
    SphereConstructor_141ce4e70 ctor;
    ctor.vtable = &DAT_142e32d30;
    ctor.radius = DAT_142c48d60;
    ctor.unk0c = 3;
    FUN_141d05150(&ctor);

    uint32_t i = 0;
    if (list->count > 0) {
        do {
            uint8_t* base = reinterpret_cast<uint8_t*>(list->data);
            void* item = base + static_cast<uint64_t>(i) * 12;
            void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
            FUN_141d08850(target, item);
            ++i;
        } while (i < list->count);
    }

    FUN_141d03be0(&ctor);
    return true;
}
}   // namespace f4m_141ce4e70

// @f4 0x141ce4f00
namespace f4m_141ce4f00 {
extern "C" void* DAT_142e32d30;
extern "C" float DAT_142c48d60;
extern "C" void FUN_141d03c10(void* self);
extern "C" void FUN_141d08850(void* self, void* item);
extern "C" void FUN_141d03be0(void* self);

struct SphereConstructor_141ce4e70 {
    void* vtable;
    float radius;
    uint32_t unk0c;
};

struct List_141ce4e70 {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t count;
};

extern "C" bool FUN_141ce4f00(void* self, List_141ce4e70* list)
{
    SphereConstructor_141ce4e70 ctor;
    ctor.vtable = &DAT_142e32d30;
    ctor.radius = DAT_142c48d60;
    ctor.unk0c = 3;
    FUN_141d03c10(&ctor);

    uint32_t i = 0;
    if (list->count > 0) {
        do {
            uint8_t* base = reinterpret_cast<uint8_t*>(list->data);
            void* item = base + static_cast<uint64_t>(i) * 12;
            void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
            FUN_141d08850(target, item);
            ++i;
        } while (i < list->count);
    }

    FUN_141d03be0(&ctor);
    return true;
}
}   // namespace f4m_141ce4f00
