// src/f4staging/f4blk_141d20000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141d27060
namespace f4m_141d27060 {
class NiPoint2 { public: float x, y; };
class NiColorA { public: float r, g, b, a; };
class ScrapHeap {
public:
  void* Allocate(unsigned long long size, unsigned long long align);
  void Deallocate(void* p);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (DAT_1438cce00 != 2) UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)&DAT_1438cc980;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class TriShape;
class Renderer {
public:
  char pad;
  TriShape* CreateTriShape(unsigned int& size, void* data, unsigned long long desc, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer DAT_1461e0900;
class BSSubIndexTriShape {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x190 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSSubIndexTriShape(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numTris, unsigned int numSegs);
};
namespace BSGraphics {
namespace Utility {
BSSubIndexTriShape* CreateSubIndexTriShape(unsigned int auiNumTriangles, unsigned int auiNumSegments, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
  char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
  TriShape* shape = DAT_1461e0900.CreateTriShape(uibufsize, buf, desc, apIndices, auiNumTriangles * 3);
  BSSubIndexTriShape* result = new BSSubIndexTriShape(shape, desc, auiNumVertices, auiNumTriangles, auiNumSegments);
  heap->Deallocate(buf);
  result->kBound.ComputeFromData(auiNumVertices, apPositions);
  return result;
}
}
}
}   // namespace f4m_141d27060

// @f4 0x141d27340
namespace f4m_141d27340 {
class NiPoint2 { public: float x, y; };
class NiColorA { public: float r, g, b, a; };
class ScrapHeap {
public:
  void* Allocate(unsigned long long size, unsigned long long align);
  void Deallocate(void* p);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (DAT_1438cce00 != 2) UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)&DAT_1438cc980;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class LineShape;
class Renderer {
public:
  char pad;
  LineShape* CreateLineShape(void* data, unsigned int size, unsigned long long desc, unsigned int numVerts, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer DAT_1461e0900;
class BSLines {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x170 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSLines(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numLines);
};
namespace BSGraphics {
namespace Utility {
BSLines* CreateLineShape(unsigned int auiNumLines, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
  char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
  LineShape* shape = DAT_1461e0900.CreateLineShape(buf, uibufsize, desc, auiNumVertices, apIndices, auiNumLines * 2);
  heap->Deallocate(buf);
  BSLines* result = new BSLines(shape, desc, auiNumVertices, auiNumLines);
  result->kBound.ComputeFromData(auiNumVertices, apPositions);
  return result;
}
}
}
}   // namespace f4m_141d27340

// @f4 0x141d27610
namespace f4m_141d27610 {
// Builds a dynamic line shape: packs the vertex streams into a scrap buffer, creates the
// BSDynamicLines geometry, fills its dynamic data and renderer shape, and computes its bound.

// src: PC_PDB_2019
class ScrapHeap {
public:
    // src: PC_PDB_2019 0x141b13f70
    void* Allocate(size_t size, size_t alignment);
    // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);
    // src: PC_PDB_2019 0x141b0e470
    ScrapHeap* GetThreadScrapHeap();

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
class NiPoint2;
// src: PC_PDB_2019
class NiPoint3;
// src: PC_PDB_2019
class NiColorA;

// src: PC_PDB_2019
class NiBound {
public:
    // src: PC_PDB_2019 0x141bb1a90
    void ComputeFromData(int count, const NiPoint3* points);

    float centerX;
    float centerY;
    float centerZ;
    float radius;
};

// Objects of the Ni hierarchy live on the aligned engine heap.  src: PC_PDB_2019
class NiMemObject {
public:
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0x10, true); }
    void operator delete(void* block) { MemoryManager::Instance().Deallocate(block, true); }
};

namespace BSGraphics {
    // src: PC_PDB_2019
    class DynamicLineShape;

    // src: PC_PDB_2019
    class Renderer {
    public:
        // src: PC_PDB_2019 0x141d0d180
        DynamicLineShape* CreateDynamicLineShape(void* vertexData, uint32_t vertexDataSize, uint64_t vertexDesc,
            uint32_t vertexCount, uint16_t* indices, uint32_t indexCount);
    };
}

// src: PC_PDB_2019
class BSDynamicLines : public NiMemObject {
public:
    // src: PC_PDB_2019 0x142976c50
    BSDynamicLines(uint64_t vertexDesc, uint32_t vertexCount, uint32_t lineCount, uint32_t dynamicDataSize);

    // src: PC_PDB_2019 0x142976db0
    void* LockDynamicData();
    // src: PC_PDB_2019 0x142976de0
    void UnlockDynamicData();

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiBound bound;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
};

void FUN_141bb15e0(BSDynamicLines* geometry, BSGraphics::DynamicLineShape* shape);

extern BSGraphics::Renderer DAT_1461e0900;

namespace BSGraphics {
namespace Utility {

    // src: PC_PDB_2019 0x141d23c10
    uint64_t PackVertexData(uint32_t vertexCount, NiPoint3* positions, NiPoint2* texCoords0, NiColorA* colors,
        NiPoint3* normals, NiPoint3* binormals, NiPoint3* tangents, NiColorA* texCoords1, NiColorA* texCoords2,
        uint8_t* boneIndices, NiColorA* boneWeights, NiColorA* landData, float* eyeData, char* buffer,
        uint32_t& bufferSize, uint16_t* triangles, uint32_t triangleCount, uint16_t* dynamicData,
        uint32_t dynamicStride);

    // src: PC_PDB_2019 0x141d27610
    BSDynamicLines* CreateDynamicLineShape(uint32_t lineCount, uint32_t indexLineCount, uint16_t* indices,
        uint32_t vertexCount, NiPoint3* positions, NiPoint2* texCoords0, NiColorA* colors, NiPoint3* normals,
        NiPoint3* binormals, NiPoint3* tangents, NiColorA* texCoords1, NiColorA* texCoords2, uint8_t* boneIndices,
        NiColorA* boneWeights, NiColorA* landData, float* eyeData)
    {
        ScrapHeap* scrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
        uint32_t bufferSize = 0;
        uint64_t vertexDesc = PackVertexData(vertexCount, positions, texCoords0, colors, normals, binormals,
            tangents, texCoords1, texCoords2, boneIndices, boneWeights, landData, eyeData, 0, bufferSize, 0,
            lineCount, 0, 0);
        uint32_t stride = (vertexDesc >> 2) & 0x3C;
        char* buffer = static_cast<char*>(scrapHeap->Allocate(bufferSize, 8));
        BSDynamicLines* lines = new BSDynamicLines(vertexDesc, vertexCount, indexLineCount, stride * vertexCount);
        uint16_t* dynamicData = static_cast<uint16_t*>(lines->LockDynamicData()) + 3;
        PackVertexData(vertexCount, positions, texCoords0, colors, normals, binormals, tangents, texCoords1,
            texCoords2, boneIndices, boneWeights, landData, eyeData, buffer, bufferSize, 0, lineCount,
            dynamicData, stride);
        BSGraphics::DynamicLineShape* shape = DAT_1461e0900.CreateDynamicLineShape(buffer, bufferSize, vertexDesc,
            vertexCount, indices, indexLineCount * 2);
        FUN_141bb15e0(lines, shape);
        lines->UnlockDynamicData();
        if (positions) {
            lines->bound.ComputeFromData(vertexCount, positions);
        }
        scrapHeap->Deallocate(buffer);
        return lines;
    }

}
}
}   // namespace f4m_141d27610

// @f4 0x141d27930
namespace f4m_141d27930 {
void FUN_1406945c0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141d27930(int64_t argument1,int64_t argument2,uint32_t argument3,uint32_t argument4)



{

  FUN_1406945c0((uint64_t)(argument2),(uint64_t)(0xc),(uint64_t)(argument1),(uint64_t)(argument4),(uint64_t)(argument3));

  FUN_1406945c0((uint64_t)(argument2 + 4),(uint64_t)(0xc),(uint64_t)(argument1 + 2),(uint64_t)(argument4),(uint64_t)(argument3));

  FUN_1406945c0((uint64_t)(argument2 + 8),(uint64_t)(0xc),(uint64_t)(argument1 + 4),(uint64_t)(argument4),(uint64_t)(argument3));

  return;

}
}   // namespace f4m_141d27930

// @f4 0x141d279c0
namespace f4m_141d279c0 {
uint64_t FUN_141bc40c0(uint64_t, uint32_t, uint64_t, uint32_t, uint64_t);

uint64_t FUN_141d279c0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141bc40c0(arg2, static_cast<uint32_t>(static_cast<uint64_t>(12) - 0x4), arg1, 12, static_cast<uint64_t>(static_cast<uint32_t>(arg3)));
    FUN_141bc40c0(arg2 + 0x2, 8, arg1 + 0x4, static_cast<uint32_t>(static_cast<uint64_t>(8) + 0x4), static_cast<uint64_t>(static_cast<uint32_t>(arg3)));
    const uint64_t callResult3 = FUN_141bc40c0(arg2 + 0x4, 8, arg1 + 0x8, static_cast<uint32_t>(static_cast<uint64_t>(8) + 0x4), static_cast<uint64_t>(static_cast<uint32_t>(arg3)));
    return callResult3;
}
}   // namespace f4m_141d279c0

// @f4 0x141d27a40
namespace f4m_141d27a40 {
// src: PC_PDB_2019 0x141d27a40 (function name)
// src: PDB 1.10.155 (parameter names; ConvertFloatToHalf and its parameter)

namespace BSGraphics
{
    namespace Utility
    {
        // One float as a 16-bit float. The sign bit moves down to bit 15. A magnitude above the largest half
        // saturates; one below the smallest normal half is shifted down into a denormal; any other gets the half's
        // exponent bias. The result is rounded to nearest (ties to even) and keeps ten bits of mantissa.
        // This function is defined here, written inline only so the checker accepts a second definition: the
        // original unit defined it beside the function below (its own copy is at 0x141d2d200), and the compiler
        // inlines it there, as in the game.
        inline unsigned short ConvertFloatToHalf(float Value)
        {
            unsigned int bits = *reinterpret_cast<unsigned int*>(&Value);
            unsigned int sign = (bits & 0x80000000) >> 16;
            bits &= 0x7FFFFFFF;

            unsigned int half;
            if (bits > 0x47FFEFFF)
            {
                half = 0x7FFF;
            }
            else
            {
                if (bits < 0x38800000)
                {
                    unsigned int shift = 113 - (bits >> 23);
                    bits = (0x800000 | (bits & 0x7FFFFF)) >> shift;
                }
                else
                {
                    bits += 0xC8000000;
                }
                half = ((bits + 0xFFF + ((bits >> 13) & 1)) >> 13) & 0x7FFF;
            }
            return static_cast<unsigned short>(half | sign);
        }

        // Converts auiCount floats to half precision. The strides are in bytes; with a vertex map, element i of the
        // destination takes the source element the map names, otherwise source element i.
        void ConvertFloatToHalfStream(unsigned short* apDestBuffer, unsigned int auiDestStride, float* apSourceBuffer,
            unsigned int auiSourceStride, unsigned int auiCount, unsigned short* apVertexMap)
        {
            unsigned int sourceStep = auiSourceStride / 4;
            unsigned int destStep = auiDestStride / 2;
            for (unsigned int i = 0; i < auiCount; ++i)
            {
                unsigned int source = apVertexMap ? apVertexMap[i] : i;
                *apDestBuffer = ConvertFloatToHalf(apSourceBuffer[source * sourceStep]);
                apDestBuffer += destStep;
            }
        }
    }
}
}   // namespace f4m_141d27a40

// @f4 0x141d27dc0
namespace f4m_141d27dc0 {
// src: PC_PDB_2019 0x141d27dc0

namespace BSGraphics {
namespace Utility {

void ConvertFloatToUByteStream(unsigned char* apDestBuffer, unsigned int auiDestStride,
                               float* apSourceBuffer, unsigned int auiSourceStride,
                               unsigned int auiCount, float afMin, float afMax,
                               unsigned short* apVertexMap)
{
    unsigned int i = 0;
    const float fScale = 255.0f / (afMax - afMin);
    const unsigned int uiSrcStride = auiSourceStride >> 2;
    unsigned char* pDest = apDestBuffer;

    for (; i < auiCount; ++i) {
        const unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
        *pDest = (unsigned char)(__int64)((apSourceBuffer[uiIndex * uiSrcStride] - afMin) * fScale);
        pDest += auiDestStride;
    }
}

}  // namespace Utility
}  // namespace BSGraphics
}   // namespace f4m_141d27dc0

// @f4 0x141d27f50
namespace f4m_141d27f50 {
// src: PC_PDB_2019 0x141d27f50
namespace BSGraphics { namespace Utility {

void ConvertUByteToFloatStream(float* apDestBuffer, unsigned int auiDestStride,
                               unsigned char const* apSourceBuffer, unsigned int auiSourceStride,
                               unsigned int auiCount, float afMin, float afMax,
                               unsigned short* apVertexMap)
{
    float fScale = 255.0f / (afMax - afMin);
    for (unsigned int i = 0; i < auiCount; i++) {
        unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
        *apDestBuffer = (float)apSourceBuffer[uiIndex * auiSourceStride] * (1.0f / fScale) + afMin;
        apDestBuffer += auiDestStride;
    }
}

}}
}   // namespace f4m_141d27f50
