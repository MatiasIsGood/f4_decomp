// src/f4staging/f4blk_1418d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418de1b0
namespace f4m_1418de1b0 {
class hkMemoryAllocator {};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void calcContentStatistics(void*, void*) const {}
    virtual void pad2() {}
    virtual void deleteThis() const = 0;

    union RefCountWord {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        volatile long m_word;
    };
    mutable RefCountWord m_refCount;

    __forceinline void addReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur + 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
        }
    }

    __forceinline void removeReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur - 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
            if (static_cast<uint16_t>(next) == 0) {
                deleteThis();
            }
        }
    }
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

struct hknpBodyCinfo {
    uint8_t unk00[0x20];
    hkStringPtr m_name;
    uint8_t unk28[0x30];
    hkRefPtr<hkReferencedObject> m_shape;
    hknpBodyCinfo(const hknpBodyCinfo& other);
    hknpBodyCinfo& operator=(const hknpBodyCinfo& other);
};

// src: PC_PDB_2019 0x1418de1b0
template <>
hkArrayBase<hknpBodyCinfo>&
hkArrayBase<hknpBodyCinfo>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hknpBodyCinfo>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hknpBodyCinfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_1418de1b0

// @f4 0x1418de760
namespace f4m_1418de760 {
class hkBool;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkpConstraintRuntime;
class hkpSolverResults;

class hkpConstraintData : public hkReferencedObject
{
public:
    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& info) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setBreachImpulse(float impulse);
    virtual void setMaximumAngularImpulse(float impulse);
    virtual void setBodyToNotify(int bodyIndex);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual float getInertiaStabilizationFactor() const;
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setInertiaStabilizationFactor(float factor);
    virtual void setSolvingMethod(int method);
    virtual int getSolvingMethod() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& info) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int size) const;
    virtual void removeInstance(hkpConstraintRuntime* runtime, int size) const;
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn& in, const hkpConstraintQueryOut& out);
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* getWrappedConstraintData();
    virtual const hkpConstraintData* getWrappedConstraintData() const;
    virtual hkpWrappedConstraintData* deepClone() const = 0;

private:
    hkUlong m_wrapperState;
    hkpConstraintData* m_wrappedData;
};

class hknpBreakableConstraintData : public hkpWrappedConstraintData
{
public:
    explicit hknpBreakableConstraintData(hkpConstraintData* constraintData);
    void setBreakingThreshold(float threshold);
    virtual hkpWrappedConstraintData* deepClone() const;
    virtual int getType() const;
    virtual void getConstraintInfo(ConstraintInfo& info) const;
    virtual hkBool isValid() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& info) const;

private:
    float m_breakingThreshold;
};

namespace hkpConstraintDataUtils
{
hkpConstraintData* deepClone(const hkpConstraintData* data);
}

float FUN_1418de730(const hknpBreakableConstraintData* data); // Gets the breaking threshold.

// src: PC_PDB_2019 0x1418de760
hkpWrappedConstraintData* hknpBreakableConstraintData::deepClone() const
{
    hkpConstraintData* data = hkpConstraintDataUtils::deepClone(getWrappedConstraintData());
    hknpBreakableConstraintData* clone = new hknpBreakableConstraintData(data);
    data->removeReference();
    clone->setBreakingThreshold(FUN_1418de730(this));
    return clone;
}
}   // namespace f4m_1418de760

// @f4 0x1418deae0
namespace f4m_1418deae0 {
// Adding an object variable to a behavior variable value set: its word value holds the index of the new entry in the
// variant list, and the object is appended (referenced) there. Returns the index of the word value.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

struct hkbVariableValue
{
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    int addObject(hkReferencedObject* obj);

    hkArray<hkbVariableValue, ContainerHeap> m_wordVariableValues;
    hkArray<hkVector4f, ContainerHeap> m_quadVariableValues;
    hkArray<hkRefVariant, ContainerHeap> m_variantVariableValues;
};

// src: PC_PDB_2019 0x1418deae0
int hkbVariableValueSet::addObject(hkReferencedObject* obj)
{
    const int index = m_wordVariableValues.getSize();
    hkbVariableValue value;
    value.m_value = m_variantVariableValues.getSize();
    m_wordVariableValues.pushBack(value);
    m_variantVariableValues.pushBack(obj);
    return index;
}
}   // namespace f4m_1418deae0

// @f4 0x1418dec30
namespace f4m_1418dec30 {
// Assigning a behavior variable value set: the word and quad values are copied; the variant values are not shared,
// so the variant array only takes the source's size and every entry is reset to an empty variant.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

struct hkbVariableValue
{
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    void operator=(const hkbVariableValueSet& valueSet);

    hkArray<hkbVariableValue, ContainerHeap> m_wordVariableValues;
    hkArray<hkVector4f, ContainerHeap> m_quadVariableValues;
    hkArray<hkRefVariant, ContainerHeap> m_variantVariableValues;
};

// src: PC_PDB_2019 0x1418dec30
void hkbVariableValueSet::operator=(const hkbVariableValueSet& valueSet)
{
    m_wordVariableValues = valueSet.m_wordVariableValues;
    m_quadVariableValues = valueSet.m_quadVariableValues;

    hkVariant v;
    v.m_class = 0;
    v.m_object = 0;
    m_variantVariableValues.setSize(valueSet.m_variantVariableValues.getSize(), v);
}
}   // namespace f4m_1418dec30
