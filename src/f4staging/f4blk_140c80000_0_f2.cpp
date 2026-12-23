// src/f4staging/f4blk_140c80000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x140c80570
namespace f4m_140c80570 {
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandle() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class NiAVObject;
class TESObjectREFR;
class Actor;
struct ReferenceMethods {
  void *baseMethods[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
  void *actorMethods[112];
  float (*GetAlpha)(Actor *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ReferenceMethods *Methods() { return *reinterpret_cast<ReferenceMethods **>(this); }
  NiAVObject *Get3D() { return Methods()->Get3D(this); }
};
class Actor : public TESObjectREFR {
public:
  float GetAlphaMult() throw();
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  void release() {
    if (m_pObject)
      m_pObject->ReleaseHandle();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->ReleaseHandle();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
struct NiRTTI {
  const char *name;
  const NiRTTI *base;
};
extern NiRTTI DAT_146721a10;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
};
class BSFadeNode : public NiAVObject {
public:
  char nodeData[0x198];
  float fCurrentFade;
};
class ReferenceEffectController {
public:
  struct Methods {
    void *effectMethods[15];
    NiAVObject *(*GetAttachRoot)(ReferenceEffectController *);
  } *methods;
};
class ShaderReferenceEffect;
struct EffectMethods {
  void *effectMethods[60];
  void (*Resume)(ShaderReferenceEffect *);
  void *attachMethods[3];
  void (*UpdatePosition)(ShaderReferenceEffect *);
};
class ReferenceEffect {
public:
  EffectMethods *Methods() { return *reinterpret_cast<EffectMethods **>(this); }
  char tempEffectState[0x18];
  float fAge;
  char effectState[12];
  ReferenceEffectController *pController;
  RefHandle hTarget, hAimAtTarget;
  bool bFinished, bOwnController;
  virtual bool Update(float) throw();
  bool CheckAge() const throw();
};
class BSMagicShaderParticles {
public:
  void *spProtoSystem, *spParticlesRoot;
  bool bHasData;
  char particleState[15];
  void Stop() throw();
};
struct ShaderColor {
  float r, g, b, a;
};
class BSEffectShaderData {
public:
  char textureState[0x2c];
  ShaderColor FillColor, RimColor;
  float fBaseFillScale, fBaseFillAlpha, fBaseRimAlpha;
};
class TESEffectShader {
public:
  float GetFullEffectTime() const throw();
  float GetFadeInTime() const throw();
  void AnimateEffectShader(BSEffectShaderData *, float, float, float, bool) throw();
};
class ShaderReferenceEffect : public ReferenceEffect {
public:
  BSMagicShaderParticles Particles;
  char textureAndModelState[0x88];
  TESEffectShader *pEffectData;
  BSEffectShaderData *pEffectShaderData;
  void *spLastRootNode;
  float fAlphaTimer, fAddonAlpha, fAddonScale, fEffectShaderAge;
  unsigned uiFlags, uiPushCount;
  bool Update(float) throw();
  bool Flag(unsigned bit) const { return (uiFlags >> bit) & 1; }

private:
  bool CheckTextures() throw();
};
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned next) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = next; }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
// src: PC_PDB_2019 0x140c80570
bool ShaderReferenceEffect::Update(float afTimeDelta) throw() {
  MemoryContext context(92);
  bool running = true;
  NiPointer<TESObjectREFR> sptarget;
  RefManager::GetSmartPointer(hTarget, sptarget);
  TESObjectREFR *target = sptarget;
  bool hasRoot =
      (target && target->Get3D()) || (pController && pController->methods->GetAttachRoot(pController));
  if (!target || !hasRoot)
    running = false;
  else if (CheckTextures()) {
    fEffectShaderAge += afTimeDelta;
    running = ReferenceEffect::Update(afTimeDelta);
    if (running) {
      bool finished;
      fAlphaTimer += afTimeDelta;
      bFinished = (CheckAge() || !pController);
      finished = bFinished;
      if (Flag(5) && !finished)
        Methods()->Resume(this);
      else if (!pController && Flag(6))
        running = false;
      else {
        Methods()->UpdatePosition(this);
        float alpha = 1.0f;
        if (Actor *actor = target->cFormType == 65 ? static_cast<Actor *>(target) : 0) {
          NiAVObject *root = actor->Get3D();
          const NiRTTI *type = root ? root->GetRTTI() : 0;
          for (;;) {
            if (!type) {
              alpha = actor->Methods()->GetAlpha(actor);
              break;
            }
            if (type == &DAT_146721a10) {
              alpha = static_cast<BSFadeNode *>(root)->fCurrentFade;
              break;
            }
            type = type->base;
          }
          float mult = actor->GetAlphaMult();
          if (mult > 1.9f)
            mult -= 2.0f;
          if (mult > 0.0f)
            alpha /= mult;
          if (alpha > 1.0f)
            alpha = 1.0f;
          else if (alpha < 0.0f)
            alpha = 0.0f;
        }
        bool fullTime = fAge >= pEffectData->GetFullEffectTime();
        bool done = finished && fullTime;
        if (pEffectShaderData && !uiPushCount) {
          bool fade = bFinished && fEffectShaderAge >= pEffectData->GetFadeInTime();
          pEffectData->AnimateEffectShader(pEffectShaderData, afTimeDelta, fAlphaTimer, fEffectShaderAge,
                                           fade);
          pEffectShaderData->FillColor.a *= alpha;
          pEffectShaderData->RimColor.a *= alpha;
          if (!(pEffectShaderData->fBaseRimAlpha <= 0 && pEffectShaderData->fBaseFillAlpha <= 0 &&
                fullTime))
            done = false;
          if (fade && Particles.bHasData)
            Particles.Stop();
        }
        if (bFinished && done)
          running = false;
      }
    }
  }
  sptarget.release();

  return running;
}
}   // namespace f4m_140c80570
