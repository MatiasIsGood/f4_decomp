// src/f4staging/f4blk_140e00000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e014e0
namespace f4m_140e014e0 {
class TESObjectWEAP;
class BGSAttackData;
class Actor;
template <class T> class BGSObjectInstanceT;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t GetHandleEntryIndex() const { return static_cast<uint32_t>(refCount) >> 11; }

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESForm {
public:
    virtual ~TESForm();
    enum { kActorReference = 0x41 };
    bool IsActorReference() const { return formType == kActorReference; }

protected:
    struct VTable {
        void* precedingIsInCombat[0x7f0 / sizeof(void*)];
        bool (*isInCombat)(const Actor*);
    };
    const VTable& GetVTable() const { return **reinterpret_cast<const VTable* const*>(this); }

private:
    uint8_t precedingFormType[0x1a - sizeof(void*)];
    uint8_t formType;
    uint8_t remainingFormData[5];
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    uint32_t Age() const { return value & (((1u << AgeBits) - 1) << IndexBits); }
    bool IsNull() const { return value == 0; }

private:
    uint32_t value;
};
template <class T> class NiPointer;

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    NiPointer<T> get() const;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    NiPointer(NiPointer&& other) : ptr(other.ptr) { other.ptr = nullptr; }
    NiPointer& operator=(T* object) {
        if (ptr != object) {
            if (object)
                object->IncRefCount();
            T* previous = ptr;
            ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != nullptr; }

private:
    T* ptr;
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const {
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

class TESObjectREFR;

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetForcedTarget();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
protected:
    uint8_t precedingExtraList[0x100 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    ExtraDataList* extraList;
};

struct HandleEntry {
    uint32_t flags;
    BSHandleRefObject* object;
};
extern const HandleEntry DAT_1438cd030[];

template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle,
                                                                        NiPointer<T>& result) {
    if (handle.IsNull()) {
        result = nullptr;
    } else {
        const HandleEntry& entry = DAT_1438cd030[handle.Index()];
        result = static_cast<T*>(entry.object);
        if (!(entry.flags & (1u << 26)) || (entry.flags & (31u << 21)) != handle.Age() ||
            result->GetHandleEntryIndex() != handle.Index()) {
            result = nullptr;
        }
    }
    return result.get() != nullptr;
}

class AIProcess {
public:
    const NiPointer<BGSAttackData>& GetAttackData();
};
class Actor : public TESObjectREFR {
public:
    Actor* FindMeleeTarget(const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    float GetAttackReach(const BGSObjectInstanceT<TESObjectWEAP>& weapon) const;

private:
    bool IsInCombat() const { return GetVTable().isInCombat(this); }

    uint8_t precedingCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
};

namespace ActorUtils {
Actor* GetSynchronizedAnimationPartner(Actor& actor);
}

class CombatUtilities {
public:
    static Actor* GetFacingTarget(Actor* actor, float reach, BGSAttackData* attackData);
};

extern const NiPointer<BGSAttackData> DAT_145a01740;

// src: PC_PDB_2019 0x140e014e0
Actor* Actor::FindMeleeTarget(const BGSObjectInstanceT<TESObjectWEAP>& weapon) {
    const NiPointer<TESObjectREFR>& forcedTarget = extraList->GetForcedTarget().get();
    Actor* target = !IsInCombat() && forcedTarget
                        ? (forcedTarget->IsActorReference() ? static_cast<Actor*>(forcedTarget.get()) : nullptr)
                        : ActorUtils::GetSynchronizedAnimationPartner(*this);
    if (!target) {
        BGSAttackData* attackData = (currentProcess ? currentProcess->GetAttackData() : DAT_145a01740).get();
        target = CombatUtilities::GetFacingTarget(this, GetAttackReach(weapon), attackData);
    }
    return target;
}
}   // namespace f4m_140e014e0
