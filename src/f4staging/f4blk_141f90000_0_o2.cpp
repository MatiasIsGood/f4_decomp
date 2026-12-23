// src/f4staging/f4blk_141f90000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f90af0
namespace f4m_141f90af0 {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator1415d86a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator1415d86a0 DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer1415d86a0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void FUN_141f90af0(IntBuffer1415d86a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator1415d86a0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141f90af0

// @f4 0x141f90b50
namespace f4m_141f90b50 {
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
void* FUN_141f90b50(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f90b50

// @f4 0x141f90b80
namespace f4m_141f90b80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Thread-local slot that holds the current thread's memory router.
extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
    uint8_t stack[0x50];  // embedded LIFO allocator
    hkMemoryAllocator* temp;
    hkMemoryAllocator* heap;
};

struct hkReferencedObject
{
    const void* const* vtable;
    uint16_t referenceCount;
    uint16_t memSizeAndFlags;  // 0xffff when the size is not recorded
};

// Class operator delete: hand the block back to the thread's heap allocator, using the recorded
// object size when there is one and the size passed by the compiler otherwise.
void FUN_141f90b80(void* p, size_t requestedSize)
{
    const hkReferencedObject* object = static_cast<const hkReferencedObject*>(p);
    int numBytes = static_cast<int>(requestedSize);
    if (object->memSizeAndFlags != 0xffff)
        numBytes = object->memSizeAndFlags;
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    router->heap->blockFree(p, numBytes);
}
}   // namespace f4m_141f90b80

// @f4 0x141f90be0
namespace f4m_141f90be0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};extern void* DAT_142c4a7c0[];struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;ArrayStorage array;void* field20;void* field28;Owner* FUN_141f90be0(unsigned);};Owner* Owner::FUN_141f90be0(unsigned flags){array.release(4);vtable=DAT_142c4a7c0;if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141f90be0

// @f4 0x141f90cc0
namespace f4m_141f90cc0 {
struct Object
{
    uint8_t pad0[0x20];
    __m128 m20;
    __m128 m30;
};

struct Object2
{
    __m128 m0;
};

struct Object3
{
    __m128 m0;
};

struct Object4
{
    __m128 m0;
};

void* FUN_141f90cc0(Object* apArg1, Object2* __restrict apArg2, void* __restrict apArg3, void* apArg4, Object4* __restrict apArg5, Object3* __restrict apArg6)
{
    __m128 xmm2;
    __m128 xmm1;
    xmm2 = apArg2->m0;
    xmm1 = apArg1->m30;
    auto t1 = apArg1->m20;
    xmm2 = _mm_sub_ps(xmm2, t1);
    __m128 xmm0 = xmm1;
    (&apArg6->m0)[0] = xmm1;
    xmm0 = _mm_shuffle_ps(xmm0, xmm1, 0xc9);
    xmm0 = _mm_mul_ps(xmm0, xmm2);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xc9);
    xmm2 = _mm_mul_ps(xmm2, xmm1);
    xmm2 = _mm_sub_ps(xmm2, xmm0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xc9);
    (&apArg5->m0)[0] = xmm2;
    return apArg5;
}
}   // namespace f4m_141f90cc0

// @f4 0x141f90d00
namespace f4m_141f90d00 {
class hclConstraintSet;
void FUN_141f78270(hclConstraintSet* constraint, uint32_t type);

class __declspec(novtable) hclConstraintSet
{
public:
    explicit hclConstraintSet(uint32_t type) { FUN_141f78270(this, type); }
    virtual ~hclConstraintSet() {}

private:
    uint32_t referenceCountAndFlags;
    const char* name;
    uint32_t constraintType;
};

template <class T>
struct ConstraintArray
{
    T* data;
    int32_t size;
    uint32_t capacityAndFlags;

    ConstraintArray() : data(0), size(0), capacityAndFlags(0x80000000u) {}
};

struct VolumeParticle;
struct VolumeTriangle;

class hclVolumeConstraint : public hclConstraintSet
{
public:
    hclVolumeConstraint() : hclConstraintSet(6) {}
    virtual ~hclVolumeConstraint() {}

    hclVolumeConstraint* FUN_141f90d00();

private:
    ConstraintArray<VolumeParticle> particles;
    ConstraintArray<VolumeTriangle> triangles;
};

hclVolumeConstraint* hclVolumeConstraint::FUN_141f90d00()
{
    this->hclVolumeConstraint::hclVolumeConstraint();
    return this;
}
}   // namespace f4m_141f90d00

// @f4 0x141f90d50
namespace f4m_141f90d50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
};


extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern int DAT_145b02960;
extern unsigned char DAT_142ea94f8[];
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

Object3* FUN_141f90d50()
{
    Object* result = (Object*)TlsGetValue(DAT_145b02960);
    Object3* result2 = (Object3*)result->m58->vf1(0x80);
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m0 = DAT_142ea94f8;
    }
    result2->m10 = DAT_143828620;
    result2->m20 = DAT_143828630;
    result2->m30 = DAT_143828640;
    result2->m40 = _mm_setzero_ps();
    result2->m50 = DAT_143828620;
    result2->m60 = DAT_143828630;
    result2->m70 = DAT_143828640;
    return result2;
}
}   // namespace f4m_141f90d50

// @f4 0x141f90de0
namespace f4m_141f90de0 {
struct Bool_141f90de0 {
    char value;
    Bool_141f90de0(bool b) : value(b) {}
};

struct hclVolumeConstraint_141f90de0 {
    char unused0[0x28];
    int count;
    Bool_141f90de0 FUN_141f90de0() const;
};

// src: RTTI (slot 5 of hclVolumeConstraint's vtable); the function's name is not known. Answers (as a one-byte boolean
// returned by value) whether the constraint's 32-byte entries fit in 0x4000 bytes.
Bool_141f90de0 hclVolumeConstraint_141f90de0::FUN_141f90de0() const
{
    return Bool_141f90de0(static_cast<uint64_t>(count) * 32 <= 0x4000);
}
}   // namespace f4m_141f90de0

// @f4 0x141f90e00
namespace f4m_141f90e00 {
class hclVolumeConstraint;

unsigned int FUN_141f90e00(const hclVolumeConstraint*)
{
    return 1u;
}
}   // namespace f4m_141f90e00

// @f4 0x141f90e10
namespace f4m_141f90e10 {
extern unsigned long DAT_145b02f18; // Monitor stream TLS slot.
extern const char DAT_142c630d0[]; // Monitor stream timer-end command.

class hkMonitorStream
{
public:
    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    void addTimer(const char* command)
    {
        if (m_end < m_capacity) {
            TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
            timer->m_command = command;
            timer->m_time = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        unsigned int m_time;
        unsigned int m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacityEnd;
    char* m_capacity;
};

class hclClothInstance;

class hclSimClothInstance : public hkReferencedObject
{
public:
    hkReferencedObject* getConstraintInstanceData(int constraintIndex) const
    {
        for (int index = 0; index < m_constraintInstanceDatas.getSize(); ++index) {
            if (m_constraintInstanceDatas[index].m_constraintIndex == constraintIndex) {
                return m_constraintInstanceDatas[index].m_data.val();
            }
        }
        return 0;
    }

    hkVector4f* getParticlePositions()
    {
        return m_particlePositions;
    }

private:
    struct ConstraintInstanceData
    {
        int m_constraintIndex;
        hkRefPtr<hkReferencedObject> m_data;
    };

    unsigned char unknownSimClothData[8];
    hkVector4f* m_particlePositions;
    unsigned char unknownParticleData[0x90];
    hkArray<ConstraintInstanceData, hkContainerHeapAllocator> m_constraintInstanceDatas;
};

class hclVolumeConstraintInstanceData : public hkReferencedObject
{
public:
    hkTransformf m_frame;
    hkMatrix3f m_previousRotation;
};

class hclVolumeConstraint : public hkReferencedObject
{
public:
    virtual void apply(hclSimClothInstance* simCloth, const hclClothInstance* cloth, int constraintIndex,
        float timestep, bool preserveVelocity) const;

protected:
    void _calculateFramePosition(hkTransformf& frame, const hkVector4f* positions) const;
    void _calculateFrameRotation(hkTransformf& frame, hkMatrix3f& previousRotation, const hkVector4f* positions) const;
    void _applyForcesCpu(const hkTransformf& frame, hkVector4f* positions, const hkSimdFloat32& timestep) const;
};

// src: PC_PDB_2019 0x141f90e10
void hclVolumeConstraint::apply(hclSimClothInstance* simCloth, const hclClothInstance*, int constraintIndex,
    float timestep, bool) const
{
    if (timestep > 0.0f) {
        hclVolumeConstraintInstanceData* data = static_cast<hclVolumeConstraintInstanceData*>(
            simCloth->getConstraintInstanceData(constraintIndex));
        hkMonitorStream* monitor = hkMonitorStream::getInstancePtr();
        monitor->addTimer("TtVolume Constraints");

        _calculateFramePosition(data->m_frame, simCloth->getParticlePositions());
        _calculateFrameRotation(data->m_frame, data->m_previousRotation, simCloth->getParticlePositions());
        _applyForcesCpu(data->m_frame, simCloth->getParticlePositions(), hkSimdFloat32::convert(_mm_set1_ps(timestep)));

        monitor->addTimer(DAT_142c630d0);
    }
}
}   // namespace f4m_141f90e10

// @f4 0x141f90f60
namespace f4m_141f90f60 {
// Havok Cloth: pulls particles towards their transformed volume-frame targets.
// Original source file: Havok/Cloth/Internal/Cloth/Constraint/Volume/hclVolumeConstraintCpu.cpp

class hclConstraintSet
{
public:
	void* m_vtable;
	hkUint8 m_base[0x18];
};

// src: PC_PDB_2019
class hclVolumeConstraint : public hclConstraintSet
{
public:
	struct FrameData
	{
		hkVector4f m_frameVector;
		hkUint16 m_particleIndex;
		hkReal m_weight;
	};

	struct ApplyData
	{
		hkVector4f m_frameVector;
		hkUint16 m_particleIndex;
		hkReal m_stiffness;
	};

	hkArray<FrameData, hkContainerHeapAllocator> m_frameDatas;
	hkArray<ApplyData, hkContainerHeapAllocator> m_applyDatas;

	void _applyForcesCpu(const hkTransformf& instanceTransform, hkVector4f* positionsInOut, const hkSimdFloat32& constraintStiffness) const;
};

// src: PC_PDB_2019 0x141f90f60
void hclVolumeConstraint::_applyForcesCpu(const hkTransformf& instanceTransform, hkVector4f* positionsInOut, const hkSimdFloat32& constraintStiffness) const
{
	const int numApplyDatas = m_applyDatas.getSize();
	const ApplyData* applyData = m_applyDatas.begin();
	for (int i = 0; i < numApplyDatas; i++, applyData++)
	{
		hkVector4f targetPos;
		targetPos.setTransformedPos(instanceTransform, applyData->m_frameVector);

		const hkSimdFloat32 stiffness(constraintStiffness.getReal() * applyData->m_stiffness);

		hkVector4f delta;
		delta.setSub(targetPos, positionsInOut[applyData->m_particleIndex]);
		positionsInOut[applyData->m_particleIndex].addMul(stiffness, delta);
	}
}
}   // namespace f4m_141f90f60
