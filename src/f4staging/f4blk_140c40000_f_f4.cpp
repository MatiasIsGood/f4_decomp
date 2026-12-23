// src/f4staging/f4blk_140c40000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include "BSSimpleList.h"

// @f4 0x140c4f1b0
namespace f4m_140c4f1b0 {
class ReferenceEffect;

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};


// BSSimpleList<ReferenceEffect*>'s scalar deleting destructor.
void* FUN_140657250(BSSimpleList<ReferenceEffect*>* apNode, unsigned int auiFlags);

class ReferenceEffectController {
public:
    void* pVtbl;
};

class ReferenceEffect {
public:
    static void InstantiateHitEffects(ReferenceEffectController& arController, BSSimpleList<ReferenceEffect*>* apList);
};

class ActiveEffect {
public:
    void InstantiateHitEffects();

    unsigned char unknown0[0x10];
    ReferenceEffectController Controller;                  // 0x10
    unsigned char unknown18[0x50];
    BSSimpleList<ReferenceEffect*>* pHitEffects;           // 0x68
};

// src: PC_PDB_2019 0x140c4f1b0
// Rebuilds the effect's hit effects: empties the list (or creates it) and lets the reference effects fill it (memory
// context 92).
void ActiveEffect::InstantiateHitEffects()
{
    MemoryContextScope kContext(92);
    if (pHitEffects)
    {
        BSSimpleList<ReferenceEffect*>* pList = pHitEffects;
        while (pList->m_pkNext)
        {
            BSSimpleList<ReferenceEffect*>* pNext = pList->m_pkNext->m_pkNext;
            pList->m_pkNext->m_pkNext = 0;
            if (pList->m_pkNext)
                FUN_140657250(pList->m_pkNext, 1);
            pList->m_pkNext = pNext;
        }
        pList->m_item = 0;
    }
    else
    {
        BSSimpleList<ReferenceEffect*>* pList = static_cast<BSSimpleList<ReferenceEffect*>*>(MemoryManager::Instance().Allocate(sizeof(BSSimpleList<ReferenceEffect*>), 0, false));
        if (pList)
        {
            pList->m_item = 0;
            pList->m_pkNext = 0;
        }
        else
        {
            pList = 0;
        }
        pHitEffects = pList;
    }
    ReferenceEffect::InstantiateHitEffects(Controller, pHitEffects);
}
}   // namespace f4m_140c4f1b0

// @f4 0x140c4f660
namespace f4m_140c4f660 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class BGSLoadGameBuffer;
class MagicTarget;
class MemoryManager;
class TESForm;
extern void FUN_140d06e20(BGSLoadGameBuffer *self, void *apData,
                          unsigned int auiSize, unsigned int auiElementSize);
extern bool FUN_14001de60(BGSLoadGameBuffer *self, void *arhHandle);
extern bool FUN_140d06bc0(BGSLoadGameBuffer *self, unsigned int &aiFormID);
extern class MagicTarget *FUN_140c6d2a0(unsigned int aiFormID);
extern class TESForm *FUN_140152c90(unsigned int aiSearchID);
extern unsigned int FUN_140d06dc0(BGSLoadGameBuffer *self);
extern void FUN_140cd9da0(char const *arg0, ...);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
struct HeapAllocated {
  static void *operator new(size_t bytes) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                         bytes, 0, false);
  }
};
class TESForm {
public:
  virtual ~TESForm();
};
class TESBoundObject : public TESForm {};
class MagicItem : public TESBoundObject {};
class BGSLoadGameBuffer {
public:
  template <class T> void Read(T &field) {
    FUN_140d06e20(this, &field, sizeof(T), sizeof(T));
  }
  template <class T> T *LoadForm() {
    unsigned id = 0;
    FUN_140d06bc0(this, id);
    return dynamic_cast<T *>(FUN_140152c90(id));
  }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class ReferenceEffectController {
public:
  struct Methods {
    void *baseMethods[34];
    void (*LoadGame)(ReferenceEffectController *, BGSLoadFormBuffer *);
  } *methods;
};
struct ActiveEffectReferenceEffectController : ReferenceEffectController {
  char state[24];
};
struct ReferenceEffect : HeapAllocated {
  struct Methods {
    void *baseMethods[49];
    void (*LoadGame)(ReferenceEffect *, BGSLoadFormBuffer *);
  } *methods;
};
class ShaderReferenceEffect : public ReferenceEffect {
  char shaderState[0x118];

public:
  ShaderReferenceEffect(ReferenceEffectController &);
};
class ModelReferenceEffect : public ReferenceEffect {
  char modelState[0xd0];

public:
  ModelReferenceEffect(ReferenceEffectController &);
};
struct EffectNode : BSSimpleList<ReferenceEffect *>, HeapAllocated {
  EffectNode(ReferenceEffect *const &effect) {
    m_item = effect;
    m_pkNext = 0;
  }
};
class ActiveEffect {
  char refCount[8];
  ActiveEffectReferenceEffectController HitEffectController;
  char PersistentSound[8];
  unsigned hCaster;
  void *spSourceNode, *pSpell, *pEffect;
  MagicTarget *pTarget;
  TESBoundObject *pSource;
  EffectNode *pHitEffects;
  MagicItem *pDisplacementSpell;
  float fElapsedSeconds, fDuration, fMagnitude;
  unsigned uiFlags, eConditionStatus;
  unsigned short usUniqueID;
  unsigned eCastingSource;

public:
  virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140c4f660
void ActiveEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  MemoryContext memory(0x5c);
  apLoadGameBuffer->Read(fElapsedSeconds);
  apLoadGameBuffer->Read(fMagnitude);
  apLoadGameBuffer->Read(fDuration);
  apLoadGameBuffer->Read(uiFlags);
  FUN_14001de60(apLoadGameBuffer, &hCaster);
  unsigned itargetID = 0;
  FUN_140d06bc0(apLoadGameBuffer, itargetID);
  pTarget = FUN_140c6d2a0(itargetID);
  pDisplacementSpell = apLoadGameBuffer->LoadForm<MagicItem>();
  pSource = apLoadGameBuffer->LoadForm<TESBoundObject>();
  unsigned count = FUN_140d06dc0(apLoadGameBuffer);
  for (unsigned i = 0; i < count; ++i) {
    unsigned char chitEffectType = 0;
    apLoadGameBuffer->Read(chitEffectType);
    ReferenceEffect *effect = 0;
    switch (chitEffectType) {
    case 9:
      effect = new ModelReferenceEffect(HitEffectController);
      break;
    case 10:
      effect = new ShaderReferenceEffect(HitEffectController);
      break;
    default:
      FUN_140cd9da0("Unknown reference effect type: %i", chitEffectType);
      break;
    }
    if (effect) {
      effect->methods->LoadGame(effect, apLoadGameBuffer);
      if (!pHitEffects)
        pHitEffects = new EffectNode(effect);
      else {
        EffectNode *head = pHitEffects;
        if (!head->m_item) {
          head->m_item = effect;
          continue;
        }
        EffectNode *next = new EffectNode(head->m_item);
        next->m_pkNext = head->m_pkNext;
        head->m_pkNext = next;
        head->m_item = effect;
      }
    }
  }
  apLoadGameBuffer->Read(eConditionStatus);
  apLoadGameBuffer->Read(usUniqueID);
  HitEffectController.methods->LoadGame(&HitEffectController, apLoadGameBuffer);
  apLoadGameBuffer->Read(eCastingSource);
}
}   // namespace f4m_140c4f660
