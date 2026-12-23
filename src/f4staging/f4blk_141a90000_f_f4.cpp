// src/f4staging/f4blk_141a90000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a9f210
namespace f4m_141a9f210 {
struct hkMonitorStreamFrameInfo;

class hkMonitorStreamAnalyzer {
public:
    struct Node {
        uint8_t b[0x98];
        ~Node();
    };

    Node* makeStatisticsTreeForMultipleFrames(int numThreads, hkBool reportPerFrame);
    static void writeStatisticsDetails(hkOstream& outStream, hkArrayBase<Node*>& nodes, int a, int b, int c,
        const char* nodeId, bool d);
    void writeStatistics(hkOstream& outStream, int reportLevel);

    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;
    hkArray<char, hkContainerDebugAllocator> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141a9f210
void hkMonitorStreamAnalyzer::writeStatistics(hkOstream& outStream, int reportLevel)
{
    hkArray<Node*, hkContainerHeapAllocator> nodes;
    for (int i = 0; i < m_frameInfos.getSize(); i++) {
        nodes.pushBack(makeStatisticsTreeForMultipleFrames(i, false));
    }
    writeStatisticsDetails(outStream, nodes, m_numThreads, m_numSpus, reportLevel, m_nodeIdForFrameOverview, true);
    for (int i = 0; i < nodes.getSize(); i++) {
        Node* node = nodes[i];
        if (node) {
            node->~Node();
            hkMemoryRouter::getInstance().heap().blockFree(node, sizeof(Node));
        }
    }
}
}   // namespace f4m_141a9f210

// @f4 0x141a9f380
namespace f4m_141a9f380 {
// Havok 2014.1 hkMonitorStream.h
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
			TimerValue m_time0;
			TimerValue m_time1;
		};

		struct MultiTimerCommand
		{
			hkMonitorStream::TimerCommand m_timerCommand;
			hkUint32 m_callCount;
		};

		struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_nameOfFirstSplit;
		};

		struct MemoryCommand : public hkMonitorStream::Command
		{
			void* m_ptr;
			int m_sizeAndFlags;
		};
};

// Havok 2014.1 hkMonitorStreamAnalyzer.h
struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_heading;
	hkInt32 m_indexOfTimer0;
	hkInt32 m_indexOfTimer1;

	enum AbsoluteTimeCounter
	{
		ABSOLUTE_TIME_TIMER_0 = 0,
		ABSOLUTE_TIME_TIMER_1 = 1,
		ABSOLUTE_TIME_NOT_TIMED = -1
	};

	hkEnum<AbsoluteTimeCounter,hkUint32> m_absoluteTimeCounter;
	hkReal m_timerFactor0;
	hkReal m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
	public:
		void writeRawStatistics(hkOstream& os);

	protected:
		hkArray< hkArray< hkMonitorStreamFrameInfo > > m_frameInfos;
		hkArray<char>::Debug m_data;
		int m_numThreads;
		int m_numSpus;
		const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141a9f380
void hkMonitorStreamAnalyzer::writeRawStatistics(hkOstream& os)
{
	hkArray<char>::Debug indenter;
	indenter.reserve(64);
	indenter.pushBack(0);

	os.printf("StatisticsDumpInfo(num_threads=%i, num_spus=%i, num_frames=%i)\n", m_numThreads, m_numSpus, m_frameInfos[0].getSize());

	for (int t = 0; t < m_frameInfos.getSize(); t++)
	{
		const hkArray<hkMonitorStreamFrameInfo>& frames = m_frameInfos[t];
		for (int f = 0; f < frames.getSize(); f++)
		{
			const hkMonitorStreamFrameInfo& info = frames[f];
			os.printf("FrameInfo(heading='%s', frame=%i, thread_id=%i, time_counter=%i)\n", info.m_heading.cString(), f, info.m_threadId, (int)info.m_absoluteTimeCounter);

			const char* current = m_data.begin() + info.m_frameStreamStart;
			const char* end = m_data.begin() + info.m_frameStreamEnd;

			indenter.setSize(1);
			indenter[0] = 0;

			while (current < end)
			{
				const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>(current);
				switch (command->m_commandAndMonitor[0])
				{
					case 'T':
					case 'R':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						os.printf("%sTimerBegin('%s',%u,%u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'E':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sTimerEnd('%s',%u,%u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'Y':
					{
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						os.printf("%sMultiTimerBegin('%s')\n", indenter.begin(), command->m_commandAndMonitor + 2);
						current += sizeof(hkMonitorStream::Command);
						break;
					}
					case 'W':
					{
						const hkMonitorStream::MultiTimerCommand* com = reinterpret_cast<const hkMonitorStream::MultiTimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sMultiTimerEnd('%s',%u,%u,%u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_timerCommand.m_time0, com->m_timerCommand.m_time1, com->m_callCount);
						current += sizeof(hkMonitorStream::MultiTimerCommand);
						break;
					}
					case 'L':
					{
						const hkMonitorStream::TimerBeginListCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginListCommand*>(current);
						os.printf("%sTimerBegin('%s', %u, %u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						os.printf("%sTimerSplit('%s', %u, %u)\n", indenter.begin(), com->m_nameOfFirstSplit + 2, com->m_time0, com->m_time1);
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						current += sizeof(hkMonitorStream::TimerBeginListCommand);
						break;
					}
					case 'S':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sTimerSplit('%s', %u, %u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'l':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sTimerEnd('%s', %u, %u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'M':
					{
						const hkMonitorStream::AddValueCommand* com = reinterpret_cast<const hkMonitorStream::AddValueCommand*>(current);
						os.printf("%sAddValue(%s,%f)\n", indenter.begin(), command->m_commandAndMonitor + 1, com->m_value);
						current += sizeof(hkMonitorStream::AddValueCommand);
						break;
					}
					case 'N':
					{
						current += sizeof(hkMonitorStream::Command);
						break;
					}
					case 'm':
					{
						const hkMonitorStream::MemoryCommand* com = reinterpret_cast<const hkMonitorStream::MemoryCommand*>(current);
						const char* what = (com->m_sizeAndFlags & 0x80000000) ? "Free" : "Alloc";
						os.printf("%s%s%s(ptr=0x%p, nbytes=%i)\n", indenter.begin(), what, command->m_commandAndMonitor + 1, com->m_ptr, com->m_sizeAndFlags & 0x7fffffff);
						current += sizeof(hkMonitorStream::MemoryCommand);
						break;
					}
					case 'F':
					case 'O':
					case 'P':
					case 'p':
					{
						break;
					}
					default:
					{
						return;
					}
				}
			}
		}
	}
}
}   // namespace f4m_141a9f380

// @f4 0x141a9f9f0
namespace f4m_141a9f9f0 {
extern "C" hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct hkMonitorStreamFrameInfo;
struct hkMonitorStreamColorTable;

class hkMonitorStreamAnalyzer {
public:
    struct Node {
        uint8_t b[0x98];
        ~Node();
    };
    struct SampleInfo;
    struct ThreadDrawInput {
        int m_frameStart;
        int m_numFrames;
        int m_heightPerThread;
        int m_gapBetweenThreads;
        int m_gapBetweenFrames;
        int m_outputPixelWidth;
        float m_limitFrameTime;
        float m_limitStartTime;
        hkBool m_warnAboutMissingTimers;
        hkMonitorStreamColorTable* m_colorTable;
    };

    Node* makeStatisticsTreeForMultipleFrames(int numThreads, hkBool reportPerFrame);
    static void writeStatisticsDetailsToTga(const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input,
        hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>& frameInfos,
        hkOstream& outStream, SampleInfo* sampleInfo);
    void drawThreadsToTga(const ThreadDrawInput& input, hkOstream& outStream);

    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;
};

// src: PC_PDB_2019 0x141a9f9f0
void hkMonitorStreamAnalyzer::drawThreadsToTga(const ThreadDrawInput& input, hkOstream& outStream)
{
    hkInplaceArray<Node*, 6> nodeList;
    int numFrames = m_frameInfos.getSize();
    nodeList.setSize(numFrames);
    for (int i = 0; i < numFrames; i++) {
        nodeList[i] = makeStatisticsTreeForMultipleFrames(i, false);
    }
    writeStatisticsDetailsToTga(nodeList, input, m_frameInfos, outStream, 0);
    for (int i = 0; i < numFrames; i++) {
        Node* node = nodeList[i];
        if (node) {
            node->~Node();
            hkMemoryRouter::getInstance().heap().blockFree(node, sizeof(Node));
        }
    }
}
}   // namespace f4m_141a9f9f0

// @f4 0x141a9fb50
namespace f4m_141a9fb50 {
// Havok 2014.1 hkMonitorStream.h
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
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkMonitorStream::TimerCommand)); }
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkMonitorStream::TimerCommand)); } }
			__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
			__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
			__forceinline void __cdecl operator delete(void*, void*) { }
			__forceinline void __cdecl operator delete[](void*, void*) { }
			TimerValue m_time0;
			TimerValue m_time1;
		};

		struct MultiTimerCommand
		{
			hkMonitorStream::TimerCommand m_timerCommand;
			hkUint32 m_callCount;
		};

		struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_nameOfFirstSplit;
		};

		struct TimerBeginObjectNameCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_objectName;
		};

		struct MemoryCommand : public hkMonitorStream::Command
		{
			void* m_ptr;
			int m_sizeAndFlags;
		};
};

// Havok 2014.1 hkMonitorStreamAnalyzer.h
struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_heading;
	hkInt32 m_indexOfTimer0;
	hkInt32 m_indexOfTimer1;

	enum AbsoluteTimeCounter
	{
		ABSOLUTE_TIME_TIMER_0 = 0,
		ABSOLUTE_TIME_TIMER_1 = 1,
		ABSOLUTE_TIME_NOT_TIMED = -1
	};

	hkEnum<AbsoluteTimeCounter,hkUint32> m_absoluteTimeCounter;
	hkReal m_timerFactor0;
	hkReal m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
	public:
		enum { NUM_VALUES = 12 };

		struct Node
		{
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node)); }
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Node)); } }
			__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
			__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
			__forceinline void __cdecl operator delete(void*, void*) { }
			__forceinline void __cdecl operator delete[](void*, void*) { }
			enum NodeType
			{
				NODE_TYPE_TIMER,
				NODE_TYPE_DIRECTORY,
				NODE_TYPE_SINGLE,
			};

			enum NodeFlags
			{
				FLAGS_REQUEST_SELF = 1<<0,
				FLAGS_TIME_IS_NOT_ABSOLUTE = 1<<1
			};

			Node(Node* parent, const char* name, NodeType type );

			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end);
			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer);
			void createSelfTimer( const hkMonitorStreamFrameInfo& frameInfo, Node* rootNode);

			hkReal m_value[NUM_VALUES];
			hkUint32 m_count[NUM_VALUES];
			hkArray<struct Node*> m_children;
			double m_absoluteStartTime;
			Node* m_parent;
			const char* m_name;
			hkUint32 m_userFlags;
			hkUint32 m_totalCallCountForChildren;
			hkEnum<NodeType,hkUint16> m_type;
			hkFlags<NodeFlags,hkUint16> m_flags;
		};

		static Node* __cdecl makeStatisticsTreeForSingleFrame( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& info, const char* rootNodeName, bool reuseNodesIfPossible );
};

// static helper in hkMonitorStreamAnalyzer.cpp: finds or creates the child node (name missing from the shared map)
hkMonitorStreamAnalyzer::Node* FUN_141aa3580( hkMonitorStreamAnalyzer::Node* rootNode, hkMonitorStreamAnalyzer::Node* parent, const char* name, hkMonitorStreamAnalyzer::Node::NodeType type, bool reuseNodesIfPossible );

// src: PC_PDB_2019 0x141a9fb50
hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::makeStatisticsTreeForSingleFrame( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& frameInfo, const char* rootNodeName, bool reuseNodesIfPossible )
{
	Node* currentNode = new Node( 0, rootNodeName, Node::NODE_TYPE_DIRECTORY );
	Node* rootNode = currentNode;

	hkInplaceArray<hkMonitorStream::TimerCommand, 16> timerStack;
	hkInplaceArray<Node*, 16> nodeStack;
	hkInplaceArray<hkMonitorStream::TimerCommand, 16> listStack;

	const char* current = frameStart;
	while ( current < frameEnd )
	{
		const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>( current );
		if ( hkUlong( command->m_commandAndMonitor ) <= 0xff )
		{
			current += sizeof(hkUint32);
			continue;
		}

		const char* string = command->m_commandAndMonitor;
		switch ( string[0] )
		{
			case 'T':
			case 'R':
			{
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );
				nodeStack.pushBack( currentNode );
				currentNode = FUN_141aa3580( rootNode, currentNode, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				timerStack.pushBack( *com );
				listStack.pushBack( *com );
				current += sizeof(hkMonitorStream::TimerCommand);
				if ( string[0] == 'R' )
				{
					currentNode->m_flags.orWith( Node::FLAGS_REQUEST_SELF );
				}
				break;
			}
			case 'E':
			{
				if ( timerStack.getSize() == 0 )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );
				const hkMonitorStream::TimerCommand& start = timerStack.back();
				if ( string[2] && hkString::strCmp( start.m_commandAndMonitor + 2, string + 2 ) != 0 )
				{
					return rootNode;
				}
				currentNode->setTimers( frameInfo, start, *com );
				if ( currentNode->m_flags.anyIsSet( Node::FLAGS_REQUEST_SELF ) )
				{
					currentNode->createSelfTimer( frameInfo, rootNode );
				}
				currentNode = nodeStack.back();
				nodeStack.popBack();
				timerStack.popBack();
				listStack.popBack();
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'Y':
			{
				nodeStack.pushBack( currentNode );
				currentNode = FUN_141aa3580( rootNode, currentNode, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				currentNode->m_flags.orWith( Node::FLAGS_TIME_IS_NOT_ABSOLUTE );
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'W':
			{
				const hkMonitorStream::MultiTimerCommand* com = reinterpret_cast<const hkMonitorStream::MultiTimerCommand*>( current );
				currentNode->setTimers( frameInfo, *com );
				currentNode = nodeStack.back();
				nodeStack.popBack();
				current += sizeof(hkMonitorStream::MultiTimerCommand);
				break;
			}
			case 'O':
			{
				const hkMonitorStream::TimerBeginObjectNameCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginObjectNameCommand*>( current );
				timerStack.pushBack( *com );
				nodeStack.pushBack( currentNode );
				currentNode = FUN_141aa3580( rootNode, currentNode, com->m_objectName, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				listStack.pushBack( *com );
				current += sizeof(hkMonitorStream::TimerBeginObjectNameCommand);
				break;
			}
			case 'L':
			{
				const hkMonitorStream::TimerBeginListCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginListCommand*>( current );
				timerStack.pushBack( *com );
				listStack.pushBack( *com );
				nodeStack.pushBack( currentNode );
				currentNode = FUN_141aa3580( rootNode, currentNode, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );

				hkMonitorStream::TimerCommand split = *com;
				split.m_commandAndMonitor = com->m_nameOfFirstSplit;
				timerStack.pushBack( split );
				listStack.pushBack( split );
				nodeStack.pushBack( currentNode );
				currentNode = FUN_141aa3580( rootNode, currentNode, split.m_commandAndMonitor + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
			case 'S':
			{
				if ( timerStack.getSize() == 0 )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );
				hkMonitorStream::TimerCommand& start = timerStack.back();
				currentNode->setTimers( frameInfo, start, *com );
				currentNode = FUN_141aa3580( rootNode, currentNode->m_parent, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				start = *com;
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'l':
			{
				if ( timerStack.getSize() <= 1 )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand& split = timerStack.back();
				if ( split.m_commandAndMonitor[0] != 'S' )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );

				currentNode->setTimers( frameInfo, split, *com );
				currentNode = nodeStack.back();
				nodeStack.popBack();
				timerStack.popBack();
				listStack.setSize( listStack.getSize() - 1 );

				currentNode->setTimers( frameInfo, timerStack.back(), *com );
				currentNode = nodeStack.back();
				nodeStack.popBack();
				timerStack.popBack();
				listStack.setSize( listStack.getSize() - 1 );

				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'M':
			{
				const hkMonitorStream::AddValueCommand* com = reinterpret_cast<const hkMonitorStream::AddValueCommand*>( current );
				Node* node = FUN_141aa3580( rootNode, currentNode, string + 2, Node::NODE_TYPE_SINGLE, reuseNodesIfPossible );
				node->m_value[0] += com->m_value;
				node->m_count[0] += 1;
				current += sizeof(hkMonitorStream::AddValueCommand);
				break;
			}
			case 'P':
			{
				nodeStack.pushBack( currentNode );
				currentNode = FUN_141aa3580( rootNode, currentNode, string + 2, Node::NODE_TYPE_DIRECTORY, reuseNodesIfPossible );
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'p':
			{
				if ( nodeStack.getSize() == 0 )
				{
					return rootNode;
				}
				currentNode = nodeStack.back();
				nodeStack.popBack();
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'N':
			{
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'm':
			{
				current += sizeof(hkMonitorStream::MemoryCommand);
				break;
			}
			case 'F':
			{
				break;
			}
			default:
			{
				return rootNode;
			}
		}
	}
	return rootNode;
}
}   // namespace f4m_141a9fb50
