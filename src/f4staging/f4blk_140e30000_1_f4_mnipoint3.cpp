// src/f4staging/f4blk_140e30000_1_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140e310d0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140e310d0 {
#define NIPOINT3_SPECIAL_MEMBERS

class Actor;
class BGSKeyword;
class BSPathingAvoidNodeArray;
class HandleManager;
class TESObjectCELL;
class TESWorldSpace;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);
    TESWorldSpace* GetWorldspace();

    char precedingParentCell[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    NiPoint3 angle;
    uint32_t referenceFlags;
    NiPoint3 location;
    char followingLocation[0x110 - 0xdc];
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

struct PathingRequestFlags {
    unsigned char pathFlags[3];
    unsigned char useExactGoal : 1;
    unsigned char allowPartialPath : 1;
};

class BSPathingRequest {
public:
    virtual void Destroy(unsigned int flags);

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            Destroy(1);
    }

    long refCount;
    char precedingFlags[0x80 - 0x0c];
    PathingRequestFlags flags;
};

class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();

    static __forceinline void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

private:
    char followingFlags[0x140 - sizeof(BSPathingRequest)];
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* object) : ptr(object) { Acquire(); }
    ~BSTSmartPointer()
    {
        if (ptr)
            ptr->DecRef();
    }

    T* operator->() const { return ptr; }
    T* get() const { return ptr; }

private:
    void Acquire()
    {
        if (ptr)
            ptr->IncRef();
    }

    T* ptr;
};

typedef BSTSmartPointer<BSPathingRequest> PathRequestPtr;

class Actor : public TESObjectREFR {
public:
    TESObjectCELL* GetEditorLocationInteriorCell();
    TESWorldSpace* GetEditorLocationWorld();
    bool IsImmobile() const;
    void BuildRequest(const PathRequestPtr& request, const NiPoint3& point,
                      TESObjectCELL* cell, TESWorldSpace* world, float radius,
                      BSPathingAvoidNodeArray* avoid, bool useAvoid);
    void BuildRequest(const PathRequestPtr& request, TESObjectREFR* target, float radius)
    {
        TESObjectCELL* cell = target->pParentCell;
        BuildRequest(request, target->location, cell, target->GetWorldspace(), radius, 0, false);
    }
    bool SetPathfindingGoal(const PathRequestPtr& request);

    char precedingEditorLocation[0x2d8 - 0x110];
    NiPoint3 EditorLocCoord;
};

enum PACK_LOC_TYPE {
    kNearSelf = 2,
    kAtEditorLocation = 3,
    kLinkedReference = 6
};

class PackageLocation {
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetLocReference() const;
};

class PackageTarget {
public:
    int GetTargValue() const;
};

class TESPackage {
public:
    unsigned int GetLocationRadius(Actor* actor);

    char precedingLocation[0x38];
    PackageLocation* pLocation;
    PackageTarget* pTarget;
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual void Slot10();
    virtual float GetRadius() const;
};

class GuardActorPackageData {
public:
    enum GUARD_STATE {
        kTraveling = 1
    };

    char precedingState[8];
    GUARD_STATE eState;
    char precedingWarnFromLoc[0x38 - 0x0c];
    const IAIWorldLocation* pWarnFromLoc;
};

struct ActorPackage {
    char precedingPackage[8];
    TESPackage* pPackage;
    char followingPackage[0x20];
};

class AIProcess {
    void ProcessGuardStartTravelToLocation(Actor* apActor, GuardActorPackageData* apData);

    char precedingCurrentPackage[0x18];
    ActorPackage CurrentPackage;
    char precedingTarget[0xbc - 0x48];
    BSPointerHandle<TESObjectREFR> hTarget;
    BSPointerHandle<TESObjectREFR> hGenericLocation;
};

extern "C" TESPackage* FUN_140e72bb0(AIProcess* process);
extern "C" const float DAT_142c6756c;
extern "C" const float DAT_142c4b1a0;
extern "C" const float DAT_142c494e8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

inline void CopyPosition(NiPoint3& destination, const NiPoint3& source)
{
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
}

// src: PC_PDB_2019 0x140e310d0
void AIProcess::ProcessGuardStartTravelToLocation(Actor* apActor, GuardActorPackageData* apData)
{
    NiPoint3 location;
    TESObjectREFR* target = 0;
    TESObjectCELL* cell = static_cast<TESObjectCELL*>(static_cast<void*>(target));
    TESWorldSpace* world = 0;
    float radius;

    TESPackage* package = FUN_140e72bb0(this);
    if (!package)
        package = CurrentPackage.pPackage;

    const IAIWorldLocation* warnFrom = apData->pWarnFromLoc;
    if (warnFrom) {
        CopyPosition(location, warnFrom->GetPosition());
        cell = warnFrom->GetCell();
        world = warnFrom->GetWorldSpace();
        radius = warnFrom->GetRadius();
    } else {
        PackageLocation* packageLocation = package->pLocation;
        PackageTarget* packageTarget = package->pTarget;
        if (packageLocation && packageLocation->GetLocType() == kAtEditorLocation) {
            location = NiPoint3(apActor->EditorLocCoord.x, apActor->EditorLocCoord.y, apActor->EditorLocCoord.z);
            cell = apActor->GetEditorLocationInteriorCell();
            world = apActor->GetEditorLocationWorld();
        } else {
            if (packageLocation) {
                if (packageLocation->GetLocType() == kNearSelf) {
                    target = apActor;
                } else if (packageLocation->GetLocType() == kLinkedReference) {
                    target = apActor->GetLinkedRef(0);
                } else {
                    NiPointer<TESObjectREFR> spgenericloc;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hGenericLocation, spgenericloc);
                    target = packageLocation->GetLocReference();
                    TESObjectREFR* genericLocation = spgenericloc.get();
                    if (!target && !FUN_140e72bb0(this))
                        target = genericLocation;
                }
            }

            if (!target) {
                NiPointer<TESObjectREFR> sptarget;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
                target = sptarget.get();
            }
        }

        if (packageLocation) {
            radius = static_cast<float>(package->GetLocationRadius(apActor));
        } else if (packageTarget) {
            radius = static_cast<float>(packageTarget->GetTargValue());
        } else {
            radius = DAT_142c6756c;
        }
    }

    radius *= DAT_142c4b1a0;
    radius = radius > DAT_142c494e8 ? radius : DAT_142c494e8;
    if (!apActor->IsImmobile()) {
        if (target) {
            MemoryContextScope context(0x4a);
            BSTSmartPointer<PathingRequest> request(new PathingRequest);
            apActor->BuildRequest(request.get(), target, radius);
            PathingRequestFlags& rFlags = request->flags;
            rFlags.useExactGoal = false;
            rFlags.allowPartialPath = true;
            apActor->SetPathfindingGoal(request.get());
            apData->eState = GuardActorPackageData::kTraveling;
        } else if (cell || world) {
            MemoryContextScope context(0x4a);
            BSTSmartPointer<PathingRequest> request(new PathingRequest);
            apActor->BuildRequest(request.get(), location, cell, world, radius, 0, false);
            PathingRequestFlags& rFlags = request->flags;
            rFlags.useExactGoal = false;
            rFlags.allowPartialPath = true;
            apActor->SetPathfindingGoal(request.get());
            apData->eState = GuardActorPackageData::kTraveling;
        }
    } else {
        apData->eState = GuardActorPackageData::kTraveling;
    }
}
}   // namespace f4m_140e310d0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
