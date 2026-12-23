// src/f4staging/f4blk_140e70000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140e78010
namespace f4m_140e78010 {
// FUN_140e78010: sets the float at +0x44C of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e78010 {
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint32_t unk448;  // 448
    float    value;  // 44C
};

struct Object_140e78010 {
    uint64_t unk00;  // 00
    Inner_140e78010* inner;  // 08

    void FUN_140e78010(float a_value);
};

void Object_140e78010::FUN_140e78010(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e78010

// @f4 0x140e78030
namespace f4m_140e78030 {
// src: PC_PDB_2019 0x140e78030
class EffectSetting;
class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
};

namespace MagicSystem
{
    enum FlareType { kNone = 0 };
    FlareType CheckEffectFlares(const EffectSetting* apEffect);
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T> class EffectArray_140e78030
{
public:
    T* begin() const { return size == 0 ? NULL : data; }
    T* end() const { return size == 0 ? NULL : data + size; }
    T* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

class ActiveEffectList
{
public:
    EffectArray_140e78030<BSTSmartPointer<ActiveEffect> > DataA; // +0x00
    unsigned char ucIterating;                                 // +0x18
};

struct MiddleHighProcessData
{
    char pad[0x48c];
    unsigned int uiFlareFlags;   // +0x48c
    char pad490[0xf];
    bool bFlaresDirty;           // +0x49f
};

class AIProcess
{
public:
    bool ShouldCheckFlare(ActiveEffectList* apList, MagicSystem::FlareType aeFlareType);
    void* pMiddleLow;                      // +0x00
    MiddleHighProcessData* pMiddleHigh;    // +0x08
};

bool AIProcess::ShouldCheckFlare(ActiveEffectList* apList, MagicSystem::FlareType aeFlareType)
{
    bool bResult = false;
    if (pMiddleHigh)
    {
        unsigned int uiFlags = pMiddleHigh->uiFlareFlags;
        if (pMiddleHigh->bFlaresDirty && apList)
        {
            ++apList->ucIterating;
            for (BSTSmartPointer<ActiveEffect>* it = apList->DataA.begin(), *last = apList->DataA.end(); it != last; ++it)
                uiFlags |= MagicSystem::CheckEffectFlares((*it)->QEffectSetting());
            --apList->ucIterating;
            pMiddleHigh->bFlaresDirty = false;
        }
        pMiddleHigh->uiFlareFlags = uiFlags;
        bResult = (aeFlareType & uiFlags) > 0;
    }
    return bResult;
}
}   // namespace f4m_140e78030

// @f4 0x140e78100
namespace f4m_140e78100 {
// The part's setting at +0x49f.  src: reasoned name
struct Part {
    char unknown000[0x49f];
    uint8_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e78100();
};

// Sets the part's setting to 1, if there is a part.
void Owner::FUN_140e78100()
{
    if (part)
        part->setting = 1;
}
}   // namespace f4m_140e78100

// @f4 0x140e78120
namespace f4m_140e78120 {
// The part's byte setting at +0x4a2.  src: reasoned name
struct Part {
    char unknown000[0x4a2];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e78120(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e78120(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e78120

// @f4 0x140e78140
namespace f4m_140e78140 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A2(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1186]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e78140

// @f4 0x140e78160
namespace f4m_140e78160 {
// The part's byte setting at +0x4a1.  src: reasoned name
struct Part {
    char unknown000[0x4a1];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e78160(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e78160(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e78160

// @f4 0x140e78180
namespace f4m_140e78180 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A1(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1185]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e78180

// @f4 0x140e781a0
namespace f4m_140e781a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x250];
    int m250; // +0x250
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    uint8_t pad8[0x20];
    void* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x1c];
    void* m28; // +0x28
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140e8d8b0(void*, int, void*);
void* FUN_140fc6ef0(void*, void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void* FUN_140e781a0(void* apArg1, Object* apArg2, void* apArg3)
{
    Object2* tmp;
    int value = apArg2->m250;
    tmp = 0;
    FUN_140e8d8b0(apArg1, value, &tmp);
    void* value13 = 0;
    void* value14 = tmp;
    if (tmp != 0)
    {
        void* value9 = 0;
        Object4* value10 = (Object4*)tmp;
        if (tmp->m28 == 0)
        {
            Object3* value5 = (Object3*)tmp;
            if (DAT_1438cce00 != 2)
            {
                void* value3 = tmp;
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                value5 = (Object3*)value3;
            }
            void* result3 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x40, 0, 0);
            void* value8 = 0;
            if (result3 != 0)
            {
                void* result4 = FUN_140fc6ef0(result3, apArg2, apArg3);
                value8 = result4;
            }
            value5->m28 = value8;
            value9 = value8;
            value10 = (Object4*)value5;
        }
        void* value11 = value10->m28;
        long count0 = _InterlockedDecrement((long*)&value10->m8);
        if (count0 == 0)
        {
            tmp->vf1();
        }
        value13 = value11;
        value14 = value10;
    }
    return value13;
}
}   // namespace f4m_140e781a0

// @f4 0x140e782a0
namespace f4m_140e782a0 {
extern "C" {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
}

struct ResultObject_140e782a0
{
    virtual void unk00();
    virtual void unk08();
    long refCount;      
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    void* allocation;   
};

bool FUN_140e8d8b0(void* source, void* context, void** out);
void FUN_140fc7180(void* allocation);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* object, int mode);

void FUN_140e782a0(void* source, void* context, void* extra)
{
    void* raw = 0;
    bool ok = FUN_140e8d8b0(source, context, &raw);
    ResultObject_140e782a0* result = (ResultObject_140e782a0*)raw;
    if (ok)
    {
        void* allocation = result->allocation;
        if (allocation)
        {
            FUN_140fc7180(allocation);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, allocation, 0);
        }
        result->allocation = 0;
    }
    if (result && _InterlockedDecrement(&result->refCount) == 0)
        ((ResultObject_140e782a0*)raw)->unk08();
}
}   // namespace f4m_140e782a0

// @f4 0x140e78340
namespace f4m_140e78340 {
extern "C" void FUN_140e8a790(void* object, uint8_t count, void** items);

void FUN_140e78340(void* object)
{
    void* items[1];
    uint8_t data[1] = {};
    items[0] = data;
    FUN_140e8a790(object, 0x2b, items);
}
}   // namespace f4m_140e78340

// @f4 0x140e783c0
namespace f4m_140e783c0 {
class NiAVObject
{
};

class NiNode : public NiAVObject
{
};
class BGSBodyPart;
class MiddleHighProcessData;

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_TORSO = 0,
    LIMB_HEAD1 = 1,
    LIMB_FACE_TARGET_SOURCE = 0x19
};
}

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

namespace ActorUtils
{
NiAVObject* GetBodyPart3D(const BGSBodyPartData* bodyPartData, NiAVObject& root, const BGSBodyPartDefs::LIMB_ENUM& limb, bool searchRoot);
}

// Stores each body part's damage root node into the process data (src: symbol map, `anonymous namespace'::DamageRootNodeSetter).
struct DamageRootNodeSetter
{
    MiddleHighProcessData* data;
    NiNode* root;
};

// BGSBodyPartData::ForEachPart<DamageRootNodeSetter> (the functor type lives in an anonymous namespace).
void FUN_140e8ad50(BGSBodyPartData* bodyPartData, DamageRootNodeSetter& setter);


class MiddleHighProcessData
{
public:
    char pad0[0x1f8];
    NiAVObject* headNode;               // 1f8
    NiAVObject* torsoNode;              // 200
    NiAVObject* faceTargetSourceNode;   // 208
};

class AIProcess
{
public:
    void StoreNodes(NiNode* root, BGSBodyPartData* bodyPartData);

    char pad0[0x8];
    MiddleHighProcessData* middleHigh;   // 08
};

// src: symbol map (?StoreNodes@AIProcess@@QEAAXPEAVNiNode@@PEAVBGSBodyPartData@@@Z)
void AIProcess::StoreNodes(NiNode* root, BGSBodyPartData* bodyPartData)
{
    if (middleHigh && root && bodyPartData)
    {
        DamageRootNodeSetter setter = { middleHigh, root };
        FUN_140e8ad50(bodyPartData, setter);
        middleHigh->headNode = ActorUtils::GetBodyPart3D(bodyPartData, *root, BGSBodyPartDefs::LIMB_HEAD1, true);
        middleHigh->torsoNode = ActorUtils::GetBodyPart3D(bodyPartData, *root, BGSBodyPartDefs::LIMB_TORSO, true);
        if (bodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_FACE_TARGET_SOURCE))
            middleHigh->faceTargetSourceNode = ActorUtils::GetBodyPart3D(bodyPartData, *root, BGSBodyPartDefs::LIMB_FACE_TARGET_SOURCE, false);
    }
}
}   // namespace f4m_140e783c0

// @f4 0x140e784b0
namespace f4m_140e784b0 {
struct Data_140e784b0
{
    char pad[0x120];
    uint64_t slots[15];
    char padSlots[0x1f8 - 0x198];
    uint64_t reset1;            // 0x1f8 (slots[15])
    uint64_t reset0;            // 0x200
};

struct Owner_140e784b0
{
    uint64_t pad00;
    Data_140e784b0* data;       // 0x08

    void FUN_140e784b0(int index, uint64_t value);
};

void Owner_140e784b0::FUN_140e784b0(int index, uint64_t value)
{
    if (data)
    {
        data->slots[index] = value;
        if (index == 1)
            data->reset1 = 0;
        else if (index == 0)
            data->reset0 = 0;
    }
}
}   // namespace f4m_140e784b0

// @f4 0x140e78500
namespace f4m_140e78500 {
struct TargetStruct
{
    uint8_t unk00[0x8];
    void* unk08;
};

struct ArrayData
{
    uint8_t unk00[0x120];
    uint64_t elements[1];
};

extern "C" uint64_t FUN_140e78500(TargetStruct* self, int32_t index)
{
    ArrayData* array = (ArrayData*)self->unk08;

    if (array != nullptr)
    {
        return array->elements[index];
    }

    return 0;
}
}   // namespace f4m_140e78500

// @f4 0x140e78520
namespace f4m_140e78520 {
// The part's value at +0x1f8.  src: reasoned name
struct Part {
    char unknown000[0x1f8];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140e78520() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e78520() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e78520

// @f4 0x140e78540
namespace f4m_140e78540 {
// The part's value at +0x200.  src: reasoned name
struct Part {
    char unknown000[0x200];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140e78540() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e78540() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e78540

// @f4 0x140e78560
namespace f4m_140e78560 {
// The part's value at +0x208.  src: reasoned name
struct Part {
    char unknown000[0x208];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140e78560() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e78560() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e78560

// @f4 0x140e78580
namespace f4m_140e78580 {
extern "C" void FUN_140e8a3a0(void* object, uint8_t count, void** items);

void FUN_140e78580(void* object)
{
    void* items[1];
    uint8_t data[1] = {};
    items[0] = data;
    FUN_140e8a3a0(object, 0x2b, items);
}
}   // namespace f4m_140e78580

// @f4 0x140e785d0
namespace f4m_140e785d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x499.  src: reasoned name
struct Part {
    char unknown000[0x499];
    bool flag;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool FUN_140e785d0() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e785d0() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e785d0

// @f4 0x140e785f0
namespace f4m_140e785f0 {
struct FUN_140e785f0_Target
{
    uint64_t unk00;
    uint64_t target_ptr;
};

extern "C" void FUN_140e785f0(FUN_140e785f0_Target* self, uint8_t* val_rdx)
{
    uint64_t r8_val = self->target_ptr;

    if (r8_val != 0)
    {
        uint8_t rdx_val = *val_rdx;
        uint8_t* target = (uint8_t*)r8_val;
        target[0x499] = rdx_val;
    }
}
}   // namespace f4m_140e785f0

// @f4 0x140e78890
namespace f4m_140e78890 {
struct OwnedData
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220;
    void* result;       // 0x228
};
struct DataHolder
{
    uint64_t unk00;
    OwnedData* data;    // 0x08
};

// Returns the pointer at 0x228 of the held data, or null without data.
void* FUN_140e78890(const DataHolder* holder)
{
    OwnedData* data = holder->data;
    return data ? data->result : nullptr;
}
}   // namespace f4m_140e78890

// @f4 0x140e78970
namespace f4m_140e78970 {
struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); }
};

// src: reasoned (stand-in layouts)
class HitData {
public:
    HitData() throw();
    void ClearData();
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    char pad[0xe0];
};

class MiddleHighProcessData {
public:
    char pad[0x228];
    HitData* pLastHitData;
};

class AIProcess {
public:
    char pad0[8];
    MiddleHighProcessData* pMiddleHigh;
    void ClearLastHitData();
};

// src: PC_PDB_2019 0x140e78970
void AIProcess::ClearLastHitData()
{
    if (pMiddleHigh) {
        if (!pMiddleHigh->pLastHitData)
            pMiddleHigh->pLastHitData = new HitData();
        else
            pMiddleHigh->pLastHitData->ClearData();
    }
}
}   // namespace f4m_140e78970

// @f4 0x140e78a10
namespace f4m_140e78a10 {
// The part's value at +0x210.  src: reasoned name
struct Part {
    char unknown000[0x210];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140e78a10() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e78a10() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e78a10

// @f4 0x140e78b00
namespace f4m_140e78b00 {
struct FlagObject {
    uint8_t pad0[0x2C];
    uint32_t flags; // 0x2C
};

struct VTable58 {
    void* unk0;
    float (*func8)(void* self, void* arg);
    float (*func10)(void* self, void* arg);
};

struct Obj58 {
    VTable58* vtbl;
};

struct Param2 {
    uint8_t pad0[0x58];
    Obj58 obj58;       // 0x58
    uint8_t pad60[0x100 - 0x60];
    void* ptr100;      // 0x100
};

struct ThisType {
    uint8_t pad0[0x8];
    void* ptr8;        // 0x08
    uint8_t pad10[0x58 - 0x10];
    FlagObject* flagObj; // 0x58
};

struct Singleton {
    uint8_t pad0[0xD8];
    void* fieldD8; // 0xD8
};

extern Singleton* FUN_14006b1f0();
extern bool FUN_14008b1d0(void* arg);

// FUN_140e78b00
void FUN_140e78b00(ThisType* self, Param2* param) {
    if (self->ptr8 == 0) {
        return;
    }

    void* rbx = FUN_14006b1f0()->fieldD8;
    void* rdi = FUN_14006b1f0()->fieldD8;

    float first = param->obj58.vtbl->func8(&param->obj58, rbx);
    float second = param->obj58.vtbl->func10(&param->obj58, rdi);

    bool above = second > first;

    FlagObject* flagObj = self->flagObj;
    if (flagObj != 0) {
        if (above) {
            flagObj->flags |= 0x200000;
        } else {
            flagObj->flags &= ~0x200000u;
        }
    }

    bool result = FUN_14008b1d0(param->ptr100);

    FlagObject* flagObj2 = self->flagObj;
    if (flagObj2 != 0) {
        if (result) {
            flagObj2->flags |= 0x100000;
        } else {
            flagObj2->flags &= ~0x100000u;
        }
    }
}
}   // namespace f4m_140e78b00

// @f4 0x140e78bf0
namespace f4m_140e78bf0 {
struct Result0;

struct Result0
{
	char pad00[0x2db];
	unsigned char u2db;
};

Result0* FUN_140e703c0();
void FUN_140668840(Result0*, unsigned int, unsigned int);

void FUN_140e78bf0()
{
	Result0* r0 = FUN_140e703c0();
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u2db)
	{
	FUN_140668840(v0, 0, 0);
	return;
	}
	}
}
}   // namespace f4m_140e78bf0

// @f4 0x140e78c30
namespace f4m_140e78c30 {
struct Result0;

struct Result0
{
	char pad00[0x2db];
	unsigned char u2db;
};

Result0* FUN_140e703c0();
void FUN_140668840(Result0*, unsigned char, unsigned int);

void FUN_140e78c30()
{
	Result0* r0 = FUN_140e703c0();
	Result0* v0 = r0;
	if (v0)
	{
	if (!v0->u2db)
	{
	FUN_140668840(v0, 1, 0);
	return;
	}
	}
}
}   // namespace f4m_140e78c30

// @f4 0x140e78c70
namespace f4m_140e78c70 {
class BSFaceGenAnimationData
{
public:
    void SetDead(bool abDead, bool abInstant);
};

class BSFaceGenNiNode
{
public:
    // Face node state flags at +0x17C.
    uint16_t& FaceFlags() { return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x17C); }
};

class Actor
{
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
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
};

class AIProcess
{
public:
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& arActor);
    void CloseEyesInstantly(Actor& arActor);
};

// Puts the face animation into its dead state at once and marks the skinned face node.
// src: PC_PDB_2019 0x140e78c70
void AIProcess::CloseEyesInstantly(Actor& arActor)
{
    BSFaceGenAnimationData* pFaceData = GetFaceAnimationData(arActor);
    if (pFaceData)
        pFaceData->SetDead(true, true);
    BSFaceGenNiNode* pFaceNode = arActor.GetFaceNodeSkinned();
    if (pFaceNode)
        pFaceNode->FaceFlags() |= 0x100;
}
}   // namespace f4m_140e78c70

// @f4 0x140e78cc0
namespace f4m_140e78cc0 {
unsigned __int64 FUN_140e703c0();
unsigned char FUN_140668900(unsigned __int64, unsigned __int64);

unsigned char FUN_140e78cc0(void*, void*, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_140e703c0();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	return FUN_140668900(v0, auiArg2);

	}
	return 1;
}
}   // namespace f4m_140e78cc0

// @f4 0x140e78d00
namespace f4m_140e78d00 {
extern "C" void* FUN_140e703c0();
extern "C" void* FUN_140668980(void* self);
extern "C" void FUN_141b41d40(void* self, void* name);
extern "C" void FUN_142936bcc(void* self);
extern "C" uint32_t DAT_1458d4178;
extern "C" char DAT_1458d4170;
extern "C" char DAT_142c4bb83;
extern "C" char DAT_142b57d10;

extern "C" void* FUN_140e78d00()
{
    void* result = FUN_140e703c0();
    if (result != nullptr) {
        return FUN_140668980(result);
    }
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    return &DAT_1458d4170;
}
}   // namespace f4m_140e78d00

// @f4 0x140e78d60
namespace f4m_140e78d60 {
unsigned __int64 FUN_140e703c0();
void FUN_140668780(unsigned __int64, float);

void FUN_140e78d60(void*, void*, float afArg2)
{
	unsigned __int64 r0 = FUN_140e703c0();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_140668780(v0, afArg2);
	}
}
}   // namespace f4m_140e78d60

// @f4 0x140e78da0
namespace f4m_140e78da0 {
struct UnkStruct_140e703c0 {
    uint8_t unk00[0x2d8];
    uint8_t unk2d8;
};

extern "C" UnkStruct_140e703c0* FUN_140e703c0();

extern "C" uint8_t FUN_140e78da0()
{
    UnkStruct_140e703c0* ptr = FUN_140e703c0();

    if (ptr != nullptr)
    {
        return ptr->unk2d8;
    }

    return 0;
}
}   // namespace f4m_140e78da0

// @f4 0x140e78dd0
namespace f4m_140e78dd0 {
class Actor;
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }
private:
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    int Find(const T& value) const
    {
        int found = -1;
        for (uint32_t i = 0; i < size && found == -1; ++i) {
            if (static_cast<const T*>(data)[i] == value)
                found = i;
        }
        return found;
    }
};

struct MiddleLowProcessData;
struct MiddleHighProcessData
{
    char middleHighState[0x90];
    BSTArray<ActorHandle> reactedToDeadBodies;
};

class AIProcess
{
public:
    bool GetReactedToDeadBody(ActorHandle deadBody) const;
private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e78dd0
bool AIProcess::GetReactedToDeadBody(ActorHandle deadBody) const
{
    return pMiddleHigh && pMiddleHigh->reactedToDeadBodies.Find(deadBody) != -1;
}
}   // namespace f4m_140e78dd0

// @f4 0x140e78e40
namespace f4m_140e78e40 {
// src: reasoned name — an array of 32-bit values.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: reasoned name — the owner of the array.
struct SomeObject
{
    uint8_t m_auGap00[0x90];
    IntArray m_kArray;  // 0x90
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[8];
    SomeObject* m_pField08;  // 0x08
};

// src: reasoned name — appends one value when the owner exists.
void FUN_140e78e40(Self* self, int32_t* value)
{
    SomeObject* object = self->m_pField08;
    if (!object)
        return;

    IntArray* array = &object->m_kArray;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, capacity, 4);
    if (index != (uint32_t)-1)
    {
        int32_t* slot = (int32_t*)((char*)array->data + (size_t)index * 4);
        if (slot)
            *slot = *value;
    }
}
}   // namespace f4m_140e78e40

// @f4 0x140e78f50
namespace f4m_140e78f50 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// A static hkRefPtr (one reference-counted Havok object pointer).
extern hkReferencedObject* DAT_145ac79b8;

// src: reasoned name (drops the static pointer's reference and clears it)
void ReleaseHavokReference_140e78f50()
{
    if (DAT_145ac79b8)
        DAT_145ac79b8->removeReference();
    DAT_145ac79b8 = 0;
}
}   // namespace f4m_140e78f50
