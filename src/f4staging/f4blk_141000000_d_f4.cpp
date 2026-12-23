// src/f4staging/f4blk_141000000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x14100d6d0
namespace f4m_14100d6d0 {
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->kRefCount.IncRef(); }
    static void Release(T* apObject)
    {
        if (apObject && apObject->kRefCount.DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(NULL) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }
    T* operator->() const { return pObject; }

    T* pObject;
};

// Reference count shared by intrusively counted objects.
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return static_cast<uint32_t>(_InterlockedDecrement(&uiRefCount)); }

    volatile long uiRefCount;
};

// One cover edge of a navmesh.
class BSNavmeshCoverEdge
{
public:
    uint16_t usVertex[2];
    uint8_t ucData;
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    const BSNavmeshCoverEdge& QCoverEdge(uint16_t ausIndex) const;

    BSIntrusiveRefCounted kRefCount;
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& arspNavmesh) const;
};

class BSNavmeshEdgeHandle
{
public:

    BSNavmeshInfo* pNavmeshInfo;
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
};

class CombatCoverUtilities
{
public:
    static uint16_t GetCoverIndex(const CombatCoverEdge& arCoverEdge, float afOffset);
    static unsigned char GetCoverHeight(const CombatCoverEdge& arCoverEdge, float afOffset);
};

// Mask of the height bits of a cover edge's data.
extern const uint8_t DAT_1438a55c8;

// src: PC_PDB_2019 0x14100d6d0
unsigned char CombatCoverUtilities::GetCoverHeight(const CombatCoverEdge& arCoverEdge, float afOffset)
{
    unsigned char ucHeight = 0;
    uint16_t usCoverIndex = GetCoverIndex(arCoverEdge, afOffset);
    BSTSmartPointer<BSNavmesh> spnavmesh;
    if (usCoverIndex != 0xFFFF && arCoverEdge.hEdge.pNavmeshInfo && arCoverEdge.hEdge.pNavmeshInfo->GetNavMesh(spnavmesh))
        ucHeight = spnavmesh->QCoverEdge(usCoverIndex).ucData & DAT_1438a55c8;
    return ucHeight;
}
}   // namespace f4m_14100d6d0

// @f4 0x14100d960
namespace f4m_14100d960 {
class BSNavmesh;
class BSNavmeshInfo;

struct BSTSmartPointerIntrusiveRefCount {};

class BSNavmesh {
public:
    virtual void Destroy(int flags) = 0;
    volatile long refCount;
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* object = pObject;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->Destroy(1);
        }
    }
    T* pObject;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& result) const;
};

namespace BSNavmeshCoverUtilities {
void GetConnectedCoverHeight(const BSNavmesh* navmesh, unsigned short startIndex, unsigned short endIndex,
                             unsigned int direction, unsigned char& minHeight, unsigned char& maxHeight);
}

struct BSNavmeshEdgeHandle {
    BSNavmeshInfo* pInfo;
    unsigned char reserved[16];
};

class CombatCoverEdge {
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverUtilities {
public:
    static void GetConnectedCoverHeight(const CombatCoverEdge& arStartCoverEdge, float afStartOffset,
                                        const CombatCoverEdge& arEndCoverEdge, float afEndOffset,
                                        unsigned int auiDirection, unsigned char& arucMinHeight,
                                        unsigned char& arucMaxHeight);
    static void GetCoverHeight(const CombatCoverEdge& edge, float startOffset, float endOffset,
                               unsigned char& minHeight, unsigned char& maxHeight);
    static unsigned short GetCoverIndex(const CombatCoverEdge& edge, float offset);
};

// src: PC_PDB_2019 0x14100d960
void CombatCoverUtilities::GetConnectedCoverHeight(const CombatCoverEdge& arStartCoverEdge, float afStartOffset,
                                                   const CombatCoverEdge& arEndCoverEdge, float afEndOffset,
                                                   unsigned int auiDirection, unsigned char& arucMinHeight,
                                                   unsigned char& arucMaxHeight) {
    arucMinHeight = 0;
    arucMaxHeight = 0;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;

    if (arStartCoverEdge.uiCoverKey == arEndCoverEdge.uiCoverKey) {
        float firstOffset = afStartOffset;
        float secondOffset = afEndOffset;
        if (auiDirection == 1) {
            secondOffset = afEndOffset;
        } else {
            secondOffset = firstOffset;
            firstOffset = afEndOffset;
        }
        GetCoverHeight(arStartCoverEdge, firstOffset, secondOffset, arucMinHeight, arucMaxHeight);
    } else if (arStartCoverEdge.hEdge.pInfo->GetNavMesh(spnavmesh)) {
        unsigned short startIndex = GetCoverIndex(arStartCoverEdge, afStartOffset);
        unsigned short endIndex = GetCoverIndex(arEndCoverEdge, afEndOffset);
        BSNavmeshCoverUtilities::GetConnectedCoverHeight(spnavmesh.pObject, startIndex, endIndex, auiDirection,
                                                         arucMinHeight, arucMaxHeight);
    }
}
}   // namespace f4m_14100d960
