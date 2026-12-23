// src/f4staging/f4blk_140c60000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140c6a630
namespace f4m_140c6a630 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
class ShadowSceneNode;

extern float DAT_1438c7bd8;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class NiMemObject {
public:
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 16, true);
  }
};

class NiRefObject : public NiMemObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *rhs) {
    if (ptr != rhs) {
      T *old = ptr;
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

struct NiColor {
  float r, g, b;
  NiColor operator*(float f) const { return NiColor(r * f, g * f, b * f); }
  NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
};
class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {
public:
  void AttachChild(NiAVObject *object, bool first) {
    struct Methods {
      void *previous[58];
      void (*attach)(NiNode *, NiAVObject *, bool);
    };
    (*reinterpret_cast<Methods **>(this))->attach(this, object, first);
  }
};
class NiLight : public NiAVObject {
public:
  char sceneData[0x120 - 0x10];
  NiColor m_kAmb, m_kDiff, m_kSpec;
  float m_fDimmer;
};
class NiPointLight : public NiLight {
public:
  NiPointLight();
  char pointData[0x190 - 0x148];
};
class BSLight : public NiRefObject {};
class TESForm {
public:
  virtual ~TESForm();
};
class TESObjectLIGH : public TESForm {
public:
  char formData[0x150 - 8];
  unsigned color;
  char lightData[0x180 - 0x154];
  float fFade;
};
extern TESForm *FUN_140152c90(unsigned);
extern BSLight *FUN_14280f280(ShadowSceneNode *, NiLight *, bool);
extern ShadowSceneNode *DAT_146721b70;
struct REFR_LIGHT {
  NiPointer<NiLight> spLight;
  NiPointer<BSLight> spBSLight;
  float fWantDimmer;
};
class MagicLight {
  NiPointer<NiNode> pParent;
  TESObjectLIGH *pLightObject;
  REFR_LIGHT LightData;
  void Init(unsigned aiLightID, NiAVObject *apObj);
};
// src: PC_PDB_2019 0x140c6a630
void MagicLight::Init(unsigned aiLightID, NiAVObject *apObj) {
  MemoryContext context(0x5c);
  pLightObject = dynamic_cast<TESObjectLIGH *>(FUN_140152c90(aiLightID));
  if (pLightObject) {
    LightData.spLight = new NiPointLight;
    LightData.fWantDimmer = 1.0f;
    unsigned color = pLightObject->color;
    NiColor diffuse((unsigned char)color,
                    (unsigned char)((unsigned short)color >> 8),
                    (unsigned char)(color >> 16));
    LightData.spLight->m_kDiff = diffuse * (1.0f / 255.0f);
    LightData.spLight->m_kSpec = NiColor(500, 0, 0);
    LightData.spLight->m_fDimmer = pLightObject->fFade;
    if (DAT_146721b70)
      LightData.spBSLight =
          FUN_14280f280(DAT_146721b70, LightData.spLight.ptr, true);
    pParent = static_cast<NiNode *>(apObj);
    pParent->AttachChild(LightData.spLight.ptr, true);
  }
}
}   // namespace f4m_140c6a630

// @f4 0x140c6ac60
namespace f4m_140c6ac60 {
// src: PC_PDB_2019 0x140c6ac60
class ActiveEffect
{
public:
    virtual void* Fn00(unsigned int auiFlags);
    virtual void Fn01(); virtual void Fn02(); virtual void Fn03(); virtual void Fn04();
    virtual void Fn05(); virtual void Fn06(); virtual void Fn07(); virtual void Fn08();
    virtual void Fn09(); virtual void Fn10(); virtual void Fn11(); virtual void Fn12();
    virtual void Fn13(); virtual void Fn14();
    virtual int Compare(const ActiveEffect* apOther) const; // slot 15
    volatile long iRefCount;   // +0x08
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->iRefCount); }
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->iRefCount); }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            pPtr->Fn00(1);
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct EffectArrayBase_140c6ac60
{
    bool FUN_141b10e10(const BSTArrayBase::IAllocatorFunctor& arAllocator, void* apData, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize); // BSTArrayBase::InsertUninitialized
    uint32_t size;
};

template <class T> class EffectArray_140c6ac60 : public BSTArrayHeapAllocator, public EffectArrayBase_140c6ac60
{
public:
    T* Data() const { return (T*)data; }
};

static inline int CompareEffects_140c6ac60(const BSTSmartPointer<ActiveEffect>& arA, const BSTSmartPointer<ActiveEffect>& arB)
{
    if (arA.pPtr && arB.pPtr)
        return arA->Compare(arB.pPtr);
    return 0;
}

class ActiveEffectList
{
public:
    void Insert(ActiveEffect& arEffect);
    EffectArray_140c6ac60<BSTSmartPointer<ActiveEffect> > DataA;   // +0x00
    unsigned char ucIterating;                                      // +0x18
};

void ActiveEffectList::Insert(ActiveEffect& arEffect)
{
    BSTSmartPointer<ActiveEffect> spEffect(&arEffect);
    unsigned int uiSize = DataA.size;
    unsigned int uiIndex = 0xFFFFFFFF;
    if (uiSize == 0)
        uiIndex = 0;
    else
    {
        int iLow = 0;
        int iHigh = uiSize - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            unsigned int uiMid = ((iHigh - iLow) >> 1) + iLow;
            int iCompare = CompareEffects_140c6ac60(spEffect, DataA.Data()[uiMid]);
            if (iCompare > 0)
                iLow = uiMid + 1;
            else if (iCompare < 0)
                iHigh = uiMid - 1;
            else
                uiIndex = uiMid;
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    if (uiIndex != 0xFFFFFFFF)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(&DataA);
        if (DataA.FUN_141b10e10(kAllocator, DataA.data, DataA.capacity, uiIndex, sizeof(BSTSmartPointer<ActiveEffect>)))
        {
            BSTSmartPointer<ActiveEffect>* pSlot = &DataA.Data()[uiIndex];
            if (pSlot)
                new (pSlot) BSTSmartPointer<ActiveEffect>(spEffect);
        }
    }
}
}   // namespace f4m_140c6ac60
