// src/f4staging/f4blk_140050000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x14005d030
namespace f4m_14005d030 {
// addr: 0x14005d030
// src: public symbol name, PC_PDB_2019 0x14005d030

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

struct hkReferencedObject_14005d030
{
    virtual ~hkReferencedObject_14005d030() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void deleteThisReferencedObject() {}

    union
    {
        mutable volatile long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
            {
                const_cast<hkReferencedObject_14005d030*>(this)->deleteThisReferencedObject();
            }
        }
    }
};

struct hknpShape_14005d030 : public hkReferencedObject_14005d030
{
};

template <class T>
struct hkRefPtr_14005d030
{
    T* m_pntr;

    hkRefPtr_14005d030(const hkRefPtr_14005d030& rp)
    {
        T* p = rp.m_pntr;
        if (p)
        {
            p->addReference();
        }
        m_pntr = p;
    }

    template <class U>
    hkRefPtr_14005d030(const hkRefPtr_14005d030<U>& rp)
    {
        U* p = rp.m_pntr;
        if (p)
        {
            p->addReference();
        }
        m_pntr = p;
    }

    ~hkRefPtr_14005d030()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

struct BSTArray_14005d030 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    void FUN_14005d030(unsigned int aiStartIndex, unsigned int aiCount, hkRefPtr_14005d030<hknpShape_14005d030> aP0);
};

void BSTArray_14005d030::FUN_14005d030(unsigned int aiStartIndex, unsigned int aiCount, hkRefPtr_14005d030<hknpShape_14005d030> aP0)
{
    hkRefPtr_14005d030<const hknpShape_14005d030>* pDest = (hkRefPtr_14005d030<const hknpShape_14005d030>*)data + aiStartIndex;
    if (aiCount)
    {
        size_t i = aiCount;
        do
        {
            if (pDest)
            {
                new (pDest) hkRefPtr_14005d030<const hknpShape_14005d030>(aP0);
            }
            ++pDest;
        } while (--i);
    }
}
}   // namespace f4m_14005d030

// @f4 0x14005d0f0
namespace f4m_14005d0f0 {
void* FUN_141d7f660(void* obj);

struct Bounds_14005d0f0
{
    __m128 lo;
    __m128 hi;
};

class BoundSource_14005d0f0
{
public:
    virtual void Dummy00();
    virtual void Dummy08();
    virtual void Dummy10();
    virtual void Dummy18();
    virtual void Dummy20();
    virtual void Dummy28();
    virtual void GetBounds(void* node, Bounds_14005d0f0* out);
};

struct Node_14005d0f0
{
    char pad00[0x48];
    BoundSource_14005d0f0* source; // 0x48
};

struct ObjList_14005d0f0
{
    void** data;        // 0x00
    uint32_t capacity;  // 0x08
    uint32_t pad0c;
    uint32_t size;      // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

int FUN_14005d0f0(ObjList_14005d0f0* list, Bounds_14005d0f0** accum)
{
    void** it = list->begin();
    void** last = list->end();
    for (; it != last; ++it)
    {
        if (*it)
        {
            Node_14005d0f0* node = (Node_14005d0f0*)FUN_141d7f660(*it);
            if (node && node->source)
            {
                Bounds_14005d0f0 b;
                node->source->GetBounds(node, &b);
                Bounds_14005d0f0* a = *accum;
                a->lo = _mm_min_ps(a->lo, b.lo);
                a->hi = _mm_max_ps(a->hi, b.hi);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14005d0f0

// @f4 0x14005d240
namespace f4m_14005d240 {
class FUN_14005d240Target;

class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
};

class FUN_14005d240Target;

class ObjectArray
{
public:
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t FUN_14005d240(ObjectArray* object)
{
    Element** current = object->count == 0 ? 0 : object->items;
    Element** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
    {
        Element* element = *current;
        element->unknown178();
    }
    return 1;
}
}   // namespace f4m_14005d240

// @f4 0x14005d2a0
namespace f4m_14005d2a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class NiAVObject;
class hknpWorld;

class bhkNPCollisionObject
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual void V0f();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V1a();
    virtual void V1b();
    virtual void V1c();
    virtual void V1d();
    virtual void V1e();
    virtual void V1f();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void SetSceneObject(NiAVObject* apObj);
    virtual void V29();
    virtual void V2a();
    virtual void V2b();
    virtual void V2c();
    virtual void V2d();
    virtual void SetWorld(void* apWorld);

    unsigned int m_uiRefCount;
    unsigned int pad0c;
    NiAVObject* m_pkSceneObject;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

struct Functor
{
    void* pWorld;
    void operator()(const NiPointer<bhkNPCollisionObject>& p) const
    {
        bhkNPCollisionObject* obj = p.m_pObject;
        NiAVObject* save = obj->m_pkSceneObject;
        obj->SetSceneObject(0);
        obj->SetWorld(pWorld);
        obj->SetSceneObject(save);
    }
};

struct It { NiPointer<bhkNPCollisionObject>* p; It(NiPointer<bhkNPCollisionObject>* a) : p(a) {} bool operator!=(const It& o) const { return p != o.p; } void operator++() { ++p; } NiPointer<bhkNPCollisionObject>& operator*() const { return *p; } };
struct PtrArray
{
    NiPointer<bhkNPCollisionObject>* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
    It begin() { return !size ? 0 : data; }
    It end() { return !size ? 0 : data + size; }
};

// src: PC_PDB_2019 0x14005d2a0
BSContainer::ForEachResult FUN_14005d2a0(PtrArray* self, const Functor& functor)
{
    for (It it = self->begin(), e = self->end(); it != e; ++it)
        functor(*it);
    return BSContainer::kContinue;
}
}   // namespace f4m_14005d2a0

// @f4 0x14005d340
namespace f4m_14005d340 {
extern "C" void FUN_1414b0880(void*);
void FUN_14005d340(void* p, int32_t n)
{
    if (n <= 0) return;
    uint64_t i = (uint32_t)n;
    do {
        if (p) FUN_1414b0880(p);
        p = (char*)p + 0x50;
    } while (--i);
}
}   // namespace f4m_14005d340

// @f4 0x14005d4c0
namespace f4m_14005d4c0 {
extern "C" void FUN_1414b0970(void*, void*);
void FUN_14005d4c0(void* p, int32_t n, void* arg)
{
    if (n <= 0) return;
    uint64_t i = (uint32_t)n;
    do {
        if (p) FUN_1414b0970(p, arg);
        p = (char*)p + 0x50;
    } while (--i);
}
}   // namespace f4m_14005d4c0

// @f4 0x14005d530
namespace f4m_14005d530 {
// addr: 0x14005d530
// src: public symbol name, PC_PDB_2019 0x14005d530

class hkMemoryAllocator_14005d530 {
public:
    virtual void unk00();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator_14005d530 {
    struct Allocator : public hkMemoryAllocator_14005d530 {
    };
    static hkMemoryAllocator_14005d530& getAllocator_14005d530();
};

extern hkContainerHeapAllocator_14005d530::Allocator DAT_14382a4d0;

inline hkMemoryAllocator_14005d530& hkContainerHeapAllocator_14005d530::getAllocator_14005d530()
{
    return DAT_14382a4d0;
}

struct hkArrayUint32_14005d530 {
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline ~hkArrayUint32_14005d530()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator_14005d530::getAllocator_14005d530().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 4);
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct MinMaxLevel_14005d530 {
    hkArrayUint32_14005d530 m_minMaxData;
    uint16_t m_xRes;
    uint16_t m_zRes;
};

void FUN_14005d530(MinMaxLevel_14005d530* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~MinMaxLevel_14005d530();
}
}   // namespace f4m_14005d530

// @f4 0x14005d660
namespace f4m_14005d660 {
// FUN_14005d660: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_14005d660(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_14005d660<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_14005d660

// @f4 0x14005d6e0
namespace f4m_14005d6e0 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
    uint8_t pad08[0x10];  // src: reasoned (the loop step)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hknpConstraintCinfo>(hknpConstraintCinfo* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].~hknpConstraintCinfo();
    }
}
}   // namespace f4m_14005d6e0

// @f4 0x14005d760
namespace f4m_14005d760 {
// A plain pointer to a constant string; its destructor lives in another unit.
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_pString;           // 0x00
};

// The physical properties of one collision material.
class hknpMaterial
{
public:
    ~hknpMaterial() {}

    hkStringPtr m_name;              // 0x00
    uint32_t m_isExclusive;          // 0x08
    uint32_t m_flags;                // 0x0c
    uint8_t m_triggerType;           // 0x10
    uint8_t m_triggerManifoldTolerance;  // 0x11
    uint16_t m_dynamicFriction;      // 0x12
    uint16_t m_staticFriction;       // 0x14
    uint16_t m_restitution;          // 0x16
    uint64_t m_unk18;                // 0x18
    uint64_t m_unk20;                // 0x20
    uint64_t m_unk28;                // 0x28
    uint64_t m_unk30;                // 0x30
    uint64_t m_unk38;                // 0x38
    uint64_t m_unk40;                // 0x40
    uint64_t m_unk48;                // 0x48
};

namespace hkTrait {

template <int N> struct TraitBool
{
};

}

class hkArrayUtil
{
public:
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);

    int m_dummy;                     // 0x00
};

// Destroys n elements in place, newest first.
template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}

template void hkArrayUtil::destruct<hknpMaterial>(hknpMaterial* t, int n, hkTrait::TraitBool<0>);
}   // namespace f4m_14005d760

// @f4 0x14005d8b0
namespace f4m_14005d8b0 {
class DispatchInterface14005d8b0_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1414d8420();
uint64_t FUN_1414ff3b0(uint64_t);
typedef uint64_t (*HelperCallback14005d8b0_4e)(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_145b02b90;

void FUN_14005d8b0(uint64_t arg1)
{
    const uint64_t value1 = DAT_145b02b90;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14005d8b0_1c*>(value1)->Invoke();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = FUN_1414d8420();
    const uint64_t callResult3 = FUN_1414ff3b0(callResult2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x48);
    reinterpret_cast<HelperCallback14005d8b0_4e>(value7)(arg1, callResult3, callResult1);
    return;
}
}   // namespace f4m_14005d8b0

// @f4 0x14005d910
namespace f4m_14005d910 {
// BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::BSTArray  // src: PDB 1.10.155
// Initializes the heap allocator base and the array-state base.

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);  // src: PDB 1.10.155
void FUN_141b10d00(BSTArrayBase* arrayBase);           // src: PDB 1.10.155

struct BSTArrayObj {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

BSTArrayObj* FUN_14005d910(BSTArrayObj* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14005d910

// @f4 0x14005dd00
namespace f4m_14005dd00 {
// Returns the given object unchanged.
void* FUN_14005dd00(void* object)
{
    return object;
}
}   // namespace f4m_14005dd00

// @f4 0x14005dd10
namespace f4m_14005dd10 {
// src: reasoned - copies an aligned packed vector and returns the destination.
__m128* CopyAlignedVector(__m128* destination, const __m128* source)
{
    *destination = *source;
    return destination;
}
}   // namespace f4m_14005dd10

// @f4 0x14005dd20
namespace f4m_14005dd20 {
extern "C" {
void FUN_1414e3b20(void* shape, const void* config);
void FUN_1414e3d50(void* shape);
extern const uintptr_t DAT_142c4cc98[];
}

// src: hknpBSHeightFieldShape vtable; initializes the height field shape.
void* InitializeBSHeightFieldShape(void* shape, const void* config,
                                   const void* heights, const void* materials,
                                   float heightScale)
{
    uint8_t* object = static_cast<uint8_t*>(shape);
    const uint8_t* settings = static_cast<const uint8_t*>(config);

    FUN_1414e3b20(shape, config);
    const uintptr_t* vtable = DAT_142c4cc98;
    *reinterpret_cast<float*>(object + 0x104) = heightScale;
    *reinterpret_cast<const uintptr_t**>(object) = vtable;
    *reinterpret_cast<const void**>(object + 0xf0) = heights;
    *reinterpret_cast<const void**>(object + 0xf8) = materials;
    *reinterpret_cast<uint32_t*>(object + 0x108) =
        *reinterpret_cast<const uint32_t*>(settings + 0x20);
    *reinterpret_cast<uint32_t*>(object + 0x100) =
        *reinterpret_cast<const uint32_t*>(settings + 0x24) - 1;
    FUN_1414e3d50(shape);
    return shape;
}
}   // namespace f4m_14005dd20

// @f4 0x14005ddb0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14005ddb0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// A rotation.  src: modding community (Buffout 4 PDB)
struct hkQuaternionf {
    hkVector4f m_vec;
};
class hknpShape;
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// Havok's bit flags stored in a smaller integer.  src: modding community (Havok headers)
template <typename BITS, typename STORAGE>
struct hkFlags {
    STORAGE m_storage;
};
// Small id types of the physics system.  src: PC_PDB_2019 (type names); layouts src: reasoned
struct hknpCollisionFlags {
    unsigned int m_storage;
};
struct hknpBodyId {
    unsigned int m_serialAndIndex;
};
struct hknpMotionId {
    unsigned int m_value;
};
struct hknpMaterialId {
    unsigned short m_value;
};
struct hknpBodyQualityId {
    unsigned char m_value;
};

// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr(const hkStringPtr& strRef);
    const char* m_stringAndFlag;
};
class hknpShape;
class hkLocalFrame : public hkReferencedObject {
};
namespace hknpBodyFlags {
enum SpuFlagsEnum { FORCE_NARROW_PHASE_PPU = 1 };
}

// The settings a body is made from.  src: PC_PDB_2019 (class name, field names and types of 0x14005ddb0)
class hknpBodyCinfo {
public:
    // The game's copy is the one the compiler writes: every member in order.  src: PC_PDB_2019 0x14005ddb0
    hknpBodyCinfo(const hknpBodyCinfo& other);

    const hknpShape* m_shape;                                     // +00
    hknpBodyId m_reservedBodyId;                                  // +08
    hknpMotionId m_motionId;                                      // +0C
    hknpBodyQualityId m_qualityId;                                // +10
    hknpMaterialId m_materialId;                                  // +12
    unsigned int m_collisionFilterInfo;                           // +14
    hknpCollisionFlags m_flags;                                   // +18
    float m_collisionLookAheadDistance;                           // +1C
    hkStringPtr m_name;                                           // +20
    unsigned __int64 m_userData;                                  // +28
    hkVector4f m_position;                                        // +30
    hkQuaternionf m_orientation;                                  // +40
    hkFlags<hknpBodyFlags::SpuFlagsEnum, unsigned char> m_spuFlags;  // +50
    hkRefPtr<hkLocalFrame> m_localFrame;                          // +58
};

// src: PC_PDB_2019 0x14005ddb0
hknpBodyCinfo::hknpBodyCinfo(const hknpBodyCinfo& other) :
    m_shape(other.m_shape), m_reservedBodyId(other.m_reservedBodyId), m_motionId(other.m_motionId),
    m_qualityId(other.m_qualityId), m_materialId(other.m_materialId), m_collisionFilterInfo(other.m_collisionFilterInfo),
    m_flags(other.m_flags), m_collisionLookAheadDistance(other.m_collisionLookAheadDistance), m_name(other.m_name),
    m_userData(other.m_userData), m_position(other.m_position), m_orientation(other.m_orientation),
    m_spuFlags(other.m_spuFlags), m_localFrame(other.m_localFrame)
{
}
}   // namespace f4m_14005ddb0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14005de80
namespace f4m_14005de80 {
struct Member70
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned __int64 u10;
	volatile unsigned int u18;
	volatile unsigned int u1c;
	volatile unsigned __int64 u20;
	volatile unsigned int u28;
	volatile unsigned int u2c;
	volatile unsigned __int64 u30;
	volatile unsigned int u38;
	volatile unsigned int u3c;
	volatile unsigned __int64 u40;
	volatile unsigned int u48;
	volatile unsigned int u4c;
	volatile unsigned __int64 u50;
	volatile unsigned int u58;
	volatile unsigned int u5c;
	volatile unsigned __int64 u60;
	volatile unsigned int u68;
	volatile unsigned int u6c;
	Member70 k70;
};
extern void* DAT_142c4cc50[];
void FUN_1414b0100(void* apThis);

Object* FUN_14005de80(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142c4cc50;
	apThis->u1c = 0x80000000;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0x80000000;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u3c = 0x80000000;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u4c = 0x80000000;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u5c = 0x80000000;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u6c = 0x80000000;
	FUN_1414b0100(&apThis->k70);
	return apThis;
}
}   // namespace f4m_14005de80

// @f4 0x14005df10
namespace f4m_14005df10 {
struct RefBase_14005df10 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct ScrapArr_14005df10 {
    RefBase_14005df10** data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_14005df10();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_14005df10::FUN_14005df10() {
    RefBase_14005df10** p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (*p) {
                    (*p)->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_14005df10

// @f4 0x14005dfc0
namespace f4m_14005dfc0 {
extern "C" void* DAT_14382a4d0;
typedef void (*Fn)(void*, void*, uint32_t);

struct Arr {
    void* data;
    uint32_t f8;
    uint32_t flags;
};

void FUN_14005dfc0(Arr* self)
{
    uint32_t n = self->flags;
    self->f8 = 0;
    if ((int)n >= 0) {
        ((Fn*)DAT_14382a4d0)[4]((void*)&DAT_14382a4d0, self->data, (n & 0x3fffffffu) * 2u);
    }
    self->data = nullptr;
    self->flags = 0x80000000u;
}
}   // namespace f4m_14005dfc0
