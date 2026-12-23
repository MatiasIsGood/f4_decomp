// src/f4staging/f4blk_140db0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x140db0950
namespace f4m_140db0950 {
class Actor;
class TESBoundObject;
class TESObjectREFR;

class CombatController {
public:
    void ActivatedReference(TESObjectREFR* reference, TESBoundObject* object, int count, bool crime);
};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    bool IsInteractionTarget(const TESObjectREFR* reference) const;

    long DecRefCount() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object) {
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}
    ~BSTSmartPointer() {
        RefCount::Release(object);
    }

    T* operator->() const { return object; }

private:
    T* object;
};

class TESObjectREFR {
public:
    enum FormType : uint8_t { kActorReference = 0x41 };
    bool GetInteraction(BSTSmartPointer<RefrInteraction>& interaction) const;

    uint8_t formFields[0x1A];
    FormType formType;
    uint8_t referenceFields[0x30D];
};

class Actor : public TESObjectREFR {
public:
    void ActivatedReference(TESObjectREFR* reference, TESBoundObject* object, int count, bool crime);
    bool IsOnMount() const;
    bool InitiateDismountPackage();
    void InitiateClearMountPosition();
    bool SeatAvailableOnMount(const Actor* mount) const;
    bool InitiateMountPackage(Actor* mount);

private:
    CombatController* combatController;
    uint8_t actorFields[0x10C];
    enum MountStateShift { kIsMount = 1, kHasRider = 2 };
    bool HasMountState(MountStateShift state) const { return (mountFlags >> state) & 1; }
    uint32_t mountFlags;
};

class PlayerCharacter : public Actor {
public:
    void StartCommandHealTarget(Actor& target);
};

namespace ActorUtils {
bool PlayerCanCommandHealTarget(const Actor& target);
}

extern Actor* DAT_1459d6fd0;  // Player reference
extern PlayerCharacter* DAT_145aa4388;  // Player character singleton

// src: PC_PDB_2019 0x140db0950
void Actor::ActivatedReference(TESObjectREFR* reference, TESBoundObject* object, int count, bool crime) {
    if (combatController)
        combatController->ActivatedReference(reference, object, count, crime);

    Actor* target = reference->formType == kActorReference ? static_cast<Actor*>(reference) : nullptr;
    if (target) {
        if (target->HasMountState(kIsMount) && !HasMountState(kIsMount)) {
            BSTSmartPointer<RefrInteraction> interaction;
            if (IsOnMount() && GetInteraction(interaction) && interaction->IsInteractionTarget(target)) {
                if (target->HasMountState(kHasRider))
                    InitiateDismountPackage();
                else
                    target->InitiateClearMountPosition();
            } else if (SeatAvailableOnMount(target)) {
                InitiateMountPackage(target);
            }
        } else if (this == DAT_1459d6fd0 && ActorUtils::PlayerCanCommandHealTarget(*target)) {
            DAT_145aa4388->StartCommandHealTarget(*target);
        }
    }
}
}   // namespace f4m_140db0950

// @f4 0x140db0fc0
namespace f4m_140db0fc0 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}


class TESObjectCELL;
class TESWorldSpace;

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) {
        if (rhs.pPtr) _InterlockedIncrement(&rhs.pPtr->iRefCount);
    }
    ~BSTSmartPointer() {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0) delete p;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual int QType() const;
    long iRefCount;
};

class PathingCell : public BSPathingCell {
public:
    static int FUN_1407761b0();
    static int GetType() { return FUN_1407761b0(); }
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetCell() const;
};

class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& rhs);
    ~BSPathingLocation();
    const BSTSmartPointer<BSPathingCell>& FUN_142489a50() const;
    const BSTSmartPointer<BSPathingCell>& GetCell() const { return FUN_142489a50(); }

    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class MovementMessage {
public:
    virtual ~MovementMessage();
    void* pad08;
};

class MovementMessageWarpToLocation : public MovementMessage {
public:
    BSPathingLocation Location;
    NiPoint3 EulerAngles;
};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    long iRefCount;
};

struct InteractionIterator {
    BSTSmartPointer<RefrInteraction>* pItem[1];
    InteractionIterator(BSTSmartPointer<RefrInteraction>* p) { pItem[0] = p; }
    BSTSmartPointer<RefrInteraction>& operator*() const { return *pItem[0]; }
    InteractionIterator& operator++() { ++pItem[0]; return *this; }
    bool operator!=(const InteractionIterator& rhs) const { return pItem[0] != rhs.pItem[0]; }
};

struct InteractionArray {
    BSTSmartPointer<RefrInteraction>* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
    InteractionIterator begin() { return InteractionIterator(!size ? 0 : data); }
    InteractionIterator end() { return InteractionIterator(!size ? 0 : data + size); }
};

class ExtraInteraction {
public:
    void* vtbl;
    void* pNext;
    void* pad10;
    InteractionArray Interactions;
};

extern BSSpinLock DAT_1458d0658;

struct ActorPackage {
    char pad[0xc0];
    int eType;
};

class AIProcess {
public:
    ActorPackage* FUN_140e72bb0() const;
    ActorPackage* GetRunOncePackage() const { return FUN_140e72bb0(); }
};

class TESObjectREFR {
public:
    ExtraInteraction* GetInteractionExtra() const;
    template <class F>
    __forceinline void ForEachRefrInteraction(F f) const {
        ExtraInteraction* pExtra = GetInteractionExtra();
        if (pExtra) {
            BSAutoLock<BSSpinLock> lock(DAT_1458d0658);
            for (auto& spInteraction : pExtra->Interactions) {
                if (f(spInteraction) != BSContainer::kContinue) break;
            }
        }
    }
};

class Actor;

struct Lambda_FUN_140dcce40 {
    BSPathingLocation* pDest;
    const MovementMessageWarpToLocation* pWarp;
    PathingCell** ppCell;
    Lambda_FUN_140dcce40(BSPathingLocation& d, const MovementMessageWarpToLocation& w, PathingCell*& c) : pDest(&d), pWarp(&w), ppCell(&c) {}
    BSContainer::ForEachResult operator()(BSTSmartPointer<RefrInteraction> spInteraction) const;
};

class Actor : public TESObjectREFR {
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;

    BSContainer::ForEachResult OnWarpActor(const MovementMessageWarpToLocation& arWarpToLocation);
    void WarpTo(const NiPoint3& arPos, float afZ, float afX, TESObjectCELL* apCell, TESWorldSpace* apWorld, bool a, bool b, bool c);
    void WarpFollowers(const NiPoint3& arPos, float afZ, float afX, TESObjectCELL* apCell, TESWorldSpace* apWorld, bool a, bool b);
    bool IsBeingRidden() const;
};

BSContainer::ForEachResult Actor::OnWarpActor(const MovementMessageWarpToLocation& arWarpToLocation)
{
    ActorPackage* pPackage = pCurrentProcess->GetRunOncePackage();
    if (pPackage && pPackage->eType == 0x31) return BSContainer::kContinue;

    BSPathingLocation dest(arWarpToLocation.Location);
    BSTSmartPointer<BSPathingCell> spCell(dest.GetCell());
    if (spCell && spCell->QType() == PathingCell::FUN_1407761b0()) {
        PathingCell* ppathingCell = static_cast<PathingCell*>(spCell.pPtr);
        WarpTo(dest.Location, arWarpToLocation.EulerAngles.z, arWarpToLocation.EulerAngles.x, ppathingCell->GetCell(), ppathingCell->GetWorldSpace(), false, false, false);
        if (IsBeingRidden()) {
            ForEachRefrInteraction(Lambda_FUN_140dcce40(dest, arWarpToLocation, ppathingCell));
        }
        WarpFollowers(dest.Location, arWarpToLocation.EulerAngles.z, arWarpToLocation.EulerAngles.x, ppathingCell->GetCell(), ppathingCell->GetWorldSpace(), false, false);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140db0fc0
