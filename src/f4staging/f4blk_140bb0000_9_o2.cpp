// src/f4staging/f4blk_140bb0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bb9160
namespace f4m_140bb9160 {
struct Object {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Update(uint32_t);
    void* f008;
    void* f010;
    void* f018;
    void* f020;
    void* f028;
    void* f030;
    void* f038;
    void* f040;
    void* f048;
    void* f050;
    void* f058;
    void* f060;
    void* f068;
    void* f070;
    void* f078;
    void* f080;
    void* f088;
    void* f090;
    void* f098;
    void* f0A0;
    void* f0A8;
    void* f0B0;
    void* f0B8;
    void* f0C0;
    void* f0C8;
    void* f0D0;
    void* f0D8;
    void* f0E0;
    void* f0E8;
    void* f0F0;
    void* f0F8;
    void* f100;
    void* f108;
    void* f110;
    void* f118;
    void* f120;
    void* component;
};
struct Event { void* value; bool flag; };
extern void* DAT_145aa4388;
extern __declspec(thread) int DAT_146a8c9c0;
Object* FUN_140da4320(void*);
void FUN_1401b2e60(void*, void*);
void* FUN_140bb86e0();
void FUN_140bbb240(void*, Event*);
void FUN_140bb9160(void*, void* value)
{
    Object* object = FUN_140da4320(DAT_145aa4388);
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x62;
    FUN_1401b2e60(&object->component, value);
    DAT_146a8c9c0 = saved;
    FUN_140da4320(DAT_145aa4388)->Update(0x20);
    Event event = { value, false };
    FUN_140bbb240(FUN_140bb86e0(), &event);
}
}   // namespace f4m_140bb9160

// @f4 0x140bb9220
namespace f4m_140bb9220 {
class SPECIALMenu
{
public:
    void SetPlayerName(const char* playerName);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8;
    bool nameEntryDone;     // 0xe0
};

// Called by the virtual keyboard when the name entry ends; no text means that nothing was entered.
void FUN_140bb9220(SPECIALMenu* menu, const char* enteredName)
{
    menu->nameEntryDone = true;
    if (enteredName)
        menu->SetPlayerName(enteredName);
}
}   // namespace f4m_140bb9220

// @f4 0x140bb9240
namespace f4m_140bb9240 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_140bb9260(void* apThis);

void FUN_140bb9240(void* apThis)
{
	if (apThis)
		FUN_140bb9260(apThis);
}
}   // namespace f4m_140bb9240

// @f4 0x140bb9c40
namespace f4m_140bb9c40 {
struct Movie;
struct MovieValue;
struct ObjectInterface { void* methods; Movie* movie; };
bool FUN_1420d05e0(ObjectInterface*, void*, const char*, const MovieValue*, bool);
void FUN_1420b9c80(ObjectInterface*, MovieValue*, void*);
bool FUN_1420a5b50(ObjectInterface*, void*, uint32_t, MovieValue*);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Boolean = 2, UInt = 4, Number = 5, String = 6, Array = 9, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    void Set(const char* member, MovieValue& value) {
        FUN_1420d05e0(objectInterface, data.object, member, &value, Type() == DisplayObject);
    }
    void Clear() {
        if (IsManaged()) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void AssignString(const char* value) {
        Clear();
        type = String;
        data.string = value;
    }
    void AssignUInt(uint32_t value) {
        Clear();
        type = UInt;
        data.integer = value;
    }
    bool At(uint32_t index, MovieValue& value) const { return FUN_1420a5b50(objectInterface, data.object, index, &value); }
};

struct ActorValueInfo;
struct ActorValues {
    ActorValueInfo* absorbChance;
    ActorValueInfo* actionPoints;
    ActorValueInfo* aggression;
    ActorValueInfo* agility;
    ActorValueInfo* aimStability;
    ActorValueInfo* alchemy;
    ActorValueInfo* animationMult;
    ActorValueInfo* armorPerks;
    ActorValueInfo* assistance;
    ActorValueInfo* attackDamageMult;
    ActorValueInfo* blindness;
    ActorValueInfo* block;
    ActorValueInfo* bloodyMess;
    ActorValueInfo* bowSpeedBonus;
    ActorValueInfo* bowStaggerBonus;
    ActorValueInfo* brainCondition;
    ActorValueInfo* carryWeight;
    ActorValueInfo* charisma;
    ActorValueInfo* combatHealthRegenMult;
    ActorValueInfo* confidence;
    ActorValueInfo* critChance;
    ActorValueInfo* damageResist;
    ActorValueInfo* deafness;
    ActorValueInfo* enchanting;
    ActorValueInfo* endurance;
    ActorValueInfo* enduranceCondition;
    ActorValueInfo* experience;
    ActorValueInfo* health;
    ActorValueInfo* healRateMult;
    ActorValueInfo* idleChatterTimeMin;
    ActorValueInfo* idleChatterTimeMax;
    ActorValueInfo* ignoreCrippledLimbs;
    ActorValueInfo* intelligence;
    ActorValueInfo* invisibility;
    ActorValueInfo* kARMA;
    ActorValueInfo* leftAttackCondition;
    ActorValueInfo* leftItemCharge;
    ActorValueInfo* leftMobilityCondition;
    ActorValueInfo* leftWeaponSpeedMult;
    ActorValueInfo* lockpicking;
    ActorValueInfo* luck;
    ActorValueInfo* mass;
    ActorValueInfo* meleeDamage;
    ActorValueInfo* morality;
    ActorValueInfo* movementNoiseMult;
    ActorValueInfo* nightEye;
    ActorValueInfo* perception;
    ActorValueInfo* perceptionCondition;
    ActorValueInfo* pickpocket;
    ActorValueInfo* poisonResist;
    ActorValueInfo* powerArmorBattery;
    ActorValueInfo* powerArmorHeadCondition;
    ActorValueInfo* powerArmorTorsoCondition;
    ActorValueInfo* powerArmorLeftArmCondition;
    ActorValueInfo* powerArmorRightArmCondition;
    ActorValueInfo* powerArmorLeftLegCondition;
    ActorValueInfo* powerArmorRightLegCondition;
    ActorValueInfo* radHealthMax;
    ActorValueInfo* rads;
    ActorValueInfo* fatigueAPMax;
    ActorValueInfo* fatigue;
    ActorValueInfo* reflectDamage;
    ActorValueInfo* conditionRate;
    ActorValueInfo* rightAttackCondition;
    ActorValueInfo* rightItemCharge;
    ActorValueInfo* rightMobilityCondition;
    ActorValueInfo* rotationSpeedCondition;
    ActorValueInfo* shieldPerks;
    ActorValueInfo* shoutRecoveryMult;
    ActorValueInfo* sneak;
    ActorValueInfo* speechcraft;
    ActorValueInfo* speedMult;
    ActorValueInfo* unusedStamina;
    ActorValueInfo* strength;
};
struct ActorValueOwner {
    virtual ~ActorValueOwner();
    virtual float GetValue(ActorValueInfo*);
    virtual float GetPermanentValue(ActorValueInfo*);
    virtual float GetBaseValue(ActorValueInfo*);
};
struct Player { unsigned char referenceBase[0x58]; ActorValueOwner values; };
extern Player* DAT_145aa4388;
struct FullName;
struct FullNameMethods {
    void* componentMethods[8];
    const char* (*getName)(FullName*);
};
struct FullName { FullNameMethods* methods; };
struct ActorBase { unsigned char actorBaseData[0x120]; FullName name; };
ActorBase* FUN_140da4320(Player*);
ActorValues* FUN_14006b1f0();
struct SpecialMenu { unsigned char menuBase[0xe8]; MovieValue entries; };

void FUN_140bb9c40(SpecialMenu* menu) {
    if (menu->entries.Type() != MovieValue::Array) return;
    MovieValue entry, value;
    menu->entries.At(0, entry);
    FullName& name = FUN_140da4320(DAT_145aa4388)->name;
    value.AssignString(name.methods->getName(&name));
    entry.Set("text", value);
    menu->entries.At(1, entry);
    {
        ActorValueOwner& owner = DAT_145aa4388->values;
        ActorValueInfo* stat = FUN_14006b1f0()->strength;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(2, entry);
    {
        ActorValueOwner& owner = DAT_145aa4388->values;
        ActorValueInfo* stat = FUN_14006b1f0()->perception;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(3, entry);
    {
        ActorValueOwner& owner = DAT_145aa4388->values;
        ActorValueInfo* stat = FUN_14006b1f0()->endurance;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(4, entry);
    {
        ActorValueOwner& owner = DAT_145aa4388->values;
        ActorValueInfo* stat = FUN_14006b1f0()->charisma;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(5, entry);
    {
        ActorValueOwner& owner = DAT_145aa4388->values;
        ActorValueInfo* stat = FUN_14006b1f0()->intelligence;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(6, entry);
    {
        ActorValueOwner& owner = DAT_145aa4388->values;
        ActorValueInfo* stat = FUN_14006b1f0()->agility;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(7, entry);
    {
        ActorValueOwner& owner = DAT_145aa4388->values;
        ActorValueInfo* stat = FUN_14006b1f0()->luck;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    value.Clear();
    entry.Clear();
}
}   // namespace f4m_140bb9c40
