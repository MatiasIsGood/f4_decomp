// src/f4staging/f4blk_141aa0000_3_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa3f20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aa3f20 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141aa3f20, hkBuildSizePerName in hkMonitorStreamAnalyzer.cpp); layout via Geiger-1 hklayout. Layout copy additions: Node() {} default ctor, Node placement new/delete, PrintByTypeInfo operator new (router debug() allocator, as the SDK class-allocator macro; __forceinline is the macro's own).
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkBuildSizePerName (0x141aa3f20, 1330 bytes). Inline this text into the source; keep the shared include.
//
// source:     Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1> class hkCachedHashMap;
class hkMonitorStreamAnalyzer;
struct hkMonitorStreamAnalyzerPrintByTypeInfo;
struct hkMonitorStreamFrameInfo;
struct hkStringMapOperations;
// Havok/common/base/container/stringmap/hkstringmap.h:14  (size 0x1)
struct hkStringMapOperations
{
};
// Havok/common/base/container/stringmap/hkcachedhashmap.h:14  (size 0x18)
template<> class hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
{
public:
    struct Elem;
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;   // callee 0x1417c8e30
    void insert(unsigned __int64 key, unsigned __int64 val);   // callee 0x1417c8ee0
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    hkStringMapOperations m_ops;   // 0x10
};
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175  (size 0x30)
class hkMonitorStreamAnalyzer
{
public:
    struct Node;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        // src: Havok 2014 SDK Common/Base/Memory/Allocator/hkMemoryAllocator.h:18-20 (HK_DECLARE_PLACEMENT_ALLOCATOR, HK_FORCE_INLINE)
        __forceinline void* operator new(hk_size_t n, void* p) { return p; }
        __forceinline void operator delete(void*, void*) { }
        enum NodeFlags {};   // enumerators are not in the PDB facts
        enum NodeType {};   // enumerators are not in the PDB facts
        Node() {}
        Node(hkMonitorStreamAnalyzer::Node * parent, char const * name, hkMonitorStreamAnalyzer::Node::NodeType type);   // callee 0x141aa0940
        float m_value[12];   // 0x0
        unsigned int m_count[12];   // 0x30
        hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator> m_children;   // 0x60
        double m_absoluteStartTime;   // 0x70
        hkMonitorStreamAnalyzer::Node* m_parent;   // 0x78
        const char* m_name;   // 0x80
        unsigned int m_userFlags;   // 0x88
        unsigned int m_totalCallCountForChildren;   // 0x8c
        hkEnum<hkMonitorStreamAnalyzer::Node::NodeType,unsigned short> m_type;   // 0x90
        hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags,unsigned short> m_flags;   // 0x92
    };
    hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> m_frameInfos;   // 0x0
    hkArray<char,hkContainerDebugAllocator> m_data;   // 0x10
    int m_numThreads;   // 0x20
    int m_numSpus;   // 0x24
    const char* m_nodeIdForFrameOverview;   // 0x28
};
// Havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.cpp:1287  (size 0xb8)
struct hkMonitorStreamAnalyzerPrintByTypeInfo
{
    // src: Havok 2014 SDK Common/Base/Memory/Router/hkMemoryRouter.h:195 (class allocator operator new, HK_FORCE_INLINE; debug() router as in the listing)
    __forceinline void* operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().debug().blockAlloc(sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo)); return obj; }
    hkMonitorStreamAnalyzerPrintByTypeInfo() throw();   // callee 0x141aa62f0
    hkMonitorStreamAnalyzer::Node m_this;   // 0x0
    hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator> m_parents;   // 0x98
    hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator> m_children;   // 0xa8
};
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:55  (size 0x28)
struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};   // enumerators are not in the PDB facts
    hkStringPtr m_heading;   // 0x0
    int m_indexOfTimer0;   // 0x8
    int m_indexOfTimer1;   // 0xc
    hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter,unsigned int> m_absoluteTimeCounter;   // 0x10
    float m_timerFactor0;   // 0x14
    float m_timerFactor1;   // 0x18
    int m_threadId;   // 0x1c
    int m_frameStreamStart;   // 0x20
    int m_frameStreamEnd;   // 0x24
};
namespace hkString {
    int strCmp(char const * a, char const * b);   // callee 0x141654840
}

// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141aa3f20)
void FUN_141aa3f20(const hkMonitorStreamAnalyzer::Node* node, hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>* mapOutP)
{
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>& mapOut = *mapOutP;
    const char* name = node->m_name;
    hkMonitorStreamAnalyzerPrintByTypeInfo* info = (hkMonitorStreamAnalyzerPrintByTypeInfo*)mapOut.getWithDefault((unsigned __int64)name, 0);
    if (!info) {
        info = new hkMonitorStreamAnalyzerPrintByTypeInfo();
        info->m_this.m_name = name;
        mapOut.insert((unsigned __int64)name, (unsigned __int64)info);
    }
    hkMonitorStreamAnalyzer::Node& self = info->m_this;
    for (int i = 0; i < 12; i++) {
        self.m_value[i] += node->m_value[i];
        self.m_count[i] += node->m_count[i];
    }
    for (int c = 0; c < node->m_children.getSize(); c++) {
        const hkMonitorStreamAnalyzer::Node* child = node->m_children[c];
        FUN_141aa3f20(child, &mapOut);
        const char* childName = child->m_name;
        hkMonitorStreamAnalyzer::Node* n = 0;
        int j = info->m_children.getSize() - 1;
        for (; j >= 0; j--) {
            n = &info->m_children[j];
            if (hkString::strCmp(childName, n->m_name) == 0)
                break;
        }
        if (j < 0)
            n = new (info->m_children.expandBy(1)) hkMonitorStreamAnalyzer::Node(0, childName, (hkMonitorStreamAnalyzer::Node::NodeType)0);
        for (int i = 0; i < 12; i++) {
            n->m_value[i] += child->m_value[i];
            n->m_count[i] += child->m_count[i];
        }
    }
    if (node->m_parent) {
        const char* parentName = node->m_parent->m_name;
        hkMonitorStreamAnalyzer::Node* n = 0;
        int j = info->m_parents.getSize() - 1;
        for (; j >= 0; j--) {
            n = &info->m_parents[j];
            if (hkString::strCmp(parentName, n->m_name) == 0)
                break;
        }
        if (j < 0)
            n = new (info->m_parents.expandBy(1)) hkMonitorStreamAnalyzer::Node(0, parentName, (hkMonitorStreamAnalyzer::Node::NodeType)0);
        const hkMonitorStreamAnalyzer::Node* parent = node->m_parent;
        for (int i = 0; i < 12; i++) {
            n->m_value[i] += parent->m_value[i];
            n->m_count[i] += parent->m_count[i];
        }
    }
}
}   // namespace f4m_141aa3f20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
