// src/f4staging/f4blk_140c30000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPointer_NiTexture.h"
#include <new>

// @f4 0x140c3d520
namespace f4m_140c3d520 {
namespace UIUtils
{
    float GetPlayerHPGain(); // src: PC_PDB_2019 0x1412c1680
}

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed); // src: PC_PDB_2019 0x141b10830
}

extern const char* DAT_145a69a30;
extern const float DAT_142c4caf0;

namespace Json { class Value; }
class BSBinarySerializer;
class PipboyThrottleManager;

// src: RTTI and PC_PDB_2019 member symbols. Field names describe their roles.
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Serialize(Json::Value& value) const;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool fullUpdate);
    virtual void ClearDirtyToGame();
    virtual void ClearDirtyToCompanion();

protected:
    PipboyValue* parent;
    uint32_t id;
    uint32_t dirtyFlags;
};

// src: RTTI. The primitive value follows the base.
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;

protected:
    // src: PC_PDB_2019 0x140c1ac20 (float specialization)
    virtual void OnValueChanged();

    friend class PipboyPlayerInfoData;
};

// src: reasoned names for the chained member lookup.
struct PipboyMemberEntry
{
    const char* key;
    PipboyValue* value;
    PipboyMemberEntry* next;
};

// src: RTTI. Member table fields are named for their use in lookup.
class PipboyObject : public PipboyValue
{
public:
    // Unidentified fields preceding the table capacity.
    uint64_t : 64;
    uint32_t : 32;
    uint32_t memberCapacity;
    uint32_t freeMemberCount;
    uint32_t nextFreeMember;
    PipboyMemberEntry* memberEnd;
    uint64_t : 64;
    PipboyMemberEntry* memberEntries;
};

// src: PC_PDB_2019 constructor signature and derived-class base offsets.
class PipboyDataGroup
{
protected:
    virtual ~PipboyDataGroup();
    PipboyThrottleManager& throttleManager;
    PipboyValue& root;

    // The remaining base-class members are opaque here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

// src: PC_PDB_2019 event-sink base types and vtable symbols.
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace HourPassed { struct Event; }
namespace SPECIALMenuEvent { struct NameChangedEvent; }
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
namespace PlayerCharacterQuestEvent { struct Event; }
namespace PlayerDifficultySettingChanged { struct Event; }

enum class BSEventNotifyControl;
template <class Event> class BSTEventSource;
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

// src: PC_PDB_2019 0x140c3d520
class PipboyPlayerInfoData :
    public PipboyDataGroup,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public BSTEventSink<ActorEquipManagerEvent::Event>,
    public BSTEventSink<LevelIncrease::Event>,
    public BSTEventSink<PerkPointIncreaseEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSink<HourPassed::Event>,
    public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
    public BSTEventSink<PlayerUpdateEvent>,
    public BSTEventSink<BGSInventoryItemEvent::Event>,
    public BSTEventSink<PlayerActiveEffectChanged::Event>,
    public BSTEventSink<PlayerCharacterQuestEvent::Event>,
    public BSTEventSink<PlayerDifficultySettingChanged::Event>
{
    PipboyObject& rPlayerInfoObject;

    bool UpdateHPGain();
};

static_assert(sizeof(PipboyDataGroup) == 152, "Pipboy data group base size");
static_assert(sizeof(PipboyPlayerInfoData) == 264, "Pipboy player info size");

// src: PC_PDB_2019 0x140c3d520
bool PipboyPlayerInfoData::UpdateHPGain()
{
    const float gain = UIUtils::GetPlayerHPGain();
    // Q14: Read the hash key before taking the object reference.
    const uint64_t keyForHash = reinterpret_cast<uint64_t>(DAT_145a69a30);
    PipboyObject& playerInfo = rPlayerInfoObject;
    PipboyPrimitiveValue<float>* gainMember = nullptr;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, keyForHash, 0);

    PipboyMemberEntry* found = nullptr;
    if (playerInfo.memberEntries != nullptr)
    {
        PipboyMemberEntry* entry = &playerInfo.memberEntries[hash & (playerInfo.memberCapacity - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            do
            {
                if (entry->key == DAT_145a69a30)
                    goto foundMember; // Q14: Share the result handling with a miss.
                entry = entry->next;
            } while (entry != nullptr && entry != playerInfo.memberEnd);
            entry = nullptr;

        foundMember:
            found = entry;
        }
    }
    if (found != nullptr)
        gainMember = static_cast<PipboyPrimitiveValue<float>*>(found->value);

    const float oldGain = gainMember->value;
    if (gain == oldGain || gain != gain || oldGain != oldGain)
        goto checkMagnitude;

    gainMember->value = gain;
    gainMember->OnValueChanged();

checkMagnitude:
    return (gain >= 0.0f ? gain : -gain) > DAT_142c4caf0;
}
}   // namespace f4m_140c3d520

// @f4 0x140c3d700
namespace f4m_140c3d700 {
// src: RTTI and the ActorValueOwner base used by the callback.
class PlayerCharacter : public Actor {};

template <>
class NiPointer<PlayerCharacter> {
public:
    PlayerCharacter* m_pObject;  // src: shared NiPointer layout.

    PlayerCharacter* operator->() const { return m_pObject; }
};

extern NiPointer<PlayerCharacter> pPlayer;  // src: PC_PDB_2019 0x145aa4388

namespace InventoryUserUIUtils {
unsigned int GetDamageTypePosition(const ActorValueInfo& arInfo);  // src: PC_PDB_2019 0x140af15e0
}

namespace BSContainer {
// src: reasoned names for the traversal result.
enum ForEachResult : int {
    Continue = 1,
};
}

// src: PC_PDB_2019 0x140bb1d40
template <>
struct BSTTuple<unsigned int, float> {
    unsigned int first;
    float second;

    BSTTuple(unsigned int damageType, float damageAmount) : first(damageType), second(damageAmount) {}

};

typedef BSTTuple<unsigned int, float> DamageValue;
// src: PC_PDB_2019 0x140c0ac70; BSScrapArray<T> is BSTArray<T, BSScrapArrayAllocator>
typedef BSTArray<DamageValue, BSScrapArrayAllocator> DamageValues;

// src: PC_PDB_2019 0x140c3d700
struct lambda_bb1b755a867d9392595fdaf7942e5cdd {
    DamageValues* damageValues;

    BSContainer::ForEachResult operator()(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 0x140c3d700
BSContainer::ForEachResult lambda_bb1b755a867d9392595fdaf7942e5cdd::operator()(const ActorValueInfo& arInfo) const {
    const float value = pPlayer->GetActorValue(arInfo);
    if (value != 0.0f) {
        const unsigned int type = InventoryUserUIUtils::GetDamageTypePosition(arInfo);
        DamageValues* const totals = damageValues;
        const unsigned int count = totals->size;
        unsigned int existing = UINT32_MAX;
        for (unsigned int index = 0; index < count && existing == UINT32_MAX; ++index) {
            if (type == static_cast<const DamageValue*>(totals->data)[index].first) {
                existing = index;
            }
        }

        if (existing == UINT32_MAX) {
            int insertion = -1;
            int lower = 0;
            int upper = static_cast<int>(damageValues->size);
            if (upper == 0) {
                insertion = lower;
            } else {
                --upper;
                while (lower <= upper && insertion == -1) {
                    const unsigned int middle = static_cast<unsigned int>(lower + ((upper - lower) >> 1));
                    const unsigned int middlePosition = static_cast<const DamageValue*>(totals->data)[middle].first;
                    if (type <= middlePosition) {
                        if (middlePosition > type) {
                            upper = middle - 1;
                        } else {
                            insertion = middle;
                        }
                    } else {
                        lower = middle + 1;
                    }
                }
                if (insertion == -1) {
                    insertion = lower;
                }
            }

            if (insertion != -1 &&
                totals->InsertUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(totals), totals->data,
                                            totals->capacity, static_cast<unsigned int>(insertion), sizeof(DamageValue))) {
                new (static_cast<DamageValue*>(totals->data) + static_cast<unsigned int>(insertion)) DamageValue(type, value);
            }
        } else {
            static_cast<DamageValue*>(totals->data)[existing].second += value;
        }
    }

    return BSContainer::Continue;
}
}   // namespace f4m_140c3d700
