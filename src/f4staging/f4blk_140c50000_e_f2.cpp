// src/f4staging/f4blk_140c50000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140c5e600
namespace f4m_140c5e600 {
namespace BSContainer
{
    enum ForEachResult { kContinue = 1 };
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

private:
    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    BSTArrayIterator<T> end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class TESObjectREFR;
class BGSKeyword;
class TESQuest
{
public:
    bool GetActive() const;
};

class TeleportPath
{
public:
    float ComputeLength();
};

struct TESConditionItem;
class TESCondition
{
public:
    TESConditionItem* pHead;
};

// The field names below are inferred from construction, loading and use.
class TESQuestTarget
{
public:
    struct REF_DATA
    {
        BSPointerHandle<TESObjectREFR> GetTrackingRef() const;
        TeleportPath path;
    };

    uint8_t uiUnknown00; // meaning unknown
    TESCondition conditions;
    uint32_t aliasID;
    BGSKeyword* pKeyword;
    BSTArray<REF_DATA*> references;
};

class QuestTargetArray : public BSTArray<TESQuestTarget*> {};

namespace
{
class FindNearestObjectiveFunctor
{
public:
    BSContainer::ForEachResult operator()(TESQuest* const& arQuest, QuestTargetArray* apTargetList);

    TESQuest* pQuest;
    TESQuestTarget* pTarget;
    BSPointerHandle<TESObjectREFR> trackingRef;
    float nearestLength;
};
}

// src: PC_PDB_2019 0x140c5e600
BSContainer::ForEachResult FindNearestObjectiveFunctor::operator()(TESQuest* const& arQuest, QuestTargetArray* apTargetList)
{
    if (arQuest->GetActive())
    {
        for (TESQuestTarget* target : *apTargetList)
        {
            for (TESQuestTarget::REF_DATA* ref : target->references)
            {
                float length = ref->path.ComputeLength();
                if (length < nearestLength)
                {
                    pQuest = arQuest;
                    pTarget = target;
                    trackingRef = ref->GetTrackingRef();
                    nearestLength = length;
                }
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c5e600

// @f4 0x140c5e910
namespace f4m_140c5e910 {
class MemoryManager {
  public:
    void *Allocate(size_t, unsigned, bool) throw();
    void Deallocate(void *, bool) throw();
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *) throw();
inline MemoryManager *GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return &DAT_1438cc980;
}
class NiPoint3 {
  public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
  public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
    NiPoint3A operator-(const NiPoint3A &other) const {
        NiPoint3A delta;
        _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x)));
        return delta;
    }
};
extern const NiPoint3 DAT_145c08da0;
class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR {
  public:
    char referenceData[0xb8];
    TESObjectCELL *parentCell;
    char angles[0x10];
    NiPoint3 location;
};
class Actor : public TESObjectREFR {};
extern Actor *DAT_145aa4388;
extern TESWorldSpace *FUN_14040f290(const TESObjectREFR *) throw();
class BSPathingRequest {
  public:
    virtual ~BSPathingRequest() throw();
    volatile long refCount;
    char pathParameters[0xd8 - 12];
    unsigned flags;
    char avoidance[0x140 - 0xdc];
    void *operator new(size_t n) throw() { return GetMemoryManager()->Allocate(n, 0, false); }
    void IncRefCount() { _InterlockedIncrement(&refCount); }
};
class PathingRequest : public BSPathingRequest {
  public:
    PathingRequest() throw();
};
class BSPathingSolution {
  public:
    volatile long refCount;
    char pathNodes[0xa0 - 4];
    unsigned nodeCount;
    char state[12];
    BSPathingSolution() throw();
    ~BSPathingSolution() throw();
    void *operator new(size_t n) throw() { return GetMemoryManager()->Allocate(n, 0, false); }
    void operator delete(void *p) throw() { GetMemoryManager()->Deallocate(p, false); }
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    bool FindPointOnPath(float, float, bool, float &, NiPoint3A &, float) const throw();
    bool FindTangentOnPath(float, NiPoint3 &) const throw();
};
template <class T> struct BSTSmartPointer {
    T *ptr;
    BSTSmartPointer(T *p) : ptr(p) {
        if (p)
            p->IncRefCount();
    }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U> &p) : ptr(p.ptr) {
        if (ptr)
            ptr->IncRefCount();
    }
    ~BSTSmartPointer() throw() {
        T *old = ptr;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
    T *operator->() const { return ptr; }
    T *get() const { return ptr; }
};
class BSPathing;
extern BSPathing *DAT_1458cd038;
extern void FUN_140daf050(Actor *, const BSTSmartPointer<BSPathingRequest> &, const NiPoint3 &,
                          TESObjectCELL *, TESWorldSpace *, float, void *, bool) throw();
extern bool FUN_14248c870(BSPathing *, const BSTSmartPointer<BSPathingRequest> &,
                          const BSTSmartPointer<BSPathingSolution> &) throw();
class BGSHazard;
class EffectSetting {
  public:
    char effectData[0x78];
    BGSHazard *pHazard;
};
class ActiveEffect {
  public:
    char effectState[0x98];
    EffectSetting *QEffectSetting() const throw();
};
struct SpawnData {
    BGSHazard *pHazard;
    TESObjectCELL *pCell;
    NiPoint3 Location, ImpactNormal, ForwardVector;
    void *pActorCause;
    float fDuration, fRadius, fMagnitude;
    bool bMustSpawn, bPersistent, bIgnoreRadiusCheck;
    SpawnData()
        : pHazard(0), pCell(0), ImpactNormal(DAT_145c08da0), ForwardVector(DAT_145c08da0),
          pActorCause(0), fDuration(0), fRadius(0), fMagnitude(0), bMustSpawn(false),
          bPersistent(false), bIgnoreRadiusCheck(false) {}
};
struct Hazard {
    char data[0x28];
    long count;
};
extern Hazard *FUN_140fbb520(const SpawnData &) throw();
struct HazardHandle {
    unsigned value;
    HazardHandle(unsigned id) : value(id) {}
    HazardHandle(const HazardHandle &h) : value(h.value) {}
};
extern HazardHandle FUN_140c5ee30(Hazard *) throw();
extern unsigned DAT_1438cce04;
inline HazardHandle GetHandle(Hazard *spawned) {
    if (!(spawned->count & 0x3ff))
        return HazardHandle(DAT_1438cce04);
    return FUN_140c5ee30(spawned);
}
extern unsigned FUN_140c5e7e0(void *, const HazardHandle &) throw();
extern unsigned DAT_14372e0d8;
extern float DAT_14372e0f0;
class GuideEffect : public ActiveEffect {
    char closestTarget[0x18];
    struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    } hazardsA;
    bool CreateGuide(TESObjectREFR *);
};
// src: PC_PDB_2019 0x140c5e910
bool GuideEffect::CreateGuide(TESObjectREFR *apTarget) {
    bool success = false;
    BGSHazard *hazard = QEffectSetting()->pHazard;
    if (hazard && apTarget) {
        BSTSmartPointer<PathingRequest> request(new PathingRequest);
        {
            BSTSmartPointer<BSPathingRequest> argument(request);
            TESObjectCELL *cell = apTarget->parentCell;
            Actor *player = DAT_145aa4388;
            FUN_140daf050(player, argument, apTarget->location, cell, FUN_14040f290(apTarget),
                          -1.0f, 0, false);
        }
        unsigned &flags = request.get()->flags;
        flags &= ~8u;
        flags |= 4;
        BSTSmartPointer<BSPathingSolution> sppath(new BSPathingSolution);
        FUN_14248c870(DAT_1458cd038, BSTSmartPointer<BSPathingRequest>(request), sppath);
        if (sppath->nodeCount > 1) {
            NiPoint3 previous = DAT_145c08da0;
            float fparameter = 0.0f;
            for (unsigned i = 0; i < DAT_14372e0d8; ++i) {
                NiPoint3A location(DAT_145c08da0);
                sppath->FindPointOnPath(fparameter, DAT_14372e0f0, true, fparameter, location,
                                        1.0f);
                NiPoint3 tangent(DAT_145c08da0);
                sppath->FindTangentOnPath(fparameter, tangent);
                if (i && (location - NiPoint3A(previous)).Length() < DAT_14372e0f0)
                    continue;
                SpawnData spawnData;
                previous = location;
                spawnData.pHazard = hazard;
                spawnData.pCell = DAT_145aa4388->parentCell;
                spawnData.Location = location;
                spawnData.ForwardVector = tangent;
                spawnData.bMustSpawn = true;
                spawnData.bPersistent = true;
                spawnData.ImpactNormal = NiPoint3(0, 0, 1);
                Hazard *spawned = FUN_140fbb520(spawnData);
                if (spawned)
                    FUN_140c5e7e0(&hazardsA, GetHandle(spawned));
            }
            success = true;
        }
    }
    return success;
}
}   // namespace f4m_140c5e910
