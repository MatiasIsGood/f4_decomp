// src/f4staging/f4blk_141d00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141d03010
namespace f4m_141d03010 {
struct Entry_141d03010
{
    uint32_t unk00;                
    uint32_t unk04;                
    uint32_t unk08;                
};

struct Source_141d03010
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint32_t unk20;                
};

struct Vertex_141d03010
{
    uint32_t unk00;                
    uint32_t unk04;                
    uint32_t unk08;                
    uint32_t unk0c;                
};

struct Builder_141d03010
{
    uint64_t unk00;                
    Entry_141d03010* entries;      
    Vertex_141d03010* vertices;    
    uint16_t* indices;             
    uint32_t vertexCount;          
    uint32_t indexCount;           
};

void FUN_141d03310(Builder_141d03010* builder);

void FUN_141d03010(Builder_141d03010* builder, uint32_t count, const Source_141d03010* source, const Vertex_141d03010* vertex)
{
    if (builder->vertexCount + count > 0xffff || builder->indexCount + count > 0x2fffd)
        FUN_141d03310(builder);

    Source_141d03010* destination = (Source_141d03010*)&builder->entries[builder->vertexCount];
    destination->unk00 = source->unk00;
    destination->unk08 = source->unk08;
    destination->unk10 = source->unk10;
    destination->unk18 = source->unk18;
    destination->unk20 = source->unk20;

    for (uint32_t i = 0; i < count; ++i)
    {
        builder->vertices[builder->vertexCount + i] = *vertex;
        builder->indices[builder->indexCount + i] = (uint16_t)i + (uint16_t)builder->vertexCount;
    }

    builder->vertexCount += count;
    builder->indexCount += count;
}
}   // namespace f4m_141d03010

// @f4 0x141d03100
namespace f4m_141d03100 {
struct MeshData_141d03100 {
    uint64_t unk00;
    void* vertices;          
    void* unk10;             
    uint16_t* indices;       
    uint32_t vertexCount;    
    uint32_t indexCount;     
};

void FUN_141d03310(MeshData_141d03100* self);

void FUN_141d03100(MeshData_141d03100* self, uint32_t vertexCount, uint32_t indexCount,
                   const void* vertexData, const void* unkData, const uint16_t* indexData)
{
    if (self->vertexCount + vertexCount > 0xffff || self->indexCount + indexCount > 0x2fffd)
        FUN_141d03310(self);

    memcpy((uint8_t*)self->vertices + (uint64_t)self->vertexCount * 12, vertexData, (uint64_t)vertexCount * 12);
    memcpy((uint8_t*)self->unk10 + (uint64_t)self->vertexCount * 16, unkData, (uint64_t)vertexCount * 16);
    memcpy(self->indices + self->indexCount, indexData, (uint64_t)indexCount * 2);

    for (uint32_t i = 0; i < indexCount; i++)
        self->indices[self->indexCount + i] += (uint16_t)self->vertexCount;

    self->vertexCount += vertexCount;
    self->indexCount += indexCount;
}
}   // namespace f4m_141d03100

// @f4 0x141d03200
namespace f4m_141d03200 {
// src: PC_PDB_2019 0x141d03200
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(NiPoint3 const& o) { x=o.x; y=o.y; z=o.z; return *this; }
};
class NiColorA {
public:
    float r, g, b, a;
};

template <class T>
class BSScrapArray {
    char m_pad0[8];
    T* m_pData;
    char m_pad1[8];
    unsigned int m_uiSize;
public:
    unsigned int size() const { return m_uiSize; }
    T const& operator[](unsigned int i) const { return m_pData[i]; }
};

class BSNiTriShapeConstructor {
    void* spParentNode;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    unsigned short* pIndicesArray;
    unsigned int uiVertexCount;
    unsigned int uiIndicesCount;
public:
    void Flush();
    void AddTriangles(BSScrapArray<NiPoint3> const& arVertexArray,
                      BSScrapArray<NiColorA> const& arColorArray,
                      BSScrapArray<unsigned short> const& arIndicesArray);
};

void BSNiTriShapeConstructor::AddTriangles(BSScrapArray<NiPoint3> const& arVertexArray,
                                           BSScrapArray<NiColorA> const& arColorArray,
                                           BSScrapArray<unsigned short> const& arIndicesArray)
{
    if (uiVertexCount + arVertexArray.size() > 0xffff ||
        arIndicesArray.size() + uiIndicesCount > 0x2fffd)
        Flush();

    unsigned int j = 0;
    while (j < arIndicesArray.size()) {
        unsigned short idx = arIndicesArray[j] + uiVertexCount;
        pIndicesArray[uiIndicesCount++] = idx;
        ++j;
    }

    unsigned int i = 0;
    while (i < arVertexArray.size()) {
        pVertexArray[uiVertexCount] = arVertexArray[i];
        pColorArray[uiVertexCount] = arColorArray[i];
        ++uiVertexCount;
        ++i;
    }
}
}   // namespace f4m_141d03200

// @f4 0x141d03310
namespace f4m_141d03310 {
struct Obj1;
struct Obj2;
struct Obj3;

struct Ctor
{
    void* spParentNode;
    void* pVertexArray;
    void* pColorArray;
    void* pIndicesArray;
    uint32_t uiVertexCount;
    uint32_t uiIndicesCount;
};

struct Obj1
{
    virtual void vf0();
    virtual void* vf1(int, void*, uint32_t, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, bool);
};

struct Obj2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void* vf42(int, void*);
};

struct Obj3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58(void*, bool);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145c08f08;
void FUN_141b0f450(void*, void*);
void* FUN_141b0e470(void*);
void FUN_141b14580(void*, void*);
void* FUN_141b13f70(void*, unsigned __int64, unsigned __int64);
void* FUN_142936d44(void*, const void*, unsigned __int64);
void FUN_140196590(void*, void*);

void FUN_141d03310(Ctor* a1)
{
    if (a1->uiVertexCount > 0 && a1->uiIndicesCount > 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* scrap = FUN_141b0e470(&DAT_1438cc980);
        void* positions = FUN_141b13f70(scrap, (unsigned __int64)a1->uiVertexCount * 12, 8);
        void* colors = FUN_141b13f70(scrap, (unsigned __int64)a1->uiVertexCount * 16, 8);
        void* indices = FUN_141b13f70(scrap, (unsigned __int64)a1->uiIndicesCount * 2, 8);
        FUN_142936d44(positions, a1->pVertexArray, (unsigned __int64)a1->uiVertexCount * 12);
        FUN_142936d44(colors, a1->pColorArray, (unsigned __int64)a1->uiVertexCount * 16);
        FUN_142936d44(indices, a1->pIndicesArray, (unsigned __int64)a1->uiIndicesCount * 2);
        void* mgr = DAT_145c08f08;
        void* shape = ((Obj1*)mgr)->vf1((int)(a1->uiIndicesCount / 3u), indices, a1->uiVertexCount, positions, 0, 0, 0, 0, 0, colors, 0, 0, 0, 0, 0, false);
        void* prop = ((Obj2*)DAT_145c08f08)->vf42(0, 0);
        FUN_140196590(shape, prop);
        ((Obj3*)a1->spParentNode)->vf58(shape, true);
        a1->uiVertexCount = 0;
        a1->uiIndicesCount = 0;
        FUN_141b14580(scrap, indices);
        FUN_141b14580(scrap, colors);
        FUN_141b14580(scrap, positions);
    }
}
}   // namespace f4m_141d03310

// @f4 0x141d03510
namespace f4m_141d03510 {
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool zero);
    static void* AllocateChecked(size_t size);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern "C" {
extern MemoryManager DAT_1438cc980;  // cbuffer
extern unsigned int DAT_1438cce00;  // uiinitFence
}

struct NiColorA {
    float r, g, b, a;
};

class NiNode {
public:
    void* vtable;
    volatile long uiRefCount;
};

struct NiPointerNode {
    NiNode* ptr;
    NiPointerNode(NiNode* node) : ptr(node) {
        if (node)
            _InterlockedIncrement(&node->uiRefCount);
    }
};

class BSNiLinesConstructor {
public:
    unsigned int uiVertexCount;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    unsigned char* pBoolArray;
    NiPointerNode spParentNode;

    BSNiLinesConstructor(NiNode* apParent);  // src: PC_PDB_2019 0x141d03510
};

void* MemoryManager::AllocateChecked(size_t size) {
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

static inline NiColorA* InitColors(NiColorA* colors) {
    NiColorA* color = colors;
    for (int i = 0xfffe; i >= 0; --i) {
        color->r = 0.0f;
        color->g = 0.0f;
        color->b = 0.0f;
        color->a = 0.0f;
        ++color;
    }
    return colors;
}

BSNiLinesConstructor::BSNiLinesConstructor(NiNode* apParent)
    : uiVertexCount(0),
      pVertexArray(nullptr),
      pColorArray(nullptr),
      pBoolArray(nullptr),
      spParentNode(apParent) {
    pVertexArray = static_cast<NiPoint3*>(MemoryManager::AllocateChecked(0xbfff4));
    NiColorA* colors = static_cast<NiColorA*>(MemoryManager::AllocateChecked(0xffff0));
    pColorArray = colors ? InitColors(colors) : nullptr;
    pBoolArray = static_cast<unsigned char*>(MemoryManager::AllocateChecked(0xffff));
}
}   // namespace f4m_141d03510

// @f4 0x141d03630
namespace f4m_141d03630 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141d03630(Object* apArg1)
{
    void* value3 = apArg1->m8;
    if (DAT_1438cce00 != 2)
    {
        void* value = apArg1->m8;
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        value3 = value;
    }
    FUN_141b0f2e0(DAT_1438cc980, value3, 0);
    void* value7 = apArg1->m10;
    if (DAT_1438cce00 != 2)
    {
        void* value5 = apArg1->m10;
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        value7 = value5;
    }
    FUN_141b0f2e0(DAT_1438cc980, value7, 0);
    void* value11 = apArg1->m18;
    if (DAT_1438cce00 != 2)
    {
        void* value9 = apArg1->m18;
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        value11 = value9;
    }
    FUN_141b0f2e0(DAT_1438cc980, value11, 0);
    if (apArg1->m20 != 0)
    {
        Object2* value13 = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value13->vf1();
        }
    }
}
}   // namespace f4m_141d03630

// @f4 0x141d03700
namespace f4m_141d03700 {
// A line segment's endpoint color (RGBA).
struct NiColorA                         // src: PDB 1.10.155
{
    float r;
    float g;
    float b;
    float a;
};

// Accumulates line vertices, colors and flags before flushing them to a scene graph node.
struct BSNiLinesConstructor             // src: PDB 1.10.155
{
    unsigned int uiVertexCount;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    unsigned char* pBoolArray;
};

void FUN_141d039a0(BSNiLinesConstructor* aThis);  // src: PDB 1.10.155 (BSNiLinesConstructor::Flush)

// BSNiLinesConstructor::AddLine  // src: PDB 1.10.155
void FUN_141d03700(BSNiLinesConstructor* aThis, const NiPoint3* arStart, const NiPoint3* arEnd,
                   const NiColorA* arStartColor, const NiColorA* arEndColor)
{
    if (aThis->uiVertexCount + 2 > 0xFFFF)
        FUN_141d039a0(aThis);

    NiPoint3* vertexArray = aThis->pVertexArray;
    unsigned int vertexCount = aThis->uiVertexCount;
    vertexArray[vertexCount] = *arStart;

    NiPoint3* endVertexArray = aThis->pVertexArray;
    unsigned int endVertexIndex = aThis->uiVertexCount + 1;
    endVertexArray[endVertexIndex] = *arEnd;

    __int64 colorIndex = aThis->uiVertexCount;
    NiColorA* colorArray = aThis->pColorArray;
    colorArray[colorIndex].r = arStartColor->r;
    colorArray[colorIndex].g = arStartColor->g;
    colorArray[colorIndex].b = arStartColor->b;
    colorArray[colorIndex].a = arStartColor->a;

    aThis->pColorArray[aThis->uiVertexCount + 1] = *arEndColor;

    aThis->pBoolArray[aThis->uiVertexCount] = 1;
    aThis->pBoolArray[aThis->uiVertexCount + 1] = 0;

    aThis->uiVertexCount += 2;
}
}   // namespace f4m_141d03700

// @f4 0x141d03800
namespace f4m_141d03800 {
class NiColorA {
public:
    float r, g, b, a;
};

class NiNode;

class BSNiLinesConstructor {
public:
    void AddLines(unsigned int auiVertexCount, const NiPoint3* apVertexArray, const NiColorA* apColorArray, const unsigned char* apBoolArray);
    void Flush();

    unsigned int uiVertexCount;      // 00
    NiPoint3* pVertexArray;          // 08
    NiColorA* pColorArray;           // 10
    unsigned char* pBoolArray;       // 18
    NiNode* spParentNode;            // 20
};

// src: PC_PDB_2019 0x141d03800
void BSNiLinesConstructor::AddLines(unsigned int auiVertexCount, const NiPoint3* apVertexArray, const NiColorA* apColorArray, const unsigned char* apBoolArray) {
    if (uiVertexCount + auiVertexCount > 0xffff)
        Flush();
    memcpy(&pVertexArray[uiVertexCount], apVertexArray, auiVertexCount * sizeof(NiPoint3));
    memcpy(&pColorArray[uiVertexCount], apColorArray, auiVertexCount * sizeof(NiColorA));
    memcpy(&pBoolArray[uiVertexCount], apBoolArray, auiVertexCount * sizeof(unsigned char));
    uiVertexCount += auiVertexCount;
}
}   // namespace f4m_141d03800

// @f4 0x141d038b0
namespace f4m_141d038b0 {
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

template <typename T>
struct BSScrapArray
{
    uint8_t pad0[8];
    T* data;
    uint8_t pad10[8];
    uint32_t count;
    uint32_t pad1c;
};

class BSNiLinesConstructor
{
public:
    uint32_t uiVertexCount;
    uint8_t pad04[4];
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    uint8_t* pBoolArray;
    uint64_t spParentNode;

    void AddLines(BSScrapArray<NiPoint3> const& arVertexArray, BSScrapArray<NiColorA> const& arColorArray, BSScrapArray<unsigned char> const& arBoolArray);
    void Flush();
};

// src: PC_PDB_2019 0x141d038b0
void BSNiLinesConstructor::AddLines(BSScrapArray<NiPoint3> const& arVertexArray, BSScrapArray<NiColorA> const& arColorArray, BSScrapArray<unsigned char> const& arBoolArray)
{
    uint32_t total = uiVertexCount + arVertexArray.count;
    if (total > 0xffff)
        Flush();

    uint32_t index = 0;
    if (index < arVertexArray.count)
    {
        do
        {
            NiPoint3 const& srcVertex = arVertexArray.data[index];
            NiPoint3& dstVertex = pVertexArray[uiVertexCount];
            dstVertex.x = srcVertex.x;
            dstVertex.y = srcVertex.y;
            dstVertex.z = srcVertex.z;

            NiColorA* srcColor = arColorArray.data;
            NiColorA* dstColor = pColorArray;
            uint64_t colorIndex = index;
            uint64_t dstColorIndex = uiVertexCount;
            dstColor[dstColorIndex] = srcColor[colorIndex];

            uint8_t flag = arBoolArray.data[index];
            pBoolArray[uiVertexCount] = flag;
            ++index;
            ++uiVertexCount;
        } while (index < arVertexArray.count);
    }
}
}   // namespace f4m_141d038b0

// @f4 0x141d039a0
namespace f4m_141d039a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
    Object6* m20;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void* vf18(unsigned int, void*, int, void*, __int64, __int64, __int64, __int64, __int64, void*, __int64, __int64, __int64, __int64, __int64);
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual Object3* vf42(unsigned char, int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void* vf42(Object4*);
    int m8;
};

struct Object4
{
    uint8_t pad0[0x138];
    Object5* m138;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void* vf58(Object4*, unsigned char);
};

extern Object2* DAT_145c08f08;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void* FUN_141b0f450(void*, void*);
void* FUN_141b13f70(void*, unsigned __int64, int);
void* FUN_141b14580(void*, void*);

void FUN_141d039a0(Object* apArg1)
{
    if (apArg1->m0 > 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = FUN_141b0e470(DAT_1438cc980);
        void* vertices = FUN_141b13f70(heap, (((unsigned __int64)(unsigned int)apArg1->m0) * 3) << 2, 8);
        void* normals = FUN_141b13f70(heap, ((unsigned __int64)(unsigned int)apArg1->m0) << 4, 8);
        void* indices = FUN_141b13f70(heap, ((unsigned __int64)(unsigned int)(apArg1->m0 * 2 - 2)) + ((unsigned __int64)(unsigned int)(apArg1->m0 * 2 - 2)), 8);
        int indexCount = 0;
        int srcIndex = 0;
        if (apArg1->m0 > 0)
        {
            do
            {
                if (((unsigned char*)apArg1->m18)[(unsigned int)srcIndex] != 0)
                {
                    ((unsigned short*)indices)[(unsigned int)indexCount] = srcIndex;
                    ((unsigned short*)indices)[(unsigned int)(indexCount + 1)] = srcIndex + 1;
                    indexCount += 2;
                }
                srcIndex++;
            } while (((unsigned int)srcIndex) < apArg1->m0);
        }
        memcpy(vertices, apArg1->m8, (((unsigned __int64)(unsigned int)apArg1->m0) * 3) << 2);
        memcpy(normals, apArg1->m10, ((unsigned __int64)(unsigned int)apArg1->m0) << 4);
        Object4* meshData = (Object4*)DAT_145c08f08->vf18((unsigned int)indexCount >> 1, indices, apArg1->m0, vertices, 0, 0, 0, 0, 0, normals, 0, 0, 0, 0, 0);
        Object3* mesh = (Object3*)(DAT_145c08f08->vf42(1, 0));
        if (mesh != 0)
        {
            mesh->vf42(meshData);
        }
        if ((void*)meshData->m138 != (void*)mesh)
        {
            Object5* oldRef = meshData->m138;
            if (mesh != 0)
            {
                void* newRef = meshData->m138;
                _InterlockedIncrement((long*)&mesh->m8);
                oldRef = (Object5*)newRef;
            }
            meshData->m138 = (Object5*)mesh;
            if (oldRef != 0)
            {
                long fc_t1 = _InterlockedDecrement ( ( long * ) & oldRef -> m8 ) ;
                if ( fc_t1 == 0 ) {
                    oldRef->vf1();
                }
            }
        }
        apArg1->m20->vf58(meshData, 1);
        apArg1->m0 = 0;
        FUN_141b14580(heap, normals);
        FUN_141b14580(heap, vertices);
        FUN_141b14580(heap, indices);
    }
}
}   // namespace f4m_141d039a0

// @f4 0x141d03be0
namespace f4m_141d03be0 {
// The destructor of BSShapeConstructor: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSShapeConstructor {
public:
    virtual ~BSShapeConstructor();
};

BSShapeConstructor::~BSShapeConstructor()
{
}
}   // namespace f4m_141d03be0

// @f4 0x141d03c00
namespace f4m_141d03c00 {
class BSShapeConstructor;

bool FUN_141d03c00(const BSShapeConstructor*)
{
    return false;
}
}   // namespace f4m_141d03c00
