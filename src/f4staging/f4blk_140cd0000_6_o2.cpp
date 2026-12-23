// src/f4staging/f4blk_140cd0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140cd6340
namespace f4m_140cd6340 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140cd4d90(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140cd6340(BSTEventSink* sink);
};

void BSTEventSource::FUN_140cd6340(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140cd4d90(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140cd6340

// @f4 0x140cd64e0
namespace f4m_140cd64e0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140cd4df0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140cd64e0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140cd64e0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140cd4df0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140cd64e0

// @f4 0x140cd6680
namespace f4m_140cd6680 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140cd4e50(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140cd6680(BSTEventSink* sink);
};

void BSTEventSource::FUN_140cd6680(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140cd4e50(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140cd6680

// @f4 0x140cd6a60
namespace f4m_140cd6a60 {
const char* FUN_140cd6a60(int flag, int formType, bool shortName) {
    if (flag == 1) return shortName ? "Flags" : "CHANGE_FORM_FLAGS";
    switch (formType) {
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
        switch (flag) {
        case 0x2: return shortName ? "Moved" : "CHANGE_REFR_MOVE";
        case 0x4: return shortName ? "Havok Moved" : "CHANGE_REFR_HAVOK_MOVE";
        case 0x8: return shortName ? "Cell Changed" : "CHANGE_REFR_CELL_CHANGED";
        case 0x10: return shortName ? "Scale" : "CHANGE_REFR_SCALE";
        case 0x20: return shortName ? "Inventory" : "CHANGE_REFR_INVENTORY";
        case 0x40: return shortName ? "Ownership Extra" : "CHANGE_REFR_EXTRA_OWNERSHIP";
        case 0x80: return shortName ? "BaseObject" : "CHANGE_REFR_BASEOBJECT";
        case 0x100: return shortName ? "Link Ref Extra" : "CHANGE_REFR_EXTRA_LINK_REF";
        case 0x200: return shortName ? "Workshop Extra" : "CHANGE_OBJECT_EXTRA_WORKSHOP";
        case 0x2000000: return shortName ? "Promoted" : "CHANGE_REFR_PROMOTED";
        case 0x4000000: return shortName ? "Activating Children" : "CHANGE_REFR_EXTRA_ACTIVATING_CHILDREN";
        case 0x8000000: return shortName ? "Leveled Inventory" : "CHANGE_REFR_LEVELED_INVENTORY";
        case 0x10000000: return shortName ? "Animation" : "CHANGE_REFR_ANIMATION";
        case 0x20000000: return shortName ? "Enc Zone Extra" : "CHANGE_REFR_EXTRA_ENCOUNTER_ZONE";
        case 0x40000000: return shortName ? "Created Only Extra" : "CHANGE_REFR_EXTRA_CREATED_ONLY";
        case 0x80000000: return shortName ? "Game Only Extra" : "CHANGE_REFR_EXTRA_GAME_ONLY";
        }
        if (formType != 65) {
            switch (flag) {
            case 0x400: return shortName ? "Item Data Extra" : "CHANGE_OBJECT_EXTRA_ITEM_DATA";
            case 0x800: return shortName ? "Ammo Extra" : "CHANGE_OBJECT_EXTRA_AMMO";
            case 0x1000: return shortName ? "Lock Extra" : "CHANGE_OBJECT_EXTRA_LOCK";
            case 0x2000: return shortName ? "Force Move" : "CHANGE_OBJECT_FORCE_MOVE";
            case 0x200000: return shortName ? "Empty" : "CHANGE_OBJECT_EMPTY";
            case 0x400000: return shortName ? "Open Default State" : "CHANGE_OBJECT_OPEN_DEFAULT_STATE";
            case 0x800000: return shortName ? "Open State" : "CHANGE_OBJECT_OPEN_STATE";
            }
            if (formType == 32 && flag == 0x20000) return shortName ? "Teleport Extra" : "CHANGE_DOOR_EXTRA_TELEPORT";
        } else {
            switch (flag) {
            case 0x400: return shortName ? "Life State" : "CHANGE_ACTOR_LIFESTATE";
            case 0x800: return shortName ? "Package Data Extra" : "CHANGE_ACTOR_EXTRA_PACKAGE_DATA";
            case 0x1000: return shortName ? "Merchant Container" : "CHANGE_ACTOR_EXTRA_MERCHANT_CONTAINER";
            case 0x20000: return shortName ? "Dismembered Limbs" : "CHANGE_ACTOR_EXTRA_DISMEMBERED_LIMBS";
            case 0x40000: return shortName ? "Leveled Actor" : "CHANGE_ACTOR_LEVELED_ACTOR";
            case 0x80000: return shortName ? "Disp Modifiers" : "CHANGE_ACTOR_DISPOSITION_MODIFIERS";
            case 0x100000: return shortName ? "Temp Modifiers" : "CHANGE_ACTOR_TEMP_MODIFIERS";
            case 0x200000: return shortName ? "Damage Modifiers" : "CHANGE_ACTOR_DAMAGE_MODIFIERS";
            case 0x400000: return shortName ? "Override Modifiers" : "CHANGE_ACTOR_OVERRIDE_MODIFIERS";
            case 0x800000: return shortName ? "Permanent Modifiers" : "CHANGE_ACTOR_PERMANENT_MODIFIERS";
            }
        }
        break;
    case 80:
        switch (flag) {
        case 0x2: return shortName ? "Quest Flags" : "CHANGE_QUEST_FLAGS";
        case 0x4: return shortName ? "Quest Script Delay" : "CHANGE_QUEST_SCRIPT_DELAY";
        case 0x4000000: return shortName ? "Quest Already Run" : "CHANGE_QUEST_ALREADY_RUN";
        case 0x8000000: return shortName ? "Quest Instance Data" : "CHANGE_QUEST_INSTANCES";
        case 0x10000000: return shortName ? "Quest Runtime Data" : "CHANGE_QUEST_RUNDATA";
        case 0x20000000: return shortName ? "Quest Objectives" : "CHANGE_QUEST_OBJECTIVES";
        case 0x40000000: return shortName ? "Quest Script" : "CHANGE_QUEST_SCRIPT";
        case 0x80000000: return shortName ? "Quest Stages" : "CHANGE_QUEST_STAGES";
        }
        break;
    case 125:
        if (flag == 0x2) return shortName ? "Relationship Data" : "CHANGE_RELATIONSHIP_DATA";
        break;
    case 79:
        if (flag == 0x80000000) return shortName ? "Said Once" : "CHANGE_TOPIC_SAIDONCE";
        break;
    case 50:
        if (flag == 0x80000000) return shortName ? "Note Read" : "CHANGE_NOTE_READ";
        break;
    case 63:
        switch (flag) {
        case 0x2: return shortName ? "Flags" : "CHANGE_CELL_FLAGS";
        case 0x4: return shortName ? "Full name" : "CHANGE_CELL_FULLNAME";
        case 0x8: return shortName ? "Ownership" : "CHANGE_CELL_OWNERSHIP";
        case 0x10000000: return shortName ? "Exterior Short" : "CHANGE_CELL_EXTERIOR_SHORT";
        case 0x20000000: return shortName ? "Exterior Char" : "CHANGE_CELL_EXTERIOR_CHAR";
        case 0x40000000: return shortName ? "Detach Time" : "CHANGE_CELL_DETACHTIME";
        case 0x80000000: return shortName ? "Seen Data" : "CHANGE_CELL_SEENDATA";
        }
        break;
    case 14:
        switch (flag) {
        case 0x2: return shortName ? "Faction Flags" : "CHANGE_FACTION_FLAGS";
        case 0x4: return shortName ? "Faction Reactions" : "CHANGE_FACTION_REACTIONS";
        case 0x80000000: return shortName ? "Faction Crime Counts" : "CHANGE_FACTION_CRIME_COUNTS";
        }
        break;
    case 82:
        switch (flag) {
        case 0x40000000: return shortName ? "Waiting Flag" : "CHANGE_PACKAGE_WAITING";
        case 0x80000000: return shortName ? "Never Run Flag" : "CHANGE_PACKAGE_NEVER_RUN";
        }
        break;
    case 45:
        switch (flag) {
        case 0x2: return shortName ? "Base Data" : "CHANGE_ACTOR_BASE_DATA";
        case 0x4: return shortName ? "Attributes" : "CHANGE_ACTOR_BASE_ATTRIBUTES";
        case 0x8: return shortName ? "AI Data" : "CHANGE_ACTOR_BASE_AIDATA";
        case 0x10: return shortName ? "Spell List" : "CHANGE_ACTOR_BASE_SPELLLIST";
        case 0x20: return shortName ? "Full Name" : "CHANGE_ACTOR_BASE_FULLNAME";
        case 0x40: return shortName ? "Factions" : "CHANGE_ACTOR_BASE_FACTIONS";
        case 0x200: return shortName ? "NPC Skills" : "CHANGE_NPC_SKILLS";
        case 0x400: return shortName ? "Class" : "CHANGE_NPC_CLASS";
        case 0x800: return shortName ? "Face" : "CHANGE_NPC_FACE";
        case 0x1000: return shortName ? "Default Outfit" : "CHANGE_NPC_DEFAULT_OUTFIT";
        case 0x2000: return shortName ? "Sleep Outfit" : "CHANGE_NPC_SLEEP_OUTFIT";
        case 0x4000: return shortName ? "Body Scales" : "CHANGE_NPC_BODY_SCALES";
        case 0x1000000: return shortName ? "Gender" : "CHANGE_NPC_GENDER";
        case 0x2000000: return shortName ? "Race" : "CHANGE_NPC_RACE";
        }
        break;
    case 13:
        if (flag == 0x2) return shortName ? "Tag Skills" : "CHANGE_CLASS_TAG_SKILLS";
        break;
    case 106:
        switch (flag) {
        case 0x2: return shortName ? "Zone Flags" : "CHANGE_ENCOUNTER_ZONE_FLAGS";
        case 0x80000000: return shortName ? "Game Data" : "CHANGE_ENCOUNTER_ZONE_GAME_DATA";
        }
        break;
    case 117:
        if (flag == 0x80000000) return shortName ? "Time Last Run" : "CHANGE_QUEST_NODE_TIME_RUN";
        break;
    case 126:
        if (flag == 0x80000000) return shortName ? "Active" : "CHANGE_SCENE_ACTIVE";
        break;
    case 107:
        switch (flag) {
        case 0x40000000: return shortName ? "KeywordData" : "CHANGE_LOCATION_KEYWORDDATA";
        case 0x80000000: return shortName ? "Cleared" : "CHANGE_LOCATION_CLEARED";
        }
        break;
    case 94:
        if (flag == 0x80000000) return shortName ? "Added Form" : "CHANGE_FORM_LIST_ADDED_FORM";
        break;
    case 46:
    case 56:
    case 85:
        if (flag == 0x80000000) return shortName ? "Added Object" : "CHANGE_LEVELED_LIST_ADDED_OBJECT";
        break;
    case 33:
        if (flag == 0x80000000) return shortName ? "Ingredient Use" : "CHANGE_INGREDIENT_USE";
        break;
    case 147:
        if (flag == 0x80000000) return shortName ? "Merge Target" : "CHANGE_INR_MERGE_TARGET";
        break;
    default:
        switch (flag) {
        case 2: return shortName ? "Object Value" : "CHANGE_BASE_OBJECT_VALUE";
        case 4: return shortName ? "Object Full Name" : "CHANGE_BASE_OBJECT_FULLNAME";
        }
        switch (formType) {
        case 28:
            switch (flag) {
            case 0x800000: return shortName ? "Speaker" : "CHANGE_TALKING_ACTIVATOR_SPEAKER";
            }
            break;
        case 30:
            switch (flag) {
            case 0x20: return shortName ? "Teaches Skill" : "CHANGE_BOOK_TEACHES";
            case 0x40: return shortName ? "Read" : "CHANGE_BOOK_READ";
            }
        }
    }
    return "Bad Flag Name";
}
}   // namespace f4m_140cd6a60
