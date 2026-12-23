// src/f4staging/f4blk_140fe0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"

// @f4 0x140feeb00
namespace f4m_140feeb00 {
// src: PC_PDB_2019 0x140feeb00
// bool VATSCameraContext::UseNextCamera() (Game/AI/Combat/VATS.cpp): moves on to the camera shot after the current one
// in the camera list; marks the camera path finished when there is none.

// src: PC_PDB_2019 (BGSCameraShot, reduced)
class BGSCameraShot
{
public:
    void FreeCamera();
};

class BGSCameraPath;

// src: PC_PDB_2019 (VATSCameraContext, fields this function uses)
class VATSCameraContext
{
public:
    bool UseNextCamera();

    BGSCameraPath* pForceCameraPath;                  // 00
    BGSCameraPath* pCameraPath;                       // 08
    BSSimpleList<BGSCameraShot*>* pCameraList;        // 10
    BGSCameraShot* pCamera;                           // 18
    void* pImagespaceMod;                             // 20
    void* pTransitionImagespaceMod;                   // 28
    int eCameraAction;                                // 30
    void* spCameraCommand;                            // 38
    void* spPreviousCommand;                          // 40
    float fCameraTimer;                               // 48
    float fCameraMinTimer;                            // 4c
    float fDynamicCamCutTime;                         // 50
    float fDynamicCamShotTimer;                       // 54
    float fDynamicCamActionTime;                      // 58
    float fDynamicCamIntroTime;                       // 5c
    float fDynamicCamOutroTime;                       // 60
    float fNextHitFrameSec;                           // 64
    bool bAdvanceCameraShot;                          // 68
    bool bHasFollowCamera;                            // 69
    bool bHasHitCamera;                               // 6a
    bool bDynamicCameraTimes;                         // 6b
    bool bCalculateHitFrame;                          // 6c
    bool bForce1stPerson;                             // 6d
    bool bCameraPathFinished;                         // 6e
};

bool VATSCameraContext::UseNextCamera()
{
    BGSCameraShot* pCurrent = pCamera;
    BSSimpleList<BGSCameraShot*>* pNode = pCameraList;
    if (pCurrent) {
        for (; pNode; pNode = pNode->m_pkNext) {
            if (pNode->m_item == pCurrent) {
                pNode = pNode->m_pkNext;
                break;
            }
        }
    }
    BGSCameraShot* pNextCamera = pNode ? pNode->m_item : 0;
    if (pNextCamera) {
        if (pCurrent)
            pCurrent->FreeCamera();
        fCameraTimer = 0.0f;
        fCameraMinTimer = 0.0f;
        fDynamicCamCutTime = -1.0f;
        fDynamicCamShotTimer = 0.0f;
        fDynamicCamActionTime = 0.0f;
        fDynamicCamIntroTime = 0.0f;
        fDynamicCamOutroTime = 0.0f;
        pCamera = pNextCamera;
    }
    bCameraPathFinished = pNextCamera == 0;
    return !bCameraPathFinished;
}
}   // namespace f4m_140feeb00
