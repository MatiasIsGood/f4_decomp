// src/f4staging/f4blk_1424a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1424af380
namespace f4m_1424af380 {
// src: PC_PDB_2019 0x1424af380

class BSNavmeshInfo;
class BSNavmesh;
struct BSTSmartPointerIntrusiveRefCount;
struct BSNavmeshTriHandle;
struct BSNavmeshEdgeHandle;

template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}

    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            if (_InterlockedDecrement(&pObject->m_refCount) == 0)
                delete pObject;
        }
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    long m_refCount;                 // 0x08
    char m_reserved[0x1dc];          // 0x0c
    BSNavmeshInfo* pNavmeshInfo;     // 0x1e8

    bool GetMatchingEdge(unsigned short usTriangle, int iEdgeIndex, BSNavmesh*& pOtherMesh,
        unsigned short& usOtherTriangle, int& iOtherEdge);

    static bool GetMatchingEdge(const BSNavmeshEdgeHandle& aThisEdge,
        BSNavmeshEdgeHandle& aRetOtherEdge);
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& spNavmesh) const;
};

struct BSNavmeshTriHandle
{
    BSNavmeshInfo* pNavmeshInfo;     // 0x00
    unsigned short usTriangle;       // 0x08
    char m_reserved[6];              // 0x0a
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle
{
    int iEdgeIndex;                  // 0x10
};

bool BSNavmesh::GetMatchingEdge(const BSNavmeshEdgeHandle& aThisEdge,
    BSNavmeshEdgeHandle& aRetOtherEdge)
{
    bool bResult = false;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spthisMesh;
    if (aThisEdge.pNavmeshInfo->GetNavMesh(spthisMesh))
    {
        BSNavmesh* potherMesh = 0;
        unsigned short usotherTriangle = 0xFFFF;
        int iotherEdge = -1;
        if (spthisMesh->GetMatchingEdge(aThisEdge.usTriangle, aThisEdge.iEdgeIndex,
                potherMesh, usotherTriangle, iotherEdge))
        {
            bResult = true;
            aRetOtherEdge.pNavmeshInfo = potherMesh->pNavmeshInfo;
            aRetOtherEdge.usTriangle = usotherTriangle;
            aRetOtherEdge.iEdgeIndex = iotherEdge;
        }
    }
    return bResult;
}
}   // namespace f4m_1424af380
