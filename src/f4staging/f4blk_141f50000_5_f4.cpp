// src/f4staging/f4blk_141f50000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x141f553f0
namespace f4m_141f553f0 {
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

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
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

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct hkTweakEntry16 {
    hkStringPtr m_name;
    uint64_t unk08;
};

struct hkTweakEntry32 {
    hkStringPtr m_name;
    uint8_t unk08[0x18];
};

class hkVariableTweakingHelper {
public:
    ~hkVariableTweakingHelper();

    hkObjArray<hkTweakEntry16> m_boolVars;
    hkObjArray<hkTweakEntry16> m_intVars;
    hkObjArray<hkTweakEntry16> m_realVars;
    hkObjArray<hkTweakEntry32> m_vecVars;
    hkReferencedObject* m_tweaker;
    hkPodArray<uint32_t> m_boolActions;
    hkPodArray<uint32_t> m_intActions;
    hkPodArray<uint32_t> m_realActions;
    hkPodArray<uint32_t> m_vecActions;
};

// src: PC_PDB_2019 0x141f553f0
hkVariableTweakingHelper::~hkVariableTweakingHelper() {
    m_tweaker->removeReference();
}
}   // namespace f4m_141f553f0

// @f4 0x141f55bf0
namespace f4m_141f55bf0 {
class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& value);

private:
    const char* m_string;
};

class hkBool
{
    char m_bool;
};

class hkVariableTweakingHelper
{
public:
    struct IntVariableInfo
    {
        hkStringPtr m_name;
        int m_value;
        hkBool m_tweakOn;
    };

    struct RealVariableInfo
    {
        hkStringPtr m_name;
        float m_value;
        hkBool m_tweakOn;
    };

    struct BoolVariableInfo
    {
        hkStringPtr m_name;
        hkBool m_value;
        hkBool m_tweakOn;
    };

    struct Vector4VariableInfo
    {
        hkStringPtr m_name;
        float m_x;
        float m_y;
        float m_z;
        float m_w;
        hkBool m_tweakOn;
    };
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141f55bf0
template <>
void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::BoolVariableInfo>(
    hkVariableTweakingHelper::BoolVariableInfo* elements, int count, const hkVariableTweakingHelper::BoolVariableInfo& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkVariableTweakingHelper::BoolVariableInfo(value);
}
}   // namespace f4m_141f55bf0

// @f4 0x141f55c50
namespace f4m_141f55c50 {
class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& value);

private:
    const char* m_string;
};

class hkBool
{
    char m_bool;
};

class hkVariableTweakingHelper
{
public:
    struct IntVariableInfo
    {
        hkStringPtr m_name;
        int m_value;
        hkBool m_tweakOn;
    };

    struct RealVariableInfo
    {
        hkStringPtr m_name;
        float m_value;
        hkBool m_tweakOn;
    };
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141f55c50
template <>
void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::IntVariableInfo>(
    hkVariableTweakingHelper::IntVariableInfo* elements, int count, const hkVariableTweakingHelper::IntVariableInfo& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkVariableTweakingHelper::IntVariableInfo(value);
}
}   // namespace f4m_141f55c50

// @f4 0x141f55cb0
namespace f4m_141f55cb0 {
class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& value);

private:
    const char* m_string;
};

class hkBool
{
    char m_bool;
};

class hkVariableTweakingHelper
{
public:
    struct IntVariableInfo
    {
        hkStringPtr m_name;
        int m_value;
        hkBool m_tweakOn;
    };

    struct RealVariableInfo
    {
        hkStringPtr m_name;
        float m_value;
        hkBool m_tweakOn;
    };
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141f55cb0
template <>
void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::RealVariableInfo>(
    hkVariableTweakingHelper::RealVariableInfo* elements, int count, const hkVariableTweakingHelper::RealVariableInfo& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkVariableTweakingHelper::RealVariableInfo(value);
}
}   // namespace f4m_141f55cb0

// @f4 0x141f55d10
namespace f4m_141f55d10 {
class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& value);

private:
    const char* m_string;
};

class hkBool
{
    char m_bool;
};

class hkVariableTweakingHelper
{
public:
    struct IntVariableInfo
    {
        hkStringPtr m_name;
        int m_value;
        hkBool m_tweakOn;
    };

    struct RealVariableInfo
    {
        hkStringPtr m_name;
        float m_value;
        hkBool m_tweakOn;
    };

    struct BoolVariableInfo
    {
        hkStringPtr m_name;
        hkBool m_value;
        hkBool m_tweakOn;
    };

    struct Vector4VariableInfo
    {
        hkStringPtr m_name;
        float m_x;
        float m_y;
        float m_z;
        float m_w;
        hkBool m_tweakOn;
    };
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141f55d10
template <>
void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::Vector4VariableInfo>(
    hkVariableTweakingHelper::Vector4VariableInfo* elements, int count, const hkVariableTweakingHelper::Vector4VariableInfo& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkVariableTweakingHelper::Vector4VariableInfo(value);
}
}   // namespace f4m_141f55d10
