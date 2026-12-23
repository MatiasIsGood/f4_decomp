// src/f4staging/f4blk_140c30000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c3bb40
namespace f4m_140c3bb40 {
// FUN_140c3bb40: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140c3bb40 {
    uint64_t unk00;  // 00

    void FUN_140c31460();
};

struct Object_140c3bb40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_140c3bb40* inner;  // 100

    void FUN_140c3bb40();
};

void Object_140c3bb40::FUN_140c3bb40()
{
    inner->FUN_140c31460();
}
}   // namespace f4m_140c3bb40

// @f4 0x140c3bb60
namespace f4m_140c3bb60 {
class PipboyThrottleManager;
class PipboyObject;
class TESObjectREFR;

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// src: RTTI (class key and template parameter)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: PC_PDB_2019 (BSTEventSource<T>::UnregisterSink)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* sink);
};

namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorEquipManagerEvent
{
    struct Event;
}
namespace LevelIncrease
{
    struct Event;
}
struct PerkPointIncreaseEvent;
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
}
namespace HourPassed
{
    struct Event;
}
namespace SPECIALMenuEvent
{
    struct NameChangedEvent;
}
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent
{
    struct Event;
}
namespace PlayerActiveEffectChanged
{
    struct Event;
}
namespace PlayerCharacterQuestEvent
{
    struct Event;
}
namespace PlayerDifficultySettingChanged
{
    struct Event;
}

// src: PC_PDB_2019 (class name)
class TESObjectREFR
{
public:
    // src: PC_PDB_2019 (TESObjectREFR::UnregisterInventoryEventSink)
    void UnregisterInventoryEventSink(BSTEventSink<BGSInventoryListEvent::Event>* sink);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueChangedEventSource; // 60  src: RTTI (base class)
};

// The player reference: its perk entry event source and a second reference that also reports inventory changes.
// src: reasoned name
struct PlayerReference_140c3bb60 : public TESObjectREFR
{
    uint64_t unk0x68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> perkEntryUpdatedEventSource; // 220  src: reasoned name
    uint64_t unk0x228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    TESObjectREFR* inventoryRef; // D80  src: reasoned name
};

// src: reasoned name
struct EquipManager_140c3bb60
{
    uint64_t unk00;
    BSTEventSource<ActorEquipManagerEvent::Event> equipEventSource; // 08  src: reasoned name
};

// src: reasoned name
struct PerkPointEventSourceHolder_140c3bb60
{
    uint64_t unk00;
    uint64_t unk08;
    BSTEventSource<PerkPointIncreaseEvent> perkPointIncreaseEventSource; // 10  src: reasoned name
};

// src: reasoned name
struct PlayerUpdateEventSourceHolder_140c3bb60
{
    uint64_t unk00;
    uint64_t unk08;
    BSTEventSource<PlayerUpdateEvent> playerUpdateEventSource; // 10  src: reasoned name
};

extern PlayerReference_140c3bb60* DAT_145aa4388;
extern EquipManager_140c3bb60* DAT_1459d75c8;
extern PerkPointEventSourceHolder_140c3bb60* DAT_145a69a68;
extern PlayerUpdateEventSourceHolder_140c3bb60* DAT_145a697b0;

void FUN_140e97340(BSTEventSink<PlayerCharacterQuestEvent::Event>* sink);
void FUN_140bb8680(BSTEventSink<SPECIALMenuEvent::NameChangedEvent>* sink);
void FUN_140e96580(BSTEventSink<LevelIncrease::Event>* sink);
void FUN_140d1d750(BSTEventSink<HourPassed::Event>* sink);
void FUN_1401a8a30(BSTEventSink<BGSInventoryItemEvent::Event>* sink);
void FUN_140e96ef0(BSTEventSink<PlayerActiveEffectChanged::Event>* sink);
void FUN_140e96850(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);

// src: PC_PDB_2019 (class name)
class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool force);
    virtual void DoClearSink();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// src: PC_PDB_2019 (class name)
class PipboyPlayerInfoData : public PipboyDataGroup,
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
public:
    // src: PC_PDB_2019 0x140c3bb60
    virtual void DoClearSink();
};

// Unregisters the data group from every event source it listens to.
// src: PC_PDB_2019 0x140c3bb60
void PipboyPlayerInfoData::DoClearSink()
{
    if (DAT_145aa4388)
    {
        DAT_145aa4388->actorValueChangedEventSource.UnregisterSink(this);
        DAT_145aa4388->perkEntryUpdatedEventSource.UnregisterSink(this);
        DAT_145aa4388->UnregisterInventoryEventSink(this);
        if (DAT_145aa4388->inventoryRef)
        {
            DAT_145aa4388->inventoryRef->UnregisterInventoryEventSink(this);
        }
    }
    FUN_140e97340(this);
    FUN_140bb8680(this);
    DAT_1459d75c8->equipEventSource.UnregisterSink(this);
    BSTEventSink<PerkPointIncreaseEvent>* perkPointSink = this;
    if (DAT_145a69a68)
    {
        DAT_145a69a68->perkPointIncreaseEventSource.UnregisterSink(perkPointSink);
    }
    FUN_140e96580(this);
    FUN_140d1d750(this);
    BSTEventSink<PlayerUpdateEvent>* playerUpdateSink = this;
    if (DAT_145a697b0)
    {
        DAT_145a697b0->playerUpdateEventSource.UnregisterSink(playerUpdateSink);
    }
    FUN_1401a8a30(this);
    FUN_140e96ef0(this);
    FUN_140e96850(this);
}
}   // namespace f4m_140c3bb60

// @f4 0x140c3bd00
namespace f4m_140c3bd00 {
struct Obj {
    char m_pad_0x0[0x100];
    void* m_value;
};

void* FUN_140c3bd00(Obj* self) { return self->m_value; }
}   // namespace f4m_140c3bd00

// @f4 0x140c3bd10
namespace f4m_140c3bd10 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            Unk28();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown140c3bd10Entry {
    const char* key;
    PipboyValue* value;
    Unknown140c3bd10Entry* next;
};

// A position in the map, or nowhere.
struct Unknown140c3bd10Iterator {
    explicit Unknown140c3bd10Iterator(Unknown140c3bd10Entry* entry) : entry(entry) {}

    Unknown140c3bd10Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown140c3bd10MemberMap {
    Unknown140c3bd10Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown140c3bd10Entry* found = nullptr;
        if (entries) {
            Unknown140c3bd10Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown140c3bd10Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown140c3bd10Entry* sentinel;
    void* unk20;
    Unknown140c3bd10Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown140c3bd10MemberMap MemberMap;
};

// Sent when the player gains perk points.  src: PC_PDB_2019 (PerkPointIncreaseEvent)
struct PerkPointIncreaseEvent {
    uint8_t _PerkCount;
};

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorEquipManagerEvent {
struct Event;
}
namespace LevelIncrease {

// Sent when the player levels up.  src: PC_PDB_2019 (LevelIncrease::Event)
struct Event {
    uint32_t uiNewLevel;
};

}
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}
namespace HourPassed {
struct Event;
}
namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
class PlayerUpdateEvent;
namespace BGSInventoryItemEvent {
struct Event;
}
namespace PlayerActiveEffectChanged {
struct Event;
}
namespace PlayerCharacterQuestEvent {
struct Event;
}
namespace PlayerDifficultySettingChanged {
struct Event;
}

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    // LockDataGroup and UnlockDataGroup.  src: PC_PDB_2019 0x140c05110, 0x140c05130
    void FUN_140c05110();
    void FUN_140c05130();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// The player info data's level key.
extern const BSFixedString DAT_145a699d0;

// The pip-boy's player info data.  src: PC_PDB_2019 (PipboyPlayerInfoData)
class PipboyPlayerInfoData : public PipboyDataGroup,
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
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const LevelIncrease::Event& rEvent, BSTEventSource<LevelIncrease::Event>*);

private:
    PipboyObject& rPlayerInfoObject;
};

// Stores the player's new level in the player info data.
// src: PC_PDB_2019 0x140c3bd10
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const LevelIncrease::Event& rEvent, BSTEventSource<LevelIncrease::Event>*)
{
    FUN_140c05110();
    *rPlayerInfoObject.GetPrimitiveMember<uint32_t>(DAT_145a699d0) = rEvent.uiNewLevel;
    FUN_140c05130();
    return BSEventNotify_Continue;
}
}   // namespace f4m_140c3bd10

// @f4 0x140c3bde0
namespace f4m_140c3bde0 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            Unk28();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown140c3bde0Entry {
    const char* key;
    PipboyValue* value;
    Unknown140c3bde0Entry* next;
};

// A position in the map, or nowhere.
struct Unknown140c3bde0Iterator {
    explicit Unknown140c3bde0Iterator(Unknown140c3bde0Entry* entry) : entry(entry) {}

    Unknown140c3bde0Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown140c3bde0MemberMap {
    Unknown140c3bde0Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown140c3bde0Entry* found = nullptr;
        if (entries) {
            Unknown140c3bde0Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown140c3bde0Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown140c3bde0Entry* sentinel;
    void* unk20;
    Unknown140c3bde0Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown140c3bde0MemberMap MemberMap;
};

// Sent when the player gains perk points.  src: PC_PDB_2019 (PerkPointIncreaseEvent)
struct PerkPointIncreaseEvent {
    uint8_t _PerkCount;
};

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorEquipManagerEvent {
struct Event;
}
namespace LevelIncrease {
struct Event;
}
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}
namespace HourPassed {
struct Event;
}
namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
class PlayerUpdateEvent;
namespace BGSInventoryItemEvent {
struct Event;
}
namespace PlayerActiveEffectChanged {
struct Event;
}
namespace PlayerCharacterQuestEvent {
struct Event;
}
namespace PlayerDifficultySettingChanged {
struct Event;
}

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    // LockDataGroup and UnlockDataGroup.  src: PC_PDB_2019 0x140c05110, 0x140c05130
    void FUN_140c05110();
    void FUN_140c05130();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// PipboyPlayerInfoData::PerkPointsKeySC.
extern const BSFixedString DAT_145a699b8;

// The pip-boy's player info data.  src: PC_PDB_2019 (PipboyPlayerInfoData)
class PipboyPlayerInfoData : public PipboyDataGroup,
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
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PerkPointIncreaseEvent& arEvent, BSTEventSource<PerkPointIncreaseEvent>*);

private:
    PipboyObject& rPlayerInfoObject;
};

// Stores the player's new perk point count in the player info data.
// src: PC_PDB_2019 0x140c3bde0
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const PerkPointIncreaseEvent& arEvent, BSTEventSource<PerkPointIncreaseEvent>*)
{
    FUN_140c05110();
    *rPlayerInfoObject.GetPrimitiveMember<uint32_t>(DAT_145a699b8) = arEvent._PerkCount;
    FUN_140c05130();
    return BSEventNotify_Continue;
}
}   // namespace f4m_140c3bde0
