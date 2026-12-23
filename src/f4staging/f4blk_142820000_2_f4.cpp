// src/f4staging/f4blk_142820000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x142822030
namespace f4m_142822030 {
struct NiColor {
  float r, g, b;
};
class NiColorA {
public:
  float r, g, b, a;
  NiColor rgb() const {
    NiColor result = {r, g, b};
    return result;
  }
};
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *);
  BSFixedString &operator=(BSFixedString &&);
  ~BSFixedString();
};
class RefObject;
class BSShaderProperty;
struct ObjectMethods {
  void *destructor;
  void (*deleteThis)(RefObject *);
  const void *(*getRTTI)(RefObject *);
  void *objectMethods[54];
  RefObject *(*getTexture)(BSShaderProperty *);
};
class RefObject {
public:
  ObjectMethods *methods;
  long refCount;
  void inc() { _InterlockedIncrement(&refCount); }
  void dec() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (count == 0)
      methods->deleteThis(this);
  }
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *value = other.ptr;
    if (old != value) {
      if (value)
        value->inc();
      ptr = value;
      if (old)
        old->dec();
    }
    return *this;
  }
  NiPointer &operator=(T *value) {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->inc();
      ptr = value;
      if (old)
        old->dec();
    }
    return *this;
  }
};
struct BSShaderMaterial {
  virtual ~BSShaderMaterial();
  char materialState[0x28];
  unsigned uiUniqueCode;
};
struct BSLightingShaderMaterialBase : BSShaderMaterial {
  char textureState[0x48 - 0x38];
  NiPointer<RefObject> spDiffuseTexture, spNormalTexture;
  void *otherMap;
  NiPointer<RefObject> spSmoothnessSpecMaskTexture;
};
class BSShaderProperty : public RefObject {
public:
  char propertyState[0x58 - 0x10];
  BSLightingShaderMaterialBase *material;
  char shaderFlags[0x10];
};
class BSEffectShaderProperty : public BSShaderProperty {
public:
  char effectState[0x18];
  BSEffectShaderProperty();
};
class BSLightingShaderProperty : public BSShaderProperty {
public:
  char lightingState[0xb8 - 0x70];
  NiColor *pEmitColor;
  char lightingParameters[0xe8 - 0xc0];
  BSLightingShaderProperty();
};
class BSEffectShaderMaterial : public BSShaderMaterial {
public:
  char effectState[0x48 - 0x38];
  NiColorA kBaseColor;
  NiPointer<RefObject> spBaseTexture;
  char textureState[0x28];
  BSFixedString strTextureFilename;
  char parameters[0x28];
  BSEffectShaderMaterial();
  ~BSEffectShaderMaterial();
};
class BSGeometry {
public:
  char geometryState[0x138];
  NiPointer<BSShaderProperty> shader;
};
struct NiBinaryExtraData {
  const void *vtable;
  char namedObject[16];
  BSShaderProperty *m_pcBinaryData;
  unsigned m_uiSize;
  NiBinaryExtraData(BSShaderProperty *);
};
extern const char DAT_143095790[];
extern const char DAT_142e19808[], DAT_1467218f8[], DAT_146721908[];
extern BSFixedString DAT_146722d70;
extern NiPointer<RefObject> DAT_146541fa8, DAT_146541ff8;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool);
extern void *FUN_1400030d0(size_t);
extern void FUN_141b965e0(NiBinaryExtraData *);
extern NiBinaryExtraData *FUN_141b97a10(BSGeometry *, const BSFixedString &);
extern bool FUN_141b97830(BSGeometry *, const BSFixedString &,
                          NiBinaryExtraData *);
extern void FUN_1427bc3e0(BSShaderProperty *, unsigned, bool);
extern void FUN_1427bc560(BSShaderProperty *, BSShaderMaterial *, bool);
extern int FUN_1400431d0(char *, size_t, const char *, ...);

__forceinline NiBinaryExtraData::NiBinaryExtraData(BSShaderProperty *property) {
  FUN_141b965e0(this);
  m_uiSize = 0;
  m_pcBinaryData = property;
  vtable = DAT_142e19808;
}
static inline void *allocateObject(size_t size) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}
class BSShaderUtil {
public:
  static void TintGeometry(BSGeometry *apGeom, const NiColorA &arColor,
                           bool abKeepTexture);
};
// src: PC_PDB_2019 0x142822030
void BSShaderUtil::TintGeometry(BSGeometry *apGeom, const NiColorA &arColor,
                                bool abKeepTexture) {
  if (!apGeom)
    return;
  BSShaderProperty *shader = apGeom->shader.ptr;
  NiBinaryExtraData *extra = FUN_141b97a10(apGeom, DAT_146722d70);
  if (!extra) {
    if (shader)
      shader->inc();
    extra = new (allocateObject(sizeof(NiBinaryExtraData)))
        NiBinaryExtraData(shader);
    FUN_141b97830(apGeom, DAT_146722d70, extra);
    BSShaderProperty *replacement;
    if (abKeepTexture && shader) {
      replacement = new (FUN_1400030d0(sizeof(BSEffectShaderProperty)))
          BSEffectShaderProperty;
      FUN_1427bc3e0(replacement, 31, true);
      FUN_1427bc3e0(replacement, 32, true);
      BSEffectShaderMaterial mat;
      mat.kBaseColor = arColor;
      mat.spBaseTexture = shader->methods->getTexture(shader);
      char buf[256];
      FUN_1400431d0(buf, sizeof(buf), DAT_143095790, mat.spBaseTexture.ptr);
      mat.strTextureFilename = BSFixedString(buf);
      FUN_1427bc560(replacement, &mat, false);
    } else {
      replacement = new (allocateObject(sizeof(BSLightingShaderProperty)))
          BSLightingShaderProperty;
      if (!replacement->material->uiUniqueCode)
        FUN_1427bc560(replacement, replacement->material, true);
      BSLightingShaderMaterialBase *material = replacement->material;
      material->spDiffuseTexture = DAT_146541fa8;
      material->spNormalTexture = DAT_146541ff8;
      material->spSmoothnessSpecMaskTexture = DAT_146541ff8.ptr;
      *static_cast<BSLightingShaderProperty *>(replacement)->pEmitColor =
          arColor.rgb();
    }
    apGeom->shader = replacement;
  } else if (shader) {
    if (shader->methods->getRTTI(shader) == DAT_1467218f8) {
      BSShaderProperty *source = extra->m_pcBinaryData;
      BSEffectShaderMaterial mat;
      mat.kBaseColor = arColor;
      mat.spBaseTexture = source->methods->getTexture(source);
      char buf[256];
      FUN_1400431d0(buf, sizeof(buf), DAT_143095790, mat.spBaseTexture.ptr);
      mat.strTextureFilename = BSFixedString(buf);
      FUN_1427bc560(shader, &mat, false);
    } else if (shader->methods->getRTTI(shader) == DAT_146721908)
      *static_cast<BSLightingShaderProperty *>(shader)->pEmitColor =
          arColor.rgb();
  }
}
}   // namespace f4m_142822030

// @f4 0x142822560
namespace f4m_142822560 {
extern char DAT_1438cc980;   // cbuffer
extern int DAT_1438cce00;    // uiinitFence

void FUN_141b0f450(void* manager, int* state);   // MemoryManager::UpdateInitState

class NiNode;
class BSGeometry;
class NiShadeProperty;

class BSEffectShaderProperty
{
public:
    BSEffectShaderProperty();
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};

class NiAVObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();               // 0x20
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeometry* IsGeometry();       // 0x40
};

class BSGeometry : public NiAVObject
{
public:
    void AttachProperty(NiShadeProperty* apProperty);
    char pad[0x138 - 8];
    NiShadeProperty* shaderProperty;        // 0x138
};

class NiNode : public NiAVObject
{
public:
    char pad[0x128 - 8];
    NiAVObject** children;                  // 0x128
    uint16_t pad130;
    uint16_t childCount;                    // 0x132
};

class BSShaderUtil
{
public:
    static void AddNoLightingPropertyRecurse(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x142822560
void BSShaderUtil::AddNoLightingPropertyRecurse(NiAVObject* apObject)
{
    BSGeometry* geometry = apObject->IsGeometry();
    if (geometry && !geometry->shaderProperty)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x88, 0, false);
        BSEffectShaderProperty* property = memory ? new (memory) BSEffectShaderProperty() : 0;
        geometry->AttachProperty((NiShadeProperty*)property);
    }
    NiNode* node = apObject->IsNode();
    if (node)
    {
        for (uint32_t i = 0; i < node->childCount; ++i)
        {
            NiAVObject* child = node->children[i];
            if (child)
                AddNoLightingPropertyRecurse(child);
        }
    }
}
}   // namespace f4m_142822560
