// src/f4staging/f4blk_140c70000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x140c7f760
namespace f4m_140c7f760 {
// src: PC_PDB_2019 0x140c7f760

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lCount = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if ((lCount & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESForm {
public:
    virtual ~TESForm();
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& rhs) {
        T* pOld = m_pObject;
        if (pOld != rhs.m_pObject) {
            if (rhs.m_pObject) rhs.m_pObject->IncRefCount();
            m_pObject = rhs.m_pObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iHandle(rhs.iHandle) {}
    unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BGSExplosion;
class HandleManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Explosion : public TESObjectREFR {
public:
    BGSExplosion* GetExplosionBase();
    // Handle of the reference that caused the explosion; the members before it are not modelled here.
    enum { kOwnerHandleOffset = 0x590 };
    unsigned int GetOwnerHandle() const { return *(const unsigned int*)((const char*)this + kOwnerHandleOffset); }
};

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

// unbound resolver for reference handles
__declspec(noalias) bool FUN_14000ac90(const unsigned int* apHandle, NiPointer<TESObjectREFR>& aspOut);

inline NiPointer<TESObjectREFR> GetOwnerRef(unsigned int auiHandle)
{
    NiPointer<TESObjectREFR> sp;
    FUN_14000ac90(&auiHandle, sp);
    return sp;
}

class FindExplosionFunctor {
public:
    BSContainer::ForEachResult operator()(BSPointerHandle<Explosion> ahExplosion);
    BGSExplosion* pExplosionBase;
    NiPointer<TESObjectREFR> spOwner;
    NiPointer<Explosion> spFoundExplosion;
};

BSContainer::ForEachResult FindExplosionFunctor::operator()(BSPointerHandle<Explosion> ahExplosion)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    NiPointer<Explosion> spexplosion;
    BSPointerHandleManagerInterface<Explosion, HandleManager>::GetSmartPointer(ahExplosion, spexplosion);
    if (spexplosion && spexplosion->GetExplosionBase() == pExplosionBase
        && GetOwnerRef(spexplosion->GetOwnerHandle()) == spOwner) {
        spFoundExplosion = spexplosion;
        eResult = BSContainer::kStop;
    }
    return eResult;
}
}   // namespace f4m_140c7f760

// @f4 0x140c7f980
namespace f4m_140c7f980 {
extern const unsigned DAT_1438cce04;
class MagicTarget;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  struct Methods {
    void *precedingMethods[125];
    MagicTarget *(*GetMagicTarget)(TESObjectREFR *);
  };
  MagicTarget *GetMagicTarget() {
    return (*reinterpret_cast<Methods **>(this))->GetMagicTarget(this);
  }
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

class Actor;
class Explosion;
class BGSExplosion;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>
    ExplosionHandle;
class Actor : public TESObjectREFR {
public:
  ActorHandle GetActorHandle() throw();
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
class FindExplosionFunctor {
public:
  BGSExplosion *pExplosionBase;
  NiPointer<TESObjectREFR> spOwner;
  NiPointer<Explosion> spFoundExplosion;
  FindExplosionFunctor(BGSExplosion *base, Actor *owner)
      : pExplosionBase(base), spOwner(owner) {}
  BSContainer::ForEachResult operator()(ExplosionHandle) throw();
};
struct IteratorBase {
  ~IteratorBase() {}
};
template <class T> struct ArrayIterator : IteratorBase {
  T *current;
  explicit ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  bool operator!=(const ArrayIterator &rhs) const {
    return current != rhs.current;
  }
  ArrayIterator &operator++() {
    ++current;
    return *this;
  }
};
template <class T> struct ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArrayIterator<T> begin() {
    T *p = 0;
    if (size)
      p = static_cast<T *>(data);
    return ArrayIterator<T>(p);
  }
  ArrayIterator<T> end() {
    return ArrayIterator<T>(!size ? 0 : static_cast<T *>(data) + size);
  }
};
class Explosion : public TESObjectREFR {
public:
  char explosionState[0x590 - 0x30];
  ObjectHandle hOwner;
  ObjectHandle hExplodedRef;
  BGSExplosion *GetExplosionBase() throw();
  NiPointer<TESObjectREFR> GetOwner() const {
    NiPointer<TESObjectREFR> owner;
    const ObjectHandle ownerHandle = hOwner;
    RefrHandles::GetSmartPointer(ownerHandle, owner);
    return owner;
  }
  ObjectHandle hCreatedRef;
  class Manager {
  public:
    unsigned managerState;
    BSSpinLock ExplosionLock;
    ExplosionArray<ExplosionHandle> Explosions;
    __forceinline void ForEachExplosion(FindExplosionFunctor &visitor) {
      BSAutoLock<BSSpinLock> guard(ExplosionLock);
      for (auto &explosion : Explosions)
        if (visitor(explosion) != BSContainer::Continue)
          break;
    }
  };
};
// @f4-second-body 0x140c7f760
BSContainer::ForEachResult
FindExplosionFunctor::operator()(ExplosionHandle ahExplosion) throw() {
  BSContainer::ForEachResult result = BSContainer::Continue;
  NiPointer<Explosion> spexplosion;
  BSPointerHandleManagerInterface<Explosion, HandleManager>::GetSmartPointer(
      ahExplosion, spexplosion);
  if (spexplosion &&
      spexplosion.m_pObject->GetExplosionBase() == pExplosionBase &&
      spexplosion.m_pObject->GetOwner().m_pObject == spOwner.m_pObject) {
    spFoundExplosion = spexplosion.m_pObject;
    result = BSContainer::Stop;
  }
  return result;
}
extern Explosion::Manager *DAT_145a6ad70;
class EffectSetting {
public:
  char formData[0x70];
  struct EffectSettingData {
    char effectData[0x78];
    BGSExplosion *pExplosion;
  } data;
};
namespace ActiveEffectFactory {
struct CheckTargetArgs {
  MagicTarget *pTarget;
  Actor *pCaster;
  float fMagnitude;
  EffectSetting *pEffect;
};
} // namespace ActiveEffectFactory
class ScriptedRefEffect {
public:
  static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs &arArgs);
};
// src: PC_PDB_2019 0x140c7f980
bool ScriptedRefEffect::CheckTarget(
    ActiveEffectFactory::CheckTargetArgs &arArgs) {
  bool valid = false;
  if (arArgs.pEffect && arArgs.pEffect->data.pExplosion) {
    const ActorHandle hcaster =
        arArgs.pCaster ? ActorHandle(arArgs.pCaster->GetActorHandle())
                       : ActorHandle();
    NiPointer<Actor> caster;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hcaster, caster);
    FindExplosionFunctor findExplosion(arArgs.pEffect->data.pExplosion,
                                       caster.m_pObject);
    DAT_145a6ad70->ForEachExplosion(findExplosion);
    if (findExplosion.spFoundExplosion) {
      const ObjectHandle targetHandle =
          findExplosion.spFoundExplosion.m_pObject->hCreatedRef;
      NiPointer<TESObjectREFR> sptarget;
      RefrHandles::GetSmartPointer(targetHandle, sptarget);
      valid =
          sptarget && sptarget.m_pObject->GetMagicTarget() == arArgs.pTarget;
    }
  }
  return valid;
}
}   // namespace f4m_140c7f980

// @f4 0x140c7fcf0
namespace f4m_140c7fcf0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

void* GetLightBaseForm(const void* form);

class ActiveEffectBase_FUN_140c4e360 {
public:
    ActiveEffectBase_FUN_140c4e360(void* caster, void* target, void* effect) throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
};

class ScriptEffect : public ActiveEffectBase_FUN_140c4e360 {
public:
    ScriptEffect(void* caster, void* target, void* effect)
        : ActiveEffectBase_FUN_140c4e360(caster, target, effect), lightBase(GetLightBaseForm(effect)), unkA0(0) {}
    virtual ~ScriptEffect() {}
    void* lightBase; // 98
    void* unkA0;
};

class ScriptedRefEffect : public ScriptEffect {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    ScriptedRefEffect(void* caster, void* target, void* effect) : ScriptEffect(caster, target, effect) {}
    virtual ~ScriptedRefEffect() {}
};

ScriptedRefEffect* FUN_140c7fcf0(void* caster, void* target, void* effect)
{
    ContextSave context(0x5c);
    ScriptedRefEffect* result = new ScriptedRefEffect(caster, target, effect);
    context.Restore();
    return result;
}
}   // namespace f4m_140c7fcf0

// @f4 0x140c7ffb0
namespace f4m_140c7ffb0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* heap);
void FUN_141b10d00(BSTArrayBase* base);

struct PtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase count;
    PtrArray()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&count);
    }
};

struct IdPair {
    int32_t id;
    uint8_t flagA;
    uint8_t flagB;
    IdPair() : id(-1), flagA(0), flagB(0) {}
};

struct TailData {
    int32_t unk108;
    float scale0;
    uint64_t unk110;
    void* unk118;
    TailData() : unk108(0), scale0(1.0f), unk110(0x3f800000), unk118(0) {}
};

class EffectBase_FUN_140c7ba00 {
public:
    EffectBase_FUN_140c7ba00();
    virtual ~EffectBase_FUN_140c7ba00();
    uint8_t unk08[0x40];
};

class EffectData_FUN_1401cc590 {
public:
    EffectData_FUN_1401cc590();
    uint8_t unk00[0x20];
};

class ShaderReferenceEffect : public EffectBase_FUN_140c7ba00 {
public:
    ShaderReferenceEffect();
    virtual ~ShaderReferenceEffect();

    EffectData_FUN_1401cc590 data48;    // +0x48
    PtrArray array68;                   // +0x68
    PtrArray array80;                   // +0x80
    PtrArray array98;                   // +0x98
    PtrArray arrayB0;                   // +0xb0
    IdPair ids;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    TailData tail;                      // +0x108
};

ShaderReferenceEffect::ShaderReferenceEffect()
    : unkD0(0), unkD8(0), unkE0(0), unkE8(0), unkF0(0), unkF8(0), unk100(0)
{
}
}   // namespace f4m_140c7ffb0
