// src/f4staging/f4blk_141aa0000_0_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa0b10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aa0b10 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkMonitorStreamAnalyzer::Node::createSelfTimer (0x141aa0b10, 351 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?createSelfTimer@Node@hkMonitorStreamAnalyzer@@QEAAXAEBUhkMonitorStreamFrameInfo@@PEAU12@@Z
// signature:  public: void __cdecl hkMonitorStreamAnalyzer::Node::createSelfTimer(struct hkMonitorStreamFrameInfo const &,struct hkMonitorStreamAnalyzer::Node *)
// params:     hkMonitorStreamFrameInfo const & frameInfo, hkMonitorStreamAnalyzer::Node * rootNode
// locals:     selfNode  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141654840 hkString::strCmp
// callee:     0x141aa3580 createNewNode  (by address: FUN_141aa3580)
// callee:     0x141aa78a0 hkArrayBase<hkMonitorStreamAnalyzer::Node * __ptr64>::_insertAt
//   note:     hkArrayBase<hkMonitorStreamAnalyzer::Node * __ptr64>::_insertAt is a member of the shared hkArrayBase<hkMonitorStreamAnalyzer::Node * __ptr64>: public: void __cdecl hkArrayBase<struct hkMonitorStreamAnalyzer::Node *>::_insertAt(class hkMemoryAllocator &,int,struct hkMonitorStreamAnalyzer::Node * const &)
// lines:      21 statement groups from the dev PDB line table (1.10.155 rva 0x1aa0b00, relocations only)
//   +0x00..+0x0a hkmonitorstreamanalyzer.cpp:539  5 ins
//   +0x0b..+0x14 hkmonitorstreamanalyzer.cpp:540  3 ins
//   +0x15..+0x1d hkmonitorstreamanalyzer.cpp:542  2 ins
//   +0x1e..+0x32 hkmonitorstreamanalyzer.cpp:546  6 ins
//   +0x33..+0x34 hkmonitorstreamanalyzer.cpp:547  1 ins
//   +0x35..+0x57 hkmonitorstreamanalyzer.cpp:548  9 ins  calls ?strCmp@hkString@@YAHPEBD0@Z
//   +0x58..+0x5b hkmonitorstreamanalyzer.cpp:550  1 ins
//   +0x5c..+0x63 hkmonitorstreamanalyzer.cpp:551  2 ins
//   +0x64..+0xa1 hkmonitorstreamanalyzer.cpp:553  18 ins
//   +0xa2..+0xce hkmonitorstreamanalyzer.cpp:555  11 ins
//   +0xcf..+0xde hkmonitorstreamanalyzer.cpp:553  5 ins
//   +0xdf..+0xef hkmonitorstreamanalyzer.cpp:555  5 ins
//   +0xf0..+0xfd hkmonitorstreamanalyzer.cpp:557  3 ins
//   +0xfe..+0x102 hkmonitorstreamanalyzer.cpp:558  2 ins
//   +0x103..+0x11b hkmonitorstreamanalyzer.cpp:560  6 ins  calls FUN_141aa3580
//   +0x11c..+0x12e hkmonitorstreamanalyzer.cpp:562  4 ins
//   +0x12f..+0x13a hkmonitorstreamanalyzer.cpp:561  3 ins
//   +0x13b..+0x13f hkmonitorstreamanalyzer.cpp:562  1 ins  calls ?_insertAt@?$hkArrayBase@PEAUNode@hkMonitorStreamAnalyzer@@@
//   +0x140..+0x143 hkmonitorstreamanalyzer.cpp:564  1 ins
//   +0x144..+0x155 hkmonitorstreamanalyzer.cpp:565  3 ins
//   +0x156..+0x15e hkmonitorstreamanalyzer.cpp:567  5 ins
//   statement order: 539 540 542 546 547 548 550 551 553 555 553 555 557 558 560 562 561 562 564 565 567
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkMonitorStreamAnalyzer.obj  (module hkMonitorStreamAnalyzer.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Base/hkBase.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373
// types:      3 defined here, 0 forward-declared, 3 enums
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
    struct Node;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        enum NodeFlags {};   // enumerators are not in the PDB facts
        enum NodeType {};   // enumerators are not in the PDB facts
        void createSelfTimer(hkMonitorStreamFrameInfo const & frameInfo, hkMonitorStreamAnalyzer::Node * rootNode);   // the target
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
hkMonitorStreamAnalyzer::Node* FUN_141aa3580(hkMonitorStreamAnalyzer::Node* root, hkMonitorStreamAnalyzer::Node* parent, const char* name, hkMonitorStreamAnalyzer::Node::NodeType type, bool wantNodeReuse);   // createNewNode

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkMonitorStreamAnalyzer::Node hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 152 ? 1 : -1];
typedef char hkl_off0_m_value[offsetof(hkl_t0, m_value) == 0 ? 1 : -1];
typedef char hkl_off0_m_count[offsetof(hkl_t0, m_count) == 48 ? 1 : -1];
typedef char hkl_off0_m_children[offsetof(hkl_t0, m_children) == 96 ? 1 : -1];
typedef char hkl_off0_m_absoluteStartTime[offsetof(hkl_t0, m_absoluteStartTime) == 112 ? 1 : -1];
typedef char hkl_off0_m_parent[offsetof(hkl_t0, m_parent) == 120 ? 1 : -1];
typedef char hkl_off0_m_name[offsetof(hkl_t0, m_name) == 128 ? 1 : -1];
typedef char hkl_off0_m_userFlags[offsetof(hkl_t0, m_userFlags) == 136 ? 1 : -1];
typedef char hkl_off0_m_totalCallCountForChildren[offsetof(hkl_t0, m_totalCallCountForChildren) == 140 ? 1 : -1];
typedef char hkl_off0_m_type[offsetof(hkl_t0, m_type) == 144 ? 1 : -1];
typedef char hkl_off0_m_flags[offsetof(hkl_t0, m_flags) == 146 ? 1 : -1];
typedef hkMonitorStreamAnalyzer hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 48 ? 1 : -1];
typedef char hkl_off1_m_frameInfos[offsetof(hkl_t1, m_frameInfos) == 0 ? 1 : -1];
typedef char hkl_off1_m_data[offsetof(hkl_t1, m_data) == 16 ? 1 : -1];
typedef char hkl_off1_m_numThreads[offsetof(hkl_t1, m_numThreads) == 32 ? 1 : -1];
typedef char hkl_off1_m_numSpus[offsetof(hkl_t1, m_numSpus) == 36 ? 1 : -1];
typedef char hkl_off1_m_nodeIdForFrameOverview[offsetof(hkl_t1, m_nodeIdForFrameOverview) == 40 ? 1 : -1];
typedef hkMonitorStreamFrameInfo hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 40 ? 1 : -1];
typedef char hkl_off2_m_heading[offsetof(hkl_t2, m_heading) == 0 ? 1 : -1];
typedef char hkl_off2_m_indexOfTimer0[offsetof(hkl_t2, m_indexOfTimer0) == 8 ? 1 : -1];
typedef char hkl_off2_m_indexOfTimer1[offsetof(hkl_t2, m_indexOfTimer1) == 12 ? 1 : -1];
typedef char hkl_off2_m_absoluteTimeCounter[offsetof(hkl_t2, m_absoluteTimeCounter) == 16 ? 1 : -1];
typedef char hkl_off2_m_timerFactor0[offsetof(hkl_t2, m_timerFactor0) == 20 ? 1 : -1];
typedef char hkl_off2_m_timerFactor1[offsetof(hkl_t2, m_timerFactor1) == 24 ? 1 : -1];
typedef char hkl_off2_m_threadId[offsetof(hkl_t2, m_threadId) == 28 ? 1 : -1];
typedef char hkl_off2_m_frameStreamStart[offsetof(hkl_t2, m_frameStreamStart) == 32 ? 1 : -1];
typedef char hkl_off2_m_frameStreamEnd[offsetof(hkl_t2, m_frameStreamEnd) == 36 ? 1 : -1];

void hkMonitorStreamAnalyzer::Node::createSelfTimer(const hkMonitorStreamFrameInfo& frameInfo, hkMonitorStreamAnalyzer::Node* rootNode)
{
	const int index = frameInfo.m_indexOfTimer0;
	if (index >= 0 && index < 12)
	{
		hkReal childrenSum = 0.0f;
		Node* selfNode = 0;
		int i = 0;
		if (m_children.getSize() && hkString::strCmp(m_children[0]->m_name, "self") == 0)
		{
			selfNode = m_children[0];
			i = 1;
		}
		for (; i < m_children.getSize(); i++)
		{
			childrenSum += m_children[i]->m_value[index];
		}
		hkReal selfTime = m_value[index] - childrenSum;
		if (!selfNode)
		{
			selfNode = FUN_141aa3580(rootNode, 0, "self", (Node::NodeType)0, false);
			selfNode->m_parent = this;
			m_children.insertAt(0, selfNode);
		}
		selfNode->m_count[index]++;
		selfNode->m_value[index] = selfTime;
	}
}
}   // namespace f4m_141aa0b10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
