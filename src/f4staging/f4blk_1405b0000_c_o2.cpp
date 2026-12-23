// src/f4staging/f4blk_1405b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405bcb90
namespace f4m_1405bcb90 {
class TESForm;
namespace BSStreamer {
class ScrapStreamer {
public:
  char storage[0x10];
  unsigned char *cursor;
  template<class T> void Write(T value) {
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(T); ++i) {
      *cursor = *bytes++;
      ++cursor;
    }
  }
};
class BGSFormStreamer : public ScrapStreamer {
public:
  void WriteForm(const TESForm *apForm);
};
}

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct ScatterTable {
  unsigned indexMask, capacity, freeCount;
  unsigned size() const { return capacity - freeCount; }
};
struct SliderMap {
  void *allocator;
  ScatterTable table;
};

struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned uiSize() const { return size; }
  struct iterator {
    float *ptr;
    explicit iterator(float *p) : ptr(p) {}
    float &operator*() const { return *ptr; }
    bool operator!=(const iterator &other) const { return ptr != other.ptr; }
    iterator &operator++() { ++ptr; return *this; }
  };
  iterator begin() const { float *r = 0; if (size) r = static_cast<float *>(data); return iterator(r); }
  iterator end() const { float *r = 0; if (size) r = static_cast<float *>(data) + size; return iterator(r); }

};

class TESNPC;
class BGSCharacterTint {
public:
  class Template {
  public:
    class Groups;
  };
  class Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    void SaveToBuffer(const Template::Groups &arTemplate, BSStreamer::ScrapStreamer &arStreamer) const;
  };
};

struct TintTemplate {
  BGSCharacterTint::Template::Groups *groups;
};
class TESRace {
public:
  char pad[0x698];
  TintTemplate *tintTemplates[2];
};

struct HeadRelatedData {
  TESForm *pHairColor;
  TESForm *pFaceTexture;
  TESForm *pHeadTexture;
};

struct SaveClosure { BSStreamer::BGSFormStreamer &streamer; explicit SaveClosure(BSStreamer::BGSFormStreamer &s) : streamer(s) {} };
extern void FUN_1405c6f00(ScatterTable *, const SaveClosure &);
extern void FUN_1405c75b0(ScatterTable *, const SaveClosure &);
enum SEX { MALE = 0, FEMALE = 1 };

class TESActorBase {
public:
  char actorComponents[0x70];
  unsigned actorFlags;
  char pad74[0x1b8 - 0x74];
};
struct ColorF {
  float r, g, b, a;
};
static __forceinline unsigned PackColor(float r, float g, float b, float a) {
  return (((((unsigned)(a * 255.0f) << 8) | (unsigned char)(unsigned)(b * 255.0f)) << 8) | (unsigned char)(unsigned)(g * 255.0f)) << 8 | (unsigned char)(unsigned)(r * 255.0f);
}

class TESNPC : public TESActorBase {
public:
  void SaveSharedPlayerData(BSStreamer::BGSFormStreamer &arStreamer) const;
  SEX GetSex();
  TESRace *pRace;
  char pad1c0[0x238 - 0x1c0];
  unsigned char data[8];
  TESForm *pCl;
  HeadRelatedData *pHeadRelatedData;
  char pad250[0x268 - 0x250];
  TESForm *pOriginalRace;
  char pad270[8];
  NiPoint3 MorphWeight;
  char pad284[0x2b0 - 0x284];
  TESForm *pDefOutfit;
  TESForm *pSleepOutfit;
  char pad2c0[0x2d0 - 0x2c0];
  TESForm **pHeadPartsA;
  FloatArray *pMorphRegionSliderValuesA;
  SliderMap *pFacialBoneRegionSliderValues;
  unsigned char uiNumHeadParts;
  unsigned char ucSoundLevel;
  unsigned char uiBodyTintColorR;
  unsigned char uiBodyTintColorG;
  unsigned char uiBodyTintColorB;
  unsigned char uiBodyTintColorA;
  char pad2ee[2];
  char pad2f0[8];
  SliderMap *pMorphSliderValues;
  BGSCharacterTint::Entries *pTintingData;
};

// src: PC_PDB_2019 0x1405bcb90
void TESNPC::SaveSharedPlayerData(BSStreamer::BGSFormStreamer &arStreamer) const {
  arStreamer.Write(bool(actorFlags & 1));
  if (pHeadRelatedData) {
    arStreamer.Write(true);
    arStreamer.WriteForm(pHeadRelatedData->pHairColor);
    ColorF color = {uiBodyTintColorR * 0.003921569f, uiBodyTintColorG * 0.003921569f,
                    uiBodyTintColorB * 0.003921569f, uiBodyTintColorA * 0.003921569f};
    arStreamer.Write(PackColor(color.r, color.g, color.b, color.a));
    arStreamer.WriteForm(pHeadRelatedData->pHeadTexture);
  } else {
    arStreamer.Write(false);
  }
  arStreamer.Write(uiNumHeadParts);
  for (unsigned i = 0; i < uiNumHeadParts; ++i)
    arStreamer.WriteForm(pHeadPartsA[i]);

  bool hasSliders = pMorphSliderValues && pMorphSliderValues->table.size() != 0;
  arStreamer.Write(hasSliders);
  if (hasSliders) {
    arStreamer.Write(pMorphSliderValues->table.size());
    FUN_1405c6f00(&pMorphSliderValues->table, SaveClosure(arStreamer));
  }
  unsigned uifacialBoneRegionDataCount = pFacialBoneRegionSliderValues ? pFacialBoneRegionSliderValues->table.size() : 0;
  arStreamer.Write(uifacialBoneRegionDataCount);
  if (uifacialBoneRegionDataCount) {
    FUN_1405c75b0(&pFacialBoneRegionSliderValues->table, SaveClosure(arStreamer));
  }
  TESRace *race;
  if (pTintingData && pTintingData->size && (race = pRace)) {
    TintTemplate *tint = race->tintTemplates[const_cast<TESNPC *>(this)->GetSex()];
    if (tint && tint->groups) {
      pTintingData->SaveToBuffer(*tint->groups, arStreamer);
      goto afterTint;
    }
  }
  arStreamer.Write(0u);
afterTint:
  unsigned uinumScales = pMorphRegionSliderValuesA ? pMorphRegionSliderValuesA->size : 0;
  arStreamer.Write(uinumScales);
  if (uinumScales)
    for (float scale : *pMorphRegionSliderValuesA)
      arStreamer.Write(scale);
  arStreamer.Write(MorphWeight);
}
}   // namespace f4m_1405bcb90
