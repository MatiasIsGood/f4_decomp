// src/f4staging/f4blk_141020000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410291b0
namespace f4m_1410291b0 {
// src: PC_PDB_2019 0x1410291b0

extern float DAT_145ad76f0;
extern float DAT_145ac7a08;
extern float DAT_143723618;
extern float DAT_142c4b1f4;
extern float DAT_143723d50;

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BGSWorldLocation
{
    NiPoint3 Loc;
    uint32_t pad0c;
    void* pSpace;

    void Set(const NiPoint3& arLoc, void* apSpace)
    {
        Loc.x = arLoc.x;
        Loc.y = arLoc.y;
        Loc.z = arLoc.z;
        pSpace = apSpace;
    }
};

struct CombatTarget
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t uiFlags;
    uint32_t unk10;
    float fAttackedTimer;
    uint8_t unk18[0x60];
    BGSWorldLocation AttackLoc;
    uint8_t unk90[0x24];
    float fLastAttackedTime;

    void SetAttackLocation(const NiPoint3& arLoc, void* apSpace)
    {
        float fTime = DAT_145ac7a08;
        float x = arLoc.x;
        float y = arLoc.y;
        float z = arLoc.z;
        fLastAttackedTime = fTime;
        BGSWorldLocation* pLoc = &AttackLoc;
        pLoc->Loc.x = x;
        pLoc->Loc.y = y;
        pLoc->Loc.z = z;
        pLoc->pSpace = apSpace;
    }
};

class Actor
{
public:
    uint8_t unk00[0xd0];
    NiPoint3 Pos;
};

class CombatGroup
{
public:
    uint8_t unk00[0x98];
    uint32_t uiSearchCount;

    void NotifyMemberAttacked(Actor* apMember, Actor* apAttacker);
};

void* FUN_140d89690(Actor* apActor, uint64_t* apHandle);
CombatTarget* FUN_14102b6d0(CombatGroup* apGroup, void* apHandle);
void* FUN_14040f1d0(Actor* apActor);
bool FUN_140dab4a0(Actor* apMember, NiPoint3* apPos, float afAngle);
NiPoint3 FUN_141031a00(Actor* apMember, CombatTarget* apTarget, NiPoint3* apPos, bool abInView);
void FUN_14102d720(CombatGroup* apGroup, Actor* apAttacker, BGSWorldLocation* apLoc, int32_t aiType, float afRadius, float afTime);

void CombatGroup::NotifyMemberAttacked(Actor* apMember, Actor* apAttacker)
{
    CombatTarget* pTarget;
    if (apAttacker) {
        uint64_t hActor;
        pTarget = FUN_14102b6d0(this, FUN_140d89690(apAttacker, &hActor));
    } else {
        pTarget = 0;
    }

    if (!apMember || !pTarget)
        return;

    void* pSpace = FUN_14040f1d0(apAttacker);
    bool bInView = FUN_140dab4a0(apMember, &apAttacker->Pos, DAT_145ad76f0);
    pTarget->SetAttackLocation(FUN_141031a00(apMember, pTarget, &apAttacker->Pos, bInView), pSpace);
    pTarget->uiFlags &= ~0x00400000u;

    float* pT = &pTarget->fAttackedTimer;
    float fTimer = *pT;
    if (fTimer >= DAT_143723618)
        fTimer = DAT_143723618;
    *pT = fTimer;

    if (uiSearchCount > 0) {
        FUN_14102d720(this, apAttacker, &pTarget->AttackLoc, 3, DAT_143723d50, DAT_142c4b1f4);
    }
}
}   // namespace f4m_1410291b0

// @f4 0x141029c70
namespace f4m_141029c70 {
// FUN_141029c70: 278 bytes.
// Real name (PC_PDB_2019): CombatGroup::FindTargetNearLocation
// Declaration: Actor* CombatGroup::FindTargetNearLocation(BGSWorldLocation const& arWorldLoc, float afRadius, bool abDetectedOnly) const
// Decorated: ?FindTargetNearLocation@CombatGroup@@QEBAPEAVActor@@AEBVBGSWorldLocation@@M_N@Z
// Locals: sptarget, targetWorldLoc
// src: PC_PDB_2019 0x141029c70

class Actor;
class HandleManager;

class BGSWorldLocation {
public:
    float Point[3];
    void* pSpace;
    float GetDistanceSquared(BGSWorldLocation const& other) const throw();
};

class TESObjectREFR {
public:
    BGSWorldLocation GetWorldLocation() const throw();
};

class Actor : public TESObjectREFR {
};

class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DecRef() throw();
    volatile long m_uiRefCount;
};

static inline void releaseActor(Actor* p) throw()
{
    NiRefObject* rc = (NiRefObject*)((char*)p + 0x20);
    long old = _InterlockedExchangeAdd(&rc->m_uiRefCount, -1);
    if (((old - 1) & 0x3ff) == 0)
        rc->DecRef();
}

static inline void releaseActorReturn(Actor* p) throw()
{
    NiRefObject* rc = (NiRefObject*)((char*)p + 0x20);
    long count = -1;
    count = _InterlockedExchangeAdd(&rc->m_uiRefCount, count);
    count -= 1;
    if ((count & 0x3ff) == 0)
        rc->DecRef();
}

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* m_pSecond;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
};

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

struct CombatTarget {
    ActorPtrHandle hTarget;
    char m_pad0[0xa];
    unsigned char detected;
    char m_pad1[0xc1];
};

struct TargetArray {
    void* data;
    char m_pad[8];
    unsigned int size;
    unsigned int capacity;
};

struct ActorRef {
    Actor* p;
};

class CombatGroup {
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    TargetArray TargetArray;
    Actor* FindTargetNearLocation(BGSWorldLocation const& arWorldLoc,
                                  float afRadius, bool abDetectedOnly) const;
};

Actor* CombatGroup::FindTargetNearLocation(BGSWorldLocation const& arWorldLoc,
                                           float afRadius, bool abDetectedOnly) const
{
    float radiusSquared = afRadius * afRadius;
    unsigned int count = TargetArray.size;
    unsigned int i = 0;
    for (; i < count; ++i)
    {
        CombatTarget& target = ((CombatTarget*)TargetArray.data)[i];
        if (abDetectedOnly && !(target.detected & 1))
            continue;
        ActorPtrHandle handle = target.hTarget;
        NiPointer<Actor> sptarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, sptarget);
        sptarget.m_pSecond = sptarget.m_pObject;
        ActorRef targetRef = { sptarget.m_pObject };
        if (!targetRef.p)
            continue;
        {
            BGSWorldLocation targetWorldLoc = targetRef.p->GetWorldLocation();
            float distanceSquared = arWorldLoc.GetDistanceSquared(targetWorldLoc);
            if (!(distanceSquared >= radiusSquared))
            {
                NiRefObject* rc = (NiRefObject*)((char*)targetRef.p + 0x20);
                long count = -1;
                count = _InterlockedExchangeAdd(&rc->m_uiRefCount, count) - 1;
                if ((count & 0x3ff) == 0)
                    rc->DecRef();
                return sptarget;
            }
        }
        releaseActor(targetRef.p);
    }
    return 0;
}
}   // namespace f4m_141029c70

// @f4 0x141029ec0
namespace f4m_141029ec0 {
// The array the results go into (BSTArray: data at 0x08, size at 0x18).
struct FUN_141029ec0_Results
{
    uint64_t unk00;
    void*    data; // 0x08
    uint64_t unk10;
    uint32_t size; // 0x18
};

// What the search callback needs: the key, the radius and the results.
struct FUN_141029ec0_Search
{
    void*                  key;
    float*                 radius;
    FUN_141029ec0_Results* results;
};

// Reasoned: a spatial index; collects the entries near a key.
struct FUN_141029ec0_Index
{
    void FUN_141035d40(FUN_141029ec0_Search* search, void* filter);
    bool FUN_141029ec0(void* key, float radius, FUN_141029ec0_Results* results, void* filter);
};

bool FUN_141029ec0_Index::FUN_141029ec0(void* key, float radius, FUN_141029ec0_Results* results, void* filter)
{
    if (results->data)
        results->size = 0;
    FUN_141029ec0_Search search = { key, &radius, results };
    FUN_141035d40(&search, filter);
    return results->size != 0;
}
}   // namespace f4m_141029ec0

// @f4 0x141029f20
namespace f4m_141029f20 {
struct Localm38;

struct Localm38
{
	char pad00[0x20];
};

unsigned __int64 FUN_14040bcb0(unsigned __int64, void*);
void FUN_141029d90(unsigned __int64, unsigned __int64, float, unsigned __int64);

void FUN_141029f20(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2)
{
	Localm38 kLocalm38;
	unsigned __int64 r0 = FUN_14040bcb0(auiArg1, &kLocalm38);
	FUN_141029d90(auiArg0, r0, afArg2, auiArg1);
}
}   // namespace f4m_141029f20

// @f4 0x141029f70
namespace f4m_141029f70 {
extern float DAT_142c48d68;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRef() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class NiPoint3 { public: float x, y, z, pad; };
class TESForm;
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
    float GetDistanceSquared(const BGSWorldLocation& arOther) const;
};

class TESObjectREFR {
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject ref;
};

template <class T> class NiPointer {
public:
    T* p;
    T* pCopy;
    NiPointer() : p(0) {}
};

template <unsigned A, unsigned B> class BSUntypedPointerHandle { uint32_t h; };
template <class T, class U> class BSPointerHandle { public: uint32_t h; };
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& h, NiPointer<T>& out);
};

class CombatTarget {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTarget;
    uint8_t pad[0xc4];
    uint16_t usTargetedCount;
    uint8_t pad2[0x6];
};

class CombatGroup {
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    CombatTarget* pTargets;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
    Actor* FindClosestTargetToLocation(const BGSWorldLocation& arWorldLoc, Actor* apIgnoreTarget, bool abOnlyTargeted) const;
};

// src: PC_PDB_2019 0x141029f70
Actor* CombatGroup::FindClosestTargetToLocation(const BGSWorldLocation& arWorldLoc, Actor* apIgnoreTarget, bool abOnlyTargeted) const
{
    Actor* pClosest = 0;
    float fClosest = DAT_142c48d68;
    uint32_t uiCount = uiSize;
    for (uint32_t i = 0; i < uiCount; ++i) {
        CombatTarget* pCur = &pTargets[i];
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTemp = pCur->hTarget;
        NiPointer<Actor> sptarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTemp, sptarget);
        sptarget.pCopy = sptarget.p;
        Actor* pTarget = sptarget.pCopy;
        if (pTarget) {
            if (pTarget != apIgnoreTarget) {
                goto nonequal;
            }
            pTarget->ref.DecRef();
            continue;
        nonequal:
            if (abOnlyTargeted && pCur->usTargetedCount == 0) {
                pTarget->ref.DecRef();
                continue;
            }
            BGSWorldLocation targetWorldLoc = pTarget->GetWorldLocation();
            float fDist = arWorldLoc.GetDistanceSquared(targetWorldLoc);
            if (!(fDist >= fClosest)) {
                fClosest = fDist;
                pClosest = pTarget;
            }
            pTarget->ref.DecRef();
        }
    }
    return pClosest;
}
}   // namespace f4m_141029f70
