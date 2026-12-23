// src/f4staging/f4blk_140650000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140655280
namespace f4m_140655280 {
struct MagicItem;
struct TESWeather {
  char weatherState[0xa7b];
  unsigned char fadeIn, fadeOut;
  char visualSettings[0xdb8 - 0xa7d];
  MagicItem *spell;
};
struct Controller;
struct Effect;
struct EffectMethods {
  void (*destroy)(Effect *);
  void (*deleteThis)(Effect *);
  void *entries[42];
  Effect *(*asModel)(Effect *);
  void (*setActive)(Effect *, bool);
};
struct Effect {
  EffectMethods *methods;
  long refCount;
  char state[0x24];
  Controller *controller;
  void release() {
    const unsigned newCount = _InterlockedDecrement(&refCount);
    if (newCount == 0)
      methods->deleteThis(this);
  }
};
struct EffectPtr {
  Effect *p;
  void clear() {
    if (p) {
      Effect *old = p;
      p = 0;
      old->release();
    }
  }
  void set(const EffectPtr &rhs) {
    Effect *old = p;
    Effect *value = rhs.p;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      p = value;
      if (old)
        old->release();
    }
  }
};
struct Controller {
  struct Methods {
    void *entries[12];
    void *(*getEffect)(Controller *);
  } *methods;
};
class Player {
public:
  char reference[0x110];
  char magicTarget;
};
extern Player *DAT_145aa4388;
extern unsigned DAT_1438cce04;
extern bool DAT_143718bd0;
extern bool FUN_140c6b9b0(void *, MagicItem *);
extern void FUN_140402290(Player *, MagicItem *, Player *, void *);
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned n) : value(n) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
};
extern bool FUN_140c6b4c0(void *, const MagicItem *, ActorHandle, void *);
extern void FUN_140c7bbb0(Controller &, BSSimpleList<Effect *> *);
extern void *FUN_140657070(EffectPtr *, Effect *);
extern void FUN_140656d60(BSSimpleList<Effect *> *);
struct Sky {
  char skyState[0x48];
  TESWeather *pCurrentWeather, *pLastWeather;
  char skyColors[0x360 - 0x58];
  float fCurrentWeatherPct;
  char timing[8];
  unsigned eMode;
  char modeState[0x394 - 0x370];
  unsigned uiFlags;
  char extraState[0x420 - 0x398];
  EffectPtr spCurrentReferenceEffect, spLastReferenceEffect;
  Controller EffectController;
  void UpdateEffects();
};
// src: PC_PDB_2019 0x140655280
void Sky::UpdateEffects() {
  if (eMode != 3)
    return;
  if ((uiFlags & 3) > 0) {
    if (spLastReferenceEffect.p) {
      spLastReferenceEffect.p->controller = 0;
      spLastReferenceEffect.clear();
    }
    spLastReferenceEffect.set(spCurrentReferenceEffect);
    spCurrentReferenceEffect.clear();
    if (pCurrentWeather) {
      MagicItem *spell = pCurrentWeather->spell;
      if (spell && !FUN_140c6b9b0(&DAT_145aa4388->magicTarget, spell))
        FUN_140402290(DAT_145aa4388, spell, DAT_145aa4388, 0);
    }
    if (pLastWeather) {
      MagicItem *spell = pLastWeather->spell;
      if (spell && FUN_140c6b9b0(&DAT_145aa4388->magicTarget, spell))
        FUN_140c6b4c0(&DAT_145aa4388->magicTarget, spell,
                      ActorHandle(DAT_1438cce04), 0);
    }
  }
  if (!spCurrentReferenceEffect.p && pCurrentWeather &&
      EffectController.methods->getEffect(&EffectController) &&
      pCurrentWeather->fadeIn * (1.f / 255.f) <= fCurrentWeatherPct) {
    BSSimpleList<Effect *> TmpList;
    TmpList.m_item = 0;
    TmpList.m_pkNext = 0;
    FUN_140c7bbb0(EffectController, &TmpList);
    FUN_140657070(&spCurrentReferenceEffect, TmpList.m_item);
    FUN_140656d60(&TmpList);
  }
  if (spLastReferenceEffect.p &&
      (pLastWeather ? pLastWeather->fadeOut * (1.f / 255.f) : -1.f) <=
          fCurrentWeatherPct) {
    spLastReferenceEffect.p->controller = 0;
    spLastReferenceEffect.clear();
  }
  if (spCurrentReferenceEffect.p) {
    Effect *model = spCurrentReferenceEffect.p->methods->asModel(
        spCurrentReferenceEffect.p);
    if (model)
      model->methods->setActive(model, !DAT_143718bd0);
  }
  if (spLastReferenceEffect.p) {
    Effect *model =
        spLastReferenceEffect.p->methods->asModel(spLastReferenceEffect.p);
    if (model)
      model->methods->setActive(model, !DAT_143718bd0);
  }
}
}   // namespace f4m_140655280

// @f4 0x140655f60
namespace f4m_140655f60 {
class NiAVObject {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void SetAppCulled(bool culled);
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;
class TESObjectSTAT;
class HandleManager;

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual void VirtualFunction000();

    char pad08[0x0c];
    uint32_t formID;
    char pad18[0x08];
};

struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction050();
    virtual void VirtualFunction051();
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction060();
    virtual void VirtualFunction061();
    virtual void VirtualFunction062();
    virtual void VirtualFunction063();
    virtual void VirtualFunction064();
    virtual void VirtualFunction065();
    virtual void VirtualFunction066();
    virtual void VirtualFunction067();
    virtual void VirtualFunction068();
    virtual void VirtualFunction069();
    virtual void VirtualFunction070();
    virtual void VirtualFunction071();
    virtual void VirtualFunction072();
    virtual void VirtualFunction073();
    virtual void VirtualFunction074();
    virtual void VirtualFunction075();
    virtual void VirtualFunction076();
    virtual void VirtualFunction077();
    virtual void VirtualFunction078();
    virtual void VirtualFunction079();
    virtual void VirtualFunction080();
    virtual void VirtualFunction081();
    virtual void VirtualFunction082();
    virtual void VirtualFunction083();
    virtual void VirtualFunction084();
    virtual void VirtualFunction085();
    virtual void VirtualFunction086();
    virtual void VirtualFunction087();
    virtual void VirtualFunction088();
    virtual void VirtualFunction089();
    virtual void VirtualFunction090();
    virtual void VirtualFunction091();
    virtual void VirtualFunction092();
    virtual void VirtualFunction093();
    virtual void VirtualFunction094();
    virtual void VirtualFunction095();
    virtual void VirtualFunction096();
    virtual void VirtualFunction097();
    virtual void VirtualFunction098();
    virtual void VirtualFunction099();
    virtual void VirtualFunction100();
    virtual void VirtualFunction101();
    virtual void VirtualFunction102();
    virtual void VirtualFunction103();
    virtual void VirtualFunction104();
    virtual void VirtualFunction105();
    virtual void VirtualFunction106();
    virtual void VirtualFunction107();
    virtual void VirtualFunction108();
    virtual void VirtualFunction109();
    virtual void VirtualFunction110();
    virtual void VirtualFunction111();
    virtual void VirtualFunction112();
    virtual void VirtualFunction113();
    virtual void VirtualFunction114();
    virtual void VirtualFunction115();
    virtual void VirtualFunction116();
    virtual void VirtualFunction117();
    virtual void VirtualFunction118();
    virtual void VirtualFunction119();
    virtual void VirtualFunction120();
    virtual void VirtualFunction121();
    virtual void VirtualFunction122();
    virtual void VirtualFunction123();
    virtual void VirtualFunction124();
    virtual void VirtualFunction125();
    virtual void VirtualFunction126();
    virtual void VirtualFunction127();
    virtual void VirtualFunction128();
    virtual void VirtualFunction129();
    virtual void VirtualFunction130();
    virtual void VirtualFunction131();
    virtual void VirtualFunction132();
    virtual void VirtualFunction133();
    virtual void VirtualFunction134();
    virtual void VirtualFunction135();
    virtual void VirtualFunction136();
    virtual void VirtualFunction137();
    virtual void VirtualFunction138();
    virtual void VirtualFunction139();
    virtual NiAVObject* Get3D() const;

    char pad30[0x90];
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {
};

class PlayerCharacter : public Actor {
};

extern PlayerCharacter* DAT_145aa4388;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : pItem(item) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return pItem != other.pItem; }

    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(this->data);
        }
        return iterator(first);
    }

    iterator end() { return iterator(!size ? nullptr : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor)
    {
        for (T& item : *this) {
            if (functor(item) != BSContainer::FER_CONTINUE) {
                return BSContainer::FER_STOP;
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

class TESWeather {
public:
    struct SkyStaticFunctor {
        virtual BSContainer::ForEachResult operator()(TESObjectSTAT* stat) = 0;
    };

    void ForEachSkyStatic(SkyStaticFunctor& functor) { skyStatics.ForEach(functor); }

    char pad000[0xdd8];
    BSTArray<TESObjectSTAT*, BSTArrayHeapAllocator> skyStatics;
};

class SkyStaticFindFunctor : public TESWeather::SkyStaticFunctor {
public:
    SkyStaticFindFunctor(TESBoundObject* object) : pObject(object), bFound(false) {}
    virtual BSContainer::ForEachResult operator()(TESObjectSTAT* stat);

    TESBoundObject* pObject;
    bool bFound;
};

class BSShaderUtil {
public:
    static void SetMaterialAlpha(NiAVObject* object, float alpha, bool recurse);
};

extern SettingT<INISettingCollection> DAT_143718f10;
extern SettingT<INISettingCollection> fSkyStaticFadeLength;

class Sky {
public:
    class SkyStaticRefData {
    public:
        BSPointerHandle<TESObjectREFR> hRef;
        bool bInCurrentWeather : 1;
        bool bInLastWeather : 1;
    };

    bool GetFlag(uint32_t bit) const { return ((uiFlags >> bit) & 1) != 0; }
    bool UpdateSkyStaticReference(SkyStaticRefData& data);

    char pad000[0x48];
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    char pad058[0x360 - 0x58];
    float fCurrentWeatherPct;
    char pad364[0x394 - 0x364];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140655f60
bool Sky::UpdateSkyStaticReference(SkyStaticRefData& data)
{
    bool bResult = false;
    BSPointerHandle<TESObjectREFR> hRef = data.hRef;
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
    if (spRef && spRef->Get3D()) {
        SkyStaticFindFunctor functor(spRef->data.objectReference);
        float fCurrentAlpha = 0.0f;
        float fLastAlpha = 0.0f;
        if (pCurrentWeather) {
            if (GetFlag(22)) {
                functor.bFound = data.bInCurrentWeather;
            } else {
                pCurrentWeather->ForEachSkyStatic(functor);
                if (functor.bFound) {
                    data.bInCurrentWeather = true;
                } else {
                    data.bInCurrentWeather = false;
                }
            }
            if (functor.bFound) {
                fCurrentAlpha = 1.0f;
                functor.bFound = false;
            }
        } else {
            data.bInCurrentWeather = false;
        }
        if (pLastWeather) {
            if (GetFlag(22)) {
                functor.bFound = data.bInLastWeather;
            } else {
                pLastWeather->ForEachSkyStatic(functor);
                if (functor.bFound) {
                    data.bInLastWeather = true;
                } else {
                    data.bInLastWeather = false;
                }
            }
            if (functor.bFound) {
                fLastAlpha = 1.0f;
            }
        } else {
            data.bInLastWeather = false;
        }
        float fAlpha = (1.0f - fCurrentWeatherPct) * fLastAlpha + fCurrentWeatherPct * fCurrentAlpha;
        float fDeltaY = spRef->data.location.y - DAT_145aa4388->data.location.y;
        float fDeltaX = spRef->data.location.x - DAT_145aa4388->data.location.x;
        float fDistanceSquared = fDeltaY * fDeltaY;
        fDistanceSquared += fDeltaX * fDeltaX;
        float fDistance = sqrtf(fDistanceSquared);
        float fFadeStart = DAT_143718f10.uValue.f;
        if (fDistance < fFadeStart) {
            float fFadeLength = fSkyStaticFadeLength.uValue.f;
            float fFade = fDistance - (fFadeStart - fFadeLength);
            fFade = fFade > 0.0f ? fFade : 0.0f;
            fAlpha *= fFade / fFadeLength;
        }
        if (!GetFlag(22) || (fAlpha > 0.0f && fAlpha < 1.0f)) {
            BSShaderUtil::SetMaterialAlpha(spRef->Get3D(), fAlpha, false);
        }
        spRef->Get3D()->SetAppCulled(fAlpha < 0.01f);
        bResult = true;
    }
    if (spRef.m_pObject) {
        spRef.m_pObject->DecRefCount();
    }
    return bResult;
}
}   // namespace f4m_140655f60
