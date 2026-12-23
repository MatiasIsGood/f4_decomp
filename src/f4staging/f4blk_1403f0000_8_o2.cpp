// src/f4staging/f4blk_1403f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSimpleList.h"

// @f4 0x1403f81c0
namespace f4m_1403f81c0 {
class BSExtraData;
class ExtraDataList;
class TESTopicInfo;

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);

// The say-to-topic-info extra data: the topic info at +0x28.  src: reasoned name (registry getter)
struct ExtraSayToTopicInfo {
    char unknown000[0x28];
    TESTopicInfo* topicInfo;
};

// A reference with its extra data list at +0x100.  src: reasoned name
struct ReferenceWithExtra {
    char unknown000[0x100];
    ExtraDataList* extraList;

    TESTopicInfo* FUN_1403f81c0();
};

// The topic info this reference was told to say, if any.
TESTopicInfo* ReferenceWithExtra::FUN_1403f81c0()
{
    ExtraSayToTopicInfo* extra = (ExtraSayToTopicInfo*)GetSayToTopicInfoExtraData(extraList);
    if (extra)
        return extra->topicInfo;
    return 0;
}
}   // namespace f4m_1403f81c0

// @f4 0x1403f81f0
namespace f4m_1403f81f0 {
uint64_t FUN_14008f5c0(uint64_t);

void FUN_1403f81f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    const uint64_t callResult1 = FUN_14008f5c0(value1);
    if (callResult1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(callResult1 + 0x28) = arg2;
    return;
}
}   // namespace f4m_1403f81f0

// @f4 0x1403f8220
namespace f4m_1403f8220 {
class BSExtraData;
class ExtraDataList;
class DialogueItem;
class SubtitleManager;
class TESObjectREFR;
struct TopicInfo;

enum TOPIC_INFO_RESULT_SCRIPT { TIR_NONE = 0, TIR_YES = 1 };

class BSSoundHandle
{
    uint8_t pad0[0x30];
public:
    bool IsPlaying() const;
    bool Release(bool force);
};
class ExtraSayToTopicInfo
{
    uint8_t pad0[0x20];
public:
    DialogueItem* pDialogueItem;
    uint8_t pad28[8];
    BSSoundHandle sound;
};
struct TopicInfo
{
    uint8_t pad0[0xf4];
    union {
        uint8_t flagsF4;
        volatile uint8_t vflagsF4;
    };
    uint8_t padF5[0x1db];
    void* field2D0;
};
class DialogueItem
{
    uint8_t pad0[0x18];
public:
    void* field18;
    void* field20;
    TopicInfo* pTopicInfo;
    void RunStartSceneOnEndResult();
    void RunResult(TOPIC_INFO_RESULT_SCRIPT result, bool force);
};
struct NestedInfo
{
    uint8_t pad0[0x44];
    union {
        uint8_t flags44;
        volatile uint8_t vflags44;
    };
};
class ExtraDataList
{
    uint8_t pad0[0x100];
public:
    DialogueItem* GetExtraSayToTopicDialogueItem();
};
class SubtitleManager
{
public:
    void HideSubtitle(TESObjectREFR* refr);
};
struct TESForm
{
    uint8_t pad0[0x28];
    uint32_t flags28;
};

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);
bool FUN_141ac81f0(BSSoundHandle* sound);
void FUN_141ac8110(BSSoundHandle* sound);
TESForm* FUN_14042b5a0(void* arg);
void FUN_14047f6e0(TESObjectREFR* refr, unsigned int value);
void* FUN_14047f6b0(TESObjectREFR* refr, unsigned int a, unsigned int b, unsigned int c);

extern void* DAT_143841aa8[];
extern void* DAT_1458d0ae0;

class TESObjectREFR
{
    uint8_t pad0[0xf8];
public:
    ExtraDataList* pExtraList;
    virtual void StopCurrentDialogue(bool aForce);
private:
    void TalkingSequenceStop();
};

struct REFRVTable
{
    uint8_t pad0[0x2e0];
    TESForm* (*GetDialogueTarget)(TESObjectREFR*);
};

// src: PC_PDB_2019 0x1403f8220
void TESObjectREFR::StopCurrentDialogue(bool aForce)
{
    ExtraSayToTopicInfo* extra = (ExtraSayToTopicInfo*)GetSayToTopicInfoExtraData(pExtraList);
    if (extra)
    {
        if (FUN_141ac81f0(&extra->sound))
        {
            if (extra->sound.IsPlaying())
                FUN_141ac8110(&extra->sound);
            extra->sound.Release(true);
            *(void**)&extra->sound = DAT_143841aa8[0];
        }
        if (extra->pDialogueItem)
        {
            extra->pDialogueItem->RunStartSceneOnEndResult();
            ((SubtitleManager*)DAT_1458d0ae0)->HideSubtitle(this);
        }
        DialogueItem* item = pExtraList->GetExtraSayToTopicDialogueItem();
        if (item)
        {
            TopicInfo* topic = item->pTopicInfo;
            if (topic)
            {
                if ((topic->flagsF4 & 1) != 0)
                {
                    unsigned char hi = topic->vflagsF4 >> 7;
                    if (((hi & 1) == 0) && topic->field2D0 == 0)
                {
                    item->RunResult(TIR_YES, false);
                    NestedInfo* nested = (NestedInfo*)item->field18;
                    if (nested)
                    {
                        unsigned char n = nested->vflags44 >> 6;
                        if ((n & 1) != 0)
                        {
                            if ((((REFRVTable*)*(void**)this)->GetDialogueTarget)(this))
                            {
                                void* other = item->field20;
                                TESForm* form = (((REFRVTable*)*(void**)this)->GetDialogueTarget)(this);
                                if (form == FUN_14042b5a0(other))
                                    (((REFRVTable*)*(void**)this)->GetDialogueTarget)(this)->flags28 |= 0x100000;
                            }
                        }
                    }
                    }
                }
            }
        }
        this->TalkingSequenceStop();
    }
    FUN_14047f6e0(this, 0);
    FUN_14047f6b0(this, 0, 0, 0);
}
}   // namespace f4m_1403f8220

// @f4 0x1403f8390
namespace f4m_1403f8390 {
struct SoundHandle {
    bool FUN_141ac81f0() const;
    bool FUN_141ac8150() const;
    bool FUN_141ac8a60(unsigned short milliseconds);
};
struct DialogueItem {
    bool FUN_140ca0e00() const;
    void FUN_140ca0d30(void* response);
};
struct TopicExtra {
    char extraHeader[0x20];
    DialogueItem* item;
    char responseInfo[8];
    SoundHandle sound;
    char playbackState[0x17];
    float fadeSeconds;
};
struct ExtraDataList {
    TopicExtra* FUN_14008f5c0() const;
};
struct ActorData {
    char actorState[0xb8];
    unsigned int flags;
};
struct TESObjectREFR;
struct ReferenceVTable {
    void* baseMethods[92];
    ActorData* (*getActorData)(TESObjectREFR*);
};
struct TESObjectREFR {
    ReferenceVTable* methods;
    char formAndReferenceData[0xf8];
    ExtraDataList* extraList;
    void FadeCurrentDialogue();
};
struct SubtitleManager { void FUN_1412b3220(TESObjectREFR* speaker); };
struct PlayerState { char characterData[0xe00]; unsigned char dialogueFlags; };
struct DialogueManager { char dialogueData[0x53]; bool finished; };
extern SubtitleManager* DAT_1458d0ae0;
extern PlayerState* DAT_145aa4388;
extern DialogueManager* DAT_1458ceb30;
extern int DAT_14371b5e8;

// src: PC_PDB_2019 0x1403f8390
void TESObjectREFR::FadeCurrentDialogue() {
    TopicExtra* extra = extraList->FUN_14008f5c0();
    if (extra && extra->sound.FUN_141ac81f0() && extra->sound.FUN_141ac8150()) {
        extra->sound.FUN_141ac8a60(static_cast<unsigned short>(DAT_14371b5e8));
        DAT_1458d0ae0->FUN_1412b3220(this);
        extra->fadeSeconds = DAT_14371b5e8 * 0.001f;
        if (extra->item->FUN_140ca0e00()) {
            extra->item->FUN_140ca0d30(0);
            ActorData* actor = methods->getActorData(this);
            if (actor)
                actor->flags &= ~0x400u;
            DAT_145aa4388->dialogueFlags &= ~0x20;
            DAT_1458ceb30->finished = true;
        }
    }
}
}   // namespace f4m_1403f8390

// @f4 0x1403f8540
namespace f4m_1403f8540 {
struct FUN_1403f8540_Form {
    uint8_t base[0x1a];
    uint8_t type;
};

class FUN_1403f8540_Actor {
public:
    virtual void Unknown000();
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
    virtual void* GetWeapon();

    uint8_t pad[0xe0 - 8];
    FUN_1403f8540_Form* form;
    uint8_t reserved[0x108 - 0xe8];
    uint16_t level;
};

float FUN_1405ba6f0(FUN_1403f8540_Form* form, FUN_1403f8540_Actor* actor, void* weapon);

extern const float DAT_142c4b198;

// Scales the actor's level by a constant, and by the form's modifier when it is of type 0x2d.
float FUN_1403f8540(FUN_1403f8540_Actor* actor)
{
    float value = (float)actor->level * DAT_142c4b198;
    FUN_1403f8540_Form* form = actor->form;
    if (form && form->type == 0x2d) {
        value *= FUN_1405ba6f0(form, actor, actor->GetWeapon());
    }
    return value;
}
}   // namespace f4m_1403f8540

// @f4 0x1403f8760
namespace f4m_1403f8760 {
extern "C" {
    void FUN_1400960f0(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    void* unk_field_100;
};

void* FUN_1403f8760(TargetObject* self, void* unk_arg1) {
    void* param1 = self->unk_field_100;
    void* param2 = unk_arg1;
    void* param3 = self;

    FUN_1400960f0(param1, param2, param3);

    return unk_arg1;
}
}   // namespace f4m_1403f8760

// @f4 0x1403f8790
namespace f4m_1403f8790 {
extern "C" {
    void FUN_140096130(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    void* unk_field_100;
};

void* FUN_1403f8790(TargetObject* self, void* unk_arg1) {
    void* param1 = self->unk_field_100;
    void* param2 = unk_arg1;
    void* param3 = self;

    FUN_140096130(param1, param2, param3);

    return unk_arg1;
}
}   // namespace f4m_1403f8790

// @f4 0x1403f88e0
namespace f4m_1403f88e0 {
extern "C" void FUN_141b10930(void* lock) throw();
extern "C" void FUN_141b10bf0(void* lock) throw();
extern "C" bool FUN_140080710(void* data, uint8_t type) throw();

struct BSReadWriteLock1403f88e0 {
    uint32_t owningThread;
    uint32_t lockCount;
};

struct BSReadLocker1403f88e0 {
    BSReadLocker1403f88e0(BSReadWriteLock1403f88e0* lock) : lock(lock)
    {
        FUN_141b10930(lock);
    }
    ~BSReadLocker1403f88e0()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
    BSReadWriteLock1403f88e0* lock;
};

struct BaseExtraList1403f88e0 {
    uint8_t unk00[8];
    uint8_t data;
    uint8_t pad09[0x17];
    BSReadWriteLock1403f88e0 lock;
};

class TESObjectREFR {
public:
    void EnsureStartingPosition();
    bool CanBeMoved();

    uint8_t unk20[0xE0];
    uint8_t pad100[0x20];
    BaseExtraList1403f88e0* spExtraList;
    uint8_t padF8[0x260];
};

extern "C" char DAT_145c08da0[];

// src: PC_PDB_2019 0x1403f88e0
void TESObjectREFR::EnsureStartingPosition()
{
    bool canMove = CanBeMoved() || (unk20[0x19] & 1) != 0;
    TESObjectREFR* starting = unk20[0x1A] == 0x41 ? this : nullptr;
    if (!starting && canMove) {
        BaseExtraList1403f88e0* extraList = spExtraList;
        uint8_t hasExtra;
        {
            BSReadLocker1403f88e0 locker(&extraList->lock);
            hasExtra = FUN_140080710(&extraList->data, 0xE);
        }
        if (!hasExtra) {
            typedef void (*MoveFn)(TESObjectREFR*, const char*);
            MoveFn fn = reinterpret_cast<MoveFn>(reinterpret_cast<uint64_t**>(this)[0][0x358 / 8]);
            fn(this, DAT_145c08da0);
        }
    }
}
}   // namespace f4m_1403f88e0

// @f4 0x1403f8980
namespace f4m_1403f8980 {
// src: PC_PDB_2019 0x1403f8980
// TESObjectREFR::CanBeMoved()

extern "C" void* FUN_1401e29d0();

struct TESDataHandler {
    bool IsFormIDCreated(unsigned int id);
};
extern TESDataHandler* DAT_1458cf080;

struct TESObjectREFR {
    bool IsMarker() const;
    bool CanBeMoved();
};

struct KeywordVTable {
    void* slot0;
    bool (*slot1)(void* self, void* kw, void* unused);
};

bool TESObjectREFR::CanBeMoved()
{
    if (DAT_1458cf080->IsFormIDCreated(*(unsigned int*)((char*)this + 0x14)))
        return true;

    int ft = *(unsigned char*)((char*)(*(void**)((char*)this + 0xe0)) + 0x1a);

    switch (ft) {
    case 0x25:
    case 0x28:
    case 0x29:
    case 0x37:
        return false;
    case 0x24:
        if (IsMarker())
            break;
        return false;
    case 0x2a: {
        void* kw = FUN_1401e29d0();
        KeywordVTable* vt = *(KeywordVTable**)((char*)this + 0x50);
        if (vt->slot1((char*)this + 0x50, kw, 0))
            break;
        return false;
    }
    default:
        break;
    }
    return true;
}
}   // namespace f4m_1403f8980

// @f4 0x1403f8a40
namespace f4m_1403f8a40 {
class NiAVObject;
class BGSPrimitive;
class DoorTeleportData;
class hknpBody;

// src: PC_PDB_2019 (struct name)
struct hknpBodyId {
    uint32_t serialAndIndex;
};

// src: PC_PDB_2019 (class name)
class bhkNPCollisionObject {
public:
    // src: PC_PDB_2019 0x141d7f7c0
    hknpBodyId GetBodyId() const;
    // src: PC_PDB_2019 0x141d7f660
    const hknpBody* GetBody() const;
};

// src: PC_PDB_2019 (class name)
class hknpBody {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;
};

namespace bhkUtilFunctions {
    // src: PC_PDB_2019 0x141d8ce70
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
}

// src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 0x140093a10
    BGSPrimitive* GetPrimitive() const;
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class Actor;

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm {
public:
    // src: PC_PDB_2019 0x140405e50
    virtual NiAVObject* Get3D() const;

    // src: PC_PDB_2019 0x14047fc20
    DoorTeleportData* GetTeleport() const;
    // src: PC_PDB_2019 0x1403f8a40
    bool IsDynamic() const;

    // src: reasoned name
    const Actor* AsActor() const;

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
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESForm* objectReference;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;
};

class Actor : public TESObjectREFR {
};

inline const Actor* TESObjectREFR::AsActor() const
{
    return formType == 0x41 ? static_cast<const Actor*>(this) : 0;
}

bool TESObjectREFR::IsDynamic() const
{
    bool dynamic = false;
    NiAVObject* object = Get3D();
    if (object) {
        if (objectReference->formType == 0x20) {
            dynamic = !GetTeleport() && !(objectReference->formType == 0x20 && (formFlags & 0x100));
        } else if (AsActor() || extraList->GetPrimitive()) {
            dynamic = true;
        } else {
            bhkNPCollisionObject* collision = bhkUtilFunctions::FindFirstCollisionObject(object);
            if (collision && collision->GetBodyId().serialAndIndex != 0x7FFFFFFF) {
                dynamic = (collision->GetBody()->flags & 5) == 0;
            }
        }
    }
    return dynamic;
}
}   // namespace f4m_1403f8a40

// @f4 0x1403f8b20
namespace f4m_1403f8b20 {
// Callee: looks up one extra-data entry and passes its payload to the functor.
uint8_t FUN_14008ae40(void* extraData, void* functor);

// Forwards the functor to the extra-data list owned by this reference.
uint8_t FUN_1403f8b20(void* self, void* functor)
{
    return FUN_14008ae40(*(void**)((uint8_t*)self + 0x100), functor);
}
}   // namespace f4m_1403f8b20

// @f4 0x1403f8b40
namespace f4m_1403f8b40 {
// FUN_1403f8b40: tests flag 0x29 of the object's shared data while holding the data's read lock.

struct ReadWriteLock
{
    volatile long writerThread;
    volatile long lockValue;
};

void FUN_141b10930(ReadWriteLock* a_lock) throw();
void FUN_141b10bf0(ReadWriteLock* a_lock) throw();

struct ScopedReadLock
{
    explicit ScopedReadLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        FUN_141b10930(lock);
    }

    ~ScopedReadLock() throw()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    ReadWriteLock* lock;
};

struct FlagSet
{
    unsigned char pad00[0x18];
};

bool FUN_140080710(FlagSet* a_flags, unsigned char a_flag) throw();

struct SharedData
{
    void* unk00;
    FlagSet flags;
    ReadWriteLock lock;
};

struct FlagOwner
{
    unsigned char pad000[0x100];
    SharedData* shared;
};

bool FUN_1403f8b40(FlagOwner* a_owner)
{
    SharedData* shared = a_owner->shared;
    ScopedReadLock locker(&shared->lock);
    return FUN_140080710(&shared->flags, 0x29);
}
}   // namespace f4m_1403f8b40

// @f4 0x1403f8b90
namespace f4m_1403f8b90 {
// src: PC_PDB_2019 0x1403f8b90

extern "C" {
    extern const float DAT_142c48d60;
}

struct NiRefObject {
    void**        vptr;
    volatile long refCount;
};

static inline void addRef(void* p) throw()
{
    _InterlockedIncrement(&((NiRefObject*)p)->refCount);
}

static inline void releaseRef(void* p) throw()
{
    NiRefObject* rc = (NiRefObject*)p;
    long count0 = _InterlockedDecrement(&rc->refCount);
    if (count0 == 0)
        ((void (*)(NiRefObject*))rc->vptr[1])(rc);
}

class NiLight;
class BSLight;
struct ExtraLight;

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) releaseRef(m_pObject); }
    operator T*() const throw() { return m_pObject; }
};

struct REFR_LIGHT {
    NiPointer<NiLight> light;
    NiPointer<BSLight> bsLight;
    float              fDimmer;
};

struct ExtraDataList {
    ExtraLight* SetLight(const REFR_LIGHT&) throw();
};

class TESObjectREFR {
public:
    char pad0[0x100];
    ExtraDataList* spExtraList;
    void SetLight(NiLight* pLight, BSLight* pBSLight) throw();
};

void FUN_1400861c0(ExtraDataList*, REFR_LIGHT*);

void TESObjectREFR::SetLight(NiLight* pLight, BSLight* pBSLight) throw()
{
    REFR_LIGHT l;

    if (pLight) {
        addRef(pLight);
        l.light.m_pObject = pLight;
    }

    BSLight* old = l.bsLight.m_pObject;
    if (old != pBSLight) {
        if (pBSLight) addRef(pBSLight);
        l.bsLight.m_pObject = pBSLight;
        if (old) releaseRef(old);
    }

    l.fDimmer = DAT_142c48d60;
    FUN_1400861c0(spExtraList, &l);
}
}   // namespace f4m_1403f8b90

// @f4 0x1403f8c40
namespace f4m_1403f8c40 {
struct NiAVObject;
struct BSFadeNode;

// Scene-graph object; vtable slot 6 is IsFadeNode, slot 45 is SetAppCulled.
struct NiAVObject
{
    virtual void unknownVirtual00() {}
    virtual void unknownVirtual01() {}
    virtual void unknownVirtual02() {}
    virtual void unknownVirtual03() {}
    virtual void unknownVirtual04() {}
    virtual void unknownVirtual05() {}
    virtual BSFadeNode* IsFadeNode() { return nullptr; }   // src: PDB 1.10.155
    virtual void unknownVirtual07() {}
    virtual void unknownVirtual08() {}
    virtual void unknownVirtual09() {}
    virtual void unknownVirtual10() {}
    virtual void unknownVirtual11() {}
    virtual void unknownVirtual12() {}
    virtual void unknownVirtual13() {}
    virtual void unknownVirtual14() {}
    virtual void unknownVirtual15() {}
    virtual void unknownVirtual16() {}
    virtual void unknownVirtual17() {}
    virtual void unknownVirtual18() {}
    virtual void unknownVirtual19() {}
    virtual void unknownVirtual20() {}
    virtual void unknownVirtual21() {}
    virtual void unknownVirtual22() {}
    virtual void unknownVirtual23() {}
    virtual void unknownVirtual24() {}
    virtual void unknownVirtual25() {}
    virtual void unknownVirtual26() {}
    virtual void unknownVirtual27() {}
    virtual void unknownVirtual28() {}
    virtual void unknownVirtual29() {}
    virtual void unknownVirtual30() {}
    virtual void unknownVirtual31() {}
    virtual void unknownVirtual32() {}
    virtual void unknownVirtual33() {}
    virtual void unknownVirtual34() {}
    virtual void unknownVirtual35() {}
    virtual void unknownVirtual36() {}
    virtual void unknownVirtual37() {}
    virtual void unknownVirtual38() {}
    virtual void unknownVirtual39() {}
    virtual void unknownVirtual40() {}
    virtual void unknownVirtual41() {}
    virtual void unknownVirtual42() {}
    virtual void unknownVirtual43() {}
    virtual void unknownVirtual44() {}
    virtual void SetAppCulled(bool) {}                      // src: PDB 1.10.155

    char reserved[0x100];
    struct FlagsBlock
    {
        unsigned __int64 Flags;
    } m_uFlags;                                             // src: PDB 1.10.155
};

struct BSFadeNode : NiAVObject
{
};

struct TESObjectREFR
{
    void SetLightState(NiAVObject* apObj, bool abStateOn);   // src: PDB 1.10.155
};

extern "C" NiAVObject* FUN_141c93980(NiAVObject* object, const char* name, bool traverse, bool search);
extern "C" void FUN_1427d26b0(BSFadeNode* node, int updateFlags);

extern const char DAT_1458d4fc0[];   // "LightOff"
extern const char DAT_1458d4fa0[];   // "LightOn"

void TESObjectREFR::SetLightState(NiAVObject* apObj, bool abStateOn)
{
    if (apObj == nullptr)
        return;

    if (NiAVObject* lightOff = FUN_141c93980(apObj, DAT_1458d4fc0, true, true))
        lightOff->SetAppCulled(abStateOn);

    if (NiAVObject* lightOn = FUN_141c93980(apObj, DAT_1458d4fa0, true, true))
        lightOn->SetAppCulled(!abStateOn);

    if (((unsigned char)(apObj->m_uFlags.Flags >> 14) & 1) != 0)
    {
        if (BSFadeNode* fadeNode = apObj->IsFadeNode())
            FUN_1427d26b0(fadeNode, -1);
    }
}
}   // namespace f4m_1403f8c40

// @f4 0x1403f8cf0
namespace f4m_1403f8cf0 {
// Callee: looks up one extra-data entry and passes its payload to the functor.
uint8_t FUN_14008fe20(void* extraData, void* functor);

// Forwards the functor to the extra-data list owned by this reference.
uint8_t FUN_1403f8cf0(void* self, void* functor)
{
    return FUN_14008fe20(*(void**)((uint8_t*)self + 0x100), functor);
}
}   // namespace f4m_1403f8cf0

// @f4 0x1403f8d10
namespace f4m_1403f8d10 {
struct BSReadWriteLock_1403f8d10
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1403f8d10
{
    explicit BSAutoWriteLock_1403f8d10(BSReadWriteLock_1403f8d10* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_1403f8d10() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_1403f8d10* lock;
};

bool FUN_140080710(void* list, uint8_t keyword) throw();

struct Data_1403f8d10
{
    char pad0[8];
    char list[0x18];                       // 0x08
    BSReadWriteLock_1403f8d10 lock;        // 0x20
};

struct Owner_1403f8d10
{
    char pad[0x100];
    Data_1403f8d10* data;                  // 0x100

    bool FUN_1403f8d10();
};

bool Owner_1403f8d10::FUN_1403f8d10()
{
    Data_1403f8d10* d = data;
    BSAutoWriteLock_1403f8d10 guard(&d->lock);
    return FUN_140080710(d->list, 0x3f);
}
}   // namespace f4m_1403f8d10

// @f4 0x1403f8d60
namespace f4m_1403f8d60 {
// A reference-counted engine object whose second vtable slot destroys it.
// src: reasoned name (count at +8, second vtable slot).
struct RefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t refCount;      // +0x08
};

// Two references and a weight handed to the helper by address.
// src: reasoned name (the helper may replace either reference).
struct Refs {
    RefObject* first;       // +0x00
    RefObject* second;      // +0x08
    float weight;           // +0x10
};

// The object whose member at +0x100 is passed to the helper.  src: reasoned name.
struct Owner {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    RefObject* member;     // +0x100
};

extern "C" void FUN_14008fe60(void* manager, Refs* refs);

// Adds the held reference to the owner's member at unit weight.  src: reasoned name (call site).
void AddWeightedReference(Owner* owner, RefObject* object)
{
    Refs refs;
    refs.first = nullptr;
    refs.second = nullptr;
    if (object)
    {
        _InterlockedIncrement((long*)&object->refCount);
        refs.first = object;
    }
    refs.weight = 1.0f;
    FUN_14008fe60(owner->member, &refs);

    RefObject* second = refs.second;
    if (second)
    {
        if (_InterlockedDecrement((long*)&second->refCount) == 0)
            second->DeleteThis();
    }
    RefObject* first = refs.first;
    if (first)
    {
        if (_InterlockedDecrement((long*)&first->refCount) == 0)
            first->DeleteThis();
    }
}
}   // namespace f4m_1403f8d60

// @f4 0x1403f8de0
namespace f4m_1403f8de0 {
struct SceneNode_1403f8de0;
struct MainState_1403f8de0;
struct Object_1403f8de0;
struct SceneNodeHolder_1403f8de0;
struct LightForm_1403f8de0;

struct RefCounted_1403f8de0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount; 
};

struct LightData_1403f8de0
{
    RefCounted_1403f8de0* unk00; 
    RefCounted_1403f8de0* unk08; 
};

struct LightStorage_1403f8de0
{
    LightData_1403f8de0 data; 
    uint64_t unk10; 
    uint64_t unk18; 
};

struct SceneNodeHolder_1403f8de0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    SceneNode_1403f8de0* node; 
};

struct LightForm_1403f8de0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint16_t unk18; 
    uint8_t formType; 
};

struct RefrVTable_1403f8de0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440() = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual SceneNodeHolder_1403f8de0* unk460() = 0;
};

struct RefrObject_1403f8de0 : RefrVTable_1403f8de0
{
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
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    uint64_t unkc8; 
    uint64_t unkd0; 
    uint64_t unkd8; 
    LightForm_1403f8de0* lightForm; 
    uint64_t unke8; 
    uint64_t unkf0; 
    uint64_t unkf8; 
    Object_1403f8de0* extraList;
};

extern "C" MainState_1403f8de0* DAT_145aa4278;

bool FUN_140d3ca70(MainState_1403f8de0* main, SceneNode_1403f8de0* node);
uint8_t FUN_14008fe20(void* list, void* lightData);
void FUN_1403216a0(LightForm_1403f8de0* light, const LightData_1403f8de0* lightData, RefrObject_1403f8de0* object, float delta);

// src: PC_PDB_2019 0x1403f8de0
void FUN_1403f8de0(RefrObject_1403f8de0* object, float delta)
{
    SceneNodeHolder_1403f8de0* holder = object->unk460();
    if (!holder)
        return;

    if (!FUN_140d3ca70(DAT_145aa4278, holder->node))
        return;

    LightForm_1403f8de0* form = object->lightForm;
    LightForm_1403f8de0* light = 0;
    if (form->formType == 0x22)
        light = form;

    LightStorage_1403f8de0 storage;
    storage.data.unk00 = 0;
    storage.data.unk08 = 0;

    if (light) {
        if (FUN_14008fe20(object->extraList, &storage.data))
            FUN_1403216a0(light, &storage.data, object, delta);
    }

    RefCounted_1403f8de0* first = storage.data.unk08;
    if (first) {
        long decremented = _InterlockedDecrement(&first->refCount);
        if (decremented == 0)
            first->unk08();
    }

    RefCounted_1403f8de0* second = storage.data.unk00;
    if (second) {
        long decremented = _InterlockedDecrement(&second->refCount);
        if (decremented == 0)
            second->unk08();
    }
}
}   // namespace f4m_1403f8de0

// @f4 0x1403f8eb0
namespace f4m_1403f8eb0 {
struct NiObjectNET;
struct NiAVObject;
struct NiLight;
struct NiPointer_BSLight;
struct TESObjectLIGH;
struct TESObjectREFR;
struct ExtraDataList;

typedef NiAVObject* (__fastcall* GetNodeFn)(TESObjectREFR*);
struct RefrVTable { uint8_t pad00[0x460]; GetNodeFn getNode; };
struct TESForm
{
    RefrVTable* vtbl;
    uint8_t pad08[0x8];
    uint32_t flags10;
    uint8_t pad14[0xdc];
    NiAVObject* nodeF0;
};
struct TESObjectREFR : TESForm
{
    void AddLight();
};
struct BSXFlags { uint8_t pad00[0x18]; uint32_t flags; };
struct BSSimpleListRef { void* item; void* next; };

extern void* DAT_146721b70;
extern TESObjectREFR* DAT_145aa4388;

extern "C" BSXFlags* FUN_141cadef0(NiObjectNET* object);
extern "C" void FUN_140423180(NiAVObject* object, void** visitor);
extern "C" BSSimpleListRef* FUN_140093310(ExtraDataList* extraList);
extern "C" NiLight* FUN_140320a60(TESObjectLIGH* light, TESObjectREFR* refr, NiAVObject* node, bool a4, bool a5, bool a6, NiPointer_BSLight* a7, float a8, bool a9);
extern "C" void FUN_140401640(const TESObjectREFR* refr);

static inline uint8_t getDynBit(NiAVObject* node) {
    uint16_t v = ((uint16_t*)((uint8_t*)node + 0x20))[0];
    uint8_t sh = (uint8_t)(v >> 0xe);
    return sh & 1;
}

// src: PC_PDB_2019 0x1403f8eb0
void TESObjectREFR::AddLight()
{
    TESObjectREFR* self = this;
    uint32_t formFlags = self->flags10;
    uint32_t shifted5 = formFlags >> 5;
    bool bit5 = (shifted5 & 1) != 0;
    if (bit5) return;
    uint32_t shiftedB = formFlags >> 0xb;
    bool bitB = (shiftedB & 1) != 0;
    if (bitB) return;
    uint8_t dynBit = 0;
    bool clearDynamicFlag = false;
    NiAVObject* node = self->nodeF0;
    if (node != nullptr && (dynBit = getDynBit(node)) != 0)
    {
        uint16_t* pf = (uint16_t*)((uint8_t*)node + 0x20);
        *pf = (uint16_t)(*pf & 0xbfff);
        clearDynamicFlag = dynBit != 0;
    }

    NiAVObject* root = self->vtbl->getNode(self);
    if (root != nullptr)
    {
        NiAVObject* flagsNode = self->vtbl->getNode(self);
        BSXFlags* flags = FUN_141cadef0((NiObjectNET*)flagsNode);
        uint32_t fv = 0;
        if (flags != nullptr) { fv = flags->flags; fv &= 0x800; }
        if (fv != 0 || clearDynamicFlag)
        {
            void* visitor0 = DAT_146721b70;
            if (visitor0 != nullptr)
            {
                void* visitor1 = &visitor0;
                NiAVObject* traverseNode = self->vtbl->getNode(self);
                FUN_140423180(traverseNode, &visitor1);
            }
        }
    }

    ExtraDataList* extraList = *(ExtraDataList**)((uint8_t*)self + 0xe0);
    if (extraList == nullptr || *(uint8_t*)((uint8_t*)extraList + 0x1a) != 0x22 || self == DAT_145aa4388)
        return;

    if (FUN_140093310(*(ExtraDataList**)((uint8_t*)self + 0x100)) == nullptr)
        goto generate;
    if (FUN_140093310(*(ExtraDataList**)((uint8_t*)self + 0x100)) == nullptr)
        return;
    BSSimpleListRef* refs = FUN_140093310(*(ExtraDataList**)((uint8_t*)self + 0x100));
    if (refs->next != nullptr)
        return;
    if (refs->item != nullptr)
        return;

generate:
    NiAVObject* lightNode = self->vtbl->getNode(self);
    NiPointer_BSLight* lightPtr = nullptr;
    float brightness = 0.0f;
    FUN_140320a60((TESObjectLIGH*)extraList, self, lightNode, false, false, false, lightPtr, brightness, false);
    FUN_140401640(self);
}
}   // namespace f4m_1403f8eb0
