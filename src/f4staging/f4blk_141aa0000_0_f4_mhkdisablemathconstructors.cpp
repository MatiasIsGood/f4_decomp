// src/f4staging/f4blk_141aa0000_0_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa0ea0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aa0ea0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkMonitorStreamAnalyzer::showCombinedThreadSummaryRec (0x141aa0ea0, 751 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?showCombinedThreadSummaryRec@hkMonitorStreamAnalyzer@@SAXAEAVhkOstream@@PEAUNode@1@HHHAEBUCombinedThreadSummaryOptions@1@@Z
// signature:  public: static void __cdecl hkMonitorStreamAnalyzer::showCombinedThreadSummaryRec(class hkOstream &,struct hkMonitorStreamAnalyzer::Node *,int,int,int,struct hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions const &)
// params:     hkOstream & os, hkMonitorStreamAnalyzer::Node * node, int recursionDepth, int numThreads, int numSpus, hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions const & options
// locals:     textLine, lineOs  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x14174cd20 hkOstream::hkOstream
// callee:     0x14174d000 hkOstream::operator<<
// callee:     0x14174d710 hkOstream::printf
// callee:     0x14174d030 hkOstream::operator<<
// callee:     0x14174ceb0 hkOstream::~hkOstream
//   note:     hkOstream::hkOstream is a member of the shared hkOstream: public: __cdecl hkOstream::hkOstream(class hkArray<char,struct hkContainerHeapAllocator> &)
//   note:     hkOstream::operator<< (??6hkOstream@@QEAAAEAV0@D@Z): compiler-generated or unparsed; call it by that name
//   note:     hkOstream::printf is a member of the shared hkOstream: public: void __cdecl hkOstream::printf(char const *,...)
//   note:     hkOstream::operator<< (??6hkOstream@@QEAAAEAV0@PEBD@Z): compiler-generated or unparsed; call it by that name
//   note:     hkOstream::~hkOstream is a member of the shared hkOstream: public: virtual __cdecl hkOstream::~hkOstream(void)
// vcalls:     through vtable slots +0x20 (slot 4)
// lines:      46 statement groups from the dev PDB line table (1.10.155 rva 0x1aa0e90, relocations only)
//   +0x00..+0x19 hkmonitorstreamanalyzer.cpp:773  9 ins
//   +0x1a..+0x1b hkmonitorstreamanalyzer.cpp:774  1 ins
//   +0x1c..+0x1e hkmonitorstreamanalyzer.cpp:773  1 ins
//   +0x1f..+0x22 hkmonitorstreamanalyzer.cpp:775  1 ins
//   +0x23..+0x26 hkmonitorstreamanalyzer.cpp:774  1 ins
//   +0x27..+0x2d hkmonitorstreamanalyzer.cpp:775  2 ins
//   +0x2e..+0x39 hkmonitorstreamanalyzer.cpp:774  2 ins
//   +0x3a..+0x3e hkmonitorstreamanalyzer.cpp:775  1 ins  calls ??0hkOstream@@QEAA@AEAV?$hkArray@DUhkContainerHeapAllocator@
//   +0x3f..+0x4d hkmonitorstreamanalyzer.cpp:777  2 ins
//   +0x4e..+0x61 hkmonitorstreamanalyzer.cpp:779  4 ins
//   +0x62..+0x67 hkmonitorstreamanalyzer.cpp:784  2 ins
//   +0x68..+0x7f hkmonitorstreamanalyzer.cpp:786  7 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0x80..+0x88 hkmonitorstreamanalyzer.cpp:789  3 ins
//   +0x89..+0x8c hkmonitorstreamanalyzer.cpp:790  2 ins
//   +0x8d..+0x8f hkmonitorstreamanalyzer.cpp:789  2 ins
//   +0x90..+0xa0 hkmonitorstreamanalyzer.cpp:790  4 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0xa1..+0xa6 hkmonitorstreamanalyzer.cpp:794  2 ins
//   +0xa7..+0xac hkmonitorstreamanalyzer.cpp:796  2 ins
//   +0xad..+0xbf hkmonitorstreamanalyzer.cpp:798  5 ins
//   +0xc0..+0xc1 hkmonitorstreamanalyzer.cpp:800  1 ins
//   +0xc2..+0xcd hkmonitorstreamanalyzer.cpp:802  3 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0xce..+0xd0 hkmonitorstreamanalyzer.cpp:809  1 ins
//   +0xd1..+0xff hkmonitorstreamanalyzer.cpp:884  13 ins
//   +0x100..+0x109 hkmonitorstreamanalyzer.cpp:811  3 ins
//   +0x10a..+0x10e hkmonitorstreamanalyzer.cpp:884  2 ins
//   +0x10f..+0x113 hkmonitorstreamanalyzer.cpp:809  2 ins
//   +0x114..+0x118 hkmonitorstreamanalyzer.cpp:811  1 ins
//   +0x119..+0x125 hkmonitorstreamanalyzer.cpp:884  4 ins
//   +0x126..+0x12f hkmonitorstreamanalyzer.cpp:815  2 ins
//   +0x130..+0x144 hkmonitorstreamanalyzer.cpp:819  6 ins
//   +0x145..+0x15c hkmonitorstreamanalyzer.cpp:856  4 ins  calls ?printf@hkOstream@@QEAAXPEBDZZ
//   +0x15d..+0x170 hkmonitorstreamanalyzer.cpp:861  5 ins
//   +0x171..+0x176 hkmonitorstreamanalyzer.cpp:864  2 ins
//   +0x177..+0x182 hkmonitorstreamanalyzer.cpp:866  3 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0x183..+0x184 hkmonitorstreamanalyzer.cpp:868  1 ins
//   +0x185..+0x1a1 hkmonitorstreamanalyzer.cpp:870  9 ins
//   +0x1a2..+0x1a5 hkmonitorstreamanalyzer.cpp:871  2 ins
//   +0x1a6..+0x1af hkmonitorstreamanalyzer.cpp:870  2 ins
//   +0x1b0..+0x1cb hkmonitorstreamanalyzer.cpp:871  7 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0x1cc..+0x205 hkmonitorstreamanalyzer.cpp:874  12 ins  calls ?printf@hkOstream@@QEAAXPEBDZZ
//   +0x206..+0x217 hkmonitorstreamanalyzer.cpp:878  3 ins  calls ??6hkOstream@@QEAAAEAV0@PEBD@Z
//   +0x218..+0x235 hkmonitorstreamanalyzer.cpp:879  5 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0x236..+0x244 hkmonitorstreamanalyzer.cpp:882  4 ins
//   +0x245..+0x25f hkmonitorstreamanalyzer.cpp:884  8 ins
//   +0x260..+0x2a5 hkmonitorstreamanalyzer.cpp:886  14 ins
//   +0x2a6..+0x2ee hkmonitorstreamanalyzer.cpp:889  17 ins  calls ??1hkOstream@@UEAA@XZ, qword ptr [rax + 0x20]
//   statement order: 773 774 773 775 774 775 774 775 777 779 784 786 789 790 789 790 794 796 798 800 802 809 884 811 884 809 811 884 815 819 856 861 864 866 868 870 871 870 871 874 878 879 882 884 886 889
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkMonitorStreamAnalyzer.obj  (module hkMonitorStreamAnalyzer.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Base/hkBase.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175
// types:      4 defined here, 0 forward-declared, 3 enums
// enums:      hkMonitorStreamAnalyzer::Node::NodeFlags, hkMonitorStreamAnalyzer::Node::NodeType, hkMonitorStreamFrameInfo::AbsoluteTimeCounter (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMonitorStreamAnalyzer;
struct hkMonitorStreamFrameInfo;
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175  (size 0x30)
class hkMonitorStreamAnalyzer
{
public:
    struct CombinedThreadSummaryOptions;
    struct Node;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        enum NodeFlags {};   // enumerators are not in the PDB facts
        enum NodeType { NODE_TYPE_TIMER, NODE_TYPE_DIRECTORY, NODE_TYPE_SINGLE };   // src: Havok 2014 SDK hkMonitorStreamAnalyzer.h:375-380
        float valuesSum() const { float s = 0; for (int i = 0; i < 12; ++i) s += m_value[i]; return s; }   // src: Havok 2014 SDK hkMonitorStreamAnalyzer.h:412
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
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:314  (size 0x28)
    struct CombinedThreadSummaryOptions
    {
        int m_indentationToFirstTimerValue;   // 0x0
        int m_timerColumnWidth;   // 0x4
        int m_tabSpacingForTimerNames;   // 0x8
        int m_tabSpacingForTimerValues;   // 0xc
        bool m_displayPartialTree;   // 0x10
        hkMonitorStreamAnalyzer::Node* m_activeNode;   // 0x18
        char m_rightArrowChar;   // 0x20
        char m_downArrowChar;   // 0x21
        bool m_useTabsNotSpacesForColumns;   // 0x22
        bool m_showUnaccountedForTimes;   // 0x23
    };
    static void showCombinedThreadSummaryRec(hkOstream & os, hkMonitorStreamAnalyzer::Node * node, int recursionDepth, int numThreads, int numSpus, hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions const & options);   // the target
    hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> m_frameInfos;   // 0x0
    hkArray<char,hkContainerDebugAllocator> m_data;   // 0x10
    int m_numThreads;   // 0x20
    int m_numSpus;   // 0x24
    const char* m_nodeIdForFrameOverview;   // 0x28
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

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkMonitorStreamAnalyzer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 48 ? 1 : -1];
typedef char hkl_off0_m_frameInfos[offsetof(hkl_t0, m_frameInfos) == 0 ? 1 : -1];
typedef char hkl_off0_m_data[offsetof(hkl_t0, m_data) == 16 ? 1 : -1];
typedef char hkl_off0_m_numThreads[offsetof(hkl_t0, m_numThreads) == 32 ? 1 : -1];
typedef char hkl_off0_m_numSpus[offsetof(hkl_t0, m_numSpus) == 36 ? 1 : -1];
typedef char hkl_off0_m_nodeIdForFrameOverview[offsetof(hkl_t0, m_nodeIdForFrameOverview) == 40 ? 1 : -1];
typedef hkMonitorStreamFrameInfo hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 40 ? 1 : -1];
typedef char hkl_off1_m_heading[offsetof(hkl_t1, m_heading) == 0 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer0[offsetof(hkl_t1, m_indexOfTimer0) == 8 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer1[offsetof(hkl_t1, m_indexOfTimer1) == 12 ? 1 : -1];
typedef char hkl_off1_m_absoluteTimeCounter[offsetof(hkl_t1, m_absoluteTimeCounter) == 16 ? 1 : -1];
typedef char hkl_off1_m_timerFactor0[offsetof(hkl_t1, m_timerFactor0) == 20 ? 1 : -1];
typedef char hkl_off1_m_timerFactor1[offsetof(hkl_t1, m_timerFactor1) == 24 ? 1 : -1];
typedef char hkl_off1_m_threadId[offsetof(hkl_t1, m_threadId) == 28 ? 1 : -1];
typedef char hkl_off1_m_frameStreamStart[offsetof(hkl_t1, m_frameStreamStart) == 32 ? 1 : -1];
typedef char hkl_off1_m_frameStreamEnd[offsetof(hkl_t1, m_frameStreamEnd) == 36 ? 1 : -1];
typedef hkMonitorStreamAnalyzer::Node hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 152 ? 1 : -1];
typedef char hkl_off2_m_value[offsetof(hkl_t2, m_value) == 0 ? 1 : -1];
typedef char hkl_off2_m_count[offsetof(hkl_t2, m_count) == 48 ? 1 : -1];
typedef char hkl_off2_m_children[offsetof(hkl_t2, m_children) == 96 ? 1 : -1];
typedef char hkl_off2_m_absoluteStartTime[offsetof(hkl_t2, m_absoluteStartTime) == 112 ? 1 : -1];
typedef char hkl_off2_m_parent[offsetof(hkl_t2, m_parent) == 120 ? 1 : -1];
typedef char hkl_off2_m_name[offsetof(hkl_t2, m_name) == 128 ? 1 : -1];
typedef char hkl_off2_m_userFlags[offsetof(hkl_t2, m_userFlags) == 136 ? 1 : -1];
typedef char hkl_off2_m_totalCallCountForChildren[offsetof(hkl_t2, m_totalCallCountForChildren) == 140 ? 1 : -1];
typedef char hkl_off2_m_type[offsetof(hkl_t2, m_type) == 144 ? 1 : -1];
typedef char hkl_off2_m_flags[offsetof(hkl_t2, m_flags) == 146 ? 1 : -1];
typedef hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 40 ? 1 : -1];
typedef char hkl_off3_m_indentationToFirstTimerValue[offsetof(hkl_t3, m_indentationToFirstTimerValue) == 0 ? 1 : -1];
typedef char hkl_off3_m_timerColumnWidth[offsetof(hkl_t3, m_timerColumnWidth) == 4 ? 1 : -1];
typedef char hkl_off3_m_tabSpacingForTimerNames[offsetof(hkl_t3, m_tabSpacingForTimerNames) == 8 ? 1 : -1];
typedef char hkl_off3_m_tabSpacingForTimerValues[offsetof(hkl_t3, m_tabSpacingForTimerValues) == 12 ? 1 : -1];
typedef char hkl_off3_m_displayPartialTree[offsetof(hkl_t3, m_displayPartialTree) == 16 ? 1 : -1];
typedef char hkl_off3_m_activeNode[offsetof(hkl_t3, m_activeNode) == 24 ? 1 : -1];
typedef char hkl_off3_m_rightArrowChar[offsetof(hkl_t3, m_rightArrowChar) == 32 ? 1 : -1];
typedef char hkl_off3_m_downArrowChar[offsetof(hkl_t3, m_downArrowChar) == 33 ? 1 : -1];
typedef char hkl_off3_m_useTabsNotSpacesForColumns[offsetof(hkl_t3, m_useTabsNotSpacesForColumns) == 34 ? 1 : -1];
typedef char hkl_off3_m_showUnaccountedForTimes[offsetof(hkl_t3, m_showUnaccountedForTimes) == 35 ? 1 : -1];

// src: PDB 0x141aa0ea0 hkMonitorStreamAnalyzer::showCombinedThreadSummaryRec (hkMonitorStreamAnalyzer.cpp line map); 2014 SDK hkMonitorStreamAnalyzer.h:314-346 (CombinedThreadSummaryOptions)
void FUN_141aa0ea0(hkOstream& os, hkMonitorStreamAnalyzer::Node* node, int recursionDepth, int numThreads, int numSpus, const hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions& options)
{
    hkArray<char, hkContainerHeapAllocator> textLine;
    hkOstream lineOs(textLine);

    int numFields = numThreads + numSpus;

    if (recursionDepth != 0)
    {
        {
            if (options.m_displayPartialTree)
            {
                lineOs << char((options.m_activeNode == node) ? options.m_rightArrowChar : ' ');
            }

            int extraSpacing = options.m_tabSpacingForTimerNames * (recursionDepth - 1);
            for (int i = 0; i < extraSpacing; ++i) lineOs << ' ';
        }

        if (options.m_displayPartialTree)
        {
            if (node->m_children.getSize() > 0)
            {
                lineOs << ((node->m_userFlags & 1) ? options.m_downArrowChar : options.m_rightArrowChar);
            }
            else
            {
                lineOs << ' ';
            }
        }

        int count = 0;
        {
            for (int i = 0; i < numFields; ++i)
            {
                count += node->m_count[i];
            }
        }

        if (options.m_showUnaccountedForTimes && node->m_type == hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER)
        {
            float nodeSum = node->valuesSum();
            float childrenSum = 0;
            for (int i = 0; i < node->m_children.getSize(); ++i)
            {
                if (node->m_children[i]->m_type == hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER)
                {
                    childrenSum += node->m_children[i]->valuesSum();
                }
            }
            int unaccountedFor = 0;
            if (count && childrenSum > 0.0f)
            {
                float leftOver = nodeSum - childrenSum;
                unaccountedFor = (int)((leftOver / nodeSum) * 100.0f + 0.5f);
            }

            if (0 && (unaccountedFor >= 1))
            {
                lineOs.printf("%s (%i,~%d%%) ", node->m_name, count, unaccountedFor);
            }
            else
            {
                lineOs.printf("%s (%i) ", node->m_name, count);
            }
        }
        else
        {
            lineOs.printf("%s (%i) ", node->m_name, count);
        }

        for (int i = 0; i < numFields; ++i)
        {
            if (options.m_useTabsNotSpacesForColumns)
            {
                lineOs << '\t';
            }
            else
            {
                int extraSpacing = options.m_indentationToFirstTimerValue + options.m_timerColumnWidth * i + options.m_tabSpacingForTimerValues * (recursionDepth - 1) - textLine.getSize();
                for (int j = 0; j < extraSpacing; ++j) lineOs << ' ';
            }

            lineOs.printf("%-6.3f (%i)", node->m_value[i], node->m_count[i]);
        }

        os << textLine.begin();
        os << '\n';
    }

    if (!options.m_displayPartialTree || (node->m_userFlags & 1))
    {
        for (int i = 0; i < node->m_children.getSize(); ++i)
        {
            FUN_141aa0ea0(os, node->m_children[i], recursionDepth + 1, numThreads, numSpus, options);
        }
    }
}

}   // namespace f4m_141aa0ea0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
