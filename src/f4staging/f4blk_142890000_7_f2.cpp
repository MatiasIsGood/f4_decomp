// src/f4staging/f4blk_142890000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142897b10
namespace f4m_142897b10 {
class ImageSpaceEffectParam;
class ImageSpaceShaderParam {
public:
  char parameterData[0x80];
  int groupsX, groupsY;
  void SetBlurClearMode();
  void SetPixelConstant(int, float, float, float, float);
  void SetPixelConstant(int, float*, int);
};
class ImageSpaceTexture {
public:
  void GetDimensions(int&, int&) const;
};
extern float DAT_1438ca588, DAT_1438ca58c, DAT_146732e50;
extern float DAT_1438ca590[7][60];
extern float DAT_146732e60[60], DAT_146732f50[60];

template<class T> struct NiTPrimitiveArray {
  const void* methods;
  T* data;
  unsigned short capacity, end, size, growBy;
};
class ImageSpaceEffectBlur {
public:
  char effectState[0x20];
  NiTPrimitiveArray<ImageSpaceShaderParam*> effectParamList;
  NiTPrimitiveArray<ImageSpaceTexture*> textures;
  char otherState[0x58];
  int radius;
  bool hasExtraParameter;
  char option;
  bool compute;
  virtual bool UpdateParams(ImageSpaceEffectParam*);
};

// src: RTTI ImageSpaceEffectBlur, ImageSpaceEffect virtual slot 9
bool ImageSpaceEffectBlur::UpdateParams(ImageSpaceEffectParam*) {
  int width, height;
  textures.data[2]->GetDimensions(width, height);
  const float widthF = float(width);
  const float heightF = float(height);
  int lower = radius - 1;
  int upper = lower + 1;
  if (upper > 7)
    upper = 7;
  if (lower < 1)
    lower = 1;
  const int first = (7 - upper) * 4;
  float blend = 1.0f - (float(radius) - DAT_146732e50);
  if (blend == 0.0f)
    blend = 1.0f;
  const ptrdiff_t& upperIndex = upper;
  const float dx = 1.0f / widthF;
  const float dy = 1.0f / heightF;

  // The shader reads one offset and one interpolated weight per tap.
  for (int i = 0; i < 15; ++i) {
    const float offset = float(i) - 7.0f;
    DAT_146732e60[4 * i + 0] = offset * dx;
    DAT_146732e60[4 * i + 1] = 0.0f;
    DAT_146732e60[4 * i + 2] =
        DAT_1438ca590[lower - 1][i * 4 + 2] +
        (DAT_1438ca590[upperIndex - 1][i * 4 + 2] - DAT_1438ca590[lower - 1][i * 4 + 2]) * blend;
    DAT_146732f50[4 * i + 0] = 0.0f;
    DAT_146732f50[4 * i + 1] = offset * dy;
    const float& lowerWeight = DAT_1438ca590[lower - 1][i * 4 + 2];
    const float& upperWeight = DAT_1438ca590[upperIndex - 1][i * 4 + 2];
    DAT_146732f50[4 * i + 2] =
        lowerWeight + (upperWeight - lowerWeight) * blend;
  }

  ImageSpaceShaderParam* vertical = effectParamList.data[0];
  if (hasExtraParameter) {
    vertical->SetBlurClearMode();
    vertical->SetPixelConstant(compute ? 1 : 0, DAT_1438ca588, DAT_1438ca58c, 0.0f, 0.0f);
    if (!compute)
      vertical->SetPixelConstant(1, 0.0f, dy, 0.0f, 0.0f);
    vertical->SetPixelConstant((compute ? 1 : 0) + 2, DAT_146732f50 + first, (2 * upper + 1) * (4 * sizeof(float)));
  } else {
    vertical->SetBlurClearMode();
    if (!compute)
      vertical->SetPixelConstant(0, 0.0f, dy, 0.0f, 0.0f);
    vertical->SetPixelConstant((compute ? 1 : 0) + 1, DAT_146732f50 + first, (2 * upper + 1) * (4 * sizeof(float)));
  }
  if (compute)
    vertical->SetPixelConstant(0, widthF, heightF, dx, dy);

  ImageSpaceShaderParam* horizontal = effectParamList.data[1];
  horizontal->SetBlurClearMode();
  if (!compute)
    horizontal->SetPixelConstant(0, dx, 0.0f, 0.0f, 0.0f);
  horizontal->SetPixelConstant((compute ? 1 : 0) + 1, DAT_146732e60 + first, (2 * upper + 1) * (4 * sizeof(float)));
  if (compute) {
    horizontal->SetPixelConstant(0, widthF, heightF, dx, dy);
    const int heightNow = height;
    horizontal->groupsX = width / 480 + (width % 480 != 0);
    horizontal->groupsY = heightNow;
    ImageSpaceShaderParam* firstPass = effectParamList.data[0];
    const int groupsY = height / 270 + (height % 270 != 0);
    firstPass->groupsX = width;
    firstPass->groupsY = groupsY;
  }
  return false;
}
}   // namespace f4m_142897b10
