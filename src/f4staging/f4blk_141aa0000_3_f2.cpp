// src/f4staging/f4blk_141aa0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa3a10
namespace f4m_141aa3a10 {
class hkMonitorStreamAnalyzer {
public:
  struct Node {
    float m_value[12];
    unsigned m_count[12];
    hkArrayBase<Node *> m_children;
    double m_absoluteStartTime;
    Node *m_parent;
    const char *m_name;
  };
};

// src: PC_PDB_2019 0x141aa3a10
void hkWriteRec(hkOstream &outstream, const hkMonitorStreamAnalyzer::Node *node,
                int RecDepth, float factor) {
  int index;
  if (RecDepth) {
    for (index = 1; index < RecDepth; ++index)
      outstream.printf("\t");
    unsigned maxCount = 0;
    int active = 0;
    for (int i = 0; i < 12; ++i) {
      unsigned count = node->m_count[i];
      if (count) {
        ++active;
        if (count > maxCount)
          maxCount = count;
      }
    }
    char buffer[256];
    hkString::snprintf(buffer, 200, "%s(%i)", node->m_name, maxCount);
    if (maxCount <= 1)
      hkString::snprintf(buffer, 200, "%s", node->m_name);
    else if (factor == 1.0f)
      hkString::snprintf(buffer, 200, "%s (%i)", node->m_name, maxCount);
    else
      hkString::snprintf(buffer, 200, "%s (%4.1f)", node->m_name,
                         maxCount * factor);
    outstream.printf("%-32s", buffer);
    for (index = 0; index < 3; ++index)
      outstream.printf("\t");
    if (active > 0) {
      for (int i = 0; i < 12; ++i) {
        unsigned count = node->m_count[i];
        if (count) {
          float value = node->m_value[i] * factor;
          if (count < maxCount)
            value *= float(maxCount) / float(count);
          if (--active)
            outstream.printf("% 12.3f: ", value);
          else
            outstream.printf("% 12.3f\n", value);
        }
      }
    } else
      outstream.printf("% 12.3f\n", 0.0);
  }
  for (index = 0; index < node->m_children.getSize(); ++index) {
    hkWriteRec(outstream, node->m_children[index], RecDepth + 1, factor);
  }
}
}   // namespace f4m_141aa3a10
