// src/f4staging/f4blk_141aa0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa2690
namespace f4m_141aa2690 {
// src: PC_PDB_2019 0x141aa2690
// static hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::reverseLookupNodeAtTgaSample(int x, int y, ...)
// (Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp): finds the timer node drawn at a
// pixel of the timer graph image.

struct hkMonitorStreamFrameInfo;
struct hkMonitorStreamColorTable;
struct hkContainerDebugAllocator;

// src: PC_PDB_2019 (hkMonitorStreamAnalyzer, 0x30 bytes)
class hkMonitorStreamAnalyzer
{
public:
    // src: PC_PDB_2019 (hkMonitorStreamAnalyzer::Node, 0x98 bytes)
    struct Node
    {
        float m_value[12];                                          // 00
        unsigned int m_count[12];                                   // 30
        hkArray<Node*, hkContainerHeapAllocator> m_children;        // 60
        double m_absoluteStartTime;                                 // 70
        Node* m_parent;                                             // 78
        const char* m_name;                                         // 80
        unsigned int m_userFlags;                                   // 88
        unsigned int m_totalCallCountForChildren;                   // 8c
        unsigned short m_type;                                      // 90
        unsigned short m_flags;                                     // 92
    };

    // src: PC_PDB_2019 (hkMonitorStreamAnalyzer::ThreadDrawInput, 0x30 bytes)
    struct ThreadDrawInput
    {
        int m_frameStart;                               // 00
        int m_numFrames;                                // 04
        int m_heightPerThread;                          // 08
        int m_gapBetweenThreads;                        // 0c
        int m_gapBetweenFrames;                         // 10
        int m_outputPixelWidth;                         // 14
        float m_limitFrameTime;                         // 18
        float m_limitStartTime;                         // 1c
        hkBool m_warnAboutMissingTimers;                // 20
        hkMonitorStreamColorTable* m_colorTable;        // 28
    };

    static void getTimerLimits(const hkArrayBase<Node*>& nodeList, const ThreadDrawInput& input,
                               hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>,
                                       hkContainerHeapAllocator>& frameInfos,
                               float& maxFrameTime, hkArray<float, hkContainerHeapAllocator>& frameTimes);

    static Node* reverseLookupNodeAtTgaSample(int x, int y, const hkArrayBase<Node*>& nodeList,
                                              const ThreadDrawInput& input,
                                              hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>,
                                                      hkContainerHeapAllocator>& frameInfos);

    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;
    hkArray<char, hkContainerDebugAllocator> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// getNodeSampledAtTick (file-local in hkMonitorStreamAnalyzer.cpp)
hkMonitorStreamAnalyzer::Node* FUN_141aa4d60(hkMonitorStreamFrameInfo* frameInfos, int frameIndex, int pixelX,
                                             hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator>& nodes,
                                             int pixelWidth, float maxFrameTime, float frameTime);

hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::reverseLookupNodeAtTgaSample(
    int x, int y, const hkArrayBase<Node*>& nodeList, const ThreadDrawInput& input,
    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>& frameInfos)
{
    int numThreads = nodeList.getSize();
    int numFrames = input.m_numFrames;
    if (numThreads < 1)
        return 0;

    int frameGap = numFrames > 1 ? 32 : 0;
    if (x < frameGap || x >= input.m_outputPixelWidth)
        return 0;
    int pixelWidth = input.m_outputPixelWidth - frameGap;

    int threadHeight = input.m_heightPerThread + input.m_gapBetweenThreads;
    int frameHeight = threadHeight * numThreads + input.m_gapBetweenFrames;
    int totalHeight = frameHeight * numFrames;
    if (y < 0 || y >= totalHeight)
        return 0;

    int flippedY = totalHeight - y - 1;
    int frameIndex = flippedY / frameHeight;
    int threadIndex = (flippedY % frameHeight) / threadHeight;

    float maxFrameTime = -1.0f;
    hkArray<float, hkContainerHeapAllocator> frameTimes;
    getTimerLimits(nodeList, input, frameInfos, maxFrameTime, frameTimes);

    return FUN_141aa4d60(frameInfos[threadIndex].begin(), frameIndex, x - frameGap, nodeList[threadIndex]->m_children, pixelWidth,
                         maxFrameTime, frameTimes[frameIndex]);
}
}   // namespace f4m_141aa2690

// @f4 0x141aa2f10
#pragma push_macro("HK_MAX_ELF_ID")
namespace f4m_141aa2f10 {
// hkMonitorStream.h
#define HK_MAX_ELF_ID		255

class hkMonitorStream
{
	public:
		typedef hkUint32 TimerValue;

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue	m_time0;
			TimerValue	m_time1;
		};

		struct MultiTimerCommand
		{
			hkMonitorStream::TimerCommand	m_timerCommand;
			hkUint32						m_callCount;
		};

		struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_nameOfFirstSplit;
		};
};

// hkMonitorStreamAnalyzer.h
struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_heading;
	hkInt32 m_indexOfTimer0;
	hkInt32 m_indexOfTimer1;
	hkUint32 m_absoluteTimeCounter;
	hkReal m_timerFactor0;
	hkReal m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
	public:
		enum { NUM_VALUES = 12 };	// HK_MAX_NUM_THREADS

		struct Node
		{
			enum NodeType
			{
				NODE_TYPE_TIMER,
				NODE_TYPE_DIRECTORY,
				NODE_TYPE_SINGLE,
			};

			Node(Node* parent, const char* name, NodeType type );
			Node() {}
			Node& operator=(const Node& rhs);

			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end);
			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer);

			~Node();

			hkReal						m_value[NUM_VALUES];
			hkUint32					m_count[NUM_VALUES];
			hkArray<struct Node*>		m_children;
			double						m_absoluteStartTime;
			Node*						m_parent;
			const char*					m_name;
			hkUint32					m_userFlags;
			hkUint32					m_totalCallCountForChildren;
			hkEnum<NodeType,hkUint16>	m_type;
			hkUint16					m_flags;
		};

		static void __cdecl gatherRawStreamTimerValues( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& info,
														const char** timerNames, int numTimers, hkReal* valuesOut );
};

// hkString::memCmp (the shared map spells it as a class static; the SDK declares it in namespace hkString)
int __cdecl FUN_141655100(const void* buf1, const void* buf2, int n);

// One requested timer: its node, the length of its name, the command that opened it and how deep inside it we are.
struct RawTimerInfo
{
	hkMonitorStreamAnalyzer::Node m_node;
	int m_nameLength;
	const hkMonitorStream::Command* m_start;
	int m_depth;
};

// Q14: the loop bounds (numTimers or timers.getSize()) and where a reference to the element is taken follow the game's code.
// src: PC_PDB_2019 0x141aa2f10
void __cdecl hkMonitorStreamAnalyzer::gatherRawStreamTimerValues( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& info,
																  const char** timerNames, int numTimers, hkReal* valuesOut )
{
	if ( numTimers <= 0 )
	{
		return;
	}

	hkArray<RawTimerInfo, hkContainerTempAllocator> timers( numTimers );
	for ( int i = 0; i < numTimers; i++ )
	{
		RawTimerInfo& t = timers[i];
		const char* name = timerNames[i];
		t.m_node = Node( 0, name, Node::NODE_TYPE_TIMER );
		t.m_nameLength = hkString::strLen( name ) + 1;
		t.m_start = 0;
		t.m_depth = 0;
	}

	const char* current = frameStart;
	while ( current < frameEnd )
	{
		const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>( current );
		const char* string = command->m_commandAndMonitor;
		if ( hkUlong(string) <= HK_MAX_ELF_ID )
		{
			current += sizeof(hkUint32);
			continue;
		}

		switch ( string[0] )
		{
			case 'T':
			case 'R':
			{
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( timers[i].m_start )
					{
						timers[i].m_depth++;
					}
					else if ( FUN_141655100( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'E':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth == 0 )
						{
							timers[i].m_node.setTimers( info, *static_cast<const hkMonitorStream::TimerCommand*>( timers[i].m_start ), *static_cast<const hkMonitorStream::TimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
						else
						{
							timers[i].m_depth--;
						}
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'Y':
			{
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( timers[i].m_start )
					{
						timers[i].m_depth++;
					}
					else if ( FUN_141655100( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'W':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth == 0 )
						{
							timers[i].m_node.setTimers( info, *reinterpret_cast<const hkMonitorStream::MultiTimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
						else
						{
							timers[i].m_depth--;
						}
					}
				}
				current += sizeof(hkMonitorStream::MultiTimerCommand);
				break;
			}
			case 'L':
			{
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( timers[i].m_start )
					{
						timers[i].m_depth += 2;
					}
					else if ( FUN_141655100( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 1;
					}
					else if ( FUN_141655100( static_cast<const hkMonitorStream::TimerBeginListCommand*>( command )->m_nameOfFirstSplit + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
			case 'S':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth == 0 )
						{
							timers[i].m_node.setTimers( info, *static_cast<const hkMonitorStream::TimerCommand*>( timers[i].m_start ), *static_cast<const hkMonitorStream::TimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
					}
					else if ( FUN_141655100( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'l':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth <= 1 )
						{
							timers[i].m_node.setTimers( info, *static_cast<const hkMonitorStream::TimerCommand*>( timers[i].m_start ), *static_cast<const hkMonitorStream::TimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
						timers[i].m_depth -= 2;
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'M':
			{
				const hkMonitorStream::AddValueCommand* addValue = static_cast<const hkMonitorStream::AddValueCommand*>( command );
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( FUN_141655100( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_node.m_type = Node::NODE_TYPE_SINGLE;
						timers[i].m_node.m_value[info.m_indexOfTimer0] = addValue->m_value;
						timers[i].m_node.m_count[info.m_indexOfTimer0]++;
					}
				}
				current += sizeof(hkMonitorStream::AddValueCommand);
				break;
			}
			case 'N':
			case 'P':
			case 'p':
			{
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'O':
			case 'm':
			{
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
		}
	}

	for ( int i = 0; i < numTimers; i++ )
	{
		valuesOut[i] = timers[i].m_node.m_value[0];
	}
}
}   // namespace f4m_141aa2f10
#pragma pop_macro("HK_MAX_ELF_ID")
