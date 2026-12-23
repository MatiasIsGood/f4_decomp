// src/f4staging/f4blk_1424a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1424ac020
namespace f4m_1424ac020 {
// A reference-counted object released with a one-shot flag.  src: reasoned name
struct RefObject {
    virtual void Release(int flags);
};

// The owner of one such object.  src: reasoned name
struct RefOwner {
    char pad00[0x18];
    RefObject* object;  // +0x18
};

// Replaces the owner's object, releasing the old one.  src: reasoned name
void FUN_1424ac020(RefOwner* self, RefObject* value)
{
    RefObject* old = self->object;
    if (old != NULL)
        old->Release(1);

    self->object = value;
}
}   // namespace f4m_1424ac020

// @f4 0x1424ac080
namespace f4m_1424ac080 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern float DAT_143845850;
unsigned __int64 FUN_141b158f0();

void FUN_1424ac080(Object* apThis, float afArg1)
{
	unsigned __int64 r0 = FUN_141b158f0();
	unsigned __int64 v0 = r0;
	apThis->u8 = v0;
	unsigned __int64 v1 = (__int64)(DAT_143845850 * afArg1);
	float v2 = DAT_143845850 * afArg1;
	apThis->u10 = v1;
}
}   // namespace f4m_1424ac080

// @f4 0x1424ac100
namespace f4m_1424ac100 {
struct Task
{
    uint8_t unknown000[0x60];
    void* event;
    void* waitObject;
    uint8_t unknown070[5];
    uint8_t state;
};

uint32_t FUN_1424ac100(Task* task)
{
    task->state = 1;
    SetEvent(task->event);
    return WaitForSingleObjectEx(task->waitObject, (uint32_t)-1, FALSE);
}
}   // namespace f4m_1424ac100

// @f4 0x1424ac420
namespace f4m_1424ac420 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x2c80];
    Object2* m2c80;
};

struct Object2
{
    uint8_t pad0[0x800];
    unsigned char m800;
    uint8_t pad801[0x11ff];
    unsigned char m1a00;
};

struct Object3
{
    Object6* m0;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

void FUN_1424aa900(void*, Object4*);
Object4* FUN_1424ab530(void*, void*);

bool FUN_1424ac420(Object* apArg1, Object3* apArg2)
{
    Object4* value2;
    if (apArg1->m2c80 != 0)
    {
        value2 = FUN_1424ab530((uint8_t*)apArg1->m2c80 + 0x800, apArg2);
    }
    else
    {
        value2 = 0;
    }
    bool value3 = value2 != 0;
    if (value3)
    {
        Object6* oldValue = apArg2->m0;
        Object5* newValue = value2->m0;
        int refCount = -1;
        if (oldValue != (Object6*)newValue)
        {
            if (newValue != 0)
            {
                _InterlockedIncrement((long*)&newValue->m8);
            }
            apArg2->m0 = (Object6 *)(newValue);
            if (oldValue != 0)
            {
                int result = _InterlockedExchangeAdd((long*)&oldValue->m8, refCount);
                if (result - 1 == 0)
                {
                    oldValue->vf1();
                }
            }
        }
        if (value2->m0 != 0)
        {
            Object5* value9 = value2->m0;
            long count0 = _InterlockedDecrement((long*)&value2->m0->m8);
            if (count0 == 0)
            {
                value9->vf1();
            }
        }
        FUN_1424aa900((uint8_t*)apArg1->m2c80 + 0x1a00, value2);
    }
    return value3;
}
}   // namespace f4m_1424ac420

// @f4 0x1424ac4e0
namespace f4m_1424ac4e0 {
extern "C" void* FUN_1424ab530(void* self);
extern "C" void FUN_1424aa900(void* self, void* ptr);

struct Cls_1424ac4e0 {
    uint8_t unk00[0x2c80];
    void* unk_2c80;
};

struct RefCounted_1424ac4e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_1424ac4e0(Cls_1424ac4e0* self, void** src)
{
    void* rax = FUN_1424ab530(reinterpret_cast<uint8_t*>(self->unk_2c80) + 0x1a00);
    void* rdx = rax;
    bool bl = (rax != nullptr);
    if (bl) {
        if (rax != nullptr) {
            void* val = *src;
            *reinterpret_cast<void**>(rdx) = val;
            void* val2 = *src;
            if (val2 != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_1424ac4e0*>(val2)->refCount);
            }
            *reinterpret_cast<void**>(rdx) = val2;
        } else {
            rdx = nullptr;
        }
        FUN_1424aa900(reinterpret_cast<uint8_t*>(self->unk_2c80) + 0x800, rdx);
    }
    return bl;
}
}   // namespace f4m_1424ac4e0

// @f4 0x1424ac700
namespace f4m_1424ac700 {
struct Cls_1424ac700 {
    float f00;
    float f04;
    float f08;
    uint16_t u0c;
    uint32_t u10;
};

extern "C" void FUN_1424ac700(Cls_1424ac700* self, void* writer)
{
    void** vtbl = *reinterpret_cast<void***>(writer);
    typedef void (*SetFloatFn)(void*, float);
    typedef void (*SetWordFn)(void*, uint16_t);
    typedef void (*SetDwordFn)(void*, uint32_t);
    reinterpret_cast<SetFloatFn>(vtbl[1])(writer, self->f00);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetFloatFn>(vtbl[1])(writer, self->f04);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetFloatFn>(vtbl[1])(writer, self->f08);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetWordFn>(vtbl[6])(writer, self->u0c);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetDwordFn>(vtbl[4])(writer, self->u10);
}
}   // namespace f4m_1424ac700

// @f4 0x1424ac770
namespace f4m_1424ac770 {
struct Cls_1424ac770 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void FUN_1424ac770(Cls_1424ac770* self, void* reader)
{
    void** vtbl = *reinterpret_cast<void***>(reader);
    typedef void (*Fn8)(void*, void*);
    typedef void (*Fn30)(void*, void*);
    typedef void (*Fn20)(void*, void*);
    reinterpret_cast<Fn8>(vtbl[1])(reader, &self->unk00);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn8>(vtbl[1])(reader, &self->unk04);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn8>(vtbl[1])(reader, &self->unk08);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn30>(vtbl[6])(reader, &self->unk0c);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn20>(vtbl[4])(reader, &self->unk10);
}
}   // namespace f4m_1424ac770

// @f4 0x1424ac7e0
namespace f4m_1424ac7e0 {
void FUN_141b10fd0(BSTArrayHeapAllocator *);
void FUN_141b10d00(BSTArrayBase *);
struct NavArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  NavArray() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&count);
  }
};
extern char DAT_1438a3a94, DAT_1438a3a98, DAT_1436d13e4, DAT_1436cdad4,
    DAT_1438a3a9c;
struct NavTable {
  __int64 allocator;
  unsigned bucketPolicy, capacity, freeCount, lastFree;
  const void *sentinel;
  void *allocationPolicy, *entries;
  NavTable(const void *end)
      : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
};
struct BSNavmeshGrid;
void FUN_14250c330(BSNavmeshGrid *);
struct BSNavmeshGrid {
  BSNavmeshGrid() { FUN_14250c330(this); }
  unsigned gridSize;
  float columnLength, rowLength, minBounds[3], maxBounds[3];
  void *gridData;
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryScope {
  unsigned previous;
  MemoryScope(unsigned n) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = n; }
  void restore() { DAT_146a8c9c0 = previous; }
};
extern unsigned DAT_1438cce00;
struct NavMemoryManager {
  void FUN_141b0f450(unsigned *);
  void *FUN_141b0efd0(size_t, unsigned, bool);
};
extern NavMemoryManager DAT_1438cc980;
// src: RTTI and public BSNavmesh layout
struct BSIntrusiveRefCounted {
  unsigned refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
};
struct CellPointer {
  void *ptr;
  CellPointer() : ptr(0) {}
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const = 0;
  NavArray vertices, triangles, extraEdgeInfo, doorPortals, closedDoors,
      coverArray;
  NavTable coverMap;
  BSNavmeshGrid meshGrid;
  NavArray obstacles;
  NavTable *triangleToObstacleMap;
  NavArray obstaclePOVs;
  NavTable precuts, activePrecuts, portalSwaps;
  NavArray disabledLinks;
  CellPointer parentCell;
  void *navmeshInfo;
  NavArray waypoints;
  BSNavmesh();
};
BSNavmesh::BSNavmesh()
    : coverMap(&DAT_1438a3a94), triangleToObstacleMap(0),
      precuts(&DAT_1438a3a98), activePrecuts(&DAT_1436d13e4),
      portalSwaps(&DAT_1436cdad4), navmeshInfo(0) {
  MemoryScope context(72);
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
  void *storage = DAT_1438cc980.FUN_141b0efd0(sizeof(NavTable), 0, false);
  triangleToObstacleMap = storage ? new (storage) NavTable(&DAT_1438a3a9c) : 0;
  context.restore();
}
}   // namespace f4m_1424ac7e0

// @f4 0x1424acde0
namespace f4m_1424acde0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1424acde0(Obj* self) { return (Obj*)((char*)self + 0x1e0); }
}   // namespace f4m_1424acde0

// @f4 0x1424acdf0
namespace f4m_1424acdf0 {
struct Obj {
    char m_pad_0x0[0x1e8];
    void* m_value;
};

void* FUN_1424acdf0(Obj* self) { return self->m_value; }
}   // namespace f4m_1424acdf0
