// src/f4staging/f4blk_140050000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x1400532a0
namespace f4m_1400532a0 {
class BSFixedString;
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41d40(BSFixedString *, const char *);
extern void FUN_141b41e60(BSFixedString *);
extern unsigned FUN_141b42170(const BSFixedString *self);
extern const char *FUN_141b41fe0(const BSFixedString *self);
extern BSFixedString &FUN_141b41e70(BSFixedString *self, const char *apString);

class BSFixedString {
public:
  const char *entry;
  BSFixedString() { FUN_141b41ca0(this); }
  BSFixedString(const char *apString) { FUN_141b41d40(this, apString); }
  ~BSFixedString() { FUN_141b41e60(this); }
  unsigned QLength() const { return FUN_141b42170(this); }
  const char *QString() const { return FUN_141b41fe0(this); }
  BSFixedString &operator=(const char *apString) {
    return FUN_141b41e70(this, apString);
  }
  bool operator!=(const BSFixedString &other) const {
    return entry != other.entry;
  }
};

struct NiRTTI {
  const char *name;
  const NiRTTI *parent;
};
extern NiRTTI DAT_146721908, DAT_1467218f8;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual void *IsNode();
  virtual const void *IsNodeConst() const;
  virtual void *IsSwitchNode();
  virtual void *IsFadeNode();
  bool IsKindOf(const NiRTTI *type) const {
    for (const NiRTTI *it = GetRTTI(); it; it = it->parent)
      if (it == type)
        return true;
    return false;
  }
};

class NiAVObject : public NiObject {
public:
  unsigned char sceneState[0x100];
  unsigned __int64 flags;
  bool IsFlagged() const { return ((flags >> 23) & 1) != 0; }
};

struct BSShaderMaterial {
  unsigned char state[0x30];
  int uses;
};
struct BSEffectShaderMaterial : BSShaderMaterial {
  unsigned char effectState[0x50];
  float colorRemap;
};
struct BSLightingShaderMaterial : BSShaderMaterial {
  unsigned char lightingState[0x84];
  float colorRemap;
};

class BSShaderProperty;
extern void FUN_1427bc560(BSShaderProperty *self, BSShaderMaterial *apMaterial,
                          bool abUnique);

class BSShaderProperty : public NiObject {
public:
  unsigned char objectState[8];
  BSFixedString name;
  unsigned char propertyState[0x18];
  unsigned __int64 flags;
  unsigned char shaderState[0x20];
  BSShaderMaterial *material;
  void SetMaterial(BSShaderMaterial *apMaterial, bool abUnique) {
    FUN_1427bc560(this, apMaterial, abUnique);
  }
};
class BSLightingShaderProperty : public BSShaderProperty {};
class BSEffectShaderProperty : public BSShaderProperty {};

class BSTextureSet;
class BSShaderData;
class BSGeometry {
public:
  unsigned char geometryState[0x138];
  BSShaderProperty *shaderProperty;
};

struct ID {
  unsigned first;
  unsigned second;
  unsigned third;
};
class BSTextureSet {
public:
  bool GetTextureFileID(int aiType, ID &arResult) const;
};
extern bool FUN_1427bcf70(const BSTextureSet *self, int aiType, ID *arResult);
inline bool BSTextureSet::GetTextureFileID(int aiType, ID &arResult) const {
  return FUN_1427bcf70(this, aiType, &arResult);
}

class BSShaderData {
public:
  unsigned char dataState[0x148];
  unsigned char flag;
  unsigned char moreState[0x87];
  BSTextureSet *textureSet;
};
extern void FUN_1427c4550(BSShaderData *self, BSGeometry *apTarget, bool abSwap);

class BGSMaterialSwap;
extern bool FUN_1402d67e0(const BGSMaterialSwap *self,
                          const BSFixedString &arcBase,
                          BSFixedString &arcSwap);
extern float FUN_1402d6ad0(const BGSMaterialSwap *self,
                           const BSFixedString &arcBaseMaterial);
class BGSMaterialSwap {
public:
  bool GetSwapMaterial(const BSFixedString &arcBase,
                       BSFixedString &arcSwap) const {
    return FUN_1402d67e0(this, arcBase, arcSwap);
  }
};

struct MaterialEntry {
  unsigned char entryState[0x20];
  BSShaderData *data;
};
struct EntryQueue {
  unsigned char queueState[24];
};
extern void FUN_1400541c0(EntryQueue *self, MaterialEntry *apEntry);
struct MaterialDB {
  unsigned char dbState[0x100700];
  struct {
    EntryQueue Queues[32];
    volatile unsigned uiStep;
    void Push(MaterialEntry *apEntry, unsigned auiStepDelay) {
      auiStepDelay += uiStep;
      auiStepDelay &= 31;
      FUN_1400541c0(&Queues[auiStepDelay], apEntry);
    }
  } ReleaseQueueData;
};
extern MaterialDB *DAT_1458cf070;
extern bool FUN_141b6e100(MaterialEntry *apEntry);
struct MaterialHandle {
  MaterialEntry *entry;
  MaterialHandle() : entry(0) {}
  ~MaterialHandle() {
    MaterialEntry *e = entry;
    if (e) {
      MaterialDB *db = DAT_1458cf070;
      if (FUN_141b6e100(e))
        db->ReleaseQueueData.Push(e, 31);
    }
  }
};
extern int FUN_141c9cfd0(const char *apNameText, MaterialHandle *arResult,
                         bool abForceReload);

class QueuedHandles {
public:
  void AddRequest(const ID &arID, bool abAllowSearch, bool abIsCubeMap,
                  unsigned auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB,
                  bool aAllowDegrade);
};
extern void FUN_141c97b30(QueuedHandles *self, const ID *arID,
                          bool abAllowSearch, bool abIsCubeMap,
                          unsigned auiLoadLevel, bool abReplicateCubeMap,
                          bool abIsSRGB, bool aAllowDegrade);
inline void QueuedHandles::AddRequest(const ID &arID, bool abAllowSearch,
                                      bool abIsCubeMap, unsigned auiLoadLevel,
                                      bool abReplicateCubeMap, bool abIsSRGB,
                                      bool aAllowDegrade) {
  FUN_141c97b30(this, &arID, abAllowSearch, abIsCubeMap, auiLoadLevel,
                abReplicateCubeMap, abIsSRGB, aAllowDegrade);
}

extern const char *FUN_140053f30(const char *apString1, const char *apString2);
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize,
                         const char *apFormat, ...);
extern void FUN_141b97810(BSShaderProperty *self, BSFixedString &&amName);
extern bool DAT_1436ce2f0;

class ShaderManager {
public:
  virtual ~ShaderManager();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void Process(BSGeometry *apGeom);
};
extern ShaderManager *DAT_145c08f08;

struct lambda_c3b424f439fe39a17dbd1b48dabfcd62 {
  float *colorRemap;
  BGSMaterialSwap *const *swap;
  QueuedHandles *const *handles;
  NiAVObject *const *root;
  float *defaultRemap;
  int operator()(BSGeometry *apGeom) const;
};

// src: PC_PDB_2019 0x1400532a0
int lambda_c3b424f439fe39a17dbd1b48dabfcd62::operator()(
    BSGeometry *apGeom) const {
  BSShaderProperty *prop = apGeom->shaderProperty;
  bool isLighting = prop && prop->IsKindOf(&DAT_146721908);
  BSLightingShaderProperty *lighting =
      isLighting ? static_cast<BSLightingShaderProperty *>(prop) : 0;
  bool isEffect = prop && prop->IsKindOf(&DAT_1467218f8);
  BSEffectShaderProperty *effect =
      isEffect ? static_cast<BSEffectShaderProperty *>(prop) : 0;
  if (lighting || effect) {
    float fRemap = *colorRemap;
    bool bApplied = false;
    if (prop->name.QLength()) {
      if (*swap) {
        const char *base = FUN_140053f30(prop->name.QString(), "data\\materials\\");
        if (base) {
          base += 15;
        } else {
          base = FUN_140053f30(prop->name.QString(), "materials\\");
          if (base)
            base += 10;
          else
            base = prop->name.QString();
        }
        if (base) {
          BSFixedString ctest;
          BSFixedString cswap(base);
          BSFixedString cswapMatName;
          char cfileBuf[260];
          if (*swap && (*swap)->GetSwapMaterial(cswap, cswapMatName) &&
              cswap != cswapMatName && cswapMatName.QLength()) {
            FUN_1400431d0(cfileBuf, 260, "data\\materials\\%s",
                          cswapMatName.QString());
            ctest = cfileBuf;
          }
          if (ctest.QLength()) {
            MaterialHandle mathandle;
            if (FUN_141c9cfd0(ctest.QString(), &mathandle, false) == 0 &&
                mathandle.entry->data) {
              BSShaderData *data = mathandle.entry->data;
              if (*handles) {
                for (unsigned i = 0; i < 10; ++i) {
                  ID id;
                  id.first = 0;
                  id.second = 0;
                  id.third = 0;
                  if (data->textureSet->GetTextureFileID(i, id)) {
                    bool bSRGB = false;
                    if (i == 0 || i == 3 || i == 4)
                      bSRGB = true;
                    if (i == 3 && data->flag)
                      bSRGB = false;
                    (*handles)->AddRequest(id, true, false, 0, false, bSRGB,
                                           true);
                  }
                }
              } else {
                FUN_1427c4550(data, apGeom, true);
                if (DAT_1436ce2f0)
                  FUN_141b97810(prop, static_cast<BSFixedString &&>(ctest));
                bApplied = true;
              }
            }
          }
          if (fRemap == FLT_MAX)
            fRemap = FUN_1402d6ad0(*swap, cswap);
        }
      }
      if (!bApplied) {
        NiAVObject *node = *root;
        if (!node->IsFlagged() && node->IsFadeNode() && !*handles)
          DAT_145c08f08->Process(apGeom);
      }
    }
    if (!*handles) {
      if (fRemap == FLT_MAX)
        fRemap = *defaultRemap;
      if (fRemap < FLT_MAX) {
        if (prop->material->uses == 0)
          prop->SetMaterial(prop->material, true);
        if (effect) {
          if (effect->material)
            static_cast<BSEffectShaderMaterial *>(effect->material)->colorRemap =
                fRemap;
        } else if ((lighting->flags & 0x10) > 0) {
          static_cast<BSLightingShaderMaterial *>(lighting->material)
              ->colorRemap = fRemap;
        }
      }
    }
  }
  return 0;
}
}   // namespace f4m_1400532a0
