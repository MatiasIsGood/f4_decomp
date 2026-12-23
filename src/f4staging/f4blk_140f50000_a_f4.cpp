// src/f4staging/f4blk_140f50000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140f5a0b0
namespace f4m_140f5a0b0 {
// src: RTTI and the packed reference count used by actor handles
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        const unsigned int count =
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: RTTI, reference-counting base follows TESForm
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

class NiNode;
template <class T> class NiPointer;

// src: modding community, named-object controller and extra-data fields
class NiObjectNET : public NiRefObject
{
public:
    BSFixedString name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extraData;
};

// src: NiAVObject::GetParent
class NiAVObject : public NiObjectNET
{
public:
    // Inherited scene graph operations preceding NiNode's child operations.
    virtual void UnresolvedSlot2();
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual void UnresolvedSlot5();
    virtual void UnresolvedSlot6();
    virtual void UnresolvedSlot7();
    virtual void UnresolvedSlot8();
    virtual void UnresolvedSlot9();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void UnresolvedSlot27();
    virtual void UnresolvedSlot28();
    virtual void UnresolvedSlot29();
    virtual void UnresolvedSlot30();
    virtual void UnresolvedSlot31();
    virtual void UnresolvedSlot32();
    virtual void UnresolvedSlot33();
    virtual void UnresolvedSlot34();
    virtual void UnresolvedSlot35();
    virtual void UnresolvedSlot36();
    virtual void UnresolvedSlot37();
    virtual void UnresolvedSlot38();
    virtual void UnresolvedSlot39();
    virtual void UnresolvedSlot40();
    virtual void UnresolvedSlot41();
    virtual void UnresolvedSlot42();
    virtual void UnresolvedSlot43();
    virtual void UnresolvedSlot44();
    virtual void UnresolvedSlot45();
    virtual void UnresolvedSlot46();
    virtual void UnresolvedSlot47();
    virtual void UnresolvedSlot48();
    virtual void UnresolvedSlot49();
    virtual void UnresolvedSlot50();
    virtual void UnresolvedSlot51();
    virtual void UnresolvedSlot52();
    virtual void UnresolvedSlot53();
    virtual void UnresolvedSlot54();
    virtual void UnresolvedSlot55();
    virtual void UnresolvedSlot56();
    virtual void UnresolvedSlot57();
    NiNode* parent;
};

// src: RTTI and NiNode child-management methods
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
};

// src: PC_PDB_2019 (NiPointer<T>: an owning pointer to a reference-counted object)
template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(0) {}

    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = pointer;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pointer = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

    bool operator==(const T* other) const { return pointer == other; }
    bool operator!=(const T* other) const { return pointer != other; }

private:
    T* pointer;
};

template <unsigned int IndexBits, unsigned int ReuseBits>
class BSUntypedPointerHandle
{
public:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle;
};

// src: PC_PDB_2019 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry)
class BSPointerHandleManagerEntry
{
public:
    unsigned int m_handle;
    BSHandleRefObject* m_pObject;
};
// src: reasoned name (the handle manager's entry table)
extern BSPointerHandleManagerEntry DAT_1438cd030[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T Object;
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result)
    {
        unsigned int uiHandle = handle.handle.value;
        if (uiHandle) {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            result = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                (result->m_uiRefCount >> 11) != uiIndex) {
                result = 0;
            }
        } else {
            result = 0;
        }
        return result != 0;
    }
};

// src: PC_PDB_2019 symbols (BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >, the type
// ActorAndProcess's constructor takes): looks the handle up when it is built and owns the reference
template <class Manager>
class BSPointerHandleSmartPointer
{
    typedef typename Manager::Object Object;

public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<Object> handle)
    {
        Manager::GetSmartPointer(handle, pointer);
    }

    bool operator==(const Object* other) const { return pointer == other; }

private:
    NiPointer<Object> pointer;
};

// src: SpectatorThreatInfo::GetAvoidNode and the source and target lookups
class SpectatorThreatInfo
{
public:
    ~SpectatorThreatInfo()
    {
        if (spDebugGeometry.get()) {
            if (NiNode* pParent = spDebugGeometry->parent)
                pParent->DetachChild(spDebugGeometry.get());
            spDebugGeometry = 0;
        }
    }

    BSPointerHandle<Actor> hThreatSource;
    BSPointerHandle<Actor> hThreatTarget;
    NiPoint3 threatOrigin;
    NiPoint3 threatCenter;
    NiPoint3 threatDirection;
    float threatRadius;
    float threatHeight;
    float threatDuration;
    NiPointer<NiAVObject> spDebugGeometry;
};

static_assert(sizeof(SpectatorThreatInfo) == 64, "SpectatorThreatInfo layout");

// src: modding community, package flags and schedule settings
struct PackageData
{
    unsigned int flags;
    unsigned char type;
    unsigned char interruptOverride;
    unsigned char maxSpeed;
    unsigned char procedureType;
    unsigned short behaviorFlags;
    unsigned short specificFlags;
};

struct TESPackageSchedule
{
    signed char month;
    signed char dayOfWeek;
    unsigned char date;
    signed char hour;
    signed char minute;
    unsigned char repeat;
    unsigned int duration;
};

// src: PackageEventAction methods and package event entries
struct PackageEventAction
{
    unsigned int type;
    class TESIdleForm* idle;
    class TESTopic* topic;
};

// src: RTTI and TESPackage accessors
class TESPackage : public TESForm
{
    PackageData packageData;
    TESPackageSchedule schedule;
    class TESConditionItem* conditions;
    class PackageLocation* location;
    class PackageTarget* target;
    class BGSIdleCollection* idles;
    class TESPackageData* data;
    class TESQuest* ownerQuest;
    PackageEventAction onBegin;
    PackageEventAction onEnd;
    PackageEventAction onChange;
    class TESCombatStyle* combatStyle;
    class PackageLocation* secondLocation;
    class PackageLocation* searchLocation;
};

static_assert(sizeof(TESPackage) == 200, "TESPackage layout");

// src: BSTArrayBase::MoveItems and SpectatorThreatInfo array specializations
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }

    void RemoveAt(unsigned int index)
    {
        unsigned int moveCount = 1;
        const unsigned int afterIndex = size - index - 1;
        if (afterIndex < moveCount)
            moveCount = afterIndex;

        (*this)[index].~T();
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        --size;
    }
};

class SpectatorPackage : public TESPackage
{
public:
    void RemoveActorAsThreatSourceOrTarget(Actor& aActor);

private:
    unsigned __int64 iLastPathRequestTime;
    float fTimer;
    float fConversationTimer;
    float fEventRadius;
    bool bFlagCompleted;
    NiPoint3 EventCenter;
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;
    NiPointer<NiAVObject> spDebugGeometry;
};

// src: PC_PDB_2019 0x140f5a0b0
void SpectatorPackage::RemoveActorAsThreatSourceOrTarget(Actor& aActor)
{
    int threatCount = static_cast<int>(ThreatInfoList.size);
    for (int index = 0; index < threatCount; ++index)
    {
        SpectatorThreatInfo& threat = ThreatInfoList[index];
        typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorHandleSmartPointer;
        ActorHandleSmartPointer spthreatSource(threat.hThreatSource);
        ActorHandleSmartPointer spthreatTarget(threat.hThreatTarget);

        if (spthreatSource == &aActor || spthreatTarget == &aActor)
        {
            ThreatInfoList.RemoveAt(index);
            --threatCount;
            --index;
        }
    }
}
}   // namespace f4m_140f5a0b0
