// src/f4staging/f4blk_140140000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>

// @f4 0x140147050
namespace f4m_140147050 {
struct Object_140147050
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t  formType;   
};

struct Object2_140147050
{
    uint64_t unk00;
    uint64_t unk08;
    void*    pickupSound;   
};

struct GameSettings_140147050
{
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
    void*    unk520;
    void*    unk528;
    void*    unk530;
    void*    unk538;
    void*    unk540;
    void*    unk548;
    void*    unk550;
    void*    unk558;
    void*    unk560;
};

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long vfdelta, void* srctype, void* targettype, int isreference);

extern uint8_t DAT_1436cee18;
extern uint8_t DAT_1436cb140;

GameSettings_140147050* FUN_14006b2a0();

void* FUN_140147050(Object_140147050* form, uint8_t useFallback)
{
    void* result = 0;
    Object2_140147050* sounds = (Object2_140147050*)__RTDynamicCast(
        form, 0, &DAT_1436cb140, &DAT_1436cee18, 0);
    if (sounds != 0)
    {
        result = sounds->pickupSound;
        if (result != 0)
            return result;
    }

    if (!useFallback || form == 0)
        return result;

    GameSettings_140147050* settings;
    switch (form->formType)
    {
    case 0x1d:
        settings = FUN_14006b2a0();
        return settings->unk540;
    case 0x1e:
        settings = FUN_14006b2a0();
        return settings->unk550;
    case 0x21:
        settings = FUN_14006b2a0();
        return settings->unk560;
    case 0x2b:
        settings = FUN_14006b2a0();
        return settings->unk530;
    default:
        settings = FUN_14006b2a0();
        return settings->unk520;
    }
}
}   // namespace f4m_140147050

// @f4 0x140147160
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140147160 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_140147160(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140147160
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x1401471d0
namespace f4m_1401471d0 {
extern void* DAT_142c587c8[];

void** FUN_1401471d0(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142c587c8;
	return apThis;
}
}   // namespace f4m_1401471d0

// @f4 0x1401471f0
namespace f4m_1401471f0 {
struct Self1401471f0 {
    long long unk00;
    long long field08;
};

// src: reasoned — clear a qword field at offset 8
void FUN_1401471f0(Self1401471f0* self)
{
    self->field08 = 0;
}
}   // namespace f4m_1401471f0

// @f4 0x140147200
namespace f4m_140147200 {
// Does nothing (an empty override or callback).
void FUN_140147200()
{
}
}   // namespace f4m_140147200

// @f4 0x140147210
namespace f4m_140147210 {
// src: FO4 RTTI identifies BaseFormComponent and BGSSkinForm.
class BaseFormComponent{public:virtual ~BaseFormComponent();};class BGSSkinForm:public BaseFormComponent{public:void* skin;void FUN_140147210(BaseFormComponent*);};void BGSSkinForm::FUN_140147210(BaseFormComponent* value){BGSSkinForm* other=dynamic_cast<BGSSkinForm*>(value);if(other)skin=other->skin;}
}   // namespace f4m_140147210

// @f4 0x140147260
namespace f4m_140147260 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback140147260_73)(uint64_t);

extern unsigned char DAT_1436d6158[];
extern unsigned char DAT_1436cb140[];

void FUN_140147260(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value101 == 0)) {
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
        outputValue1 = value231;
        const uint64_t callResult361 = FUN_140153690(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
        FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
        const uint32_t value541 = outputValue1;
        const uint64_t callResult581 = FUN_140152c90(value541);
        const uint64_t callResult901 = FUN_142936c62(callResult581, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d6158), 0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult901;
        if (!(callResult901 != 0)) {
            if (!(arg2 == 0)) {
                const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg2);
                (*reinterpret_cast<const MemberCallback140147260_73*>(value1091 + 0x1c8))(arg2);
            }
        }
    }
}
}   // namespace f4m_140147260

// @f4 0x140147320
namespace f4m_140147320 {
extern "C" void* DAT_1436d6130;
extern "C" void* DAT_1436cb140;
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* dstType, int flag);

extern "C" void* FUN_140147320(void* self)
{
    void* result = FUN_142936c62(self, nullptr, &DAT_1436cb140, &DAT_1436d6130, 0);
    if (result != nullptr) {
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 8);
    }
    return nullptr;
}
}   // namespace f4m_140147320

// @f4 0x140147360
namespace f4m_140147360 {
extern "C" void* FUN_142936c62(void* obj, void* typeInfo, void* srcTypeInfo, void* targetTypeInfo, int32_t isReference);
extern "C" void* DAT_1436d6130;
extern "C" void* DAT_1436cb140;
extern "C" uint8_t DAT_142c4bb83;

extern "C" void* FUN_140147360(void* self)
{
    void* result = FUN_142936c62(self, nullptr, &DAT_1436cb140, &DAT_1436d6130, 0);
    if (result != nullptr) {
        void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 8);
        if (inner != nullptr) {
            void** vtable = *reinterpret_cast<void***>(inner);
            typedef void* (*Func)(void*);
            return reinterpret_cast<Func>(vtable[0x1D0 / 8])(inner);
        }
    }
    return &DAT_142c4bb83;
}
}   // namespace f4m_140147360

// @f4 0x1401473c0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_1401473c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_1401473c0(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401473c0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140147480
namespace f4m_140147480 {
extern "C" {
    void FUN_142936d38(void* dest, const void* src, size_t count);
}

void* FUN_140147480(void* self) {
    memset(self, 0, 0x170);
    return self;
}
}   // namespace f4m_140147480

// @f4 0x1401474b0
namespace f4m_1401474b0 {
// Does nothing (an empty override or callback).
void FUN_1401474b0()
{
}
}   // namespace f4m_1401474b0

// @f4 0x1401474c0
namespace f4m_1401474c0 {
class TESForm;
struct FormMethods {
    void* inherited[68];
    void* (*GetObjectTemplate)(TESForm*);
    void* (*GetPreviewTransform)(TESForm*);
    void* (*GetAttachParent)(TESForm*);
};
class TESForm {
public:
    virtual ~TESForm();
    FormMethods& Methods() { return **reinterpret_cast<FormMethods**>(this); }
};
class TESAIForm {};
class TESActorBaseData {};
class TESAttackDamageForm {};
class TESBipedModelForm {};
class BGSBipedObjectForm {};
class TESDescription {};
class TESEnchantableForm {};
class TESFullName {};
class TESHealthForm {};
class TESTexture {};
class TESLeveledList {};
class TESModel {};
class TESProduceForm {};
class TESRaceForm {};
class TESSpellList {};
class TESValueForm {};
class TESWeightForm {};
class TESReactionForm {};
class BGSIdleCollection {};
class BGSDestructibleObjectForm {};
class BGSEquipType {};
class TESImageSpaceModifiableForm {};
template<int Count> class TESImageSpaceModifiableCountForm {};
class BGSMessageIcon {};
class BGSPickupPutdownSounds {};
class BGSSkinForm {};
class BGSKeywordForm {};
class BGSBlockBashData {};
class BGSMenuDisplayObject {};
class BGSAttackDataForm {};
class BGSOverridePackCollection {};
class BGSPerkRankArray {};
class BGSInstanceNamingRulesForm {};
class BGSPropertySheet {};

extern void* FUN_140154b60(TESForm*, unsigned);

struct FormComponents {
    TESForm* form;
    TESAIForm* aiForm;
    TESActorBaseData* actorBaseData;
    TESAttackDamageForm* attackDamageForm;
    TESBipedModelForm* bipedModelForm;
    void* ccntComponent;
    TESDescription* description;
    TESEnchantableForm* enchantableForm;
    TESFullName* fullName;
    TESHealthForm* healthForm;
    TESTexture* texture;
    TESLeveledList* leveledList;
    TESModel* model;
    TESProduceForm* produceForm;
    TESRaceForm* raceForm;
    BGSBipedObjectForm* bipedObjectForm;
    TESSpellList* spellList;
    TESValueForm* valueForm;
    TESWeightForm* weightForm;
    TESReactionForm* reactionForm;
    BGSIdleCollection* idleCollection;
    BGSDestructibleObjectForm* destructibleObjectForm;
    BGSEquipType* equipType;
    void* reservedComponent;
    TESImageSpaceModifiableForm* imageSpaceModifiableForm;
    TESImageSpaceModifiableCountForm<4>* imageSpaceModifiableCountFormFour;
    BGSMessageIcon* messageIcon;
    BGSPickupPutdownSounds* pickupPutdownSounds;
    BGSSkinForm* skinForm;
    BGSKeywordForm* keywordForm;
    BGSBlockBashData* blockBashData;
    BGSMenuDisplayObject* menuDisplayObject;
    BGSAttackDataForm* attackDataForm;
    BGSOverridePackCollection* overridePackCollection;
    BGSPerkRankArray* perkRankArray;
    void* appaComponent;
    void* objtComponent;
    void* ptrnComponent;
    void* cmfiComponent;
    BGSInstanceNamingRulesForm* instanceNamingRulesForm;
    void* cprsComponent;
    void* cflrComponent;
    void* cntrComponent;
    void* ccusComponent;
    void* catcComponent;
    void* feimComponent;
};

void FUN_1401474c0(FormComponents* parts, TESForm* form)
{
    memset(parts, 0, sizeof(*parts));
    parts->form = form;
    parts->aiForm = dynamic_cast<TESAIForm*>(form);
    parts->actorBaseData = dynamic_cast<TESActorBaseData*>(form);
    parts->attackDamageForm = dynamic_cast<TESAttackDamageForm*>(form);
    parts->bipedModelForm = dynamic_cast<TESBipedModelForm*>(form);
    parts->bipedObjectForm = dynamic_cast<BGSBipedObjectForm*>(form);
    parts->cflrComponent = FUN_140154b60(form, 'RLFC');
    parts->ccntComponent = FUN_140154b60(form, 'TNCC');
    parts->appaComponent = FUN_140154b60(form, 'APPA');
    parts->objtComponent = FUN_140154b60(form, 'TJBO');
    if (!parts->objtComponent) parts->objtComponent = form->Methods().GetObjectTemplate(form);
    parts->ptrnComponent = FUN_140154b60(form, 'NRTP');
    if (!parts->ptrnComponent) parts->ptrnComponent = form->Methods().GetPreviewTransform(form);
    parts->cmfiComponent = FUN_140154b60(form, 'IFMC');
    parts->description = dynamic_cast<TESDescription*>(form);
    parts->enchantableForm = dynamic_cast<TESEnchantableForm*>(form);
    parts->fullName = dynamic_cast<TESFullName*>(form);
    parts->healthForm = dynamic_cast<TESHealthForm*>(form);
    parts->texture = dynamic_cast<TESTexture*>(form);
    parts->leveledList = dynamic_cast<TESLeveledList*>(form);
    parts->model = dynamic_cast<TESModel*>(form);
    parts->produceForm = dynamic_cast<TESProduceForm*>(form);
    parts->raceForm = dynamic_cast<TESRaceForm*>(form);
    parts->spellList = dynamic_cast<TESSpellList*>(form);
    parts->valueForm = dynamic_cast<TESValueForm*>(form);
    parts->weightForm = dynamic_cast<TESWeightForm*>(form);
    parts->reactionForm = dynamic_cast<TESReactionForm*>(form);
    parts->idleCollection = dynamic_cast<BGSIdleCollection*>(form);
    parts->destructibleObjectForm = dynamic_cast<BGSDestructibleObjectForm*>(form);
    parts->equipType = dynamic_cast<BGSEquipType*>(form);
    parts->imageSpaceModifiableForm = dynamic_cast<TESImageSpaceModifiableForm*>(form);
    parts->imageSpaceModifiableCountFormFour = dynamic_cast<TESImageSpaceModifiableCountForm<4>*>(form);
    parts->messageIcon = dynamic_cast<BGSMessageIcon*>(form);
    parts->pickupPutdownSounds = dynamic_cast<BGSPickupPutdownSounds*>(form);
    parts->skinForm = dynamic_cast<BGSSkinForm*>(form);
    parts->keywordForm = dynamic_cast<BGSKeywordForm*>(form);
    parts->blockBashData = dynamic_cast<BGSBlockBashData*>(form);
    parts->menuDisplayObject = dynamic_cast<BGSMenuDisplayObject*>(form);
    parts->attackDataForm = dynamic_cast<BGSAttackDataForm*>(form);
    parts->overridePackCollection = dynamic_cast<BGSOverridePackCollection*>(form);
    parts->perkRankArray = dynamic_cast<BGSPerkRankArray*>(form);
    parts->instanceNamingRulesForm = dynamic_cast<BGSInstanceNamingRulesForm*>(form);
    parts->cprsComponent = FUN_140154b60(form, 'SRPC');
    if (!parts->cprsComponent) parts->cprsComponent = dynamic_cast<BGSPropertySheet*>(form);
    parts->cntrComponent = FUN_140154b60(form, 'RTNC');
    parts->ccusComponent = FUN_140154b60(form, 'SUCC');
    parts->catcComponent = FUN_140154b60(form, 'CTAC');
    if (!parts->catcComponent) parts->catcComponent = form->Methods().GetAttachParent(form);
    parts->feimComponent = FUN_140154b60(form, 'MIEF');
}
}   // namespace f4m_1401474c0

// @f4 0x140147ac0
namespace f4m_140147ac0 {
extern "C" void FUN_140147ac0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint64_t count = 0x2E;
    do {
        void* obj = *reinterpret_cast<void**>(p);
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            typedef void (*Func)(void*);
            Func fn = reinterpret_cast<Func>(vtable[2]);
            fn(obj);
        }
        p += 8;
    } while (--count);
}
}   // namespace f4m_140147ac0

// @f4 0x140147b00
namespace f4m_140147b00 {
struct Cls_140147b00 {
    void* ptr;
};

extern "C" void FUN_140147b00(Cls_140147b00* self)
{
    Cls_140147b00* p = self;
    uint64_t count = 0x2E;
    do {
        void* obj = p->ptr;
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[3])(obj);
        }
        ++p;
    } while (--count);
}
}   // namespace f4m_140147b00

// @f4 0x140147b40
namespace f4m_140147b40 {
struct LinkedComponent
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Relink(LinkedComponent* source, LinkedComponent* root);
    virtual void Copy(LinkedComponent* source);
};

struct ComponentSlotSet
{
    LinkedComponent* components[46];
    void CopyAndRelink(ComponentSlotSet* source);
};

// src: reasoned name; copies 46 optional component slots and relinks each to the destination root.
void ComponentSlotSet::CopyAndRelink(ComponentSlotSet* sourceSet)
{
    if (sourceSet) {
        LinkedComponent** source = sourceSet->components;
        LinkedComponent** destination = components;
        LinkedComponent** root = destination;
        size_t remaining = 46;
        do {
            if (*destination && *source) {
                (*destination)->Copy(*source);
                if (*root)
                    (*destination)->Relink(*source, *root);
            }
            ++destination;
            ++source;
        } while (--remaining);
    }
}
}   // namespace f4m_140147b40

// @f4 0x140147bd0
namespace f4m_140147bd0 {
struct RecordVisitor;
struct RecordGroup {
    virtual void Release();
    virtual void Clear();
    virtual uint32_t GetSize();
    virtual bool IsEmpty();
    virtual void Accept(RecordVisitor*);
};

struct RecordGroups {
    RecordGroup* groups[46];
};

void FUN_140147bd0(const RecordGroups* collection, RecordVisitor* visitor)
{
    if (visitor) {
        RecordGroup* const* slot = collection->groups;
        size_t remaining = sizeof(collection->groups) / sizeof(*slot);
        do {
            RecordGroup* group = *slot;
            if (group)
                group->Accept(visitor);
            ++slot;
        } while (--remaining);
    }
}
}   // namespace f4m_140147bd0

// @f4 0x140147d40
namespace f4m_140147d40 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140147d40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140147d40

// @f4 0x140147d90
namespace f4m_140147d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140147d90(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140147d90

// @f4 0x140147e00
namespace f4m_140147e00 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140147e00(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140147e00

// @f4 0x140147e60
namespace f4m_140147e60 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140147e60(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140147e60
