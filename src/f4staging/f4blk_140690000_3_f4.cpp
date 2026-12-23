// src/f4staging/f4blk_140690000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x1406933c0
namespace f4m_1406933c0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence);  // MemoryManager::UpdateInitState

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

inline void FreeMemory(void* apMem)
{
    GetMemoryManager().Deallocate(apMem, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

extern void FUN_1429367b0(const char* apFile, int aiLine);

// std::vector<float> stand-in: _Vector_val holds the pointers.
struct FloatVectorVal : std::_Container_base0 {
    float *_Myfirst, *_Mylast, *_Myend;
};

struct FloatVector : FloatVectorVal {
    FloatVector() { _Myfirst = 0; _Mylast = 0; _Myend = 0; }
    ~FloatVector() {
        if (_Myfirst != 0) {
            _Orphan_all();
            FreeMemory(_Myfirst);
        }
    }
    void FUN_140694cf0(size_t newSize);  // resize
    size_t size() const { return _Mylast - _Myfirst; }
};

template <class T>
class FR2MatrixVTC {
public:
    FR2MatrixVTC(unsigned int r, unsigned int c) : nrows(r), ncols(c) { data.FUN_140694cf0(nrows * ncols); }
    FR2MatrixVTC(const FR2MatrixVTC& m) : nrows(m.nrows), ncols(m.ncols)
    {
        ScopedMemoryContext context(0x4d);
        data.FUN_140694cf0(ncols * nrows);
        if (data.size() && m.data.size())
            memcpy(data._Myfirst, m.data._Myfirst, sizeof(T) * (ncols * nrows));
    }
    FR2MatrixVTC operator+(const FR2MatrixVTC& m) const;

    FloatVector data;
    unsigned int nrows;
    unsigned int ncols;
};

// src: PC_PDB_2019 0x1406933c0
template <>
FR2MatrixVTC<float> FR2MatrixVTC<float>::operator+(const FR2MatrixVTC<float>& m) const
{
    if (nrows != m.nrows || ncols != m.ncols)
        FUN_1429367b0("g:\\_f4\\code\\gamesln\\facegen\\matrixVT.hpp", 0x174);
    FR2MatrixVTC<float> newMat(nrows, ncols);
    float* k = newMat.data._Myfirst;
    const float* j = m.data._Myfirst;
    const float* i = data._Myfirst;
    for (; i != data._Mylast; ++i, ++k, ++j)
        *k = *j + *i;
    return newMat;
}
}   // namespace f4m_1406933c0

// @f4 0x1406938a0
namespace f4m_1406938a0 {
class BSRenderData;
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *s);
  ~BSFixedString();
};
class NiRTTI;
class NiTexture {
public:
  char pad[0x38];
  BSRenderData *rendererData;
  static NiTexture *CreateEmpty(const BSFixedString &kFileName, bool abIsSRGB, bool formal);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *t);
};
typedef NiPointer<NiTexture> NiTexturePtr;
class TextureSet {
public:
  virtual void Pad0();
  virtual void Pad1();
  virtual void Pad2();
  virtual void Pad3();
  virtual void Pad4();
  virtual void Pad5();
  virtual void Pad6();
  virtual void Pad7();
  virtual void Pad8();
  virtual void Pad9();
  virtual void Pad10();
  virtual void Pad11();
  virtual void Pad12();
  virtual void Pad13();
  virtual void Pad14();
  virtual void Pad15();
  virtual void Pad16();
  virtual void Pad17();
  virtual void Pad18();
  virtual void Pad19();
  virtual void Pad20();
  virtual void Pad21();
  virtual void Pad22();
  virtual void Pad23();
  virtual void Pad24();
  virtual void Pad25();
  virtual void Pad26();
  virtual void Pad27();
  virtual void Pad28();
  virtual void Pad29();
  virtual void Pad30();
  virtual void Pad31();
  virtual void Pad32();
  virtual void Pad33();
  virtual void Pad34();
  virtual void Pad35();
  virtual void Pad36();
  virtual void Pad37();
  virtual void Pad38();
  virtual void Pad39();
  virtual void Pad40();
  virtual void Pad41();
  virtual void Pad42();
  virtual void Pad43();
  virtual void SetTextureFilename(unsigned index, const char *name);
};
class BSShaderMaterial {
public:
  virtual void Pad0();
  virtual void Pad1();
  virtual void Pad2();
  virtual void Pad3();
  virtual void Pad4();
  virtual int GetType();
  char pad[0x40];
  NiTexturePtr diffuse;
  NiTexturePtr normal;
  char pad2[8];
  NiTexturePtr smoothSpec;
  char pad3[0x10];
  TextureSet *textureSet;
};
class BSShaderProperty {
public:
  void ClearRenderPasses();
  virtual void Pad0();
  virtual void Pad1();
  virtual const NiRTTI *GetRTTI();
  char pad[0x50];
  BSShaderMaterial *material;
};
class BSGeometry {
public:
  char pad[0x138];
  BSShaderProperty *shaderProperty;
};
class TESFile {
public:
  bool GetSmallFile() const;
  char pad[0x70];
  char fileName[260];
};
class TESForm {
public:
  char pad[0x14];
  unsigned formID;
  TESFile *GetFile(int aiIndex) const;
};
class TESNPC : public TESForm {};
extern const NiRTTI DAT_146721908;
class BSRenderTargetManager;
extern BSRenderTargetManager DAT_14384fd30;
extern void FUN_141d329b0(BSRenderTargetManager *self, int aTarget);
extern BSRenderData *FUN_141d32910(BSRenderTargetManager *self, int aTarget, bool aForceSRGB, bool aMipMaps, int aeUsage);
extern void FUN_141d32960(BSRenderTargetManager *self, int aTarget, BSRenderData *apTexture, bool aMipMaps, bool acceptSrgbConversion);
extern void FUN_141d32a40(BSRenderTargetManager *self, int aRenderTarget);
int FormatTextBuffer(char *buffer, size_t size, const char *format, ...);
extern const char DAT_142ceba50[], DAT_142ceba90[], DAT_142cebad8[];


namespace BSFaceGenUtils {
struct UpdateFaceCustomizationTexturesFunctor {
  TESNPC *pNPC;
  const bool bForceNewTextures;
  const bool bUpdateTextureFilenamesOnly;
  int operator()(BSGeometry *apGeometry);
};
// src: PC_PDB_2019 0x1406938a0
int UpdateFaceCustomizationTexturesFunctor::operator()(BSGeometry *apGeometry) {
  int result = 0;
  BSShaderProperty *prop = apGeometry->shaderProperty;
  if (prop && prop->GetRTTI() == &DAT_146721908) {
    BSShaderMaterial *mat = prop->material;
    if (mat && mat->GetType() == 4) {
      if (!bUpdateTextureFilenamesOnly) {
        prop->ClearRenderPasses();
        FUN_141d329b0(&DAT_14384fd30, 0x10);
        FUN_141d329b0(&DAT_14384fd30, 0x11);
        FUN_141d329b0(&DAT_14384fd30, 0x12);
        if (bForceNewTextures) {
          mat->diffuse = NiTexture::CreateEmpty(BSFixedString("FaceCustomizationDiffuse"), true, false);
          mat->diffuse.ptr->rendererData = FUN_141d32910(&DAT_14384fd30, 0x10, true, true, 0);
          mat->normal = NiTexture::CreateEmpty(BSFixedString("FaceCustomizationNormals"), false, false);
          mat->normal.ptr->rendererData = FUN_141d32910(&DAT_14384fd30, 0x11, false, true, 0);
          mat->smoothSpec = NiTexture::CreateEmpty(BSFixedString("FaceCustomizationSmoothSpec"), false, false);
          mat->smoothSpec.ptr->rendererData = FUN_141d32910(&DAT_14384fd30, 0x12, false, true, 0);
        } else {
          if (mat->diffuse.ptr)
            FUN_141d32960(&DAT_14384fd30, 0x10, mat->diffuse.ptr->rendererData, true, true);
          if (mat->normal.ptr)
            FUN_141d32960(&DAT_14384fd30, 0x11, mat->normal.ptr->rendererData, true, false);
          if (mat->smoothSpec.ptr)
            FUN_141d32960(&DAT_14384fd30, 0x12, mat->smoothSpec.ptr->rendererData, true, false);
        }
      }
      TESFile *file = pNPC->GetFile(0);
      if (file) {
        char filenameDDS[260];
        unsigned mask = file->GetSmallFile() ? 0xfff : 0xffffff;
        FormatTextBuffer(filenameDDS, 260, DAT_142ceba50, file->fileName, pNPC->formID & mask);
        mat->textureSet->SetTextureFilename(0, filenameDDS);
        FormatTextBuffer(filenameDDS, 260, DAT_142ceba90, file->fileName, pNPC->formID & mask);
        mat->textureSet->SetTextureFilename(1, filenameDDS);
        FormatTextBuffer(filenameDDS, 260, DAT_142cebad8, file->fileName, pNPC->formID & mask);
        mat->textureSet->SetTextureFilename(7, filenameDDS);
      }
      FUN_141d32a40(&DAT_14384fd30, 0x10);
      FUN_141d32a40(&DAT_14384fd30, 0x11);
      FUN_141d32a40(&DAT_14384fd30, 0x12);
      result = 1;
    }
  }
  return result;
}
}
}   // namespace f4m_1406938a0
