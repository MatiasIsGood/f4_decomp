// src/f4staging/f4blk_141f40000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f4c490
namespace f4m_141f4c490 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
};
class __declspec(novtable) hkbCustomTestGeneratorComplexTypes : public hkbGenerator {
public:
    virtual ~hkbCustomTestGeneratorComplexTypes();
    hkStringPtr m_complexTypeHkStringPtr;                        // b8
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    hkRefPtr<hkReferencedObject> m_complexHkReferencedObject;   // 100
};

// src: PC_PDB_2019 0x141f4c490
hkbCustomTestGeneratorComplexTypes::~hkbCustomTestGeneratorComplexTypes() {
}
}   // namespace f4m_141f4c490

// @f4 0x141f4c510
namespace f4m_141f4c510 {
class hkbCustomTestGeneratorNestedTypesBase {
public:
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    char pad[0x2c0 - 8];
};

class __declspec(novtable) Derived_141f4c510 : public hkbCustomTestGeneratorNestedTypesBase {
public:
    hkbCustomTestGeneratorNestedTypesBase m_member;
    hkArray<hkbCustomTestGeneratorNestedTypesBase> m_arr;

    ~Derived_141f4c510();
};

Derived_141f4c510::~Derived_141f4c510() {}
}   // namespace f4m_141f4c510

// @f4 0x141f4c5e0
namespace f4m_141f4c5e0 {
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

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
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

struct hkbCustomTestGeneratorComplexTypes {
    virtual ~hkbCustomTestGeneratorComplexTypes();
    uint8_t unk08[0x178];
};

struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {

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

// src: PC_PDB_2019 0x141f4c5e0
template <class T>
void instantiateDestructor(T* p) { p->T::~T(); }
template void instantiateDestructor<hkbCustomTestGeneratorNestedTypesBase>(hkbCustomTestGeneratorNestedTypesBase*);
}   // namespace f4m_141f4c5e0
