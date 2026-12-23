// src/f4staging/f4blk_140db0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140db6020
namespace f4m_140db6020 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsUndead();
};

// src: PC_PDB_2019 0x140db6020
bool Actor::IsUndead()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(26)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateCachedOwnerIsUndead = 0x8f0 / sizeof(ConditionQuery);
        result = vtable[calculateCachedOwnerIsUndead](this);
    } else {
        result = cache->Value(2);
    }
    return result;
}
}   // namespace f4m_140db6020

// @f4 0x140db6060
namespace f4m_140db6060 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsNPC();
};

// src: PC_PDB_2019 0x140db6060
bool Actor::IsNPC()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(25)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateOwnerIsNPC = 0x8f8 / sizeof(ConditionQuery);
        result = vtable[calculateOwnerIsNPC](this);
    } else {
        result = cache->Value(1);
    }
    return result;
}
}   // namespace f4m_140db6060

// @f4 0x140db60a0
namespace f4m_140db60a0 {
// src: PC_PDB_2019 0x140db60a0

struct TESForm {
    char pad[0x1a];
    uint8_t formType;
};

struct BGSDefaultObjectManager {
    char pad[0x668];
    TESForm* undeadKeyword;
};

struct KeywordHolder {
    virtual void Slot0();
    virtual bool HasKeyword(TESForm* keyword, void* context);
};

struct AIProcessFlags {
    uint32_t pad[10];
    uint32_t flags28;
    uint32_t flags2c;
};

struct AIProcess {
    char pad[0x58];
    AIProcessFlags* flags;
    AIProcessFlags* GetFlags() { return flags; }
};

extern "C" BGSDefaultObjectManager& FUN_14006b2a0();

struct Actor {
    virtual void Slot0();
    char pad08[0x48];
    KeywordHolder keywords;
    char pad58[0x300 - 0x58];
    AIProcess* pCurrentProcess;

    virtual bool CalculateCachedOwnerIsUndead() const;
};

bool Actor::CalculateCachedOwnerIsUndead() const
{
    TESForm* kw = FUN_14006b2a0().undeadKeyword;
    bool undead = kw && kw->formType == 4 && const_cast<KeywordHolder&>(keywords).HasKeyword(kw, 0);
    AIProcessFlags* flags = pCurrentProcess ? pCurrentProcess->GetFlags() : 0;
    if (flags) {
        if (undead) flags->flags28 |= 4; else flags->flags28 &= ~4u;
        flags->flags2c |= 0x4000000;
    }
    return undead;
}
}   // namespace f4m_140db60a0

// @f4 0x140db6120
namespace f4m_140db6120 {
// The form's type code sits at +0x1A; 4 is a keyword.
struct Form
{
	void* unk00;
	void* unk08;
	uint32_t unk10;
	uint32_t unk14;
	uint16_t unk18;
	uint8_t formType;
};

// The interface a reference carries at +0x50.
struct KeywordHolder
{
	virtual ~KeywordHolder();
	virtual bool HasKeyword(Form* a_keyword, unsigned int a_data);
};

// The scene node whose flag words are changed.
struct SceneNode
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	uint32_t flags28;
	uint32_t flags2C;
};

// What a reference holds once its 3D is loaded.
struct LoadedData
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	SceneNode* node;

	SceneNode* Get3D() const
	{
		return node;
	}
};

// The settings object whose keyword at +0x670 is tested.
struct Settings
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;
	void* unk140;
	void* unk148;
	void* unk150;
	void* unk158;
	void* unk160;
	void* unk168;
	void* unk170;
	void* unk178;
	void* unk180;
	void* unk188;
	void* unk190;
	void* unk198;
	void* unk1A0;
	void* unk1A8;
	void* unk1B0;
	void* unk1B8;
	void* unk1C0;
	void* unk1C8;
	void* unk1D0;
	void* unk1D8;
	void* unk1E0;
	void* unk1E8;
	void* unk1F0;
	void* unk1F8;
	void* unk200;
	void* unk208;
	void* unk210;
	void* unk218;
	void* unk220;
	void* unk228;
	void* unk230;
	void* unk238;
	void* unk240;
	void* unk248;
	void* unk250;
	void* unk258;
	void* unk260;
	void* unk268;
	void* unk270;
	void* unk278;
	void* unk280;
	void* unk288;
	void* unk290;
	void* unk298;
	void* unk2A0;
	void* unk2A8;
	void* unk2B0;
	void* unk2B8;
	void* unk2C0;
	void* unk2C8;
	void* unk2D0;
	void* unk2D8;
	void* unk2E0;
	void* unk2E8;
	void* unk2F0;
	void* unk2F8;
	void* unk300;
	void* unk308;
	void* unk310;
	void* unk318;
	void* unk320;
	void* unk328;
	void* unk330;
	void* unk338;
	void* unk340;
	void* unk348;
	void* unk350;
	void* unk358;
	void* unk360;
	void* unk368;
	void* unk370;
	void* unk378;
	void* unk380;
	void* unk388;
	void* unk390;
	void* unk398;
	void* unk3A0;
	void* unk3A8;
	void* unk3B0;
	void* unk3B8;
	void* unk3C0;
	void* unk3C8;
	void* unk3D0;
	void* unk3D8;
	void* unk3E0;
	void* unk3E8;
	void* unk3F0;
	void* unk3F8;
	void* unk400;
	void* unk408;
	void* unk410;
	void* unk418;
	void* unk420;
	void* unk428;
	void* unk430;
	void* unk438;
	void* unk440;
	void* unk448;
	void* unk450;
	void* unk458;
	void* unk460;
	void* unk468;
	void* unk470;
	void* unk478;
	void* unk480;
	void* unk488;
	void* unk490;
	void* unk498;
	void* unk4A0;
	void* unk4A8;
	void* unk4B0;
	void* unk4B8;
	void* unk4C0;
	void* unk4C8;
	void* unk4D0;
	void* unk4D8;
	void* unk4E0;
	void* unk4E8;
	void* unk4F0;
	void* unk4F8;
	void* unk500;
	void* unk508;
	void* unk510;
	void* unk518;
	void* unk520;
	void* unk528;
	void* unk530;
	void* unk538;
	void* unk540;
	void* unk548;
	void* unk550;
	void* unk558;
	void* unk560;
	void* unk568;
	void* unk570;
	void* unk578;
	void* unk580;
	void* unk588;
	void* unk590;
	void* unk598;
	void* unk5A0;
	void* unk5A8;
	void* unk5B0;
	void* unk5B8;
	void* unk5C0;
	void* unk5C8;
	void* unk5D0;
	void* unk5D8;
	void* unk5E0;
	void* unk5E8;
	void* unk5F0;
	void* unk5F8;
	void* unk600;
	void* unk608;
	void* unk610;
	void* unk618;
	void* unk620;
	void* unk628;
	void* unk630;
	void* unk638;
	void* unk640;
	void* unk648;
	void* unk650;
	void* unk658;
	void* unk660;
	void* unk668;
	Form* keyword;
};

Settings* FUN_14006b2a0();

struct Reference
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	KeywordHolder keywords;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;
	void* unk140;
	void* unk148;
	void* unk150;
	void* unk158;
	void* unk160;
	void* unk168;
	void* unk170;
	void* unk178;
	void* unk180;
	void* unk188;
	void* unk190;
	void* unk198;
	void* unk1A0;
	void* unk1A8;
	void* unk1B0;
	void* unk1B8;
	void* unk1C0;
	void* unk1C8;
	void* unk1D0;
	void* unk1D8;
	void* unk1E0;
	void* unk1E8;
	void* unk1F0;
	void* unk1F8;
	void* unk200;
	void* unk208;
	void* unk210;
	void* unk218;
	void* unk220;
	void* unk228;
	void* unk230;
	void* unk238;
	void* unk240;
	void* unk248;
	void* unk250;
	void* unk258;
	void* unk260;
	void* unk268;
	void* unk270;
	void* unk278;
	void* unk280;
	void* unk288;
	void* unk290;
	void* unk298;
	void* unk2A0;
	void* unk2A8;
	void* unk2B0;
	void* unk2B8;
	void* unk2C0;
	void* unk2C8;
	void* unk2D0;
	void* unk2D8;
	void* unk2E0;
	void* unk2E8;
	void* unk2F0;
	void* unk2F8;
	LoadedData* loadedData;

	bool FUN_140db6120();
};

// Shows or hides the reference's node (bit 1 of its first flag word) according to whether the reference carries the
// keyword the settings name, marks the node's second flag word, and returns whether it carries it.
bool Reference::FUN_140db6120()
{
	Form* keyword = FUN_14006b2a0()->keyword;
	bool hasKeyword = keyword && keyword->formType == 4 && keywords.HasKeyword(keyword, 0);
	SceneNode* node = loadedData ? loadedData->Get3D() : 0;
	if (node)
	{
		if (hasKeyword)
			node->flags28 |= 2;
		else
			node->flags28 &= ~2;
		node->flags2C |= 0x2000000;
	}
	return hasKeyword;
}
}   // namespace f4m_140db6120

// @f4 0x140db61a0
namespace f4m_140db61a0 {
struct BSReadWriteLock_140db61a0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140db61a0
{
    explicit BSAutoWriteLock_140db61a0(BSReadWriteLock_140db61a0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140db61a0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140db61a0* lock;
};

struct Inner_140db61a0
{
    bool FUN_140080710(uint8_t id) throw();
};

struct Data_140db61a0
{
    char pad00[8];
    Inner_140db61a0 inner;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock_140db61a0 lock;   // 0x20
};

class Owner_140db61a0
{
public:
    bool FUN_140db61a0();

    bool IsFlagged() const { return (flags >> 1) & 1; }

    char pad00[0x100];
    Data_140db61a0* data;             // 0x100
    char pad108[0x43C - 0x108];
    uint32_t flags;                   // 0x43C
};

bool Owner_140db61a0::FUN_140db61a0()
{
    if (!IsFlagged())
    {
        Data_140db61a0* d = data;
        bool found;
        {
            BSAutoWriteLock_140db61a0 guard(&d->lock);
            found = d->inner.FUN_140080710(0xA9);
        }
        if (!found)
            return true;
    }
    return false;
}
}   // namespace f4m_140db61a0

// @f4 0x140db6210
namespace f4m_140db6210 {
class TESFaction;
class BGSDefaultObjectManager { public: char pad[0x58]; void* pGuardObject; };
template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

class Actor {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0a();
    virtual void VSlot0b();
    virtual void VSlot0c();
    virtual void VSlot0d();
    virtual void VSlot0e();
    virtual void VSlot0f();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1a();
    virtual void VSlot1b();
    virtual void VSlot1c();
    virtual void VSlot1d();
    virtual void VSlot1e();
    virtual void VSlot1f();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot2a();
    virtual void VSlot2b();
    virtual void VSlot2c();
    virtual void VSlot2d();
    virtual void VSlot2e();
    virtual void VSlot2f();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot3a();
    virtual void VSlot3b();
    virtual void VSlot3c();
    virtual void VSlot3d();
    virtual void VSlot3e();
    virtual void VSlot3f();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot4a();
    virtual void VSlot4b();
    virtual void VSlot4c();
    virtual void VSlot4d();
    virtual void VSlot4e();
    virtual void VSlot4f();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot5a();
    virtual void VSlot5b();
    virtual void VSlot5c();
    virtual void VSlot5d();
    virtual void VSlot5e();
    virtual void VSlot5f();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot6a();
    virtual void VSlot6b();
    virtual void VSlot6c();
    virtual void VSlot6d();
    virtual void VSlot6e();
    virtual void VSlot6f();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot7a();
    virtual void VSlot7b();
    virtual void VSlot7c();
    virtual void VSlot7d();
    virtual void VSlot7e();
    virtual void VSlot7f();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual void VSlot87();
    virtual void VSlot88();
    virtual void VSlot89();
    virtual void VSlot8a();
    virtual void VSlot8b();
    virtual void VSlot8c();
    virtual void VSlot8d();
    virtual void VSlot8e();
    virtual void VSlot8f();
    virtual void VSlot90();
    virtual void VSlot91();
    virtual void VSlot92();
    virtual void VSlot93();
    virtual void VSlot94();
    virtual void VSlot95();
    virtual void VSlot96();
    virtual void VSlot97();
    virtual void VSlot98();
    virtual void VSlot99();
    virtual void VSlot9a();
    virtual void VSlot9b();
    virtual void VSlot9c();
    virtual void VSlot9d();
    virtual void VSlot9e();
    virtual void VSlot9f();
    virtual void VSlota0();
    virtual void VSlota1();
    virtual void VSlota2();
    virtual void VSlota3();
    virtual void VSlota4();
    virtual void VSlota5();
    virtual void VSlota6();
    virtual void VSlota7();
    virtual void VSlota8();
    virtual void VSlota9();
    virtual void VSlotaa();
    virtual void VSlotab();
    virtual void VSlotac();
    virtual void VSlotad();
    virtual void VSlotae();
    virtual void VSlotaf();
    virtual void VSlotb0();
    virtual void VSlotb1();
    virtual void VSlotb2();
    virtual void VSlotb3();
    virtual void VSlotb4();
    virtual void VSlotb5();
    virtual void VSlotb6();
    virtual void VSlotb7();
    virtual void VSlotb8();
    virtual void VSlotb9();
    virtual void VSlotba();
    virtual void VSlotbb();
    virtual void VSlotbc();
    virtual void VSlotbd();
    virtual void VSlotbe();
    virtual void VSlotbf();
    virtual void VSlotc0();
    virtual void VSlotc1();
    virtual void VSlotc2();
    virtual void VSlotc3();
    virtual void VSlotc4();
    virtual void VSlotc5();
    virtual void VSlotc6();
    virtual void VSlotc7();
    virtual void VSlotc8();
    virtual void VSlotc9();
    virtual void VSlotca();
    virtual void VSlotcb();
    virtual void VSlotcc();
    virtual void VSlotcd();
    virtual void VSlotce();
    virtual void VSlotcf();
    virtual void VSlotd0();
    virtual void VSlotd1();
    virtual void VSlotd2();
    virtual void VSlotd3();
    virtual void VSlotd4();
    virtual void VSlotd5();
    virtual void VSlotd6();
    virtual void VSlotd7();
    virtual void VSlotd8();
    virtual void VSlotd9();
    virtual void VSlotda();
    virtual void VSlotdb();
    virtual void VSlotdc();
    virtual void VSlotdd();
    virtual void VSlotde();
    virtual void VSlotdf();
    virtual void VSlote0();
    virtual void VSlote1();
    virtual void VSlote2();
    virtual void VSlote3();
    virtual void VSlote4();
    virtual void VSlote5();
    virtual void VSlote6();
    virtual void VSlote7();
    virtual void VSlote8();
    virtual void VSlote9();
    virtual void VSlotea();
    virtual void VSloteb();
    virtual void VSlotec();
    virtual void VSloted();
    virtual void VSlotee();
    virtual void VSlotef();
    virtual void VSlotf0();
    virtual void VSlotf1();
    virtual void VSlotf2();
    virtual void VSlotf3();
    virtual void VSlotf4();
    virtual void VSlotf5();
    virtual void VSlotf6();
    virtual void VSlotf7();
    virtual void VSlotf8();
    virtual void VSlotf9();
    virtual void VSlotfa();
    virtual void VSlotfb();
    virtual void VSlotfc();
    virtual void VSlotfd();
    virtual void VSlotfe();
    virtual void VSlotff();
    virtual void VSlot100();
    virtual void VSlot101();
    virtual void VSlot102();
    virtual void VSlot103();
    virtual void VSlot104();
    virtual void VSlot105();
    virtual void VSlot106();
    virtual void VSlot107();
    virtual void VSlot108();
    virtual void VSlot109();
    virtual bool VSlotGuard(void* apObject);   // vtable +0x850
    char pad[0x2d0 - 8];
    uint32_t m_uFlags;
    TESFaction* GetCrimeTrackingFaction() const;
    void CalculateGuard();
};

// src: PC_PDB_2019 0x140db6210
void Actor::CalculateGuard() {
    TESFaction* faction = GetCrimeTrackingFaction();
    BGSDefaultObjectManager& mgr = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    if (mgr.pGuardObject && VSlotGuard(mgr.pGuardObject) && faction) {
        m_uFlags |= 0x40000000;
    }
}
}   // namespace f4m_140db6210

// @f4 0x140db6270
namespace f4m_140db6270 {
// The checked interface's vtable; the check is the second slot.
// src: reasoned name
struct CheckVtable {
    void* pad00;                                            // +0x00
    bool (*check)(void* self, void* value, uint32_t flags);  // +0x08
};

// The checker subobject embedded at +0x50.  src: reasoned name
struct Checker {
    CheckVtable* vtable;  // +0x00 (object-relative)
};

// The object that provides the value.  src: reasoned name
struct ValueSource {
    char pad00[0xb88];  // +0x000
    void* value;        // +0xb88
};

// The object being checked.  src: reasoned name
struct CheckedObject {
    char pad00[0x50];   // +0x000
    Checker checker;    // +0x050
    char pad58[0x3e4];  // +0x058
    uint32_t flags43c;  // +0x43c
};

// Returns the process-wide value source.  src: reasoned name
extern "C" void* FUN_14006b2a0();

// Returns the process-wide fallback value.  src: reasoned name
extern "C" void* FUN_14019bee0();

// Updates the "checking" flag from the two checks.  src: reasoned name
void RefreshCheckedState(CheckedObject* self)
{
    ValueSource* source = (ValueSource*)FUN_14006b2a0();
    Checker* checker = &self->checker;

    bool checked = checker->vtable->check(checker, source->value, 0);
    if (!checked) {
        void* fallback = FUN_14019bee0();
        checked = checker->vtable->check(checker, fallback, 0);
    }

    if (checked) {
        self->flags43c |= 2;
        return;
    }

    self->flags43c &= ~2U;
}
}   // namespace f4m_140db6270

// @f4 0x140db6790
namespace f4m_140db6790 {
class Object;
struct Type_145a73360;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
	char pad08[0x2f8];
	unsigned __int64 u300;
};

struct Type_145a73360
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type_145a73360* DAT_145a73360;
void FUN_140e46930(unsigned __int64, Object*, unsigned __int64);

void FUN_140db6790(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis->u300)
	{
	unsigned __int64 r0 = apThis->V140();
	if (r0)
	{
	if (!((unsigned char)(DAT_145a73360->u360 >> 1) & 1))
	{
	FUN_140e46930(apThis->u300, apThis, auiArg1);
	}
	}
	}
}
}   // namespace f4m_140db6790

// @f4 0x140db67f0
namespace f4m_140db67f0 {
void FUN_1405b8d30(char*, uint32_t);
void FUN_140df7510(char*, uint32_t);
void FUN_140df8c50(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140db67f0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
    FUN_1405b8d30(value1, 0);
    FUN_140df7510(arg0, 0);
    FUN_140df8c50(arg0);
}
}   // namespace f4m_140db67f0

// @f4 0x140db6ba0
namespace f4m_140db6ba0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object3
{
    void* m0;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual unsigned char vf7(Object3*);
};

struct Object6
{
    uint8_t pad0[0xd10];
    Object3* md10;
};

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250();
    virtual void vf251();
    virtual void vf252();
    virtual void vf253();
    virtual void vf254();
    virtual void vf255();
    virtual void vf256();
    uint8_t pad8[0xd8];
    Object2* me0;
    uint8_t pade8[0x218];
    Object5* m300;
    uint8_t pad308[0x110];
    Object3* m418;
    uint8_t pad420[0x68];
    unsigned char m488;
};

struct Object2
{
    uint8_t pad0[0x1b0];
    Object4 m1b0;
    Object3* m1b8;
    uint8_t pad1c0[0xa8];
    Object3* m268;
};

struct Object5
{
    void* m0;
};

extern "C"
{
    extern void* DAT_145aa4388;
    extern void* DAT_1459d6fd0;
    void FUN_140db6b50(Object*);
    void FUN_140e12980(Object*, bool, bool);
    void FUN_140e147e0(Object*, float);
    void FUN_140e12c50(Object*, bool, bool, bool, bool, bool);
    void FUN_140e23850(void*, void*);
    void FUN_140e74920(Object5*, int);
    void FUN_140df8ac0(Object*);
    void FUN_140db67f0(Object*);
    void FUN_140e0eaa0(Object*, bool, bool, bool);
    unsigned char FUN_140e79590(void*);
}

void FUN_140db6ba0(Object* apThis, Object3* apRace, bool abTemporary, bool abCastPermanentMagic)
{
    if (apRace != apThis->m418)
    {
        if (apThis->vf192(0) == 0)
        {
            if (!(apThis->m300 != 0 && FUN_140e79590(apThis->m300) != 0))
            {
                if (apThis->m418 != 0)
                {
                    FUN_140e12c50(apThis, 0, 1, 0, 0, 0);
                }
                Object2* pRaceData = apThis->me0;
                apThis->m488 |= 1;
                if (pRaceData->m1b0.vf7(apRace) != 0)
                {
                    FUN_140e74920(apThis->m300, 0x24);
                    FUN_140e23850((uint8_t*)apThis + 0x128, 0);
                    if (apThis == (Object*)DAT_1459d6fd0)
                    {
                        if (apRace == ((Object6*)DAT_145aa4388)->md10)
                        {
                            FUN_140db6b50(apThis);
                        }
                    }
                    else if (apRace == pRaceData->m268)
                    {
                        FUN_140db6b50(apThis);
                    }
                    FUN_140e0eaa0(apThis, 1, 1, 1);
                    apThis->vf256();
                }
                apThis->m418 = pRaceData->m1b8;
                if (apThis->m418 != 0)
                {
                    FUN_140df8ac0(apThis);
                }
                if (abTemporary == 0)
                {
                    FUN_140db67f0(apThis);
                }
                if (apThis->m418 != 0 && abCastPermanentMagic != 0)
                {
                    FUN_140e12980(apThis, 0, 0);
                }
                FUN_140e147e0(apThis, 0.0f);
            }
        }
    }
}
}   // namespace f4m_140db6ba0

// @f4 0x140db6d20
namespace f4m_140db6d20 {
extern "C" void FUN_140e74920(void* self, int32_t id);

extern "C" void FUN_140db6d20(void* self, uint8_t enable, uint8_t notify)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint32_t flags = *reinterpret_cast<uint32_t*>(base + 0x440);
    uint8_t current = static_cast<uint8_t>((flags >> 5) & 1);
    if (enable == current) {
        return;
    }
    if (enable != 0) {
        flags |= 0x20U;
    } else {
        flags &= 0xFFFFFFDFU;
    }
    *reinterpret_cast<uint32_t*>(base + 0x440) = flags;
    if (notify == 0) {
        return;
    }
    void* target = *reinterpret_cast<void**>(base + 0x300);
    if (target == nullptr) {
        return;
    }
    FUN_140e74920(target, 0x37);
}
}   // namespace f4m_140db6d20

// @f4 0x140db6d70
namespace f4m_140db6d70 {
// The animation graph interface.  src: modding community (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual bool GetGraphVariableBool(uint32_t variable, bool& value);
};

class GraphActor {
public:
    bool FUN_140db6d70();

    uint8_t unk00[0x48];
    IAnimationGraphManagerHolder graph;
};

// Whether both graph variables 0x1f and 0x20 are set.
bool GraphActor::FUN_140db6d70() {
    bool first = false;
    bool second = true;
    graph.GetGraphVariableBool(0x1f, first);
    graph.GetGraphVariableBool(0x20, second);
    return first && second;
}
}   // namespace f4m_140db6d70
