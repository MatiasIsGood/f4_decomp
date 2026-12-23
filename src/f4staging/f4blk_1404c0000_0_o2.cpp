// src/f4staging/f4blk_1404c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include <string.h>

// @f4 0x1404c00b0
namespace f4m_1404c00b0 {
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
};

class BGSAudioEffectChain : public TESForm
{
};

struct FormLoadContext;

class BGSSoundOutput : public TESForm
{
public:
    uint64_t outputSettings;
    uint64_t attenuationSettings;
    uint64_t reverbSettings;

    union
    {
        uint32_t effectChainId;
        BGSAudioEffectChain* effectChain;
    };

    void FUN_1404c00b0();
};

FormLoadContext* FUN_140153690(TESForm* form, int32_t fileIndex);
void FUN_1401549f0(uint32_t* formId, FormLoadContext* loadContext);
TESForm* FUN_140152c90(uint32_t formId);

void BGSSoundOutput::FUN_1404c00b0()
{
    uint32_t id = effectChainId;
    if (id)
    {
        FUN_1401549f0(&id, FUN_140153690(this, -1));
        effectChain = dynamic_cast<BGSAudioEffectChain*>(FUN_140152c90(id));
    }
}
}   // namespace f4m_1404c00b0

// @f4 0x1404c0120
namespace f4m_1404c0120 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_1404c0120(int64_t argument1)

{
  uint64_t *value1;
  uint64_t value2;
  
  *(uint64_t *)(argument1 + 0x40) = 0;
  *(uint16_t *)(argument1 + 0x48) = 0;
  value1 = *(uint64_t **)(argument1 + 0x28);
  if (value1 != (uint64_t *)0x0) {
    (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  value2 = *(uint64_t *)(argument1 + 0x30);
  *(uint64_t *)(argument1 + 0x28) = 0;
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value2),(uint64_t)(0));
  *(uint64_t *)(argument1 + 0x30) = 0;
  *(uint64_t *)(argument1 + 0x38) = 0;
  return;
}
}   // namespace f4m_1404c0120

// @f4 0x1404c01b0
namespace f4m_1404c01b0 {
// FUN_1404c01b0: 100 bytes.
// BGSSoundOutput::DynamicAttenuationCharacteristics constructor
// src: PDB 1.10.155

// Vtable for DynamicAttenuationCharacteristics
// extern "C" const void* const DAT_142c925f0[];
extern "C" const unsigned char DAT_142c925f0[];

// ucDefaultFadeInAS - 4 byte array
extern "C" const unsigned char DAT_142c92520[4];

// ucDefaultFadeOutAS - 4 byte array
extern "C" const unsigned char DAT_142c92524[4];

// memcpy_s IAT entry
extern "C" void* const DAT_142c18048;

struct DataType {
    float fFadeInStart;
    float fFadeInEnd;
    float fFadeOutStart;
    float fFadeOutEnd;
    unsigned char ucFadeInCurveA[4];
    unsigned char ucFadeOutCurveA[4];
};

struct DynamicAttenuationCharacteristics {
    void* vftable;
    DataType Data;
};

DynamicAttenuationCharacteristics* FUN_1404c01b0(DynamicAttenuationCharacteristics* self)
{
    // Set vtable pointer: lea rax, [rip -> DAT_142c925f0]; mov [rcx], rax
    self->vftable = (void*)DAT_142c925f0;

    // mov r9d, 4; mov rbx, rcx
    // Set fFadeOutStart = 700.0f (0x442f0000)
    self->Data.fFadeOutStart = 700.0f;

    // Set fFadeOutEnd = 4000.0f (0x457a0000)
    self->Data.fFadeOutEnd = 4000.0f;

    // xor eax, eax; mov qword ptr [rcx + 8], rax
    // Zero fFadeInStart and fFadeInEnd (QWORD at &Data.fFadeInStart)
    self->Data.fFadeInStart = 0.0f;
    self->Data.fFadeInEnd = 0.0f;

    // lea r8, [rip -> DAT_142c92520]; add rcx, 0x18; mov edx, r9d; call memcpy_s
    // Copy ucDefaultFadeInAS to ucFadeInCurveA (4 bytes)
    memcpy_s(self->Data.ucFadeInCurveA, 4, DAT_142c92520, 4);

    // mov r9d, 4; lea rcx, [rbx + 0x1c]; lea r8, [rip -> DAT_142c92524]; mov edx, r9d; call memcpy_s
    // Copy ucDefaultFadeOutAS to ucFadeOutCurveA (4 bytes)
    memcpy_s(self->Data.ucFadeOutCurveA, 4, DAT_142c92524, 4);

    return self;
}
}   // namespace f4m_1404c01b0

// @f4 0x1404c0220
namespace f4m_1404c0220 {
extern float DAT_1459d9c28;

float FUN_1404c0220(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1f);
    if (!(value1 != 0)) {
        const float value2 = *reinterpret_cast<const float*>(arg1 + 0x14);
        return value2;
    }
    const float value2 = DAT_1459d9c28;
    return value2;
}
}   // namespace f4m_1404c0220

// @f4 0x1404c0830
namespace f4m_1404c0830 {
// FUN_1404c0830: whether the 32-bit value at +0x24 is zero.
// src: reasoned (name unknown)
struct Object_1404c0830 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t unk20;  // 20
    uint32_t value;  // 24

    bool FUN_1404c0830();
};

bool Object_1404c0830::FUN_1404c0830()
{
    return value == 0;
}
}   // namespace f4m_1404c0830

// @f4 0x1404c0840
namespace f4m_1404c0840 {
struct Record_1404c0840
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int unk20;
    unsigned int value;
};

bool FUN_1404c0840(const Record_1404c0840* record)
{
    return record->value == 1;
}
}   // namespace f4m_1404c0840

// @f4 0x1404c0850
namespace f4m_1404c0850 {
class BGSSoundOutput;

unsigned int FUN_1404c0850(const BGSSoundOutput*)
{
    return 0x2u;
}
}   // namespace f4m_1404c0850

// @f4 0x1404c0860
namespace f4m_1404c0860 {
struct Record_1404c0860
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
};
unsigned int FUN_1404c0860(const Record_1404c0860* record)
{
    return record->unk20 & 0x1u;
}
}   // namespace f4m_1404c0860

// @f4 0x1404c0870
namespace f4m_1404c0870 {
struct Flags
{
	char pad00[0x20];
	unsigned int uiFlags;
};

unsigned int FUN_1404c0870(const Flags* apThis)
{
	return (apThis->uiFlags >> 2) & 0x1;
}
}   // namespace f4m_1404c0870

// @f4 0x1404c0880
namespace f4m_1404c0880 {
struct Flags
{
	char pad00[0x20];
	unsigned int uiFlags;
};

unsigned int FUN_1404c0880(const Flags* apThis)
{
	return (apThis->uiFlags >> 3) & 0x1;
}
}   // namespace f4m_1404c0880

// @f4 0x1404c0890
namespace f4m_1404c0890 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404c0890(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c0890

// @f4 0x1404c08a0
namespace f4m_1404c08a0 {
struct AttenuationCharacteristics;

struct SpeakerBias
{
    uint8_t percentages[8];
};

struct SoundOutputModel
{
    void* vtable;
    AttenuationCharacteristics* attenuation;
    const SpeakerBias* speakerBias;

    bool FUN_1404c08a0(uint32_t sourceChannels, uint32_t channel, float (&levels)[8]) const;
};

bool SoundOutputModel::FUN_1404c08a0(uint32_t sourceChannels, uint32_t channel, float (&levels)[8]) const
{
    const SpeakerBias* bias = speakerBias;
    if (bias && sourceChannels <= 2)
    {
        int32_t biasIndex = 0;
        if (sourceChannels == 2)
            biasIndex = static_cast<int32_t>(channel + 1);
        const float percentToLevel = 0.01f;
        for (size_t speaker = 0; speaker < 8; ++speaker)
            levels[speaker] = bias[biasIndex].percentages[speaker] * percentToLevel;
        return true;
    }
    const float muted[8] = {};
    memcpy(levels, muted, sizeof(levels));
    return false;
}
}   // namespace f4m_1404c08a0

// @f4 0x1404c09a0
namespace f4m_1404c09a0 {
// Whether a sound is audible at a distance: always without distance attenuation or attenuation data, otherwise when the attenuation at that distance is above 0.00001.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-09)
class BSISoundOutputModel
{
public:
    // CommonLibF4 names the type only; its slots by their vtable offset
    struct BSIAttenuationCharacteristics
    {
        virtual ~BSIAttenuationCharacteristics();
        virtual void unknownVirtual008() const;
        virtual void unknown010() const;
        virtual float unknown018(float distance) const;
    };

    virtual ~BSISoundOutputModel();
    virtual bool DoGetUsesHRTF() const = 0;
    virtual bool DoGetHasSpeakerBias() const = 0;
    virtual bool DoGetSpeakerBias(uint32_t srcChannels, uint32_t channel, float (&levels)[8]) const = 0;
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetUseDoppler() const = 0;
    virtual bool DoGetUseSoSDelay() const = 0;
    virtual bool DoGetAudibility(float distance) const = 0;
    virtual uint32_t DoGetSupportedInputChannels() const = 0;
    virtual const BSIAttenuationCharacteristics* DoGetAttenuation() const = 0;
};

// src: RTTI (BGSSoundOutput; BSISoundOutputModel at +0x20)
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
public:
    bool DoGetAudibility(float distance) const;   // src: CommonLibF4 FormComponents.h (BSISoundOutputModel slot 07; vtable from the f4decomp symbol map)
};

bool BGSSoundOutput::DoGetAudibility(float distance) const
{
    if (DoGetAttenuatesWithDistance())
    {
        const BSIAttenuationCharacteristics* attenuation = DoGetAttenuation();
        if (attenuation)
        {
            if (!(attenuation->unknown018(distance) > 0.00001f))
                return false;
            return true;
        }
    }
    return true;
}
}   // namespace f4m_1404c09a0

// @f4 0x1404c0a00
namespace f4m_1404c0a00 {
// The reverb send level: the stored percentage as a fraction.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSISoundOutputModel
{
public:
    struct BSIAttenuationCharacteristics;

    virtual ~BSISoundOutputModel();
    virtual bool DoGetUsesHRTF() const = 0;
    virtual bool DoGetHasSpeakerBias() const = 0;
    virtual bool DoGetSpeakerBias(uint32_t srcChannels, uint32_t channel, float (&levels)[8]) const = 0;
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetUseDoppler() const = 0;
    virtual bool DoGetUseSoSDelay() const = 0;
    virtual bool DoGetAudibility(float distance) const = 0;
    virtual uint32_t DoGetSupportedInputChannels() const = 0;
    virtual const BSIAttenuationCharacteristics* DoGetAttenuation() const = 0;
    virtual float DoGetReverbSendLevel() const = 0;
};

// src: RTTI (BGSSoundOutput; BSISoundOutputModel at +0x20); members after CommonLibF4 TESForms.h, the byte at +0x43
// (inside what CommonLibF4 calls flags) named after the getter that reads it.
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
public:
    float DoGetReverbSendLevel() const;   // src: CommonLibF4 FormComponents.h (BSISoundOutputModel slot 0A; vtable from the f4decomp symbol map)

    void* attenuation;            // 028
    void* speakerOutputArrays;    // 030
    void* effectChain;            // 038
    unsigned char unknown040[0x3];
    uint8_t reverbSendPercent;    // 043
};

float BGSSoundOutput::DoGetReverbSendLevel() const
{
    return static_cast<float>(reverbSendPercent) * 0.01f;
}
}   // namespace f4m_1404c0a00

// @f4 0x1404c0a20
namespace f4m_1404c0a20 {
// Returns the first sound category id.  src: traced callee
extern "C" uint32_t FUN_140832480();

// Returns the second sound category id.  src: traced callee
extern "C" uint32_t FUN_140832490();

// The sound output object.  src: RTTI (BGSSoundOutput)
struct BGSSoundOutput {
    uint8_t m_pad00[0x20];
    uint32_t m_uField20;   // +0x20
};

// Reports whether the value is valid for the output.  src: RTTI
// (BGSSoundOutput, virtual function slot 11)
bool FUN_1404c0a20(BGSSoundOutput* self, uint32_t uValue)
{
    uint32_t uFlags = self->m_uField20;
    uint8_t ucBit = (uint8_t)(uFlags >> 1) & 1;

    if (!ucBit) {
        if (uValue == FUN_140832490() || uValue == FUN_140832480())
            return false;
    }

    return true;
}
}   // namespace f4m_1404c0a20

// @f4 0x1404c0a60
namespace f4m_1404c0a60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
};

unsigned int FUN_1404c0a60(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1404c0a60

// @f4 0x1404c0a70
namespace f4m_1404c0a70 {
struct Data_1404c0a70
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned char member;
};
struct Record_1404c0a70
{
    unsigned __int64 field00, field08, field10;
    Data_1404c0a70* data;
};

// src: reasoned - returns an embedded member address when the data object exists.
void* GetOptionalDataMember(const Record_1404c0a70* record)
{
    if (record->data)
        return &record->data->member;
    return 0;
}
}   // namespace f4m_1404c0a70

// @f4 0x1404c0a90
namespace f4m_1404c0a90 {
struct VirtualTable {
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
};

struct VirtualObject {
    VirtualTable* vtable;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
};

void FUN_1404c0a90(VirtualObject* self)
{
    VirtualObject* base = reinterpret_cast<VirtualObject*>(reinterpret_cast<char*>(self) - 0x20);
    typedef void (*VirtualMethod)(VirtualObject*);
    reinterpret_cast<VirtualMethod>(base->vtable->unk1D0)(base);
}
}   // namespace f4m_1404c0a90

// @f4 0x1404c0ab0
namespace f4m_1404c0ab0 {
struct Record_1404c0ab0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char FUN_1404c0ab0(const Record_1404c0ab0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404c0ab0

// @f4 0x1404c0b60
namespace f4m_1404c0b60 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	float f8;
	float fc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};



void FUN_1404c0b60(Object* apThis, float afArg1, float afArg2, unsigned char auiArg3, unsigned char auiArg4, unsigned char auiArg5, unsigned char auiArg6)
{
	apThis->f8 = afArg1;
	apThis->fc = afArg2;
	apThis->u0 = 0;
	apThis->u10 = 0;
	apThis->u15 = (unsigned char)((unsigned char)auiArg4);
	apThis->u14 = (unsigned char)auiArg3;
	apThis->u16 = (unsigned char)((unsigned char)auiArg5);
	apThis->u17 = (unsigned char)((unsigned char)auiArg6);
}
}   // namespace f4m_1404c0b60

// @f4 0x1404c0b90
namespace f4m_1404c0b90 {
struct Point2
{
    float x;
    float y;
};

struct PointArray
{
    Point2* points;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct PointList
{
    uint8_t listHeader[0x28];
    PointArray vertices;
};

Point2* FUN_1404c1880(PointList* list);

uint32_t FUN_1404c0b90(PointList* list, float x, float y)
{
    Point2* point = FUN_1404c1880(list);
    if (point)
    {
        point->x = x;
        point->y = y;
    }
    return list->vertices.count - 1;
}
}   // namespace f4m_1404c0b90

// @f4 0x1404c0c00
namespace f4m_1404c0c00 {
uint64_t FUN_1401317f0(uint64_t, uint64_t, uint32_t);

uint64_t FUN_1404c0c00(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_1401317f0(arg1, reinterpret_cast<uintptr_t>(&outputValue1), 4);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint32_t value3 = outputValue1;
        *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(value3);
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_1404c0c00

// @f4 0x1404c0c70
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED")
namespace f4m_1404c0c70 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED
#define F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED
class BGSAudioEffectChain : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1404c0c70(FormReference<BGSAudioEffectChain>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSAudioEffectChain*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1404c0c70
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED")

// @f4 0x1404c0cf0
namespace f4m_1404c0cf0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1404c0cf0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1404c0cf0

// @f4 0x1404c0d30
namespace f4m_1404c0d30 {
class TESForm;
class BGSSoundOutput;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSSoundOutput, 135>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(135, this);
}
}   // namespace f4m_1404c0d30

// @f4 0x1404c0e20
namespace f4m_1404c0e20 {
extern unsigned char DAT_142c92508[];

uint64_t FUN_1404c0e20(uint64_t arg1)
{
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(arg1), static_cast<size_t>(0x18), reinterpret_cast<const void*>(reinterpret_cast<uintptr_t>(DAT_142c92508)), static_cast<size_t>(0x18)));
    return arg1;
}
}   // namespace f4m_1404c0e20

// @f4 0x1404c0e50
namespace f4m_1404c0e50 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_1404c0e50(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_1404c0e50

// @f4 0x1404c0f70
namespace f4m_1404c0f70 {
class TESForm;
class BGSSoundOutput;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSSoundOutput, 135>::~ConcreteFormFactory()
{
    FUN_140151c30(135);
    FUN_140151af0(this);
}
}   // namespace f4m_1404c0f70
