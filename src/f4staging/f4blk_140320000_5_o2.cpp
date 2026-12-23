// src/f4staging/f4blk_140320000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1403250f0
namespace f4m_1403250f0 {
struct Float3
{
    float x;
    float y;
    float z;
};

struct Source
{
    uint8_t unknown000[0x20];
    int16_t unknown020;
    int16_t unknown022;
    int16_t unknown024;

    Float3 FUN_1403250f0() const;
};

Float3 Source::FUN_1403250f0() const
{
    Float3 result;
    result.x = static_cast<float>(unknown020);
    result.y = static_cast<float>(unknown022);
    result.z = static_cast<float>(unknown024);
    return result;
}
}   // namespace f4m_1403250f0

// @f4 0x140325130
namespace f4m_140325130 {
struct Result
{
    float unknown000;
    float unknown004;
    float unknown008;
};

struct Object
{
    uint8_t unknown000[0x26];
    int16_t unknown026;
    int16_t unknown028;
    int16_t unknown02a;

    Result FUN_140325130();
};

Result Object::FUN_140325130()
{
    Result result;
    result.unknown000 = static_cast<float>(unknown026);
    result.unknown004 = static_cast<float>(unknown028);
    result.unknown008 = static_cast<float>(unknown02a);
    return result;
}
}   // namespace f4m_140325130

// @f4 0x140325200
namespace f4m_140325200 {
class AlchemyItem;

bool FUN_140325200(const AlchemyItem*)
{
    return false;
}
}   // namespace f4m_140325200

// @f4 0x140325210
namespace f4m_140325210 {
// Does nothing (an empty override or callback).
void FUN_140325210()
{
}
}   // namespace f4m_140325210

// @f4 0x140325220
namespace f4m_140325220 {
uint64_t FUN_1401316e0(uint64_t);
uint64_t FUN_1401317f0(uint64_t, uint64_t, uint32_t);

void FUN_140325220(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult241 = FUN_1401316e0(arg2);
        if (!(static_cast<uint32_t>(callResult241) != 0x444e424f)) {
            FUN_1401317f0(arg2, arg1 + 0x20, 12);
        }
    }
}
}   // namespace f4m_140325220

// @f4 0x140325270
namespace f4m_140325270 {
struct Record_140325270
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48;
    unsigned __int64 member;
};
extern void FUN_140054a20(void* member, void* source);

// src: reasoned - forwards a nonnull source to the embedded member's loader.
void LoadMemberIfSourcePresent(Record_140325270* record, void* source)
{
    if (source)
        FUN_140054a20(&record->member, source);
}
}   // namespace f4m_140325270

// @f4 0x140325290
namespace f4m_140325290 {
struct UnkObject {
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
    uint8_t unk60;
};

void* FUN_140325290(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_140325290

// @f4 0x1403252a0
namespace f4m_1403252a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

void FUN_140055050(void*);

void FUN_1403252a0(Object* apArg1)
{
    FUN_140055050(&apArg1->m60);
}
}   // namespace f4m_1403252a0

// @f4 0x140325540
namespace f4m_140325540 {
struct AlchemyItem
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void* Slot78(void* a, void* b, uint32_t c);

    void* FUN_140325540(void* a, void* b);
};

void* AlchemyItem::FUN_140325540(void* a, void* b)
{
    return Slot78(a, b, 0);
}
}   // namespace f4m_140325540

// @f4 0x140325560
namespace f4m_140325560 {
class Object;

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
	virtual unsigned __int64 V85();
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140325920(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void FUN_140325560(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x64;
	unsigned __int64 r0 = apThis->V85();
	FUN_140325920(apThis, auiArg1, r0, auiArg2, (unsigned char)((unsigned char)auiArg3));
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_140325560

// @f4 0x1403255f0
namespace f4m_1403255f0 {
// FUN_1403255f0: AlchemyItem, virtual function slot 82 (src: RTTI owner tag).
// Calls FUN_1401605e0 on the item and forwards its result to the virtual
// function stored at vtable offset 0x2f8.

struct AlchemyItemVTable {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    void* (*slot2f8)(void* self, void* arg);
};

struct AlchemyItem { AlchemyItemVTable* vtable; };


extern "C" void* FUN_1401605e0(AlchemyItem* self);

void* FUN_1403255f0(AlchemyItem* self) {
    AlchemyItemVTable* vt = self->vtable;
    void* arg = FUN_1401605e0(self);
    return vt->slot2f8(self, arg);
}
}   // namespace f4m_1403255f0

// @f4 0x140325630
namespace f4m_140325630 {
extern __declspec(thread) volatile int DAT_146a8c9c0;
bool MagicItem_SyncThreadMemoryContext() { DAT_146a8c9c0 = DAT_146a8c9c0; return true; }
}   // namespace f4m_140325630

// @f4 0x140325660
namespace f4m_140325660 {
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

class TESBoundObject;

class Actor : public TESObjectREFR {
public:
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual void Unknown140();
    virtual void Unknown141();
    virtual void Unknown142();
    virtual void Unknown143();
    virtual void Unknown144();
    virtual void Unknown145();
    virtual void Unknown146();
    virtual void Unknown147();
    virtual void Unknown148();
    virtual void Unknown149();
    virtual void Unknown150();
    virtual void Unknown151();
    virtual void Unknown152();
    virtual void Unknown153();
    virtual void Unknown154();
    virtual void Unknown155();
    virtual void Unknown156();
    virtual void Unknown157();
    virtual void Unknown158();
    virtual void Unknown159();
    virtual void Unknown160();
    virtual void Unknown161();
    virtual void Unknown162();
    virtual void Unknown163();
    virtual void Unknown164();
    virtual void Unknown165();
    virtual void Unknown166();
    virtual void Unknown167();
    virtual void Unknown168();
    virtual void Unknown169();
    virtual void Unknown170();
    virtual void Unknown171();
    virtual void Unknown172();
    virtual void Unknown173();
    virtual void Unknown174();
    virtual void Unknown175();
    virtual void Unknown176();
    virtual void Unknown177();
    virtual void Unknown178();
    virtual void Unknown179();
    virtual void Unknown180();
    virtual void Unknown181();
    virtual void Unknown182();
    virtual void Unknown183();
    virtual void Unknown184();
    virtual void Unknown185();
    virtual void Unknown186();
    virtual void Unknown187();
    virtual void Unknown188();
    virtual void Unknown189();
    virtual void Unknown190();
    virtual void Unknown191();
    virtual void Unknown192();
    virtual void Unknown193();
    virtual void Unknown194();
    virtual void Unknown195();
    virtual void Unknown196();
    virtual void Unknown197();
    virtual void Unknown198();
    virtual void Unknown199();
    virtual void Unknown200();
    virtual void Unknown201();
    virtual void Unknown202();
    virtual void Unknown203();
    virtual void Unknown204();
    virtual void Unknown205();
    virtual void Unknown206();
    virtual void Unknown207();
    virtual void Unknown208();
    virtual void Unknown209();
    virtual void Unknown210();
    virtual void Unknown211();
    virtual void Unknown212();
    virtual void Unknown213();
    virtual void Unknown214();
    virtual void Unknown215();
    virtual void Unknown216();
    virtual void Unknown217();
    virtual void Unknown218();
    virtual void Unknown219();
    virtual void Unknown220();
    virtual void Unknown221();
    virtual void Unknown222();
    virtual void Unknown223();
    virtual void Unknown224();
    virtual void Unknown225();
    virtual void Unknown226();
    virtual void Unknown227();
    virtual void Unknown228();
    virtual void Unknown229();
    virtual void Unknown230();
    virtual void Unknown231();
    virtual void Unknown232();
    virtual void Unknown233();
    virtual void Unknown234();
    virtual void Unknown235();
    virtual void EquipItem(TESBoundObject* item, uint32_t count, bool silent);
};

class AlchemyItem {
public:
    bool FUN_140325660(TESBoundObject* item, TESObjectREFR* target, void* unused, uint32_t count);
};

// Applies the item to the target when it is an actor, through the actor's equip slot; false otherwise.
bool AlchemyItem::FUN_140325660(TESBoundObject* item, TESObjectREFR* target, void* unused, uint32_t count)
{
    Actor* actor = dynamic_cast<Actor*>(target);
    if (actor && item) {
        actor->EquipItem(item, count, true);
        return true;
    }
    return false;
}
}   // namespace f4m_140325660

// @f4 0x1403256d0
namespace f4m_1403256d0 {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool IsCrimeToActivate();
    const char* GetDisplayFullName();

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
};

class TESObject : public TESForm
{
};

class ExtraDataList
{
public:
    short GetCount() const;
};

class DynamicMemoryManagementPol;
template <class T, int N, class Policy>
class BSStringT
{
public:
    int SPrintF(const char* format, ...);
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

enum ENUM_FORM_ID : int;
class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID type);
};

class TESBoundObject : public TESObject
{
public:
    virtual bool GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString);
};

extern SettingT<GameSettingCollection> sTake;
extern SettingT<GameSettingCollection> sSteal;

// src: PC_PDB_2019 0x1403256d0
bool TESBoundObject::GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString)
{
    bool canTake = TESContainer::ContainerCanHoldType(static_cast<ENUM_FORM_ID>(cFormType));
    if (canTake && apItemActivated)
    {
        int count = apItemActivated->spExtraList.pPtr->GetCount();
        bool crime = apItemActivated->IsCrimeToActivate();
        if (count > 1)
            arstrResultString.SPrintF("%s\n%s (%i)", apItemActivated->GetDisplayFullName(),
                                      crime ? sSteal.uValue.str : sTake.uValue.str, count);
        else
            arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(),
                                      crime ? sSteal.uValue.str : sTake.uValue.str);
    }
    return canTake;
}
}   // namespace f4m_1403256d0

// @f4 0x1403257b0
namespace f4m_1403257b0 {
struct Source
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

extern float DAT_142c49180;
extern void* DAT_145aa4388;

void FUN_140e3a4d0(void* object, void* source, uint32_t count, uint32_t flags, void* data, void* context, uint8_t first, uint8_t second, uint8_t third, uint8_t fourth);

uint32_t FUN_1403257b0(void* object, Source* source, uint8_t enabled, uint32_t mode, float value)
{
    if (enabled != 0)
    {
        if (value > DAT_142c49180)
        {
            FUN_140e3a4d0(source->unknown300, source, 4, 0x16, DAT_145aa4388, nullptr, 0, 0, 1, 0);
            return 3;
        }
    }
    return 0;
}
}   // namespace f4m_1403257b0

// @f4 0x140325830
namespace f4m_140325830 {
class TESForm;
struct Mesh;

const char* FUN_1401605e0(TESForm* form);
Mesh* FUN_140137540(const char* path);

Mesh* FUN_140325830(TESForm* form)
{
    const char* modelPath = FUN_1401605e0(form);
    char path[260];
    strcpy_s(path, sizeof(path), "Data\\Meshes\\");
    strcat_s(path, sizeof(path), modelPath);

    const size_t pathLength = strlen(path);
    strcpy_s(path + pathLength - 4, sizeof(path) - pathLength, "_lod.NIF");
    return FUN_140137540(path);
}
}   // namespace f4m_140325830
