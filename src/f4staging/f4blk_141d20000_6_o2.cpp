// src/f4staging/f4blk_141d20000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141d26960
namespace f4m_141d26960 {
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
class NiExtraData { public: char pad; };
class NiObjectNET { public: bool AddExtraData(NiExtraData* d); };
class BSPositionData : public NiExtraData {
public:
  struct VertexDescInfo { unsigned int a, b, c, d; };  // src: reasoned
  static BSPositionData* CreateFromVertexIndexData(void* buf, unsigned short* idx, unsigned int numVerts, unsigned int numIdx, const VertexDescInfo& info, bool skinned);
};
class BSTriShape : public NiObjectNET {
public:
  char pad[0x120];  // NiObjectNET stand-in is empty: base adds 0 bytes
  NiBound kBound;
  char pad2[0x140 - 0x121];
  void* spSkinInstance;  // src: reasoned
  char pad3[8];
  unsigned long long vertexDesc;  // src: reasoned
  char pad4[0x170 - 0x158];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSTriShape(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numTris);
  BSTriShape();
};
namespace BSGraphics {
namespace Utility {
BSTriShape* CreateTriShape(unsigned int auiNumTriangles, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData, bool aGeneratePositionData)
{
  if (auiNumVertices && auiNumTriangles) {
    ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
    unsigned int uibufsize = 0;
    PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
      apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
    char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
    unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
      apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
    TriShape* shape = DAT_1461e0900.CreateTriShape(uibufsize, buf, desc, apIndices, auiNumTriangles * 3);
    BSTriShape* result = new BSTriShape(shape, desc, auiNumVertices, auiNumTriangles);
    if (result && aGeneratePositionData) {
      unsigned long long vd = result->vertexDesc;
      BSPositionData::VertexDescInfo vertexDescInfo;
      vertexDescInfo.a = (unsigned int)((vd << 2) & 0x3c);
      vertexDescInfo.b = (unsigned int)((vd >> 2) & 0x3c);
      vertexDescInfo.c = (unsigned int)((vd >> 14) & 0x3c);
      bool skinned = result->spSkinInstance != 0;
      if (skinned) vertexDescInfo.d = (unsigned int)((vd >> 26) & 0x3c);
      BSPositionData* pd = BSPositionData::CreateFromVertexIndexData(buf, apIndices, auiNumVertices, auiNumTriangles * 3, vertexDescInfo, skinned);
      if (pd) result->AddExtraData(pd);
    }
    heap->Deallocate(buf);
    result->kBound.ComputeFromData(auiNumVertices, apPositions);
    return result;
  }
  return new BSTriShape();
}
}
}
}   // namespace f4m_141d26960

// @f4 0x141d26d40
namespace f4m_141d26d40 {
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
class DynamicTriShape;
class Renderer {
public:
  char pad;
  DynamicTriShape* CreateDynamicTriShape(void* data, unsigned int size, unsigned long long desc, unsigned int numVerts, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer DAT_1461e0900;
class BSDynamicTriShape;
void* FUN_141bc3430(BSDynamicTriShape* s);
void FUN_141bb15e0(BSDynamicTriShape* s, BSGraphics::DynamicTriShape* r);
class BSDynamicTriShape {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x1b0 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSDynamicTriShape(unsigned long long desc, unsigned int numVerts, unsigned int numTris, unsigned int dynSize);
  void UnlockDynamicData();
};
namespace BSGraphics {
namespace Utility {
BSDynamicTriShape* CreateDynamicTriShape(unsigned int auiDynamicFlags, unsigned int auiNumTriangles, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, auiDynamicFlags, 0, 0);
  unsigned int stride = (unsigned int)((desc >> 2) & 0x3c);
  char* buf = (char*)heap->Allocate(uibufsize, 8);
  BSDynamicTriShape* result = new BSDynamicTriShape(desc, auiNumVertices, auiNumTriangles, stride * auiNumVertices);
  unsigned short* dyn = (unsigned short*)FUN_141bc3430(result) + 3;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, auiDynamicFlags, dyn, stride);
  DynamicTriShape* shape = DAT_1461e0900.CreateDynamicTriShape(buf, uibufsize, desc, auiNumVertices, apIndices, auiNumTriangles * 3);
  FUN_141bb15e0(result, shape);
  if (apPositions) result->kBound.ComputeFromData(auiNumVertices, apPositions);
  heap->Deallocate(buf);
  result->UnlockDynamicData();
  return result;
}
}
}
}   // namespace f4m_141d26d40
