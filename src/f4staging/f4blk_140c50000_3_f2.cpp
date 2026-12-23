// src/f4staging/f4blk_140c50000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c53360
namespace f4m_140c53360 {
struct ActorValueInfo;
struct EntryRecord;

struct ActorValueOwner
{
    float GetValue(ActorValueInfo* value)
    {
        typedef float (*Getter)(ActorValueOwner*, ActorValueInfo*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x8 / sizeof(Getter)](this, value);
    }
    float GetBaseValue(ActorValueInfo* value)
    {
        typedef float (*Getter)(ActorValueOwner*, ActorValueInfo*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x18 / sizeof(Getter)](this, value);
    }
};

struct ActorHeader
{
    uint8_t data[0x58];
};

struct Actor : ActorHeader, ActorValueOwner
{
};

struct ObjectReference
{
    uint8_t header[0x98];
    EntryRecord** entries;
    uint64_t unknownA0;
    uint32_t entryCount;

    int32_t State()
    {
        typedef int32_t (*Getter)(ObjectReference*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x338 / sizeof(Getter)](this);
    }
    int32_t Mode()
    {
        typedef int32_t (*Getter)(ObjectReference*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x348 / sizeof(Getter)](this);
    }
    bool IsLocked()
    {
        typedef bool (*Getter)(ObjectReference*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x388 / sizeof(Getter)](this);
    }
};

struct EntryTarget
{
    uint8_t header[0xd0];
    uint32_t flags;
    uint8_t unknownD4[0x20];
    uint32_t ownerIndex;
};

struct EntryRecord
{
    uint64_t unknown00;
    uint64_t unknown08;
    EntryTarget* target;
};

struct Settings
{
    uint8_t header[0x28];
    ActorValueInfo* value;
};

struct ActorMagicCaster
{
    void* vtable;
    uint8_t unknown08[0x20];
    ObjectReference* defaultReference;
    int32_t requirementType;
    uint8_t unknown34[0x84];
    Actor* actor;
    uint8_t unknownC0[0x34];
    uint32_t slot;
    uint32_t flags;

    bool IsInactive() const { return (flags >> 1) & 1; }

    bool UsesBonus()
    {
        typedef bool (*Getter)(ActorMagicCaster*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0xb8 / sizeof(Getter)](this);
    }

    bool FUN_140c53360(ObjectReference* reference, bool useBonus, float* value, uint32_t* reason, bool useBase);
};

extern Actor* DAT_1459d6fd0;

bool FUN_140ea3ba0();
ActorValueInfo* FUN_140c73650(ObjectReference* reference, uint32_t slot);
float FUN_140078da0(ObjectReference* reference, Actor* actor);
float FUN_140666140(ActorValueOwner* owner, float value);
bool FUN_140c737e0(ObjectReference* reference, uint32_t slot);
bool FUN_140c73880(ObjectReference* reference, uint32_t slot);
bool FUN_140c6b0c0(ActorMagicCaster* caster, ObjectReference* reference, EntryRecord* entry, uint32_t* reason);
uint8_t FUN_140e137f0(Actor* actor);
bool FUN_14006c3c0(uint32_t flags, uint32_t mask);
uint32_t FUN_140c736e0(ObjectReference* reference, uint32_t slot);
bool FUN_140e11e80(Actor* actor, ObjectReference* reference);
Settings* FUN_14006b1f0();
float FUN_140665ef0();

bool ActorMagicCaster::FUN_140c53360(ObjectReference* reference, bool useBonus, float* value, uint32_t* reason, bool useBase)
{
    bool result = true;
    if (!IsInactive()) {
        if (reason)
            *reason = 0;
        if (!reference && !defaultReference) {
            result = false;
        } else {
            const bool unrestricted = actor == DAT_1459d6fd0 && FUN_140ea3ba0();
            ObjectReference* target = reference;
            if (!reference) {
                target = defaultReference;
                useBonus = UsesBonus();
            }

            float required = 0.0f;
            ActorValueInfo* actorValue = FUN_140c73650(target, slot);
            if (actorValue) {
                required = FUN_140078da0(target, actor);
                if (useBonus)
                    required = FUN_140666140(actor, required);
            }

            bool meetsValue = true;
            if (!unrestricted && target) {
                const int32_t type = requirementType;
                if (type >= 0) {
                    bool applies = false;
                    switch (type) {
                    case 0:
                    case 1:
                        applies = actorValue != 0;
                        break;
                    case 4:
                        applies = FUN_140c737e0(target, slot);
                        break;
                    case 5:
                        applies = FUN_140c73880(target, slot);
                        break;
                    }
                    if (applies && actorValue && required != 0.0f) {
                        const float current = useBase ? actor->GetBaseValue(actorValue) : actor->GetValue(actorValue);
                        if (target->Mode() == 2)
                            meetsValue = current > 0.0f;
                        else
                            meetsValue = current >= required;
                    }
                }
            }

            const bool scan = !target || target->State() != 6 || target->Mode() != 0;
            bool blocked = false;
            bool failed = false;
            if (scan) {
                uint32_t failure = 0;
                for (uint32_t i = 0; i < target->entryCount && !blocked; ++i) {
                    EntryRecord* entry = target->entries[i];
                    if (!FUN_140c6b0c0(this, reference, entry, &failure)) {
                        failed = true;
                        if (reason)
                            *reason = failure;
                        break;
                    }
                    if (entry) {
                        const uint8_t mask = FUN_140e137f0(actor);
                        EntryTarget* entryTarget = entry->target;
                        if (entryTarget->ownerIndex == 0 && FUN_14006c3c0(entryTarget->flags, 0x20))
                        {
                            const uint8_t bit = static_cast<uint8_t>(1 << slot);
                            blocked = (mask & static_cast<uint8_t>(~bit)) != 0;
                        }
                    }
                }
            }

            if (reason) {
                if (!meetsValue)
                    *reason = FUN_140c736e0(target, slot);
                else if (blocked)
                    *reason = 4;
            }

            if (failed) {
                result = false;
            } else {
                switch (target->State()) {
                case 2:
                    if (!unrestricted && FUN_140e11e80(actor, target)) {
                        if (reason)
                            *reason = 2;
                        result = false;
                        break;
                    }
                case 3:
                    if (!unrestricted && FUN_140e11e80(actor, target)) {
                        result = false;
                        break;
                    }
                case 0:
                    result = unrestricted || (meetsValue && !blocked);
                    break;
                case 5:
                case 12:
                    result = unrestricted || (meetsValue && !blocked);
                    break;
                case 13:
                    result = unrestricted || !blocked;
                    break;
                case 8:
                    if (target->IsLocked()) {
                        *value = 0.0f;
                    } else {
                        actor->GetValue(FUN_14006b1f0()->value);
                        if (value)
                            *value = FUN_140665ef0();
                    }
                    result = true;
                    break;
                case 6:
                case 7:
                    result = true;
                    break;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c53360
