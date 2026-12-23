// src/f4staging/f4blk_141aa0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141aa87d0
namespace f4m_141aa87d0 {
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

// The child of currentNode whose time range [start, start + duration] contains sampleTime (binary search, then a scan).
// src: PC_PDB_2019 0x141aa87d0
hkMonitorStreamAnalyzer::Node* findChildNode(hkMonitorStreamAnalyzer::Node* currentNode, double sampleTime, int absoluteTimeIndex)
{
    int lo = 0;
    int hi = currentNode->m_children.getSize();
    while (hi - lo > 2)
    {
        const int mid = (hi + lo) >> 1;
        const hkMonitorStreamAnalyzer::Node* child = currentNode->m_children[mid];
        if (child->m_type.m_storage == 2)
            break;
        if (sampleTime < child->m_absoluteStartTime)
            hi = mid;
        else
            lo = mid;
    }

    for (int i = lo; i < hi; i++)
    {
        hkMonitorStreamAnalyzer::Node* child = currentNode->m_children[i];
        if (child->m_type.m_storage == 2)
            continue;
        if (sampleTime <= child->m_absoluteStartTime + child->m_value[absoluteTimeIndex])
            return (sampleTime >= child->m_absoluteStartTime) ? child : 0;
    }
    return 0;
}
}   // namespace f4m_141aa87d0
