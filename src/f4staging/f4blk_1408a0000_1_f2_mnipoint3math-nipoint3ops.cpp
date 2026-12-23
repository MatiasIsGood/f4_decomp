// src/f4staging/f4blk_1408a0000_1_f2_mnipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1408a1450
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1408a1450 {
// src: PC_PDB_2019 0x1408a1450
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
class Actor;
class TESWorldSpace;
class Pathing;
extern Pathing* DAT_1458cd038;
template<int BITS, int GEN>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : handle(rhs.handle) {}
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;

    bool IsValid() const { return handle.handle != 0; }
};

typedef BSPointerHandle<Actor> ActorHandle;
extern const ActorHandle DAT_1438cce04;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() {
        _InterlockedIncrement(&uiRefCount);
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

struct BSHandleEntry {
    uint32_t handle;
    uint32_t pad04;
    BSHandleRefObject* object;
};

extern BSHandleEntry DAT_1438cd030[];

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* ptr) {
        if (m_pObject != ptr) {
            if (ptr) {
                ptr->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = ptr;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
struct CombatHandlePtrProxy {
    T* pObject;
    ActorHandle handle;

    CombatHandlePtrProxy(T* cached, const ActorHandle& fallback)
        : pObject(cached)
        , handle(cached ? DAT_1438cce04 : fallback) {}
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& out);
};

static __forceinline float UnitizeGetLengthCustom(NiPoint3& v) {
    float fSq = v.x * v.x;
    fSq += v.y * v.y;
    fSq += v.z * v.z;
    float fLen = sqrtf(fSq);
    if (fLen > 1e-06f) {
        float fRecip = 1.0f / fLen;
        v.x *= fRecip;
        v.y *= fRecip;
        v.z *= fRecip;
        return fLen;
    }
    v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
    return 0.0f;
}
static __forceinline float SqrLength(const NiPoint3& a) {
    return a.x * a.x + a.y * a.y + a.z * a.z;
}
class TESObjectREFR {
public:
    TESWorldSpace* GetWorldspace();

    uint64_t unk00[4];
    BSHandleRefObject refCount; // +0x20 (size 0x10)
    uint64_t unk30[20];
    NiPoint3 location; // +0xd0
    uint64_t unkE0[10];
    uint32_t actorStateFlags; // +0x130
};

class Actor : public TESObjectREFR {
public:
    float GetFlightRadius() const;

    void IncRefCount() {
        refCount.IncRefCount();
    }
    void DecRefCount() {
        refCount.DecRefCount();
    }
};

template <class T>
class CombatHandlePtr {
public:
    NiPointer<T> spObject;
    T* pObject;

    CombatHandlePtr(const CombatHandlePtrProxy<T>& proxy) : spObject() {
        if (proxy.handle.IsValid()) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(proxy.handle, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = proxy.pObject;
        }
    }
    void Release() { spObject.Release(); }

    T* const& GetPtr() const { return pObject; }
    operator T*() const { return GetPtr(); }
    T* operator->() const { return GetPtr(); }
};

class BSPathingLocation {
public:
    void FUN_142489110(const NiPoint3&, const BSPathingLocation&);
    void FUN_1424891c0();
    BSPathingLocation& operator=(const BSPathingLocation& rhs);

    NiPoint3 location;
    uint32_t pad0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t flags; // +0x2b
    uint32_t pad2C;
};

class Pathing {
public:
    BSPathingLocation MakePathingLocation(const Actor* actor);
};

class CombatArea {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool CheckStraightLine(const NiPoint3&, NiPoint3&);
};
class CombatCluster {
public:
    bool CheckStraightLine(const NiPoint3&, NiPoint3&) const;
};
class CombatGroup {
public:
    const CombatCluster* GetMemberCluster(Actor&) const;
};
class CombatUtilities {
public:
    static bool CheckStraightPath(TESObjectREFR*, const NiPoint3&, NiPoint3&, float, float);
};
class BSPathing {
public:
    bool GetNavMeshZForLocation(BSPathingLocation&, float&);
};
extern BSPathing* DAT_1458ceb18;
extern unsigned DAT_143724440;
extern float DAT_143724428;
extern const float DAT_142c4b190;
template<class T> class CombatFlagsT {
public:
    T flags[1];
};
class CombatController {
public:
    uint64_t eventSource[8];
    CombatGroup* group;
    void* state;
    void* inventory;
    void* blackboard;
    void* behavior;
    ActorHandle attacker;
    ActorHandle target;
    uint64_t combatStateAndControllers[17];
    CombatArea* activeArea;
    uint64_t targetSelectionAndCache[15];
    Actor* cachedAttacker;
    ActorHandle GetAttackerHandle() const { return attacker; }
    bool CheckLocation(const NiPoint3&, float, CombatFlagsT<int>) const;
    bool CheckStraightPath(NiPoint3&, float, float, CombatFlagsT<int>) const;
};
bool CombatController::CheckStraightPath(NiPoint3& location, float speed, float minimum, CombatFlagsT<int> flags) const {
    CombatHandlePtr<Actor> actor(CombatHandlePtrProxy<Actor>(cachedAttacker, GetAttackerHandle()));
    bool success;
    const NiPoint3& start = actor->location;
    if (activeArea && !activeArea->CheckStraightLine(start, location)) {
        if (minimum < 0 || SqrLength(start - location) < minimum * minimum) {
            success = false;
            goto finished;
        }
    }
    if ((static_cast<unsigned char>(unsigned(flags.flags[0]) >> 5) & 1) != 0) {
        const CombatCluster* cluster = group->GetMemberCluster(*actor);
        if (cluster && !cluster->CheckStraightLine(start, location)) {
            if (minimum < 0 || SqrLength(start - location) < minimum * minimum) {
                success = false;
                goto finished;
            }
        }
    }
    success = CombatUtilities::CheckStraightPath(actor, start, location, speed, minimum);
    if (success && flags.flags[0]) {
        NiPoint3 direction = location - start;
        float length = UnitizeGetLengthCustom(direction);
        const bool reverse = (flags.flags[0] & (int)0x80000000) != 0;
        if (!reverse && CheckLocation(location, length / speed, flags)) {
            success = true;
            goto finished;
        }
        success = false;
        float range = length - minimum;
        unsigned count = unsigned(range / DAT_143724428) + (minimum > 0);
        count = count > DAT_143724440 ? DAT_143724440 : count < 1 ? 1 : count;
        float step = range / (count + (minimum <= 0));
        count += reverse != false;
        BSPathingLocation origin = DAT_1458cd038->MakePathingLocation(actor);
        NiPoint3 current = reverse ? start : location;
        for (unsigned i = 0; i < count && !success; ++i) {
            unsigned index = reverse ? count - i - 1 : i + 1;
            float distance = length - index * step;
            current.x = start.x + distance * direction.x;
            current.y = start.y + distance * direction.y;
            BSPathingLocation candidate;
            if (actor.GetPtr() != (Actor*)2) candidate.FUN_142489110(current, origin); else candidate.FUN_142489110(current, origin);
            bool bNav = (actor.GetPtr() != (Actor*)1) ? DAT_1458ceb18->GetNavMeshZForLocation(candidate, current.z) : DAT_1458ceb18->GetNavMeshZForLocation(candidate, current.z);
            if (bNav && CheckLocation(current, distance / speed, flags)) {
                location = current;
                success = true;
            }
            candidate.FUN_1424891c0();
        }
        origin.FUN_1424891c0();
    }
finished:
    actor.Release();
    return success;
}
}   // namespace f4m_1408a1450
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
