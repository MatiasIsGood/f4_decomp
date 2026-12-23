// src/f4staging/f4blk_140580000_d_f2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>

// @f4 0x14058d1b0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14058d1b0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  template <class H> explicit NiPointer(const H &handle) throw();

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void reset() throw() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *const &value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class BGSScene;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void unresolved_vfunc_74();
  virtual void unresolved_vfunc_75();
  virtual void unresolved_vfunc_76();
  virtual void unresolved_vfunc_77();
  virtual void unresolved_vfunc_78();
  virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80();
  virtual void unresolved_vfunc_81();
  virtual void unresolved_vfunc_82();
  virtual void unresolved_vfunc_83();
  virtual void unresolved_vfunc_84();
  virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86();
  virtual void unresolved_vfunc_87();
  virtual void unresolved_vfunc_88();
  virtual void unresolved_vfunc_89();
  virtual void unresolved_vfunc_90();
  virtual void unresolved_vfunc_91();
  virtual BGSScene *GetCurrentScene() const throw();
  virtual void SetCurrentScene(BGSScene *scene) throw();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.ptr != 0;
  }
};
template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  const T &operator[](unsigned int i) const {
    return static_cast<const T *>(this->QBuffer())[i];
  }
};

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned int aiAliasID) const;
};
class Actor : public TESObjectREFR {
public:
  virtual void unresolved_vfunc_94();
  virtual void unresolved_vfunc_95();
  virtual void unresolved_vfunc_96();
  virtual void unresolved_vfunc_97();
  virtual void unresolved_vfunc_98();
  virtual void unresolved_vfunc_99();
  virtual void unresolved_vfunc_100();
  virtual void unresolved_vfunc_101();
  virtual void unresolved_vfunc_102();
  virtual void unresolved_vfunc_103();
  virtual void unresolved_vfunc_104();
  virtual void unresolved_vfunc_105();
  virtual void unresolved_vfunc_106();
  virtual void unresolved_vfunc_107();
  virtual void unresolved_vfunc_108();
  virtual void unresolved_vfunc_109();
  virtual void unresolved_vfunc_110();
  virtual void unresolved_vfunc_111();
  virtual void unresolved_vfunc_112();
  virtual void unresolved_vfunc_113();
  virtual void unresolved_vfunc_114();
  virtual void unresolved_vfunc_115();
  virtual void unresolved_vfunc_116();
  virtual void unresolved_vfunc_117();
  virtual void unresolved_vfunc_118();
  virtual void unresolved_vfunc_119();
  virtual void unresolved_vfunc_120();
  virtual void unresolved_vfunc_121();
  virtual void unresolved_vfunc_122();
  virtual void unresolved_vfunc_123();
  virtual void unresolved_vfunc_124();
  virtual void unresolved_vfunc_125();
  virtual void unresolved_vfunc_126();
  virtual void unresolved_vfunc_127();
  virtual void unresolved_vfunc_128();
  virtual void unresolved_vfunc_129();
  virtual void unresolved_vfunc_130();
  virtual void unresolved_vfunc_131();
  virtual void unresolved_vfunc_132();
  virtual void unresolved_vfunc_133();
  virtual void unresolved_vfunc_134();
  virtual void unresolved_vfunc_135();
  virtual void unresolved_vfunc_136();
  virtual void unresolved_vfunc_137();
  virtual void unresolved_vfunc_138();
  virtual void unresolved_vfunc_139();
  virtual void unresolved_vfunc_140();
  virtual void unresolved_vfunc_141();
  virtual void unresolved_vfunc_142();
  virtual void unresolved_vfunc_143();
  virtual void unresolved_vfunc_144();
  virtual void unresolved_vfunc_145();
  virtual void unresolved_vfunc_146();
  virtual void unresolved_vfunc_147();
  virtual void unresolved_vfunc_148();
  virtual void unresolved_vfunc_149();
  virtual void unresolved_vfunc_150();
  virtual void unresolved_vfunc_151();
  virtual void unresolved_vfunc_152();
  virtual void unresolved_vfunc_153();
  virtual void unresolved_vfunc_154();
  virtual void unresolved_vfunc_155();
  virtual void unresolved_vfunc_156();
  virtual void unresolved_vfunc_157();
  virtual void unresolved_vfunc_158();
  virtual void unresolved_vfunc_159();
  virtual void unresolved_vfunc_160();
  virtual void unresolved_vfunc_161();
  virtual void unresolved_vfunc_162();
  virtual void unresolved_vfunc_163();
  virtual void unresolved_vfunc_164();
  virtual void unresolved_vfunc_165();
  virtual void unresolved_vfunc_166();
  virtual void unresolved_vfunc_167();
  virtual void unresolved_vfunc_168();
  virtual void unresolved_vfunc_169();
  virtual void unresolved_vfunc_170();
  virtual void unresolved_vfunc_171();
  virtual void unresolved_vfunc_172();
  virtual void unresolved_vfunc_173();
  virtual void unresolved_vfunc_174();
  virtual void unresolved_vfunc_175();
  virtual void unresolved_vfunc_176();
  virtual void unresolved_vfunc_177();
  virtual void unresolved_vfunc_178();
  virtual void unresolved_vfunc_179();
  virtual void unresolved_vfunc_180();
  virtual void unresolved_vfunc_181();
  virtual void unresolved_vfunc_182();
  virtual void unresolved_vfunc_183();
  virtual void unresolved_vfunc_184();
  virtual void unresolved_vfunc_185();
  virtual void unresolved_vfunc_186();
  virtual void unresolved_vfunc_187();
  virtual void unresolved_vfunc_188();
  virtual void unresolved_vfunc_189();
  virtual void unresolved_vfunc_190();
  virtual void unresolved_vfunc_191();
  virtual void unresolved_vfunc_192();
  virtual void unresolved_vfunc_193();
  virtual void unresolved_vfunc_194();
  virtual void unresolved_vfunc_195();
  virtual void unresolved_vfunc_196();
  virtual void unresolved_vfunc_197();
  virtual void unresolved_vfunc_198();
  virtual void unresolved_vfunc_199();
  virtual void unresolved_vfunc_200();
  virtual void unresolved_vfunc_201();
  virtual void unresolved_vfunc_202();
  virtual void unresolved_vfunc_203();
  virtual void unresolved_vfunc_204();
  virtual void unresolved_vfunc_205();
  virtual void unresolved_vfunc_206();
  virtual void unresolved_vfunc_207();
  virtual void unresolved_vfunc_208();
  virtual void unresolved_vfunc_209();
  virtual void unresolved_vfunc_210();
  virtual void unresolved_vfunc_211();
  virtual void unresolved_vfunc_212();
  virtual void unresolved_vfunc_213();
  virtual void unresolved_vfunc_214();
  virtual void unresolved_vfunc_215();
  virtual void unresolved_vfunc_216();
  virtual void unresolved_vfunc_217();
  virtual void unresolved_vfunc_218();
  virtual void unresolved_vfunc_219();
  virtual void unresolved_vfunc_220();
  virtual void unresolved_vfunc_221();
  virtual void SetInDialoguewithPlayer(bool);
};
class PlayerCharacter : public Actor {
public:
  char playerState[0xd70 - sizeof(Actor)];
  BGSScene *pAllowDialogueCameraScene;
};
extern PlayerCharacter *DAT_145aa4388;
struct ConditionCheckParams {
  void *conditions[0x68 / 8];
  ConditionCheckParams(TESObjectREFR *, TESObjectREFR *, const TESForm *);
};
struct TESCondition {
  void *pHead;
  bool IsTrue(ConditionCheckParams &) const;
};
class BGSScenePhase {
public:
  TESCondition StartConditions, CompletionConditions;
  unsigned short iPhaseFlags;
  bool bActive, bScriptEndRun, bRunEnd;
  bool IsOptional() const { return (iPhaseFlags & 1) != 0; }
  bool StartPhase(BGSScene *, unsigned);
  bool EndPhase(BGSScene *, unsigned, bool);
};
class MenuTopicManager;
extern MenuTopicManager *DAT_1458ceb30;
extern void FUN_140ca41c0(MenuTopicManager *);
extern BGSScene *FUN_140595de0(PlayerCharacter *);
extern float FUN_14040f560(const TESObjectREFR *, const NiPoint3 &);
extern bool FUN_1402c21f0(const BGSScene *);
extern const float DAT_142c48d68;
extern float DAT_145b5b6d0;
extern const BSTArray<unsigned> &FUN_14058cb40(const BGSScene *);
class BGSScene : public TESForm {
  void *keywordInterface;
  struct SceneFlags {
    unsigned bits;
    bool Test(unsigned n) const { return (bits >> n) & 1; }
    void Clear(unsigned n) { bits &= ~(1u << n); }
  };
  SceneFlags m_uFlags;
  BSTArray<BGSScenePhase *> PhasesA;
  BSTArray<unsigned> ActorsA, ActorFlagsA, ActorProgressionFlagsA;
  BSTArray<class BGSSceneAction *> ActionsA;
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  TESCondition RepeatConditions;
  unsigned iSpeakerID, iCurrentActivePhase, iStartPhase;
  float fRandomSceneTimer;
  bool flag(unsigned bit) const { return m_uFlags.Test(bit); }
  bool dataFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  __forceinline bool IsPlayerDialogue() const {
    if (pTemplateScene)
      return FUN_1402c21f0(pTemplateScene);
    return dataFlag(5);
  }

protected:
  void StopAllActions();

public:
  void SetSceneActive(bool);
  bool QAllowDialogueCamera() const;
  NiPoint3 FindSceneCenterPoint(bool);

protected:
  void UpdateCurrentPhaseActions();

public:
  const BSTArray<unsigned> &GetActors() const;

public:
  void RunScene() throw();
};
// src: PC_PDB_2019 0x14058d1b0
void BGSScene::RunScene() throw() {
  if (iCurrentActivePhase == ~0u || !flag(0) || flag(2))
    return;
  if (iStartPhase != ~0u) {
    iCurrentActivePhase = iStartPhase;
    iStartPhase = ~0u;
  }
  if (iCurrentActivePhase >= PhasesA.size) {
    if (fRandomSceneTimer > 0 && fRandomSceneTimer != DAT_142c48d68) {
      fRandomSceneTimer -= DAT_145b5b6d0;
    } else {
      fRandomSceneTimer = FLT_MAX;
      if (dataFlag(3)) {
        ConditionCheckParams paramdata(0, 0, this);
        if (RepeatConditions.IsTrue(paramdata)) {
          iCurrentActivePhase = 0;
          m_uFlags.Clear(1);
          StopAllActions();
        } else
          SetSceneActive(false);
      } else
        SetSceneActive(false);
    }
  } else {
    if (!DAT_145aa4388->GetCurrentScene() && QAllowDialogueCamera()) {
      BGSScene *other = FUN_140595de0(DAT_145aa4388);
      if (!other)
        DAT_145aa4388->pAllowDialogueCameraScene = this;
      else if (other != this) {
        PlayerCharacter *player = DAT_145aa4388;
        float previous =
            FUN_14040f560(player, other->FindSceneCenterPoint(false));
        float current = FUN_14040f560(player, FindSceneCenterPoint(false));
        if (previous > current)
          DAT_145aa4388->pAllowDialogueCameraScene = this;
      }
    }
    BGSScenePhase *phase = PhasesA[iCurrentActivePhase];
    if (phase) {
      if (!phase->bActive) {
        if ((!phase->IsOptional() && flag(9)) ||
            (phase->IsOptional() && !flag(9)) ||
            (!phase->StartPhase(this, iCurrentActivePhase) &&
             !phase->bScriptEndRun))
          ++iCurrentActivePhase;
      } else {
        UpdateCurrentPhaseActions();
        if (phase->EndPhase(this, iCurrentActivePhase, flag(1))) {
          if (IsPlayerDialogue())
            FUN_140ca41c0(DAT_1458ceb30);
          ++iCurrentActivePhase;
          m_uFlags.Clear(1);
        }
      }
    }
  }
  BGSScene *parent = pTemplateScene;
  bool dialogue;
  if (parent)
    dialogue = FUN_1402c21f0(parent);
  else
    dialogue = dataFlag(5);
  if (dialogue && flag(0)) {
    const BSTArray<unsigned> &actors = parent ? FUN_14058cb40(parent) : ActorsA;
    for (unsigned i = 0; i < actors.size; ++i) {
      NiPointer<TESObjectREFR> spref(pParentQuest->GetAliasedRef(actors[i]));
      if (spref.ptr) {
        Actor *actor =
            spref.ptr->cFormType == 65 ? static_cast<Actor *>(spref.ptr) : 0;
        if (actor)
          actor->SetInDialoguewithPlayer(!flag(2));
      }
    }
  }
}
}   // namespace f4m_14058d1b0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
