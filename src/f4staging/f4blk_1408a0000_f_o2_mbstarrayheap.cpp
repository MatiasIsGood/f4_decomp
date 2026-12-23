// src/f4staging/f4blk_1408a0000_f_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <new>

// @f4 0x1408af3a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1408af3a0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0, 0x140003110: the engine's global allocation and release over its memory manager.
inline void* operator new(size_t apSize)
{
    return MemoryManager::Instance().Allocate(apSize, 0, false);
}

inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1408af3a0 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, T1, ...) are ours; untouched ranges
// are gaps named by their offset)

class BSNavmesh;
class CombatController;
class CombatPathingRequest;
class CombatPathingSearchArea;
template <class T0, class T1> class AStarNode;
template <class T0> class CombatFlagsT;
template <class T0> class NiPointer;

// src: PDB 1.10.155 (the class template, from its instance CombatFlagsT<int>: the constructor with its parameter,
// the member; the size, 0x4)
template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}

    T0 Flags;
};
// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the
// game's own copies have them
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject) : m_pObject(apObject) { m_pObject = Acquire(apObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }
    bool operator==(T* apObject) const { return m_pObject == apObject; }

protected:
    static T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    static void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

public:
    T* m_pObject;
};
// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (the assignment from a pointer, the destructor); the member at its offset, the size, 0x8
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the class, its members at their offsets, the size, 0x10)
class BSFastNavmeshTriHandle
{
public:
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    uint8_t unknown00a[0x6];
};

// src: PDB 1.10.155 (base, the member at its offset, the size, 0x20)
class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
public:
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        Location.x = arOther.Location.x;
        Location.y = arOther.Location.y;
        Location.z = arOther.Location.z;
    }

    NiPoint3 Location;
};

// src: PDB 1.10.155 (base, the member at its offset, the size, 0x18)
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;
    uint8_t unknown014[0x4];
};

// src: PDB 1.10.155 (base, the constructor and its parameters, the members at their offsets, the size, 0x28)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData), ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

// src: PDB 1.10.155 (the class template, from its instance AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>:
// members at their offsets, QNodeData, the size, 0x68)
template <class T0, class T1>
class AStarNode
{
public:
    T0& QNodeData() { return NodeData; }
    const T0& QNodeData() const { return NodeData; }

    float fCost;
    float fHeuristic;
    T0 NodeData;
    T1 ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

// a .data global with no name in the shared map, read through its placeholder at its use
extern float DAT_142c48d60;

// src: PDB 1.10.155 (class, CheckPreferredLocation and its parameters)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (the class, QRadius, the size, 0x20)
class BSPathingActorAttributes
{
public:
    float QRadius() const { return fRadius; }

    float fRadius;
    float fHeight;
    float fFloatHeight;
    uint8_t unknown00c[0x14];
};

// src: PDB 1.10.155 (base, the constructor, members at their offsets, QSearchArea, the size, 0x168; untouched
// ranges are gaps named by their offset)
class BSPathingRequest
{
public:
    BSPathingRequest();

    uint8_t unknown000[0xc0];
    BSPathingActorAttributes ActorAttributes;
    uint8_t unknown0e0[0x60];
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    CombatPathingRequest();

    const NiPointer<CombatPathingSearchArea>& QSearchArea() const { return spSearchArea; }

    uint8_t unknown140[0x4];
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    uint8_t unknown160[0x8];
};

// src: PDB 1.10.155 (class BSTArray over the kit allocator and base: AddUninitialized; the declared Add and the
// member template ConstructItems)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem);

    friend struct lambda_b88b80e0adc4c0d35a57bdfba70d6777;

private:
    template <class TArg>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, TArg aP0);
};

// src: PDB 1.10.155 (class, the destructor, GetOrAddNode and its parameters, QRequest, the member at its offset,
// the size, 0x1d0; untouched ranges are gaps named by their offset)
class CombatNavmeshSearch
{
public:
    virtual ~CombatNavmeshSearch();

    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* GetOrAddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                              AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCostMult);
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& QRequest() const { return spRequest; }

    uint8_t unknown008[0x168];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint8_t unknown178[0x58];
};

// src: PDB 1.10.155 (the class template, from its instance CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,
// CombatPathingSearchPolicyCovered>: base)
template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch
{
};

class CombatPathingGoalPolicyCovered;
class CombatPathingSearchPolicyCovered;

// The lambda of CombatPathBuilderCovered::BuildPathStep, written out as the closure the compiler generates (its
// captures and its call operator), because the checker binds only names it knows.
struct lambda_b88b80e0adc4c0d35a57bdfba70d6777
{
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*& psearchNode;
    CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>& navmeshSearch;
    BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>& segmentNodeArray;
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& segmentLinkArray;

    unsigned int operator()(const BSFastNavmeshTriLocation& arLocation, const BSFastNavmeshEdgeHandle& arEdge) const;
};

// src: PC_PDB_2019 0x1408af3a0
unsigned int lambda_b88b80e0adc4c0d35a57bdfba70d6777::operator()(const BSFastNavmeshTriLocation& arLocation, const BSFastNavmeshEdgeHandle& arEdge) const
{
    CombatPathingRequest* pRequest = navmeshSearch.QRequest().GetPtr();
    int preferred = 0;
    preferred = pRequest->QSearchArea() && pRequest->QSearchArea()->CheckPreferredLocation(arLocation.Location, pRequest->ActorAttributes.QRadius());
    psearchNode = navmeshSearch.GetOrAddNode(CombatNavmeshSearchNode(arLocation, 0.0f, 0, 0, (char)preferred ? 4 : 0), arEdge, psearchNode, DAT_142c48d60);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* addedNode = psearchNode;
    BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>* nodeArray = &segmentNodeArray;
    unsigned int uiIndex = nodeArray->AddUninitialized();
    if (uiIndex != 0xffffffff)
        nodeArray->ConstructItems<const CombatNavmeshSearchNode&>(uiIndex, 1, addedNode->QNodeData());
    return segmentLinkArray.Add(arEdge);
}
}   // namespace f4m_1408af3a0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
