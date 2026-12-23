// src/f4staging/f4blk_1403a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1403ae880
namespace f4m_1403ae880 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned int uiPrevious;
  explicit MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
  ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

class NiColor {
public:
  float r, g, b;
  NiColor() {}
};
extern const NiColor DAT_143848c20;

inline unsigned char RedOf(unsigned int c) { return static_cast<unsigned char>(c); }
inline unsigned char GreenOf(unsigned int c) { return static_cast<unsigned char>(static_cast<unsigned short>(c) >> 8); }
inline unsigned char BlueOf(unsigned int c) { return static_cast<unsigned char>(c >> 16); }
inline void SetColor(NiColor &arColor, unsigned int c) {
  arColor.r = RedOf(c) * (1.0f / 255.0f);
  arColor.g = GreenOf(c) * (1.0f / 255.0f);
  arColor.b = BlueOf(c) * (1.0f / 255.0f);
}
inline void ModulateColor(NiColor &arColor, unsigned int c) {
  arColor.r *= RedOf(c) * (1.0f / 255.0f);
  arColor.g *= GreenOf(c) * (1.0f / 255.0f);
  arColor.b *= BlueOf(c) * (1.0f / 255.0f);
}

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  void Set(T *apObject) {
    T *pold = m_pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
  }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long m_uiRefCount;
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern ObjectRefHandle DAT_1438cce04;
struct BSHandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern BSHandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.uiHandle) {
      unsigned int uiindex = aHandle.uiHandle & 0x1fffff;
      unsigned int uiage = aHandle.uiHandle & 0x3e00000;
      BSHandleEntry &entry = DAT_1438cd030[uiindex];
      spSmartPointerOut.Set(static_cast<T *>(entry.pObject));
      if (!(entry.uiState & 0x4000000) || (entry.uiState & 0x3e00000) != uiage ||
          (static_cast<unsigned int>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != uiindex) {
        spSmartPointerOut.Set(0);
        aHandle.uiHandle = 0;
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.m_pObject != 0;
  }
};

class NiLight : public NiRefObject {
public:
  char avObject[0x11c];
  NiColor m_kDiff;
};
struct REFR_LIGHT {
  NiPointer<NiLight> spLight;
  NiPointer<NiRefObject> spShadow;
  float fFade;
};

class TESBoundObject : public TESForm {};
struct OBJ_LIGH {
  int time;
  unsigned int radius;
  unsigned int color;
};
class TESObjectLIGH : public TESBoundObject {
public:
  char components[0x128];
  OBJ_LIGH data;
  char more[0x4c];
  NiColor EmittanceColor;
};

class TESWeather : public TESForm {
public:
  enum ColorTime {};
  enum ColorType { COLOR_TYPE_EFFECT_LIGHTING = 9 };
};
class TESRegion : public TESForm {
public:
  char regionData[0x18];
  TESWeather *pCurrentWeather;
  NiColor EmittanceColor;
  TESWeather *SelectWeather() const;
  void SetCurrentWeather(TESWeather *apWeather);
};
extern TESForm *FUN_140152c90(unsigned int aiSearchID);

enum { FORM_ID_LIGH = 0x22, FORM_ID_REGN = 0x3d };

class Sky {
public:
  struct COLOR_BLEND {
    unsigned int data[8];
  };
  char skyData[0x378];
  float fFlash;
  static Sky *GetInstance();
  void FillColorBlend(COLOR_BLEND &aColorBlend, TESWeather::ColorTime &aeTime1, TESWeather::ColorTime &aeTime2,
                      float aWeatherPct);
  void FillColorBlendColors(COLOR_BLEND &aColorBlend, TESWeather *apCurrentWeather, TESWeather *apLastWeather,
                            TESWeather::ColorType aeColorType, TESWeather::ColorTime &aeTime1,
                            TESWeather::ColorTime &aeTime2);
  void SetColor(NiColor &aColor, COLOR_BLEND *apColorBlend, float afAddFlash) const;
};
extern Setting DAT_143718e08;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0xb0];
  TESBoundObject *pObjectReference;
  TESForm *GetEmittanceSource();
  bool GetLight(REFR_LIGHT &arLightOut) const;
};

class TES {
public:
  char tesData[0x48];
  TESForm *pEmittanceSource;
};
extern TES *DAT_1458d3300;

class BSTScatterTableIteratorBase {
public:
  ~BSTScatterTableIteratorBase() {}
};

template <class K, class V, template <class, class> class Table> class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *pNext;
  };
  static bool AtOccupiedOrEnd(const Entry *e, const Entry *l) { return e >= l || e->pNext; }
  struct iterator : BSTScatterTableIteratorBase {
    Entry *pCurrent;
    Entry *pEnd;
    iterator(Entry *e, Entry *l) : pCurrent(e), pEnd(l) {}
    void operator++() {
      do {
        ++pCurrent;
      } while (pCurrent < pEnd && !pCurrent->pNext);
    }
    bool operator!=(const iterator &rhs) const { return pCurrent != rhs.pCurrent; }
    void Get(K &arKey, V &arValue) const {
      if (pCurrent) {
        arKey = pCurrent->key;
        arValue = pCurrent->value;
      }
    }
  };
  char policy[0xc];
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiLastFree;
  Entry *pSentinel;
  void *pAllocator;
  Entry *pEntries;
  iterator begin() {
    Entry *e = 0;
    Entry *l = 0;
    if (pEntries) {
      l = pEntries + uiSize;
      e = pEntries;
      while (!AtOccupiedOrEnd(e, l))
        ++e;
    }
    return iterator(e, l);
  }
  iterator end() {
    Entry *l = pEntries ? pEntries + uiSize : 0;
    return iterator(l, l);
  }
};

struct LOADED_CELL_DATA {
  BSTHashMap<ObjectRefHandle, TESForm *, BSTDefaultScatterTable> EmittanceSourceRefMap;
  BSTHashMap<ObjectRefHandle, NiRefObject *, BSTDefaultScatterTable> EmittanceLightRefMap;
};

class TESObjectCELL : public TESForm {
public:
  char cellData[0xb0];
  LOADED_CELL_DATA *pLoadedData;
  void UpdateActivateParents();
  void UpdateAllRefsLoaded();
  void UpdateManagedNodes(float afTime);
};

static __forceinline TESWeather *GetRegionWeather(TESRegion *apRegion) {
  TESWeather *pweather = apRegion->pCurrentWeather;
  if (!pweather) {
    pweather = apRegion->SelectWeather();
    apRegion->SetCurrentWeather(pweather);
    if (!pweather)
      pweather = dynamic_cast<TESWeather *>(FUN_140152c90(0x15e));
  }
  return pweather;
}

// src: PC_PDB_2019 0x1403ae880
void TESObjectCELL::UpdateManagedNodes(float afTime) {
  MemoryContextScope context(0x67);
  UpdateActivateParents();
  if (pLoadedData) {
    for (BSTHashMap<ObjectRefHandle, TESForm *, BSTDefaultScatterTable>::iterator iter = pLoadedData->EmittanceSourceRefMap.begin(),
                                                                                    last = pLoadedData->EmittanceSourceRefMap.end();
         iter != last;) {
      ObjectRefHandle href(DAT_1438cce04);
      TESForm *psource = 0;
      iter.Get(href, psource);
      ++iter;
      if (psource) {
        const ENUM_FORM_ID eformtype = static_cast<ENUM_FORM_ID>(psource->cFormType);
        switch (eformtype) {
        case FORM_ID_REGN: {
          TESRegion *pregion = static_cast<TESRegion *>(psource);
          TESWeather *pweather = GetRegionWeather(pregion);
          if (pweather) {
            Sky *psky = Sky::GetInstance();
            Sky::COLOR_BLEND colorblend;
            TESWeather::ColorTime aeTime1;
            TESWeather::ColorTime aeTime2;
            psky->FillColorBlend(colorblend, aeTime1, aeTime2, 1.0f);
            psky->FillColorBlendColors(colorblend, pweather, pweather, TESWeather::COLOR_TYPE_EFFECT_LIGHTING, aeTime1,
                                       aeTime2);
            psky->SetColor(pregion->EmittanceColor, &colorblend, DAT_143718e08.uValue.f * psky->fFlash);
          }
          break;
        }
        case FORM_ID_LIGH: {
          TESObjectLIGH *plight = static_cast<TESObjectLIGH *>(psource);
          SetColor(plight->EmittanceColor, plight->data.color);
          break;
        }
        }
      }
    }
    for (BSTHashMap<ObjectRefHandle, NiRefObject *, BSTDefaultScatterTable>::iterator iter = pLoadedData->EmittanceLightRefMap.begin(),
                                                                                        last = pLoadedData->EmittanceLightRefMap.end();
         iter != last;) {
      ObjectRefHandle href(DAT_1438cce04);
      NiRefObject *pnode = 0;
      iter.Get(href, pnode);
      ++iter;
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
      if (pnode && spref) {
        NiColor emitcolor(DAT_143848c20);
        TESForm *psource = spref->GetEmittanceSource();
        if (!psource)
          psource = DAT_1458d3300->pEmittanceSource;
        if (psource) {
          const ENUM_FORM_ID eformtype = static_cast<ENUM_FORM_ID>(psource->cFormType);
          switch (eformtype) {
          case FORM_ID_REGN: {
            TESRegion *pregion = static_cast<TESRegion *>(psource);
            TESWeather *pweather = GetRegionWeather(pregion);
            if (pweather) {
              Sky *psky = Sky::GetInstance();
              Sky::COLOR_BLEND colorblend;
              TESWeather::ColorTime aeTime1;
              TESWeather::ColorTime aeTime2;
              psky->FillColorBlend(colorblend, aeTime1, aeTime2, 1.0f);
              psky->FillColorBlendColors(colorblend, pweather, 0, TESWeather::COLOR_TYPE_EFFECT_LIGHTING, aeTime1,
                                         aeTime2);
              psky->SetColor(emitcolor, &colorblend, DAT_143718e08.uValue.f * psky->fFlash);
            }
            break;
          }
          case FORM_ID_LIGH:
            SetColor(emitcolor, static_cast<TESObjectLIGH *>(psource)->data.color);
            break;
          }
        }
        if (spref->pObjectReference->cFormType == FORM_ID_LIGH) {
          ModulateColor(emitcolor, static_cast<TESObjectLIGH *>(spref->pObjectReference)->data.color);
          REFR_LIGHT lightData;
          if (spref->GetLight(lightData) && lightData.spLight)
            lightData.spLight->m_kDiff = emitcolor;
        }
      }
    }
  }
  UpdateAllRefsLoaded();
}
}   // namespace f4m_1403ae880
