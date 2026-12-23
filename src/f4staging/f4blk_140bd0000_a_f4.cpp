// src/f4staging/f4blk_140bd0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140bda7e0
namespace f4m_140bda7e0 {
class NiAVObject : public NiRefObject {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &other) {
    T *object = other.m_pObject;
    if (object)
      object->IncRefCount();
    m_pObject = object;
  }
  void Release(T *object) {
    if (object)
      object->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = m_pObject;
    T *next = other.m_pObject;
    if (old != next) {
      if (next)
        next->IncRefCount();
      m_pObject = next;
      Release(old);
    }
    return *this;
  }
  ~NiPointer() { Release(m_pObject); }
  operator T *() const { return m_pObject; }
};

class BGSKeyword;
extern BGSKeyword *DAT_1459dc4b0;
// The keyword subobject takes a keyword and a context in its second virtual slot.
class KeywordInterface {
public:
  virtual ~KeywordInterface();
  virtual bool HasKeyword(BGSKeyword *, void *);
};
// The reference returns its scene object through virtual slot 140.
static inline NiAVObject *Get3D(TESObjectREFR *ref) {
  typedef NiAVObject *(*Getter)(TESObjectREFR *);
  return (*reinterpret_cast<Getter **>(ref))[140](ref);
}
class BGSBodyPart;
class BGSBodyPartData {
public:
  template <class F> void ForEachPart(const F &);
};
extern BGSBodyPartData *FUN_140d6fdc0(const Actor *self);
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    bool RemoveElements(void *, unsigned, int);
    void ObjectRelease(Value *, void *);
  };
  ObjectInterface *pObjectInterface;
  unsigned type;
  void *pData;
  unsigned __int64 dataAux;
  Value() : pObjectInterface(0), type(0) {}
  bool HasFlag(unsigned bit) const { return (type >> bit) & 1; }
  ~Value() {
    if (HasFlag(6))
      pObjectInterface->ObjectRelease(this, pData);
  }
};
} // namespace GFx
} // namespace Scaleform
class BSGFxObject;
// The call passes the address of the local array value.
extern bool FUN_1420f0b10(BSGFxObject *, const char *, Scaleform::GFx::Value *);
class VatsEffectTarget {
public:
  long refCount;
  char targetData[0xa8 - 4];
  VatsEffectTarget(NiAVObject *);
  ~VatsEffectTarget();
  void AddTargetObject(const NiPointer<NiAVObject> &);
  long IncRef() { return _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
  static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  __forceinline BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  __forceinline ~BSTSmartPointer() {
    if (ptr && ptr->DecRef() == 0)
      delete ptr;
  }
  __forceinline BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.ptr != ptr) {
      T *old = ptr;
      if (rhs.ptr)
        rhs.ptr->IncRef();
      ptr = rhs.ptr;
      if (old && old->DecRef() == 0)
        delete old;
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

template <int N> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heapStorage;
    unsigned char localStorage[N];
  };
  void *QBuffer() { return local ? (void *)localStorage : heapStorage; }
};

template <class T> inline T *ArrayData(BSTArray<T, BSTArrayHeapAllocator> &array) {
  return static_cast<T *>(array.data);
}

namespace VATSMenuPrivate {
struct TargetHeading {
  unsigned index;
  float heading;
};

struct PartInfo {
  const BGSBodyPart *pPart;
  NiPointer<NiAVObject> spPartObj;
  BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
  char displayState[0x38 - 0x18];
};
class FXPartInfo {
public:
  virtual ~FXPartInfo();
};
typedef BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896>> PartArray;
class VatsMenuObj {
  char displayBase[8];

public:
  char displayObject[0x220 - 8];
  BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;
  BSTArray<TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;
  char headingState[0x280 - 0x250];
  BSTArray<FXPartInfo *, BSTSmallArrayHeapAllocator<128>> FXPartsA;
  PartArray TargetBodyPartsA;
  char QueuedActions[0x1230 - 0x6a0];
  unsigned uiHeadingTargetIndex;
  unsigned uiSelectedPartIndex;
  char shaderState[0x15ac - 0x1238];
  float fPartChanceUpdateTimer;
  char timers[0x15cf - 0x15b0];
  bool bMeleeAttacking;

private:
  void CollectTargetableParts();
};
} // namespace VATSMenuPrivate
using namespace VATSMenuPrivate;
struct lambda_eef387d645cbda73c6cac67e00eaf5b4 {
  VatsMenuObj *menu;
  const bool &brestricted;
  Actor *&ptargetActor;
  NiPointer<NiAVObject> &sptarget3D;
  bool operator()(const BGSBodyPart &) const;
};
extern BGSBodyPart *FUN_14055f600(const BGSBodyPartData *, int);
extern void FUN_140be6700(PartArray *, unsigned, unsigned);
// The array receives a null part and a copy of the scene pointer by value.
extern unsigned FUN_140be0010(PartArray *, decltype(nullptr), NiPointer<NiAVObject>);
extern float DAT_143782d78;
extern const char DAT_142d27e68[];
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 66; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// The menu object precedes the output reference in the member call.
// @f4-second-body 0x140bdb7a0
bool FUN_140bdb7a0(VATSMenuPrivate::VatsMenuObj *self, NiPointer<TESObjectREFR> &aspTarget) {
  if (self->uiHeadingTargetIndex < self->TargetsByHeadingA.size) {
    unsigned index = ArrayData(self->TargetsByHeadingA)[self->uiHeadingTargetIndex].index;
    aspTarget = ArrayData(self->TargetsA)[index];
  } else if (aspTarget.m_pObject) {
    TESObjectREFR *old = aspTarget.m_pObject;
    aspTarget.m_pObject = nullptr;
    aspTarget.Release(old);
  }
  return aspTarget != nullptr;
}

// src: PC_PDB_2019 0x140bda7e0
void VatsMenuObj::CollectTargetableParts() {
  MemoryContext context;
  Scaleform::GFx::Value gfxpartInfosA;
  FUN_1420f0b10(reinterpret_cast<BSGFxObject *>(displayObject), DAT_142d27e68, &gfxpartInfosA);
  gfxpartInfosA.pObjectInterface->RemoveElements(gfxpartInfosA.pData, 0, -1);
  if (FXPartsA.QBuffer()) {
    unsigned count = FXPartsA.size;
    FXPartInfo **it = static_cast<FXPartInfo **>(FXPartsA.QBuffer());
    if (count) {
      size_t n = count;
      do {
        delete *it;
        ++it;
      } while (--n);
    }
    FXPartsA.size = 0;
  }
  uiSelectedPartIndex = ~0u;
  fPartChanceUpdateTimer = DAT_143782d78;
  auto &targetParts = TargetBodyPartsA;
  if (targetParts.QBuffer()) {
    FUN_140be6700(&targetParts, 0, targetParts.size);
    targetParts.size = 0;
  }
  NiPointer<TESObjectREFR> sptarget;
  if (FUN_140bdb7a0(this, sptarget)) {
    Actor *ptargetActor =
        sptarget.m_pObject->cFormType == 65 ? static_cast<Actor *>(sptarget.m_pObject) : 0;
    BGSBodyPartData *parts = ptargetActor ? FUN_140d6fdc0(ptargetActor) : 0;
    NiPointer<NiAVObject> sptarget3D(Get3D(sptarget));
    if (sptarget3D.m_pObject) {
      if (parts) {
        bool brestricted =
            reinterpret_cast<KeywordInterface *>(static_cast<IKeywordFormBase *>(sptarget.m_pObject))
                ->HasKeyword(DAT_1459dc4b0, 0);
        lambda_eef387d645cbda73c6cac67e00eaf5b4 collector = {this, brestricted, ptargetActor,
                                                             sptarget3D};
        if (bMeleeAttacking) {
          if (BGSBodyPart *part = FUN_14055f600(parts, 1))
            collector(*part);
        }
        parts->ForEachPart(collector);
      } else {
        unsigned index = FUN_140be0010(&targetParts, nullptr, sptarget3D);
        BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> effect(
            new VatsEffectTarget(0));
        effect->AddTargetObject(sptarget3D);
        static_cast<PartInfo *>(targetParts.QBuffer())[index].spVatsEffectTarget = effect;
      }
    }
  }
}
}   // namespace f4m_140bda7e0

// @f4 0x140bdabc0
namespace f4m_140bdabc0 {
// src: PC_PDB_2019 0x140bdabc0

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

namespace VATSMenuPrivate {

class VatsMenuObj {
public:
    enum ArrayIterDirection { kForward = 0, kBackward = 1 };

    unsigned int FindNewPartSelection(ArrayIterDirection aeIterDir);

private:
    bool GetCurrentTarget(NiPointer<TESObjectREFR>& arspTarget);

    uint8_t unk0000[0x698];
    unsigned int uiPartCount;
    uint8_t unk069c[0x1234 - 0x069c];
    int iSelectedPart;
};

// Wraps an index into [0, count).
inline int WrapIndex140bdabc0(int aiIndex, int aiCount)
{
    if (aiCount > 0) {
        if (aiIndex < 0)
            aiIndex = aiCount - (-1 - aiIndex) % aiCount - 1;
        else if (aiIndex >= aiCount)
            aiIndex = aiIndex % aiCount;
    }
    return aiIndex;
}

// The next body part to select from the current one in the given direction (-1 when there is no target).
unsigned int VatsMenuObj::FindNewPartSelection(ArrayIterDirection aeIterDir)
{
    unsigned int uiNewPart = 0xffffffff;
    NiPointer<TESObjectREFR> spTarget;
    GetCurrentTarget(spTarget);
    if (spTarget && uiPartCount) {
        int iStep = aeIterDir == kForward ? 1 : -1;
        for (unsigned int i = 1; i < uiPartCount && uiNewPart == 0xffffffff; ++i)
            uiNewPart = WrapIndex140bdabc0(iSelectedPart + iStep * (int)i, (int)uiPartCount);
        return uiNewPart;
    }
    return 0xffffffff;
}

}
}   // namespace f4m_140bdabc0
