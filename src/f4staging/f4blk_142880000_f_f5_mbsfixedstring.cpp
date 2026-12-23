// src/f4staging/f4blk_142880000_f_f5_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>

// @f4 0x14288f6f0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_14288f6f0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class NiColorA {
  public:
    float r, g, b, a;
};
class NiObjectNET : public NiRefObject {};
class BSTriShape : public NiObjectNET {};
class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {};
class ImageSpaceTexture {
    bool bForceAniso;
    void* pTexture;
    int iRenderTarget, iDepthBuffer, iStencilBuffer, iFilterMode, iClampMode;
    bool bAcquiredTarget;

  public:
    ImageSpaceTexture()
        : bForceAniso(false), pTexture(0), iRenderTarget(-1), iDepthBuffer(-1), iStencilBuffer(-1),
          iFilterMode(0), iClampMode(0), bAcquiredTarget(false) {}
    ~ImageSpaceTexture();
};
template <class T> struct EffectArray {
    void* allocator;
    T* data;
    unsigned short capacity, upperBound, size, growBy;
};
class ImageSpaceEffect {
  public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    bool bIsActive, bParamsChanged;
    EffectArray<ImageSpaceEffect*> pEffectList;
    EffectArray<ImageSpaceEffectParam*> pEffectParamList;
    unsigned char textureState[112];
};
class ImageSpaceEffectWaterDisplacement : public ImageSpaceEffect {
    NiPointer<BSTriShape> spPartialScreenTriShape;
    float fTime, fLastTime, fTimeBetweenRipples, fTimeFromLastRipple;
    float fTimeBetweenSimulations, fTimeFromLastSimulation;

  public:
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
};

extern void FUN_1428cd920(ImageSpaceTexture* self, int aiStencilBuffer);
extern void FUN_14282c460(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1,
                          float afVal2, float afVal3);
extern void FUN_1428cf2d0(ImageSpaceEffect* self, int aiIndex, class ImageSpaceTexture* apTex,
                          int aiFilterMode);
extern class BSTriShape*
FUN_141d26960(unsigned int auiNumTriangles, unsigned short* apIndices, unsigned int auiNumVertices,
              NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
              NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors,
              NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1,
              NiColorA* apLandscapeData2, float* apEyeData, bool aGeneratePositionData);
extern void FUN_141b97820(NiObjectNET* self, class BSFixedString&& amName);
extern void FUN_14282c3e0(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1,
                          float afVal2, float afVal3);
extern class ImageSpaceTexture& FUN_1428cded0(ImageSpaceTexture* self, class ImageSpaceTexture& aTex);
extern int FUN_1428cda60(ImageSpaceTexture const* self);

struct Pipeline {
    unsigned dirty;
    unsigned char otherState[0xa8];
    int stencilMode, stencilState, stencilReference;
};
struct RenderThread {
    unsigned char contextData[0x1b70];
    Pipeline pipeline;
};
extern __declspec(thread) RenderThread* DAT_146a8cb20;
extern RenderThread* DAT_1461ddc68;
extern float DAT_146721b9c, DAT_146732d60;
extern bool DAT_146732d68, DAT_146732d6a;
extern int DAT_146732d70, DAT_146732d74, DAT_146732d78;
extern NiPoint2 DAT_146732d88;
extern NiPoint2 *DAT_146732d90, *DAT_146732da8;
extern int DAT_146732da0, DAT_146732db8;
extern NiColorA DAT_146732dc0, DAT_146732dd0, DAT_146732de0, DAT_146732df0;

static inline void ResetStencil() {
    Pipeline& state = DAT_146a8cb20 ? DAT_146a8cb20->pipeline : DAT_1461ddc68->pipeline;
    if (state.stencilMode != 0 || state.stencilReference != 255) {
        state.dirty |= 4;
        state.stencilMode = 0;
        state.stencilReference = 255;
    }
}

// src: PC_PDB_2019 0x14288f6f0
void ImageSpaceEffectWaterDisplacement::Render(BSTriShape* apGeometry, ImageSpaceEffectParam*) {
    ResetStencil();
    // Q14: The enable check precedes the interval store. Both paths use a 25 ms step.
    if (DAT_146732d68)
        fTimeBetweenSimulations = 0.025f;
    else
        fTimeBetweenSimulations = 0.025f;
    fTime += DAT_146721b9c;
    fTimeFromLastRipple += fTime;

    ImageSpaceTexture psrc, pdst, pswap;
    FUN_1428cd920(&psrc, DAT_146732d74);
    FUN_1428cd920(&pdst, DAT_146732d78);
    if (DAT_146732d68) {
        ImageSpaceEffect* effect = pEffectList.data[1];
        ImageSpaceShaderParam* param = static_cast<ImageSpaceShaderParam*>(pEffectParamList.data[1]);
        FUN_14282c460(param, 0, fTime, 0, 0, 0);
        FUN_14282c460(param, 1, DAT_146732d60, 0, 0, 0);
        FUN_14282c460(param, 2, DAT_146732d88.x, DAT_146732d88.y, 0, 0);
        FUN_14282c460(param, 4, DAT_146732de0.r, DAT_146732de0.g, DAT_146732de0.b, DAT_146732de0.a);
        FUN_14282c460(param, 5, DAT_146732df0.r, DAT_146732df0.g, DAT_146732df0.b, DAT_146732df0.a);
        FUN_1428cf2d0(effect, 0, &pdst, 0);
        FUN_1428cf2d0(effect, 1, &psrc, 0);
        effect->Render(apGeometry, param);
    }
    if (DAT_146732d68) {
        DAT_146732d70 = 0;
        ImageSpaceEffect* effect = pEffectList.data[2];
        ImageSpaceShaderParam* param = static_cast<ImageSpaceShaderParam*>(pEffectParamList.data[2]);
        FUN_1428cf2d0(effect, 0, &pdst, 0);
        if (DAT_146732da0) {
            if (!spPartialScreenTriShape) {
                NiPoint3 pos[4] = {{0, 0.01f, 0}, {0, 0, 0}, {1, 0, 0}, {1, 0.01f, 0}};
                NiPoint2 texcoord[4] = {{0, 0}, {0, 1}, {1, 1}, {1, 0}};
                unsigned short pindices[6] = {0, 1, 2, 0, 2, 3};
                BSTriShape* shape =
                    FUN_141d26960(2, pindices, 4, pos, texcoord, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
                spPartialScreenTriShape = shape;
                BSTriShape* partialShape = spPartialScreenTriShape;
                FUN_141b97820(partialShape, BSFixedString("Partial Screen Trishape"));
            }
            for (int i = 0; i < DAT_146732da0; ++i) {
                const NiPoint2 &cur = DAT_146732d90[static_cast<unsigned>(i)],
                               &prev = DAT_146732da8[static_cast<unsigned>(i)];
                DAT_146732dc0.r = cur.x - prev.x;
                DAT_146732dd0.r = cur.y - prev.y;
                DAT_146732dc0.b = prev.x;
                NiPoint2 perp = {-DAT_146732dd0.r, DAT_146732dc0.r};
                float length = sqrtf(perp.x * perp.x + perp.y * perp.y);
                if (length > 0.000001f) {
                    float inv = 1.0f / length;
                    perp.x *= inv;
                    perp.y *= inv;
                } else {
                    perp.x = 0.0f;
                    perp.y = 0.0f;
                }
                DAT_146732dc0.g = perp.x;
                DAT_146732dd0.g = perp.y;
                DAT_146732dd0.b = prev.y;
                FUN_14282c3e0(param, 0, DAT_146732dc0.r, DAT_146732dc0.g, DAT_146732dc0.b,
                              DAT_146732dc0.a);
                FUN_14282c3e0(param, 1, DAT_146732dd0.r, DAT_146732dd0.g, DAT_146732dd0.b,
                              DAT_146732dd0.a);
                effect->Render(spPartialScreenTriShape, param);
                ++DAT_146732d70;
            }
            if (DAT_146732d90)
                DAT_146732da0 = 0;
            if (DAT_146732da8)
                DAT_146732db8 = 0;
        }
    }
    DAT_146732d6a = false;
    FUN_1428cded0(&pswap, psrc);
    FUN_1428cded0(&psrc, pdst);
    FUN_1428cded0(&pdst, pswap);
    while (fTime - fLastTime > fTimeBetweenSimulations) {
        fLastTime += fTimeBetweenSimulations;
        if (DAT_146732d68) {
            ImageSpaceEffect* effect = pEffectList.data[4];
            ImageSpaceShaderParam* param = static_cast<ImageSpaceShaderParam*>(pEffectParamList.data[4]);
            FUN_14282c460(param, 0, fTime, 0, 0, 0);
            FUN_14282c460(param, 1, DAT_146732d60, 0, 0, 0);
            FUN_14282c460(param, 2, DAT_146732d88.x, DAT_146732d88.y, 0, 0);
            FUN_14282c460(param, 4, DAT_146732de0.r, DAT_146732de0.g, DAT_146732de0.b, DAT_146732de0.a);
            FUN_14282c460(param, 5, DAT_146732df0.r, DAT_146732df0.g, DAT_146732df0.b, DAT_146732df0.a);
            FUN_1428cf2d0(effect, 0, &pdst, 0);
            FUN_1428cf2d0(effect, 1, &psrc, 1);
            effect->Render(apGeometry, param);
            DAT_146732d6a = true;
            FUN_1428cded0(&pswap, psrc);
            FUN_1428cded0(&psrc, pdst);
            FUN_1428cded0(&pdst, pswap);
        }
    }
    DAT_146732d74 = FUN_1428cda60(&psrc);
    DAT_146732d78 = FUN_1428cda60(&pdst);
    ResetStencil();
}
}   // namespace f4m_14288f6f0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
