// src/f4staging/f4blk_140db0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dbe7b0
namespace f4m_140dbe7b0 {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &FUN_14006b2a0() throw();

class bhkCharacterController {
public:
  char state[0x178];
  float fVelocityTime;
};
class AIProcess {
public:
  bhkCharacterController *GetCharController() throw();
};
class IAnimationGraphManagerHolder {
public:
  void *vtable;
  bool SetGraphVariable(const BSFixedString &arVariable, float afValue) throw();
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class bhkCharacterStateChangeEvent {
public:
  unsigned eFrom;
  unsigned eTo;
};
class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char formData[0x48 - 8];
  IAnimationGraphManagerHolder animGraphHolder;
  char refData[0x160 - 0x50];
};
extern BSFixedString DAT_1458d51c8;
extern float DAT_143792610;

class Actor : public TESObjectREFR,
              public BSTEventSink<bhkCharacterStateChangeEvent> {
public:
  char actorData[0x300 - 0x168];
  AIProcess *pCurrentProcess;
  bhkCharacterController *GetCharController() const {
    return pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
  }

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const bhkCharacterStateChangeEvent &arEventC,
               BSTEventSource<bhkCharacterStateChangeEvent> *);
};

// src: PC_PDB_2019 0x140dbe7b0
BSEventNotifyControl
Actor::ProcessEvent(const bhkCharacterStateChangeEvent &arEventC,
                    BSTEventSource<bhkCharacterStateChangeEvent> *) {
  if (arEventC.eTo == 0 &&
      (arEventC.eFrom == 1 || arEventC.eFrom == 2 || arEventC.eFrom == 6)) {
    bhkCharacterController *controller = GetCharController();
    if (controller)
      animGraphHolder.SetGraphVariable(
          DAT_1458d51c8, DAT_143792610 * controller->fVelocityTime);
    BGSDefaultObjectManager &defaults = FUN_14006b2a0();
    TESActionData actionData(ActionInput::Normal, this, defaults.objects[46], 0,
                             ActionInput::Data(0));
    actionData.DoIt();
  } else if ((arEventC.eFrom == 0 || arEventC.eFrom == 6) && arEventC.eTo == 2) {
    BGSDefaultObjectManager &defaults = FUN_14006b2a0();
    TESActionData actionData(ActionInput::Normal, this, defaults.objects[45], 0,
                             ActionInput::Data(0));
    actionData.DoIt();
  }
  return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140dbe7b0

// @f4 0x140dbe9a0
namespace f4m_140dbe9a0 {
class NiAVObject_x {
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount_pad;
};

class NiRefObj {
public:
    virtual ~NiRefObj();
    virtual void DeleteThis();
    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T> struct NiPtr {
    T* p;
    NiPtr(T* o) : p(o) { if (p) _InterlockedIncrement(&p->refCount); }
    ~NiPtr() { T* o = p; if (o && AtomicDecrement(&o->refCount) == 0) o->DeleteThis(); }
};

class NiNode : public NiRefObj {
public:
    virtual void s2();  virtual void s3();  virtual void s4();  virtual void s5();
    virtual void s6();  virtual void s7();  virtual void s8();  virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21();
    virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33();
    virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37();
    virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45();
    virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49();
    virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57();
    virtual void s58(); virtual void s59(); virtual void s60(); virtual void s61();
    virtual void s62();
    virtual void DetachChildAt(unsigned int i);
    char pad[0x128 - 0x10];
    NiRefObj** children;
    char pad2[0x132 - 0x130];
    unsigned short childCount;
};

class BipedAnim;
template <class T, class P> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer { public: T* pPtr; };

class BGSEquipIndex { public: unsigned int uiIndex; };
class TESObjectWEAP { public: char pad[0x2cf]; unsigned char weaponType; };
class Actor;
class AIProcess {
public:
    NiNode* GetWeaponBone(const Actor& a, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& b, BGSEquipIndex i);
};

extern "C" void FUN_140d24340(NiPtr<NiRefObj>* p);

class Actor {
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;
    void ReparentWeaponHelper(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped);
};

// src: PC_PDB_2019 0x140dbe9a0
void Actor::ReparentWeaponHelper(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped)
{
    if (apWeapon && arspBiped.pPtr && pCurrentProcess && apWeapon->weaponType == 7 && !abWeaponDrawn) {
        NiNode* node = pCurrentProcess->GetWeaponBone(*this, arspBiped, aEquipIndex);
        if (node) {
            for (unsigned int i = 0; i < node->childCount; ++i) {
                NiRefObj* child = node->children[i];
                if (child) {
                    { NiPtr<NiRefObj> hold(child);
                    FUN_140d24340(&hold); }
                    node->DetachChildAt(i);
                }
            }
        }
    }
}
}   // namespace f4m_140dbe9a0
