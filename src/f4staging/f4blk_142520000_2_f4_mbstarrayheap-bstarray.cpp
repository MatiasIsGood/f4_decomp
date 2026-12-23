// src/f4staging/f4blk_142520000_2_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x142522350
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142522350 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142522350 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingDoor;
class BSPathingSpace;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSPathingNumericIDVisitor;
class BSTArrayHeapAllocator;
class IDebugText;
class ScrapHeap;
class bhkWorld;
template <class T, class TAllocator> class BSTArray;
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (struct)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer();
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, primary vtable slots 0 to 11; the size, 0x10)
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite&) const = 0;
    virtual void Read(BSPathingStreamRead&) = 0;
    virtual void FixupNumericID(BSPathingNumericIDVisitor&) = 0;
    virtual bool IsEqual(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bhkWorld* GetBhkWorld() const = 0;
    virtual bool QValid() const = 0;
    virtual bool QAttached() const = 0;
    virtual bool QLoaded() const = 0;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>&) const = 0;

    uint8_t unknown00c[4];
};

// src: PDB 1.10.155 (members, GetCell)
class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;
    uint8_t unknown00c[4];
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint8_t unknown02c[4];
};

class MovementMessage;

// src: PDB 1.10.155 (members, IsVirtualTeleportDoorNode; the size, 0x38)
class BSVirtualPathingNode
{
public:
    bool IsVirtualTeleportDoorNode() const;

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
};

// src: PDB 1.10.155 (struct, members, the constructor, QAllocSize, QBuffer and Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize();

    unsigned int QAllocSize() const;

    void* QBuffer();
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template, the buffer union, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const;
    void* QBuffer();
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate();

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class BSTArray over the allocator and the kit base: the const subscript)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class template, base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (enumeration FLAGS, the enumerators)
struct BSPathingSearchParameters
{
    enum FLAGS
    {
        ALLOW_INCOMPLETE_PATH = 1,
        GO_DIRECT_IF_PATHING_FAILS = 2,
        IGNORE_SMOOTHING_IF_FAILS = 4,
        USE_PREFERRED_PATH = 8,
        REQUIRES_HAVOK = 0x10,
        AVOID_PREFERRED_PATH = 0x20,
        MUST_QUEUE = 0x40,
        CAN_SHORTCUT = 0x80,
        ALLOW_UNATTACHED_CELL = 0x100,
        PROCESS_SYNCHRONOUSLY = 0x200,
        RESOLVE_GOAL_TO_CLOSEST = 0x400
    };

    bool QFlag(FLAGS aeFlag) const { return (uiFlags & aeFlag) != 0; }

    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

// src: PDB 1.10.155 (class, base, members, QAllowUnattachedCell; the size, 0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest*) const;
    virtual void Write(BSPathingStreamWrite&) const;
    virtual void Read(BSPathingStreamRead&);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText*) const;
    virtual bool UpdateRequest();

    bool QAllowUnattachedCell() const { return SearchParameters.QFlag(BSPathingSearchParameters::ALLOW_UNATTACHED_CELL); }

    uint8_t unknown00c[4];
    uint8_t unknown010[0x38];
    uint8_t unknown048[0x50];
    uint8_t unknown098[0x18];
    BSPathingSearchParameters SearchParameters;
    uint8_t unknown0bc[0x84];
};

// src: PDB 1.10.155 (class, base, members; the size, 0xb0)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    uint8_t unknown004[4];
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    uint8_t unknown088[0x28];
};

// src: PDB 1.10.155 (interface, primary vtable slots 1 and 2)
class IPathBuilder
{
public:
    virtual ~IPathBuilder();
    virtual bool BuildPath() = 0;
    virtual bool CheckSearchFinished() const = 0;
};

// src: PDB 1.10.155 (class, base, members; the size, 0x58)
class BSPathBuilder : public IPathBuilder
{
public:
    bool BuildPath();
    bool CheckSearchFinished() const;

private:
    bool FindLoadedNodeIndices(unsigned int aiFirstHighLevelNode, int& arFirstLoadedNodeIndex, int& arLastLoadedNodeIndex);

    BSPathingLocation StartLocation;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    ScrapHeap* pScrapHeap;
    bool bPathUpdate;
    uint8_t unknown051[7];
};

// src: PC_PDB_2019 0x142522350
bool BSPathBuilder::FindLoadedNodeIndices(unsigned int aiFirstHighLevelNode, int& arFirstLoadedNodeIndex, int& arLastLoadedNodeIndex)
{
    // Q14: the counted copy of the first node's cell, kept for the bytes (the PDB lists no such local)
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell = spSolution->VirtualPathingNodes[aiFirstHighLevelNode].Location.GetCell();
    bool bLoadedNodesFound = false;
    if (spCell.GetPtr() && (spCell->QAttached() || (spCell->QLoaded() && spRequest->QAllowUnattachedCell())))
    {
        arFirstLoadedNodeIndex = aiFirstHighLevelNode;
        arLastLoadedNodeIndex = aiFirstHighLevelNode + 1;
        bLoadedNodesFound = true;

        bool bDone = false;
        for (; arLastLoadedNodeIndex < (int)spSolution->VirtualPathingNodes.size && !bDone; ++arLastLoadedNodeIndex)
        {
            // Q14: the counted copy of this node's cell, kept for the bytes (the PDB lists no such local)
            BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spNodeCell = spSolution->VirtualPathingNodes[arLastLoadedNodeIndex].Location.GetCell();
            if (spNodeCell.GetPtr() && (spNodeCell->QAttached() || (spCell->QLoaded() && spRequest->QAllowUnattachedCell())))
            {
                if (spSolution->VirtualPathingNodes[arLastLoadedNodeIndex].IsVirtualTeleportDoorNode()) bDone = true;
            }
            else
            {
                --arLastLoadedNodeIndex;
                bDone = true;
            }
        }
        --arLastLoadedNodeIndex;
    }
    return bLoadedNodesFound;
}
}   // namespace f4m_142522350
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
