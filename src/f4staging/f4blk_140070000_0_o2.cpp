// src/f4staging/f4blk_140070000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140070010
namespace f4m_140070010 {
struct Other {
    char pad[0x68];
    void* ptr68;
    char pad2[0x20];
    unsigned int dword90;
};

struct Self {
    char pad[0x120];
    Other* ptr120;
};

bool FUN_140070010(Self* self)
{
    Other* o = self->ptr120;
    if (o) {
        if (o->ptr68) {
            unsigned int bits = o->dword90;
            unsigned char bit = (unsigned char)(bits >> 1);
            if (!(bit & 1))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140070010

// @f4 0x140070040
namespace f4m_140070040 {
struct Other {
    char pad[0x70];
    void* ptr70;
    char pad2[0x18];
    unsigned int dword90;
};

struct Self {
    char pad[0x120];
    Other* ptr120;
};

bool FUN_140070040(Self* self)
{
    Other* o = self->ptr120;
    if (o) {
        if (o->ptr70) {
            unsigned int bits = o->dword90;
            unsigned char bit = (unsigned char)(bits >> 2);
            if (!(bit & 1))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140070040

// @f4 0x140070070
namespace f4m_140070070 {
bool FUN_14006c3c0(int index, int mask);

// Stand-in for the owner class until include/ defines it.
struct FlagTestOwner {
    uint8_t unknown0[0xd0];
    int flagIndex; // selects an entry in the global flag array
};

// Tests whether flag 0x100 is set on the entry this object indexes.
bool FUN_140070070(FlagTestOwner* self)
{
    return FUN_14006c3c0(self->flagIndex, 0x100);
}
}   // namespace f4m_140070070

// @f4 0x140070090
namespace f4m_140070090 {
struct Object;

struct Object
{
    uint8_t pad0[0x1a8];
    unsigned char m8; // +0x8
};

void FUN_14072af80(void*);

void FUN_140070090(Object* apArg1)
{
    FUN_14072af80(&apArg1->m8);
}
}   // namespace f4m_140070090

// @f4 0x1400700b0
namespace f4m_1400700b0 {
class EffectSetting;

uint32_t FUN_1400700b0(const EffectSetting* setting)
{
    return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x1a4) > 0;
}
}   // namespace f4m_1400700b0

// @f4 0x1400700d0
namespace f4m_1400700d0 {
class EffectSetting;

uint32_t FUN_1400700d0(const EffectSetting* setting)
{
    return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x1a4) < 0;
}
}   // namespace f4m_1400700d0

// @f4 0x1400700f0
namespace f4m_1400700f0 {
struct S1A4 { char pad[0x1a4]; int v; };

int FUN_1400700F0(S1A4* self)
{
    int v = self->v;
    if (v < 0) { v--; self->v = v; return v; }
    v++; self->v = v; return v;
}
}   // namespace f4m_1400700f0

// @f4 0x140070120
namespace f4m_140070120 {
struct S1A4 { char pad[0x1a4]; int v; };

int FUN_140070120(S1A4* self)
{
    int v = self->v;
    if (v < 0) { v++; self->v = v; return v; }
    if (v > 0) { v--; self->v = v; }
    return v;
}
}   // namespace f4m_140070120

// @f4 0x140070150
namespace f4m_140070150 {
// Decrements the signed 32-bit counter stored at offset 0x1a4 when it is not positive.
void FUN_140070150(char* self)
{
    int32_t* counter = reinterpret_cast<int32_t*>(self + 0x1a4);
    if (*counter <= 0) {
        --*counter;
    }
}
}   // namespace f4m_140070150

// @f4 0x140070170
namespace f4m_140070170 {
struct S1A4 { char pad[0x1a4]; int v; };

int FUN_140070170(S1A4* self)
{
    int v = self->v;
    v = abs(v);
    self->v = v;
    return v;
}
}   // namespace f4m_140070170

// @f4 0x140070190
namespace f4m_140070190 {
class EffectSetting;

uint32_t FUN_140070190(const EffectSetting* setting)
{
    return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x1a0) > 0;
}
}   // namespace f4m_140070190

// @f4 0x1400701b0
namespace f4m_1400701b0 {
class EffectSetting;

uint32_t FUN_1400701b0(const EffectSetting* setting)
{
    return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x1a0) < 0;
}
}   // namespace f4m_1400701b0

// @f4 0x1400701d0
namespace f4m_1400701d0 {
struct S1A0 { char pad[0x1a0]; int v; };

int FUN_1400701D0(S1A0* self)
{
    int v = self->v;
    if (v < 0) { v--; self->v = v; return v; }
    v++; self->v = v; return v;
}
}   // namespace f4m_1400701d0

// @f4 0x140070200
namespace f4m_140070200 {
struct S1A0 { char pad[0x1a0]; int v; };

int FUN_140070200(S1A0* self)
{
    int v = self->v;
    if (v < 0) { v++; self->v = v; return v; }
    if (v > 0) { v--; self->v = v; }
    return v;
}
}   // namespace f4m_140070200

// @f4 0x140070230
namespace f4m_140070230 {
struct S1A0 { char pad[0x1a0]; int v; };

int FUN_140070230(S1A0* self)
{
    int v = self->v;
    if (v <= 0) { v--; self->v = v; }
    return v;
}
}   // namespace f4m_140070230

// @f4 0x140070250
namespace f4m_140070250 {
struct S1A0 { char pad[0x1a0]; int v; };

int FUN_140070250(S1A0* self)
{
    int v = self->v;
    v = abs(v);
    self->v = v;
    return v;
}
}   // namespace f4m_140070250

// @f4 0x140070270
namespace f4m_140070270 {
struct Reader { char pad[0x10]; uint8_t* cur; };

struct Dest {
    uint8_t b0, b1, b2, b3;
    char gap[4];
    uint64_t q8;
};

union U32 { uint32_t v; uint8_t b[4]; };

void FUN_140070270(Dest* dst, Reader* r)
{
    dst->b0 = *r->cur++;
    dst->b1 = *r->cur++;
    dst->b2 = *r->cur++;
    dst->b3 = *r->cur++;
    U32 tmp;
    tmp.v = 0;
    tmp.b[0] = *r->cur++;
    tmp.b[1] = *r->cur++;
    tmp.b[2] = *r->cur++;
    tmp.b[3] = *r->cur++;
    dst->q8 = tmp.v;
}
}   // namespace f4m_140070270

// @f4 0x140070310
namespace f4m_140070310 {
// src: reasoned name; clears an eight-byte value and returns its storage.
void* ClearValueStorage(void* storage)
{
    return memset(storage, 0, sizeof(uint64_t));
}
}   // namespace f4m_140070310

// @f4 0x140070320
namespace f4m_140070320 {
struct EffectForm {
    unsigned char formHeader[0x14];
    unsigned formID;
};

struct EffectSettingData {
    unsigned flags;
    float baseCost;
    EffectForm* associatedForm;
    EffectForm* associatedSkill;
    EffectForm* resistVariable;
    short numCounterEffects;
    EffectForm* light;
    float taperWeight;
    EffectForm* effectShader;
    EffectForm* enchantEffect;
    unsigned minimumSkill;
    unsigned spellmakingArea;
    float spellmakingChargeTime;
    float taperCurve;
    float taperDuration;
    float secondaryAVWeight;
    unsigned archetype;
    EffectForm* primaryAV;
    EffectForm* projectileBase;
    EffectForm* explosion;
    unsigned castingType;
    unsigned delivery;
    EffectForm* secondaryAV;
    EffectForm* castingArt;
    EffectForm* hitEffectArt;
    EffectForm* impactDataSet;
    float skillUsageMult;
    EffectForm* dualCastData;
    float dualCastScale;
    EffectForm* enchantEffectArt;
    EffectForm* hitVisuals;
    EffectForm* enchantVisuals;
    EffectForm* equipAbility;
    EffectForm* imageSpaceMod;
    EffectForm* perk;
    unsigned castingSoundLevel;
    float aiScore;
    float aiDelayTime;
};

struct EffectSettingRecord {
    unsigned flags;
    float baseCost;
    unsigned associatedForm;
    unsigned associatedSkill;
    unsigned resistVariable;
    short numCounterEffects;
    unsigned light;
    float taperWeight;
    unsigned effectShader;
    unsigned enchantEffect;
    unsigned minimumSkill;
    unsigned spellmakingArea;
    float spellmakingChargeTime;
    float taperCurve;
    float taperDuration;
    float secondaryAVWeight;
    unsigned archetype;
    unsigned primaryAV;
    unsigned projectileBase;
    unsigned explosion;
    unsigned castingType;
    unsigned delivery;
    unsigned secondaryAV;
    unsigned castingArt;
    unsigned hitEffectArt;
    unsigned impactDataSet;
    float skillUsageMult;
    unsigned dualCastData;
    float dualCastScale;
    unsigned enchantEffectArt;
    unsigned hitVisuals;
    unsigned enchantVisuals;
    unsigned equipAbility;
    unsigned imageSpaceMod;
    unsigned perk;
    unsigned castingSoundLevel;
    float aiScore;
    float aiDelayTime;
};

EffectSettingRecord* FUN_140070320(EffectSettingRecord* record, const EffectSettingData* data)
{
    record->flags = data->flags;
    record->baseCost = data->baseCost;
    record->associatedForm = data->associatedForm ? data->associatedForm->formID : 0;
    record->associatedSkill = data->associatedSkill ? data->associatedSkill->formID : 0;
    record->resistVariable = data->resistVariable ? data->resistVariable->formID : 0;
    record->numCounterEffects = data->numCounterEffects;
    record->light = data->light ? data->light->formID : 0;
    record->taperWeight = data->taperWeight;
    record->effectShader = data->effectShader ? data->effectShader->formID : 0;
    record->enchantEffect = data->enchantEffect ? data->enchantEffect->formID : 0;
    record->minimumSkill = data->minimumSkill;
    record->spellmakingArea = data->spellmakingArea;
    record->spellmakingChargeTime = data->spellmakingChargeTime;
    record->taperCurve = data->taperCurve;
    record->taperDuration = data->taperDuration;
    record->secondaryAVWeight = data->secondaryAVWeight;
    record->archetype = data->archetype;
    record->primaryAV = data->primaryAV ? data->primaryAV->formID : 0;
    record->projectileBase = data->projectileBase ? data->projectileBase->formID : 0;
    record->explosion = data->explosion ? data->explosion->formID : 0;
    record->castingType = data->castingType;
    record->delivery = data->delivery;
    record->secondaryAV = data->secondaryAV ? data->secondaryAV->formID : 0;
    record->castingArt = data->castingArt ? data->castingArt->formID : 0;
    record->hitEffectArt = data->hitEffectArt ? data->hitEffectArt->formID : 0;
    record->impactDataSet = data->impactDataSet ? data->impactDataSet->formID : 0;
    record->skillUsageMult = data->skillUsageMult;
    record->dualCastData = data->dualCastData ? data->dualCastData->formID : 0;
    record->dualCastScale = data->dualCastScale;
    record->enchantEffectArt = data->enchantEffectArt ? data->enchantEffectArt->formID : 0;
    record->hitVisuals = data->hitVisuals ? data->hitVisuals->formID : 0;
    record->enchantVisuals = data->enchantVisuals ? data->enchantVisuals->formID : 0;
    record->equipAbility = data->equipAbility ? data->equipAbility->formID : 0;
    record->imageSpaceMod = data->imageSpaceMod ? data->imageSpaceMod->formID : 0;
    record->perk = data->perk ? data->perk->formID : 0;
    record->castingSoundLevel = data->castingSoundLevel;
    record->aiScore = data->aiScore;
    record->aiDelayTime = data->aiDelayTime;
    return record;
}
}   // namespace f4m_140070320

// @f4 0x140070580
namespace f4m_140070580 {
void FUN_140070580(uint32_t *argument1,uint32_t *argument2)



{

  *argument2 = *argument1;

  argument2[1] = argument1[1];

  *(uint64_t *)(argument2 + 2) = (uint64_t)(uint32_t)argument1[2];

  *(uint64_t *)(argument2 + 4) = (uint64_t)(uint32_t)argument1[3];

  *(uint64_t *)(argument2 + 6) = (uint64_t)(uint32_t)argument1[4];

  *(uint16_t *)(argument2 + 8) = *(uint16_t *)(argument1 + 5);

  *(uint64_t *)(argument2 + 10) = (uint64_t)(uint32_t)argument1[6];

  argument2[0xc] = argument1[7];

  *(uint64_t *)(argument2 + 0xe) = (uint64_t)(uint32_t)argument1[8];

  *(uint64_t *)(argument2 + 0x10) = (uint64_t)(uint32_t)argument1[9];

  argument2[0x12] = argument1[10];

  argument2[0x13] = argument1[0xb];

  argument2[0x14] = argument1[0xc];

  argument2[0x15] = argument1[0xd];

  argument2[0x16] = argument1[0xe];

  argument2[0x17] = argument1[0xf];

  argument2[0x18] = argument1[0x10];

  *(uint64_t *)(argument2 + 0x1a) = (uint64_t)(uint32_t)argument1[0x11];

  *(uint64_t *)(argument2 + 0x1c) = (uint64_t)(uint32_t)argument1[0x12];

  *(uint64_t *)(argument2 + 0x1e) = (uint64_t)(uint32_t)argument1[0x13];

  argument2[0x20] = argument1[0x14];

  argument2[0x21] = argument1[0x15];

  *(uint64_t *)(argument2 + 0x22) = (uint64_t)(uint32_t)argument1[0x16];

  *(uint64_t *)(argument2 + 0x24) = (uint64_t)(uint32_t)argument1[0x17];

  *(uint64_t *)(argument2 + 0x26) = (uint64_t)(uint32_t)argument1[0x18];

  *(uint64_t *)(argument2 + 0x28) = (uint64_t)(uint32_t)argument1[0x19];

  argument2[0x2a] = argument1[0x1a];

  *(uint64_t *)(argument2 + 0x2c) = (uint64_t)(uint32_t)argument1[0x1b];

  argument2[0x2e] = argument1[0x1c];

  *(uint64_t *)(argument2 + 0x30) = (uint64_t)(uint32_t)argument1[0x1d];

  *(uint64_t *)(argument2 + 0x32) = (uint64_t)(uint32_t)argument1[0x1e];

  *(uint64_t *)(argument2 + 0x34) = (uint64_t)(uint32_t)argument1[0x1f];

  *(uint64_t *)(argument2 + 0x36) = (uint64_t)(uint32_t)argument1[0x20];

  *(uint64_t *)(argument2 + 0x38) = (uint64_t)(uint32_t)argument1[0x21];

  *(uint64_t *)(argument2 + 0x3a) = (uint64_t)(uint32_t)argument1[0x22];

  argument2[0x3c] = argument1[0x23];

  argument2[0x3d] = argument1[0x24];

  argument2[0x3e] = argument1[0x25];

  return;

}
}   // namespace f4m_140070580

// @f4 0x1400706d0
namespace f4m_1400706d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1400706d0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1400706d0

// @f4 0x1400706e0
namespace f4m_1400706e0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400706e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400706e0

// @f4 0x140070760
namespace f4m_140070760 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140070760(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140070760

// @f4 0x1400707f0
namespace f4m_1400707f0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1400707f0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400707f0

// @f4 0x140070810
namespace f4m_140070810 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140070810(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140070810

// @f4 0x140070840
namespace f4m_140070840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140070840(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140070840

// @f4 0x140070890
namespace f4m_140070890 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140070890(ManagedObject* const& object)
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
}   // namespace f4m_140070890

// @f4 0x140070940
namespace f4m_140070940 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};



unsigned int FUN_140070940(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	v1->u8 = auiArg2;
	}
	}
	return r0;
}
}   // namespace f4m_140070940

// @f4 0x140070bd0
namespace f4m_140070bd0 {
struct PluginFile;

struct ScratchBuffer
{
    uint8_t* data;
    uint32_t size;
};

struct SubrecordHeader
{
    uint16_t recordTag;
    uint32_t compressionFlags;
    uint32_t size;
};

struct SubrecordReader
{
    const uint8_t* cursor;
    uint16_t recordTag;

    void ReadByte(uint8_t& destination)
    {
        uint8_t byte = *cursor;
        ++cursor;
        destination = byte;
    }

    void ReadWord(void* destination)
    {
        uint8_t* bytes = static_cast<uint8_t*>(destination);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct LoadedEntry
{
    uint8_t payload[4];
    uint64_t identifier;
};

struct BufferedSubrecord
{
    ScratchBuffer storage;
    SubrecordReader reader;
};

void FUN_141b47f50(BufferedSubrecord* buffer);
void FUN_141b47fb0(BufferedSubrecord* buffer);
bool FUN_1401317f0(PluginFile* file, void* buffer, uint32_t size);

bool FUN_140070bd0(PluginFile* file, LoadedEntry* entries, uint32_t count)
{
    const SubrecordHeader& subrecord = *reinterpret_cast<const SubrecordHeader*>(
        reinterpret_cast<const uint8_t*>(file) + 0x2b0);
    BufferedSubrecord buffer;
    buffer.storage.size = subrecord.size;
    FUN_141b47f50(&buffer);

    buffer.reader.cursor = buffer.storage.data;
    buffer.reader.recordTag = subrecord.recordTag;
    bool loaded = FUN_1401317f0(file, buffer.storage.data, subrecord.size);
    if (loaded)
    {
        for (uint32_t index = 0; index < count; ++index)
        {
            uint32_t identifier = 0;
            buffer.reader.ReadWord(entries[index].payload);
            buffer.reader.ReadWord(&identifier);
            entries[index].identifier = identifier;
        }
    }

    FUN_141b47fb0(&buffer);
    return loaded;
}
}   // namespace f4m_140070bd0

// @f4 0x140070dc0
namespace f4m_140070dc0 {
extern "C" {
void* FUN_140153690(void* context, int32_t index);
void FUN_1401549f0(uint32_t* id, void* mapping);
void* FUN_140152c90(uint32_t id);
}

// src: reasoned name
bool ResolveStoredFormID(void* context, uint64_t* storedForm, uint32_t* formID)
{
    *formID = static_cast<uint32_t>(*storedForm);
    if (*formID && context) {
        FUN_1401549f0(formID, FUN_140153690(context, -1));
        void* form = FUN_140152c90(*formID);
        *storedForm = reinterpret_cast<uint64_t>(form);
        return form != nullptr;
    }
    return true;
}
}   // namespace f4m_140070dc0

// @f4 0x140070e20
namespace f4m_140070e20 {
void* FUN_140153690(void* form, int32_t index);     // TESForm::GetFile
void FUN_1401549f0(uint32_t& index, void* file);    // TESForm::AddCompileIndex
void* FUN_140152c90(uint32_t formId);

// A slot that holds either the form id read from it or the form resolved into it.
union FormIdSlot
{
    void* form;       // 00
    uint32_t formId;  // 00
};

// The form stored in the slot is looked up through its own file's compile index,
// which the caller also gets back. Returns false when nothing was found, true when
// there was nothing to look up.
bool FUN_140070e20(FormIdSlot* slot, uint32_t* outIndex, void* form)
{
    uint32_t index = slot->formId;
    *outIndex = index;
    if (index == 0 || form == nullptr)
        return true;

    void* file = FUN_140153690(form, -1);
    FUN_1401549f0(*outIndex, file);
    void* result = FUN_140152c90(*outIndex);
    slot->form = result;
    return result != 0;
}
}   // namespace f4m_140070e20

// @f4 0x140070ee0
namespace f4m_140070ee0 {
class ActorValueInfo : public TESForm {};
struct PluginFile;

PluginFile* FUN_140153690(PluginFile* file, int32_t masterIndex);
void FUN_1401549f0(uint32_t* formId, PluginFile* file);
TESForm* FUN_140152c90(uint32_t formId);

union ActorValueReference
{
    uint32_t formId;
    ActorValueInfo* value;
};

bool FUN_140070ee0(ActorValueReference* reference, uint32_t* formId, PluginFile* file)
{
    *formId = reference->formId;
    if (*formId && file)
    {
        FUN_1401549f0(formId, FUN_140153690(file, -1));
        ActorValueInfo* resolved = dynamic_cast<ActorValueInfo*>(FUN_140152c90(*formId));
        reference->value = resolved;
        return resolved ? true : false;
    }
    return true;
}
}   // namespace f4m_140070ee0

// @f4 0x140070f60
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSDualCastData_DEFINED")
namespace f4m_140070f60 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSDualCastData_DEFINED
#define F4_FORM_REFERENCE_BGSDualCastData_DEFINED
class BGSDualCastData : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140070f60(FormReference<BGSDualCastData>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSDualCastData*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140070f60
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSDualCastData_DEFINED")

// @f4 0x140070fe0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSPerk_DEFINED")
namespace f4m_140070fe0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSPerk_DEFINED
#define F4_FORM_REFERENCE_BGSPerk_DEFINED
class BGSPerk : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140070fe0(FormReference<BGSPerk>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSPerk*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140070fe0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSPerk_DEFINED")
