// src/f4staging/f4blk_1418b0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b5e20
namespace f4m_1418b5e20 {
struct hkStringMapOperations {};

template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    ~hkCachedHashMap();

private:
    struct Element;
    Element* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

template <class Value, class Allocator = hkContainerHeapAllocator>
class hkStringMap {
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorLinkingUtils {
public:
    struct BundleBindingInfo {
        int m_startIndex;
        hkStringMap<int> m_clipNameToIndex;
    };
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

private:
    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1418b5e20
template <>
hkLocalArray<hkbBehaviorLinkingUtils::BundleBindingInfo>::~hkLocalArray()
{
    if (m_localMemory == this->begin()) {
        this->clear();
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_1418b5e20

// @f4 0x1418b5f80
namespace f4m_1418b5f80 {
class hkbBehaviorGraphStringData : public hkReferencedObject {
public:
    hkArray<hkStringPtr> m_eventNames;
    hkArray<hkStringPtr> m_attributeNames;
    hkArray<hkStringPtr> m_variableNames;
    hkArray<hkStringPtr> m_characterPropertyNames;
};

template <class T> struct Owner {
    ~Owner() {}
    T member;
};
// src: PC_PDB_2019 0x1418b5f80
template struct Owner<hkbBehaviorGraphStringData>;
}   // namespace f4m_1418b5f80
