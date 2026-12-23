// src/f4staging/f4blk_142820000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x142826550
namespace f4m_142826550 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};
struct BSNonReentrantSpinLock {
  long lLock;
  void Lock() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() {
    _mm_mfence();
    _InterlockedExchange(&lLock, 0);
  }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    unsigned int uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (uiNewRefCount == 0)
      DeleteThis();
  }
};
class NiTexture : public NiRefObject {};
class BSTextureSet : public NiRefObject {};

template <class T> class NiPointer {
public:
  T *m_pObject;
  operator T *() const { return m_pObject; }
  NiPointer &operator=(T *pObject) {
    T *pOld = m_pObject;
    if (pOld != pObject) {
      if (pObject)
        pObject->IncRefCount();
      m_pObject = pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
};

namespace BSTextureDB {
struct DBTraits;
}
namespace BSResource {
struct EntryBase;
template <class T> class EntryDB;
template <class D, class DB> struct EntryDBTraits {
  struct CArgs;
};
struct EntryBase {
  unsigned int uiFile, uiExt, uiDir;
  unsigned int Ctrl;
  void *pStream;
};
template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
};
template <class E> class EntryQueue {
public:
  unsigned __int64 lock;
  E *head;
  E **tail;
  void Push(E *apEntry);
};
struct EntryDBBaseUtil {
  static bool ReleaseEntryAction(EntryBase *apEntry);
};
} // namespace BSResource
typedef BSResource::Entry<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<
        BSTextureDB::DBTraits,
        BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>
    TextureEntry;

struct TextureDBState {
  unsigned char precedingState[0x22700];
  struct {
    BSResource::EntryQueue<TextureEntry> Buckets[64];
    volatile unsigned int uiStep;
    void Push(TextureEntry *apEntry, unsigned int auiStepDelay) {
      auiStepDelay += uiStep;
      auiStepDelay &= 63;
      Buckets[auiStepDelay].Push(apEntry);
    }
  } ReleaseQueueData;
};
extern TextureDBState *DAT_1458d0800;

namespace BSResource {
template <class E, class DB> class RHandleType {
public:
  E *pEntry;
  RHandleType() : pEntry(0) {}
  ~RHandleType() {
    if (pEntry) {
      E *released = pEntry;
      TextureDBState *state = DAT_1458d0800;
      if (EntryDBBaseUtil::ReleaseEntryAction(released))
        state->ReleaseQueueData.Push(released, 63);
    }
  }
};
} // namespace BSResource
typedef BSResource::RHandleType<TextureEntry,
                                BSResource::EntryDB<BSTextureDB::DBTraits> >
    TextureHandle;

extern NiTexture *DAT_146542000;
extern bool DAT_146722da0;

class BSShaderMaterial {
public:
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  unsigned char pad08[0x30];
};

class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
  virtual void PrefetchTextures(TextureHandle *apHandles,
                                BSTextureSet *apTextureSet);
  virtual void LoadPrefetchedTextures(BSTextureSet *apTextureSet,
                                      TextureHandle *apHandles);
  virtual void OnLoadTextureSet(BSTextureSet *apTextureSet);
  float kSpecularColor[4];
  NiPointer<NiTexture> spDiffuseTexture;
  NiPointer<NiTexture> spNormalTexture;
  NiPointer<NiTexture> spRimSoftLightingTexture;
  NiPointer<NiTexture> spSmoothnessSpecMaskTexture;
  NiPointer<NiTexture> spLookupTexture;
  int eTextureClampMode;
  NiPointer<BSTextureSet> spTextureSet;
  float fMaterialAlpha;
  float fRefractionPower;
  float fSmoothness;
  float fSpecularColorScale;
  float fFresnelPower;
  float fWetnessControl_SpecScale;
  float fWetnessControl_SpecPowerScale;
  float fWetnessControl_SpecMin;
  float fWetnessControl_EnvMapScale;
  float fWetnessControl_FresnelPower;
  float fWetnessControl_Metalness;
  float fSubSurfaceLightRolloff;
  float fRimLightPower;
  float fBackLightPower;
  float fLookupScale;
  BSNonReentrantSpinLock LoadTextureSetLock;
  void LoadTextureSet(const char *apcFilename, BSTextureSet *apTextureSet,
                      bool abDoXenonSpecularCheck);
};

// src: PC_PDB_2019 0x142826550
void BSLightingShaderMaterialBase::LoadTextureSet(const char *apcFilename,
                                                  BSTextureSet *apTextureSet,
                                                  bool abDoXenonSpecularCheck) {
  BSAutoLock<BSNonReentrantSpinLock> lock(LoadTextureSetLock);
  if (spDiffuseTexture == DAT_146542000 || !spDiffuseTexture) {
    if (apTextureSet)
      spTextureSet = apTextureSet;
    BSTextureSet *pTextureSet = spTextureSet;
    if (pTextureSet) {
      if (DAT_146722da0) {
        TextureHandle hprefetchTextures[10];
        PrefetchTextures(hprefetchTextures, pTextureSet);
        LoadPrefetchedTextures(pTextureSet, hprefetchTextures);
      } else {
        OnLoadTextureSet(pTextureSet);
      }
    }
  }
}
}   // namespace f4m_142826550
