// src/f4staging/f4blk_140180000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"
#include <xmmintrin.h>

// @f4 0x140184040
namespace f4m_140184040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140184040(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140184040

// @f4 0x140184090
namespace f4m_140184090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140184090(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140184090

// @f4 0x140184110
namespace f4m_140184110 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140184110(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140184110

// @f4 0x140184130
namespace f4m_140184130 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140184130(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140184130

// @f4 0x140184160
namespace f4m_140184160 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_140184160(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140184160

// @f4 0x1401841d0
namespace f4m_1401841d0 {
class NiRefObject {
public:
    virtual void v00();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
struct NiPointer {
    __forceinline NiPointer& operator=(T* rhs) {
        T* old = object;
        if (old != rhs) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            object = rhs;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    T* object;
};

struct Source;
struct RawHolder {
    NiRefObject* object;
    uint64_t extra;
};
bool FUN_140ce84e0(Source* source, RawHolder* result);

// Fetches the object into result.
bool FUN_1401841d0(Source* source, NiPointer<NiRefObject>& result) {
    RawHolder holder;
    holder.object = 0;
    bool found = FUN_140ce84e0(source, &holder);
    result = holder.object;
    return found;
}
}   // namespace f4m_1401841d0

// @f4 0x140184240
namespace f4m_140184240 {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor_140184240 {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void FUN_140184dc0(RecordArray* array, DestroyFunctor_140184240* functor);

void FUN_140184240(RecordArray* array, bool freeMemory)
{
    DestroyFunctor_140184240 functor;
    FUN_140184dc0(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140184240

// @f4 0x140184ea0
namespace f4m_140184ea0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The placement a temporary decal effect was created with; only the members the overlap test reads (names assumed).
struct DecalPlacement
{
    unsigned char aucUnknown00[0xa0];   // +0x00
    __m128 kPosition;                   // +0xa0
    float fWidth;                       // +0xb0
    float fHeight;                      // +0xb4
    unsigned char aucUnknownB8[0x0c];   // +0xb8
    unsigned short usSubTextures;       // +0xc4
};

// src: PC_PDB_2019 (BSTempEffect: the manager's temporary effects; the decal placement pointer at 0x38 is assumed)
class BSTempEffect : public NiRefObject
{
public:
    unsigned char aucUnknown10[0x28];   // +0x10
    DecalPlacement* pPlacement;         // +0x38
};

// The decal being placed, compared against the existing ones (names assumed).
struct DecalQuery
{
    unsigned char aucUnknown00[0x30];   // +0x00
    __m128 kPosition;                   // +0x30
    unsigned char aucUnknown40[0x4c];   // +0x40
    float fWidth;                       // +0x8c
    float fHeight;                      // +0x90
    unsigned char aucUnknown94[0x24];   // +0x94
    float fSpacing;                     // +0xb8
    unsigned char aucUnknownBC[0x24];   // +0xbc
    bool bHasSubTextures;               // +0xe0
};

struct DecalOverlapLambda;
static BSContainer::ForEachResult FUN_1401839e0(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect);

// Closure of the overlap test lambda: the query and the "may place" result.
struct DecalOverlapLambda
{
    BSContainer::ForEachResult operator()(BSTempEffect* apEffect) const { return FUN_1401839e0(this, apEffect); }

    const DecalQuery* pQuery;   // +0x00
    bool* pbCanPlace;           // +0x08
};

// src: RTTI (BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>; only the iteration this file needs)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }

    // Calls the functor on each item until it returns something other than Continue.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }

    T* pData;                 // +0x00
    unsigned int uiCapacity;  // +0x08
    unsigned int uiPad0C;     // +0x0c
    unsigned int uiSize;      // +0x10
};

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<lambda> for the decal overlap lambda: the
// array is the first parameter, then the lambda.
// src: PC_PDB_2019 0x140184ea0
BSContainer::ForEachResult FUN_140184ea0(const BSTArray<NiPointer<BSTempEffect> >& arArray, const DecalOverlapLambda& arFunctor)
{
    return arArray.ForEach(arFunctor);
}

// The lambda body: stops at the first existing decal that overlaps the query.
static BSContainer::ForEachResult FUN_1401839e0(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect)
{
    const DecalPlacement* pPlacement = apEffect->pPlacement;
    if (pPlacement)
    {
        const DecalQuery* pQuery = apLambda->pQuery;
        if ((pPlacement->usSubTextures > 0) == pQuery->bHasSubTextures)
        {
            const float fExtent = pPlacement->fWidth > pPlacement->fHeight ? pPlacement->fWidth : pPlacement->fHeight;
            __m128 kDelta = _mm_sub_ps(pQuery->kPosition, pPlacement->kPosition);
            kDelta = _mm_mul_ps(kDelta, kDelta);
            float afDelta[4];
            _mm_storeu_ps(afDelta, kDelta);
            const float fQueryExtent = pQuery->fWidth > pQuery->fHeight ? pQuery->fWidth : pQuery->fHeight;
            const float fReach = fQueryExtent + fExtent;
            const float fLimit = fReach * fReach / pQuery->fSpacing;
            if (!(afDelta[1] + afDelta[0] + afDelta[2] > fLimit))
            {
                *apLambda->pbCanPlace = false;
                return BSContainer::kStop;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140184ea0

// @f4 0x140184f00
namespace f4m_140184f00 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The placement a temporary decal effect was created with; only the members the overlap test reads (names assumed).
struct DecalPlacement
{
    unsigned char aucUnknown00[0xa0];   // +0x00
    __m128 kPosition;                   // +0xa0
    float fWidth;                       // +0xb0
    float fHeight;                      // +0xb4
    unsigned char aucUnknownB8[0x0c];   // +0xb8
    unsigned short usSubTextures;       // +0xc4
};

// src: PC_PDB_2019 (BSTempEffect: the manager's temporary effects; the decal placement pointer at 0x38 is assumed)
class BSTempEffect : public NiRefObject
{
public:
    unsigned char aucUnknown10[0x28];   // +0x10
    DecalPlacement* pPlacement;         // +0x38
};

// The decal being placed, compared against the existing ones (names assumed).
struct DecalQuery
{
    unsigned char aucUnknown00[0x30];   // +0x00
    __m128 kPosition;                   // +0x30
    unsigned char aucUnknown40[0x4c];   // +0x40
    float fWidth;                       // +0x8c
    float fHeight;                      // +0x90
    unsigned char aucUnknown94[0x24];   // +0x94
    float fSpacing;                     // +0xb8
    unsigned char aucUnknownBC[0x24];   // +0xbc
    bool bHasSubTextures;               // +0xe0
};

struct DecalOverlapLambda;
static BSContainer::ForEachResult FUN_1401839e0(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect);

// Closure of the overlap test lambda: the query and the "may place" result.
struct DecalOverlapLambda
{
    BSContainer::ForEachResult operator()(BSTempEffect* apEffect) const { return FUN_1401839e0(this, apEffect); }

    const DecalQuery* pQuery;   // +0x00
    bool* pbCanPlace;           // +0x08
};

// src: RTTI (BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>; only the iteration this file needs)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }

    // Calls the functor on each item until it returns something other than Continue.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }

    T* pData;                 // +0x00
    unsigned int uiCapacity;  // +0x08
    unsigned int uiPad0C;     // +0x0c
    unsigned int uiSize;      // +0x10
};

class BGSDecalManager
{
public:
    unsigned char aucUnknown000[0x21b8];          // +0x00
    BSTArray<NiPointer<BSTempEffect> > kDecals;   // +0x21b8

    template <class FUNCTOR>
    void ForEachDecal(const FUNCTOR& arFunctor) const;
};

// src: PC_PDB_2019 0x140184f00
template <>
void BGSDecalManager::ForEachDecal<DecalOverlapLambda>(const DecalOverlapLambda& arFunctor) const
{
    kDecals.ForEach(arFunctor);
}

// The lambda body: stops at the first existing decal that overlaps the query.
static BSContainer::ForEachResult FUN_1401839e0(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect)
{
    const DecalPlacement* pPlacement = apEffect->pPlacement;
    if (pPlacement)
    {
        const DecalQuery* pQuery = apLambda->pQuery;
        if ((pPlacement->usSubTextures > 0) == pQuery->bHasSubTextures)
        {
            const float fExtent = pPlacement->fWidth > pPlacement->fHeight ? pPlacement->fWidth : pPlacement->fHeight;
            __m128 kDelta = _mm_sub_ps(pQuery->kPosition, pPlacement->kPosition);
            kDelta = _mm_mul_ps(kDelta, kDelta);
            float afDelta[4];
            _mm_storeu_ps(afDelta, kDelta);
            const float fQueryExtent = pQuery->fWidth > pQuery->fHeight ? pQuery->fWidth : pQuery->fHeight;
            const float fReach = fQueryExtent + fExtent;
            const float fLimit = fReach * fReach / pQuery->fSpacing;
            if (!(afDelta[1] + afDelta[0] + afDelta[2] > fLimit))
            {
                *apLambda->pbCanPlace = false;
                return BSContainer::kStop;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140184f00

// @f4 0x140184f50
namespace f4m_140184f50 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140186730(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140184f50(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140186730(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140184f50(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140184f50
