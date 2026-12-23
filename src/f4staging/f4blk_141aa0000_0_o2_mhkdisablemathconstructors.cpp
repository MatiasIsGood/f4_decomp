// src/f4staging/f4blk_141aa0000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa05b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aa05b0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkMonitorStreamAnalyzer::navigateMonitors (0x141aa05b0, 367 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?navigateMonitors@hkMonitorStreamAnalyzer@@SAPEAUNode@1@AEBUCursorKeys@1@PEAU21@@Z
// signature:  public: static struct hkMonitorStreamAnalyzer::Node * __cdecl hkMonitorStreamAnalyzer::navigateMonitors(struct hkMonitorStreamAnalyzer::CursorKeys const &,struct hkMonitorStreamAnalyzer::Node *)
// params:     hkMonitorStreamAnalyzer::CursorKeys const & keys, hkMonitorStreamAnalyzer::Node * activeNodeIn
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// lines:      40 statement groups from the dev PDB line table (1.10.155 rva 0x1aa05a0, identical)
//   +0x00..+0x07 hkmonitorstreamanalyzer.cpp:643  3 ins
//   +0x08..+0x0c hkmonitorstreamanalyzer.cpp:646  2 ins
//   +0x0d..+0x0e hkmonitorstreamanalyzer.cpp:648  1 ins
//   +0x0f..+0x10 hkmonitorstreamanalyzer.cpp:751  2 ins
//   +0x11..+0x15 hkmonitorstreamanalyzer.cpp:651  1 ins
//   +0x16..+0x20 hkmonitorstreamanalyzer.cpp:653  3 ins
//   +0x21..+0x25 hkmonitorstreamanalyzer.cpp:655  2 ins
//   +0x26..+0x36 hkmonitorstreamanalyzer.cpp:658  6 ins
//   +0x37..+0x3b hkmonitorstreamanalyzer.cpp:660  2 ins
//   +0x3c..+0x4a hkmonitorstreamanalyzer.cpp:658  5 ins
//   +0x4b..+0x4c hkmonitorstreamanalyzer.cpp:703  1 ins
//   +0x4d..+0x54 hkmonitorstreamanalyzer.cpp:662  2 ins
//   +0x55..+0x68 hkmonitorstreamanalyzer.cpp:670  6 ins
//   +0x69..+0x7b hkmonitorstreamanalyzer.cpp:672  6 ins
//   +0x7c..+0x7e hkmonitorstreamanalyzer.cpp:677  1 ins
//   +0x7f..+0x80 hkmonitorstreamanalyzer.cpp:679  1 ins
//   +0x81..+0x89 hkmonitorstreamanalyzer.cpp:681  2 ins
//   +0x8a..+0x93 hkmonitorstreamanalyzer.cpp:689  2 ins
//   +0x94..+0xa7 hkmonitorstreamanalyzer.cpp:692  5 ins
//   +0xa8..+0xae hkmonitorstreamanalyzer.cpp:694  2 ins
//   +0xaf..+0xbf hkmonitorstreamanalyzer.cpp:696  4 ins
//   +0xc0..+0xd4 hkmonitorstreamanalyzer.cpp:701  7 ins
//   +0xd5..+0xe1 hkmonitorstreamanalyzer.cpp:703  5 ins
//   +0xe2..+0xf0 hkmonitorstreamanalyzer.cpp:701  5 ins
//   +0xf1..+0xf7 hkmonitorstreamanalyzer.cpp:710  2 ins
//   +0xf8..+0xfa hkmonitorstreamanalyzer.cpp:712  1 ins
//   +0xfb..+0xfc hkmonitorstreamanalyzer.cpp:699  1 ins
//   +0xfd..+0x10f hkmonitorstreamanalyzer.cpp:705  4 ins
//   +0x110..+0x115 hkmonitorstreamanalyzer.cpp:721  2 ins
//   +0x116..+0x120 hkmonitorstreamanalyzer.cpp:723  3 ins
//   +0x121..+0x12a hkmonitorstreamanalyzer.cpp:725  2 ins
//   +0x12b..+0x12c hkmonitorstreamanalyzer.cpp:727  1 ins
//   +0x12d..+0x137 hkmonitorstreamanalyzer.cpp:729  3 ins
//   +0x138..+0x141 hkmonitorstreamanalyzer.cpp:732  2 ins
//   +0x142..+0x147 hkmonitorstreamanalyzer.cpp:738  2 ins
//   +0x148..+0x157 hkmonitorstreamanalyzer.cpp:740  5 ins
//   +0x158..+0x161 hkmonitorstreamanalyzer.cpp:742  2 ins
//   +0x162..+0x169 hkmonitorstreamanalyzer.cpp:746  1 ins
//   +0x16a..+0x16c hkmonitorstreamanalyzer.cpp:750  1 ins
//   +0x16d..+0x16e hkmonitorstreamanalyzer.cpp:751  2 ins
//   statement order: 643 646 648 751 651 653 655 658 660 658 703 662 670 672 677 679 681 689 692 694 696 701 703 701 710 712 699 705 721 723 725 727 729 732 738 740 742 746 750 751
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkMonitorStreamAnalyzer.obj  (module hkMonitorStreamAnalyzer.obj, compiler 17.0.61030.0, build_diff identical, tier high)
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
    struct CursorKeys;
    struct Node;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        enum NodeFlags {};   // enumerators are not in the PDB facts
        enum NodeType {};   // enumerators are not in the PDB facts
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
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:296  (size 0x4)
    struct CursorKeys
    {
        hkBool m_upPressed;   // 0x0
        hkBool m_downPressed;   // 0x1
        hkBool m_leftPressed;   // 0x2
        hkBool m_rightPressed;   // 0x3
    };
    static hkMonitorStreamAnalyzer::Node * navigateMonitors(hkMonitorStreamAnalyzer::CursorKeys const & keys, hkMonitorStreamAnalyzer::Node * activeNodeIn);   // the target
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
typedef hkMonitorStreamAnalyzer::CursorKeys hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 4 ? 1 : -1];
typedef char hkl_off3_m_upPressed[offsetof(hkl_t3, m_upPressed) == 0 ? 1 : -1];
typedef char hkl_off3_m_downPressed[offsetof(hkl_t3, m_downPressed) == 1 ? 1 : -1];
typedef char hkl_off3_m_leftPressed[offsetof(hkl_t3, m_leftPressed) == 2 ? 1 : -1];
typedef char hkl_off3_m_rightPressed[offsetof(hkl_t3, m_rightPressed) == 3 ? 1 : -1];

// src: PDB 0x141aa05b0 hkMonitorStreamAnalyzer::navigateMonitors (hkMonitorStreamAnalyzer.cpp line map); declared in 2014 SDK hkMonitorStreamAnalyzer.h (navigateMonitors, CursorKeys)
hkMonitorStreamAnalyzer::Node* FUN_141aa05b0(const hkMonitorStreamAnalyzer::CursorKeys& keys, hkMonitorStreamAnalyzer::Node* activeNodeIn)
{
    hkMonitorStreamAnalyzer::Node* activeNode = activeNodeIn;

    if (activeNode == 0)
    {
        return 0;
    }

    if (keys.m_upPressed)
    {
        hkMonitorStreamAnalyzer::Node* f = activeNode->m_parent->m_children[0];
        if (f != activeNode)
        {
            for (int i = 0; i < activeNode->m_parent->m_children.getSize(); ++i)
            {
                if (activeNode->m_parent->m_children[i] == activeNode)
                {
                    f = activeNode->m_parent->m_children[i - 1];
                    break;
                }
            }
            while (true)
            {
                if ((f->m_children.getSize() > 0) && f->m_userFlags & 1)
                {
                    f = f->m_children[f->m_children.getSize() - 1];
                    continue;
                }
                break;
            }
            activeNode = f;
        }
        else
        {
            if (activeNode->m_parent->m_parent)
            {
                activeNode = activeNode->m_parent;
            }
        }
    }

    if (keys.m_downPressed)
    {
        hkMonitorStreamAnalyzer::Node* f = activeNode;
        if ((f->m_children.getSize() > 0) && f->m_userFlags & 1)
        {
            activeNode = f->m_children[0];
        }
        else
        {
            bool foundChild = false;
            while (!foundChild)
            {
                for (int i = 0; i < f->m_parent->m_children.getSize(); ++i)
                {
                    if ((f->m_parent->m_children[i] == f) && i < (f->m_parent->m_children.getSize() - 1))
                    {
                        activeNode = f->m_parent->m_children[i + 1];
                        foundChild = true;
                        break;
                    }
                }
                if (!foundChild && f->m_parent->m_parent)
                {
                    f = f->m_parent;
                    continue;
                }
                break;
            }
        }
    }

    if (keys.m_leftPressed)
    {
        if (activeNode->m_userFlags & 1)
        {
            activeNode->m_userFlags &= ~1;
        }
        else
        {
            if (activeNode->m_parent->m_parent)
            {
                activeNode = activeNode->m_parent;
                activeNode->m_userFlags &= ~1;
            }
        }
    }

    if (keys.m_rightPressed)
    {
        if (0 == (activeNode->m_userFlags & 1))
        {
            activeNode->m_userFlags |= 1;
        }
        {
            activeNode->m_userFlags |= 1;
        }
    }

    return activeNode;
}
}   // namespace f4m_141aa05b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
