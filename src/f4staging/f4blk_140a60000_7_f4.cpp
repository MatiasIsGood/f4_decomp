// src/f4staging/f4blk_140a60000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a67da0
namespace f4m_140a67da0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a67da0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// The case-sensitive pooled string handle.  src: f4decomp_symbols.json (BSFixedStringCS destructor)
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

class TESQuest;
class BGSQuestObjective;
class MapMarkerData;

// An experience change shown by the HUD.  src: PC_PDB_2019 XPChangeData
struct XPChangeData {
    uint32_t PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    bool SyncedXP;
};

// An optional value.  src: PC_PDB_2019 BSTOptional<XPChangeData>
template <class T>
class BSTOptional {
public:
    ~BSTOptional() { Reset(); }

    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T value;
    bool hasValue;
};

// A HUD notification.  src: PC_PDB_2019 HUDNotificationEvent
struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& aRHS);

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};

// A countdown.  src: PC_PDB_2019 CountdownTimer
class CountdownTimer {
public:
    uint64_t StartTime;
    uint64_t EndTime;
    bool IsActive;
};

// A BSTArray<nsHUDTypes::ObjectiveData> on the heap allocator.
class Unknown140a67da0ObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

namespace nsHUDTypes {

// A notification the HUD shows.  src: PC_PDB_2019 nsHUDTypes::NotificationInfo
class NotificationInfo {
public:
    NotificationInfo(const HUDNotificationEvent& aEvent);

    BSFixedStringCS Title;
    BSFixedStringCS Prefix;
    BSFixedString strSoundName;
    Unknown140a67da0ObjectiveArray ObjectivesA;
    BSFixedString MessageType;
    TESQuest* pQuest;
    CountdownTimer WaitTime;
    BSTOptional<XPChangeData> XPChange;
};

}

// A BSTArray on the heap allocator.
template <class T>
class Unknown140a67da0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A>
    static void Construct(T* item, A aArg)
    {
        new (item) T(aArg);
    }

    // Appends an item built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x140a67da0 (BSTArray<nsHUDTypes::NotificationInfo>::Add<HUDNotificationEvent>)
    template <class A>
    uint32_t FUN_140a67da0(A aP0)
    {
        Unknown140a67da0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Construct(static_cast<T*>(data) + index, aP0);
        }
        return index;
    }
};

template uint32_t Unknown140a67da0Array<nsHUDTypes::NotificationInfo>::FUN_140a67da0<HUDNotificationEvent>(HUDNotificationEvent aP0);
}   // namespace f4m_140a67da0

// @f4 0x140a67e80
namespace f4m_140a67e80 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a67e80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// The case-sensitive pooled string handle.  src: f4decomp_symbols.json (BSFixedStringCS destructor)
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

class TESQuest;
class BGSQuestObjective;
class MapMarkerData;

// An experience change shown by the HUD.  src: PC_PDB_2019 XPChangeData
struct XPChangeData {
    uint32_t PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    bool SyncedXP;
};

// An optional value.  src: PC_PDB_2019 BSTOptional<XPChangeData>
template <class T>
class BSTOptional {
public:
    ~BSTOptional() { Reset(); }

    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T value;
    bool hasValue;
};

// A HUD notification.  src: PC_PDB_2019 HUDNotificationEvent
struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& aRHS);

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};


namespace nsHUDTypes {

// A quest objective the HUD shows.  src: PC_PDB_2019 nsHUDTypes::ObjectiveData
class ObjectiveData {
public:
    ObjectiveData(const HUDNotificationEvent& aEvent);

    BSFixedStringCS strObjectiveName;
    bool bCompleted;
    bool OrWithPrevious;
};

}

// A BSTArray on the heap allocator.
template <class T>
class Unknown140a67e80Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A>
    static void Construct(T* item, A aArg)
    {
        new (item) T(aArg);
    }

    // Appends an item built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x140a67e80 (BSTArray<nsHUDTypes::ObjectiveData>::Add<HUDNotificationEvent>)
    template <class A>
    uint32_t FUN_140a67e80(A aP0)
    {
        Unknown140a67e80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Construct(static_cast<T*>(data) + index, aP0);
        }
        return index;
    }
};

template uint32_t Unknown140a67e80Array<nsHUDTypes::ObjectiveData>::FUN_140a67e80<HUDNotificationEvent>(HUDNotificationEvent aP0);

}   // namespace f4m_140a67e80
