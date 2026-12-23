// src/f4staging/f4blk_141aa0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa4460
namespace f4m_141aa4460 {
// src: PC_PDB_2019 0x141aa4460
// Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp

struct hkOstream {
    void printf(const char* fmt, ...);
};

namespace hkString {
int snprintf(char* buffer, int count, const char* fmt, ...);
}

struct hkMonitorNode {
    float m_samples[12];
    unsigned int m_counts[12];
    char m_reserved[0x20];
    const char* m_name;
};

extern "C" {
extern const char DAT_142e05684[];
extern const char DAT_142e05688[];
extern const char DAT_142e05698[];
extern const char DAT_142e056a0[];
extern const char DAT_142e056a8[];
extern const char DAT_142c55330[];
}

void printSingleNodeValues(hkOstream* outstream, float maxMem, const hkMonitorNode* node)
{
    char buffer[248];
    unsigned int maxCount = 0;
    for (int k = 12; k != 0; --k) {
        unsigned int count = node->m_counts[12 - k];
        if (count != 0 && count > maxCount) {
            maxCount = count;
        }
    }

    if (maxMem > 0.0f) {
        hkString::snprintf(buffer, 200, DAT_142e05688, node->m_name, maxCount,
                           node->m_samples[1] * 100.0f / maxMem);
    } else {
        hkString::snprintf(buffer, 200, DAT_142e05698, node->m_name, maxCount);
    }
    outstream->printf(DAT_142e056a0, buffer, DAT_142e05684);

    for (int i = 0; i < 12; ++i) {
        if (node->m_counts[i] != 0) {
            outstream->printf(DAT_142e056a8, node->m_samples[i]);
        }
    }
    outstream->printf(DAT_142c55330);
}
}   // namespace f4m_141aa4460

// @f4 0x141aa4880
namespace f4m_141aa4880 {
struct hkMonitorStreamAnalyzer
{
    struct Node
    {
        float m_value[12];                  // 0x00
        unsigned int m_count[12];           // 0x30
        char m_children[0x10];              // 0x60
        double m_absoluteStartTime;         // 0x70
    };
};

hkMonitorStreamAnalyzer::Node* findChildNode(hkMonitorStreamAnalyzer::Node* node, double sampleTime, int absoluteTimeIndex);

// src: PC_PDB_2019 0x141aa4880
hkMonitorStreamAnalyzer::Node* getNodeAtSample(hkMonitorStreamAnalyzer::Node* currentNode, hkMonitorStreamAnalyzer::Node* lastHit, double sampleTime, int absoluteTimeIndex)
{
    if (lastHit)
    {
        if ((double)lastHit->m_value[absoluteTimeIndex] + lastHit->m_absoluteStartTime >= sampleTime)
            currentNode = lastHit;
    }
    while (currentNode)
    {
        hkMonitorStreamAnalyzer::Node* child = findChildNode(currentNode, sampleTime, absoluteTimeIndex);
        if (!child)
            break;
        currentNode = child;
    }
    return currentNode;
}
}   // namespace f4m_141aa4880

// @f4 0x141aa4900
namespace f4m_141aa4900 {
struct MonitorNode;

struct NodeArray {
  MonitorNode** m_data;
  int m_size;
  int m_capacityAndFlags;

  int getSize() const { return m_size; }
  MonitorNode*& operator[](int i) { return m_data[i]; }
  MonitorNode*& back() { return m_data[m_size - 1]; }
  void pushBack(MonitorNode* node);
};

struct MonitorNode {
  float m_value[24];
  NodeArray m_children;
  double m_absoluteStartTime;
  uint8_t m_pad78[0x18];
  uint16_t m_type;
};

extern double DAT_142c5ac18;
extern uint8_t DAT_14382a4d0[];
extern void FUN_1414d7200(void*, void*, int);
extern MonitorNode* FUN_141aa4880(MonitorNode*, MonitorNode*, double, int);

inline void NodeArray::pushBack(MonitorNode* node) {
  if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
    FUN_1414d7200(DAT_14382a4d0, this, sizeof(MonitorNode*));
  }
  m_data[m_size++] = node;
}

void FUN_141aa4900(MonitorNode* rootNode, float frameStartTime, float sampleInterval, int numSamples, NodeArray& outputNodes, int valueIndex) {
  MonitorNode* firstNode = rootNode->m_children[0];
  int i = 0;
  while (firstNode && firstNode->m_type == 2) {
    i++;
    if (i >= rootNode->m_children.getSize()) {
      firstNode = 0;
      break;
    }
    firstNode = rootNode->m_children[i];
  }

  MonitorNode* lastNode = rootNode->m_children.back();
  int j = rootNode->m_children.getSize() - 1;
  while (lastNode && lastNode->m_type == 2) {
    j--;
    if (j < 0) {
      return;
    }
    lastNode = rootNode->m_children[j];
  }

  if (!lastNode || !firstNode) {
    return;
  }

  double startTime = firstNode->m_absoluteStartTime - (double)frameStartTime;
  double currentTime = 0.0;
  while (numSamples != 0 && currentTime < startTime) {
    currentTime += (double)sampleInterval;
    outputNodes.pushBack(0);
    numSamples--;
  }

  double endTime = ((double)lastNode->m_value[valueIndex] + lastNode->m_absoluteStartTime) - (double)frameStartTime;
  rootNode->m_absoluteStartTime = firstNode->m_absoluteStartTime;
  rootNode->m_value[valueIndex] = (float)(((double)frameStartTime + endTime - rootNode->m_absoluteStartTime) + DAT_142c5ac18);

  MonitorNode* lastFound = 0;
  while (numSamples != 0 && currentTime < endTime) {
    lastFound = FUN_141aa4880(rootNode, lastFound, (double)frameStartTime + currentTime, valueIndex);
    if (lastFound) {
      outputNodes.pushBack(lastFound);
    }
    currentTime += (double)sampleInterval;
    numSamples--;
  }
}
}   // namespace f4m_141aa4900

// @f4 0x141aa4b30
namespace f4m_141aa4b30 {
extern "C" void FUN_1416550c0(void* buffer, uint32_t value, uint32_t size);
extern "C" void FUN_14174d6f0(void* destination, void* source, uint32_t count);

bool FUN_141aa4b30(void* output, void* state, uint32_t width, uint32_t height)
{
    char header[0x12];
    FUN_1416550c0(header, 0, 0x12);
    header[2] = 2;
    *(uint16_t*)(header + 0xe) = (uint16_t)height;
    *(uint16_t*)(header + 0xc) = (uint16_t)width;
    header[0x10] = 0x20;
    FUN_14174d6f0(state, header, 0x12);
    uint32_t count = width * height;
    count <<= 2;
    FUN_14174d6f0(state, output, count);
    return true;
}
}   // namespace f4m_141aa4b30

// @f4 0x141aa4bc0
namespace f4m_141aa4bc0 {
struct Glyph { uint32_t rows[7]; };
extern const Glyph* DAT_143840820[];

void FUN_141aa4bc0(int glyphIndex, int height, int stride, uint32_t* pixels) {
    const Glyph* glyph = DAT_143840820[glyphIndex];
    for (int column = 0; column < 8; ++column) {
        for (int row = 0; row < 7; ++row) {
            if ((glyph->rows[6 - row] << (4 * column)) & 0xf0000000u)
                pixels[column + ptrdiff_t(row) * stride] = 0xff000000u;
        }
    }
}
}   // namespace f4m_141aa4bc0

// @f4 0x141aa4d60
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141aa4d60 {
#define HK_MASKTOCMP_F DAT_142eac0c0

// src: PC_PDB_2019 0x141aa4d60

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct Node_141aa4d60
{
    char m_pad[0x68];
    int m_sampleCount;
};

struct FrameInfo_141aa4d60
{
    char m_pad[8];
    int m_field08;
    int m_field0c;
    int m_field10;
};

struct NodeArray_141aa4d60
{
    Node_141aa4d60** m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct PtrArray_141aa4d60
{
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    PtrArray_141aa4d60() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000u) {}

};

static void clearAndDeallocate(hkMemoryAllocator& alloc, PtrArray_141aa4d60& arr)
{
    int cap = arr.m_capacityAndFlags;
    arr.m_size = 0;
    if (cap >= 0)
        alloc.bufFree(arr.m_data, (cap & 0x3fffffff) * 8);
}

extern "C" void FUN_141aa4900(Node_141aa4d60* node, float absoluteFrameStartTimes, float ratio,
                              int count, void* outNodes, int mode);

void* getNodeSampledAtTick(FrameInfo_141aa4d60* info, int frameIndex, int tick,
                           NodeArray_141aa4d60* nodes, int maxX, float frameTime,
                           float absoluteFrameStartTimes)
{
    PtrArray_141aa4d60 timerNodesAtTicks;
    float ratio = frameTime / (float)maxX;

    if (maxX > 0)
        hkArrayUtil::_reserve(DAT_14382a4d0, &timerNodesAtTicks, maxX, 8);

    void* found = 0;
    if (nodes->m_data[frameIndex]->m_sampleCount > 0)
    {
        timerNodesAtTicks.m_size = 0;
        int mode = (info->m_field10 == 0) ? info->m_field08 : info->m_field0c;
        FUN_141aa4900(nodes->m_data[frameIndex], absoluteFrameStartTimes, ratio, maxX,
                      &timerNodesAtTicks, mode);
        if (tick < timerNodesAtTicks.m_size)
            found = timerNodesAtTicks.m_data[tick];
    }

    clearAndDeallocate(DAT_14382a4d0, timerNodesAtTicks);
    return found;
}
}   // namespace f4m_141aa4d60
#pragma pop_macro("HK_MASKTOCMP_F")
