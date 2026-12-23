// src/f4staging/f4blk_141aa0000_1_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa12f0
#pragma push_macro("HAVOK_SDK_VERSION_STRING")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aa12f0 {
// src: Havok 2013.2 SDK Source/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp:1307-1528 (hkMonitorStreamAnalyzer::writeStatisticsDetails); layouts from PDB facts (Mathisto, PC_PDB_2019 dev build), PC_PDB_2019 0x141aa12f0

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMonitorStreamAnalyzer;
struct hkMonitorStreamFrameInfo;
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:55  (size 0x28)
struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};
    hkStringPtr m_heading;   // 0x0
    int m_indexOfTimer0;   // 0x8
    int m_indexOfTimer1;   // 0xc
    hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter, unsigned int> m_absoluteTimeCounter;   // 0x10
    float m_timerFactor0;   // 0x14
    float m_timerFactor1;   // 0x18
    int m_threadId;   // 0x1c
    int m_frameStreamStart;   // 0x20
    int m_frameStreamEnd;   // 0x24
};
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175  (size 0x30)
class hkMonitorStreamAnalyzer
{
public:
    struct Node;
    struct CombinedThreadSummaryOptions;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        // src: Havok 2014 SDK Common/Base/Memory/Allocator/hkMemoryAllocator.h:18-20 (HK_DECLARE_PLACEMENT_ALLOCATOR, HK_FORCE_INLINE)
        __forceinline void* operator new(hk_size_t n, void* p) { return p; }
        __forceinline void operator delete(void*, void*) { }
        // src: Havok 2014 SDK Common/Base/Memory/Router/hkMemoryRouter.h:195 (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR: heap() router blockAlloc/blockFree, HK_FORCE_INLINE)
        __forceinline void* operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }
        __forceinline void operator delete(void* p, hk_size_t nbytes) { if (p) hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes); }
        enum NodeFlags {};
        enum NodeType { NODE_TYPE_TIMER, NODE_TYPE_DIRECTORY, NODE_TYPE_SINGLE };   // src: Havok 2014 SDK hkMonitorStreamAnalyzer.h:376-380
        Node(hkMonitorStreamAnalyzer::Node* parent, const char* name, hkMonitorStreamAnalyzer::Node::NodeType type);   // callee 0x141aa0940
        ~Node();   // callee 0x141aa0c80
        float m_value[12];   // 0x0
        unsigned int m_count[12];   // 0x30
        hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator> m_children;   // 0x60
        double m_absoluteStartTime;   // 0x70
        hkMonitorStreamAnalyzer::Node* m_parent;   // 0x78
        const char* m_name;   // 0x80
        unsigned int m_userFlags;   // 0x88
        unsigned int m_totalCallCountForChildren;   // 0x8c
        hkEnum<hkMonitorStreamAnalyzer::Node::NodeType, unsigned short> m_type;   // 0x90
        hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags, unsigned short> m_flags;   // 0x92
    };
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:313  (size 0x28)
    struct CombinedThreadSummaryOptions
    {
        // src: Havok 2014 SDK Common/Base/Memory/Allocator/hkMemoryAllocator.h:18-20 (HK_DECLARE_PLACEMENT_ALLOCATOR, HK_FORCE_INLINE)
        __forceinline void* operator new(hk_size_t n, void* p) { return p; }
        __forceinline void operator delete(void*, void*) { }
        CombinedThreadSummaryOptions()
            : m_indentationToFirstTimerValue(0)
            , m_timerColumnWidth(16)
            , m_tabSpacingForTimerNames(4)
            , m_tabSpacingForTimerValues(2)
            , m_displayPartialTree(false)
            , m_activeNode(0)
            , m_rightArrowChar('>')
            , m_downArrowChar('_')
            , m_useTabsNotSpacesForColumns(false)
            , m_showUnaccountedForTimes(false)
        {
        }
        int m_indentationToFirstTimerValue;   // 0x0
        int m_timerColumnWidth;   // 0x4
        int m_tabSpacingForTimerNames;   // 0x8
        int m_tabSpacingForTimerValues;   // 0xc
        hkBool m_displayPartialTree;   // 0x10
        hkMonitorStreamAnalyzer::Node* m_activeNode;   // 0x18
        char m_rightArrowChar;   // 0x20
        char m_downArrowChar;   // 0x21
        hkBool m_useTabsNotSpacesForColumns;   // 0x22
        hkBool m_showUnaccountedForTimes;   // 0x23
    };
    enum ReportType
    {
        REPORT_TOTAL = 0x01,
        REPORT_PERFRAME_TIME = 0x02,
        REPORT_PERFRAME_SUMMARY = 0x04,
        REPORT_PERFRAME_PERTYPE = 0x08,
        REPORT_PERFRAME_DETAIL = 0x10
    };   // src: Havok 2014 SDK hkMonitorStreamAnalyzer.h:215-221
    static void writeStatisticsDetails(hkOstream& outstream, hkArrayBase<hkMonitorStreamAnalyzer::Node*>& nodes, int numThreads, int numSpus, int reportLevel, const char* nodeIdForFrameOverview, hkBool showMultithreadedSummary);   // the target
    static void mergeTreesForCombinedThreadSummary(hkMonitorStreamAnalyzer::Node* combineInto, hkMonitorStreamAnalyzer::Node* combineFrom, int combineFromIndex, int spawnDepth, float addToValues);   // callee 0x141aa0580
    static void showCombinedThreadSummaryForSingleFrame(hkMonitorStreamAnalyzer::Node* node, int numThreads, int numSpus, hkOstream& os, hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions& options);   // callee 0x141aa0730
    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;   // 0x0
    hkArray<char, hkContainerDebugAllocator> m_data;   // 0x10
    int m_numThreads;   // 0x20
    int m_numSpus;   // 0x24
    const char* m_nodeIdForFrameOverview;   // 0x28
};

// src: Havok 2013.2 SDK hkMonitorStreamAnalyzer.cpp:1115-1118, the file-local helpers this function calls. The shared
// map names hkWriteRec and hkMakeSumRecursive against the nested Node (const); the two find-by-name helpers are not in
// the shared map, so they are reached by address (FUN_<addr>). Declared without static so the names bind to the map.
void hkWriteRec(hkOstream& outstream, const hkMonitorStreamAnalyzer::Node* node, int RecDepth, float factor);   // callee 0x141aa3a10
void hkMakeSumRecursive(hkMonitorStreamAnalyzer::Node* sum, const hkMonitorStreamAnalyzer::Node* tree);   // callee 0x141aa3c40
extern "C" hkMonitorStreamAnalyzer::Node* FUN_141aa3dd0(hkMonitorStreamAnalyzer::Node* parent, const char* childName, hkBool searchAnyChild);   // hkFindChildByName (not in the shared map)
extern "C" hkMonitorStreamAnalyzer::Node* FUN_141aa3e70(hkMonitorStreamAnalyzer::Node* parent, const char* childName, const hkMonitorStreamAnalyzer::Node* oldChild);   // hkFindNextChildByName (not in the shared map)
extern "C" void FUN_141aa4570(hkOstream* outstream, const hkMonitorStreamAnalyzer::Node* node, float factor);   // printByType (the shared map names it against a hkMonitorNode spelling)

// src: Havok 2014.1.0 SDK Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
            hkArray<T>::clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

#define HAVOK_SDK_VERSION_STRING "hk_2014.1.0-r1"   // src: Havok 2014 SDK Common/Base/Config/hkConfigVersion.h:65

// src: faithful port of hkMonitorStreamAnalyzer::writeStatisticsDetails (hkMonitorStreamAnalyzer.cpp:1307-1528)
void hkMonitorStreamAnalyzer::writeStatisticsDetails(hkOstream& outstream, hkArrayBase<Node*>& nodes, int numThreads, int numSpus, int reportLevel, const char* nodeIdForFrameOverview, hkBool showMultithreadedSummary)
{
    outstream.printf("Havok version: %s\n", HAVOK_SDK_VERSION_STRING);

    if (1 || nodes.getSize() == 1)
    {
        const hkArrayBase<Node*>& childNodes = nodes[0]->m_children;

        hkReal avgValue = 0.0f;

        {
            Node sum(0, "Sum", hkMonitorStreamAnalyzer::Node::NODE_TYPE_DIRECTORY);
            float f = 1.0f / childNodes.getSize();
            for (int i = 0; i < childNodes.getSize(); i++)
            {
                hkMakeSumRecursive(&sum, childNodes[i]);
            }
            for (Node* node = FUN_141aa3dd0(&sum, nodeIdForFrameOverview, true); node; node = FUN_141aa3e70(&sum, nodeIdForFrameOverview, node))
            {
                avgValue += node->m_value[0] * f;
            }
            if (avgValue <= 0.0f) { avgValue = 1000.0f; }

            if (reportLevel & REPORT_TOTAL)
            {
                outstream.printf("\n\n");
                outstream.printf("*********************************\n");
                outstream.printf("********** Total Times    *******\n");
                outstream.printf("*********************************\n");
                outstream.printf("Timers are added together\n");
                hkWriteRec(outstream, &sum, 0, f);
            }
        }

        if (reportLevel & REPORT_PERFRAME_TIME)
        {
            outstream.printf("\n\n");
            outstream.printf("*********************************\n");
            outstream.printf("********** Per Frame Time *******\n");
            outstream.printf("*********************************\n");
            outstream.printf("Ascii Art all frames overview\n");

            const int GRAPH_SIZE = 40;
            char buffer[GRAPH_SIZE + 10];
            hkString::memSet(buffer, ' ', GRAPH_SIZE);
            buffer[GRAPH_SIZE] = 0;

            for (int i = 0; i < childNodes.getSize(); i++)
            {
                Node* frameRoot = childNodes[i];
                if (frameRoot->m_children.getSize() == 0)
                {
                    continue;
                }

                hkReal val = 0.0f;
                const char* nodeName = "Unknown";
                {
                    for (Node* node = FUN_141aa3dd0(frameRoot, nodeIdForFrameOverview, true); node; node = FUN_141aa3e70(frameRoot, nodeIdForFrameOverview, node))
                    {
                        nodeName = node->m_name;
                        val += node->m_value[0];
                    }
                }

                {
                    hkReal relVal = 0.5f * GRAPH_SIZE * val / avgValue;
                    int index = int(relVal);
                    if (index < 0) index = 0;
                    if (index >= GRAPH_SIZE) index = GRAPH_SIZE - 1;
                    char* p = buffer;
                    int j = 0;
                    for (; j + 4 < index; j += 4) { *(p++) = '\t'; }
                    int j2 = j;
                    for (; j2 < index; j2 += 1) { *(p++) = ' '; }
                    *(p++) = '#';
                    j2++;
                    j += 4;
                    for (; j2 < j; j2 += 1) { *(p++) = ' '; }
                    for (; j < GRAPH_SIZE; j += 4) { *(p++) = '\t'; }
                    *(p) = 0;
                    outstream.printf(buffer);
                }
                outstream.printf("%i %-12s %f\n", i, nodeName, val);
            }
        }
    }

    if (reportLevel & REPORT_PERFRAME_SUMMARY)
    {
        if (nodes.getSize() == 1 || !showMultithreadedSummary)
        {
            for (int i = 0; i < nodes[0]->m_children.getSize(); i++)
            {
                for (int j = 0; j < nodes.getSize(); ++j)
                {
                    Node* node = nodes[j];
                    if (i < node->m_children.getSize())
                    {
                        Node sum(0, "Sum", hkMonitorStreamAnalyzer::Node::NODE_TYPE_DIRECTORY);
                        hkMakeSumRecursive(&sum, node->m_children[i]);
                        outstream.printf("\n");
                        outstream.printf("****************************************\n");
                        outstream.printf("****** Summary Frame:%i Thread:%i ******\n", i, j);
                        outstream.printf("****************************************\n");
                        outstream.printf("%s\n", node->m_children[i]->m_name);
                        hkWriteRec(outstream, &sum, 0, 1.0f);

                        if (reportLevel & REPORT_PERFRAME_PERTYPE)
                        {
                            FUN_141aa4570(&outstream, &sum, 0.01f);
                        }
                    }
                }
            }
        }
        else
        {
            for (int i = 0; i < nodes[0]->m_children.getSize(); i++)
            {
                outstream.printf("\n");
                outstream.printf("****************************************\n");
                outstream.printf("****** Summary Frame:%i ******\n", i);
                outstream.printf("****************************************\n");

                hkLocalArray<Node*> singleFrameNodes(nodes.getSize());
                singleFrameNodes.setSize(nodes.getSize());

                {
                    for (int j = 0; j < nodes.getSize(); ++j)
                    {
                        singleFrameNodes[j] = new Node(0, "", hkMonitorStreamAnalyzer::Node::NODE_TYPE_DIRECTORY);

                        if (nodes[j]->m_children.getSize() > i)
                            hkMakeSumRecursive(singleFrameNodes[j], nodes[j]->m_children[i]);
                    }
                }

                CombinedThreadSummaryOptions options;
                options.m_tabSpacingForTimerNames = 4;
                options.m_tabSpacingForTimerValues = 2;
                options.m_timerColumnWidth = 16;
                options.m_displayPartialTree = false;
                options.m_useTabsNotSpacesForColumns = false;
                {
                    for (int j = 1; j < singleFrameNodes.getSize(); ++j)
                    {
                        mergeTreesForCombinedThreadSummary(singleFrameNodes[0], singleFrameNodes[j], j, 0, 0);
                    }
                }

                showCombinedThreadSummaryForSingleFrame(singleFrameNodes[0], numThreads, numSpus, outstream, options);
                if (reportLevel & REPORT_PERFRAME_PERTYPE)
                {
                    FUN_141aa4570(&outstream, singleFrameNodes[0], 0.01f);
                }
                for (int j = 0; j < nodes.getSize(); ++j)
                {
                    delete singleFrameNodes[j];
                }
            }
        }
    }

    if (reportLevel & REPORT_PERFRAME_DETAIL)
    {
        for (int i = 0; i < nodes[0]->m_children.getSize(); i++)
        {
            for (int j = 0; j < nodes.getSize(); ++j)
            {
                Node* node = nodes[j];
                if (i < node->m_children.getSize())
                {
                    outstream.printf("\n\n");
                    outstream.printf("***************************************\n");
                    if (j < numThreads)
                    {
                        outstream.printf("***** Details Frame-%i Thread:%i ******\n", i, j);
                    }
                    else
                    {
                        outstream.printf("***** Details Frame-%i Spu:%i ******\n", i, j - numThreads);
                    }

                    outstream.printf("***************************************\n");
                    outstream.printf("%s\n", node->m_children[i]->m_name);
                    hkWriteRec(outstream, node->m_children[i], 0, 1.0f);
                }
            }
        }
    }
}
}   // namespace f4m_141aa12f0
#pragma pop_macro("HAVOK_SDK_VERSION_STRING")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
