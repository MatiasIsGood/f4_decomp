// src/f4staging/f4blk_1428a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "NiTransform.h"
#include "NiPoint2.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1428a1060
namespace f4m_1428a1060 {
class ImageSpaceEffectFullScreenColor {
public:
    virtual void ReturnTextures();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectFullScreenColor::ReturnTextures()
{
}
}   // namespace f4m_1428a1060

// @f4 0x1428a1070
namespace f4m_1428a1070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428a0e10(void*, int);

void* FUN_1428a1070(void* apArg1, int apArg2)
{
    FUN_1428a0e10(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428a1070

// @f4 0x1428a1180
namespace f4m_1428a1180 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1428a1180 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1428a1180() throw() {}
};

class BSInstanceGroupBase_FUN_141bb0bc0
{
public:
    BSInstanceGroupBase_FUN_141bb0bc0() throw();
    virtual ~BSInstanceGroupBase_FUN_141bb0bc0();

    char pad08[0x158 - 0x8];
};

// src: RTTI (class name)
class BSInstanceGroup : public BSInstanceGroupBase_FUN_141bb0bc0
{
public:
    BSInstanceGroup();
    virtual ~BSInstanceGroup();

    uint8_t state;                      // 0x158
    char pad159[0x160 - 0x159];
    BSTArray_1428a1180<void*> parts;    // 0x160
    uint8_t flag;                       // 0x178
    char pad179[0x180 - 0x179];
    char slots[0x5460];                 // 0x180
    uint32_t counter;                   // 0x55e0
};

BSInstanceGroup::BSInstanceGroup()
{
    flag = 0;
    counter = 0;
    state = 0xe;
    memset(slots, 0, sizeof(slots));
}
}   // namespace f4m_1428a1180

// @f4 0x1428a1200
namespace f4m_1428a1200 {
extern "C" float powf(float, float);

struct NiColor {
    float r, g, b;
};
struct BSLightingShaderMaterialBase {
    char materialBase[12];
    NiPoint2 kTexCoordOffset[2], kTexCoordScale[2];
    char textureState[0x88 - 0x2c];
    float fSmoothness, fSpecularColorScale;
    char lighting[0xac - 0x90];
    float fSubSurfaceLightRolloff, fRimLightPower, fBackLightPower;
};
struct BSLightingShaderProperty {
    char shadeProperty[0x30];
    unsigned __int64 ulFlags;
    char shaderData[0x58 - 0x38];
    BSLightingShaderMaterialBase *pMaterial;
    char lightingData[0xb8 - 0x60];
    NiColor *pEmitColor;
    char emittanceSource[8];
    float fEmitColorScale;
    NiColor GetEmittanceColor() const {
        NiColor result(*pEmitColor);
        return result;
    }
};
struct NiAlphaProperty {
    char property[0x28];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
    bool alphaTest() const { return ((m_uFlags >> 9) & 1) != 0; }
};
extern __m128 DAT_142c49380;
extern __m128i DAT_142c48f50;
extern unsigned DAT_146721cc4;

struct ShaderMatrix {
    __m128 row[4];
    void store(ShaderMatrix &dest) const {
        dest.row[0] = row[0];
        dest.row[1] = row[1];
        dest.row[2] = row[2];
        dest.row[3] = row[3];
    }
    ShaderMatrix transpose() const {
        ShaderMatrix result;
        __m128 a = _mm_shuffle_ps(row[0], row[1], 0x44);
        __m128 b = _mm_shuffle_ps(row[0], row[1], 0xee);
        __m128 c = _mm_shuffle_ps(row[2], row[3], 0x44);
        __m128 d = _mm_shuffle_ps(row[2], row[3], 0xee);
        result.row[0] = _mm_shuffle_ps(a, c, 0x88);
        result.row[1] = _mm_shuffle_ps(a, c, 0xdd);
        result.row[2] = _mm_shuffle_ps(b, d, 0x88);
        result.row[3] = _mm_shuffle_ps(b, d, 0xdd);
        return result;
    }
};
static inline ShaderMatrix matrix(const NiTransform &transform) {
    __m128 position = *reinterpret_cast<const __m128 *>(&transform.m_Translate);
    ShaderMatrix result;
    __m128 s = _mm_shuffle_ps(position, position, 255);
    __m128 translation = _mm_and_ps(position, DAT_142c49380);
    result.row[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(translation), DAT_142c48f50));
    result.row[0] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt), s);
    result.row[1] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt), s);
    result.row[2] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt), s);
    return result;
}
struct NiBound {
    float x, y, z, radius;
};
struct BSGeometry {
    char sceneData[0x70];
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    char geometryState[0x30];
    NiAlphaProperty *alpha;
    BSLightingShaderProperty *shader;
    char renderingState[0x20];
};
class BSCullingProcess {
  public:
    struct Methods {
        void *baseMethods[31];
        bool (*TestBound)(BSCullingProcess *, const NiBound &);
    } *methods;
};
struct NiColorA {
    float r, g, b, a;
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
    static NiColorA linear(const NiColorA &source) {
        NiColorA c(powf(source.r, 2.2f), powf(source.g, 2.2f), powf(source.b, 2.2f), source.a);
        return c;
    }
};
class BSInstanceGroup : public BSGeometry {
  public:
    struct GeometryArray : BSTArrayHeapAllocator, BSTArrayBase {
    } kGeomArray;
    bool bLandscape;
    __declspec(align(16)) float kInstanceDataArray[5400];
    unsigned uiVisibleCount;
    bool CullInstances(BSCullingProcess &arCuller);
};

// src: PC_PDB_2019 0x1428a1200
bool BSInstanceGroup::CullInstances(BSCullingProcess &arCuller) {
    uiVisibleCount = 0;
    for (unsigned i = 0; i < kGeomArray.size; ++i) {
        BSGeometry *geom = static_cast<BSGeometry **>(kGeomArray.data)[i];
        if (!geom || !arCuller.methods->TestBound(&arCuller, geom->m_kWorldBound))
            continue;
        // Each instance keeps three rows per transform. The next field replaces the fourth.
        {
            ShaderMatrix source = matrix(geom->m_kWorld);
            ShaderMatrix &output =
                *reinterpret_cast<ShaderMatrix *>(&kInstanceDataArray[uiVisibleCount * 36]);
            ShaderMatrix result = source.transpose();
            result.store(output);
        }
        {
            ShaderMatrix source = matrix(geom->m_kPreviousWorld);
            ShaderMatrix &output =
                *reinterpret_cast<ShaderMatrix *>(&kInstanceDataArray[uiVisibleCount * 36 + 12]);
            ShaderMatrix result = source.transpose();
            result.store(output);
        }
        BSLightingShaderProperty *shader = geom->shader;
        BSLightingShaderMaterialBase *material = shader->pMaterial;
        float *uv = &kInstanceDataArray[uiVisibleCount * 36 + 24];
        uv[0] = material->kTexCoordOffset[DAT_146721cc4].x;
        uv[1] = material->kTexCoordOffset[DAT_146721cc4].y;
        uv[2] = material->kTexCoordScale[DAT_146721cc4].x;
        uv[3] = material->kTexCoordScale[DAT_146721cc4].y;
        float *surface = &kInstanceDataArray[uiVisibleCount * 36 + 28];
        surface[2] = material->fBackLightPower;
        surface[3] = material->fSubSurfaceLightRolloff;
        surface[0] = material->fSmoothness;
        surface[1] = ((shader->ulFlags & 1) > 0) ? material->fSpecularColorScale : 0.f;
        float *color = &kInstanceDataArray[uiVisibleCount * 36 + 32];
        color[0] = shader->GetEmittanceColor().r * shader->fEmitColorScale;
        color[1] = shader->GetEmittanceColor().g * shader->fEmitColorScale;
        color[2] = shader->GetEmittanceColor().b * shader->fEmitColorScale;
        color[3] = 1.f;
        NiColorA &emittance = *reinterpret_cast<NiColorA *>(color);
        emittance = NiColorA::linear(emittance);
        NiAlphaProperty *alpha = geom->alpha;
        if (alpha && alpha->alphaTest()) {
            color[3] = alpha->m_ucAlphaTestRef * (1.f / 255.f) + 0.0039215293f;
            if (alpha->m_ucAlphaTestRef == 4)
                color[3] += 1.f / 255.f;
        }
        ++uiVisibleCount;
    }
    return uiVisibleCount > 0;
}
}   // namespace f4m_1428a1200

// @f4 0x1428a1b20
namespace f4m_1428a1b20 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_1436d8ca8[];
extern unsigned char DAT_1436d8cac[];
extern unsigned char DAT_1438487d0[];
extern unsigned char DAT_1438487d4[];
extern unsigned char DAT_1438487d8[];
extern unsigned char DAT_1438488fc[];
extern unsigned char DAT_145c08ea0[];
extern "C" __int64 FUN_140195230(__int64);
extern "C" void FUN_1401952f0(__int64);
extern "C" int FUN_141b10d80(__int64, __int64, int, int);
extern "C" __int64 FUN_141b94be0(void*, void*);

__int64 FUN_1428a1b20(__int64 a0, __int64 a1)
{
    struct { __int64 q[17]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1016;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    float v1029;
    float v1030;
    __int64 v1031;
    __int64 v1032;
    float v1033;
    __int64 v1034;
    unsigned int v1035;
    unsigned int v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1043;
    __int64 v1052;
    __int64 v1053;
    __int64 v1067;
    __int64 v1081;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    __int64 v_l8;
    __int64 t6;
    __int64 t13;
    int t15;
    __int64 t17;
    int t19;
    __int64 v_w_rsp;
    v1004 = (__int64)((__int64)(a0) + (__int64)352);
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    v1007 = (unsigned int)(*(int*)((char*)(v1004) + 8));
    v1008 = (__int64)((__int64)DAT_142c4a948);
    v1009 = (__int64)((__int64)&lframe);
    v1010 = (__int64)(v1004 + (__int64)16);
    v1011 = (unsigned int)((int)8);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1008);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1004);
    v1016 = (int)FUN_141b10d80((__int64)(v1010), (__int64)(v1009), (int)((int)(v1007)), (int)((int)(v1011)));
    if (v1016 != (unsigned int)(-1)) {
        v1025 = (unsigned int)(v1016);
        v1026 = (__int64)(*(__int64*)((char*)(v1004)));
        t6 = (__int64)(v1025 << (int)3);
        v1027 = (__int64)(v1026 + t6);
        if (v1027 != (__int64)0) {
            *(__int64*)((char*)(v1027)) = (__int64)(v1005);
        }
    }
    v1028 = (__int64)((__int64)34359738368);
    *(__int64*)((char*)(v1005) + 264) |= v1028;
    if ((__int64)*(__int64*)((char*)(v1006) + 312) == (__int64)0) {
        v1029 = (float)((float)(*(float*)DAT_1438487d0));
        v1030 = (float)((float)(*(float*)DAT_1438487d4));
        v1031 = (unsigned int)((unsigned int)0);
        v1032 = (__int64)((__int64)DAT_1436d8ca8);
        *(__int64*)((char*)((__int64)&lframe) + 28) = (__int64)(v1031);
        *(int*)((char*)((__int64)&lframe) + 36) = (int)((unsigned int)(v1031));
        *(float*)((char*)((__int64)&lframe) + 120) = (float)(v1029);
        v1033 = (float)((float)(*(float*)DAT_1438487d8));
        *(float*)((char*)((__int64)&lframe) + 124) = (float)(v1030);
        *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1032);
        v1034 = (__int64)((__int64)DAT_1436d8cac);
        *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1031);
        *(float*)((char*)((__int64)&lframe) + 128) = (float)(v1033);
        *(__int64*)((char*)((__int64)&lframe) + 88) = (__int64)(v1034);
        v1035 = (unsigned int)((int)(*(int*)DAT_145c08ea0));
        *(__int64*)((char*)((__int64)&lframe) + 76) = (__int64)(v1031);
        *(int*)((char*)((__int64)&lframe) + 112) = (int)(v1035);
        v1036 = (unsigned int)((unsigned char)(*(unsigned char*)DAT_1438488fc));
        *(int*)((char*)((__int64)&lframe) + 84) = (int)((unsigned int)(v1031));
        *(__int64*)((char*)((__int64)&lframe) + 104) = (__int64)(v1031);
        v1037 = (__int64)(*(__int64*)((char*)(v1005) + 312));
        v1038 = (__int64)((__int64)&lframe + (__int64)16);
        *(unsigned char*)((char*)((__int64)&lframe) + 116) = (unsigned char)((unsigned char)(v1036));
        v1043 = (__int64)FUN_141b94be0((void*)v1037, (void*)v1038);
        v1052 = (__int64)(*(__int64*)((char*)(v1006) + 312));
        if (v1052 != v1043) {
            if (v1043 != (__int64)0) {
                t13 = (__int64)((__int64)&*(int*)((char*)(v1043) + 8));
                t15 = (int)_InterlockedIncrement((long*)(t13));
            }
            *(__int64*)((char*)(v1006) + 312) = (__int64)(v1043);
            if (v1052 != (__int64)0) {
                t17 = (__int64)((__int64)&*(int*)((char*)(v1052) + 8));
                t19 = (int)_InterlockedDecrement((long*)(t17));
                if (t19 == (int)0) {
                    v1053 = (__int64)(*(__int64*)((char*)(v1052)));
                    ((vc0*)(v1052))->s1();
                }
            }
        }
        v1067 = (__int64)((__int64)&lframe + (__int64)72);
        FUN_1401952f0((__int64)(v1067));
        v1081 = (__int64)((__int64)&lframe + (__int64)24);
        v1028 = (__int64)FUN_140195230((__int64)(v1081));
    }
    v1094 = (__int64)((__int64)&v_l8);
    v1095 = (__int64)(*(__int64*)((char*)(v1094) + 24));
    v1096 = (__int64)(*(__int64*)((char*)(v1094) + 32));
    v_w_rsp = (__int64)(v1094);
    return (__int64)(v1028);
}
}   // namespace f4m_1428a1b20

// @f4 0x1428a1ca0
namespace f4m_1428a1ca0 {
extern "C" void FUN_141b10d10(void* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Cls_1428a1ca0 {
    uint8_t unk00[0x160];
    void** data;
    uint8_t unk168[8];
    uint32_t size;
};

extern "C" void FUN_1428a1ca0(Cls_1428a1ca0* self, void* item)
{
    uint32_t* pSize = &self->size;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    uint32_t count = *pSize;
    if (count == 0) {
        return;
    }
    uint64_t off = 0;
    do {
        if (idx != 0xFFFFFFFF) {
            break;
        }
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->data) + off) == item) {
            idx = i;
        }
        ++i;
        off += 8;
    } while (i < count);
    if (idx == 0xFFFFFFFF) {
        return;
    }
    void** data = self->data;
    uint32_t n = 1;
    uint32_t avail = count - idx - 1;
    if (avail < n) {
        n = avail;
    }
    uint32_t srcIndex = count - n;
    FUN_141b10d10(pSize, data, idx, srcIndex, n, 8);
    --*pSize;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(item) + 0x108) &= 0xfffffff7ffffffffULL;
}
}   // namespace f4m_1428a1ca0

// @f4 0x1428a1d50
namespace f4m_1428a1d50 {
extern "C" void FUN_141b111f0(void* block);

struct BSInstanceGeomArray
{
    void** data;
    uint8_t pad08[8];
    uint32_t count;
};

class BSGeometry
{
public:
    uint8_t pad00[0x108];
    uint64_t flags;
};

class BSInstanceGroup
{
public:
    uint8_t pad00[0x160];
    BSInstanceGeomArray kGeomArray;
};

// src: PC_PDB_2019 0x1428a1d50
void FUN_1428a1d50(BSInstanceGroup* self)
{
    uint32_t index = 0;
    if (index < self->kGeomArray.count)
    {
        const uint64_t mask = 0xfffffff7ffffffffULL;
        do
        {
            BSGeometry* geom = (BSGeometry*)self->kGeomArray.data[index];
            if (geom)
                geom->flags &= mask;
            ++index;
        } while (index < self->kGeomArray.count);
    }
    BSInstanceGeomArray* array = &self->kGeomArray;
    if (array->data)
    {
        FUN_141b111f0(array);
        array->count = 0;
    }
}
}   // namespace f4m_1428a1d50

// @f4 0x1428a1dc0
namespace f4m_1428a1dc0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  void restore() const { DAT_146a8c9c0 = previous; }
};
struct InstanceGroup;
struct RenderPass;
struct InstanceData {
  InstanceGroup *group;
  RenderPass *pass;
  unsigned count, type;
  char bufferHeader[8];
  __declspec(align(16)) float transforms[5400];
  InstanceData(InstanceGroup *g, unsigned t)
      : group(g), pass(0), count(0), type(t) {
    memset(transforms, 0, sizeof(transforms));
  }
  static void *operator new(size_t size) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
};
struct Geometry {
  char objectHeader[0x28];
  void *extraData;
  char sceneData[0x108];
  void *renderData;
};
struct Shader {
  char shaderHeader[24];
  int type;
};
struct RenderPass {
  void *owner;
  Shader *shader;
  void *renderData;
  Geometry *geometry;
  InstanceData *instance;
  char passState[0x10];
  RenderPass *next;
  char sortState[8];
  unsigned flags;
};
struct PassList {
  RenderPass *head;
};
struct RenderProperty;
struct ShaderMethods {
  void *propertyMethods[43];
  PassList *(*normal)(RenderProperty *, Geometry *, unsigned, void *);
  PassList *(*special)(RenderProperty *, Geometry *, unsigned, void *);
};
struct RenderProperty {
  const ShaderMethods *methods;
};
struct InstanceGroup {
  char objectData[0x138];
  RenderProperty *property;
  char groupData[0x20];
  Geometry **geometries;
  char geometryState[16];
  bool filter;
  __declspec(align(16)) float transforms[5400];
  unsigned count;
};
// src: instance transform copy and shader pass selection.
PassList *FUN_1428a1dc0(InstanceGroup *group, unsigned technique,
                        void *context) {
  MemoryContext memory(30);
  PassList *result = 0;
  if (group->count > 0) {
    if (group->filter) {
      unsigned i = 1;
      while (!group->geometries[0] || !group->geometries[0]->extraData)
        group->geometries[1] = group->geometries[i++];
    }
    Geometry *selected = group->geometries[0];
    if (technique >= 13 && technique <= 17)
      result = group->property->methods->special(group->property, selected,
                                                 technique, context);
    else
      result = group->property->methods->normal(group->property, selected,
                                                technique, context);
    if (result) {
      for (RenderPass *p = result->head; p; p = p->next) {
        int type = p->shader->type;
        unsigned flags = 0;
        switch (type) {
        case 1:
          flags = 0x800000;
          break;
        case 4:
          flags = 0x8000000;
          break;
        }
        p->flags |= flags;
        p->geometry = group->geometries[0];
        if (!p->instance) {
          p->instance = new InstanceData(group, type);
          p->instance->pass = p;
        }
        p->instance->count = group->count;
        p->renderData = group->geometries[0]->renderData;
        p->owner = 0;
        memcpy_s(p->instance->transforms, sizeof(p->instance->transforms),
                 group->transforms, sizeof(float) * (group->count * 36));
      }
    }
  }
  memory.restore();
  return result;
}
}   // namespace f4m_1428a1dc0
