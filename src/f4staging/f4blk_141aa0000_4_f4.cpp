// src/f4staging/f4blk_141aa0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa4e90
namespace f4m_141aa4e90 {
// src: Havok 2014.1.0 SDK, Common/Base/Types/Color/hkColor.h
struct hkColor
{
	typedef hkUint32 Argb;

	static Argb darken(Argb col, int n = 1)
	{
		Argb masklo = (((1 << n) - 1) * 0x00010101);
		Argb maskLoAndAlpha = masklo | 0xff000000;
		Argb colShifted = (col & ~maskLoAndAlpha) >> n;
		return (col & 0xff000000) | colShifted;
	}
};

extern unsigned int DAT_142defa38; // hkColor::WHITE, src: Havok 2014.1.0 SDK, hkColor.h

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
struct hkMonitorStreamFrameInfo
{
	enum AbsoluteTimeCounter
	{
		ABSOLUTE_TIME_TIMER_0 = 0,
		ABSOLUTE_TIME_TIMER_1 = 1,
		ABSOLUTE_TIME_NOT_TIMED = -1
	};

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

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
struct hkMonitorStreamColorTable : public hkReferencedObject
{
	struct ColorPair
	{
		hkStringPtr m_colorName;
		hkColor::Argb m_color;
	};

	hkArray<ColorPair> m_colorPairs;
	hkUint32 m_defaultColor;
};

class hkMonitorStreamAnalyzer
{
public:
	// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
	struct Node
	{
		enum NodeType
		{
			NODE_TYPE_TIMER,
			NODE_TYPE_DIRECTORY,
			NODE_TYPE_SINGLE,
		};

		enum NodeFlags
		{
			FLAGS_REQUEST_SELF = 1 << 0,
			FLAGS_TIME_IS_NOT_ABSOLUTE = 1 << 1
		};

		float m_value[12];
		hkUint32 m_count[12];
		hkArray<Node*> m_children;
		double m_absoluteStartTime;
		Node* m_parent;
		const char* m_name;
		hkUint32 m_userFlags;
		hkUint32 m_totalCallCountForChildren;
		hkEnum<NodeType, hkUint16> m_type;
		hkFlags<NodeFlags, hkUint16> m_flags;
	};
};

typedef float hkReal;

void FUN_141aa4900(hkMonitorStreamAnalyzer::Node* root, float startTime, float timeInc, int maxFrames, hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator>& timerNodesAtTicks, int absoluteTimeIndex); // outputStatsForFrame

// src: PDB 1.10.155 0x141aa4e90
void drawStatistics(const hkMonitorStreamFrameInfo& info, int frameIndex, const hkArrayBase<hkMonitorStreamAnalyzer::Node*>& nodes, int* texture, int height, hkMonitorStreamColorTable& colorTable, int pixelWidth, int maxX, float frameTime, float absoluteFrameStartTimes, hkPointerMap<const char*, unsigned int, hkContainerHeapAllocator>& unknownColorMap)
{
	hkMonitorStreamAnalyzer::Node* rootNode = nodes[frameIndex];
	if (rootNode->m_children.getSize() == 0)
	{
		return;
	}

	hkPointerMap<const char*, hkColor::Argb, hkContainerHeapAllocator> colorMap;
	hkReal timeIncrement = frameTime / (hkReal)maxX;
	hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator> timerNodesAtTicks;
	timerNodesAtTicks.reserveExactly(maxX);

	{
		int absoluteTimeIndex = (info.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0) ? info.m_indexOfTimer0 : info.m_indexOfTimer1;
		FUN_141aa4900(rootNode, absoluteFrameStartTimes, timeIncrement, maxX, timerNodesAtTicks, absoluteTimeIndex);
	}

	int numSamplesThisFrame = timerNodesAtTicks.getSize();

	hkMonitorStreamAnalyzer::Node* prevNode = 0;
	hkColor::Argb prevColor = DAT_142defa38;
	for (int j = 0; (j < numSamplesThisFrame) && (j < maxX); j++)
	{
		hkMonitorStreamAnalyzer::Node* node = timerNodesAtTicks[j];

		if (node == 0 || node->m_type != hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER)
		{
			continue;
		}

		hkColor::Argb color;
		if (node == prevNode)
		{
			color = prevColor;
		}
		else
		{
			prevNode = node;
			color = DAT_142defa38;

			while (node != 0)
			{
				if (node->m_flags.anyIsSet(hkMonitorStreamAnalyzer::Node::FLAGS_TIME_IS_NOT_ABSOLUTE))
				{
					node = node->m_parent;
					continue;
				}

				const char* name = node->m_name;
				if (colorMap.get(name, &color) == HK_FAILURE)
				{
					if (unknownColorMap.get(name, &color) != HK_FAILURE)
					{
						node = node->m_parent;
						continue;
					}

					bool colorFound = false;
					for (int i = 0; i < colorTable.m_colorPairs.getSize(); ++i)
					{
						if (hkString::strCasecmp(colorTable.m_colorPairs[i].m_colorName, name) == 0)
						{
							color = colorTable.m_colorPairs[i].m_color;
							colorFound = true;
							break;
						}
					}
					if (colorFound)
					{
						colorMap.insert(name, color);
						break;
					}
					else
					{
						unknownColorMap.insert(name, color);
						node = node->m_parent;
					}
				}
				else
				{
					break;
				}
			}

			prevColor = color;
			color = hkColor::darken(color, 1);
		}

		for (int k = 0; k < height; k++)
		{
			texture[k * pixelWidth + j] = color;
		}
	}
}
}   // namespace f4m_141aa4e90
