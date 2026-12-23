// src/f4staging/f4blk_140e80000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140e82780
namespace f4m_140e82780 {
class Actor;
class TESIdleForm;
class HandleManager;
class MiddleLowProcessData;
class AIProcess;
class TESPackage;

// src: Reasoned names for the idle used by the eat procedure and the furniture states.
enum DEFAULT_OBJECT { kDefaultEatIdle = 0x35 };
enum SIT_SLEEP_STATE { kNotSitting = 0, kSitting = 3, kExitFurniture = 9 };

// src: PC_PDB_2019, reference handle template names and arguments.
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
protected:
    explicit BSUntypedPointerHandle(unsigned int value) : handle(value) {}
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    explicit BSPointerHandle(unsigned int value) : Handle(value) {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }

    bool IsValid() const { return this->handle != 0; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int DAT_1438cce04;

// src: RTTI, the reference-counted base of an object reference.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int GetRefCount() const { return NiRefObject::GetRefCount() & 0x3ff; }

    void DecRefCount()
    {
        const long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019, GetOwner and the TESObjectREFR base classes.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESForm* GetOwner() const;

private:
    // Unresolved reference data preceding the next Actor base.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static ObjectRefHandle CreateHandle(T* object);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

// src: Reasoned name for the reference slot written by GetSmartPointer.
struct FurnitureReferenceOutput
{
    TESObjectREFR* object;
};

// src: PC_PDB_2019, GetSmartPointer updates the reference owned by the output pointer.
bool FUN_14000ab60(ObjectRefHandle& handle, FurnitureReferenceOutput& output);

// src: Reasoned name. A reference with no live handles cannot be assigned a handle.
inline ObjectRefHandle MakeFurnitureHandle(TESObjectREFR* furniture)
{
    if (furniture && furniture->BSHandleRefObject::GetRefCount() == 0)
        return ObjectRefHandle(DAT_1438cce04);
    return ObjectRefHandleManager::CreateHandle(furniture);
}

typedef BSSimpleList<TESObjectREFR*> FurnitureList;
typedef void (*FurnitureListCallback)(FurnitureList*, void*);

void FUN_1400b4400(FurnitureList* list, TESObjectREFR* const& item, FurnitureListCallback callback, void* context);
void FUN_1400b4b70(FurnitureList* list, FurnitureListCallback callback, void* context);

// src: Reasoned name for deleting one detached list node.
inline void DeleteFurnitureNode(FurnitureList* node)
{
    if (node)
    {
        FUN_1400b4b70(node, nullptr, nullptr);
        MemoryManager::Instance().Deallocate(node, false);
    }
}

// src: Reasoned names for the list operations on the embedded head.
inline bool IsFurnitureListEmpty(const FurnitureList& list)
{
    return !list.m_pkNext && !list.m_item;
}

inline int CountFurniture(const FurnitureList* node)
{
    int count = 0;
    for (; node; node = node->m_pkNext)
    {
        if (node->m_item)
            ++count;
    }
    return count;
}

inline TESObjectREFR* GetFurnitureAt(const FurnitureList* node, int index)
{
    for (int current = 0; current < index; ++current)
        node = node->m_pkNext;
    return node->m_item;
}

// src: PC_PDB_2019, the process data type. Member names describe their use in the eat procedure.
struct MiddleHighProcessData
{
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    FurnitureList furnitureCandidates;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint32_t : 32;
    ObjectRefHandle hCurrentFurniture;
};

// src: PC_PDB_2019, Actor base names and positions.
class MagicTarget
{
protected:
    virtual ~MagicTarget();
    uint64_t : 64;
    uint64_t : 64;
};

class ActorState
{
protected:
    virtual ~ActorState();
    virtual void UnresolvedSlot01();
    virtual void UnresolvedSlot02();
    virtual void UnresolvedSlot03();
    virtual void UnresolvedSlot04();
    virtual void UnresolvedSlot05();
    virtual void UnresolvedSlot06();
    virtual void UnresolvedSlot07();
    virtual void UnresolvedSlot08();
    virtual void UnresolvedSlot09();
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
public:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};

// src: PC_PDB_2019, Actor bases and called members.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    TESBoundObject* GetBestFoodItem() const;
    void Eat(TESBoundObject* food, unsigned int count);
    void StopSneaking();
};

TESPackage* FUN_140e2a710(AIProcess* process);
bool FUN_140daf860(const Actor* actor);

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int maximum);
}

// src: PC_PDB_2019, called members and process data fields.
class AIProcess
{
public:
    bool GetCurrentActionComplete() const;
    bool SetupSpecialIdle(Actor& actor, DEFAULT_OBJECT idle, TESIdleForm* idleForm,
                          bool play, TESObjectREFR* target);
    void SetTarget(Actor* actor, ObjectRefHandle target);
    void SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state);
    void ClearFurniture(Actor& actor, SIT_SLEEP_STATE state);
    void SetCurrentActionComplete(bool complete);

private:
    void ProcessEat_MiddleHigh(Actor& arActor);
    void FindBedChairs(Actor* actor, bool findChairs, TESObjectREFR* target);
    bool ProcessActivate_MiddleHigh(Actor* actor, bool activate);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e82780
void AIProcess::ProcessEat_MiddleHigh(Actor& arActor)
{
    FUN_140e2a710(this);
    TESBoundObject* food = arActor.GetBestFoodItem();
    if (GetCurrentActionComplete())
    {
        SetupSpecialIdle(arActor, kDefaultEatIdle, nullptr, true, nullptr);
        return;
    }

    FurnitureReferenceOutput spcurrentFurniture = { nullptr };
    FUN_14000ab60(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
    const SIT_SLEEP_STATE sitSleepState = arActor.DoGetSitSleepState();
    if (sitSleepState == kNotSitting && !spcurrentFurniture.object &&
        IsFurnitureListEmpty(pMiddleHigh->furnitureCandidates))
    {
        FindBedChairs(&arActor, true, nullptr);
    }

    FUN_14000ab60(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
    FurnitureReferenceOutput currentFurniture;
    bool readyToEat;
    if (sitSleepState == kSitting)
    {
        currentFurniture = spcurrentFurniture;
        readyToEat = true;
    }
    else
    {
        currentFurniture = spcurrentFurniture;
        if (!currentFurniture.object && CountFurniture(&pMiddleHigh->furnitureCandidates) != 0)
        {
            pMiddleHigh->hCurrentFurniture = MakeFurnitureHandle(pMiddleHigh->furnitureCandidates.m_item);
            FUN_14000ab60(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
            currentFurniture = spcurrentFurniture;
            if (currentFurniture.object->GetOwner())
            {
                TESObjectREFR* const removedFurniture = currentFurniture.object;
                FUN_1400b4400(&pMiddleHigh->furnitureCandidates, removedFurniture, nullptr, nullptr);
            }
            else
            {
                const int count = CountFurniture(&pMiddleHigh->furnitureCandidates);
                int index = static_cast<int>(BSRandom::UnsignedInt(UINT32_MAX) % count);
                if (index >= count)
                    index = count;
                pMiddleHigh->hCurrentFurniture =
                    MakeFurnitureHandle(GetFurnitureAt(&pMiddleHigh->furnitureCandidates, index));
                FUN_14000ab60(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                currentFurniture = spcurrentFurniture;
            }
        }

        SetTarget(&arActor, pMiddleHigh->hCurrentFurniture);
        if (pMiddleHigh->hCurrentFurniture.IsValid())
            ProcessActivate_MiddleHigh(&arActor, false);

        if (FUN_140daf860(&arActor))
        {
            SetSitSleepState(&arActor, kNotSitting);
            ClearFurniture(arActor, kExitFurniture);
        }
        readyToEat = !currentFurniture.object && IsFurnitureListEmpty(pMiddleHigh->furnitureCandidates);
    }

    if (readyToEat)
    {
        if (food)
            arActor.Eat(food, 0);
        SetCurrentActionComplete(true);
        FurnitureList& list = pMiddleHigh->furnitureCandidates;
        while (list.m_pkNext)
        {
            FurnitureList* next = list.m_pkNext->m_pkNext;
            list.m_pkNext->m_pkNext = nullptr;
            DeleteFurnitureNode(list.m_pkNext);
            list.m_pkNext = next;
        }
        list.m_item = nullptr;
    }

    SetupSpecialIdle(arActor, kDefaultEatIdle, nullptr, true, nullptr);
    arActor.StopSneaking();
    if (currentFurniture.object)
        currentFurniture.object->DecRefCount();
}
}   // namespace f4m_140e82780

// @f4 0x140e82b70
namespace f4m_140e82b70 {
void* FUN_140d8e180(void*);
void FUN_140e12040(void*, void*, int);
void FUN_140e2a800(void*, void*, uint32_t);

uint8_t FUN_140e82b70(void* object, void* object2)
{
    void* result = FUN_140d8e180(object2);
    if (result != 0) {
        FUN_140e12040(object2, result, 0);
        FUN_140e2a800(object, object2, 1);
    }
    return 0;
}
}   // namespace f4m_140e82b70
