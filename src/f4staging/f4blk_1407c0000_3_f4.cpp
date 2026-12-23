// src/f4staging/f4blk_1407c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x1407c3590
namespace f4m_1407c3590 {
class NiColor
{
  public:
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
    NiColor& operator=(const NiColor& color)
    {
        r = color.r;
        g = color.g;
        b = color.b;
        return *this;
    }
};
static inline void CopyRow(NiPoint4& dst, const NiPoint4& src)
{
    dst.v.x = src.v.x;
    dst.v.y = src.v.y;
    dst.v.z = src.v.z;
    dst.v.w = src.v.w;
}
extern const NiMatrix3 DAT_143848810;
extern const __m128 DAT_142c5af30, DAT_142c5aed0, DAT_142c6ae70, DAT_142c5aec0;
extern float DAT_1437497f4;
struct NiUpdateData
{
    float fTime;
    void* pCamera;
    unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};
class NiAVObject
{
  public:
    char objectState[0x30];
    NiMatrix3 m_kLocalRotate;
    char transformState[0x120 - 0x60];
};
class NiDirectionalLight : public NiAVObject
{
  public:
    NiColor m_kAmb, m_kDiff, m_kSpec;
    char lightState[0x190 - 0x144];
    NiDirectionalLight();
};
static inline NiDirectionalLight* CreateLight()
{
    void* memory = MemoryManager::Instance().Allocate(sizeof(NiDirectionalLight), 16, true);
    return memory ? new (memory) NiDirectionalLight : 0;
}
class TESObjectCELL
{
  public:
    char formState[64];
    unsigned short sCellFlags;
    bool HasFlag(unsigned bit) const { return (sCellFlags >> bit) & 1; }
};
class TES;
class ShadowSceneNode;
extern TES* DAT_145aa4288;
extern ShadowSceneNode* DAT_146721b70;
extern bool DAT_1437497f0;
extern TESObjectCELL* FUN_1400f5320(TES*);
extern unsigned FUN_1403b0270(TESObjectCELL*);
extern unsigned FUN_1403b02e0(TESObjectCELL*);
extern void FUN_14018a1b0(float*, float*, float);
extern void FUN_1403b01c0(TESObjectCELL*, NiColor&);
extern void FUN_142811650(ShadowSceneNode*, NiDirectionalLight*);
extern void FUN_141ba3be0(NiAVObject*, NiUpdateData&);
extern void FUN_1403b11a0(const TESObjectCELL*, NiColor (*)[2], NiColor&, float&);
extern void FUN_1427d69c0(const NiColor (*)[2]);

struct PackedRow
{
    __m128 lanes;
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
    PackedRow operator+(PackedRow rhs) const { return _mm_add_ps(lanes, rhs.lanes); }
    template <int N> PackedRow splat() const { return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N)); }
};

struct RotationRows
{
    __m128 x, y, z;
};
static inline RotationRows RotationZ(float angle)
{
    float sine, cosine;
    FUN_14018a1b0(&sine, &cosine, angle);
    __m128 cs = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    RotationRows r = {cs, _mm_mul_ps(_mm_shuffle_ps(cs, cs, 0xe1), DAT_142c5af30), DAT_142c5aed0};
    return r;
}
static inline RotationRows RotationY(float angle)
{
    float sine, cosine;
    FUN_14018a1b0(&sine, &cosine, angle);
    __m128 sc = _mm_shuffle_ps(_mm_set_ss(sine), _mm_set_ss(cosine), 0xcc);
    RotationRows r;
    r.x = _mm_mul_ps(_mm_shuffle_ps(sc, sc, 0xc6), DAT_142c6ae70);
    r.y = DAT_142c5aec0;
    r.z = sc;
    return r;
}
class BGSTerrainManager
{
  public:
    static void UpdateLODLighting();
};
// src: PC_PDB_2019 0x1407c3590
void BGSTerrainManager::UpdateLODLighting()
{
    TESObjectCELL* cell = FUN_1400f5320(DAT_145aa4288);
    if (cell && cell->HasFlag(8) && cell->HasFlag(12) && DAT_1437497f0)
    {
        NiDirectionalLight* light = CreateLight();
        NiMatrix3 lightDir = DAT_143848810;
        RotationRows xy = RotationZ(-(FUN_1403b0270(cell) * DAT_1437497f4));
        RotationRows z = RotationY(-(FUN_1403b02e0(cell) * DAT_1437497f4));
        NiMatrix3 vertical;
        _mm_store_ps(vertical.m_pEntry[0].m_pt, z.x);
        _mm_store_ps(vertical.m_pEntry[1].m_pt, z.y);
        _mm_store_ps(vertical.m_pEntry[2].m_pt, z.z);
        PackedRow basisX = xy.x, basisY = xy.y, basisZ = xy.z;
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[0].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[0].m_pt,
                         (row.splat<1>() * basisY + xPart + row.splat<2>() * basisZ).lanes);
        }
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[1].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[1].m_pt,
                         (row.splat<1>() * basisY + xPart + row.splat<2>() * basisZ).lanes);
        }
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[2].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[2].m_pt,
                         (xPart + row.splat<1>() * basisY + row.splat<2>() * basisZ).lanes);
        }
        for (int i = 0; i < 3; ++i)
            CopyRow(light->m_kLocalRotate.m_pEntry[i], lightDir.m_pEntry[i]);
        NiColor kcolor;
        FUN_1403b01c0(cell, kcolor);
        light->m_kDiff = kcolor;
        FUN_142811650(DAT_146721b70, light);
        NiUpdateData kupdate;
        FUN_141ba3be0(light, kupdate);
        NiColor directionalambient[3][2], ambientspecular;
        float ffresnel = 1;
        FUN_1403b11a0(cell, directionalambient, ambientspecular, ffresnel);
        FUN_1427d69c0(directionalambient);
    }
    else
    {
        FUN_142811650(DAT_146721b70, 0);
    }
}
}   // namespace f4m_1407c3590
