// src/f4staging/f4blk_140390000_f_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x14039f810
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14039f810 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// Restore the active memory context on every return.
struct AutoMemContext {
  unsigned int previous;
  AutoMemContext(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};

// The vector operands use aligned loads.
class __declspec(align(16)) NiPoint3A16 : public NiPoint3A {
public:
  NiPoint3A16() {}
  NiPoint3A16(float fx, float fy, float fz) { x = fx; y = fy; z = fz; }
  NiPoint3A16 operator+(const NiPoint3A16 &pt) const {
    NiPoint3A16 r;
    _mm_store_ps(&r.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x)));
    return r;
  }
  NiPoint3A16 operator-(const NiPoint3A16 &pt) const {
    NiPoint3A16 r;
    _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x)));
    return r;
  }
};

class NiColorA {
public:
  float r, g, b, a;
  NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(1.0f) {}
  NiColorA(float fr, float fg, float fb, float fa) : r(fr), g(fg), b(fb), a(fa) {}
};
class NiPoint2;

extern SettingT<GameSettingCollection> fBSUnitsPerFoot;
extern SettingT<INISettingCollection> fLandBorderHeightFt;
extern SettingT<INISettingCollection> fQuadBorderHeightFt;
extern SettingT<INISettingCollection> iLandBorder1R;
extern SettingT<INISettingCollection> iLandBorder1G;
extern SettingT<INISettingCollection> iLandBorder1B;
extern SettingT<INISettingCollection> iLandBorder2R;
extern SettingT<INISettingCollection> iLandBorder2G;
extern SettingT<INISettingCollection> iLandBorder2B;
extern SettingT<INISettingCollection> iQuadBorderR;
extern SettingT<INISettingCollection> iQuadBorderG;
extern SettingT<INISettingCollection> iQuadBorderB;

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *p) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
  ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  NiPointer &operator=(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p) p->IncRefCount();
      m_pObject = p;
      if (old) old->DecRefCount();
    }
    return *this;
  }
};

// Stand-in hierarchy: only the virtual slots and fields this function touches are named.
class NiObject : public NiRefObject {
public:
  virtual void unresolved_vfunc_02(); virtual void unresolved_vfunc_03(); virtual void unresolved_vfunc_04();
  virtual void unresolved_vfunc_05(); virtual void unresolved_vfunc_06(); virtual void unresolved_vfunc_07();
  virtual void unresolved_vfunc_08(); virtual void unresolved_vfunc_09(); virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11(); virtual void unresolved_vfunc_12(); virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14(); virtual void unresolved_vfunc_15(); virtual void unresolved_vfunc_16();
  virtual void unresolved_vfunc_17(); virtual void unresolved_vfunc_18(); virtual void unresolved_vfunc_19();
  virtual void unresolved_vfunc_20(); virtual void unresolved_vfunc_21(); virtual void unresolved_vfunc_22();
  virtual void unresolved_vfunc_23(); virtual void unresolved_vfunc_24(); virtual void unresolved_vfunc_25();
  virtual void unresolved_vfunc_26(); virtual void unresolved_vfunc_27(); virtual void unresolved_vfunc_28();
  virtual void unresolved_vfunc_29(); virtual void unresolved_vfunc_30(); virtual void unresolved_vfunc_31();
  virtual void unresolved_vfunc_32(); virtual void unresolved_vfunc_33(); virtual void unresolved_vfunc_34();
  virtual void unresolved_vfunc_35(); virtual void unresolved_vfunc_36(); virtual void unresolved_vfunc_37();
  virtual void unresolved_vfunc_38(); virtual void unresolved_vfunc_39();
  // NiMemObject's allocation through the engine heap
  static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};

class NiObjectNET : public NiObject {
protected:
  NiObjectNET();   // 0x141b97f10
public:
  void *m_kName;
  void *m_spControllers;
  void *m_pExtra;
};

class NiProperty : public NiObjectNET {
public:
  virtual int Type() const;
};

template<class T, class Owner> class NiTFlags {
public:
  T Flags;
  NiTFlags(T flags) : Flags(flags) {}
  void SetBit(bool enable, T mask) {
    if (enable) Flags |= mask;
    else Flags &= ~mask;
  }
};

class NiAlphaProperty : public NiProperty {
public:
  NiAlphaProperty() : m_uFlags(0xec), m_ucAlphaTestRef(0) {}
  virtual int Type() const;
  void SetAlphaBlending(bool b) { m_uFlags.SetBit(b, 1); }
  NiTFlags<unsigned short, NiProperty> m_uFlags;
  unsigned char m_ucAlphaTestRef;  // 0x2a
};

class NiUpdateData {
public:
  float fTime;
  void *pCamera;
  unsigned int uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

class BSGeometry;
class NiAVObject : public NiObject {
public:
  virtual void UpdateControllers(NiUpdateData &arData);   // slot 40
  virtual void PerformOp(void *arOperation);             // slot 41
  virtual void AttachProperty(NiAlphaProperty *apProp);   // slot 42 (+0x150)
  void Update(NiUpdateData &arData);   // 0x141ba3be0
  char pad10[0x60 - 0x10];
  NiPoint3 m_kLocalTranslate;   // m_kLocal.m_Translate, 0x60
  char pad6c[0x120 - 0x6c];
};

class BSShaderProperty : public NiObjectNET {
public:
  virtual void unresolved_vfunc_40();
  virtual void unresolved_vfunc_41();
  virtual bool SetupGeometry(BSGeometry *apGeometry);   // slot 42 (+0x150)
  void SetFlag(unsigned int aiFlag, bool abSetFlag);    // 0x1427bc3e0
};
class BSEffectShaderProperty : public BSShaderProperty {
public:
  BSEffectShaderProperty();   // 0x1427caac0
  char pad[0x88 - 0x28];
};

class BSGeometry : public NiAVObject {
public:
  char pad120[0x10];
  NiPointer<NiAlphaProperty> spAlphaProperty;    // 0x130
  NiPointer<BSShaderProperty> spShaderProperty;  // 0x138
};
class BSTriShape : public BSGeometry {};

class NiNode : public NiAVObject {
public:
  virtual void unresolved_vfunc_43(); virtual void unresolved_vfunc_44(); virtual void unresolved_vfunc_45();
  virtual void unresolved_vfunc_46(); virtual void unresolved_vfunc_47(); virtual void unresolved_vfunc_48();
  virtual void unresolved_vfunc_49(); virtual void unresolved_vfunc_50(); virtual void unresolved_vfunc_51();
  virtual void unresolved_vfunc_52(); virtual void unresolved_vfunc_53(); virtual void unresolved_vfunc_54();
  virtual void unresolved_vfunc_55(); virtual void unresolved_vfunc_56(); virtual void unresolved_vfunc_57();
  virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
  virtual void unresolved_vfunc_59();
  virtual void unresolved_vfunc_60();
  virtual void DetachChild(NiAVObject *apChild);   // slot 61 (+0x1e8)
};

namespace BSGraphics {
namespace Utility {
BSTriShape *CreateTriShape(unsigned int auiNumTriangles, unsigned short *apIndices, unsigned int auiNumVertices,
                           NiPoint3 *apPositions, NiPoint2 *apTexCoords0, NiColorA *apTexCoords1, NiPoint3 *apNormals,
                           NiPoint3 *apBinormals, NiPoint3 *apTangents, NiColorA *apColors,
                           NiColorA *apSkinBoneWeights, unsigned char *apSkinBoneIndices, NiColorA *apLandscapeData1,
                           NiColorA *apLandscapeData2, float *apEyeData, bool aGeneratePositionData);
}
}

// Default height for an unloaded world cell.
extern const float DAT_142c56184;
class TESWorldSpace {
public:
  float GetDefaultLandHeight();
};
class TESObjectCELL {
public:
  NiNode *Get3D() const;
  bool IsInterior() const { return (cCellFlags & 1) != 0; }
  char pad00[0x40];
  unsigned char cCellFlags;   // 0x40
  char pad41[0xc8 - 0x41];
  TESWorldSpace *pWorldSpace;   // 0xc8
};

struct COORD_DATA {
  char cData[0x48];
};

class TESObjectLAND {
public:
  struct LoadedLandData {
    char pad[0x63b0];
    NiPointer<BSTriShape> spBorder;   // 0x63b0
  };
  float GetWorldCellX() const;
  float GetWorldCellY() const;
  bool GetCoordData(COORD_DATA *cdata, const NiPoint3 &coord, unsigned int auiFlags) const;
  bool GetLandHeight(const COORD_DATA &cdata, float &height);
  void DrawLandBorder(bool abShow, unsigned int auiColor1);

  char pad00[0x30];
  TESObjectCELL *pParentCell;      // 0x30
  void *spQueuedTextures;          // 0x38
  LoadedLandData *pLoadedData;     // 0x40
};

struct SetVertFunc {
  NiPoint3 *&pvertices;
  NiPoint3A16 &tmppt;
  NiPoint3A16 &worldshift;
  unsigned int &uibottomCount;
  bool &bedge;
  float &fLandBorderHeight;
  float &fQuadBorderHeight;
  NiColorA *&pcolors;
  NiColorA &color1;
  NiColorA &color2;
  NiColorA &quadcolor;
};

// The closure is the first parameter at each out-of-line call.
// @f4-second-body 0x1403a93a0
void FUN_1403a93a0(const SetVertFunc *self, unsigned int auiLineIdx) {
  self->pvertices[auiLineIdx] = self->tmppt - self->worldshift;
  if (auiLineIdx >= self->uibottomCount) {
    if (self->bedge)
      self->pvertices[auiLineIdx].z += self->fLandBorderHeight;
    else
      self->pvertices[auiLineIdx].z += self->fQuadBorderHeight;
  }
  if (self->bedge) {
    if (auiLineIdx & 1)
      self->pcolors[auiLineIdx] = self->color1;
    else
      self->pcolors[auiLineIdx] = self->color2;
  } else
    self->pcolors[auiLineIdx] = self->quadcolor;
}

// src: PC_PDB_2019 0x14039f810
void TESObjectLAND::DrawLandBorder(bool abShow, unsigned int auiColor1) {
  AutoMemContext context(0x69);
  unsigned int uibottomCount = 194;
  if (!pLoadedData)
    return;
  NiNode *root = pParentCell->Get3D();
  if (!root)
    return;
  if (pLoadedData->spBorder) {
    root->DetachChild(pLoadedData->spBorder);
    pLoadedData->spBorder = 0;
  }
  if (!abShow)
    return;

  NiPoint3A16 worldshift(GetWorldCellX(), GetWorldCellY(), 0.0f);
  MemoryManager::AutoScrapBuffer pvertexBuffer(0x1230, 8);
  MemoryManager::AutoScrapBuffer pcolorBuffer(0x1840, 8);
  MemoryManager::AutoScrapBuffer ptriangleBuffer(0x918, 8);
  NiPoint3 *pvertices = (NiPoint3 *)pvertexBuffer.pPtr;
  NiColorA *pcolors = (NiColorA *)pcolorBuffer.pPtr;
  unsigned short *ptriangles = (unsigned short *)ptriangleBuffer.pPtr;
  float fLandBorderHeight = fLandBorderHeightFt.uValue.f * fBSUnitsPerFoot.uValue.f;
  float fQuadBorderHeight = fQuadBorderHeightFt.uValue.f * fBSUnitsPerFoot.uValue.f;
  const float fcolorScale = 1.0f / 255.0f;
  NiColorA color1;
  if (auiColor1) {
    color1.r = (auiColor1 & 0xff) * fcolorScale;
    color1.g = ((auiColor1 >> 8) & 0xff) * fcolorScale;
    color1.b = ((auiColor1 >> 16) & 0xff) * fcolorScale;
    color1.a = (auiColor1 >> 24) * fcolorScale;
  } else {
    color1 = NiColorA(iLandBorder1R.uValue.i * fcolorScale, iLandBorder1G.uValue.i * fcolorScale,
                      iLandBorder1B.uValue.i * fcolorScale, 1.0f);
  }
  NiColorA color2;
  color2 = NiColorA(iLandBorder2R.uValue.i * fcolorScale, iLandBorder2G.uValue.i * fcolorScale,
                    iLandBorder2B.uValue.i * fcolorScale, 1.0f);
  NiColorA quadcolor;
  quadcolor = NiColorA(iQuadBorderR.uValue.i * fcolorScale, iQuadBorderG.uValue.i * fcolorScale,
                       iQuadBorderB.uValue.i * fcolorScale, 1.0f);

  for (unsigned short x = 0; x < 33; ++x) {
    for (unsigned short y = 0; y < 33; ++y) {
      bool bedge = x == 0 || y == 0 || x == 32 || y == 32;
      bool bquad = x == 16 || y == 16;
      if (!bedge && !bquad)
        continue;
      NiPoint3A16 tmppt = NiPoint3A16(x * 128.0f, y * 128.0f, 0.0f) + worldshift;
      COORD_DATA cdata;
      float ftmphgt;
      if (!GetCoordData(&cdata, tmppt, 0)) {
        float fHeight = DAT_142c56184;
        if (pParentCell && !pParentCell->IsInterior() && pParentCell->pWorldSpace)
          fHeight = pParentCell->pWorldSpace->GetDefaultLandHeight();
        ftmphgt = fHeight;
      } else {
        GetLandHeight(cdata, ftmphgt);
      }
      tmppt.z = ftmphgt + 5.0f;
      SetVertFunc setvertfunc = {pvertices, tmppt, worldshift, uibottomCount, bedge,
                                                             fLandBorderHeight, fQuadBorderHeight, pcolors,
                                                             color1, color2, quadcolor};
      if (y == 0) {
        FUN_1403a93a0(&setvertfunc, x);
        FUN_1403a93a0(&setvertfunc, x + 194);
      } else if (x == 32) {
        FUN_1403a93a0(&setvertfunc, y + 32);
        FUN_1403a93a0(&setvertfunc, y + 32 + 194);
      } else if (y == 32) {
        FUN_1403a93a0(&setvertfunc, 96 - x);
        FUN_1403a93a0(&setvertfunc, 96 - x + 194);
      } else if (x == 0) {
        FUN_1403a93a0(&setvertfunc, 128 - y);
        FUN_1403a93a0(&setvertfunc, 128 - y + 194);
      }
      bedge = false;
      if (x == 16) {
        FUN_1403a93a0(&setvertfunc, y + 128);
        FUN_1403a93a0(&setvertfunc, y + 128 + 194);
      }
      if (y == 16) {
        FUN_1403a93a0(&setvertfunc, x + 161);
        FUN_1403a93a0(&setvertfunc, x + 161 + 194);
      }
    }
  }

  unsigned short uitri = 0;
  for (unsigned short i = 0; i < 194; ++i) {
    if (i == 160)
      continue;
    ptriangles[uitri] = i;
    ptriangles[uitri + 1] = i + 195;
    ptriangles[uitri + 2] = i + 1;
    ptriangles[uitri + 3] = i;
    ptriangles[uitri + 4] = i + 194;
    ptriangles[uitri + 5] = i + 195;
    if (i == 127) {
      ptriangles[uitri + 1] = 194;
      ptriangles[uitri + 2] = 0;
      ptriangles[uitri + 5] = 194;
    }
    uitri += 6;
  }

  pLoadedData->spBorder = BSGraphics::Utility::CreateTriShape(384, ptriangles, 388, pvertices, 0, 0, 0, 0, 0, pcolors,
                                                              0, 0, 0, 0, 0, false);
  NiPointer<NiAlphaProperty> spalpha = new NiAlphaProperty;
  spalpha->SetAlphaBlending(true);
  pLoadedData->spBorder->AttachProperty(spalpha);
  BSShaderProperty *pshader = new BSEffectShaderProperty;
  pshader->SetFlag(31, true);
  pshader->SetFlag(32, false);
  pshader->SetFlag(36, true);
  BSTriShape *pborder = pLoadedData->spBorder;
  if (pshader)
    pshader->SetupGeometry(pborder);
  pborder->spShaderProperty = pshader;
  pLoadedData->spBorder->m_kLocalTranslate = worldshift;
  root->AttachChild(pLoadedData->spBorder, true);
  NiUpdateData UpdateData;
  pLoadedData->spBorder->Update(UpdateData);
}
}   // namespace f4m_14039f810
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
