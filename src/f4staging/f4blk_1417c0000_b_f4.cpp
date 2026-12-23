// src/f4staging/f4blk_1417c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417cbf90
namespace f4m_1417cbf90 {
struct hkStringMapOperations {};
template<class Ops,class Allocator> class hkCachedHashMap {
public:
    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
    hkCachedHashMap(Ops operations);
};
template<class V,class Allocator=hkContainerHeapAllocator> class hkStringMap:public hkCachedHashMap<hkStringMapOperations,Allocator> {
public:
    hkStringMap():hkCachedHashMap<hkStringMapOperations,Allocator>(hkStringMapOperations()) {}
};
template<class K,class V,class Map=hkPointerMap<K,int> > class hkSerializeMultiMap {
public:
    struct Value { V m_value; int m_next; };
    hkArray<Value> m_valueChain;
    Map m_indexMap;
    int m_freeChainStart;
    hkSerializeMultiMap():m_freeChainStart(-1) {}
};
class hkDataClassDict;
class hkDataObjectDict;
class InternedStringRefCounted;
class hkDataArrayImpl;
class hkDataWorldDict {
public:
    class ObjectTracker {
    public:
        hkMemoryAllocator* m_allocator;
        hkStringMap<hkDataClassDict*> m_classes;
        hkSerializeMultiMap<hkDataClassDict*,hkDataClassDict*> m_derivedFromParent;
        hkDataObjectDict* m_topLevelObject;
        hkSerializeMultiMap<hkDataClassDict*,hkDataObjectDict*> m_objectsFromClass;
        hkStringMap<char*> m_interns;
        hkStringMap<InternedStringRefCounted*> m_internedClassNames;
        hkPointerMap<hkDataClassDict*,hkPointerMap<hkDataArrayImpl*,int>*> m_arraysFromClass;
        ObjectTracker(hkMemoryAllocator* allocator);
    };
};
// src: PC_PDB_2019 0x1417cbf90
hkDataWorldDict::ObjectTracker::ObjectTracker(hkMemoryAllocator* allocator)
    :m_allocator(allocator),m_topLevelObject(0) {}
}   // namespace f4m_1417cbf90
