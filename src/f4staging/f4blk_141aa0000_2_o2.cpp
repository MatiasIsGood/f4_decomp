// src/f4staging/f4blk_141aa0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa2600
namespace f4m_141aa2600 {
// Source: disassembly of 0x141aa2600 and 0x141aa2110 + Havok 2014.1 SDK header hkMonitorStreamAnalyzer.h (class layouts)
// and hkPlanarPrelude.h (hkArray, hkPointerMap, hkAllocate, hkMemoryRouter).

struct hkMonitorStreamFrameInfo;
struct hkMonitorStreamColorTable;

// hkString::memSet (hkString.h); the shared map has no name for its address.
void FUN_1416550c0(void* dst, const int c, int nBytes);

// File-local helper of the analyzer's object file: writes the picture as an uncompressed 32-bit TGA.
bool saveToTGA(int* textureData, hkOstream& s, int width, int height);

// Havok 2014.1 hkMonitorStreamAnalyzer.h
class hkMonitorStreamAnalyzer
{
	public:
		struct ThreadDrawInput
		{
			hkInt32 m_frameStart;
			hkInt32 m_numFrames;
			hkInt32 m_heightPerThread;
			hkInt32 m_gapBetweenThreads;
			hkInt32 m_gapBetweenFrames;
			hkInt32 m_outputPixelWidth;
			hkReal m_limitFrameTime;
			hkReal m_limitStartTime;
			hkBool m_warnAboutMissingTimers;
			struct hkMonitorStreamColorTable* m_colorTable;
		};

		// HK_MAX_NUM_THREADS in this build: m_children sits at +0x60 in the disassembly.
		enum { NUM_VALUES = 12 };

		struct Node
		{
			hkReal						m_value[NUM_VALUES];
			hkUint32					m_count[NUM_VALUES];
			hkArray<struct Node*>		m_children;
		};

		struct SampleInfo
		{
			hkReal m_maxSampleTime;
		};

		static void __cdecl getTimerLimits( const hkArrayBase<Node*>& nodeList, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkReal& maxFrameTime, hkArray<hkReal>& startTimes);
		static void __cdecl writeStatisticsDetailsToTexture( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, int*& textureData, int& height, SampleInfo* sampleInfo = 0 );
		static void __cdecl writeStatisticsDetailsToTga( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkOstream& outStream, SampleInfo* sampleInfo = 0 );
};

// File-local helpers of the analyzer's object file; the shared map has no names for them.
// Draws the frame number at the left edge of a frame row.
extern "C" void FUN_141aa4cc0(int frameIndex, int y, int pixelWidth, int* pixels);  // src: reasoned (signature from the call site)
// Draws one thread's timers for one frame.  // src: reasoned (signature from the call site; map key/value types not known)
extern "C" void FUN_141aa4e90(const hkMonitorStreamFrameInfo* frameInfo, int frameIndex, const hkArray<hkMonitorStreamAnalyzer::Node*>& frames,
	int* pixels, int heightPerThread, hkMonitorStreamColorTable* colorTable, int pixelWidth, int drawWidth,
	hkReal maxFrameTime, hkReal startTime, hkPointerMap<const char*, int>& unknownTimers);

// Builds the timer picture: one row per thread per frame, a frame number column when there is more than one
// frame, red millisecond lines and green 60 Hz lines.
// @f4-second-body 0x141aa2110
void __cdecl hkMonitorStreamAnalyzer::writeStatisticsDetailsToTexture( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, int*& textureData, int& height, SampleInfo* sampleInfo )
{
	const int numThreads = nodes.getSize();
	if ( numThreads < 1 )
	{
		return;
	}

	hkArray<hkReal> startTimes;
	// Q14: the limit is read in its own scope and copied out; this gives the game's stack slots and keeps the copy in a register.
	hkReal frameTime;
	{
		hkReal maxFrameTime = -1.0f;
		getTimerLimits( nodes, input, frameInfos, maxFrameTime, startTimes );
		frameTime = maxFrameTime;
	}

	int numFrames = input.m_numFrames;
	if ( numFrames > frameInfos[0].getSize() - input.m_frameStart )
	{
		numFrames = frameInfos[0].getSize() - input.m_frameStart;
	}
	const int endFrame = input.m_frameStart + numFrames;
	const int threadHeight = input.m_heightPerThread + input.m_gapBetweenThreads;
	const int totalHeight = ( threadHeight * numThreads + input.m_gapBetweenFrames ) * numFrames;
	int y = totalHeight;
	const int labelWidth = ( numFrames > 1 ) ? 32 : 0;
	const int drawWidth = input.m_outputPixelWidth - labelWidth;

	const int numPixels = ( input.m_outputPixelWidth + 1 ) * totalHeight;
	textureData = hkAllocate<int>( numPixels, HK_MEMORY_CLASS_MONITOR );
	height = totalHeight;
	FUN_1416550c0( textureData, 0, numPixels * sizeof(int) );

	if ( sampleInfo )
	{
		sampleInfo->m_maxSampleTime = frameTime;
	}

	hkPointerMap<const char*, int> unknownTimers;

	for ( int f = input.m_frameStart; f < endFrame; f++ )
	{
		y -= input.m_gapBetweenFrames;
		if ( numFrames > 1 )
		{
			FUN_141aa4cc0( f, y, input.m_outputPixelWidth, textureData + ( y - threadHeight ) * input.m_outputPixelWidth );
		}

		for ( int t = 0; t < numThreads; t++ )
		{
			y -= threadHeight;
			int* pixels = textureData + ( input.m_outputPixelWidth * y + labelWidth );
			FUN_141aa4e90( frameInfos[t].begin(), f, nodes[t]->m_children, pixels, input.m_heightPerThread, input.m_colorTable,
				input.m_outputPixelWidth, drawWidth, frameTime, startTimes[f - input.m_frameStart], unknownTimers );
		}
	}

	const int startTimeMs = (int)input.m_limitStartTime;
	const hkReal invFrameTime = 1.0f / frameTime;
	const hkReal pixelsPerMs = hkReal( drawWidth * 1000 ) * invFrameTime;
	const int offset = (int)( hkReal( startTimeMs % 1000 ) * 0.001f * pixelsPerMs );

	if ( pixelsPerMs > 5.0f )
	{
		int ms = 0;
		for ( int x = labelWidth - offset; x < input.m_outputPixelWidth; x = (int)( ms * pixelsPerMs ) - offset + labelWidth )
		{
			if ( x >= 0 )
			{
				for ( int py = 0; py < totalHeight; py++ )
				{
					textureData[ py * input.m_outputPixelWidth + x ] = 0xff0000ff;
				}
			}
			ms++;
		}
	}

	const int pixelsPer60Hz = (int)( hkReal( drawWidth * 16666 ) * invFrameTime );
	if ( pixelsPer60Hz > 0 )
	{
		for ( int x = labelWidth - offset; x < input.m_outputPixelWidth; x += pixelsPer60Hz )
		{
			if ( x >= 0 )
			{
				for ( int py = 0; py < totalHeight; py++ )
				{
					textureData[ py * input.m_outputPixelWidth + x ] = 0xff00ff00;
					textureData[ py * input.m_outputPixelWidth + x + 1 ] = 0xff00ff00;
				}
			}
		}
	}

	if ( input.m_warnAboutMissingTimers )
	{
		for ( hkPointerMap<const char*, int>::Iterator it = unknownTimers.getIterator(); unknownTimers.isValid( it ); it = unknownTimers.getNext( it ) )
		{
		}
	}
}

// src: PC_PDB_2019 0x141aa2600
void __cdecl hkMonitorStreamAnalyzer::writeStatisticsDetailsToTga( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkOstream& outStream, SampleInfo* sampleInfo )
{
	int* textureData = 0;
	int height = 0;
	writeStatisticsDetailsToTexture( nodes, input, frameInfos, textureData, height, sampleInfo );
	if ( textureData )
	{
		saveToTGA( textureData, outStream, input.m_outputPixelWidth, height );
		hkMemoryRouter::easyFree( hkMemoryRouter::getInstance().heap(), textureData );
	}
}
}   // namespace f4m_141aa2600
