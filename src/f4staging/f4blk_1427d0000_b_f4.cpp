// src/f4staging/f4blk_1427d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427db010
namespace f4m_1427db010 {
class BSFixedString;
class BSTriShape;
class NiColorA;
class NiObjectNET;
class NiPoint2;
class NiPoint3;
extern class BSTriShape *FUN_141d26960(
    unsigned int auiNumTriangles, unsigned short *apIndices,
    unsigned int auiNumVertices, class NiPoint3 *apPositions,
    class NiPoint2 *apTexCoords0, class NiColorA *apTexCoords1,
    class NiPoint3 *apNormals, class NiPoint3 *apBinormals,
    class NiPoint3 *apTangents, class NiColorA *apColors,
    class NiColorA *apSkinBoneWeights, unsigned char *apSkinBoneIndices,
    class NiColorA *apLandscapeData1, class NiColorA *apLandscapeData2,
    float *apEyeData, bool aGeneratePositionData);
extern void FUN_141b97820(NiObjectNET *self, class BSFixedString &&amName);
class BSFixedString {
  const char *data;

public:
  BSFixedString(const char *);
  ~BSFixedString();
};
class NiObjectNET {};
class BSTriShape : public NiObjectNET {};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class NiPoint2 {
public:
  float x, y;
  NiPoint2(float x, float y) : x(x), y(y) {}
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
};
class ImageSpaceManager {
public:
  BSTriShape *CreatePartialScreenGeometry(float afWidthRatio,
                                          float afHeightRatio);
};

// src: PC_PDB_2019 0x1427db010
BSTriShape *
ImageSpaceManager::CreatePartialScreenGeometry(float afWidthRatio,
                                               float afHeightRatio) {
  ScopedMemoryContext context(31);

  NiPoint3 pos[] = {
      NiPoint3(-1, afHeightRatio * 2.0f - 1.0f, 0), NiPoint3(-1, -1, 0),
      NiPoint3(afWidthRatio * 2.0f - 1.0f, -1, 0),
      NiPoint3(afWidthRatio * 2.0f - 1.0f, afHeightRatio * 2.0f - 1.0f, 0)};
  NiPoint2 texcoord[] = {NiPoint2(0, 0), NiPoint2(0, 1), NiPoint2(1, 1),
                         NiPoint2(1, 0)};
  unsigned short pindices[] = {0, 1, 2, 0, 2, 3};
  BSTriShape *shape = FUN_141d26960(2, pindices, 4, pos, texcoord, 0, 0, 0, 0,
                                    0, 0, 0, 0, 0, 0, false);
  FUN_141b97820(shape,
                BSFixedString("Interface Effect Partial Screen Trishape"));
  return shape;
}
}   // namespace f4m_1427db010
