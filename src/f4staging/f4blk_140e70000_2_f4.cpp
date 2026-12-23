// src/f4staging/f4blk_140e70000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e72e30
namespace f4m_140e72e30 {
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr)
    {
        ptr->IncRef();
    }
    template <class T>
    static void Release(T* ptr)
    {
        if (ptr->DecRef() == 0) {
            delete ptr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer()
    {
        if (ptr) {
            RefManager::Release(ptr);
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* newPtr = rhs.ptr;
        T* oldPtr = ptr;
        if (newPtr != oldPtr) {
            if (newPtr) {
                RefManager::Acquire(newPtr);
            }
            ptr = newPtr;
            if (oldPtr) {
                RefManager::Release(oldPtr);
            }
        }
        return *this;
    }
    T* get() const { return ptr; }

    T* ptr;
};

class bhkRagdollPenetrationUtil
{
public:
    virtual ~bhkRagdollPenetrationUtil();

    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }

    volatile long refCount;  // 08
};

class MiddleHighProcessData
{
public:
    char pad000[0x3E8];
    BSTSmartPointer<bhkRagdollPenetrationUtil> spRagdollPenetrationUtil;  // 3E8
};

class AIProcess
{
public:
    bool GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil>& util) const;

    char pad00[0x8];
    MiddleHighProcessData* middleHigh;  // 08
};

// src: PC_PDB_2019 0x140e72e30
bool AIProcess::GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil>& util) const
{
    BSTSmartPointer<bhkRagdollPenetrationUtil> nullUtil;
    util = middleHigh ? middleHigh->spRagdollPenetrationUtil : nullUtil;
    return util.get() != nullptr;
}
}   // namespace f4m_140e72e30

// @f4 0x140e72ed0
namespace f4m_140e72ed0 {
class AIProcess;
class Actor;
class BGSDefaultObjectManager;
class BGSKeyword;
class ExtraDataList;
class NiPoint3;
class TES;
class TESFurniture;
class TESIdleForm;
class TESObjectCELL;
class TESObjectREFR;
class TESPackage;
struct SubgraphIdentifier;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    void Delete() throw() { DeleteThis(); }
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            Delete();
    }
};

class NiAVObject;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { handle = o.handle; }
    bool operator==(const BSPointerHandle& o) const { return handle == o.handle; }
};

class TESForm {
public:
    virtual ~TESForm();
    char formData[0x18];
};
class NiAVObject {
public:
    char properties[0x6c];
    float scale;
};
class NiPoint3 { public: float x, y, z; };
class KeywordBase {
public:
    virtual ~KeywordBase();
    bool Has(const BGSKeyword* k) const { return HasKeyword(k, 0); }
    virtual bool HasKeyword(const BGSKeyword*, unsigned int) const;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
class TESFurniture { public: char formData[0x17c]; unsigned iFurnFlags; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char graphData[0x20];
    KeywordBase keywords;
    char referenceState[0x60];
    TESObjectCELL* pParentCell;
    char transform[0x20];
    TESFurniture* objectReference;
    char refData[0x18];
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    NiAVObject* Get3D() const { return (*(NiAVObject* (***)(const TESObjectREFR*))this)[0x8c](this); }
    ActorHandle GetMarkerUser(unsigned int, bool) const;
};
class ActorState {
public:
    void** table;
    unsigned movement, weapon;
    int sitSleepState() const { return reinterpret_cast<int (*)(const ActorState*)>(table[0x24])(this); }
};
class Actor : public TESObjectREFR {
public:
    char magicTarget[0x18];
    ActorState state;
    void draw(bool value) { (*(void (***)(Actor*,bool))this)[0xc9](this,value); }
    bool AddChange(unsigned flag) { return (*(bool (***)(Actor*,unsigned))this)[13](this,flag); }
};
template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    NiPointer(const NiPointer& o) throw() : ptr(o.ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    void Set(T* value) throw()
    {
        T* old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->DecRefCount();
        }
    }
};

// One slot of the handle manager's table.
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    // Resolves a handle; a stale handle is cleared.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = DAT_1438cd030[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
                aHandle.handle = 0;
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.ptr != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = DAT_1438cd030[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.ptr != 0;
    }
};

class MarkerUserPointer : public NiPointer<Actor> {
public:
    MarkerUserPointer(const ActorHandle& handle) {
        BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer(handle, *this);
    }
};
class TESPackage { public: char info[0x24]; unsigned char type; };
class GraphContainer { public: char data[0x20]; };
struct SubgraphIdentifier { unsigned graph, index; };
struct MiddleHighProcessData {
    char state[0xdc];
    NiPoint3 FurniturePathPoint;
    char animState[0x2b8-0xe8];
    GraphContainer* SubGraphHandleA;
    char furnitureState[0x3a4-0x2c0];
    RefHandle hCurrentFurniture;
    char handles[0x18];
    TESIdleForm* pFurnitureIdle;
    char animation[0x50];
    float fFurnitureAngle;
    char locations[0x54];
    SubgraphIdentifier CurrentFurnitureSubgraphID;
    unsigned iCurrentFurnitureMarkerId;
};
class AIProcess {
public:
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    char packageState[0xb0];
    RefHandle hGenericLocation;
    bool SitOrSleep(Actor& arActor);
};
class BGSDefaultObjectManager {
public:
    char objects[0x8a8];
    BGSKeyword* scaleKeyword;
};
extern RefHandle DAT_1438cce04;
extern TES* DAT_145aa4288;
extern Actor* DAT_1459d6fd0;
extern bool FUN_140e3c440(const AIProcess*);
extern class TESPackage * FUN_140e2a710(AIProcess *self);
extern bool FUN_14047c9d0(TESObjectREFR const *self);
extern bool FUN_140e2adb0(AIProcess const *self);
extern bool FUN_140dff2b0(Actor const *self);
extern void FUN_140d977b0(Actor *self, bool abHide);
extern bool FUN_140e753d0(AIProcess const *self, bool bCheckOccupied);
extern void FUN_140d72510(Actor *self);
extern void FUN_140e749c0(AIProcess *self, class Actor * apActor, int aeState);
extern void FUN_140f91f80(void * arFirstContainer, void * arSecondContainer);
extern void FUN_140f91ee0(class Actor const & arActorC, void * arSubGraphHandleA, bool abShouldPerformRelinkC);
extern bool FUN_14047bec0(TESObjectREFR *self, unsigned int aiMarkerIndex, class Actor & arActor, bool abVal, bool abIgnoreReservations);
extern void FUN_140daeec0(Actor *self);
extern int FUN_1400f8b00(TES *self, class TESObjectCELL const * apCell, class NiPoint3 * apPos);
extern bool FUN_140f91e50(class Actor const & arActorC, void * arSubGraphHandleAC, void * arePriorityC);
extern bool FUN_140e85680(class AIProcess & arProcess, class Actor & arActor, class TESObjectREFR const & arFurnitureRef, class NiPoint3 const & arEntryPoint, float afEntryHeading, class TESIdleForm const * apFurnitureIdle, struct SubgraphIdentifier const & arSubGraphID);
extern bool FUN_14047c9a0(TESObjectREFR const *self);
extern bool FUN_1403151f0(TESFurniture const *self, class TESObjectREFR const * apRef);
extern void FUN_1412c0e20(class TESObjectREFR * apFurniture);
extern class BGSDefaultObjectManager & FUN_14006b2a0();
extern void FUN_140d79d70(Actor *self, float afNewScale);
extern void FUN_1400872f0(ExtraDataList *self, float af3DScale, float afRefScale);
extern class BGSKeyword * FUN_1401e29d0();
extern void FUN_1409cce80(class Actor & arWearer, class TESObjectREFR & arArmorFurniture, bool abInstant);

// src: PC_PDB_2019 0x140e72ed0
bool AIProcess::SitOrSleep(Actor& arActor) {
    if (pMiddleHigh && !FUN_140e3c440(this)) {
        TESPackage* package = FUN_140e2a710(this);
        NiPointer<TESObjectREFR> spcurrentFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
        TESObjectREFR* furniture = spcurrentFurniture.ptr;
        if (!furniture || (!furniture->Get3D() && !FUN_14047c9d0(furniture) && (!package || package->type != 0x25)))
            return false;
        bool allowWeapon = ((furniture->objectReference->iFurnFlags >> 23) & 1) != 0;
        if ((arActor.state.weapon & 0xe) && !FUN_140e2adb0(this) && !FUN_140dff2b0(&arActor) && !allowWeapon) {
            arActor.draw(false);
            return true;
        }
        FUN_140d977b0(&arActor, true);
        hGenericLocation = DAT_1438cce04;
        bool sleep = FUN_140e753d0(this, false);
        if (!arActor.state.sitSleepState()) {
            FUN_140d72510(&arActor);
            if (!package || package->type != 0x25) {
                MarkerUserPointer spactor(furniture->GetMarkerUser(pMiddleHigh->iCurrentFurnitureMarkerId, true));
                if (spactor.ptr && spactor.ptr != &arActor) {
                    FUN_140e749c0(this, &arActor, 0);
                    return true;
                }
            }
            if (pMiddleHigh->pFurnitureIdle) {
                FUN_140f91f80(pMiddleHigh->SubGraphHandleA + 5, pMiddleHigh->SubGraphHandleA + 6);
                FUN_140f91ee0(arActor, pMiddleHigh->SubGraphHandleA + 6, true);
            }
            FUN_140e749c0(this, &arActor, sleep ? 5 : 1);
            FUN_14047bec0(furniture, pMiddleHigh->iCurrentFurnitureMarkerId, arActor, true, true);
        }
        switch (arActor.state.sitSleepState()) {
        case 1:
        case 5: {
            FUN_140daeec0(&arActor);
            int epriority = FUN_1400f8b00(DAT_145aa4288, arActor.pParentCell, 0);
            if (FUN_140f91e50(arActor, pMiddleHigh->SubGraphHandleA + 5, &epriority) &&
                FUN_140e85680(*this, arActor, *furniture, pMiddleHigh->FurniturePathPoint,
                              pMiddleHigh->fFurnitureAngle, pMiddleHigh->pFurnitureIdle, pMiddleHigh->CurrentFurnitureSubgraphID)) {
                FUN_140e749c0(this, &arActor, sleep ? 6 : 2);
                if (&arActor == DAT_1459d6fd0 && FUN_14047c9a0(furniture) &&
                    FUN_1403151f0(furniture->objectReference, furniture))
                    FUN_1412c0e20(furniture);
                FUN_14006b2a0();
                BGSDefaultObjectManager& defaults = FUN_14006b2a0();
                if (furniture->keywords.HasKeyword(defaults.scaleKeyword, 0)) {
                    FUN_140d79d70(&arActor, 1.0f);
                    arActor.AddChange(0x80000000u);
                    float scale = arActor.Get3D() ? arActor.Get3D()->scale : 1.0f;
                    FUN_1400872f0(arActor.spExtraList, scale, arActor.usRefScale * 0.01f);
                }
                if (furniture->keywords.Has(FUN_1401e29d0()))
                    FUN_1409cce80(arActor, *furniture, false);
            }
            break;
        }
        }
    }
    return true;
}
}   // namespace f4m_140e72ed0
