// src/f4staging/f4blk_141f40000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

// @f4 0x141f4d1f0
#pragma push_macro("s_alloc")
namespace f4m_141f4d1f0 {
extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0

struct hkbCustomTestGeneratorNestedTypesBase
{
	virtual ~hkbCustomTestGeneratorNestedTypesBase();
	hkbCustomTestGeneratorNestedTypesBase(hkbCustomTestGeneratorNestedTypesBase const&);
	hkbCustomTestGeneratorNestedTypesBase& operator=(hkbCustomTestGeneratorNestedTypesBase const&);
	double m_data[87];
};

// src: PC_PDB_2019 0x141f4d1f0
hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>& FUN_141f4d1f0(hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>* self, hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace f4m_141f4d1f0
#pragma pop_macro("s_alloc")

// @f4 0x141f4dd80
namespace f4m_141f4dd80 {
struct hkResult {
    hkResult() {}
    int32_t m_enum;
};

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

class hkStringPtr {
public:
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);

    const char* m_stringAndFlag;
};

struct hkBool {
    char m_bool;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
        }
    }

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

class hkbGenerator : public hkReferencedObject {};
class hkbModifier : public hkReferencedObject {};
class hkbCustomIdSelector : public hkReferencedObject {};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline hkRefPtr& operator=(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
        return *this;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkPodArray& operator=(const hkPodArray& a) {
        int32_t cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < a.m_size) {
            if ((m_capacityAndFlags & 0x80000000) == 0) {
                hkContainerHeapAllocator::get().bufFree(m_data, cap * static_cast<int32_t>(sizeof(T)));
            }
            int32_t req = a.m_size * static_cast<int32_t>(sizeof(T));
            m_data = static_cast<T*>(hkContainerHeapAllocator::get().bufAlloc(req));
            m_capacityAndFlags = req / static_cast<int32_t>(sizeof(T));
        }
        int32_t n = a.m_size;
        m_size = n;
        T* dst = m_data;
        const T* src = a.m_data;
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
        return *this;
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkObjArray& operator=(const hkObjArray& other) {
        int32_t oldSize = m_size;
        int32_t newSize = other.m_size;
        int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
        int32_t cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < newSize) {
            int32_t doubled = cap + cap;
            int32_t req = (newSize < doubled) ? doubled : newSize;
            hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, req, static_cast<int32_t>(sizeof(T)));
        }
        T* destroyBase = m_data + newSize;
        for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
            destroyBase[i].~T();
        }
        const T* srcAssign = other.m_data;
        T* dstAssign = m_data;
        for (int32_t i = 0; i < minSize; ++i) {
            dstAssign[i] = srcAssign[i];
        }
        const T* src = other.m_data + minSize;
        T* dst = m_data + minSize;
        int32_t extra = newSize - minSize;
        for (int32_t i = 0; i < extra; ++i) {
            new (dst + i) T(src[i]);
        }
        m_size = newSize;
        return *this;
    }
};

struct hkbCustomTestGeneratorComplexTypes {
    virtual ~hkbCustomTestGeneratorComplexTypes();
    hkbCustomTestGeneratorComplexTypes& operator=(const hkbCustomTestGeneratorComplexTypes& rhs);

    uint8_t unk08[0x178];
};

struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    hkbCustomTestGeneratorNestedTypesBase& operator=(const hkbCustomTestGeneratorNestedTypesBase& __that);

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;
    hkRefPtr<hkbGenerator> m_nestedTypeHkbGeneratorRefPtr;
    hkbModifier* m_nestedTypeHkbModifierPtr;
    hkRefPtr<hkbModifier> m_nestedTypeHkbModifierRefPtr;
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;
    hkRefPtr<hkbCustomIdSelector> m_nestedTypeHkbCustomIdSelectorRefPtr;
    hkPodArray<bool> m_nestedTypeArrayBool;
    hkPodArray<hkBool> m_nestedTypeArrayHkBool;
    hkPodArray<const char*> m_nestedTypeArrayCString;
    hkObjArray<hkStringPtr> m_nestedTypeArrayHkStringPtr;
    hkPodArray<signed char> m_nestedTypeArrayHkInt8;
    hkPodArray<short> m_nestedTypeArrayHkInt16;
    hkPodArray<int> m_nestedTypeArrayHkInt32;
    hkPodArray<unsigned char> m_nestedTypeArrayHkUint8;
    hkPodArray<unsigned short> m_nestedTypeArrayHkUint16;
    hkPodArray<unsigned int> m_nestedTypeArrayHkUint32;
    hkPodArray<float> m_nestedTypeArrayHkReal;
    hkPodArray<hkbGenerator*> m_nestedTypeArrayHkbGeneratorPtr;
    hkObjArray<hkRefPtr<hkbGenerator> > m_nestedTypeArrayHkbGeneratorRefPtr;
    hkPodArray<hkbModifier*> m_nestedTypeArrayHkbModifierPtr;
    hkObjArray<hkRefPtr<hkbModifier> > m_nestedTypeArrayHkbModifierRefPtr;
    hkPodArray<hkbCustomIdSelector*> m_nestedTypeArrayHkbCustomIdSelectorPtr;
    hkObjArray<hkRefPtr<hkbCustomIdSelector> > m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
};

// src: PC_PDB_2019 0x141f4dd80
hkbCustomTestGeneratorNestedTypesBase& hkbCustomTestGeneratorNestedTypesBase::operator=(
    const hkbCustomTestGeneratorNestedTypesBase& __that) {
    hkbCustomTestGeneratorComplexTypes::operator=(__that);
    m_nestedTypeHkbGeneratorPtr = __that.m_nestedTypeHkbGeneratorPtr;
    m_nestedTypeHkbGeneratorRefPtr = __that.m_nestedTypeHkbGeneratorRefPtr;
    m_nestedTypeHkbModifierPtr = __that.m_nestedTypeHkbModifierPtr;
    m_nestedTypeHkbModifierRefPtr = __that.m_nestedTypeHkbModifierRefPtr;
    m_nestedTypeHkbCustomIdSelectorPtr = __that.m_nestedTypeHkbCustomIdSelectorPtr;
    m_nestedTypeHkbCustomIdSelectorRefPtr = __that.m_nestedTypeHkbCustomIdSelectorRefPtr;
    m_nestedTypeArrayBool = __that.m_nestedTypeArrayBool;
    m_nestedTypeArrayHkBool = __that.m_nestedTypeArrayHkBool;
    m_nestedTypeArrayCString = __that.m_nestedTypeArrayCString;
    m_nestedTypeArrayHkStringPtr = __that.m_nestedTypeArrayHkStringPtr;
    m_nestedTypeArrayHkInt8 = __that.m_nestedTypeArrayHkInt8;
    m_nestedTypeArrayHkInt16 = __that.m_nestedTypeArrayHkInt16;
    m_nestedTypeArrayHkInt32 = __that.m_nestedTypeArrayHkInt32;
    m_nestedTypeArrayHkUint8 = __that.m_nestedTypeArrayHkUint8;
    m_nestedTypeArrayHkUint16 = __that.m_nestedTypeArrayHkUint16;
    m_nestedTypeArrayHkUint32 = __that.m_nestedTypeArrayHkUint32;
    m_nestedTypeArrayHkReal = __that.m_nestedTypeArrayHkReal;
    m_nestedTypeArrayHkbGeneratorPtr = __that.m_nestedTypeArrayHkbGeneratorPtr;
    m_nestedTypeArrayHkbGeneratorRefPtr = __that.m_nestedTypeArrayHkbGeneratorRefPtr;
    m_nestedTypeArrayHkbModifierPtr = __that.m_nestedTypeArrayHkbModifierPtr;
    m_nestedTypeArrayHkbModifierRefPtr = __that.m_nestedTypeArrayHkbModifierRefPtr;
    m_nestedTypeArrayHkbCustomIdSelectorPtr = __that.m_nestedTypeArrayHkbCustomIdSelectorPtr;
    m_nestedTypeArrayHkbCustomIdSelectorRefPtr = __that.m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
    return *this;
}
}   // namespace f4m_141f4dd80
