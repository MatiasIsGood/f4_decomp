// src/f4staging/f4blk_141ec0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x141ec2100
namespace f4m_141ec2100 {
// src: reasoned hclSimClothData::addAction
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
class hkArrayUtil { public: static void _reserveMore(hkMemoryAllocator& a, void* arr, int elemSize); };
struct hclAction { void* vt; union { unsigned int flagsAndSize; struct { unsigned short memSize; short refCount; }; }; };
struct hkPtrArr { hclAction** m_data; int m_size; int m_capAndFlags; };
struct hclSimClothData { char pad[0xe8]; hkPtrArr m_actions; void addAction(hclAction const* action); };
void hclSimClothData::addAction(hclAction const* action)
{
  hclAction* a = const_cast<hclAction*>(action);
  if (a->refCount != 0) {
    long old, nw;
    do {
      old = *(long*)&a->flagsAndSize;
      nw = (((old + 1) ^ old) & 0xffff) ^ old;
    } while (_InterlockedCompareExchange((long*)&a->flagsAndSize, nw, old) != old);
  }
  hkPtrArr* arr = &m_actions;
  if (arr->m_size == (arr->m_capAndFlags & 0x3fffffff))
    hkArrayUtil::_reserveMore(DAT_14382a4d0, arr, 8);
  arr->m_data[arr->m_size] = a;
  arr->m_size++;
}
}   // namespace f4m_141ec2100

// @f4 0x141ec26d0
namespace f4m_141ec26d0 {
// src: PC_PDB_2019 0x141ec26d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

struct hkBool_0C
{
    hkBool_0C() : unk00(0) {}

    uint8_t unk00;   // 00
};

namespace hclSimClothData {
class LandscapeCollisionData
{
public:
    LandscapeCollisionData();

    float m_landscapeRadius;   // 00
    hkBool m_enableStuckParticleDetection;   // 04 hkBool
    float m_stuckParticlesStretchFactorSq;   // 08
    hkBool_0C m_pinchDetectionEnabled;   // 0C hkBool
    char m_pinchDetectionPriority;   // 0D
    float m_pinchDetectionRadius;   // 10
};
}


hclSimClothData::LandscapeCollisionData::LandscapeCollisionData()
    : m_landscapeRadius(0.0500000007f), m_enableStuckParticleDetection(), m_stuckParticlesStretchFactorSq(9.0f), m_pinchDetectionEnabled(), m_pinchDetectionPriority(0), m_pinchDetectionRadius(0.0f)
{
}
}   // namespace f4m_141ec26d0

// @f4 0x141ec29a0
namespace f4m_141ec29a0 {
class DispatchInterface141ec29a0_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_141dd9d80(uint64_t, uint64_t, uint64_t);

extern uint32_t DAT_145b02960;

uint64_t FUN_141ec29a0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = DAT_145b02960;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141ec29a0_28*>(value3)->Invoke(0x1e0);
    if (!(callResult2 == 0)) {
        return FUN_141dd9d80(callResult2, arg1, arg2);
    }
    return callResult2;
}
}   // namespace f4m_141ec29a0

// @f4 0x141ec2a00
namespace f4m_141ec2a00 {
// src: PC_PDB_2019 0x141ec2a00 hclSimClothData::createPoseBuffer
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual void* Unknown0();
    virtual void* blockAlloc(int nbytes) throw();
};
class hkMemoryRouter {
public:
    char pad[0x58];
    hkMemoryAllocator* m_heap;
};
struct hkMatrix4f { __m128 c[4]; };
extern hkMatrix4f DAT_143828620;

class hclBuffer {
public:
    hclBuffer() throw();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) throw() {}
    char pad10[0x10 - 0x0];
    void* ptr10;
    int i18;
    unsigned char b1c;
    char pad1d[3];
    int i20;
    char pad24[4];
    void* ptr28;
    int i30;
    unsigned char b34;
    unsigned char b35;
    char pad36[2];
    void* ptr38;
    char pad40[0x40];
    hkMatrix4f m80;
    hkMatrix4f mc0;
    char pad100[0x10];
};
struct Pose { char pad[0x18]; void* p18; int i20; };

class hclSimClothData {
public:
    hclBuffer* createPoseBuffer(unsigned int poseIndex) const throw();
    char pad[0x58];
    void* tri;
    int numTri;
    char pad2[0xd8 - 0x64];
    Pose** poses;
};

hclBuffer* hclSimClothData::createPoseBuffer(unsigned int poseIndex) const throw()
{
    Pose* pose = poses[(int)poseIndex];
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x110);
    hclBuffer* b = mem ? new (mem) hclBuffer() : 0;
    b->ptr10 = pose->p18;
    b->i18 = pose->i20;
    b->b1c = 0x10;
    b->i20 = 1;
    b->b35 = 0;
    b->ptr28 = tri;
    int third = numTri / 3;
    b->b34 = 0xc;
    b->ptr38 = 0;
    b->i30 = third;
    b->mc0 = DAT_143828620;
    b->m80 = DAT_143828620;
    return b;
}
}   // namespace f4m_141ec2a00

// @f4 0x141ec2b20
namespace f4m_141ec2b20 {
extern __m128 DAT_142e9cf40;

struct OverridableSimulationInfo
{
    __m128 m_gravity;
    float m_globalDampingPerSecond;
    float m_collisionTolerance;
    uint32_t m_subSteps;
    uint8_t m_pinchDetectionEnabled;
    uint8_t m_landscapeCollisionEnabled;
    uint8_t m_transferMotionEnabled;
};

OverridableSimulationInfo* FUN_141ec2b20(OverridableSimulationInfo* apArg1)
{
    __m128 gravity = DAT_142e9cf40;
    apArg1->m_globalDampingPerSecond = 0.2f;
    apArg1->m_collisionTolerance = 0.2f;
    apArg1->m_subSteps = 0;
    apArg1->m_pinchDetectionEnabled = 0;
    apArg1->m_landscapeCollisionEnabled = 0;
    apArg1->m_transferMotionEnabled = 0;
    OverridableSimulationInfo* result = apArg1;
    (&apArg1->m_gravity)[0] = gravity;
    return result;
}
}   // namespace f4m_141ec2b20

// @f4 0x141ec2b50
namespace f4m_141ec2b50 {
#pragma pack(push, 1)
struct Object
{
	unsigned int u0;
	unsigned __int64 u4;
	unsigned int uc;
};
#pragma pack(pop)

Object* FUN_141ec2b50(Object* apThis)
{
	apThis->u0 = 0x3f800000;
	apThis->u4 = 0x3f800000;
	apThis->uc = 0x3f000000;
	return apThis;
}
}   // namespace f4m_141ec2b50

// @f4 0x141ec2ba0
namespace f4m_141ec2ba0 {
struct Object
{
	volatile unsigned int u0;
	char pad04[0x4];
	volatile unsigned __int64 u8;
	volatile unsigned int u10;
	volatile unsigned int u14;
	volatile unsigned __int64 u18;
	volatile unsigned int u20;
	volatile unsigned int u24;
};


Object* FUN_141ec2ba0(Object* apThis)
{
	apThis->u0 = 0xffffffff;
	apThis->u14 = 0x80000000;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0x80000000;
	return apThis;
}
}   // namespace f4m_141ec2ba0

// @f4 0x141ec2bd0
namespace f4m_141ec2bd0 {
// Fills the record with its defaults (two scales of 1, everything else cleared) and returns it.
char* FUN_141ec2bd0(char* record)
{
    *reinterpret_cast<void**>(record) = 0;
    record[8] = 0;
    *reinterpret_cast<uint32_t*>(record + 0xC) = 0;
    *reinterpret_cast<uint32_t*>(record + 0x10) = 0;
    *reinterpret_cast<uint32_t*>(record + 0x14) = 0;
    *reinterpret_cast<float*>(record + 0x18) = 1.0f;
    record[0x1C] = 0;
    *reinterpret_cast<void**>(record + 0x20) = 0;
    *reinterpret_cast<uint32_t*>(record + 0x28) = 0;
    *reinterpret_cast<float*>(record + 0x2C) = 1.0f;
    return record;
}
}   // namespace f4m_141ec2bd0

// @f4 0x141ec2c10
namespace f4m_141ec2c10 {
struct CopyData
{
	int a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11;
};

struct Target
{
	char pad0[0x2e];
	bool flag;
	char pad1[0x150 - 0x2f];
	CopyData data;
};

void FUN_141ec2c10(Target* self, const CopyData* src)
{
	self->flag = true;
	self->data = *src;
}
}   // namespace f4m_141ec2c10

// @f4 0x141ec2c90
namespace f4m_141ec2c90 {
// An object with a flag at +0x2e.  src: reasoned name
struct Object {
    char unknown000[0x2e];
    bool flag;

    void FUN_141ec2c90();
};

// Clears the flag if it is set.
void Object::FUN_141ec2c90()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_141ec2c90

// @f4 0x141ec2ca0
namespace f4m_141ec2ca0 {
void FUN_141ec2b50(uint64_t);

void FUN_141ec2ca0(int64_t argument1,uint32_t argument2)



{

  uint64_t value1;

  

  if (0 < (int)argument2) {

    value1 = (uint64_t)argument2;

    do {

      if (argument1 != 0) {

        FUN_141ec2b50((uint64_t)(argument1));

      }

      argument1 = argument1 + 0x10;

      value1 = value1 - 1;

    } while (value1 != 0);

  }

  return;

}
}   // namespace f4m_141ec2ca0

// @f4 0x141ec2e20
namespace f4m_141ec2e20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141ec2e20(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141ec2e20

// @f4 0x141ec2e80
namespace f4m_141ec2e80 {
// src: New Vegas reference; FO4 target uses its address-specific name.
struct Element { int a,b; };
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141ec2e80(Allocator& allocator, const Element& value);
};
void Array::FUN_141ec2e80(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 new (data+count) Element(value);
 ++count;
}
}   // namespace f4m_141ec2e80

// @f4 0x141ec2ee0
namespace f4m_141ec2ee0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141ec2ee0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141ec2ee0

// @f4 0x141ec2fd0
namespace f4m_141ec2fd0 {
extern "C" void FUN_1414d7200(void* a, void* b, uint32_t c);
extern "C" float DAT_14382a4d0;

struct Cls_141ec2fd0 {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

extern "C" void FUN_141ec2fd0(Cls_141ec2fd0* self, void** item)
{
    uint32_t cap = self->capacity & 0x3FFFFFFF;
    if (self->size == cap) {
        FUN_1414d7200(&DAT_14382a4d0, self, 8);
    }
    int32_t index = static_cast<int32_t>(self->size);
    void** slot = &self->data[index];
    if (slot != nullptr) {
        *slot = *item;
    }
    self->size++;
}
}   // namespace f4m_141ec2fd0
