// src/f4staging/f4blk_141000000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14100cd80
namespace f4m_14100cd80 {
struct BSTSmartPointerIntrusiveRefCount;

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    unsigned int uiRefCount;
    uint16_t QCoverEdgeCount() const;
    const class BSNavmeshCoverEdge& QCoverEdge(uint16_t ausIndex) const;
    bool GetEdgeForCoverEdge(uint16_t ausCoverEdge, uint16_t& arusEdge, int& ariTriangle) const;
};

class BSNavmeshCoverEdge {
public:
    uint32_t pad;
    uint32_t uiCoverKey;
};

template <class T, class Policy> class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && !_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)))
            delete p;
    }
    T* pObject;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspNavmesh) const;
};
struct BSNavmeshEdgeHandle { BSNavmeshInfo* pInfo; };
// A navmesh pointer with an edge and a triangle index, as the cover edge constructor takes it.
struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    int iTriangle;
};
class CombatCoverEdge {
public:
    CombatCoverEdge(const BSFastNavmeshEdgeHandle& arEdge, uint16_t ausFirst, uint16_t ausLast, const NiPoint3& arStart, const NiPoint3& arEnd);
    BSNavmeshEdgeHandle hEdge;   // 0x00
    uint16_t usEdge;             // 0x08
    uint32_t uiTriangle;         // 0x10
    uint32_t uiUnk14;            // 0x14
    NiPoint3 kStart;             // 0x18
    NiPoint3 kEnd;               // 0x24
    uint32_t aUnk30[8];          // 0x30
    uint16_t usFirst;            // 0x50
    uint16_t usLast;             // 0x52
};
namespace BSNavmeshCoverUtilities {
void GetCoverEdgeVertices(const BSNavmesh* apNavmesh, uint16_t ausFirst, uint16_t ausLast, NiPoint3& arStart, NiPoint3& arEnd);
}
extern uint32_t DAT_1438a55e8;
extern float DAT_1437204f8;

struct FixCoverEdgeCapture {
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>* spnavmesh;
    CombatCoverEdge* arCoverEdge;
    bool* bresult;
    // The closure's own function (the game compiles it out of line in this file). Its caller depends on the body
    // being visible; it follows the game's function but is not checked byte for byte here.
    int FUN_1410139d0(uint16_t first, uint16_t last)
    {
        NiPoint3 kStart;
        NiPoint3 kEnd;
        BSNavmeshCoverUtilities::GetCoverEdgeVertices(spnavmesh->pObject, first, last, kStart, kEnd);
        if (AbsDiff(kStart.x, arCoverEdge->kStart.x) < DAT_1437204f8 && AbsDiff(kStart.y, arCoverEdge->kStart.y) < DAT_1437204f8
            && AbsDiff(kStart.z, arCoverEdge->kStart.z) < DAT_1437204f8 && AbsDiff(kEnd.x, arCoverEdge->kEnd.x) < DAT_1437204f8
            && AbsDiff(kEnd.y, arCoverEdge->kEnd.y) < DAT_1437204f8 && AbsDiff(kEnd.z, arCoverEdge->kEnd.z) < DAT_1437204f8)
        {
            BSFastNavmeshEdgeHandle hEdge;
            hEdge.pNavmesh = spnavmesh->pObject;
            hEdge.usEdge = 0xffff;
            hEdge.iTriangle = 0xffff;
            if (spnavmesh->pObject->GetEdgeForCoverEdge(first, hEdge.usEdge, hEdge.iTriangle))
            {
                const CombatCoverEdge kEdge(hEdge, first, last, kStart, kEnd);
                arCoverEdge->hEdge = kEdge.hEdge;
                arCoverEdge->usEdge = kEdge.usEdge;
                arCoverEdge->uiTriangle = kEdge.uiTriangle;
                arCoverEdge->kStart.x = kEdge.kStart.x;
                arCoverEdge->kStart.y = kEdge.kStart.y;
                arCoverEdge->kStart.z = kEdge.kStart.z;
                arCoverEdge->kEnd.x = kEdge.kEnd.x;
                arCoverEdge->kEnd.y = kEdge.kEnd.y;
                arCoverEdge->kEnd.z = kEdge.kEnd.z;
                for (int i = 0; i < 8; ++i)
                    arCoverEdge->aUnk30[i] = kEdge.aUnk30[i];
                arCoverEdge->usFirst = kEdge.usFirst;
                arCoverEdge->usLast = kEdge.usLast;
                *bresult = true;
            }
        }
        return *bresult == false;
    }
    static float AbsDiff(float afA, float afB) { return fabsf(afA - afB); }
};

class CombatCoverUtilities {
public:
    static bool FixCoverEdge(CombatCoverEdge& arCoverEdge);
};

// src: PC_PDB_2019 0x14100cd80
bool CombatCoverUtilities::FixCoverEdge(CombatCoverEdge& arCoverEdge)
{
    bool bresult = false;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;
    if (arCoverEdge.hEdge.pInfo && arCoverEdge.hEdge.pInfo->GetNavMesh(spnavmesh)) {
        BSNavmesh* pNavmesh = spnavmesh.pObject;
        FixCoverEdgeCapture fn = { &spnavmesh, &arCoverEdge, &bresult };
        uint16_t usStart = 0;
        uint16_t i = 0;
        int rc = 1;
        for (; i < pNavmesh->QCoverEdgeCount() && rc == 1; ++i) {
            if (!(DAT_1438a55e8 & pNavmesh->QCoverEdge(i).uiCoverKey)) {
                rc = fn.FUN_1410139d0(usStart, i);
                usStart = i + 1;
            }
        }
    }
    return bresult;
}
}   // namespace f4m_14100cd80
