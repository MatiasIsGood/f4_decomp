// src/f4staging/f4blk_1419b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1419b6d50
namespace f4m_1419b6d50 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};
class hkStringPtr {
public:
    hkStringPtr(const hkStringPtr& strRef);
    const char* m_stringAndFlag;
};
class hkClass;
class hkbVariableBindingSet {
public:
    struct Binding {
        hkStringPtr m_memberPath;          // 00
        const hkClass* m_memberClass;      // 08
        int m_offsetInObjectPlusOne;       // 10
        int m_offsetInArrayPlusOne;        // 14
        int m_rootVariableIndex;           // 18
        int m_variableIndex;               // 1c
        signed char m_bitIndex;            // 20
        signed char m_bindingType;         // 21
        unsigned char m_memberType;        // 22
        signed char m_variableType;        // 23
        signed char m_flags;               // 24
        __forceinline Binding(const Binding& o)
            : m_memberPath(o.m_memberPath), m_memberClass(o.m_memberClass), m_offsetInObjectPlusOne(o.m_offsetInObjectPlusOne),
              m_offsetInArrayPlusOne(o.m_offsetInArrayPlusOne), m_rootVariableIndex(o.m_rootVariableIndex), m_variableIndex(o.m_variableIndex),
              m_bitIndex(o.m_bitIndex), m_bindingType(o.m_bindingType), m_memberType(o.m_memberType), m_variableType(o.m_variableType), m_flags(o.m_flags) {}
    };
};
template <typename T, typename Allocator>
class hkArray {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void pushBack(const T& e);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419b6d50
template <>
void hkArray<hkbVariableBindingSet::Binding, hkContainerHeapAllocator>::pushBack(const hkbVariableBindingSet::Binding& e) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hkbVariableBindingSet::Binding));
    new (m_data + m_size) hkbVariableBindingSet::Binding(e);
    m_size++;
}
}   // namespace f4m_1419b6d50
