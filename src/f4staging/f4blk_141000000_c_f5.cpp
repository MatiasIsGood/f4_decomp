// src/f4staging/f4blk_141000000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14100cc40
namespace f4m_14100cc40 {
static inline float AbsFloat(float fVal)
{
    return fVal < 0.0f ? -fVal : fVal;
}

extern float DAT_1437204f8;

struct BSIntrusiveRefCounted
{
    volatile long uiRefCount;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    uint16_t GetCoverIndexForEdge(uint16_t ausTriangle, int aiEdge) const;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObj)
    {
        if (_InterlockedDecrement(&apObj->uiRefCount) == 0)
            delete apObj;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh) const;
};

namespace BSNavmeshCoverUtilities
{
    void GetCoverEdgeVertices(const BSNavmesh* apNavmesh, uint16_t ausIndex0, uint16_t ausIndex1, NiPoint3& arVertex0, NiPoint3& arVertex1);
}

struct BSNavmeshEdgeHandle
{
    BSNavmeshInfo* pNavmeshInfo;
    uint16_t usTriangle;
    uint16_t usUnused0A;
    uint32_t uiUnused0C;
    int iEdge;
    uint32_t uiUnused14;
};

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
};

class CombatCoverUtilities
{
public:
    static bool CheckCoverEdge(const CombatCoverEdge& arCoverEdge);
};

// src: PC_PDB_2019 0x14100cc40
bool CombatCoverUtilities::CheckCoverEdge(const CombatCoverEdge& arCoverEdge)
{
    bool bResult = false;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;
    if (arCoverEdge.hEdge.pNavmeshInfo && arCoverEdge.hEdge.pNavmeshInfo->GetNavMesh(spnavmesh))
    {
        uint16_t usEdgeCover = spnavmesh->GetCoverIndexForEdge(arCoverEdge.hEdge.usTriangle, arCoverEdge.hEdge.iEdge);
        uint16_t usExpected = arCoverEdge.usCoverEdgeIndexArray[0];
        if (usEdgeCover == usExpected)
        {
            NiPoint3 vertexArray[2];
            BSNavmeshCoverUtilities::GetCoverEdgeVertices(
                spnavmesh,
                usExpected,
                arCoverEdge.usCoverEdgeIndexArray[1],
                vertexArray[0],
                vertexArray[1]);
            if (AbsFloat(vertexArray[0].x - arCoverEdge.VertexArray[0].x) < DAT_1437204f8 &&
                AbsFloat(vertexArray[0].y - arCoverEdge.VertexArray[0].y) < DAT_1437204f8 &&
                AbsFloat(vertexArray[0].z - arCoverEdge.VertexArray[0].z) < DAT_1437204f8 &&
                AbsFloat(vertexArray[1].x - arCoverEdge.VertexArray[1].x) < DAT_1437204f8 &&
                AbsFloat(vertexArray[1].y - arCoverEdge.VertexArray[1].y) < DAT_1437204f8 &&
                AbsFloat(vertexArray[1].z - arCoverEdge.VertexArray[1].z) < DAT_1437204f8)
            {
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14100cc40
