// src/f4staging/f4blk_141000000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x141008880
namespace f4m_141008880 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x40];
    float fLength;
    uint8_t pad4c[0x4];
    unsigned short usCoverEdgeIndexArray0;
    unsigned short usCoverEdgeIndexArray1;
};

struct Object2
{
    uint8_t pad0[0x4];
    unsigned char flags;
};

struct Object3
{
    virtual void* vf0(int);
    int m8;
};

struct Object4
{
    void* m0;
};

extern unsigned char DAT_1438a55c8;

unsigned short FUN_1424aec40(void*);
Object2* FUN_1424aec50(void*, unsigned short);
float FUN_1424fad30(Object2*, unsigned int);
unsigned char FUN_14250edb0(void*, void*);

unsigned char FUN_141008880(Object* apArg1, float afOffset)
{
    Object4 spnavmesh;
    spnavmesh.m0 = 0;
    unsigned char result = 0;
    void* navmeshInfo = apArg1->m0;
    if (navmeshInfo != 0)
    {
        if (FUN_14250edb0(navmeshInfo, &spnavmesh) != 0)
        {
            if (afOffset >= 0.0f && afOffset <= apArg1->fLength)
            {
                unsigned short endIndex = apArg1->usCoverEdgeIndexArray1;
                unsigned short count = FUN_1424aec40(spnavmesh.m0);
                if (endIndex < count)
                {
                    unsigned short index = apArg1->usCoverEdgeIndexArray0;
                    if (index == endIndex)
                    {
                        Object2* edge = FUN_1424aec50(spnavmesh.m0, index);
                        result = edge->flags & DAT_1438a55c8;
                    }
                    else
                    {
                        float ratio = afOffset / apArg1->fLength;
                        if (index <= endIndex && result == 0)
                        {
                            do
                            {
                                if (result != 0)
                                {
                                    break;
                                }
                                Object2* edge = FUN_1424aec50(spnavmesh.m0, index);
                                float v1 = FUN_1424fad30(edge, 1);
                                if (v1 >= ratio)
                                {
                                    float v0 = FUN_1424fad30(edge, 0);
                                    if (v0 <= ratio)
                                    {
                                        result = edge->flags & DAT_1438a55c8;
                                    }
                                }
                                index++;
                            } while (index <= apArg1->usCoverEdgeIndexArray1);
                        }
                    }
                }
            }
        }
    }
    Object3* smartPtr = (Object3*)spnavmesh.m0;
    if (smartPtr != 0)
    {
        if ((_InterlockedDecrement((long*)&smartPtr->m8)) == 0)
        {
            smartPtr->vf0(1);
        }
    }
    return result;
}
}   // namespace f4m_141008880

// @f4 0x1410089b0
namespace f4m_1410089b0 {
class BSNavmeshCoverEdge {
public:
  unsigned short usVertexIndexArray[2];
  unsigned char ucFlags;
};
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  void DeleteThis() throw() { delete this; }
  unsigned short QCoverEdgeCount() const throw();
  const BSNavmeshCoverEdge &QCoverEdge(unsigned short ausCoverEdgeIndex) const throw();
  volatile long iRefCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() throw() {
    T *pTemp = pObject;
    if (pTemp && _InterlockedDecrement(&pTemp->iRefCount) == 0)
      pTemp->DeleteThis();
  }
  T *operator->() const { return pObject; }
  T *pObject;
};
class BSNavmeshInfo {
public:
  bool GetNavMesh(BSTSmartPointer<BSNavmesh> &aReturnNavMeshPtr) const throw();
};
struct BSNavmeshEdgeHandle {
  BSNavmeshInfo *pNavmeshInfo;
  char Data[0x10];
};
namespace BSNavmeshCoverUtilities {
float GetVertexPosition(const BSNavmeshCoverEdge &arCoverEdge, unsigned int auiDirection) throw();
}
extern unsigned char DAT_1465947bc;
extern unsigned char DAT_1438a55c8;
template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

class CombatCoverEdge {
public:
  bool GetCoverHeight(float afStartOffset, float afEndOffset, unsigned char &arucMinCoverHeight, unsigned char &arucMaxCoverHeight) const;

  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2];
  NiPoint3 Normal;
  NiPoint3 EdgeVector;
  float fLength;
  unsigned int uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};

// src: PC_PDB_2019 0x1410089b0
bool CombatCoverEdge::GetCoverHeight(float afStartOffset, float afEndOffset, unsigned char &arucMinCoverHeight, unsigned char &arucMaxCoverHeight) const {
  BSTSmartPointer<BSNavmesh> spnavmesh;
  bool bResult = false;
  if (hEdge.pNavmeshInfo && hEdge.pNavmeshInfo->GetNavMesh(spnavmesh) &&
      usCoverEdgeIndexArray[1] < spnavmesh->QCoverEdgeCount()) {
    arucMinCoverHeight = afStartOffset < 0.0f || afEndOffset > fLength ? 0 : DAT_1465947bc;
    bResult = true;
    arucMaxCoverHeight = 0;
    unsigned short usIndex = usCoverEdgeIndexArray[0];
    if (usIndex == usCoverEdgeIndexArray[1]) {
      const BSNavmeshCoverEdge &rEdge = spnavmesh->QCoverEdge(usIndex);
      arucMinCoverHeight = Min<unsigned char>(arucMinCoverHeight, rEdge.ucFlags & DAT_1438a55c8);
      arucMaxCoverHeight = rEdge.ucFlags & DAT_1438a55c8;
    } else {
      float fInvLength = 1.0f / fLength;
      float fStart = fInvLength * afStartOffset;
      float fEnd = fInvLength * afEndOffset;
      for (; usIndex <= usCoverEdgeIndexArray[1]; ++usIndex) {
        const BSNavmeshCoverEdge &rEdge = spnavmesh->QCoverEdge(usIndex);
        if (BSNavmeshCoverUtilities::GetVertexPosition(rEdge, 1) < fStart ||
            BSNavmeshCoverUtilities::GetVertexPosition(rEdge, 0) > fEnd)
          continue;
        arucMinCoverHeight = Min<unsigned char>(arucMinCoverHeight, rEdge.ucFlags & DAT_1438a55c8);
        arucMaxCoverHeight = Max<unsigned char>(arucMaxCoverHeight, rEdge.ucFlags & DAT_1438a55c8);
      }
    }
  }
  return bResult;
}
}   // namespace f4m_1410089b0
