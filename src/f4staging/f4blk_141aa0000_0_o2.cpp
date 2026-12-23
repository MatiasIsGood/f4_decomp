// src/f4staging/f4blk_141aa0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141aa0580
namespace f4m_141aa0580 {
class hkMonitorStreamAnalyzer {
public:
    struct Node;
    static void mergeTreesForCombinedThreadSummary(Node* mainTree, Node* subTree,
                                                   int destTimerId, int sourceTimerId,
                                                   float smoothingFactor);
};

struct hkMonitorStreamAnalyzer::Node {
    float m_value[12];
    unsigned int m_count[12];
    struct {
        Node** data;
        int size;
        int capacityAndFlags;
    } m_children;
};

// reduceMainTree (0x141aa3720)
static void FUN_141aa3720(hkMonitorStreamAnalyzer::Node* node, int timerId, float smoothingFactor) {
    node->m_count[timerId] = 0;
    node->m_value[timerId] *= smoothingFactor;
    for (int i = 0; i < node->m_children.size; ++i) {
        FUN_141aa3720(node->m_children.data[i], timerId, smoothingFactor);
    }
}

void FUN_141aa37a0(hkMonitorStreamAnalyzer::Node* mainTree, hkMonitorStreamAnalyzer::Node* subTree,
                   int destTimerId, int sourceTimerId, float smoothingFactor);

// src: PC_PDB_2019 0x141aa0580
void hkMonitorStreamAnalyzer::mergeTreesForCombinedThreadSummary(
    Node* mainTree, Node* subTree, int destTimerId, int sourceTimerId, float smoothingFactor) {
    FUN_141aa3720(mainTree, destTimerId, smoothingFactor);
    FUN_141aa37a0(mainTree, subTree, destTimerId, sourceTimerId, smoothingFactor);
}
}   // namespace f4m_141aa0580

// @f4 0x141aa09f0
namespace f4m_141aa09f0 {
class hkStringPtr { public: const char* m_stringAndFlag; };
struct hkMonitorStreamFrameInfo {
    enum AbsoluteTimeCounter { ABSOLUTE_TIME_TIMER_0 = 0, ABSOLUTE_TIME_TIMER_1 = 1, ABSOLUTE_TIME_NOT_TIMED = 0xffffffff };
    hkStringPtr m_heading;            // 00
    int m_indexOfTimer0;              // 08
    int m_indexOfTimer1;              // 0c
    unsigned m_absoluteTimeCounter;   // 10
    float m_timerFactor0;             // 14
    float m_timerFactor1;             // 18
};
class hkMonitorStream {
public:
    struct TimerCommand { const char* m_commandAndMonitor; unsigned m_time0; unsigned m_time1; };
};
class hkMonitorStreamAnalyzer {
public:
    struct Node {
        enum { NUM_VALUES = 12 };
        void setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end);
        float m_value[NUM_VALUES];     // 00
        int m_count[NUM_VALUES];       // 30
        uint64_t m_unk60, m_unk68;
        double m_absoluteStartTime;    // 70
    };
};

// src: PC_PDB_2019 0x141aa09f0
void hkMonitorStreamAnalyzer::Node::setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end) {
    int index0 = frameInfo.m_indexOfTimer0;
    if (index0 >= 0 && index0 < NUM_VALUES) {
        unsigned ticks = end.m_time0 - start.m_time0;
        m_value[index0] += float(ticks) * frameInfo.m_timerFactor0;
        m_count[index0]++;
    }
    int index1 = frameInfo.m_indexOfTimer1;
    if (index1 >= 0 && index1 < NUM_VALUES) {
        unsigned ticks = end.m_time1 - start.m_time1;
        m_value[index1] += float(ticks) * frameInfo.m_timerFactor1;
        m_count[index1]++;
    }
    if (frameInfo.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0)
        m_absoluteStartTime = frameInfo.m_timerFactor0 * double(start.m_time0);
    else if (frameInfo.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_1)
        m_absoluteStartTime = frameInfo.m_timerFactor1 * double(start.m_time1);
}
}   // namespace f4m_141aa09f0

// @f4 0x141aa0aa0
namespace f4m_141aa0aa0 {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};

    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    hkEnum<AbsoluteTimeCounter, hkUint32> m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkMonitorStream
{
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    struct MultiTimerCommand
    {
        TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
}

class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node
    {
        enum NodeType {};
        enum NodeFlags {};

        void setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer);

        float m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// Adds the command's two timer readings (scaled to the frame's units) and its call count to this node's slots.
// src: PC_PDB_2019 0x141aa0aa0
void hkMonitorStreamAnalyzer::Node::setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer)
{
    const int id0 = frameInfo.m_indexOfTimer0;
    if (id0 >= 0 && id0 < NUM_VALUES)
    {
        m_value[id0] += float(multiTimer.m_timerCommand.m_time0) * frameInfo.m_timerFactor0;
        m_count[id0] += multiTimer.m_callCount;
    }
    const int id1 = frameInfo.m_indexOfTimer1;
    if (id1 >= 0 && id1 < NUM_VALUES)
    {
        m_value[id1] += float(multiTimer.m_timerCommand.m_time1) * frameInfo.m_timerFactor1;
        m_count[id1] += multiTimer.m_callCount;
    }
}
}   // namespace f4m_141aa0aa0

// @f4 0x141aa0d40
namespace f4m_141aa0d40 {
namespace hkString
{
	// src: PC_PDB_2019 0x1416549e0
	int strLen(const char* str);
}

template <class T>
class hkArray
{
public:
	int getSize() const
	{
		return size;
	}

	T& operator[](int i)
	{
		return data[i];
	}

	T* data;
	int size;
	int capacityAndFlags;
};

class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
		uint64_t unk00;
		uint64_t unk08;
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
		hkArray<Node*> children; // 60
		uint64_t unk70;
		uint64_t unk78;
		const char* name;      // 80
		uint32_t userFlags;    // 88
	};

	static int findMaxTimerNameIndent(Node* node, int recursionDepth, int spacing, bool displayPartialTree);
};

// src: PC_PDB_2019 0x141aa0d40
int hkMonitorStreamAnalyzer::findMaxTimerNameIndent(Node* node, int recursionDepth, int spacing, bool displayPartialTree)
{
	int ret = hkString::strLen(node->name) + recursionDepth * spacing + 8;
	if (!displayPartialTree || (node->userFlags & 1))
	{
		for (int i = 0; i < node->children.getSize(); i++)
		{
			int indent = findMaxTimerNameIndent(node->children[i], recursionDepth + 1, spacing, displayPartialTree);
			if (indent > ret)
			{
				ret = indent;
			}
		}
	}
	return ret;
}
}   // namespace f4m_141aa0d40

// @f4 0x141aa0df0
namespace f4m_141aa0df0 {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};

    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    hkEnum<AbsoluteTimeCounter, hkUint32> m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkMonitorStream
{
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    struct MultiTimerCommand
    {
        TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
}

class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node;
    static void traverseCompleteTreeToFindTotalCallCounts(Node* node, hkUint32 numFields);

    struct Node
    {
        enum NodeType {};
        enum NodeFlags {};


        float m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// Sums the call counts of the leaves below each node into m_totalCallCountForChildren.
// src: PC_PDB_2019 0x141aa0df0
void hkMonitorStreamAnalyzer::traverseCompleteTreeToFindTotalCallCounts(Node* node, hkUint32 numFields)
{
    node->m_totalCallCountForChildren = 0;
    if (node->m_children.getSize() == 0)
    {
        for (hkUint32 i = 0; i < numFields; i++)
            node->m_totalCallCountForChildren += node->m_count[i];
    }
    else
    {
        for (int i = 0; i < node->m_children.getSize(); i++)
        {
            traverseCompleteTreeToFindTotalCallCounts(node->m_children[i], numFields);
            node->m_totalCallCountForChildren += node->m_children[i]->m_totalCallCountForChildren;
        }
    }
}
}   // namespace f4m_141aa0df0
