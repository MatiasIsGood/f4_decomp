// src/f4staging/f4blk_1428d0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1428d0e10
namespace f4m_1428d0e10 {
template<class T> class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    T* pData;
    unsigned short usMaxSize, usSize, usESize, usGrowBy;
};
template<class T> class NiPointer { public: T* pObject; };
class BSTriShape;
class NiTexture;
class ImageSpaceEffect;
namespace BSGraphics { class Texture; }
struct ImageSpaceBaseData {
    float fHDRDataA[9];
    float fCinematicDataA[3];
    float fTintDataA[4];
    float fDOFDataA[6];
};
struct ImageSpaceModData { float fDataA[20]; };
class ImageSpaceData {
public:
    ImageSpaceBaseData kBaseData;
    ImageSpaceModData kModData;
    float fHighestTintAmount, fHighestFadeAmount;
};
class ImageSpaceLUTData {
public:
    BSFixedString pFilenameA[4];
    float fWeightA[4];
    NiPointer<NiTexture> spTextureA[4];
    BSGraphics::Texture* pTextureA[4];
};
class ImageSpaceManager {
public:
    int ScissorRect[4];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiPointer<BSTriShape> spScreenTriShape;
    NiPointer<BSTriShape> spScreenTriShapeColors;
    NiPointer<BSTriShape> spDynamicScreenTriShape;
    NiPointer<BSTriShape> spPartialScreenTriShape;
    bool bEnablePartialRender;
    int iMainTarget;
    float kRefractionTint[4];
    const ImageSpaceBaseData* pBaseData;
    const ImageSpaceBaseData* pOverRideBaseData;
    const ImageSpaceBaseData* pUnderwaterBaseData;
    ImageSpaceBaseData* pConsoleBaseData;
    ImageSpaceData kCurrentEOFData;
    ImageSpaceLUTData LUTData;
    ImageSpaceLUTData* pOverrideLUTData;
    float MotionBlurIntensity, MotionBlurMaxBlur;
    unsigned int ForceNoBokehDepthOfField;
    bool bIsReady, bSaveTarget, UseBokehDepthOfField;
};
class ImageSpaceEffectDepthOfField {
public:
    virtual bool IsActive() const;
};
extern bool DAT_1438c9c90;
extern bool DAT_1438c9814;
extern bool DAT_1438cb7e8;
extern unsigned int DAT_146721ccc;
extern ImageSpaceManager* DAT_1467220e8;

// src: PC_PDB_2019 0x1428d0e10
bool ImageSpaceEffectDepthOfField::IsActive() const {
    ImageSpaceManager* manager = DAT_1467220e8;
    if (DAT_1438c9c90 && manager->UseBokehDepthOfField &&
        manager->ForceNoBokehDepthOfField == 0 && DAT_1438c9814)
        return false;

    const bool inRange = DAT_146721ccc - 1 <= 1;
    const bool positive = 0.0f < manager->kCurrentEOFData.kModData.fDataA[13];
    const ImageSpaceBaseData* underwater = manager->pUnderwaterBaseData;
    const bool underwaterPositive = underwater ? 0.0f < underwater->fDOFDataA[0] : false;
    return (positive || underwaterPositive) && DAT_1438cb7e8 && !inRange;
}
}   // namespace f4m_1428d0e10

// @f4 0x1428d0e90
namespace f4m_1428d0e90 {
// Only the one field this function reads is known.
struct TimedState {
    uint8_t unknown_000[0x10c];
    float remaining;
};

extern TimedState* DAT_1467220e8;

// True while the value at +0x10c of the global state is above zero.
bool FUN_1428d0e90()
{
    return DAT_1467220e8->remaining > 0.0f;
}
}   // namespace f4m_1428d0e90
