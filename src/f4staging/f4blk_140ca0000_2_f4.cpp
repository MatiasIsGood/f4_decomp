// src/f4staging/f4blk_140ca0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140ca2d00
namespace f4m_140ca2d00 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class HandleManager;

template <unsigned int IndexBits, unsigned int GenerationBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

template <class T> class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

class ScopedDialogueActor {
public:
    explicit ScopedDialogueActor(TESObjectREFR* actor) : actor(actor) {}
    ~ScopedDialogueActor()
    {
        if (actor)
            actor->DecRefCount();
    }
    TESObjectREFR* get() const { return actor; }

private:
    TESObjectREFR* actor;
};

class BGSScene {
public:
    void SetDialogueSkippable() { flags |= kDialogueSkippable; }
    void ClearDialogueSkippable() { flags &= ~kDialogueSkippable; }

private:
    enum { kDialogueSkippable = 0x400 };
    char beforeFlags[0xb8];
    uint32_t flags;
};

class PlayerCharacter {
public:
    BGSScene* GetCurrentScene() { return dispatch->getCurrentScene(this); }
    void StartDialogueRotation(TESObjectREFR* target, bool force);
    void EnableDialogueSkipInput() { dialogueInputFlags |= 0x20; }

private:
    struct Dispatch {
        void* beforeGetCurrentScene[0x2e0 / sizeof(void*)];
        BGSScene* (*getCurrentScene)(PlayerCharacter*);
    };
    const Dispatch* dispatch;
    char beforeDialogueInputFlags[0xe00 - sizeof(void*)];
    uint8_t dialogueInputFlags;
};

class MenuTopicManager {
public:
    void SetCanSkip(bool canSkip);

private:
    char beforeDialogueActor[0x14];
    BSPointerHandle<TESObjectREFR> dialogueActorHandle;
    char beforeCanSkip[0x4e - 0x18];
    bool bCanSkip;
    char beforeSkipInputEnabled[0x53 - 0x4f];
    bool bSkipInputEnabled;
    char beforeButtonsVisible[0x55 - 0x54];
    bool bDialogueButtonsVisible;
};

namespace DialogueMenuUtils {
void HideButtons();
}
extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" MenuTopicManager* DAT_1458ceb30;
extern "C" SettingT<INISettingCollection> DAT_143788908; // src: STRING "bDialogueSwingCameraNewPlayerInput:Dialogue"

// src: PC_PDB_2019 0x140ca2d00
void MenuTopicManager::SetCanSkip(bool canSkip)
{
    if (canSkip) {
        NiPointer<TESObjectREFR> resolved;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(dialogueActorHandle, resolved);
        ScopedDialogueActor actor(resolved.get());
        if (actor.get() && !bCanSkip && DAT_143788908.uValue.b)
            DAT_145aa4388->StartDialogueRotation(nullptr, false);
        DAT_1458ceb30->bSkipInputEnabled = true;
        if (DAT_145aa4388->GetCurrentScene())
            DAT_145aa4388->GetCurrentScene()->SetDialogueSkippable();
        bCanSkip = canSkip;
        DAT_145aa4388->EnableDialogueSkipInput();
        return;
    }
    if (BGSScene* scene = DAT_145aa4388->GetCurrentScene())
        scene->ClearDialogueSkippable();
    bCanSkip = false;
    DAT_1458ceb30->bSkipInputEnabled = false;
    if (bDialogueButtonsVisible)
        DialogueMenuUtils::HideButtons();
    bDialogueButtonsVisible = false;
}
}   // namespace f4m_140ca2d00

// @f4 0x140ca2e30
namespace f4m_140ca2e30 {
class BSHandleRefObject : public NiRefObject {
public:
    void IncRef() { IncRefCount(); }
    void DecRef() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(count & 0x3ff))
            DeleteThis();
    }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h);
  ~NiPointer() {
    if (ptr)
      ptr->DecRef();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRef();
      ptr = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
  NiPointer& operator=(const NiPointer& other) {
    if (other.ptr != ptr) {
      T* old = ptr;
      if (other.ptr) other.ptr->IncRef();
      ptr = other.ptr;
      if (old) old->DecRef();
    }
    return *this;
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned int)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

template <class T> NiPointer<T>::NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h) : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}


class BGSScene;
class AIProcess;
class BGSDialogueBranch;
class BGSLocation;
class BGSAnimationSequencer;
class TESTopicInfo;
class DialogueResponse;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual class BGSLocation * GetEditorLocation() const;
    virtual bool GetEditorLocation(class NiPoint3 &,class NiPoint3 &,class TESForm * &,class TESForm *);
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(class BGSLocation *);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool,bool,class TESTopicInfo *);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int *,unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual class BGSAnimationSequencer * GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual class TESPackage * CheckForCurrentAliasPackage();
    virtual class BGSScene * GetCurrentScene() const;
    virtual void SetCurrentScene(class BGSScene *);
    virtual bool UpdateInDialogue(class DialogueResponse *,bool);
    virtual class BGSDialogueBranch * GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(class BGSDialogueBranch *);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
};
class Actor : public TESObjectREFR {
public:
    char referenceAndActorData[0x2d0];
    AIProcess* pCurrentProcess;
};
enum DIALOGUE_SUBTYPE : int;
enum DIALOGUE_TYPE { kMiscDialogue = 7 };
typedef BSPointerHandle<TESObjectREFR> RefHandle;
class BGSScene { public: RefHandle GetLastSpeaker(); };
class AIProcess {
public:
    bool ProcessGreet(Actor*, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR*, BGSDialogueBranch*, bool, bool, bool, bool);
};
extern bool FUN_140e35dd0(const AIProcess*);
extern void FUN_140e35e10(AIProcess*, bool);
namespace BSRandom { float Float(float, float); }
extern Actor* DAT_145aa4388;
extern float DAT_14371b648, DAT_14371b600;
class MenuTopicManager {
public:
    char eventInterfaces[0x14];
    RefHandle hSpeaker, hLastSpeaker;
    void* pInputLayer;
    float fReLookTimer, fNotInMenuTimer, fRestartMenuOnFocus, fMenuStart, fButtonShowTimer;
    NiPoint3 CenterPoint;
    unsigned uiNumRefsInScene;
    bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV, bLeaveMenuOpen, bShowhelpbutton;
    bool bNeedEnterDialogueAction, bAllowInput;
    void TryToInterruptDialogueLine(DIALOGUE_SUBTYPE);
};

// src: PC_PDB_2019 0x140ca2e30
void MenuTopicManager::TryToInterruptDialogueLine(DIALOGUE_SUBTYPE esubtype) {
    if (bAllowInput || DAT_14371b648 > fMenuStart)
        return;
    RefHandle speaker = hSpeaker;
    NiPointer<TESObjectREFR> spref(speaker);
    if (spref) {
        BGSScene* scene = spref->GetCurrentScene();
        if (scene) {
            NiPointer<TESObjectREFR> spspeak(scene->GetLastSpeaker());
            if (spspeak)
                spref = spspeak;
            if (DAT_145aa4388->IsTalking()) {
                DAT_145aa4388->FadeCurrentDialogue();
            } else {
                Actor* actor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.ptr) : 0;
                if (actor && (!actor->pCurrentProcess || FUN_140e35dd0(actor->pCurrentProcess))) {
                    if (actor->pCurrentProcess)
                        FUN_140e35e10(actor->pCurrentProcess, true);
                } else {
                    if (!(BSRandom::Float(0.0f, 100.0f) > DAT_14371b600))
                        DAT_145aa4388->pCurrentProcess->ProcessGreet(DAT_145aa4388, kMiscDialogue, esubtype, spref, 0, false, false, false, false);
                    spref->FadeCurrentDialogue();
                    if (actor && actor->pCurrentProcess)
                        FUN_140e35e10(actor->pCurrentProcess, false);
                }
            }
        }
    }
}
}   // namespace f4m_140ca2e30
