// src/f4staging/f4blk_1424a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1424a0500
namespace f4m_1424a0500 {
typedef bool ClosestPointOnSegment(const NiPoint3& point, const NiPoint3& start, const NiPoint3& end,
                                   NiPoint3& closestPoint, float& distance, float& fraction);

extern "C" bool FUN_1424a07f0(const NiPoint3& point, const NiPoint3& start, const NiPoint3& end,
                             NiPoint3& closestPoint, float& distance, float& fraction);

class BSPathingSolution {
public:
    void TrimPath(const NiPoint3& point);
    void TrimPath(float pathParameter);

private:
    template <class ProjectPoint>
    void FindClosestPointOnPathImpl(ProjectPoint& projectPoint, const NiPoint3& point, float startParameter,
                                    float& pathParameter, NiPoint3& closestPoint);
};

// src: PC_PDB_2019 0x1424a0500
void BSPathingSolution::TrimPath(const NiPoint3& point)
{
    float pathParameter;
    {
        float closestParameter = 0.0f;
        NiPoint3 closestPoint;
        FindClosestPointOnPathImpl<ClosestPointOnSegment>(FUN_1424a07f0, point, 0.0f, closestParameter, closestPoint);
        pathParameter = closestParameter;
    }
    return TrimPath(pathParameter);
}
}   // namespace f4m_1424a0500

// @f4 0x1424a09a0
namespace f4m_1424a09a0 {
void FUN_1424fb530(void* item, void* ctx);

struct ProcessedItem
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
};

struct ItemContainer
{
    uint32_t flags;  // high bit selects inline storage at +8
    void* items;     // +8
};

void FUN_1424a09a0(ItemContainer* container, uint32_t index, uint32_t count, void* ctx)
{
    char* base = (container->flags & 0x80000000u)
                     ? reinterpret_cast<char*>(container) + 8
                     : static_cast<char*>(container->items);
    ProcessedItem* item = reinterpret_cast<ProcessedItem*>(base) + index;
    if (count != 0)
    {
        for (size_t i = count; i != 0; --i)
        {
            if (item)
                FUN_1424fb530(item, ctx);
            ++item;
        }
    }
}
}   // namespace f4m_1424a09a0

// @f4 0x1424a0a00
namespace f4m_1424a0a00 {
struct BSTArrayBaseAllocSize : BSTArrayBase
{
    bool FUN_141b10f40(const IAllocatorFunctor& arFunctor, uint32_t auiCurrentCapacity, uint32_t auiNewCapacity,
                       uint32_t auiItemSize);
};

template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() const { return uiUsingInternalBuffer ? (void*)Buffer.cInternal : Buffer.pExternal; }
    uint32_t GetCapacity() const { return uiAllocSize; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        void* pExternal;
        char cInternal[BUFFER_SIZE];
    } Buffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* data() const { return (T*)Allocator::GetData(); }
    T* begin() const { return size == 0 ? 0 : data(); }
    T* end() const { return size == 0 ? 0 : data() + size; }
    T& operator[](uint32_t i) { return data()[i]; }

    uint32_t Add(const T& arItem);
    bool SetAllocSize(const IAllocatorFunctor& arFunctor, uint32_t auiCurrentCapacity, uint32_t auiNewCapacity,
                      uint32_t auiItemSize)
    {
        return static_cast<BSTArrayBaseAllocSize*>(static_cast<BSTArrayBase*>(this))
            ->FUN_141b10f40(arFunctor, auiCurrentCapacity, auiNewCapacity, auiItemSize);
    }
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pObject;
        if (pNew != pObject)
        {
            T* pOld = pObject;
            if (pNew)
                pNew->IncRef();
            pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pObject;
};

class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arRHS);

    char cData[0x30];
};

class BSVirtualPathingNode : public BSPathingLocation
{
public:
    BSTSmartPointer<BSIntrusiveRefCounted> spData;
};

// src: PC_PDB_2019 0x1424a0a00
template <class T, class Allocator>
template <class T2, class Allocator2>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<T2, Allocator2>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t i = 0;
        for (const T *p = begin(), *pEnd = end(); p != pEnd; ++p)
            arDestArray[i++] = *p;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.GetCapacity();
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<Allocator2>(&arDestArray), uiCapacity, size, sizeof(T2)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t i = 0;
            for (const T *p = begin(), *pEnd = end(); p != pEnd; ++p)
            {
                if (i < uiDestSize)
                    arDestArray[i++] = *p;
                else
                    arDestArray.Add(*p);
            }
            bResult = true;
        }
    }
    return bResult;
}

template bool BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >::CopyTo<
    BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >(
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >& arDestArray) const;
}   // namespace f4m_1424a0a00
