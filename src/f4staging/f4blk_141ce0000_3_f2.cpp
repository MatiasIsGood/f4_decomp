// src/f4staging/f4blk_141ce0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141ce3770
namespace f4m_141ce3770 {
class NiColor {
public:
    float r, g, b;
};
class NiColorA {
public:
    float r, g, b, a;
    NiColorA(float ar, float ag, float ab, float aa) : r(ar), g(ag), b(ab), a(aa) {}
    NiColorA(const NiColor& c, float aa) : r(c.r), g(c.g), b(c.b), a(aa) {}
};
class NiMatrix3 {
public:
    float entry[3][4];
};
class BSNiTriShapeConstructor {
public:
    char data[40];
};
class BSNiLinesConstructor {
public:
    char data[40];
    void AddLine(const NiPoint3& arStart, const NiPoint3& arEnd, const NiColorA& arStartColor, const NiColorA& arEndColor);
};
class NiNode;
class BSGeometryConstructor {
public:
    BSNiTriShapeConstructor TriShapeConstructor;
    BSNiLinesConstructor LinesConstructor;
    NiNode* spParentNode;
    void AddAxisArrows(const NiPoint3& arStart, float afScale);
protected:
    __forceinline void AddSegment(NiPoint3* v, const NiColorA& clr);
    void TransformVertices(NiPoint3* apVertexArray, unsigned int auiVertexCount, const NiPoint3& arCenter, const NiMatrix3& arOrientation);
};

extern NiColor DAT_143848c60;
extern NiColor DAT_143848c50;
extern NiColorA DAT_143848cd0;
extern NiPoint3 DAT_145c08da0;
extern NiMatrix3 DAT_143848810;
extern unsigned int DAT_14609a130;
extern float DAT_14609a12c;

__forceinline void BSGeometryConstructor::AddSegment(NiPoint3* v, const NiColorA& clr)
{
    TransformVertices(v, 2, DAT_145c08da0, DAT_143848810);
    LinesConstructor.AddLine(v[0], v[1], clr, clr);
}

// src: PC_PDB_2019 0x141ce3770
void BSGeometryConstructor::AddAxisArrows(const NiPoint3& arStart, float afScale)
{
    if ((DAT_14609a130 & 1) == 0) {
        DAT_14609a130 |= 1;
        DAT_14609a12c = 0.50001f;
    }
    float len = afScale * 3.0f;
    float h = DAT_14609a12c * afScale;
    NiPoint3 v[2];
    float h2;
    float x, y, z;

    // Z axis and its Z
    {
        x = arStart.x; y = arStart.y; z = arStart.z;
        NiColorA clr(DAT_143848c60, 1.0f);
        NiPoint3 A, B;
        A.x = x; A.y = y; A.z = z;
        B.x = x; B.y = y; B.z = z + len;
        v[0].x = A.x; v[0].y = A.y; v[0].z = A.z;
        v[1].x = B.x; v[1].y = B.y; v[1].z = B.z;
        AddSegment(v, clr);
        B.z += h;
        A.z = B.z;
        A.x -= h;
        B.x += h;
        v[0].x = A.x; v[0].y = A.y; v[0].z = A.z;
        v[1].x = B.x; v[1].y = B.y; v[1].z = B.z;
        AddSegment(v, clr);
        h2 = h * 2.0f;
        B.z += h2;
        v[0].x = A.x; v[0].y = A.y; v[0].z = A.z;
        v[1].x = B.x; v[1].y = B.y; v[1].z = B.z;
        AddSegment(v, clr);
        A.x = B.x;
        A.z = B.z;
        B.x -= h2;
        v[0].x = A.x; v[0].y = A.y; v[0].z = A.z;
        v[1].x = B.x; v[1].y = B.y; v[1].z = B.z;
        AddSegment(v, clr);
    }

    // X axis and its X
    {
        x = arStart.x; y = arStart.y; z = arStart.z;
        NiColorA clr(DAT_143848cd0.r, DAT_143848cd0.g, DAT_143848cd0.b, DAT_143848cd0.a);
        float xe = x + len;
        v[0].x = x; v[0].y = y; v[0].z = z;
        v[1].x = xe; v[1].y = y; v[1].z = z;
        AddSegment(v, clr);
        xe += h;
        z -= h;
        NiPoint3 p;
        p.x = xe + h; p.y = y; p.z = h2 + z;
        v[0].x = p.x; v[0].y = p.y; v[0].z = p.z;
        v[1].x = xe; v[1].y = y; v[1].z = z;
        AddSegment(v, clr);
        p.z -= h2;
        v[0].x = p.x; v[0].y = p.y; v[0].z = p.z;
        v[1].x = xe; v[1].y = y; v[1].z = h2 + z;
        AddSegment(v, clr);
    }

    // Y axis and its Y
    {
        y = arStart.y; x = arStart.x; z = arStart.z;
        NiColorA clr(DAT_143848c50, 0.0f);
        float ye = y + len;
        v[0].x = x; v[0].y = y; v[0].z = z;
        v[1].x = x; v[1].y = ye; v[1].z = z;
        AddSegment(v, clr);
        z -= h;
        ye += h;
        float xs = x;
        float zm = z + h;
        v[0].x = x; v[0].y = ye; v[0].z = zm;
        v[1].x = x; v[1].y = ye; v[1].z = z;
        AddSegment(v, clr);
        float zk = zm;
        zk += h;
        x += h * -0.5f;
        v[0].x = xs; v[0].y = ye; v[0].z = zm;
        v[1].x = x; v[1].y = ye; v[1].z = zk;
        AddSegment(v, clr);
        x += h;
        v[0].x = xs; v[0].y = ye; v[0].z = zm;
        v[1].x = x; v[1].y = ye; v[1].z = zk;
        AddSegment(v, clr);
    }
}
}   // namespace f4m_141ce3770

// @f4 0x141ce3ed0
namespace f4m_141ce3ed0 {
// src: PDB 1.10.155
class NiPoint3
{
public:
    float x;
    float y;
    float z;
    NiPoint3& operator+=(const NiPoint3& p){x+=p.x;y+=p.y;z+=p.z;return *this;}
};

// src: PDB 1.10.155
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

class NiNode;

// src: PDB 1.10.155
struct BSNiTriShapeConstructor
{
    NiNode *spParentNode;
    NiPoint3 *pVertexArray;
    NiColorA *pColorArray;
    unsigned __int16 *pIndicesArray;
    unsigned int uiVertexCount;
    unsigned int uiIndicesCount;
};

// src: PDB 1.10.155
struct BSNiLinesConstructor
{
    unsigned int uiVertexCount;
    NiPoint3 *pVertexArray;
    NiColorA *pColorArray;
    unsigned __int8 *pBoolArray;
    NiNode *spParentNode;
};

// src: PDB 1.10.155
class NiAVObject
{
public:
    unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50,unk58;
    NiPoint3 m_kLocalTranslate;   // m_kLocal.m_Translate
};

// src: PDB 1.10.155
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155
class BSGeometryConstructor
{
protected:
    void TransformVertices(NiPoint3 *apVertexArray, unsigned int auiVertexCount,
                           const NiPoint3 &arCenter, const NiMatrix3 &arOrientation);

    BSNiTriShapeConstructor TriShapeConstructor;
    BSNiLinesConstructor LinesConstructor;
    NiNode *spParentNode;
};

extern "C" const float DAT_142c4caf0;          // 0.0001f
extern "C" const float DAT_145c08da0;          // NiPoint3::ZERO.x
extern "C" const float DAT_145c08da4;          // NiPoint3::ZERO.y
extern "C" const float DAT_145c08da8;          // NiPoint3::ZERO.z
extern "C" const NiMatrix3 DAT_143848810;      // NiMatrix3::IDENTITY

static inline NiPoint3 MakePoint(float x, float y, float z)
{
    NiPoint3 r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}

// Rotate one vertex by the orientation matrix.
static inline NiPoint3 RotatePoint(const NiPoint3 &v, const NiMatrix3 &m)
{
    NiPoint3 r;
    r.x = v.y * m.m_pEntry[1].x + v.x * m.m_pEntry[0].x + v.z * m.m_pEntry[2].x;
    r.y = v.x * m.m_pEntry[0].y + v.y * m.m_pEntry[1].y + v.z * m.m_pEntry[2].y;
    r.z = v.x * m.m_pEntry[0].z + v.y * m.m_pEntry[1].z + v.z * m.m_pEntry[2].z;
    return r;
}

// src: PC_PDB_2019 0x141ce3ed0
void BSGeometryConstructor::TransformVertices(NiPoint3 *apVertexArray, unsigned int auiVertexCount,
                                              const NiPoint3 &arCenter, const NiMatrix3 &arOrientation)
{
    NiNode *parent = spParentNode;

    if (DAT_145c08da0 == parent->m_kLocalTranslate.x &&
        DAT_145c08da4 == parent->m_kLocalTranslate.y &&
        DAT_145c08da8 == parent->m_kLocalTranslate.z)
    {
        parent->m_kLocalTranslate = MakePoint(
            apVertexArray->x + arCenter.x,
            apVertexArray->y + arCenter.y,
            apVertexArray->z + arCenter.z + DAT_142c4caf0);
    }

    if (&arOrientation != &DAT_143848810)
    {
        for (unsigned int i = 0; i < auiVertexCount; ++i)
        {
            apVertexArray[i] = RotatePoint(apVertexArray[i], arOrientation);
        }
    }

    NiPoint3 offset=MakePoint(arCenter.x-parent->m_kLocalTranslate.x,arCenter.y-parent->m_kLocalTranslate.y,arCenter.z-parent->m_kLocalTranslate.z);
    for(unsigned int i=0;i<auiVertexCount;++i)apVertexArray[i]+=offset;
}
}   // namespace f4m_141ce3ed0
