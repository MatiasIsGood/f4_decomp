// src/f4staging/f4blk_141db0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <intrin.h>
#include <new>

// @f4 0x141db6000
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141db6000 {
// Bind the reciprocal constant to the copy used by this unit.
#define hkSse_floatTwo DAT_142db9e90
#undef hkSse_floatTwo


class hknpCollisionFilter;

// src: reasoned from the world collision-filter lookup
class hknpModifierManager {
public:
    std::aligned_storage<0x5e8, 8>::type modifierState;
    const hknpCollisionFilter* m_collisionFilter;
};

// src: PC_PDB_2019
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        __forceinline explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        __forceinline ~ScopedReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

// src: RTTI
class hknpBSWorld {
public:
    std::aligned_storage<0x150, 8>::type worldState;
    hknpModifierManager* m_modifierManager;
    std::aligned_storage<0x538, 8>::type simulationState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpCollisionFilter* getCollisionFilter() const
    {
        hknpThreadSafetyCheck::ScopedReadAccess access(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }
};

// src: PC_PDB_2019
class hkaNpRagdollRaycastInterface {
public:
    virtual ~hkaNpRagdollRaycastInterface();
    virtual hkBool castRay(const hkVector4f&, const hkVector4f&, hkVector4f&, hkVector4f&) = 0;
};

// src: PC_PDB_2019 (base and active systems field types)
class BSIntrusiveRefCounted {
    uint32_t refCount;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// src: PC_PDB_2019 (owner layout)
class BSPrecisionTimer {
    int64_t startTime;
    int64_t elapsedTime;
};

extern const hkVector4f DAT_143828480;

// src: reasoned from the material, collision filter and user-data fields
struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0)
    {}
};

// src: reasoned from the ray origin, direction and cached reciprocal
struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    __forceinline hkcdRay() {}

    __forceinline hkcdRay(const hkVector4f& from, const hkVector4f& to)
    {
        setEndPoints(from, to);
    }

    __forceinline void setEndPoints(const hkVector4f& from, const hkVector4f& to)
    {
        hkVector4f direction;
        direction.setSub(to, from);
        direction.setW(DAT_143828480);
        m_origin = from;
        direction.zeroIfTrue(direction.equalZero());
        m_direction = direction;

        hkVector4f inverse;
        inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
        const unsigned int positiveAxes =
            direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
        inverse.m_quad.m128_u32[3] = 0x3f000000 | positiveAxes;
        m_invDirection = inverse;
    }
};

// src: PC_PDB_2019 (query type)
struct hknpCollisionQuery {
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;

    __forceinline hknpCollisionQuery()
    {
        m_filter = 0;
    }
};

struct hknpRayCastQuery : hknpCollisionQuery {
    uint8_t m_flags;
    hkcdRay m_ray;
    uint32_t m_rayCastFlags;

    __forceinline hknpRayCastQuery(const hkVector4f& from, const hkVector4f& to)
        : m_flags(0)
    {
        m_ray = hkcdRay(from, to);
        m_rayCastFlags = 0;
    }
};

bool FUN_141db6bc0(const hknpBSWorld*, const hknpRayCastQuery&, hkVector4f&, hkVector4f&);

// src: PC_PDB_2019 0x141db6000
class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface, public BSIntrusiveRefCounted {
public:
    virtual hkBool castRay(const hkVector4f& arFromWS, const hkVector4f& arToWS,
                           hkVector4f& arHitPointWS, hkVector4f& arHitNormalWS);

private:
    struct ConstrainedSystem;
    BSTArray<ConstrainedSystem*, BSTArrayHeapAllocator> ActiveSystems;
    const hknpBSWorld* pWorld;
    BSPrecisionTimer DetectionTimer;
    int iGroup;
    unsigned int uiInitAttempts;
    bool bAttemptToInitializeNextUpdate;
};

// src: PC_PDB_2019 0x141db6000
hkBool bhkRagdollPenetrationUtil::castRay(const hkVector4f& arFromWS, const hkVector4f& arToWS,
                                      hkVector4f& arHitPointWS, hkVector4f& arHitNormalWS)
{
    bool hit = false;
    if (pWorld && arToWS.equal(arFromWS).getMask<hkVector4ComparisonMask::MASK_XYZ>() !=
                      hkVector4ComparisonMask::MASK_XYZ) {
        hknpRayCastQuery query(arFromWS, arToWS);
        query.m_filter = pWorld->getCollisionFilter();
        const uint32_t ragdollRayLayer = 0x20;
        query.m_filterData.m_collisionFilterInfo = (static_cast<uint32_t>(iGroup) << 16) | ragdollRayLayer;

        hit = FUN_141db6bc0(pWorld, query, arHitPointWS, arHitNormalWS);
        if (!hit) {
            query.m_ray = hkcdRay(arToWS, arFromWS);
            hit = FUN_141db6bc0(pWorld, query, arHitPointWS, arHitNormalWS);
        }
    }
    return hit;
}
}   // namespace f4m_141db6000
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141db64b0
namespace f4m_141db64b0 {
struct Result0;
struct Local18;
struct Result1;

struct Result0
{
	char pad00[0x40];
	unsigned int u40;
};

struct Local18
{
	char pad00[0x8];
};

struct Result1
{
	unsigned int u0;
};

Result0* FUN_141d7f660(unsigned __int64);
Result1* FUN_141d7f7c0(unsigned __int64, void*);
unsigned __int64 FUN_141d7f880(unsigned __int64);
void FUN_1414b5d60(unsigned __int64, unsigned int, unsigned int, unsigned int);

unsigned int FUN_141db64b0(void*, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	Result0* r0 = FUN_141d7f660(auiArg1);
	if ((r0->u40 & 0x100))
	{
	Result1* r1 = FUN_141d7f7c0(auiArg1, &kLocal18);
	unsigned __int64 r2 = FUN_141d7f880(auiArg1);
	FUN_1414b5d60(r2, r1->u0, 0x100, 0);
	}
	return 1;
}
}   // namespace f4m_141db64b0

// @f4 0x141db6510
namespace f4m_141db6510 {
struct Result0;
struct Local10;
struct Result1;

struct Result0
{
	char pad00[0x40];
	unsigned int u40;
};

struct Local10
{
	char pad00[0x8];
};

struct Result1
{
	unsigned int u0;
};

Result0* FUN_141d7f660();
Result1* FUN_141d7f7c0(unsigned __int64, void*);
unsigned __int64 FUN_141d7f880(unsigned __int64);
void FUN_1414b5d60(unsigned __int64, unsigned int, unsigned int, unsigned int);

unsigned int FUN_141db6510(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	Result0* r0 = FUN_141d7f660();
	if ((r0->u40 & 0x100))
	{
	Result1* r1 = FUN_141d7f7c0(auiArg0, &kLocal10);
	unsigned __int64 r2 = FUN_141d7f880(auiArg0);
	FUN_1414b5d60(r2, r1->u0, 0x100, 0);
	}
	return 1;
}
}   // namespace f4m_141db6510

// @f4 0x141db6590
namespace f4m_141db6590 {
uint8_t FUN_141d80cd0(void* source);

// Stores FUN_141d80cd0's byte for the source into the byte the holder points to; answers whether it is 0.
bool FUN_141db6590(uint8_t** holder, void* source)
{
    **holder = FUN_141d80cd0(source);
    return **holder == 0;
}
}   // namespace f4m_141db6590

// @f4 0x141db65e0
namespace f4m_141db65e0 {
__int64 FUN_1418bd7f0(__int64);
__int64 FUN_141d80640(__int64, __int64);
unsigned char FUN_141d80f50(__int64);

int FUN_141db65e0(__int64 obj, int value, __int64 value2)
{
    short idx;
    __int64 i;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value6;
    __m128 v;
    __int64 ptr4;
    __int64 value8;
    if (FUN_141d80f50(value2) != 0) {
        if (((unsigned char)((unsigned int)*(int*)FUN_141d80640(value2, (__int64)&value8) >> 14) & 1) == 0) goto done;
    }
    idx = *(short*)((char*)*(__int64*)((char*)*(__int64*)*(__int64*)obj + 0x18) + (__int64)value * 2);
    if (idx != -1) {
        i = idx;
        ptr = FUN_1418bd7f0(*(__int64*)((char*)obj + 8));
        ptr2 = ((i + (i << 1)) << 4) + *(__int64*)ptr;
        ptr3 = FUN_1418bd7f0(*(__int64*)((char*)obj + 8));
        value6 = (__int64)value + ((__int64)value << 1);
        v = *(__m128*)ptr2;
        ptr4 = (value6 << 4) + *(__int64*)ptr3;
        *(__m128*)ptr4 = v;
        *(__m128*)((char*)ptr4 + 0x10) = *(__m128*)((char*)ptr2 + 0x10);
        *(__m128*)((char*)ptr4 + 0x20) = *(__m128*)((char*)ptr2 + 0x20);
    }
done:
    return 1;
}
}   // namespace f4m_141db65e0

// @f4 0x141db6a60
namespace f4m_141db6a60 {
// src: PC_PDB_2019 0x141db6a60

class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

class NiAVObject;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void Unk1();
    virtual const NiRTTI* GetRTTI() const;
};

extern const NiRTTI DAT_146543d88;

static __forceinline bool IsKindOf(const NiRTTI& arRTTI, const NiObject* apObject)
{
    if (apObject)
    {
        for (const NiRTTI* pRTTI = apObject->GetRTTI(); pRTTI; pRTTI = pRTTI->pBaseRTTI)
        {
            if (pRTTI == &arRTTI)
                return true;
        }
    }
    return false;
}

class bhkPhysicsSystem : public NiObject
{
};

class bhkRagdollSystem : public bhkPhysicsSystem
{
};

class bhkNPCollisionObject
{
public:
    char m_pad0[0x10];
    NiAVObject* m_pSceneObject;
    char m_pad18[0x8];
    bhkPhysicsSystem* spSystem;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Continue = 0,
        Stop = 1
    };
}

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();
    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    struct iterator
    {
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++()
        {
            T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        T& operator*() const { return *pCurrent; }
        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail) {
            if (p >= pTail->aItems + N && pTail->pNext)
                p = pTail->pNext->aItems;
        }
        return iterator(p, 0);
    }

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

    __forceinline void Add(T aItem)
    {
        new (Reserve()) T(aItem);
    }

    __forceinline int Find(const T& arItem) const
    {
        int iIndex = 0;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++iIndex, ++it) {
            if (*it == arItem)
                return iIndex;
        }
        return -1;
    }

    Page* pHead;        // +08
    Page** ppTail;      // +10
    Page* pTail;        // +18
    Page* pFree;        // +20
    T* pEnd;            // +28
    T* pBegin;          // +30
    unsigned int uiSize; // +38

private:
    void* Reserve();
};

class lambda_831599da86f72e53b4a865b0c3cf2806
{
public:
    BSContainer::ForEachResult operator()(bhkNPCollisionObject* apColObj) const;

    BSTObjectArena<bhkRagdollSystem*, BSTObjectArenaScrapAlloc, 32>& rRagdollSystems;
    BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>& rRootObjects;
};

BSContainer::ForEachResult lambda_831599da86f72e53b4a865b0c3cf2806::operator()(bhkNPCollisionObject* apColObj) const
{
    if (apColObj->m_pSceneObject && apColObj->spSystem)
    {
        bhkRagdollSystem* pRagdoll = static_cast<bhkRagdollSystem*>(apColObj->spSystem);
        if (rRagdollSystems.Find(pRagdoll) == -1 && IsKindOf(DAT_146543d88, apColObj->spSystem))
        {
            rRagdollSystems.Add(static_cast<bhkRagdollSystem*>(apColObj->spSystem));
            rRootObjects.Add(apColObj->m_pSceneObject);
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_141db6a60

// @f4 0x141db6d50
namespace f4m_141db6d50 {
namespace bhkRagdollPenetrationUtil {
struct ConstrainedSystem;
}
class ScrapHeap;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141db6d50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown141db6d50Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>.
class Unknown141db6d50Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*,BSTArrayHeapAllocator>::SetSize)
    bool FUN_141db8b20(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(bhkRagdollPenetrationUtil::ConstrainedSystem* const& item)
    {
        Unknown141db6d50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(bhkRagdollPenetrationUtil::ConstrainedSystem*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            bhkRagdollPenetrationUtil::ConstrainedSystem** pSlot = static_cast<bhkRagdollPenetrationUtil::ConstrainedSystem**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown141db6d50Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            return FUN_141b10f40(this, functor, capacity, auiSize, sizeof(bhkRagdollPenetrationUtil::ConstrainedSystem*));
        }
        return true;
    }
    bhkRagdollPenetrationUtil::ConstrainedSystem*& operator[](uint32_t auiIndex) { return static_cast<bhkRagdollPenetrationUtil::ConstrainedSystem**>(data)[auiIndex]; }
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x141db6d50
class Unknown141db6d50Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        bhkRagdollPenetrationUtil::ConstrainedSystem* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(bhkRagdollPenetrationUtil::ConstrainedSystem** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        bhkRagdollPenetrationUtil::ConstrainedSystem* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            bhkRagdollPenetrationUtil::ConstrainedSystem** pEnd = pPage->cBuffer + 32;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        bhkRagdollPenetrationUtil::ConstrainedSystem** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        bhkRagdollPenetrationUtil::ConstrainedSystem** pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + 32) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    // Copies every object of the arena into arDestArray; false when arDestArray cannot grow.
    bool FUN_141db6d50(Unknown141db6d50Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    bhkRagdollPenetrationUtil::ConstrainedSystem** pCurrAddPos;
    bhkRagdollPenetrationUtil::ConstrainedSystem** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown141db6d50Arena::FUN_141db6d50(Unknown141db6d50Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.FUN_141db8b20(Size);
        bResult = true;
    } else if (arDestArray.SetAllocSize(Size)) {
        uint32_t i = 0;
        uint32_t uiOldSize = arDestArray.GetSize();
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            if (i < uiOldSize) {
                arDestArray[i++] = *it;
            } else {
                arDestArray.Add(*it);
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141db6d50

// @f4 0x141db6fd0
namespace f4m_141db6fd0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock141db6fd0 {
    void* items[32];
    PointerBlock141db6fd0* next;
};

struct SegmentIterator141db6fd0 {
    void** current;
    PointerBlock141db6fd0* block;

    SegmentIterator141db6fd0(void** position, PointerBlock141db6fd0* owner) : current(position), block(owner) {}
    SegmentIterator141db6fd0(const SegmentIterator141db6fd0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray141db6fd0 {
    void* unk00;
    PointerBlock141db6fd0* readBlock;
    void* unk10;
    PointerBlock141db6fd0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock141db6fd0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator141db6fd0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator141db6fd0(Normalize(writeCursor), 0)
                                         : SegmentIterator141db6fd0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_141db6fd0(SegmentedPointerArray141db6fd0* array, void* const* value)
{
    int index = 0;
    SegmentIterator141db6fd0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock141db6fd0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_141db6fd0
