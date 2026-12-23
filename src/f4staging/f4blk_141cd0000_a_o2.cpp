// src/f4staging/f4blk_141cd0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x141cda9f0
namespace f4m_141cda9f0 {
// The dynamic array that is copied through the out-of-line helper.
// src: reasoned name
typedef struct
{
    char unknown[0x20];
} SubArray;

// One entry of the table: a small value block followed by the array.
// src: reasoned name
typedef struct
{
    uint16_t w0;        // 0x00
    uint16_t w2;        // 0x02
    char pad04[4];      // 0x04
    void* p8;           // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20
    void* p28;          // 0x28
    uint32_t i30;       // 0x30
    uint32_t i34;       // 0x34
    uint32_t i38;       // 0x38
    float f3c;          // 0x3c
    uint8_t b40;        // 0x40
    uint8_t b41;        // 0x41
    char pad42[0xE];    // 0x42
    SubArray sub;       // 0x50
} Entry;

void FUN_141cd8fc0(void* entry);
void FUN_141cdcb90(const void* src, void* dst);

// Replaces an entry with a copy of another one and returns the destination.
// src: reasoned name
Entry* CopyEntry(Entry* dst, const Entry* src)
{
    FUN_141cd8fc0(dst);
    dst->w0 = src->w0;
    dst->w2 = src->w2;
    dst->p8 = src->p8;
    dst->p10 = src->p10;
    dst->p18 = src->p18;
    dst->p20 = src->p20;
    dst->p28 = src->p28;
    float value = src->f3c;
    dst->i30 = src->i30;
    dst->i34 = src->i34;
    dst->i38 = src->i38;
    dst->f3c = value;
    dst->b40 = src->b40;
    dst->b41 = src->b41;
    FUN_141cdcb90(&src->sub, &dst->sub);
    return dst;
}
}   // namespace f4m_141cda9f0

// @f4 0x141cdaa90
namespace f4m_141cdaa90 {
class DispatchInterface141cdaa90_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdaa90_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdaa90_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141cdaa90(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141cdaa90_2b*>(value1)->Invoke(arg1, 2);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cdaa90_49*>(value5)->Invoke(arg1 + 0x2, 2);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cdaa90_67*>(value9)->Invoke(arg1 + 0x4, 2);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141cdaa90

// @f4 0x141cdab20
namespace f4m_141cdab20 {
class DispatchInterface141cdab20_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdab20_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdab20_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141cdab20(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141cdab20_2b*>(value1)->Invoke(arg1, 2);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cdab20_49*>(value5)->Invoke(arg1 + 0x2, 2);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cdab20_67*>(value9)->Invoke(arg1 + 0x4, 2);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141cdab20

// @f4 0x141cdabb0
namespace f4m_141cdabb0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
	unsigned short u4;
};

struct Object
{
	unsigned short u0;
	unsigned short u2;
	unsigned short u4;
};



unsigned char FUN_141cdabb0(Object* apThis, Arg1* apArg1)
{
	if (apThis->u0 == (unsigned short)apArg1->u0)
	{
	if (apThis->u2 == (unsigned short)apArg1->u2)
	{
	unsigned short v0 = apArg1->u4;
	if (apThis->u4 == (unsigned short)v0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_141cdabb0

// @f4 0x141cdabe0
namespace f4m_141cdabe0 {
class DispatchInterface141cdabe0_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_a3 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_c1 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_df {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdabe0_fd {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141cdabe0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141cdabe0_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cdabe0_49*>(value5)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cdabe0_67*>(value9)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141cdabe0_85*>(value13)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141cdabe0_a3*>(value17)->Invoke(arg1 + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value17 + 0x8) = (*reinterpret_cast<const uint64_t*>(value17 + 0x8) + callResult5);
    const uint64_t value21 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141cdabe0_c1*>(value21)->Invoke(arg1 + 0x18, 1);
    *reinterpret_cast<uint64_t*>(value21 + 0x8) = (*reinterpret_cast<const uint64_t*>(value21 + 0x8) + callResult6);
    const uint64_t value25 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141cdabe0_df*>(value25)->Invoke(arg1 + 0x19, 1);
    *reinterpret_cast<uint64_t*>(value25 + 0x8) = (*reinterpret_cast<const uint64_t*>(value25 + 0x8) + callResult7);
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface141cdabe0_fd*>(value29)->Invoke(arg1 + 0x1a, 1);
    *reinterpret_cast<uint64_t*>(value29 + 0x8) = (*reinterpret_cast<const uint64_t*>(value29 + 0x8) + callResult8);
    return callResult8;
}
}   // namespace f4m_141cdabe0

// @f4 0x141cdad00
namespace f4m_141cdad00 {
class DispatchInterface141cdad00_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_a3 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_c1 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_df {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cdad00_fd {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141cdad00(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141cdad00_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cdad00_49*>(value5)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cdad00_67*>(value9)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141cdad00_85*>(value13)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141cdad00_a3*>(value17)->Invoke(arg1 + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value17 + 0x8) = (*reinterpret_cast<const uint64_t*>(value17 + 0x8) + callResult5);
    const uint64_t value21 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141cdad00_c1*>(value21)->Invoke(arg1 + 0x18, 1);
    *reinterpret_cast<uint64_t*>(value21 + 0x8) = (*reinterpret_cast<const uint64_t*>(value21 + 0x8) + callResult6);
    const uint64_t value25 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141cdad00_df*>(value25)->Invoke(arg1 + 0x19, 1);
    *reinterpret_cast<uint64_t*>(value25 + 0x8) = (*reinterpret_cast<const uint64_t*>(value25 + 0x8) + callResult7);
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface141cdad00_fd*>(value29)->Invoke(arg1 + 0x1a, 1);
    *reinterpret_cast<uint64_t*>(value29 + 0x8) = (*reinterpret_cast<const uint64_t*>(value29 + 0x8) + callResult8);
    return callResult8;
}
}   // namespace f4m_141cdad00

// @f4 0x141cdae80
namespace f4m_141cdae80 {
class NiPoint2 {
public:
  float x, y;
};
class NiColorA {
public:
  float r, g, b, a;
};
template <class T> class TPtrAllocation {
public:
  T *data;
  TPtrAllocation() : data(0) {}
};
extern TPtrAllocation<NiPoint3> FUN_141baf8c0(unsigned, unsigned, bool);
extern TPtrAllocation<NiPoint2> FUN_141bafa30(unsigned, unsigned, bool);
extern TPtrAllocation<NiColorA> FUN_141baf9a0(unsigned, unsigned, bool);
extern void FUN_141bafaa0(TPtrAllocation<NiPoint3> &);
extern void FUN_141bafbc0(TPtrAllocation<NiPoint2> &);
extern void FUN_141bafb60(TPtrAllocation<NiColorA> &);
extern void FUN_141b0e3d0(MemoryManager *);
struct TriangleIndex {
  unsigned short value;
  static __forceinline void *operator new[](size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
extern void FUN_141cdc6e0(void *, int, unsigned short, unsigned short,
                          unsigned short, unsigned short);
namespace BSProceduralGeometry {
struct __declspec(align(16)) Geometry {
  unsigned short usNumVerts, usNumTris;
  TPtrAllocation<NiPoint3> Verts;
  TPtrAllocation<NiPoint2> TexCoords;
  unsigned short *pTriIndices;
  TPtrAllocation<NiColorA> VertColors;
  TPtrAllocation<NiPoint3> Normals;
  struct {
    NiPoint3 center;
    float radius;
  } Bound;
  bool bFreeResources, bTangentSpace;
};
namespace Lightning {
struct GenerationParams {
  unsigned short usSubdivisions, usNumBranches, usNumBranchesVar;
};
class Instance {
public:
  struct BranchInfo {
    int iParentIndex;
    unsigned short uiVertOffset, usSubdivisions, usNumBranches, usDepth;
    unsigned short triangles() const {
      return (unsigned short)(1 << usSubdivisions) * 4;
    }
    unsigned short vertices() const { return triangles() + 4; }
  };
  struct BranchArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BranchInfo *begin() const {
      return empty() ? 0 : static_cast<BranchInfo *>(data);
    }
    BranchInfo *end() const {
      return empty() ? 0 : static_cast<BranchInfo *>(data) + size;
    }
  };
  Geometry Resources;
  BranchArray Branches;
};
// src: PC_PDB_2019 0x141cdae80
bool CreateInstance(const GenerationParams &arParams, Instance &arInstance) {
  if (!arParams.usSubdivisions || arParams.usSubdivisions > 12)
    return false;
  Instance::BranchArray &branches = arInstance.Branches;
  if (branches.data) {
    branches.Deallocate();
    branches.size = 0;
  }
  FUN_141cdc6e0(&branches, -1, arParams.usNumBranches,
                arParams.usNumBranchesVar, arParams.usSubdivisions, 0);
  unsigned short numVertices = 0, numTriangles = 0;
  for (const Instance::BranchInfo &branch : branches) {
    numVertices += branch.vertices();
    numTriangles += branch.triangles();
  }
  TPtrAllocation<NiPoint3> vertAlloc = FUN_141baf8c0(numVertices, 4, false);
  TPtrAllocation<NiPoint2> textAlloc = FUN_141bafa30(numVertices, 4, false);
  TPtrAllocation<NiColorA> colorAlloc = FUN_141baf9a0(numVertices, 4, false);
  if (!vertAlloc.data || !textAlloc.data || !colorAlloc.data) {
    FUN_141b0e3d0(&MemoryManager::Instance());
    if (!vertAlloc.data)
      vertAlloc = FUN_141baf8c0(numVertices, 4, false);
    if (!textAlloc.data)
      textAlloc = FUN_141bafa30(numVertices, 4, false);
    if (!colorAlloc.data)
      colorAlloc = FUN_141baf9a0(numVertices, 4, false);
  }
  if (!vertAlloc.data || !textAlloc.data || !colorAlloc.data) {
    FUN_141bafaa0(vertAlloc);
    FUN_141bafbc0(textAlloc);
    FUN_141bafb60(colorAlloc);
    return false;
  }
  unsigned short *indices =
      (unsigned short *)new TriangleIndex[3 * numTriangles];
  arInstance.Resources.usNumTris = numTriangles;
  arInstance.Resources.usNumVerts = numVertices;
  arInstance.Resources.Verts = vertAlloc;
  arInstance.Resources.TexCoords = textAlloc;
  arInstance.Resources.pTriIndices = indices;
  arInstance.Resources.VertColors = colorAlloc;
  arInstance.Resources.Normals.data = 0;
  arInstance.Resources.bTangentSpace = false;
  const TPtrAllocation<NiPoint3> verts = arInstance.Resources.Verts;
  NiPoint3 *vertex = verts.data;
  unsigned short first = 0;
  for (Instance::BranchInfo &branch : branches) {
    branch.uiVertOffset = (unsigned short)(vertex - verts.data);
    unsigned short segments = 1 << branch.usSubdivisions;
    unsigned short triangles = branch.triangles(), vertices = branch.vertices();
    for (unsigned short i = 0; i < segments; ++i) {
      unsigned short v = first + 4 * i;
      indices[12 * i + 0] = v;
      indices[12 * i + 1] = v + 1;
      indices[12 * i + 2] = v + 4;
      indices[12 * i + 3] = v + 1;
      indices[12 * i + 4] = v + 5;
      indices[12 * i + 5] = v + 4;
      indices[12 * i + 6] = v + 2;
      indices[12 * i + 7] = v + 3;
      indices[12 * i + 8] = v + 6;
      indices[12 * i + 9] = v + 3;
      indices[12 * i + 10] = v + 7;
      indices[12 * i + 11] = v + 6;
    }
    vertex += vertices;
    indices += 3 * triangles;
    first += vertices;
  }
  return true;
}
} // namespace Lightning
} // namespace BSProceduralGeometry
}   // namespace f4m_141cdae80
