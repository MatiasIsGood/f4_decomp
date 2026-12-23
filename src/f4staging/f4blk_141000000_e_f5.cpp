// src/f4staging/f4blk_141000000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x14100eea0
namespace f4m_14100eea0 {
// src: PC_PDB_2019 0x14100eea0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

class BSNavmesh;
class BSNavmeshInfo;
class CombatCoverLocation;
template <class TSmartPointerObject> struct BSTSmartPointerIntrusiveRefCount;
template <class TSmartPointerObject, template <class TSmartPointerTraitsObject> class TSmartPointerTraits> class BSTSmartPointer;

// src: PDB 1.10.155 (the cover edge: the vertex indices and the data word)
class BSNavmeshCoverEdge
{
public:
    unsigned short usVertexArray[2];
    unsigned int uiData;
};


// src: PDB 1.10.155 (the navmesh: the reference count base, QNavmeshID and QCoverEdge; the rest is a gap named by its offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
    unsigned char unknown00c[0x1fc];
    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausCoverEdgeIndex) const;
};

// src: PDB 1.10.155 (the smart pointer: the constructors, the destructor, the assignment and the dereference)
template <>
class BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(BSNavmesh* apPtr);
    BSTSmartPointer(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arOther);
    ~BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>()
    {
        BSNavmesh* pDel = pPtr;
        if (pDel != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&pDel->uiRefCount)) == 0)
        {
            delete pDel;
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    BSNavmesh* operator->() const { return pPtr; }
    BSNavmesh* pPtr;
};

// src: PDB 1.10.155 (the navmesh info: GetNavMesh; the rest is a gap named by its offset)
class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arNavMesh) const;
    unsigned char unknown000[0x60];
};

// src: PDB 1.10.155 (the triangle handle: the navmesh info pointer)
class BSNavmeshTriHandle
{
public:
    BSNavmeshInfo* pNavMeshInfo;
};

// src: PDB 1.10.155 (the edge handle: its triangle handle base; the rest is a gap named by its offset)
class BSNavmeshEdgeHandle : public BSNavmeshTriHandle
{
public:
    unsigned char unknown008[0x10];
};

// src: PDB 1.10.155 (the cover edge: the handle, the vertices, the normal, the edge vector, the length, the cover key and the index array)
class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
    float QLength() const { return fLength; }
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspRetNavmesh) const
    {
        return hEdge.pNavMeshInfo != 0 && hEdge.pNavMeshInfo->GetNavMesh(arspRetNavmesh);
    }
};

// src: PDB 1.10.155 (the cover segment: the cover location, the start and the end)
class CombatCoverSegment
{
public:
    CombatCoverLocation* pCoverLocation;
    float fStart;
    float fEnd;
};

namespace BSNavmeshCoverUtilities
{
    float GetVertexPosition(const BSNavmeshCoverEdge& arCoverEdge, unsigned int auiIndex);
}

// src: PDB 1.10.155 (the utilities: ClipCoverSegment and GetCoverIndex)
class CombatCoverUtilities
{
public:
    static void ClipCoverSegment(const CombatCoverEdge& arCoverEdge, float afOffset, unsigned char aucMinHeight, CombatCoverSegment& arSegment);
    static unsigned short GetCoverIndex(const CombatCoverEdge& arCoverEdge, float afOffset);
};

extern unsigned char DAT_1438a55c8;
extern unsigned int DAT_1438a55d8;
extern unsigned int DAT_1438a55e8;

// src: PC_PDB_2019 0x14100eea0
void CombatCoverUtilities::ClipCoverSegment(const CombatCoverEdge& arCoverEdge, float afOffset, unsigned char aucMinHeight, CombatCoverSegment& arSegment)
{
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;
    if (arCoverEdge.GetNavMesh(spnavmesh))
    {
        unsigned short usStartIndex = 0xffff;
        unsigned short usEndIndex = 0xffff;
        if (afOffset <= 0.0f)
        {
            usEndIndex = arCoverEdge.usCoverEdgeIndexArray[0];
        }
        else if (afOffset >= arCoverEdge.QLength())
        {
            usStartIndex = arCoverEdge.usCoverEdgeIndexArray[1];
        }
        else
        {
            usStartIndex = GetCoverIndex(arCoverEdge, afOffset);
            usEndIndex = usStartIndex;
        }
        for (unsigned short usIndex = usStartIndex; usIndex != 0xffff; --usIndex)
        {
            const BSNavmeshCoverEdge& rCoverEdge = spnavmesh->QCoverEdge(usIndex);
            if ((static_cast<unsigned char>(rCoverEdge.uiData) & DAT_1438a55c8) < aucMinHeight)
            {
                float fVertexPosition = BSNavmeshCoverUtilities::GetVertexPosition(rCoverEdge, 1) * arCoverEdge.QLength(); // Q14: the scaled vertex position, kept for the bytes (the PDB lists no such local); 422 B with it (exact), 476 B without it with 368 bytes differing
                arSegment.fStart = fVertexPosition > arSegment.fStart ? fVertexPosition : arSegment.fStart;
                break;
            }
            if ((rCoverEdge.uiData & DAT_1438a55d8) == 0)
            {
                break;
            }
        }
        for (unsigned short usIndex = usEndIndex; usIndex != 0xffff; ++usIndex)
        {
            const BSNavmeshCoverEdge& rCoverEdge = spnavmesh->QCoverEdge(usIndex);
            if ((static_cast<unsigned char>(rCoverEdge.uiData) & DAT_1438a55c8) < aucMinHeight)
            {
                float fVertexPosition = BSNavmeshCoverUtilities::GetVertexPosition(rCoverEdge, 0) * arCoverEdge.QLength(); // Q14: the scaled vertex position, kept for the bytes (the PDB lists no such local); 422 B with it (exact), 446 B without it with 301 bytes differing
                arSegment.fEnd = fVertexPosition < arSegment.fEnd ? fVertexPosition : arSegment.fEnd;
                break;
            }
            if ((rCoverEdge.uiData & DAT_1438a55e8) == 0)
            {
                break;
            }
        }
    }
}
}   // namespace f4m_14100eea0
