// src/f4staging/f4blk_140340000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"

// @f4 0x14034a2c0
namespace f4m_14034a2c0 {
// src: PC_PDB_2019 0x14034a2c0

class TESFile {
public:
    uint8_t unk00[0x2b0];
    uint16_t formVersion;

    bool GetChunkData(void* data, uint32_t maxSize);
};

namespace TESObjectWEAP {

struct Data {
    uint8_t unk00[0x78];
    uint64_t val78;
    uint8_t unk80[0x68];
    uint32_t valE8;
    uint8_t unkEC[0x18];
    float val104;
    uint8_t unk108[8];
    uint32_t flags110;

    void LoadCriticalData(TESFile* file);
};

struct ChunkReader {
    uint8_t buf[0x20];
    uint8_t* ptr;
    uint16_t unk28;

    uint8_t ReadByte() {
        return *ptr++;
    }
    void Skip(int n) {
        ptr += n;
    }
    void Read4(uint8_t* dst) {
        dst[0] = ReadByte();
        dst[1] = ReadByte();
        dst[2] = ReadByte();
        dst[3] = ReadByte();
    }
};

void Data::LoadCriticalData(TESFile* file) {
    ChunkReader r;
    r.unk28 = 0;
    r.ptr = r.buf;
    file->GetChunkData(r.buf, 0x20);
    uint16_t ver = file->formVersion;
    bool oldVer = ver < 0x2e;
    if (ver < 0x75) {
        r.Skip(2);
    } else {
        r.Read4(reinterpret_cast<uint8_t*>(&val104));
    }
    if (oldVer) {
        r.Skip(2);
    }
    r.Read4(reinterpret_cast<uint8_t*>(&valE8));
    if (oldVer) {
        bool b = r.ReadByte() != 0;
        if (b) {
            flags110 |= 0x100;
        }
        r.Skip(3);
    }
    uint32_t v78;
    r.Read4(reinterpret_cast<uint8_t*>(&v78));
    val78 = v78;
}

}
}   // namespace f4m_14034a2c0

// @f4 0x14034a410
namespace f4m_14034a410 {
struct PluginFile;
struct SoundDescriptor;

class SpellItem : public TESForm {};
class TESAmmo : public TESForm {};
class TESLevItem : public TESForm {};
class BGSImpactDataSet : public TESForm {};
class BGSAimModel : public TESForm {};
class BGSZoomData : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSProjectile : public TESForm {};

PluginFile* FUN_140153690(TESForm* form, int index);
void FUN_1401549f0(uint32_t* id, PluginFile* file);
TESForm* FUN_140152c90(uint32_t id);
SoundDescriptor* FUN_14082f6b0(uint32_t id);

template <class T>
union FormLink
{
    uint32_t id;
    T* form;

    void Resolve(TESForm* owner, uint32_t& formId)
    {
        formId = id;
        if (formId && owner)
        {
            FUN_1401549f0(&formId, FUN_140153690(owner, -1));
            form = dynamic_cast<T*>(FUN_140152c90(formId));
        }
    }

    void Resolve(TESForm* owner)
    {
        uint32_t formId;
        Resolve(owner, formId);
    }
};

template<>
inline void FormLink<SoundDescriptor>::Resolve(TESForm* owner, uint32_t& formId)
{
    formId = id;
    if (formId && owner) {
        FUN_1401549f0(&formId, FUN_140153690(owner, -1));
        form = FUN_14082f6b0(formId);
    }
}

struct RangedWeaponData {
    FormLink<BGSProjectile> projectile;
};

struct WeaponInstance {
    void* methods;
    uint32_t references;
    FormLink<SoundDescriptor> attackSound;
    FormLink<SoundDescriptor> firstPersonAttackSound;
    FormLink<SoundDescriptor> attackLoopSound;
    FormLink<SoundDescriptor> failedAttackSound;
    FormLink<SoundDescriptor> idleSound;
    FormLink<SoundDescriptor> equipSound;
    FormLink<SoundDescriptor> unequipSound;
    FormLink<SoundDescriptor> fastEquipSound;
    void* bashData;
    FormLink<BGSImpactDataSet> impactData;
    FormLink<TESLevItem> npcAmmoList;
    FormLink<TESAmmo> ammo;
    void* equipSlot;
    FormLink<SpellItem> spellEffect;
    void* keywords;
    FormLink<BGSAimModel> aimModel;
    FormLink<BGSZoomData> zoomData;
    RangedWeaponData* rangedData;
    void* enchantments;
    void* materialSwaps;
    void* damageTypes;
    void* actorValues;
    float attackTime, reloadSpeed, speed, reach, minimumRange, maximumRange, attackDelay;
    unsigned char otherWeaponStats[0x44];
    FormLink<ActorValueInfo> skill;
    FormLink<ActorValueInfo> resistance;
};

// Normalize weapon data and resolve the file-local references in the instance.
void FUN_14034a410(WeaponInstance* weapon, TESForm* owner)
{
    if (weapon->speed <= 0) weapon->speed = 1;
    if (weapon->reloadSpeed <= 0) weapon->reloadSpeed = 1;
    if (weapon->attackDelay < 0) weapon->attackDelay = 0;
    if (weapon->reach <= 0) weapon->reach = 1;
    uint32_t formId;
    weapon->ammo.Resolve(owner, formId);
    weapon->npcAmmoList.Resolve(owner, formId);
    weapon->attackSound.Resolve(owner, formId);
    weapon->firstPersonAttackSound.Resolve(owner, formId);
    weapon->attackLoopSound.Resolve(owner, formId);
    weapon->failedAttackSound.Resolve(owner, formId);
    weapon->idleSound.Resolve(owner, formId);
    weapon->equipSound.Resolve(owner, formId);
    weapon->unequipSound.Resolve(owner, formId);
    weapon->fastEquipSound.Resolve(owner, formId);
    weapon->spellEffect.Resolve(owner, formId);
    weapon->impactData.Resolve(owner, formId);
    weapon->aimModel.Resolve(owner, formId);
    weapon->zoomData.Resolve(owner, formId);
    if (weapon->skill.form) weapon->skill.Resolve(owner, formId);
    if (weapon->resistance.form) weapon->resistance.Resolve(owner, formId);
    if (weapon->rangedData && weapon->rangedData->projectile.form)
        weapon->rangedData->projectile.Resolve(owner, formId);
}
}   // namespace f4m_14034a410

// @f4 0x14034a920
namespace f4m_14034a920 {
// The list of attach points an item offers for modifications.
class AttachParentArray : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

namespace BGSMod { namespace Template {
class Items : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18;
};
}}

class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28;
    BGSMod::Template::Items objectTemplate;   // 0x30
    uint64_t unk50, unk58, unk60;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class TESIcon : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPreloadable : public BaseFormComponent
{
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

// The first part of the class: up to the components this function returns.
class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    uint64_t unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0;
    uint64_t unk1D8, unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210;
    uint64_t unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250;
    uint64_t unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290;
    uint64_t unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8, unk2D0;
    uint64_t unk2D8, unk2E0;
    AttachParentArray attachParents;   // 0x2e8
};

enum COMPONENT_ID
{
    COMPONENT_ID_APPA = 0x41505041,   // the attach parent points
    COMPONENT_ID_OBJT = 0x544a424f,   // the object template
    COMPONENT_ID_CINR = 0x524e4943,   // the instance naming rules
    COMPONENT_ID_CKWD = 0x44574b43,   // the keywords
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a weapon, or null.
BaseFormComponent* GetComponentsWEAP(TESForm* form, unsigned int componentID)
{
    TESObjectWEAP* const item = static_cast<TESObjectWEAP*>(form);
    if (componentID == COMPONENT_ID_APPA)
        return &item->attachParents;
    if (componentID == COMPONENT_ID_OBJT)
        return &item->objectTemplate;
    if (componentID == COMPONENT_ID_CINR)
        return static_cast<BGSInstanceNamingRulesForm*>(item);
    if (componentID == COMPONENT_ID_CKWD)
        return static_cast<BGSKeywordForm*>(item);
    return 0;
}
}   // namespace f4m_14034a920

// @f4 0x14034a970
namespace f4m_14034a970 {
void FUN_14035a900(void* owner, void* object);

extern unsigned char DAT_1458e3e90[];

void FUN_14034a970(void* object)
{
    FUN_14035a900(DAT_1458e3e90, object);
}
}   // namespace f4m_14034a970

// @f4 0x14034a990
namespace f4m_14034a990 {
extern unsigned char DAT_1458e3e90[];
void FUN_14035b3d0(void*, void*);

void FUN_14034a990(void* first)
{
    FUN_14035b3d0(DAT_1458e3e90, first);
}
}   // namespace f4m_14034a990

// @f4 0x14034a9b0
namespace f4m_14034a9b0 {
// src: reasoned name

extern unsigned char DAT_1458e3e90[];
void* FUN_14035a1e0(void*, void*);

void* FUN_14034a9b0(char* rcx)
{
    return FUN_14035a1e0(DAT_1458e3e90, rcx);
}
}   // namespace f4m_14034a9b0

// @f4 0x14034aec0
namespace f4m_14034aec0 {
extern void* DAT_142c4c1b8[];
extern void* DAT_142c6fd58[];
extern void* DAT_142c7f458[];
extern void* DAT_142c7f798[];
extern void* DAT_142c7f7e8[];
extern void* DAT_142c7f848[];
extern void* DAT_142c7f8a8[];
extern void* DAT_142c7f8f8[];
extern void* DAT_142c7f938[];
extern void* DAT_142c7f988[];
extern void* DAT_142c7f9d8[];
extern void* DAT_142c7fa18[];
extern void* DAT_142c7fa58[];
extern void* DAT_142c7fa98[];
extern void* DAT_142c7fae0[];
extern void* DAT_142c7fb08[];
extern void* DAT_142c7fb48[];
extern void* DAT_142c7f3b8[];
struct Part70{void* field00;void FUN_1401b2cf0();};
struct Part78{void* field00; void* field08; void* field10; void* field18; void* field20; void* field28; void* field30; void* field38;void FUN_140052c50();};
struct Partb8{void* field00; void* field08;void FUN_14015aed0();};
struct Partc8{void* field00; void* field08; void* field10;void FUN_140150420();};
struct Parte0{void* field00; void* field08;void FUN_140139560();};
struct Partf0{void* field00; void* field08;void FUN_14013f3b0();};
struct Part108{void* field00; void* field08; void* field10;void FUN_140142540();};
struct Part120{void* field00; void* field08; void* field10;void FUN_140146df0();};
struct Part138{void* field00; void* field08; void* field10;void FUN_140138df0();};
struct Part150{void* field00; void* field08; void* field10; void* field18;void FUN_140140f00();};
struct Part170{void* field00; void* field08; void* field10;void FUN_14014fa00();};
struct Part188{void* field00; void* field08;void FUN_140049fc0();};
struct Part198{void* field00; void* field08; void* field10; void* field18; void* field20; void* field28; void* field30; void* field38; void* field40; void* field48; void* field50; void* field58; void* field60; void* field68; void* field70; void* field78; void* field80; void* field88; void* field90; void* field98; void* fielda0; void* fielda8; void* fieldb0; void* fieldb8; void* fieldc0; void* fieldc8; void* fieldd0; void* fieldd8; void* fielde0; void* fielde8; void* fieldf0; void* fieldf8; void* field100; void* field108; void* field110; void* field118; void* field120; void* field128; void* field130;void FUN_1403483f0();};
struct Part2e8{void* field00;void FUN_140046dd0();};
struct Form{void* vtable;unsigned long long unk08,unk10;unsigned short unk18;unsigned char type,unk1b;unsigned unk1c;unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060;void* vt068;Part70 part70;Part78 part78;Partb8 partb8;Partc8 partc8;Parte0 parte0;Partf0 partf0;void* vt100;Part108 part108;Part120 part120;Part138 part138;Part150 part150;Part170 part170;Part188 part188;Part198 part198;void* value2d0;unsigned long long unk2d8,unk2e0;Part2e8 part2e8;void FUN_140324310();void FUN_14034b290();Form* FUN_14034aec0();};
Form* Form::FUN_14034aec0(){FUN_140324310();vt068=DAT_142c4c1b8;part70.FUN_1401b2cf0();part78.FUN_140052c50();partb8.FUN_14015aed0();partc8.FUN_140150420();parte0.FUN_140139560();partf0.FUN_14013f3b0();vt100=DAT_142c6fd58;part108.FUN_140142540();part120.FUN_140146df0();part138.FUN_140138df0();part150.FUN_140140f00();part170.FUN_14014fa00();part188.FUN_140049fc0();vtable=DAT_142c7f458;vt068=DAT_142c7f798;part78.field00=DAT_142c7f7e8;partb8.field00=DAT_142c7f848;partc8.field00=DAT_142c7f8a8;parte0.field00=DAT_142c7f8f8;partf0.field00=DAT_142c7f938;vt100=DAT_142c7f988;part108.field00=DAT_142c7f9d8;part120.field00=DAT_142c7fa18;part138.field00=DAT_142c7fa58;part150.field00=DAT_142c7fa98;part150.field08=DAT_142c7fae0;part170.field00=DAT_142c7fb08;part188.field00=DAT_142c7fb48;part198.FUN_1403483f0();part198.field00=DAT_142c7f3b8;value2d0=0;part2e8.FUN_140046dd0();type=0x2b;FUN_14034b290();return this;}
}   // namespace f4m_14034aec0
