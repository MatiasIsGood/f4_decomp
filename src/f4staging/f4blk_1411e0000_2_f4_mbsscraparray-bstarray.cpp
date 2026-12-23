// src/f4staging/f4blk_1411e0000_2_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x1411e2f40
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1411e2f40 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


class BSNavmeshInfo;
class BSPathingCell;
struct BSNavmeshEdgeLocation;

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
        {
            apObject->DeleteThis();
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCountPolicy>& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
        {
            RefCountPolicy::Acquire(pObject);
        }
    }

    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld)
        {
            RefCountPolicy::Release(pOld);
        }
    }

    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U, RefCountPolicy>& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew)
        {
            RefCountPolicy::Acquire(pNew);
        }
        pObject = pNew;
        if (pOld)
        {
            RefCountPolicy::Release(pOld);
        }
        return *this;
    }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}

    ~BSTArray()
    {
        if (this->data)
        {
            T* pItems = static_cast<T*>(this->data);
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                pItems[i].~T();
            }
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    template <class U, class DestAllocator>
    bool CopyTo(BSTArray<U, DestAllocator>& arDest) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct BSNavmeshEdgeLocation
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class BSPathingNode
{
public:
    ~BSPathingNode();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    void DeleteThis()
    {
        delete this;
    }

    uint32_t uiRefCount;
};

class CombatPathingRequest : public BSPathingRequest
{
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_RESULT_NONE = 0
};

struct BSRayCastPathRequest
{
    uint32_t eType;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator> EdgeArray;
};

namespace BSPathManagerUtils
{
    bool QIsTaskletThread();
}

class BSPathManager;
extern uint32_t DAT_1458cd0c8;
extern BSPathManager DAT_1458cd0a8;
void __cdecl FUN_142b51850();

class BSPathManager
{
public:
    BSPathManager();

    static BSPathManager* QInstance()
    {
        if ((DAT_1458cd0c8 & 1) == 0)
        {
            DAT_1458cd0c8 |= 1;
            new (&DAT_1458cd0a8) BSPathManager();
            atexit(FUN_142b51850);
        }
        return &DAT_1458cd0a8;
    }

    RAYCASTPATH_RESULT GetRayCastPathToNavMesh(
        const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest,
        const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray,
        const BSPathingLocation& arEnd,
        BSScrapArray<BSPathingNode>& arNodes,
        bool abFlag);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class CombatRayCastPath
{
public:
    bool BuildPath(const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, const BSPathingLocation& arEnd);

protected:
    void BuildPath(BSRayCastPathRequest& arRequest);

public:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    RAYCASTPATH_RESULT eResult;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;
};

// src: PC_PDB_2019 0x1411e2f40
bool CombatRayCastPath::BuildPath(const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, const BSPathingLocation& arEnd)
{
    StartLocation.uiFlags |= 2;
    EndLocation = arEnd;

    if (BSPathManagerUtils::QIsTaskletThread())
    {
        BSScrapArray<BSPathingNode> nodeArray;
        eResult = BSPathManager::QInstance()->GetRayCastPathToNavMesh(spRequest, arEdgeArray, EndLocation, nodeArray, false);
        nodeArray.CopyTo(PathNodeArray);
    }
    else
    {
        BSRayCastPathRequest rayCastRequest;
        rayCastRequest.EndLocation = arEnd;
        rayCastRequest.eType = 1;
        rayCastRequest.spRequest = spRequest;
        arEdgeArray.CopyTo(rayCastRequest.EdgeArray);
        BuildPath(rayCastRequest);
    }

    return eResult != RAYCASTPATH_RESULT_NONE;
}
}   // namespace f4m_1411e2f40
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
