// src/f4staging/f4blk_141720000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <Windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x1417290e0
namespace f4m_1417290e0 {
extern uint32_t DAT_145b02960;

struct StackAllocator_1417290e0
{
    uint64_t unk00;         
    uint64_t unk08;         
    int32_t maxAllocation;  
    uint32_t unk14;         
    uint8_t* current;       
    uint8_t* limit;         
};

void* FUN_141506f20(StackAllocator_1417290e0* allocator, int32_t alignedSize);

void* FUN_1417290e0(uint32_t size)
{
    StackAllocator_1417290e0* allocator = (StackAllocator_1417290e0*)TlsGetValue(DAT_145b02960);
    int32_t aligned = (size + 0x7f) & ~0x7f;
    uint8_t* current = allocator->current;
    uint8_t* next = current + aligned;
    if (aligned > allocator->maxAllocation || next > allocator->limit)
        return FUN_141506f20(allocator, aligned);
    allocator->current = next;
    return current;
}
}   // namespace f4m_1417290e0

// @f4 0x141729130
namespace f4m_141729130 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void FUN_141507190(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x141729130
void FUN_141729130(bool* ptr, int n)
{
    int numBytes = (n + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(DAT_145b02960));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && ptr + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        FUN_141507190(lifo, ptr, alignedBytes);
    }
}
}   // namespace f4m_141729130

// @f4 0x1417292c0
namespace f4m_1417292c0 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
// src: PC_PDB_2019 0x1417292c0
template <>
hkLocalBuffer<bool>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (capacity * static_cast<int>(sizeof(bool)) + 127) & ~127;
    m_data = reinterpret_cast<bool*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_1417292c0

// @f4 0x141729380
namespace f4m_141729380 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

void FUN_1418ca890(Object*);

void* FUN_141729380(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_1418ca890(apArg1);
    return apArg1;
}
}   // namespace f4m_141729380

// @f4 0x1417293d0
namespace f4m_1417293d0 {
void FUN_14169a0a0(void*);

void* FUN_1417293d0(void* apArg1)
{
    FUN_14169a0a0(apArg1);
    return apArg1;
}
}   // namespace f4m_1417293d0

// @f4 0x1417294d0
namespace f4m_1417294d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417294d0)

struct hkMemoryAllocator_1417294d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417294d0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1417294d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417294d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417294d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417294d0<Elem_1417294d0>;
}   // namespace f4m_1417294d0

// @f4 0x141729530
namespace f4m_141729530 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkQuaternionf { public: __m128 m_vec; };

// src: PC_PDB_2019 0x141729530
template <>
hkArray<hkQuaternionf, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_141729530

// @f4 0x1417295b0
namespace f4m_1417295b0 {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x1417295b0

template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* unk08;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* unk20;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void FUN_141507190(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int DAT_145b02960;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void FUN_1417295b0(hkLocalBuffer<bool>* pBuffer) {
    bool* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        reinterpret_cast<char*>(pData) + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        FUN_141507190(pAllocator, pData, iAligned);
    }
}
}   // namespace f4m_1417295b0

// @f4 0x141729620
namespace f4m_141729620 {
// src: PC_PDB_2019 0x140060630 (twin 0x141729620)

struct hkMemoryAllocator_141729620 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141729620 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141729620 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141729620*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141729620<Elem_141729620>;
}   // namespace f4m_141729620

// @f4 0x141729780
namespace f4m_141729780 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141729780(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141729780

// @f4 0x1417297b0
namespace f4m_1417297b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1417297b0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417297b0

// @f4 0x141729890
namespace f4m_141729890 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141723ed0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141729890(hkObj* self, uint32_t flags) {
    FUN_141723ed0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141729890

// @f4 0x141729930
namespace f4m_141729930 {
struct Element { unsigned int values[12]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141729930(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::FUN_141729930(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141729930

// @f4 0x141729980
namespace f4m_141729980 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141729980(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141729980(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141729980

// @f4 0x1417299e0
namespace f4m_1417299e0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1417299e0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417299e0

// @f4 0x141729a30
namespace f4m_141729a30 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141729a30(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141729a30

// @f4 0x141729a80
namespace f4m_141729a80 {
struct Allocator;
extern __m128 DAT_143828470;
struct Vector{__m128 value;Vector(){value=DAT_143828470;}};struct Element{Vector first,second;void* data;unsigned count;unsigned short flags,unknown2e;Element():data(0),count(0),flags(0){}};
struct Array;void FUN_1414d7140(int*,Allocator*,Array*,int,int);
struct Array{Element* data;int count,capacity;void FUN_141729a80(Allocator&,int);};
void Array::FUN_141729a80(Allocator& alloc,int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int status;FUN_1414d7140(&status,&alloc,this,n<twice?twice:n,48);}int added=n-count;Element* first=data+count;for(int i=0;i<added;++i)new(first+i)Element;count=n;}
}   // namespace f4m_141729a80

// @f4 0x141729b30
namespace f4m_141729b30 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_141729b30(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_141729b30

// @f4 0x141729be0
namespace f4m_141729be0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141729be0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141729be0

// @f4 0x141729c40
namespace f4m_141729c40 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141729c40(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141729c40

// @f4 0x141729cc0
namespace f4m_141729cc0 {
extern const hkQuadFloat32 DAT_142db9e90; // 2.0f in each lane
extern const hkQuadFloat32 DAT_143828570; // 0.5f in each lane

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
};

class hkaPose
{
    enum BoneFlag
    {
        LOCAL_DIRTY = 1,
        MODEL_DIRTY = 2
    };

    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;
    const hkQsTransformf& getBoneModelSpace(int boneIdx) const;
public:
    const hkQsTransformf& getBoneLocalSpace(int boneIdx) const;

private:
    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

inline const hkQsTransformf& hkaPose::getBoneModelSpace(int boneIdx) const
{
    if (!(m_boneFlags[boneIdx] & MODEL_DIRTY)) {
        return m_modelPose[boneIdx];
    }
    return calculateBoneModelSpace(boneIdx);
}

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(DAT_142db9e90, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(DAT_143828570);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}

// src: PC_PDB_2019 0x141729cc0
const hkQsTransformf& hkaPose::getBoneLocalSpace(int boneIdx) const
{
    if (!(m_boneFlags[boneIdx] & LOCAL_DIRTY)) {
        return m_localPose[boneIdx];
    }

    const hkQsTransformf& modelFromBone = m_modelPose[boneIdx];
    const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
    if (parentIdx != -1) {
        const hkQsTransformf& modelFromParent = getBoneModelSpace(parentIdx);
        setRelativeTransform(m_localPose[boneIdx], modelFromParent, modelFromBone);
    } else {
        m_localPose[boneIdx] = modelFromBone;
    }

    m_boneFlags[boneIdx] &= ~LOCAL_DIRTY;
    return m_localPose[boneIdx];
}
}   // namespace f4m_141729cc0

// @f4 0x141729f60
namespace f4m_141729f60 {
void FUN_14187f0a0(void* object, unsigned int* flags, void* extra);

struct Object_141729f60 {
    char unk00[0xd4];
    unsigned int flags;  // d4
};

// src: reasoned; the flags after FUN_14187f0a0 updates a copy. Name unknown.
unsigned int FUN_141729f60(Object_141729f60* object)
{
    unsigned int flags = object->flags;
    FUN_14187f0a0(object, &flags, 0);
    return flags;
}
}   // namespace f4m_141729f60
