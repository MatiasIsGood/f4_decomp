// src/f4staging/f4blk_140840000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140849de0
namespace f4m_140849de0 {
// src: PC_PDB_2019 0x140849de0
class Actor;
template <int BITS, int GEN>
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
    ~NiPointer() {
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
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& out) {
        uint32_t bits = handle.handle.handle;
        if (bits != 0) {
            uint32_t index = bits & 0x1fffff;
            uint32_t gen = bits & 0x3e00000;
            BSHandleEntry& entry = DAT_1438cd030[index];
            T* ptr = static_cast<T*>(entry.object);
            out = ptr;
            uint32_t entryBits = entry.handle;
            if ((entryBits & 0x4000000) == 0 || (entryBits & 0x3e00000) != gen ||
                (static_cast<uint32_t>(out.m_pObject->uiRefCount) >> 11) != index) {
                out = 0;
            }
        } else {
            out = 0;
        }
        return out.m_pObject != 0;
    }
};

class ActorForm { public: virtual ~ActorForm(); char state[24]; };
class Actor : public ActorForm, public BSHandleRefObject {};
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
    ~CombatHandlePtr() {}

    T* const& GetPtr() const { return pObject; }
    operator T*() const { return GetPtr(); }
    T* operator->() const { return GetPtr(); }
};

class CombatController {
public:
    char state[0x68];
    ActorHandle attackerHandle;
    char targetState[0x178-0x6c];
    Actor* cachedAttacker;
    ActorHandle GetAttackerHandle() const { return attackerHandle; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(cachedAttacker,GetAttackerHandle()); }
};
class CombatBehaviorController { public: char state[0x68]; CombatController* controller; };
class CombatBehaviorThread { public: char state[0x148]; unsigned status; char threadState[12]; CombatBehaviorController* behavior; };
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
class CombatPath { public: void Stop(); };
class CombatNonSupportContactEvent;
class CombatBehaviorAccessors { public: static void Fail(); };
bool FUN_140853510(Actor*);
class CombatBehaviorWithdraw {
    char behaviorState[16];
    CombatPath* path;
public:
    void ProcessEvent(const CombatNonSupportContactEvent&);
};
void CombatBehaviorWithdraw::ProcessEvent(const CombatNonSupportContactEvent&) {
    CombatHandlePtr<Actor> attacker(DAT_146a8c8f0->behavior->controller->GetAttacker());
    if (attacker && path && FUN_140853510(attacker)) {
        path->Stop();
        if (DAT_146a8c8f0->status != 1) CombatBehaviorAccessors::Fail();
    }
}
}   // namespace f4m_140849de0
