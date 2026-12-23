// src/f4staging/f4blk_142890000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1428984e0
namespace f4m_1428984e0 {
struct Data
{
    uint8_t unknown000[0xe8];
    float unknown0e8;
};

extern bool DAT_146732e56;
extern Data* DAT_1467220e8;

bool FUN_1428984e0()
{
    if (DAT_146732e56 == 0)
    {
        if (DAT_1467220e8->unknown0e8 > 0.0f)
            return true;
    }
    return false;
}
}   // namespace f4m_1428984e0

// @f4 0x142898d30
namespace f4m_142898d30 {
struct RenderPassState {
  unsigned dirty;
  char modeData[0xc4];
  unsigned blendMode;
};
struct RenderContext {
  char renderer[0x1b70];
  RenderPassState state;
};
extern __declspec(thread) RenderContext *DAT_146a8cb20;
extern RenderContext *DAT_1461ddc68;
inline void SetBlendMode(unsigned mode) {
  RenderPassState &state = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
  if (state.blendMode != mode) {
    state.dirty |= 0x10;
    state.blendMode = mode;
  }
}
struct BlurControl {
  char effectData[0xe8];
  float radius;
};
extern BlurControl *DAT_1467220e8;
extern float DAT_146733040, DAT_146733044, DAT_146733048;
extern float DAT_1438487d0, DAT_1438487d4, DAT_1438487d8;
extern bool DAT_146732e54, DAT_146721b38, DAT_146732e57;
struct ImageSpaceEffect;
struct EffectMethods {
  void *first;
  void (*render)(ImageSpaceEffect *, void *, void *);
};
struct ImageSpaceEffect {
  EffectMethods *methods;
};
struct ImageSpaceEffectFullScreenBlur {
  struct Methods {
    void *base[5];
    void (*begin)(ImageSpaceEffectFullScreenBlur *, void *);
    void (*end)(ImageSpaceEffectFullScreenBlur *);
    void *resources[2];
    void (*prepare)(ImageSpaceEffectFullScreenBlur *, void *);
  } *methods;
  void *data[2];
  ImageSpaceEffect **effects;
  void *bindings[2];
  void **parameters;
  void FUN_1428ce4e0();
  void FUN_1428ce5d0();
  void FUN_1428ce670(unsigned);
  void draw(unsigned index, void *renderer, void *context) {
    FUN_1428ce670(index);
    methods->prepare(this,context);
    effects[index]->methods->render(effects[index],renderer,parameters[index]);
  }
  void Render(void *renderer, void *context);
};
// src: RTTI ImageSpaceEffectFullScreenBlur, render virtual
void ImageSpaceEffectFullScreenBlur::Render(void *renderer, void *context) {
  methods->begin(this,context);
  FUN_1428ce4e0();
  float radius = DAT_1467220e8->radius;
  unsigned selected = static_cast<unsigned>(ceilf(radius));
  if ((DAT_146733040 != DAT_1438487d0 || DAT_146733044 != DAT_1438487d4 ||
       DAT_146733048 != DAT_1438487d8) && DAT_146732e54 && DAT_146721b38)
    selected = selected < 2 ? 2 : selected;
  for (unsigned i=0; i<8; ++i) {
    if (i<1 || i==selected) {
      if (i==selected && DAT_146732e57)
        i+=9;
      draw(i,renderer,context);
    }
  }
  if (radius<1.0f) {
    draw(9,renderer,context);
    SetBlendMode(1);
  }
  draw(8,renderer,context);
  if (radius<1.0f)
    SetBlendMode(0);
  FUN_1428ce5d0();
  methods->end(this);
}
}   // namespace f4m_142898d30

// @f4 0x142898f80
namespace f4m_142898f80 {
// src: PC_PDB_2019 0x142898f80
// ImageSpaceEffectFullScreenBlur::UpdateParams: sets the texel sizes and blur amount for the two blur passes.

class ImageSpaceTexture
{
public:
    void GetDimensions(int& aiWidth, int& aiHeight) const;
};

class ImageSpaceShaderParam
{
public:
    void SetBlurClearMode();
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);
};

class ImageSpaceEffectParam
{
public:
    virtual ~ImageSpaceEffectParam();
};

template <class T>
struct PointerArray
{
    T** data;
    unsigned int capacity;
    unsigned int capacityPadding;
    unsigned int size;
    unsigned int sizePadding;
};

class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    void* effectFields[5];                             // +0x08
    PointerArray<ImageSpaceShaderParam> ShaderParams;  // +0x30
    PointerArray<ImageSpaceTexture> Textures;          // +0x48
};

class ImageSpaceEffectFullScreenBlur : public ImageSpaceEffect
{
public:
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);
};

// The image-space state whose full-screen blur strength drives the second pass.
struct ImageSpaceBlurState
{
    uint8_t stateData[0xe8];
    float fFullScreenBlur; // +0xe8
};

extern ImageSpaceBlurState* DAT_1467220e8;
// The blur buffer's scale relative to the screen, horizontally and vertically.
extern float DAT_143850cb8;
extern float DAT_143850cbc;
// The blur strength applied this frame.
extern float DAT_146732e50;

bool ImageSpaceEffectFullScreenBlur::UpdateParams(ImageSpaceEffectParam* apParam)
{
    int iwidth;
    int iheight;
    Textures.data[1]->GetDimensions(iwidth, iheight);
    float fwidth = static_cast<float>(iwidth);
    float fheight = static_cast<float>(iheight);
    ImageSpaceShaderParam* param = ShaderParams.data[0];
    param->SetBlurClearMode();
    param->SetPixelConstant(1, 1.0f / fwidth, 1.0f / fheight, 0.0f, 0.0f);
    param->SetPixelConstant(0, DAT_143850cb8, DAT_143850cbc, 2.0f / (static_cast<float>(iwidth) * DAT_143850cb8),
                            2.0f / (static_cast<float>(iheight) * DAT_143850cbc));

    Textures.data[0]->GetDimensions(iwidth, iheight);
    fwidth = static_cast<float>(iwidth);
    fheight = static_cast<float>(iheight);
    param = ShaderParams.data[8];
    param->SetBlurClearMode();
    float fblur = DAT_1467220e8->fFullScreenBlur;
    param->SetPixelConstant(1, 1.0f / fwidth, 1.0f / fheight, fblur < 1.0f ? fblur : 1.0f, 0.0f);
    param->SetPixelConstant(0, 1.0f / DAT_143850cb8, 1.0f / DAT_143850cbc, 0.0f, 0.0f);
    DAT_146732e50 = fblur;
    return false;
}
}   // namespace f4m_142898f80
