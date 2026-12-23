// src/f4staging/f4blk_140830000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "TESObjectREFR.h"

// @f4 0x14083b040
namespace f4m_14083b040 {
// src: reasoned name. An object with a position at +0x200.
class PositionedObject {
public:
    void FUN_14083b040(NiPoint3* out) const;

    char unk000[0x200];
    NiPoint3 position;  // 200
};

// Copies the position out.
void PositionedObject::FUN_14083b040(NiPoint3* out) const
{
    *out = position;
}
}   // namespace f4m_14083b040

// @f4 0x14083b070
namespace f4m_14083b070 {
// src: reasoned name. The fields this function touches.
struct Record_14083b070 {
    char unk0[0x1f4];
    float x;  // 1f4
    float y;  // 1f8
    float z;  // 1fc
};

// src: reasoned name. Stores the three floats at +0x1f4.
void FUN_14083b070(Record_14083b070* record, float x, float y, float z)
{
    record->x = x;
    record->y = y;
    record->z = z;
}
}   // namespace f4m_14083b070

// @f4 0x14083b090
namespace f4m_14083b090 {
// src: reasoned name. An object whose position at +0x200 is set from a point.
class PositionedTarget {
public:
    void FUN_14083b090(const NiPoint3& point);

    char unk000[0x200];
    NiPoint3 position;  // 200
};

// Sets the position.
void PositionedTarget::FUN_14083b090(const NiPoint3& point)
{
    position = point;
}
}   // namespace f4m_14083b090

// @f4 0x14083b0c0
namespace f4m_14083b0c0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. An object holding a reference at +0x180.
struct ReferenceHolder180 {
    char unk000[0x180];
    HandleTargetReference* reference;  // 180
};

// src: reasoned name (an NiPointer<TESObjectREFR> assignment, written out). Takes a reference to the new object,
// stores it and drops the old one's reference.
void FUN_14083b0c0(ReferenceHolder180* holder, HandleTargetReference* const* source)
{
    HandleTargetReference* object = *source;
    HandleTargetReference* old = holder->reference;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->handleRef.handleRefCount);
        }
        holder->reference = object;
        if (old) {
            HandleRefObject* ref = &old->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_14083b0c0

// @f4 0x14083b110
namespace f4m_14083b110 {
// src: reasoned name. The fields this function touches.
struct Record_14083b110 {
    char unk0[0x219];
    bool flag;  // 219
};

extern bool DAT_14374d370;  // whether the flag may change

// src: reasoned name. Stores the flag at +0x219 while DAT_14374d370 allows it.
void FUN_14083b110(Record_14083b110* record, bool flag)
{
    if (DAT_14374d370) {
        record->flag = flag;
    }
}
}   // namespace f4m_14083b110

// @f4 0x14083b130
namespace f4m_14083b130 {
// src: reasoned name. An object with a uint8_t field at +0x21b.
struct FieldHolder_u8_21b {
    char unk00[0x21b];
    uint8_t field;  // 21b
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void FUN_14083b130(FieldHolder_u8_21b* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace f4m_14083b130

// @f4 0x14083b140
namespace f4m_14083b140 {
// src: reasoned name. An object with a uint8_t field at +0x21c.
struct FieldHolder_u8_21c {
    char unk00[0x21c];
    uint8_t field;  // 21c
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void FUN_14083b140(FieldHolder_u8_21c* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace f4m_14083b140

// @f4 0x14083b150
namespace f4m_14083b150 {
class BGSScene;

class BGSCameraShot
{
public:
    char pad00[0x60];
    int eCameraAction;          // 0x60
};

class TESObjectREFR;

class DialogueManager
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual BGSScene* GetCurrentScene();    // 0x2e0

    char pad08[0xd70 - 8];
    BGSScene* pDefaultScene;    // 0xd70
};

extern DialogueManager* DAT_145aa4388;

class DialogueCameraState
{
public:
    void PlayEventCamera(BSSimpleList<BGSCameraShot*>* apCameraList, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);
    void PlayEventCamera(BGSCameraShot* apCameraShot, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);
    char pad00[0x1d4];
    int eDialogueNewCameraAction;   // 0x1d4

protected:
    void UpdateActorsAndAction(BGSScene* apScene);
};

// src: PC_PDB_2019 0x14083b150
void DialogueCameraState::PlayEventCamera(BSSimpleList<BGSCameraShot*>* apCameraList, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef)
{
    DialogueManager* pManager = DAT_145aa4388;
    BGSScene* pScene = pManager->GetCurrentScene() ? pManager->GetCurrentScene() : pManager->pDefaultScene;
    if (pScene)
    {
        UpdateActorsAndAction(pScene);
        for (BSSimpleList<BGSCameraShot*>* node = apCameraList; node; node = node->m_pkNext)
        {
            if (node->m_item->eCameraAction == eDialogueNewCameraAction)
            {
                PlayEventCamera(node->m_item, apLocationRef, apTargetRef);
                break;
            }
        }
    }
}
}   // namespace f4m_14083b150

// @f4 0x14083b210
namespace f4m_14083b210 {
// src: PC_PDB_2019 0x14083b210
// The dialogue camera state starts playing an event camera: it takes the shot,
// remembers the location and target references it plays at, and resets the
// per-shot state.

// Private stand-ins until include/ has these types (Q5).
class TESForm
{
public:
    virtual void Unused00();
    virtual void Unused08();

    uint8_t aucUnk10[0x18];     // 0x10
};

// The engine's reference-counted base for references.
class BSHandleRefObject
{
public:
    virtual void Unused00();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;      // 0x08
};

// A counted pointer to a reference.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* pPrevious = m_pObject;
        if (pPrevious != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class TESModel
{
public:
    uint8_t aucUnk00[0x30];
};

class TESImageSpaceModifiableForm
{
public:
    uint8_t aucUnk00[0x10];
};

class BGSCameraShot : public TESForm, public TESModel, public TESImageSpaceModifiableForm
{
public:
    // The per-shot tuning data the shot carries.
    struct CAMERA_SHOT_DATA
    {
        int iCameraAction;      // 0x00
    };

    void FreeCamera();

    CAMERA_SHOT_DATA Data;      // 0x60
};

class ImageSpaceModifierInstanceForm;
class Actor;
class NiNode;
class BGSCameraPath;

class ThirdPersonState
{
public:
    uint8_t aucUnk00[0x138];
};

// src: PC_PDB_2019 (DialogueCameraState)
class DialogueCameraState : public ThirdPersonState
{
public:
    void PlayEventCamera(BGSCameraShot* apCamera, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);

    float fCameraTimer;                                         // 0x138
    float fCameraMinTimer;                                      // 0x13C
    BSSimpleList<BGSCameraShot*>* pCameraList;                  // 0x140
    BGSCameraShot* pCamera;                                     // 0x148
    BGSCameraShot* pLastCameraA[4];                             // 0x150
    ImageSpaceModifierInstanceForm* pImagespaceMod;             // 0x170
    NiPointer<Actor> spDialoguePlayer;                          // 0x178
    NiPointer<TESObjectREFR> spDialogueTarget;                  // 0x180
    NiPointer<TESObjectREFR> spDialogueSpeaker;                 // 0x188
    NiPointer<TESObjectREFR> spDialogueListener;                // 0x190
    NiPointer<TESObjectREFR> spDialoguePrimary;                 // 0x198
    NiPointer<TESObjectREFR> spDialogueEventCamRef;             // 0x1A0
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;       // 0x1A8
    NiPointer<NiNode> spDialogueMidLookAt;                      // 0x1B0
    NiPointer<NiNode> spDialogueMidGround;                      // 0x1B8
    float fPlaybackTimer;                                       // 0x1C0
    float fNextSceneTimer;                                      // 0x1C4
    BGSCameraPath* pCameraPath;                                 // 0x1C8
    int eDialogueCameraAction;                                  // 0x1D0
    int eDialogueNewCameraAction;                               // 0x1D4
    float fDialoguePathMaxTime;                                 // 0x1D8
    BGSCameraPath* pForceCameraPath;                            // 0x1E0
    int eCameraZoom;                                            // 0x1E8
    unsigned int uiShootActionsAvailable;                       // 0x1EC
    unsigned int uiShootActionsPlayed;                          // 0x1F0
    NiPoint3 CamRotation;                                       // 0x1F4
    NiPoint3 CamTranslation;                                    // 0x200
    NiPoint3 PlayerStartingPos;                                 // 0x20C
    bool bPlayerControlsReenabled;                              // 0x218
    bool bPlayOpening;                                          // 0x219
    bool bChangedSpeakerAndListener;                            // 0x21A
    bool bEnteredFrom1stP;                                      // 0x21B
    bool bAllow1stP;                                            // 0x21C
    bool bPlayingEventCam;                                      // 0x21D
};

void DialogueCameraState::PlayEventCamera(BGSCameraShot* apCamera, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef)
{
    spDialogueEventCamRef = apLocationRef;
    spDialogueEventCamTargetRef = apTargetRef;

    if (pCamera)
        pCamera->FreeCamera();

    pCamera = apCamera;
    fCameraTimer = 0.0f;
    fCameraMinTimer = 0.0f;
    pCameraPath = NULL;
    pCameraList = NULL;

    eDialogueCameraAction = eDialogueNewCameraAction = apCamera->Data.iCameraAction;
    bChangedSpeakerAndListener = false;
}
}   // namespace f4m_14083b210

// @f4 0x14083b310
namespace f4m_14083b310 {
extern unsigned char DAT_145a59161;
void FUN_14083bee0();

void FUN_14083b310()
{
    if (DAT_145a59161 != 0)
    {
        FUN_14083bee0();
        DAT_145a59161 = 0;
    }
}
}   // namespace f4m_14083b310

// @f4 0x14083b340
namespace f4m_14083b340 {
struct ParentedRecord_14058cb40;
char* ParentedRecord_GetRootBlock_14058cb40(ParentedRecord_14058cb40* record) throw();

struct ParentedRecord_14058cb40
{
    char pad00[0xa8];
    void* table;        // 0xa8
};

int FUN_1405dd160(void* table, uint32_t key) throw();
void FUN_14058e5b0(ParentedRecord_14058cb40* record, uint32_t index) throw();

class Manager_14083b340
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual ParentedRecord_14058cb40* GetCurrent();

    char pad08[0xd70 - 0x08];
    ParentedRecord_14058cb40* fallback;     // 0xd70
};

void FUN_1402c2610(ParentedRecord_14058cb40* record, Manager_14083b340* manager) throw();

extern Manager_14083b340* DAT_145aa4388;

struct Target_14083b340
{
    char pad000[0x13c];
    uint32_t value;         // 0x13c
    char pad140[0x21a - 0x140];
    uint8_t dirty;          // 0x21a
};


void FUN_14083b340(Target_14083b340* self, uint32_t key) throw()
{
    Manager_14083b340* manager = DAT_145aa4388;
    ParentedRecord_14058cb40* record;
    if (manager->GetCurrent())
        record = manager->GetCurrent();
    else
        record = manager->fallback;
    if (record) {
        uint32_t id = (uint32_t)-1;
        if (key)
            id = FUN_1405dd160(record->table, key);
        if (id == (uint32_t)-1)
            FUN_14058e5b0(record, **(uint32_t**)ParentedRecord_GetRootBlock_14058cb40(record));
        else
            FUN_14058e5b0(record, id);
        FUN_1402c2610(record, DAT_145aa4388);
    }
    self->value = 0;
    self->dirty = 1;
}
}   // namespace f4m_14083b340

// @f4 0x14083b3f0
namespace f4m_14083b3f0 {
// Forward declarations (not in shared headers yet, flagged Q5)
struct BGSSaveGameBuffer;
struct ThirdPersonState;

// Callees
void FUN_141252820(ThirdPersonState *pState, BGSSaveGameBuffer *pBuffer);  // ThirdPersonState::SaveGame
void FUN_140d0a110(BGSSaveGameBuffer *pBuffer, unsigned int newPosition);   // BGSSaveGameBuffer::ExpandBuffer

// Globals
extern unsigned int DAT_14374d160;  // anonymous namespace::iInputLayerID

// BGSSaveGameBuffer layout (offsets from disassembly)
struct BGSSaveGameBuffer {
    char pad_0[8];              // +0x00
    void *pBuffer;              // +0x08
    unsigned int iBufferSize;   // +0x10
    unsigned int iBufferPosition; // +0x14
};

// DialogueCameraState::SaveGame  // src: PDB 1.10.155
void __fastcall FUN_14083b3f0(void *pDialogueCameraState, BGSSaveGameBuffer *pBuffer)
{
    FUN_141252820((ThirdPersonState *)pDialogueCameraState, pBuffer);

    unsigned int iInputLayerID = DAT_14374d160;
    unsigned int newPosition = pBuffer->iBufferPosition + 4;

    if (newPosition > pBuffer->iBufferSize) {
        FUN_140d0a110(pBuffer, newPosition);
    }

    ((unsigned int *)((char *)pBuffer->pBuffer + pBuffer->iBufferPosition))[0] = iInputLayerID;
    pBuffer->iBufferPosition = newPosition;
}
}   // namespace f4m_14083b3f0

// @f4 0x14083b450
namespace f4m_14083b450 {
extern "C" void FUN_1412529a0(void* self);
extern "C" void FUN_140d06e20(void* self, void* a, uint32_t b, uint32_t c);
extern "C" char DAT_14374d160;

struct Cls_14083b450 {
    void* vtable;
};

extern "C" void FUN_14083b450(Cls_14083b450* self, Cls_14083b450* arg)
{
    FUN_1412529a0(self);
    void** vtbl = *reinterpret_cast<void***>(arg);
    typedef uint8_t (*Fn)(void*);
    uint8_t result = reinterpret_cast<Fn>(vtbl[1])(arg);
    if (result >= 0x26) {
        FUN_140d06e20(arg, &DAT_14374d160, 4, 4);
    }
}
}   // namespace f4m_14083b450

// @f4 0x14083b4a0
namespace f4m_14083b4a0 {
// src: reasoned name. An object torn down in two steps.
class TwoStepObject {
public:
    void FUN_141252a90();  // first step
    void FUN_14083bee0();  // second step
    void FUN_14083b4a0();
};

// Runs both steps.
void TwoStepObject::FUN_14083b4a0()
{
    FUN_141252a90();
    FUN_14083bee0();
}
}   // namespace f4m_14083b4a0

// @f4 0x14083b4d0
namespace f4m_14083b4d0 {
class NiAVObject;
class BSFixedString;
class TESObjectREFR;
class Actor;
struct ReferenceMethods {
  void *referenceMethods[139];
  NiAVObject *(*get3D)(TESObjectREFR *, bool);
};
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char formState[0x12];
  unsigned char formType;
  Actor *asActor() {
    return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0;
  }
};
enum BodyPart { Torso, Head1, Eye, LookAt, FlyGrab, Head2 };
extern NiAVObject *FUN_140ca5ac0(const Actor &arActor, const BodyPart &arePart,
                                 bool abCheckFirst, bool abTarget);
extern NiAVObject *FUN_141c93980(NiAVObject *apScene,
                                 const BSFixedString &aName,
                                 bool bTestScenegraph, bool abDefer);
extern BSFixedString DAT_1458d53f0;
class BGSCameraShot {
public:
  char shotForm[0x64];
  int locationMode, targetMode;
};
extern void FUN_1404a3530(BGSCameraShot *, NiAVObject *);
extern void FUN_1404a3c50(BGSCameraShot *, TESObjectREFR *);
extern void FUN_1404a38a0(BGSCameraShot *, NiAVObject *);
extern void FUN_1404a3e50(BGSCameraShot *, TESObjectREFR *);
class DialogueCameraState {
protected:
  void SetCameraLocationAndTarget(BGSCameraShot *, TESObjectREFR *,
                                  TESObjectREFR *);
};
// src: PC_PDB_2019 0x14083b4d0
void DialogueCameraState::SetCameraLocationAndTarget(
    BGSCameraShot *apCamera, TESObjectREFR *apLocationRef,
    TESObjectREFR *apTargetRef) {
  NiAVObject *location =
      apLocationRef ? apLocationRef->methods->get3D(apLocationRef, false) : 0;
  NiAVObject *locationTorso = 0, *locationHead = 0;
  if (location && apLocationRef) {
    Actor *actor = apLocationRef->asActor();
    if (actor) {
      locationTorso = FUN_140ca5ac0(*actor, Torso, false, true);
      locationHead = FUN_140ca5ac0(*actor, Head1, false, true);
    }
  }
  NiAVObject *target =
      apTargetRef ? apTargetRef->methods->get3D(apTargetRef, false) : 0;
  NiAVObject *targetTorso = 0, *targetHead = 0;
  if (target) {
    Actor *actor = apTargetRef ? apTargetRef->asActor() : 0;
    if (actor) {
      targetTorso = FUN_140ca5ac0(*actor, Torso, false, true);
      targetHead = FUN_140ca5ac0(*actor, Head1, false, true);
      if (!targetHead)
        targetHead = FUN_140ca5ac0(*actor, Eye, false, true);
      if (!targetHead)
        targetHead = FUN_140ca5ac0(*actor, Head2, false, true);
      if (!targetHead)
        targetHead = FUN_140ca5ac0(*actor, LookAt, false, true);
      if (!targetHead)
        targetHead = targetTorso;
    } else {
      targetHead = targetTorso =
          FUN_141c93980(target, DAT_1458d53f0, true, true);
    }
  }
  switch (apCamera->locationMode) {
  case 0:
    if (locationTorso)
      FUN_1404a3530(apCamera, locationTorso);
    else if (location)
      FUN_1404a3530(apCamera, location);
    else
      FUN_1404a3c50(apCamera, apLocationRef);
    break;
  case 2:
    if (targetTorso)
      FUN_1404a3530(apCamera, targetTorso);
    else if (target)
      FUN_1404a3530(apCamera, target);
    else if (locationHead)
      FUN_1404a3530(apCamera, locationHead);
    else if (location)
      FUN_1404a3530(apCamera, location);
    else
      FUN_1404a3c50(apCamera, apLocationRef);
    break;
  }
  switch (apCamera->targetMode) {
  case 0:
    if (locationHead)
      FUN_1404a38a0(apCamera, locationHead);
    else if (location)
      FUN_1404a38a0(apCamera, location);
    else
      FUN_1404a3c50(apCamera, apLocationRef);
    break;
  case 2:
    if (targetHead)
      FUN_1404a38a0(apCamera, targetHead);
    else if (target)
      FUN_1404a38a0(apCamera, target);
    else if (apTargetRef)
      FUN_1404a3e50(apCamera, apTargetRef);
    else
      FUN_1404a3e50(apCamera, apLocationRef);
    break;
  }
}
}   // namespace f4m_14083b4d0

// @f4 0x14083b800
namespace f4m_14083b800 {
class TESObjectREFR;
class TESConditionItem;

class TESCondition {
public:
    bool IsTrue(TESObjectREFR* subject, TESObjectREFR* target) const;

    TESConditionItem* head;
};

enum CameraAction : int32_t {};

class BGSCameraShot {
public:
    bool IsInitialized() const;
    void FreeCamera();

    enum FlagBit {
        kForceFirstPerson = 3
    };

    uint8_t formFields[0x60];
    CameraAction action;
    uint8_t shotFields[0x8];
    uint32_t flags;
    uint8_t timingFields[0x10];
    float minimumDuration;
    uint8_t cameraFields[0x1c];
    TESCondition conditions;
};

typedef BSSimpleList<BGSCameraShot*> CameraShotList;

class BGSCameraPath {
public:
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR* subject, TESObjectREFR* target);

    uint8_t formFields[0x20];
    TESCondition conditions;
    CameraShotList shots;
};

class PlayerCamera {
public:
    void Force1stPerson();
};

extern PlayerCamera* DAT_1458ceb28;
extern BGSCameraPath* DAT_1459dbbc8;
extern bool DAT_14374d398;

class DialogueCameraState {
protected:
    bool UseNextCamera();
    bool FindNewCameraList();

private:
    void ClearCameraPathFields()
    {
        currentShot = nullptr;
        shotTimeRemaining = 0.0f;
        minimumTimeRemaining = 0.0f;
        cameraPath = nullptr;
        cameraList = nullptr;
    }

    uint8_t thirdPersonState[0x138];
    float shotTimeRemaining;
    float minimumTimeRemaining;
    CameraShotList* cameraList;
    BGSCameraShot* currentShot;
    BGSCameraShot* previousShots[4];
    uint8_t cameraTargetFields[0x10];
    TESObjectREFR* conditionTarget;
    uint8_t participantFields[0x10];
    TESObjectREFR* conditionSubject;
    uint8_t dialogueFields[0x28];
    BGSCameraPath* cameraPath;
    CameraAction previousAction;
    CameraAction action;
};

// src: shared symbol map
bool DialogueCameraState::UseNextCamera()
{
    const TESCondition* pathConditions = cameraPath ? &cameraPath->conditions : nullptr;
    if (pathConditions && !pathConditions->IsTrue(conditionSubject, conditionTarget)) {
        FindNewCameraList();
    }

    CameraShotList* head = cameraList;
    const CameraAction shotAction = action;
    BGSCameraShot* lastShot = previousShots[shotAction];
    CameraShotList* entry = head;
    BGSCameraShot* nextShot = nullptr;
    bool switched = false;
    if (lastShot) {
        while (entry) {
            if (entry->m_item == lastShot) {
                entry = entry->m_pkNext;
                if (!entry) {
                    entry = head->m_pkNext;
                }
                if (entry) {
                    nextShot = entry->m_item;
                    if (nextShot && nextShot->action > shotAction) {
                        nextShot = nullptr;
                        entry = head;
                    }
                }
                goto skipUnavailableShots;
            }
            entry = entry->m_pkNext;
        }
        currentShot = nullptr;
    }

skipUnavailableShots:
    while (entry && nextShot &&
           (nextShot->action != action || !nextShot->conditions.IsTrue(conditionSubject, conditionTarget))) {
        entry = entry->m_pkNext;
        if (entry) {
            nextShot = entry->m_item;
        } else {
            entry = cameraList;
            nextShot = nullptr;
        }
    }

    if (!entry) {
        entry = cameraList;
    }
    if (entry) {
        BGSCameraShot* selectedShot;
        do {
            selectedShot = entry->m_item;
            if (selectedShot && selectedShot->action == action &&
                selectedShot->conditions.IsTrue(conditionSubject, conditionTarget)) {
                break;
            }
            entry = entry->m_pkNext;
            selectedShot = nullptr;
        } while (entry);

        if (selectedShot || (nextShot && nextShot->action == action)) {
            if (currentShot) {
                currentShot->FreeCamera();
                currentShot = nullptr;
            }
            currentShot = selectedShot ? selectedShot : nextShot;
            if (currentShot) {
                if (currentShot->minimumDuration > minimumTimeRemaining) {
                    minimumTimeRemaining = currentShot->minimumDuration;
                }
                const uint8_t shotFlags = static_cast<uint8_t>(currentShot->flags >> BGSCameraShot::kForceFirstPerson);
                if (shotFlags & 1) {
                    DAT_1458ceb28->Force1stPerson();
                }
            }
            switched = true;
        }
    } else if (currentShot && !currentShot->IsInitialized()) {
        currentShot->FreeCamera();
        currentShot = nullptr;
    }

    if (!currentShot || currentShot->action != action) {
        BGSCameraPath* defaultPath = DAT_1459dbbc8;
        BGSCameraPath* savedPath = cameraPath;
        CameraShotList* savedList = cameraList;
        if (currentShot) {
            currentShot->FreeCamera();
        }
        if (DAT_14374d398) {
            ClearCameraPathFields();
            if (!defaultPath) {
                goto rememberShot;
            }
            TESObjectREFR* target = conditionTarget;
            TESObjectREFR* subject = conditionSubject;
            DAT_14374d398 = false;
            cameraPath = defaultPath->GetCameraPathToPlay(subject, target);
            cameraList = &cameraPath->shots;
            if (UseNextCamera()) {
                currentShot->FreeCamera();
                cameraPath = savedPath;
                cameraList = savedList;
                switched = true;
            }
            DAT_14374d398 = true;
        } else {
            ClearCameraPathFields();
        }
    }

rememberShot:
    previousShots[action] = currentShot;
    return switched;
}
}   // namespace f4m_14083b800

// @f4 0x14083bb00
namespace f4m_14083bb00 {
class Actor;
class BGSCameraShot;
class ImageSpaceModifierInstanceForm;
class NiNode;
class TESObjectREFR;

// src: PC_PDB_2019 0x14083bb00
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }

private:
    T* object; // src: reasoned name for the stored pointer
};

// src: reasoned name for the path's embedded camera-shot list
class BGSCameraPath {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;

public:
    BSSimpleList<BGSCameraShot*> cameraShots;
};

// src: PC_PDB_2019 0x1404a21f0
class BGSCameraPathManager {
public:
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR* primary, TESObjectREFR* target, float& maxTime);
};

// src: PC_PDB_2019 0x14124a520
class PlayerCamera {
public:
    void Force3rdPerson();
};

// src: reasoned name for the player object consulted before switching the camera
class PlayerCharacter {
public:
    virtual void Unk_000();
    virtual void Unk_008();
    virtual void Unk_010();
    virtual void Unk_018();
    virtual void Unk_020();
    virtual void Unk_028();
    virtual void Unk_030();
    virtual void Unk_038();
    virtual void Unk_040();
    virtual void Unk_048();
    virtual void Unk_050();
    virtual void Unk_058();
    virtual void Unk_060();
    virtual void Unk_068();
    virtual void Unk_070();
    virtual void Unk_078();
    virtual void Unk_080();
    virtual void Unk_088();
    virtual void Unk_090();
    virtual void Unk_098();
    virtual void Unk_0A0();
    virtual void Unk_0A8();
    virtual void Unk_0B0();
    virtual void Unk_0B8();
    virtual void Unk_0C0();
    virtual void Unk_0C8();
    virtual void Unk_0D0();
    virtual void Unk_0D8();
    virtual void Unk_0E0();
    virtual void Unk_0E8();
    virtual void Unk_0F0();
    virtual void Unk_0F8();
    virtual void Unk_100();
    virtual void Unk_108();
    virtual void Unk_110();
    virtual void Unk_118();
    virtual void Unk_120();
    virtual void Unk_128();
    virtual void Unk_130();
    virtual void Unk_138();
    virtual void Unk_140();
    virtual void Unk_148();
    virtual void Unk_150();
    virtual void Unk_158();
    virtual void Unk_160();
    virtual void Unk_168();
    virtual void Unk_170();
    virtual void Unk_178();
    virtual void Unk_180();
    virtual void Unk_188();
    virtual void Unk_190();
    virtual void Unk_198();
    virtual void Unk_1A0();
    virtual void Unk_1A8();
    virtual void Unk_1B0();
    virtual void Unk_1B8();
    virtual void Unk_1C0();
    virtual void Unk_1C8();
    virtual void Unk_1D0();
    virtual void Unk_1D8();
    virtual void Unk_1E0();
    virtual void Unk_1E8();
    virtual void Unk_1F0();
    virtual void Unk_1F8();
    virtual void Unk_200();
    virtual void Unk_208();
    virtual void Unk_210();
    virtual void Unk_218();
    virtual void Unk_220();
    virtual void Unk_228();
    virtual void Unk_230();
    virtual void Unk_238();
    virtual void Unk_240();
    virtual void Unk_248();
    virtual void Unk_250();
    virtual void Unk_258();
    virtual void Unk_260();
    virtual void Unk_268();
    virtual void Unk_270();
    virtual void Unk_278();
    virtual void Unk_280();
    virtual void Unk_288();
    virtual void Unk_290();
    virtual void Unk_298();
    virtual void Unk_2A0();
    virtual void Unk_2A8();
    virtual void Unk_2B0();
    virtual void Unk_2B8();
    virtual void Unk_2C0();
    virtual void Unk_2C8();
    virtual void Unk_2D0();
    virtual void Unk_2D8();
    virtual void Unk_2E0();
    virtual void Unk_2E8();
    virtual void Unk_2F0();
    virtual void Unk_2F8();
    virtual void Unk_300();
    virtual void Unk_308();
    virtual void Unk_310();
    virtual void Unk_318();
    virtual void Unk_320();
    virtual void Unk_328();
    virtual void Unk_330();
    virtual void Unk_338();
    virtual void Unk_340();
    virtual void Unk_348();
    virtual void Unk_350();
    virtual void Unk_358();
    virtual void Unk_360();
    virtual void Unk_368();
    virtual void Unk_370();
    virtual void Unk_378();
    virtual void Unk_380();
    virtual void Unk_388();
    virtual void Unk_390();
    virtual void Unk_398();
    virtual void Unk_3A0();
    virtual void Unk_3A8();
    virtual void Unk_3B0();
    virtual void Unk_3B8();
    virtual void Unk_3C0();
    virtual void Unk_3C8();
    virtual void Unk_3D0();
    virtual void Unk_3D8();
    virtual void Unk_3E0();
    virtual void Unk_3E8();
    virtual void Unk_3F0();
    virtual void Unk_3F8();
    virtual void Unk_400();
    virtual void Unk_408();
    virtual void Unk_410();
    virtual void Unk_418();
    virtual void Unk_420();
    virtual void Unk_428();
    virtual void Unk_430();
    virtual void Unk_438();
    virtual void Unk_440();
    virtual void Unk_448();
    virtual void Unk_450();
    virtual void Unk_458();
    virtual void Unk_460();
    virtual void Unk_468();
    virtual bool Unk_470();
};

extern "C" BGSCameraPathManager* DAT_1459d9850;
extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" PlayerCamera* DAT_1458ceb28;

// src: PC_PDB_2019 0x14083bb00
class ThirdPersonState {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
};

// src: PC_PDB_2019 0x14083bb00
class DialogueCameraState : public ThirdPersonState {
protected:
    bool FindNewCameraList();

private:
    float fCameraTimer;
    float fCameraMinTimer;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    BGSCameraShot* pLastCameraA[4];
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    NiPointer<Actor> spDialoguePlayer;
    NiPointer<TESObjectREFR> spDialogueTarget;
    NiPointer<TESObjectREFR> spDialogueSpeaker;
    NiPointer<TESObjectREFR> spDialogueListener;
    NiPointer<TESObjectREFR> spDialoguePrimary;
    NiPointer<TESObjectREFR> spDialogueEventCamRef;
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;
    NiPointer<NiNode> spDialogueMidLookAt;
    NiPointer<NiNode> spDialogueMidGround;
    float fPlaybackTimer;
    float fNextSceneTimer;
    BGSCameraPath* pCameraPath;
    int eDialogueCameraAction;
    int eDialogueNewCameraAction;
    float fDialoguePathMaxTime;
    BGSCameraPath* pForceCameraPath;
};

// src: PC_PDB_2019 0x14083bb00
bool DialogueCameraState::FindNewCameraList()
{
    if (pForceCameraPath) {
        pCameraPath = pForceCameraPath;
    } else {
        pCameraPath = DAT_1459d9850->GetCameraPathToPlay(spDialoguePrimary, spDialogueTarget, fDialoguePathMaxTime);
    }

    if (!pCameraPath && !DAT_145aa4388->Unk_470()) {
        DAT_1458ceb28->Force3rdPerson();
    }

    if (pCameraPath) {
        pCameraList = &pCameraPath->cameraShots;
    } else {
        pCameraList = nullptr;
    }
    return pCameraList != nullptr;
}
}   // namespace f4m_14083bb00

// @f4 0x14083be80
namespace f4m_14083be80 {
class ReleasedTarget;

// src: reasoned name. An object with a target at +0x148 and the fields cleared with it.
struct TargetCarrier {
    char unk000[0x138];
    void* targetData;          // 138
    void* targetExtra;         // 140
    ReleasedTarget* target;    // 148
    char unk150[0x78];
    void* cachedTarget;        // 1C8
};

void FUN_1404a3510(ReleasedTarget* target);  // lets the target go

// src: reasoned name. Lets the target go and clears it with its data; a full reset also clears the extra fields.
void FUN_14083be80(TargetCarrier* carrier, bool full)
{
    if (carrier->target) {
        FUN_1404a3510(carrier->target);
    }
    carrier->target = 0;
    carrier->targetData = 0;
    if (full) {
        carrier->cachedTarget = 0;
        carrier->targetExtra = 0;
    }
}
}   // namespace f4m_14083be80

// @f4 0x14083bee0
namespace f4m_14083bee0 {
struct CameraRef {
  virtual ~CameraRef();
  virtual void deleteThis();
  long refs;
  void retain() { _InterlockedIncrement(&refs); }
  long release() {
    const long remaining = _InterlockedDecrement(&refs);
    if (!remaining)
      deleteThis();
    return remaining;
  }
};
struct HandleRef : CameraRef {
  void release() {
    if ((_InterlockedDecrement(&refs) & 0x3ff) == 0)
      deleteThis();
  }
};
struct CameraTarget {
  unsigned char form[32];
  HandleRef handle;
  void retain() { handle.retain(); }
  void release() { handle.release(); }
};
template <class T> struct CameraPointer {
  T *ptr;
  void set(T *value) {
    T *previous = ptr;
    if (previous != value) {
      if (value)
        value->retain();
      ptr = value;
      if (previous)
        previous->release();
    }
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};
extern const NiPoint3 DAT_145c08da0;
struct DialogueCameraState {
  void FUN_14083bee0();
  char cameraState[0x138];
  void *previousTarget, *currentTarget, *activeShot;
  char shotState[0x20];
  void *animation;
  CameraPointer<CameraTarget> actors[6];
  void *scene;
  CameraPointer<CameraRef> nodes[2];
  void *focus, *target, *subject, *transition, *speaker;
  unsigned shotIndex;
  float time, duration;
  NiPoint3 from, to;
  char tracking[12];
  bool active, enabled, pending;
  char modes[2];
  bool transitioning;
};
struct PlayerCamera {
  char state[0x1a9];
  bool refresh;
};
extern PlayerCamera *DAT_1458ceb28;
extern void *DAT_145a59198;
extern int DAT_1438cce00, DAT_14374d160;
extern bool DAT_145a59160, DAT_14374d370;
extern float DAT_145a59164;
struct MemoryManager {
  void FUN_141b0f450(int *);
  void FUN_141b0f2e0(void *, bool);
};
extern MemoryManager DAT_1438cc980;
extern void FUN_1404a3510(void *);
extern int FUN_141b22460(void *);
extern void FUN_140396340(void *);
void DialogueCameraState::FUN_14083bee0() {
  this->speaker = 0;
  this->subject = 0;
  if (this->activeShot)
    FUN_1404a3510(this->activeShot);
  this->actors[0].set(0);
  this->actors[1].set(0);
  this->actors[2].set(0);
  this->actors[3].set(0);
  this->actors[4].set(0);
  this->actors[5].set(0);
  this->nodes[0].set(0);
  this->nodes[1].set(0);
  this->target = 0;
  this->currentTarget = 0;
  this->activeShot = 0;
  this->previousTarget = 0;
  this->focus = 0;
  this->from = DAT_145c08da0;
  this->to = DAT_145c08da0;
  void *shot = DAT_145a59198;
  if (shot) {
    DAT_145a59198 = 0;
    if (!FUN_141b22460(shot)) {
      if (DAT_1438cce00 != 2)
        DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
      DAT_1438cc980.FUN_141b0f2e0(shot, false);
    }
  }
  DAT_14374d160 = 0x7fffffff;
  DAT_145a59160 = false;
  DAT_145a59164 = 0;
  if (this->animation) {
    FUN_140396340(this->animation);
    this->animation = 0;
  }
  this->time = 0;
  this->duration = 0;
  this->active = false;
  this->enabled = DAT_14374d370;
  this->pending = false;
  this->transitioning = false;
  DAT_1458ceb28->refresh = true;
}
}   // namespace f4m_14083bee0
