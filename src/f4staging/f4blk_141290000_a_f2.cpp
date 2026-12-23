// src/f4staging/f4blk_141290000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14129ac20
namespace f4m_14129ac20 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float x,float y,float z) : x(x),y(y),z(z) {}
    NiPoint3 operator+(const NiPoint3& v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
};
class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3&, float&, float&, float) const;
};
struct LoadingPreviewState {
    unsigned char previewState[0x1b0];
    NiCamera* camera;
    float offsetX;
};
struct LoadingPreviewVerticalBounds {
    unsigned char previewState[0x1bc];
    float halfHeight, centerZ;
};
extern float DAT_1438083f0;
struct LoadingScreenTopEdge {
    const NiPoint3& origin;
    const LoadingPreviewVerticalBounds& bounds;
    LoadingPreviewState* const& preview;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(0, 0, offset + bounds.halfHeight + bounds.centerZ) + origin;
        float screenX = 0, screenY = 0;
        preview->camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenY >= DAT_1438083f0 ? int(screenY > DAT_1438083f0) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x14129ac20
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingScreenTopEdge& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace f4m_14129ac20

// @f4 0x14129ad90
namespace f4m_14129ad90 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float x,float y,float z) : x(x),y(y),z(z) {}
    NiPoint3 operator+(const NiPoint3& v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
};
class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3&, float&, float&, float) const;
};
struct LoadingPreviewState {
    unsigned char previewState[0x1b0];
    NiCamera* camera;
    float offsetX;
};
extern float DAT_1438083d8;
struct LoadingScreenLeftEdge {
    const NiPoint3& origin;
    const LoadingPreviewState& bounds;
    LoadingPreviewState* const& preview;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(offset - bounds.offsetX, 0, 0) + origin;
        float screenX = 0, screenY = 0;
        preview->camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenX >= DAT_1438083d8 ? int(screenX > DAT_1438083d8) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x14129ad90
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingScreenLeftEdge& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace f4m_14129ad90

// @f4 0x14129aef0
namespace f4m_14129aef0 {
extern float DAT_143808408;

class NiCamera
{
public:
    void WorldPtToScreenPtNoClip(const NiPoint3& arWorldPt, float& arOutX, float& arOutY, float afZeroTolerance = 1e-5f) const;
};

struct CameraData
{
    uint8_t unk00[0x1bc];
    float fOffset1BC;
    float fOffset1C0;
};

struct SceneNode
{
    uint8_t unk00[0x1b0];
    const NiCamera* pCamera;
};

struct SceneHolder
{
    const SceneNode* pNode;
};

struct LoadingEvalLambda
{
    const NiPoint3& rPosition;
    const CameraData& rCameraData;
    const SceneHolder& rScene;

    int operator()(float afValue) const
    {
        NiPoint3 kOffset = { 0.0f, 0.0f, (afValue - rCameraData.fOffset1BC) + rCameraData.fOffset1C0 };
        float fPz = kOffset.z + rPosition.z;
        float fPy = kOffset.y + rPosition.y;
        float fPx = kOffset.x + rPosition.x;
        float fX = 0.0f;
        float fY = 0.0f;
        NiPoint3 kPt;
        kPt.z = fPz;
        kPt.x = fPx;
        kPt.y = fPy;
        rScene.pNode->pCamera->WorldPtToScreenPtNoClip(kPt, fX, fY, 1e-5f);

        if (fY >= DAT_143808408)
            return (fY > DAT_143808408) ? 1 : 0;
        return -1;
    }
};

// src: PC_PDB_2019 0x14129aef0
float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingEvalLambda& arEval)
{
    while (aMax - aMin > aGranularity)
    {
        float fMid = (aMin + aMax) * 0.5f;
        int iCmp = arEval(fMid);
        if (iCmp < 0)
        {
            aMin = fMid;
        }
        else if (iCmp > 0)
        {
            aMax = fMid;
        }
        else
        {
            aMax = fMid;
            aMin = fMid;
        }
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace f4m_14129aef0
