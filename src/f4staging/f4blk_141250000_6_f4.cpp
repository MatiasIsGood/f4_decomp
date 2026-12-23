// src/f4staging/f4blk_141250000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412564b0
namespace f4m_1412564b0 {
class TESCamera;
class NiAVObject;
extern const float DAT_143845b98[];
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
    BSInputEventUser() : bInputEventHandlingEnabled(true) {}
};
class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
    TESCamera& rCamera;
    unsigned int uiID;
    TESCameraState(TESCamera& camera, unsigned int id) : rCamera(camera), uiID(id) {}
};
struct CameraCollisionRig { CameraCollisionRig(); void* pData; };
struct CameraPoint3 {
    float x, y, z;
    CameraPoint3() {}
    CameraPoint3(const float* values) : x(values[0]), y(values[1]), z(values[2]) {}
};
struct SpringState {
    float x, y, fSpringConstant;
    SpringState() : x(0), y(0), fSpringConstant(1) {}
};
class VATSCameraState : public TESCameraState {
public:
    CameraCollisionRig CollisionRig;
    CameraPoint3 VATSRotation;
    CameraPoint3 VATSTranslation;
    NiAVObject* pPrevCamLocationObj;
    SpringState CollisionAdjustment;
    VATSCameraState(TESCamera& arCamera, unsigned int auiID);
};
// src: PC_PDB_2019 0x1412564b0
VATSCameraState::VATSCameraState(TESCamera& arCamera, unsigned int auiID)
    : TESCameraState(arCamera, auiID), VATSRotation(DAT_143845b98), pPrevCamLocationObj(0) {}
}   // namespace f4m_1412564b0
