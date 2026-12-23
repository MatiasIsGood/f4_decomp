// src/f4staging/f4blk_140640000_1_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <xmmintrin.h>
#include "NiPointer.h"

// @f4 0x140641c50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140641c50 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiAVObject;
class hknpBody;
class TESObjectREFR;
class Actor;
struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(uint32_t id) : value(id) {}
    bool operator==(const hknpBodyId& other) const { return value == other.value; }
    uint32_t value;
};

template <class THandleObject, class THandleType>
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : THandleType(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->iBits == other.iBits; }
    bool operator!=(const BSPointerHandle& other) const { return this->iBits != other.iBits; }
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESHandle;

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);

    void* vtable;
    uint64_t unk08;
    NiAVObject* pSceneObject;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250(), unknown258(), unknown260(), unknown268(), unknown270(), unknown278(), unknown280(), unknown288(), unknown290(), unknown298();
    virtual void unknown2a0(), unknown2a8(), unknown2b0(), unknown2b8(), unknown2c0(), unknown2c8(), unknown2d0(), unknown2d8(), unknown2e0(), unknown2e8();
    virtual void unknown2f0(), unknown2f8(), unknown300(), unknown308(), unknown310(), unknown318(), unknown320(), unknown328(), unknown330(), unknown338();
    virtual void unknown340(), unknown348(), unknown350(), unknown358(), unknown360(), unknown368(), unknown370(), unknown378(), unknown380(), unknown388();
    virtual void unknown390(), unknown398(), unknown3a0(), unknown3a8(), unknown3b0(), unknown3b8(), unknown3c0(), unknown3c8(), unknown3d0(), unknown3d8();
    virtual void unknown3e0(), unknown3e8(), unknown3f0(), unknown3f8(), unknown400(), unknown408(), unknown410(), unknown418(), unknown420(), unknown428();
    virtual void unknown430(), unknown438(), unknown440(), unknown448(), unknown450();
    virtual NiAVObject* Get3D(bool backgroundLoad) const;
    virtual NiAVObject* GetFullyLoaded3D() const;

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    TESHandle GetHandle();
};

class Actor : public TESObjectREFR
{
public:
    bool ShouldBeRagdolled() const;
};

class hknpBody
{
public:
    uint32_t GetCollisionLayer() const { return m_collisionFilterInfo & 0x7f; }

    float m_transform[16];
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const void* m_shape;
    uint64_t m_aabbMin;
    uint64_t m_aabbMax;
    hknpBodyId m_id;
};

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();
};

struct BSPrecisionTimeStamp
{
    BSPrecisionTimeStamp() : iTime(BSPrecisionTimer::GetTimer()) {}
    void Reset() { iTime = BSPrecisionTimer::GetTimer(); }
    __int64 iTime;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <int ByteCount>
class BSTSmallArrayHeapAllocator;

template <>
class BSTSmallArrayHeapAllocator<4> : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    void* QBuffer() { return uiUsingInternalBuffer ? static_cast<void*>(Buffer.InternalA) : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? static_cast<const void*>(Buffer.InternalA) : Buffer.pExternal; }
};

template <class TIteratorItem>
struct BSTArrayIterator
{
    BSTArrayIterator(TIteratorItem* item) : current(item) {}
    
    TIteratorItem* operator->() const { return current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }

    TIteratorItem* current;
};

template <class TArrayItem, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<TArrayItem> iterator;

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
    TArrayItem& operator[](uint32_t index) { return static_cast<TArrayItem*>(this->QBuffer())[index]; }
    const TArrayItem& operator[](uint32_t index) const { return static_cast<const TArrayItem*>(this->QBuffer())[index]; }
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<TArrayItem*>(this->QBuffer())); }
    iterator at(uint32_t index) { if (this->size == 0) return iterator(0); return iterator(static_cast<TArrayItem*>(this->QBuffer()) + index); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<TArrayItem*>(this->QBuffer()) + this->size); }
    uint32_t Find(const TArrayItem& item, uint32_t start = 0) const
    {
        uint32_t result = static_cast<uint32_t>(-1);
        const uint32_t count = this->size;
        for (uint32_t index = start; index < count && result == static_cast<uint32_t>(-1); ++index)
        {
            if ((*this)[index] == item)
                result = index;
        }
        return result;
    }
    uint32_t Add(const TArrayItem& item);
    void RemoveFast(uint32_t index, uint32_t count)
    {
        const uint32_t oldSize = size;
        uint32_t moveCount = count;
        const uint32_t tailCount = oldSize - index - count;
        if (tailCount < moveCount)
            moveCount = tailCount;
        const uint32_t sourceIndex = oldSize - moveCount;
        MoveItems(this->QBuffer(), index, sourceIndex, moveCount, sizeof(TArrayItem));
        size -= count;
    }
    void Remove(uint32_t index, uint32_t count);
};

template <class TArrayItem, class TCompare, class TArrayAllocator, class TItem>
uint32_t Find(const BSTArray<TArrayItem, TArrayAllocator>& array, const TItem& item, uint32_t start, TCompare& compare)
{
    uint32_t result = static_cast<uint32_t>(-1);
    const uint32_t count = array.size;
    for (uint32_t index = start; index < count && result == static_cast<uint32_t>(-1); ++index)
    {
        if (compare(array[index], item))
            result = index;
    }
    return result;
}

struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();
    uint64_t unknown000;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

template <class TArenaItem, class TArenaAllocator, uint32_t ArenaChunks>
class BSTObjectArena : public TArenaAllocator
{
public:
    BSTObjectArena()
        : unknown008(0), unknown010(&unknown008), unknown018(0), unknown030(0), unknown038(0)
    {
        unknown020.lanes = _mm_setzero_si128();
    }


    ~BSTObjectArena();

    struct ChunkRange
    {
        __m128i lanes;
    };


    uint64_t unknown008;
    void* unknown010;
    uint64_t unknown018;
    ChunkRange unknown020;
    uint64_t unknown030;
    uint32_t unknown038;
    uint32_t unknown03c;
};

class HandleManager;

template <class THandleObject, class THandleManagerType>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(TESHandle& handle, NiPointer<TESObjectREFR>& smartPointer);
};

namespace TESObjectREFR_Events
{
    void SendTriggerLeave(const NiPointer<TESObjectREFR>& triggerRef, const NiPointer<TESObjectREFR>& leaveRef);
}

struct hknpCollisionResult;

namespace ActiveTriggers
{

struct TrapTriggerInfo
{
    TrapTriggerInfo(TESHandle triggerHandle, TESHandle hitHandle)
        : hTriggerRef(triggerHandle), hHitRef(hitHandle)
    {
        kTriggerEventTimer.Reset();
    }

    TESHandle hTriggerRef;
    TESHandle hHitRef;
    BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> > HitBodiesA;
    BSPrecisionTimeStamp kTriggerEventTimer;
};

bool CompareTrapTriggerInfo(const TrapTriggerInfo& first, const TrapTriggerInfo& second)
{
    return first.hHitRef == second.hHitRef && first.hTriggerRef == second.hTriggerRef;
}

namespace
{

struct CollectorQuad
{
    CollectorQuad() : lanes(_mm_setzero_ps()) {}
    CollectorQuad(float lane) : lanes(_mm_set1_ps(lane)) {}
    __m128 lanes;
};

// The Havok query collector bases, as their constructors initialise them.
struct hknpBodyInfo
{
    // Q14: the SDK's inline clear of a body info, as the result's constructor calls it
    void clear()
    {
        m_bodyId = hknpBodyId(0x7fffffff);
        m_materialId = 0xffff;
        m_shapeKey = 0xffffffff;
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }


    hknpBodyId m_bodyId;
    uint16_t m_materialId;
    uint16_t m_pad06;
    uint32_t m_shapeKey;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionResultStandIn
{
    hknpCollisionResultStandIn() : m_fraction(3.402820018375656e38f), m_hitResult(0)
    {
        m_queryBodyInfo.clear();
        m_hitBodyInfo.clear();
    }



    CollectorQuad m_position;
    CollectorQuad m_normal;
    float m_fraction;
    uint32_t m_pad24;
    hknpBodyInfo m_queryBodyInfo;
    hknpBodyInfo m_hitBodyInfo;
    uint64_t m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(1.8446726e+019f) {}
    virtual ~hknpCollisionQueryCollector() {}
    virtual void addHit(const hknpCollisionResult& result) = 0;
    virtual bool hasHit() const = 0;

    uint32_t m_hints;
    CollectorQuad m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpClosestHitCollector() : m_hasHit(false) {}

    hknpCollisionResultStandIn m_hit;
    bool m_hasHit;
    uint64_t m_unk88;
};

class hknpBSSpecificBodiesCollector : public hknpClosestHitCollector
{
public:
    hknpBSSpecificBodiesCollector(BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32>* bodies)
        : m_pBodies(bodies)
    {
        m_hints = 1;
    }
    virtual void addHit(const hknpCollisionResult& result);
    virtual bool hasHit() const;

    BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32>* m_pBodies;
};

}

struct __declspec(align(16)) SpecificBodiesVisitor
{
    SpecificBodiesVisitor(hknpBSSpecificBodiesCollector* collector, Actor* actor) : collector(collector), actor(actor) {}

    hknpBSSpecificBodiesCollector* collector;
    Actor* actor;
};

typedef BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32> BodyArena;

void FUN_141d8ce30(NiAVObject* object, BodyArena& bodies); // bhkUtilFunctions::GatherNPCollisionObjects
void FUN_140642da0(NiAVObject* object, const SpecificBodiesVisitor& visitor); // BSVisit::TraverseScenegraphNPCollision

} // namespace ActiveTriggers

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> DAT_1459db860;
extern BSSpinLock DAT_1459db878;
extern __declspec(thread) TESObjectREFR* DAT_146a8c8b0;

namespace ActiveTriggers
{

// src: PC_PDB_2019 0x140641c50
void BodyLeftTrigger(const hknpBody& arExitBody, NiPointer<TESObjectREFR>& arspTriggerRef)
{
    TESObjectREFR* exitRef = 0;
    bhkNPCollisionObject* collisionObject = bhkNPCollisionObject::Getbhk(arExitBody);
    if (collisionObject)
        exitRef = TESObjectREFR::FindReferenceFor3D(collisionObject->pSceneObject);

    if (exitRef)
    {
        DAT_1459db878.Lock(0);
        TESHandle hexitRef = exitRef->GetHandle();
        {
            TrapTriggerInfo temp(arspTriggerRef->GetHandle(), hexitRef);
            const uint32_t trapIndex = Find(DAT_1459db860, temp, 0, CompareTrapTriggerInfo);
            if (trapIndex != static_cast<uint32_t>(-1))
            {
                const uint32_t bodyIndex = DAT_1459db860[trapIndex].HitBodiesA.Find(arExitBody.m_id);
                if (bodyIndex != static_cast<uint32_t>(-1))
                {
                    Actor* actor = exitRef->cFormType == 0x41 ? static_cast<Actor*>(exitRef) : 0; // ACHR
                    if (DAT_1459db860[trapIndex].HitBodiesA.size == 1 && arExitBody.GetCollisionLayer() == 0x1e && actor && actor->ShouldBeRagdolled())
                    {
                        BodyArena bodyA;
                        FUN_141d8ce30(actor->Get3D(false), bodyA);
                        if (bodyA.unknown038 != 0)
                        {
                            hknpBSSpecificBodiesCollector collector(&bodyA);
                            FUN_140642da0(arspTriggerRef->GetFullyLoaded3D(), SpecificBodiesVisitor(&collector, actor));
                            if (collector.m_hasHit)
                                DAT_1459db860[trapIndex].HitBodiesA.Add(collector.m_hit.m_hitBodyInfo.m_bodyId);

                        }
                    }
                    DAT_1459db860[trapIndex].HitBodiesA.RemoveFast(bodyIndex, 1);
                }
                if (DAT_1459db860[trapIndex].HitBodiesA.size == 0)
                {
                    DAT_1459db860.Remove(trapIndex, 1);
                    NiPointer<TESObjectREFR> exitSmartPointer;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hexitRef, exitSmartPointer);
                    TESObjectREFR_Events::SendTriggerLeave(arspTriggerRef, exitSmartPointer);
                }
            }
        }
        DAT_1459db878.Unlock();
    }
    else
    {
        TESHandle htrigger = arspTriggerRef->GetHandle();
        DAT_1459db878.Lock(0);
        TESObjectREFR* tlsRef = DAT_146a8c8b0;
        BSTArray<TrapTriggerInfo, BSTArrayHeapAllocator>::iterator it(0);
        (&it)[0] = DAT_1459db860.begin();
        while (it != DAT_1459db860.end())
        {
            if (it->hTriggerRef == htrigger)
            {
                const uint32_t bodyIndex = it->HitBodiesA.Find(arExitBody.m_id);
                if (bodyIndex != static_cast<uint32_t>(-1))
                {
                    it->HitBodiesA.RemoveFast(bodyIndex, 1);
                    if (it->HitBodiesA.size == 0 && (!tlsRef || tlsRef->GetHandle() != it->hHitRef))
                    {
                        const uint32_t trapIndex = static_cast<uint32_t>(it.current - static_cast<TrapTriggerInfo*>(DAT_1459db860.QBuffer()));
                        DAT_1459db860.Remove(trapIndex, 1);
                        it = DAT_1459db860.at(trapIndex);
                        continue;
                    }
                }
            }
            ++it;
        }
        DAT_1459db878.Unlock();
    }
}

} // namespace ActiveTriggers
}   // namespace f4m_140641c50
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
