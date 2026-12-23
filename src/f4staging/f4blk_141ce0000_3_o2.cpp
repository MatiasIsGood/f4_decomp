// src/f4staging/f4blk_141ce0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141ce31e0
namespace f4m_141ce31e0 {
// src: PC_PDB_2019 0x141ce31e0

class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

class NiMatrix3 {
public:
    float m_values[3][3];
};

extern NiPoint3 DAT_145c08da0;
extern NiMatrix3 DAT_143848810;

extern void FUN_141ce3ed0(void* self, NiPoint3* out, unsigned int count, NiPoint3 const& input,
    NiMatrix3 const& matrix);
extern void FUN_141d03010(void* self, unsigned int count, NiPoint3 const* vertices,
    NiColorA const& color);

void FUN_141ce31e0(void* self, NiPoint3 const* apVerts, NiColorA const& arColor) {
    NiPoint3 triangle[3];
    triangle[0].x = apVerts[0].x;
    triangle[0].y = apVerts[0].y;
    triangle[0].z = apVerts[0].z;
    triangle[1].x = apVerts[1].x;
    triangle[1].y = apVerts[1].y;
    triangle[1].z = apVerts[1].z;
    triangle[2].x = apVerts[2].x;
    triangle[2].y = apVerts[2].y;
    triangle[2].z = apVerts[2].z;
    FUN_141ce3ed0(self, triangle, 3, DAT_145c08da0, DAT_143848810);
    FUN_141d03010(self, 3, triangle, arColor);
}
}   // namespace f4m_141ce31e0

// @f4 0x141ce32a0
namespace f4m_141ce32a0 {
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

struct NiMatrix3 {
    float m[3][3];
};

class BSNiLinesConstructor {
public:
    unsigned char data[40];
};

class BSGeometryConstructor {
public:
    void AddWireTriangle(const NiPoint3* apVerts, const NiColorA& arColor);

private:
    unsigned char TriShapeConstructor[40];
    BSNiLinesConstructor LinesConstructor;
    unsigned char spParentNode[8];
};

void FUN_141ce3ed0(BSGeometryConstructor* obj, NiPoint3* vertexArray, unsigned int count, const NiPoint3* source, const NiMatrix3& matrix);
void FUN_141d03800(BSNiLinesConstructor* obj, unsigned int count, const NiPoint3* vertices, const NiColorA* colors, const bool* flags);

extern NiPoint3 DAT_145c08da0;
extern NiMatrix3 DAT_143848810;

// src: PC_PDB_2019 0x141ce32a0
void BSGeometryConstructor::AddWireTriangle(const NiPoint3* apVerts, const NiColorA& arColor)
{
    unsigned int boolArray;
    NiPoint3 vertexArray[4];
    NiColorA colorArray[4];

    boolArray = 0x10101;

    vertexArray[0].x = apVerts[0].x;
    vertexArray[0].y = apVerts[0].y;
    vertexArray[0].z = apVerts[0].z;
    vertexArray[1].x = apVerts[1].x;
    vertexArray[1].y = apVerts[1].y;
    vertexArray[1].z = apVerts[1].z;
    vertexArray[2].x = apVerts[2].x;
    vertexArray[2].y = apVerts[2].y;
    vertexArray[2].z = apVerts[2].z;
    vertexArray[3].x = apVerts[0].x;
    vertexArray[3].y = apVerts[0].y;
    vertexArray[3].z = apVerts[0].z;

    colorArray[0] = arColor;
    colorArray[1] = arColor;
    colorArray[2] = arColor;
    colorArray[3] = arColor;

    FUN_141ce3ed0(this, vertexArray, 4, &DAT_145c08da0, DAT_143848810);
    FUN_141d03800(&this->LinesConstructor, 4, vertexArray, colorArray, reinterpret_cast<const bool*>(&boolArray));
}
}   // namespace f4m_141ce32a0

// @f4 0x141ce3390
namespace f4m_141ce3390 {
// src: PDB 1.10.155
class NiNode;

// src: PDB 1.10.155
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155
struct NiMatrix3
{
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
struct BSGeometryConstructor
{
    BSNiTriShapeConstructor TriShapeConstructor;
    BSNiLinesConstructor LinesConstructor;
    NiNode *spParentNode;

    void AddQuad(const NiPoint3 *apVerts, const NiColorA *arColor);
};

extern "C" const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO  // src: PDB 1.10.155
extern "C" const NiMatrix3 DAT_143848810;  // NiMatrix3::IDENTITY  // src: PDB 1.10.155

// BSGeometryConstructor::TransformVertices  // src: PDB 1.10.155
extern "C" void __fastcall FUN_141ce3ed0(BSGeometryConstructor *a_this, NiPoint3 *apVerts, unsigned int auiCount,
                                         const NiPoint3 *apTranslate, const NiMatrix3 *apRotate);
// BSNiTriShapeConstructor::AddTriangles  // src: PDB 1.10.155
extern "C" void __fastcall FUN_141d03010(BSNiTriShapeConstructor *a_this, unsigned int auiCount, const NiPoint3 *apVerts,
                                         const NiColorA *arColor);

// BSGeometryConstructor::AddQuad  // src: PDB 1.10.155
void FUN_141ce3390(BSGeometryConstructor *a_this, const NiPoint3 *apVerts, const NiColorA *arColor)
{
    NiPoint3 triangle1[3];
    NiPoint3 triangle2[3];

    triangle1[0].x = apVerts[0].x;
    triangle1[0].y = apVerts[0].y;
    triangle1[0].z = apVerts[0].z;
    triangle1[1].x = apVerts[1].x;
    triangle1[1].y = apVerts[1].y;
    triangle1[1].z = apVerts[1].z;
    triangle1[2].x = apVerts[2].x;
    triangle1[2].y = apVerts[2].y;
    triangle1[2].z = apVerts[2].z;
    FUN_141ce3ed0(a_this, triangle1, 3, &DAT_145c08da0, &DAT_143848810);
    FUN_141d03010(&a_this->TriShapeConstructor, 3, triangle1, arColor);

    triangle2[0].x = apVerts[0].x;
    triangle2[0].y = apVerts[0].y;
    triangle2[0].z = apVerts[0].z;
    triangle2[1].x = apVerts[2].x;
    triangle2[1].y = apVerts[2].y;
    triangle2[1].z = apVerts[2].z;
    triangle2[2].x = apVerts[3].x;
    triangle2[2].y = apVerts[3].y;
    triangle2[2].z = apVerts[3].z;
    FUN_141ce3ed0(a_this, triangle2, 3, &DAT_145c08da0, &DAT_143848810);
    FUN_141d03010(&a_this->TriShapeConstructor, 3, triangle2, arColor);
}
}   // namespace f4m_141ce3390

// @f4 0x141ce3500
namespace f4m_141ce3500 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    float x, y, z;
};

class NiColorA
{
public:
    float r, g, b, a;
};

class NiMatrix3
{
public:
    float m_afEntry[9];
};

class BSNiLinesConstructor
{
public:
    void AddLines(unsigned int auiCount, const NiPoint3* apVerts,
                  const NiColorA* apColors, const unsigned char* apucFlags);
};

class BSGeometryConstructor
{
public:
    unsigned char m_aucTriShape[0x28];       // BSNiTriShapeConstructor
    BSNiLinesConstructor LinesConstructor;   // +0x28
    unsigned char m_aucTail[0x28];           // ends at 0x58 = 88

    void AddWireQuad(const NiPoint3* apVerts, const NiColorA& arColor);

protected:
    void TransformVertices(NiPoint3* apVerts, unsigned int auiCount,
                           const NiPoint3& arArg, const NiMatrix3& arMatrix);
};

extern NiPoint3 DAT_145c08da0;
extern NiMatrix3 DAT_143848810;

void BSGeometryConstructor::AddWireQuad(const NiPoint3* apVerts, const NiColorA& arColor)
{
    unsigned char aucLineFlags[5] = { 1, 1, 1, 1, 0 };
    NiPoint3 aVertices[5] = { apVerts[0], apVerts[1], apVerts[2], apVerts[3], apVerts[0] };
    NiColorA aColors[5] = { arColor, arColor, arColor, arColor, arColor };

    TransformVertices(aVertices, 5, DAT_145c08da0, DAT_143848810);
    LinesConstructor.AddLines(5, aVertices, aColors, aucLineFlags);
}
}   // namespace f4m_141ce3500

// @f4 0x141ce3620
namespace f4m_141ce3620 {
class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

class NiMatrix3;

class BSNiLinesConstructor {
public:
    void AddLine(const NiPoint3& arStart, const NiPoint3& arEnd, const NiColorA& arColor, const NiColorA& arColor2);
};

class BSGeometryConstructor {
public:
    void AddLine(const NiPoint3& arStart, const NiPoint3& arEnd, const NiColorA& arColor);
protected:
    void TransformVertices(NiPoint3* vertices, uint32_t count, const NiPoint3& source, const NiMatrix3& matrix);
public:
    uint8_t TriShapeConstructor[40];
    BSNiLinesConstructor LinesConstructor;
    uint8_t spParentNode[8];
};

extern NiMatrix3 DAT_143848810;
extern NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x141ce3620
void BSGeometryConstructor::AddLine(const NiPoint3& arStart, const NiPoint3& arEnd, const NiColorA& arColor)
{
    NiPoint3 lineVertices[2];
    lineVertices[0].x = arStart.x;
    lineVertices[0].y = arStart.y;
    lineVertices[0].z = arStart.z;
    lineVertices[1].x = arEnd.x;
    lineVertices[1].y = arEnd.y;
    lineVertices[1].z = arEnd.z;
    TransformVertices(lineVertices, 2, DAT_145c08da0, DAT_143848810);
    LinesConstructor.AddLine(lineVertices[0], lineVertices[1], arColor, arColor);
}
}   // namespace f4m_141ce3620

// @f4 0x141ce36c0
namespace f4m_141ce36c0 {
struct Point3
{
    float x;
    float y;
    float z;

    Point3(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Color4
{
    float r;
    float g;
    float b;
    float a;
};

struct LineBatch
{
    uint32_t count;
    Point3* positions;
    Color4* colors;
    bool* startsLine;
};

struct DebugDrawState
{
    unsigned char stateBeforeLines[0x28];
    LineBatch lines;
};

struct Transform;
extern Transform DAT_143848810;
extern Point3 DAT_145c08da0;

void FUN_141ce3ed0(DebugDrawState* state, Point3* points, int count, const Point3& origin,
                   const Transform& transform);
void FUN_141d03700(LineBatch* batch, const Point3& start, const Point3& end,
                   const Color4& startColor, const Color4& endColor);

void FUN_141ce36c0(DebugDrawState* state, const Point3& start, const Point3& end,
                   const Color4& startColor, const Color4& endColor)
{
    Point3 points[] = {
        Point3(start.x, start.y, start.z),
        Point3(end.x, end.y, end.z)
    };
    FUN_141ce3ed0(state, points, 2, DAT_145c08da0, DAT_143848810);
    FUN_141d03700(&state->lines, points[0], points[1], startColor, endColor);
}
}   // namespace f4m_141ce36c0

// @f4 0x141ce3de0
namespace f4m_141ce3de0 {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
};

void FUN_141d03310();
void FUN_141d039a0(void*);

void FUN_141ce3de0(Object* apThis)
{
	FUN_141d03310();
	FUN_141d039a0(&apThis->k28);
}
}   // namespace f4m_141ce3de0

// @f4 0x141ce3e30
namespace f4m_141ce3e30 {
struct RefCounted_141ce3e30 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_141ce3e30 {
    RefCounted_141ce3e30* unk00;
    uint8_t unk08[0x40];
    RefCounted_141ce3e30* unk48;
    RefCounted_141ce3e30* unk50;
};

static inline void DecRef_141ce3e30(RefCounted_141ce3e30* ptr)
{
    if (ptr != nullptr) {
        long old = _InterlockedDecrement(&ptr->refCount);
        if (old == 0) {
            void** vtbl = *reinterpret_cast<void***>(ptr);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(ptr);
        }
    }
}

extern "C" void FUN_141ce3e30(Cls_141ce3e30* self, RefCounted_141ce3e30* value)
{
    RefCounted_141ce3e30* old = self->unk00;
    if (old != value) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->unk00 = value;
        DecRef_141ce3e30(old);
    }

    RefCounted_141ce3e30* old48 = self->unk48;
    if (old48 != value) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->unk48 = value;
        DecRef_141ce3e30(old48);
    }

    RefCounted_141ce3e30* old50 = self->unk50;
    if (old50 != value) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->unk50 = value;
        DecRef_141ce3e30(old50);
    }
}
}   // namespace f4m_141ce3e30
