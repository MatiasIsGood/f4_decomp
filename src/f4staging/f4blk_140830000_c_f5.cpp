// src/f4staging/f4blk_140830000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include "TESObjectREFR.h"

// @f4 0x14083c460
namespace f4m_14083c460 {
class BGSCameraPath;
class BGSCameraShot;
class BSFaceGenAnimationData;
class ImageSpaceModifierInstanceForm;
class NiNode;
class TESQuest;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &arPointer) {
        if (arPointer.m_pObject)
            arPointer.m_pObject->IncRefCount();
        m_pObject = arPointer.m_pObject;
    }
    NiPointer(const ObjectRefHandle &aHandle);
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    __forceinline NiPointer &operator=(const NiPointer &arPointer) {
        if (m_pObject != arPointer.m_pObject) {
            T *pold = m_pObject;
            if (arPointer.m_pObject)
                arPointer.m_pObject->IncRefCount();
            m_pObject = arPointer.m_pObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    __forceinline NiPointer &operator=(T *apObject) {
        if (m_pObject != apObject) {
            T *pold = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup takes just the handle and output reference.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = nullptr;
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T> inline NiPointer<T>::NiPointer(const ObjectRefHandle &aHandle) : m_pObject(0) {
    FUN_14000ac90(aHandle, *this);
}

extern const ObjectRefHandle DAT_1438cce04;

class TESQuest {
  public:
    ObjectRefHandle GetAliasedRef(unsigned int aiAliasID) const;
};

class BGSScene {
  public:
    ObjectRefHandle GetLastSpeaker();
    ObjectRefHandle GetLastTarget();
    const BSTArray<unsigned int, BSTArrayHeapAllocator> &GetActors() const;
    char sceneData[0xa8];
    TESQuest *pParentQuest;
};

class BSFaceGenAnimationData {
  public:
    enum LIP_SYNC_STATE { LIP_SYNC_PLAYING = 1 };
    char animationData[0x2e0];
    LIP_SYNC_STATE ucLipSynchState;
};

// GetFaceAnimationData takes the process as its receiver and the actor by reference.
extern BSFaceGenAnimationData *FUN_140e703c0(AIProcess *self, Actor &arActor);

class MenuTopicManager {
  public:
    ObjectRefHandle GetSpeaker() const { return hSpeaker; }
    char eventInterfaces[0x14];
    ObjectRefHandle hSpeaker;
    char topicState[0x34];
    bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV, bLeaveMenuOpen, bShowhelpbutton;
    bool bNeedEnterDialogueAction, bAllowInput;
};
extern MenuTopicManager *DAT_1458ceb30;

class PlayerCharacter : public Actor {
  public:
    void StartDialogueRotation(TESObjectREFR *apRef, bool abForce);
};
extern PlayerCharacter *DAT_145aa4388;
extern ObjectRefHandle DAT_145aa4390;
extern TESObjectREFR *DAT_1459d6fd0;

extern Setting DAT_14374d200;
extern Setting DAT_14374d350;
extern Setting DAT_14374d368;
extern float DAT_14374d164;
extern float DAT_145b5b6d4;

static inline bool ArrayEmpty(const BSTArray<unsigned int, BSTArrayHeapAllocator> &arArray) {
    return arArray.size == 0;
}
static __forceinline const unsigned int *
ArrayBegin(const BSTArray<unsigned int, BSTArrayHeapAllocator> &arArray) {
    return ArrayEmpty(arArray) ? 0 : static_cast<const unsigned int *>(arArray.data);
}
static __forceinline const unsigned int *ArrayEnd(const BSTArray<unsigned int, BSTArrayHeapAllocator> &arArray) {
    return ArrayEmpty(arArray) ? 0 : static_cast<const unsigned int *>(arArray.data) + arArray.size;
}

class ThirdPersonState {
  public:
    virtual ~ThirdPersonState();
    char thirdPersonData[0x130];
};

class DialogueCameraState : public ThirdPersonState {
  protected:
    void UpdateActorsAndAction(BGSScene *apScene);

  public:
    float fCameraTimer;
    float fCameraMinTimer;
    void *pCameraList;
    BGSCameraShot *pCamera;
    BGSCameraShot *pLastCameraA[4];
    ImageSpaceModifierInstanceForm *pImagespaceMod;
    NiPointer<Actor> spDialoguePlayer;
    NiPointer<TESObjectREFR> spDialogueTarget;
    NiPointer<TESObjectREFR> spDialogueSpeaker;
    NiPointer<TESObjectREFR> spDialogueListener;
    NiPointer<TESObjectREFR> spDialoguePrimary;
    NiPointer<TESObjectREFR> spDialogueEventCamRef;
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;
    NiNode *spDialogueMidLookAt;
    NiNode *spDialogueMidGround;
    float fPlaybackTimer;
    float fNextSceneTimer;
    BGSCameraPath *pCameraPath;
    int eDialogueCameraAction;
    int eDialogueNewCameraAction;
    float fDialoguePathMaxTime;
    BGSCameraPath *pForceCameraPath;
    int eCameraZoom;
    unsigned int uiShootActionsAvailable;
    unsigned int uiShootActionsPlayed;
    NiPoint3 CamRotation;
    NiPoint3 CamTranslation;
    NiPoint3 PlayerStartingPos;
    bool bPlayerControlsReenabled;
    bool bPlayOpening;
    bool bChangedSpeakerAndListener;
    bool bEnteredFrom1stP;
    bool bAllow1stP;
    bool bPlayingEventCam;
};

// src: PC_PDB_2019 0x14083c460
void DialogueCameraState::UpdateActorsAndAction(BGSScene *apScene) {
    NiPointer<TESObjectREFR> spspeaker = ObjectRefHandle(DAT_1438cce04);
    NiPointer<TESObjectREFR> splistener = ObjectRefHandle(DAT_1438cce04);
    bool bspeakerChanged = false;
    bool blistenerChanged = false;

    if (DAT_1458ceb30->bAllowInput)
        spspeaker = NiPointer<TESObjectREFR>(DAT_1458ceb30->GetSpeaker());
    else
        spspeaker = NiPointer<TESObjectREFR>(apScene->GetLastSpeaker());

    if (!spspeaker)
        return;

    if (spspeaker != spDialogueSpeaker) {
        bspeakerChanged = true;
        spDialogueSpeaker = spspeaker;
    }

    splistener = NiPointer<TESObjectREFR>(apScene->GetLastTarget());

    if (splistener == spspeaker) {
        if (spspeaker == DAT_1459d6fd0)
            splistener = spDialogueTarget.m_pObject;
        else
            splistener = DAT_145aa4388;
    }

    if (DAT_14374d200.uValue.b && spspeaker != DAT_1459d6fd0 && splistener && splistener != DAT_1459d6fd0)
        splistener = DAT_145aa4388;

    if (splistener) {
        if (splistener != spDialogueListener && splistener != spspeaker) {
            blistenerChanged = true;
            spDialogueListener = splistener;
        }
    } else {
        TESObjectREFR *plistener = spDialogueListener;
        if (plistener && plistener != spspeaker) {
            splistener = plistener;
        } else {
            splistener = DAT_145aa4388;
            spDialogueListener = splistener;
        }
    }

    bool bswapped = false;
    bool bwait = false;
    if (splistener && spspeaker != DAT_1459d6fd0 && DAT_1458ceb30->bMenuOpen) {
        Actor *pactor = spspeaker->cFormType == 0x41 ? static_cast<Actor *>(spspeaker.m_pObject) : 0;
        if (pactor && pactor->pCurrentProcess) {
            BSFaceGenAnimationData *pfaceData = FUN_140e703c0(pactor->pCurrentProcess, *pactor);
            if (pfaceData) {
                if (pfaceData->ucLipSynchState != BSFaceGenAnimationData::LIP_SYNC_PLAYING)
                    bwait = true;
            } else if (pactor->fVoiceTimer == -1.0f) {
                bwait = true;
            }
        }
    }

    if (bwait) {
        if (DAT_14374d164 != -1.0f) {
            if (DAT_14374d164 > 0.0f)
                DAT_14374d164 -= DAT_145b5b6d4;
            if (DAT_14374d164 <= 0.0f) {
                if (splistener != DAT_145aa4388) {
                    splistener = DAT_145aa4388;
                    if (spDialoguePrimary != DAT_145aa4388) {
                        spDialoguePrimary = splistener.m_pObject;
                        bChangedSpeakerAndListener = true;
                    }
                }
                NiPointer<TESObjectREFR> sptemp(spspeaker);
                spspeaker = splistener;
                splistener = sptemp;
                spDialogueSpeaker = spspeaker;
                spDialogueListener = splistener;
                bspeakerChanged = true;
                blistenerChanged = true;
                DAT_14374d164 = 0.0f;
                bswapped = true;
            }
        } else {
            DAT_14374d164 = DAT_14374d350.uValue.f;
            DAT_145aa4388->StartDialogueRotation(spspeaker, false);
        }
    } else {
        DAT_14374d164 = -1.0f;
    }

    if (bspeakerChanged || blistenerChanged) {
        bool bboth;
        if (splistener && splistener != DAT_1459d6fd0 && spspeaker && spspeaker != DAT_1459d6fd0) {
            bboth = true;
            const BSTArray<unsigned int, BSTArrayHeapAllocator> &rActors = apScene->GetActors();
            const unsigned int *pit = ArrayBegin(rActors);
            for (const unsigned int *pend = ArrayEnd(rActors); pit != pend; ++pit) {
                NiPointer<TESObjectREFR> spref(apScene->pParentQuest->GetAliasedRef(*pit));
                if (spref && (spref == spspeaker || spref == splistener)) {
                    if (spDialoguePrimary != spref) {
                        if (spref == spDialogueTarget) {
                            if (spref == splistener)
                                spDialogueTarget = spspeaker;
                            else
                                spDialogueTarget = splistener;
                        }
                        spDialoguePrimary = spref;
                    }
                    break;
                }
            }
            if (DAT_14374d368.uValue.b)
                bPlayOpening = false;
        } else {
            bboth = false;
            if (spDialoguePrimary != DAT_145aa4388)
                spDialoguePrimary = NiPointer<TESObjectREFR>(ObjectRefHandle(DAT_145aa4390));
        }

        if (spspeaker != DAT_1459d6fd0) {
            if ((bspeakerChanged || blistenerChanged) && !bPlayOpening) {
                if (bboth)
                    eDialogueNewCameraAction = (spDialoguePrimary != spspeaker) ? 2 : 1;
                else
                    eDialogueNewCameraAction = 2;
            }
        } else {
            eDialogueNewCameraAction = 1;
        }

        if (!bswapped && (bspeakerChanged || blistenerChanged) &&
            eDialogueCameraAction == eDialogueNewCameraAction && !bPlayOpening)
            bChangedSpeakerAndListener = true;
    }
}
}   // namespace f4m_14083c460
