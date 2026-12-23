// src/f4staging/f4blk_141aa0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa1ca0
namespace f4m_141aa1ca0 {
// Havok 2014.1 hkMonitorStream.h
class hkMonitorStream
{
	public:
		typedef hkUint32 TimerValue;

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;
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
class hkMonitorStreamAnalyzer
{
	public:
		static void __cdecl extractStringMap( const char* frameStart, const char* frameEnd, hkPointerMap<const void*, const char*>& map );
};

// src: PC_PDB_2019 0x141aa1ca0
void hkMonitorStreamAnalyzer::extractStringMap( const char* frameStart, const char* frameEnd, hkPointerMap<const void*, const char*>& map )
{
	const char* current = frameStart;
	while ( current < frameEnd )
	{
		const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>( current );
		if ( hkUlong( command->m_commandAndMonitor ) <= 0xff )
		{
			current += sizeof(hkUint32);
			continue;
		}

		map.insert( command->m_commandAndMonitor, command->m_commandAndMonitor );

		switch ( command->m_commandAndMonitor[0] )
		{
			case 'T':
			case 'E':
			case 'S':
			case 'M':
			case 'R':
			case 'l':
			{
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'L':
			case 'O':
			{
				const hkMonitorStream::TimerBeginListCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginListCommand*>( current );
				map.insert( com->m_nameOfFirstSplit, com->m_nameOfFirstSplit );
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
			case 'W':
			{
				current += sizeof(hkMonitorStream::MemoryCommand);
				break;
			}
			case 'N':
			case 'P':
			case 'p':
			case 'Y':
			{
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			default:
			{
				return;
			}
		}
	}
}
}   // namespace f4m_141aa1ca0
