// src/f4staging/f4blk_141cb0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <type_traits>
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x141cbc0b0
namespace f4m_141cbc0b0 {


class BSPortalGraph; // src: RTTI

// src: RTTI. Only the NiRefObject base is needed for reference counting here.
class BSMultiBoundRoom : public NiRefObject
{
};

// src: Reasoned names for the visible room pointer and array.
typedef NiPointer<BSMultiBoundRoom> VisibleRoomPtr;
typedef BSTArray<VisibleRoomPtr, BSTArrayHeapAllocator> VisibleRoomArray;

// src: Reasoned names for the bounds of the visible room array.
static const VisibleRoomPtr* begin(const VisibleRoomArray& rooms)
{
    return rooms.size == 0 ? nullptr : static_cast<const VisibleRoomPtr*>(rooms.data);
}

static const VisibleRoomPtr* end(const VisibleRoomArray& rooms)
{
    return rooms.size == 0 ? nullptr : static_cast<const VisibleRoomPtr*>(rooms.data) + rooms.size;
}

// src: Reasoned name for the first matching room lookup.
static unsigned int FindVisibleRoomIndex(const VisibleRoomArray& rooms, const BSMultiBoundRoom* room)
{
    const unsigned int roomCount = rooms.size;
    unsigned int foundIndex = UINT32_MAX;
    for (unsigned int index = 0; index < roomCount && foundIndex == UINT32_MAX; ++index)
    {
        const VisibleRoomPtr* entries = static_cast<const VisibleRoomPtr*>(rooms.data);
        if (entries[index] == room)
            foundIndex = index;
    }
    return foundIndex;
}

// src: PC_PDB_2019 0x141cbc0b0
class BSPortalGraphEntry : public NiRefObject
{
public:
    bool GetHasSharedVisibleRoom(BSPortalGraphEntry* apEntry) const;

private:
    enum PGE_ROOTVIS : int;

    BSPortalGraph* pPortalGraph;
    VisibleRoomArray lMultiBoundRoomAccumList;
    NiPointer<BSMultiBoundRoom> spMultiBoundRoomRoot;
    // Only the sizes and alignment of these two members are needed here.
    std::aligned_storage<48, 8>::type kVisibilityMap;
    std::aligned_storage<208, 8>::type kCompoundFrustum;
    bool bVisibleUnboundSpace;
    bool bEnableAccumulation;
    PGE_ROOTVIS kRootVisibilityType;
    unsigned int uiWorldID;
};

// src: PC_PDB_2019 0x141cbc0b0
bool BSPortalGraphEntry::GetHasSharedVisibleRoom(BSPortalGraphEntry* apEntry) const
{
    bool result = false;
    if (bVisibleUnboundSpace && apEntry->bVisibleUnboundSpace)
    {
        result = true;
    }
    else if (lMultiBoundRoomAccumList.size > 0 && apEntry->lMultiBoundRoomAccumList.size > 0)
    {
        for (VisibleRoomPtr room : lMultiBoundRoomAccumList)
        {
            bool hasSharedRoom = FindVisibleRoomIndex(apEntry->lMultiBoundRoomAccumList, room) != UINT32_MAX;
            result = hasSharedRoom;
            if (hasSharedRoom)
                break;
        }
    }
    return result;
}
}   // namespace f4m_141cbc0b0

// @f4 0x141cbc450
namespace f4m_141cbc450 {
extern long DAT_145c08e70;

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class NiObject : public NiRefObject
{
};

class NiAVObject : public NiObject
{
};

class NiNode : public NiAVObject
{
};

class BSMultiBoundRoom;
class BSOcclusionShape;
class BSPortal;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
class NiTPointerList
{
public:
    NiTPointerList()
    {
        m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }

    void* m_pkHead;
    void* m_pkTail;
    unsigned int m_uiCount;
};

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    void SetAllocSize(uint32_t uiCapacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        FUN_141b10f40(&base, functor, allocator.capacity, uiCapacity, sizeof(T));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSPortalGraph : public NiRefObject
{
public:
    BSPortalGraph();

    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<BSPortal*> lPortalList;
    BSTArray<NiPointer<BSMultiBoundRoom> > lMultiBoundRoomList;
    BSTArray<NiPointer<NiAVObject> > m_kAlwaysRenderChildren;
    NiPointer<NiNode> spPortalNodeRoot;
    BSTArray<NiPointer<NiAVObject> > kAttachAlwaysRenderQueue;
    BSTArray<NiPointer<NiAVObject> > kDetachAlwaysRenderQueue;
    BSTArray<NiPointer<NiNode> > kUnboundNodes;
    unsigned int uiWorldID;
};

// src: PC_PDB_2019 0x141cbc450
BSPortalGraph::BSPortalGraph()
{
    spPortalNodeRoot = 0;
    uiWorldID = 0;
    kAttachAlwaysRenderQueue.SetAllocSize(100);
    kDetachAlwaysRenderQueue.SetAllocSize(500);
}
}   // namespace f4m_141cbc450

// @f4 0x141cbcf00
namespace f4m_141cbcf00 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray<T>::iterator: a pointer to the element)
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Destroys every element and keeps the block.
    void Clear()
    {
        if (data)
        {
            const uint32_t uiSize = size;
            T* pItem = static_cast<T*>(data);
            for (uint32_t i = 0; i < uiSize; ++i, ++pItem)
                pItem->~T();
            size = 0;
        }
    }
};

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long auiMilliseconds);

// Locking a non-reentrant spin lock: spin with Sleep(0) for a while, then back off with Sleep(1).
template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock>
{
    static void Lock(BSNonReentrantSpinLock& arLock)
    {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&arLock.uiLock), 1, 0) != 0)
        {
            if (uiSpins < 10000)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    static void Unlock(BSNonReentrantSpinLock& arLock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};

class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 (BSPortalGraph: the always-render children queued for attaching at 0x78 and for detaching at 0x90)
class BSPortalGraph
{
public:
    void ProcessQueue();

private:
    void AttachSafeQAlwaysRenderChild(NiAVObject* apChild);
    void DetachSafeQAlwaysRenderChild(NiAVObject* apChild);

    char cData00[0x78];
    BSTArray<NiPointer<NiAVObject> > kQueuedAttaches;   // 0x78
    BSTArray<NiPointer<NiAVObject> > kQueuedDetaches;   // 0x90
};

extern BSNonReentrantSpinLock DAT_146098c00;   // the portal graph queue lock

// Attaches and detaches the queued always-render children, then empties both queues.
// src: PC_PDB_2019 0x141cbcf00
void BSPortalGraph::ProcessQueue()
{
    BSAutoLock<BSNonReentrantSpinLock> kLock(DAT_146098c00);
    {
        BSTArray<NiPointer<NiAVObject> >::iterator it = kQueuedAttaches.begin();
        BSTArray<NiPointer<NiAVObject> >::iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (BSTArray<NiPointer<NiAVObject> >::iterator itEnd = kQueuedAttaches.end(); rit != itEnd; ++rit)
        {
            if ((*rit).m_pObject)
                AttachSafeQAlwaysRenderChild((*rit).m_pObject);
        }
    }
    kQueuedAttaches.Clear();
    {
        BSTArray<NiPointer<NiAVObject> >::iterator it = kQueuedDetaches.begin();
        BSTArray<NiPointer<NiAVObject> >::iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (BSTArray<NiPointer<NiAVObject> >::iterator itEnd = kQueuedDetaches.end(); rit != itEnd; ++rit)
        {
            if ((*rit).m_pObject)
                DetachSafeQAlwaysRenderChild((*rit).m_pObject);
        }
    }
    kQueuedDetaches.Clear();
}
}   // namespace f4m_141cbcf00
