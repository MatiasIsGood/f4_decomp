// src/f4staging/f4blk_140d90000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d93bf0
namespace f4m_140d93bf0 {
class Actor;
class TESIdleForm;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : object(nullptr) {}
    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& result);

inline TESObjectREFR* ResolveTarget(const ObjectRefHandle& handle) {
    SmartPtr_14000ac90 result;
    ResolveHandle_14000ac90(&handle.value, result);
    return result.object;
}

enum DEFAULT_OBJECT { kDefaultListenIdle = 0x54 };

class BGSIdleCollection;

class AIProcess {
public:
    enum HEAD_TRACK_TYPE { kHeadTrackDialogueListen = 1 };

    void SetPickNewIdle(bool pickNewIdle);
    ObjectRefHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE type) const;
    bool SetupSpecialIdle(Actor& actor, DEFAULT_OBJECT idleType, TESIdleForm* idle, bool force, TESObjectREFR* target);
};

class TESPackage {
public:
    char packageData[0x48];
    BGSIdleCollection* pIdleCollection;
};

extern "C" TESPackage* FUN_140e2a710(const AIProcess* process);

class Actor {
public:
    void PlayListenIdle(TESIdleForm* idle);

private:
    char actorData[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d93bf0
void Actor::PlayListenIdle(TESIdleForm* idle) {
    bool useDefaultIdle = true;
    if (pCurrentProcess) {
        const TESPackage* package = FUN_140e2a710(pCurrentProcess);
        if (package && package->pIdleCollection)
            useDefaultIdle = false;
        if (idle || useDefaultIdle) {
            pCurrentProcess->SetPickNewIdle(true);
            TESObjectREFR* const target =
                ResolveTarget(pCurrentProcess->GetCurrentHeadTrackTarget(AIProcess::kHeadTrackDialogueListen));
            pCurrentProcess->SetupSpecialIdle(*this, kDefaultListenIdle, idle, true, target);
            if (target)
                target->DecRefCount();
        }
    }
}
}   // namespace f4m_140d93bf0
