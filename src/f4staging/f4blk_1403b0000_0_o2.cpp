// src/f4staging/f4blk_1403b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x1403b00d0
namespace f4m_1403b00d0 {
// addr: 0x1403b00d0
// src: reasoned name, ambient color getter of a cell

struct LightingTemplate_1403b00d0;

extern "C" unsigned int FUN_140378c40(LightingTemplate_1403b00d0* tmpl);

struct InteriorData_1403b00d0
{
    unsigned int uiAmbient;    // +0x00
    char pad0[0x54];
    unsigned char ucFlags;     // +0x58
};

struct Cell_1403b00d0
{
    char pad0[0x40];
    unsigned char ucCellFlags;                     // +0x40
    char pad1[0x0f];
    InteriorData_1403b00d0* pInteriorData;         // +0x50
    char pad2[0x80];
    LightingTemplate_1403b00d0* pLightingTemplate; // +0xd8
};

void FUN_1403b00d0(Cell_1403b00d0* self, float* acolColor)
{
    unsigned int uiColor;
    if ((self->ucCellFlags & 1) && self->pInteriorData) {
        if ((self->pInteriorData->ucFlags & 1) && self->pLightingTemplate)
            uiColor = FUN_140378c40(self->pLightingTemplate);
        else
            uiColor = self->pInteriorData->uiAmbient;
    } else {
        uiColor = 0;
    }
    acolColor[0] = (float)(unsigned char)uiColor * (1.0f / 255.0f);
    acolColor[1] = (float)(unsigned char)((unsigned short)uiColor >> 8) * (1.0f / 255.0f);
    acolColor[2] = (float)(unsigned char)(uiColor >> 16) * (1.0f / 255.0f);
}
}   // namespace f4m_1403b00d0

// @f4 0x1403b01c0
namespace f4m_1403b01c0 {
// src: PDB 1.10.155
struct NiColor
{
    float r;
    float g;
    float b;
};

// src: PDB 1.10.155
struct INTERIOR_DATA
{
    unsigned int iAmbient;                           // 00
    unsigned int iDirectional;                       // 04
    unsigned int iFogColorNear;                      // 08
    float fFogNear;                                  // 0C
    float fFogFar;                                   // 10
    unsigned int iDirectionalXY;                     // 14
    unsigned int iDirectionalZ;                      // 18
    float fDirectionalFade;                          // 1C
    float fClipDist;                                 // 20
    float fFogPower;                                 // 24
    char gap28[0x30];                                // 28
    unsigned int uiLightingTemplateInheritanceFlags; // 58
};

// src: PDB 1.10.155
struct BGSLightingTemplate
{
    char gap0[0x20];                                 // 00
};

// src: PDB 1.10.155
struct TESObjectCELL
{
    char gap0[0x40];                                 // 00
    unsigned __int16 sCellFlags;                     // 40
    char gap42[0xE];                                 // 42
    union
    {
        void* pCellData;                             // 50
        INTERIOR_DATA* pCellDataInterior;
    } ___u10;
    char gap58[0x80];                                // 58
    BGSLightingTemplate* pLightingTemplate;          // D8

    // src: PDB 1.10.155
    void GetDataDirectionalColor(NiColor* acolColor);
};

int __fastcall FUN_140378cc0(BGSLightingTemplate* thisPtr); // BGSLightingTemplate::GetDataDirectional

// Fills the cell's directional colour, each byte channel scaled from 0..255 to 0..1.
void __fastcall TESObjectCELL::GetDataDirectionalColor(NiColor* acolColor)
{
    int dataDirectional;

    if ((this->sCellFlags & 1) != 0 && this->___u10.pCellData != nullptr)
    {
        if ((this->___u10.pCellDataInterior->uiLightingTemplateInheritanceFlags & 2) != 0 && this->pLightingTemplate != nullptr)
            dataDirectional = FUN_140378cc0(this->pLightingTemplate);
        else
            dataDirectional = this->___u10.pCellDataInterior->iDirectional;
    }
    else
    {
        dataDirectional = 0;
    }

    acolColor->r = (float)(unsigned __int8)dataDirectional * 0.003921569f;
    acolColor->g = (float)(unsigned __int8)((unsigned __int16)dataDirectional >> 8) * 0.003921569f;
    acolColor->b = (float)(unsigned __int8)((unsigned int)dataDirectional >> 16) * 0.003921569f;
}
}   // namespace f4m_1403b01c0

// @f4 0x1403b0270
namespace f4m_1403b0270 {
// name: returns base form id or owner's

// src: reasoned name (reads a form's base object and returns its form ID, following an owner reference)
struct TESForm {
    uint32_t pad00[5];
    uint32_t formID;
    uint64_t pad18[8];
    uint8_t flags;
    uint64_t pad59[16];
    void* owner;
};

struct TESObjectREFR {
    uint64_t pad00[8];
    uint8_t flags;
    uint8_t pad41[0xf];
    TESForm* baseForm;
    uint64_t pad58[16];
    void* owner;
};

uint32_t FUN_140378d40(void* owner);

// src: reasoned name (returns the form ID of the reference's base form, or of the owner's base form)
uint32_t GetReferenceBaseFormID_1403b0270(TESObjectREFR* ref)
{
    if ((ref->flags & 1) != 0) {
        TESForm* base = ref->baseForm;
        if (base != nullptr) {
            if ((base->flags & 0x20) != 0) {
                void* owner = ref->owner;
                if (owner != nullptr) {
                    return FUN_140378d40(owner);
                }
            }
            return base->formID;
        }
    }
    return 0;
}
}   // namespace f4m_1403b0270

// @f4 0x1403b02b0
namespace f4m_1403b02b0 {
void FUN_1403b02b0(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if ((value1 & 1) == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x41);
    if ((value2 & 1) != 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value3 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value3 + 0x14) = (static_cast<uint32_t>(arg2) > 0x168) ? 0x168 : static_cast<uint32_t>(arg2);
    return;
}
}   // namespace f4m_1403b02b0

// @f4 0x1403b02e0
namespace f4m_1403b02e0 {
struct Data1403b02e0 {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct Value1403b02e0 {
    char pad00[0x18];
    uint32_t value;
};

struct Object1403b02e0 {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    Value1403b02e0* data;     // 50
    char pad58[0x80];
    void* override;    // d8
    uint32_t FUN_1403b02e0();
};

uint32_t FUN_140378d70(void* override);

uint32_t Object1403b02e0::FUN_1403b02e0()
{
    if (flags & 1) {
        Value1403b02e0* d = data;
        if (d) {
            if (reinterpret_cast<Data1403b02e0*>(d)->flags & 0x20) {
                void* o = override;
                if (o)
                    return FUN_140378d70(o);
            }
            return d->value;
        }
    }
    return 0;
}
}   // namespace f4m_1403b02e0

// @f4 0x1403b0320
namespace f4m_1403b0320 {
void FUN_1403b0320(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if ((value1 & 1) == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x41);
    if ((value2 & 1) != 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value3 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value3 + 0x18) = (static_cast<uint32_t>(arg2) > 0x168) ? 0x168 : static_cast<uint32_t>(arg2);
    return;
}
}   // namespace f4m_1403b0320

// @f4 0x1403b0350
namespace f4m_1403b0350 {
extern "C" float FUN_140378da0(void* self);

extern "C" float DAT_142c48d60;

struct Obj_1403b0350 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0xf];
    void* unk50;
    uint8_t unk58[0x80];
    void* unkD8;
};

struct Sub_1403b0350 {
    uint8_t unk00[0x1c];
    float value1c;
    uint8_t unk20[0x38];
    uint8_t flags58;
};

extern "C" float FUN_1403b0350(Obj_1403b0350* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub_1403b0350* sub = static_cast<Sub_1403b0350*>(self->unk50);
        if (sub != nullptr) {
            if ((sub->flags58 & 0x40) != 0) {
                void* p = self->unkD8;
                if (p != nullptr) {
                    return FUN_140378da0(p);
                }
            }
            return sub->value1c;
        }
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1403b0350

// @f4 0x1403b0390
namespace f4m_1403b0390 {
struct FUN_1403b0390_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0390(FUN_1403b0390_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x1c);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0390

// @f4 0x1403b03c0
namespace f4m_1403b03c0 {
struct Data1403b03c0 {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct Value1403b03c0 {
    char pad00[0x8];
    uint32_t value;
};

struct Object1403b03c0 {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    Value1403b03c0* data;     // 50
    char pad58[0x80];
    void* override;    // d8
    uint32_t FUN_1403b03c0();
};

uint32_t FUN_140378dc0(void* override);

uint32_t Object1403b03c0::FUN_1403b03c0()
{
    if (flags & 1) {
        Value1403b03c0* d = data;
        if (d) {
            if (reinterpret_cast<Data1403b03c0*>(d)->flags & 4) {
                void* o = override;
                if (o)
                    return FUN_140378dc0(o);
            }
            return d->value;
        }
    }
    return 0;
}
}   // namespace f4m_1403b03c0

// @f4 0x1403b0400
namespace f4m_1403b0400 {
struct ValueOverride;

// Base record that carries a default value.
struct ValueSource
{
    uint8_t pad00[0x48];
    uint32_t value;  // 0x48
    uint8_t pad4C[0x0C];
    uint8_t flags;   // 0x58: bit 2 allows the owner to override the value
};

// Holder of a value source and an optional override.
struct ValueHolder
{
    uint8_t pad00[0x40];
    uint8_t flags;            // 0x40: bit 0 marks the source as valid
    uint8_t pad41[0x0F];
    ValueSource* source;      // 0x50
    uint8_t pad58[0x80];
    ValueOverride* override;  // 0xD8

    uint32_t FUN_1403b0400();
};

uint32_t FUN_140378dd0(ValueOverride* override);

// Returns the override's value when one applies, else the source's value, or 0 without a valid source.
uint32_t ValueHolder::FUN_1403b0400()
{
    if (!(flags & 1) || !source)
        return 0;
    if ((source->flags & 4) && override)
        return FUN_140378dd0(override);
    return source->value;
}
}   // namespace f4m_1403b0400

// @f4 0x1403b0440
namespace f4m_1403b0440 {
// src: PC_PDB_2019 0x1403b0440 (TESObjectCELL::GetDataFogNearColor, Shared/TESForms/World/TESObjectCELL.cpp)

struct NiColor
{
	float r;
	float g;
	float b;
};

union Color
{
	struct
	{
		uint8_t cRed;
		uint8_t cGreen;
		uint8_t cBlue;
		uint8_t cAlpha;
	};
	uint32_t iColor;
};

struct INTERIOR_DATA
{
	Color AmbientColor;                  // 00
	Color DirectionalColor;              // 04
	Color FogColorNear;                  // 08
	uint8_t pad0C[0x58 - 0x0C];
	uint32_t iInheritFlags;              // 58
	uint8_t pad5C[0x70 - 0x5C];
	float fFogHighNearScale;             // 70
};

class BGSLightingTemplate
{
public:
	float GetDataFogHighNearColorScale();

	uint8_t pad00[0x28];
	Color FogColorNear;                  // 28
};

uint32_t FUN_140378dc0(const BGSLightingTemplate* apTemplate);

class TESObjectCELL
{
public:
	enum
	{
		CF_INTERIOR = 1,
	};
	enum
	{
		INHERIT_FOG_NEAR_COLOR = 4,
	};

	bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }

	uint32_t GetFogNearColor() const
	{
		if (IsInterior() && pCellDataInterior)
		{
			if ((pCellDataInterior->iInheritFlags & INHERIT_FOG_NEAR_COLOR) && pLightingTemplate)
				return FUN_140378dc0(pLightingTemplate);
			return pCellDataInterior->FogColorNear.iColor;
		}
		return 0;
	}

	float GetDataFogHighNearColorScale() const
	{
		if (IsInterior() && pCellDataInterior)
		{
			if ((pCellDataInterior->iInheritFlags & INHERIT_FOG_NEAR_COLOR) && pLightingTemplate)
				return pLightingTemplate->GetDataFogHighNearColorScale();
			return pCellDataInterior->fFogHighNearScale;
		}
		return 0.0f;
	}

	void GetDataFogNearColor(NiColor& acolColor);

	uint8_t pad00[0x40];
	uint16_t sCellFlags;                 // 40
	uint8_t pad42[0x50 - 0x42];
	INTERIOR_DATA* pCellDataInterior;    // 50
	uint8_t pad58[0xD8 - 0x58];
	BGSLightingTemplate* pLightingTemplate; // D8
};

void TESObjectCELL::GetDataFogNearColor(NiColor& acolColor)
{
	uint32_t iColor = GetFogNearColor();
	acolColor.r = (uint8_t)iColor * (1.0f / 255.0f);
	acolColor.g = (uint8_t)((uint16_t)iColor >> 8) * (1.0f / 255.0f);
	acolColor.b = (uint8_t)(iColor >> 16) * (1.0f / 255.0f);

	float fScale = GetDataFogHighNearColorScale();
	acolColor.r *= fScale;
	acolColor.g *= fScale;
	acolColor.b *= fScale;
}
}   // namespace f4m_1403b0440

// @f4 0x1403b0540
namespace f4m_1403b0540 {
struct Owner_1403b0540;

struct Data_1403b0540
{
	char pad0[0x48];
	uint32_t color;         // 0x48
	char pad4c[0x58 - 0x4c];
	uint32_t flags;         // 0x58
	char pad5c[0x74 - 0x5c];
	float fade;             // 0x74
};

uint32_t FUN_140378dd0(Owner_1403b0540* owner);
float FUN_140378fd0(Owner_1403b0540* owner);

struct Light_1403b0540
{
	char pad0[0x40];
	uint32_t flags;             // 0x40
	char pad44[0x50 - 0x44];
	Data_1403b0540* data;       // 0x50
	char pad58[0xd8 - 0x58];
	Owner_1403b0540* owner;     // 0xd8

	uint32_t GetColor()
	{
		if ((flags & 1) && data) {
			if ((data->flags & 4) && owner)
				return FUN_140378dd0(owner);
			return data->color;
		}
		return 0;
	}

	float GetFade()
	{
		if ((flags & 1) && data) {
			if ((data->flags & 4) && owner)
				return FUN_140378fd0(owner);
			return data->fade;
		}
		return 0.0f;
	}

	void FUN_1403b0540(float* out);
};

void Light_1403b0540::FUN_1403b0540(float* out)
{
	uint32_t color = GetColor();
	const float scale = 1.0f / 255.0f;
	out[0] = (float)(int)(uint8_t)color * scale;
	out[1] = (float)(int)(uint8_t)((uint16_t)color >> 8) * scale;
	out[2] = (float)(int)(uint8_t)(color >> 16) * scale;
	float fade = GetFade();
	out[0] = out[0] * fade;
	out[1] = out[1] * fade;
	out[2] = out[2] * fade;
}
}   // namespace f4m_1403b0540

// @f4 0x1403b0640
namespace f4m_1403b0640 {
struct FUN_1403b0640_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0640(FUN_1403b0640_Target* self, uint32_t edx_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                uint32_t* target = (uint32_t*)rax_val;
                target[0x8 / 4] = edx_val;
            }
        }
    }
}
}   // namespace f4m_1403b0640

// @f4 0x1403b0660
namespace f4m_1403b0660 {
struct BindingTarget
{
    uint8_t targetState[0x48];
    uint32_t value;
};
struct ObjectBinding
{
    uint8_t bindingState[0x40];
    uint8_t activationFlags;
    uint8_t updateFlags;
    void* owner;
    BindingTarget* target;
};

void FUN_1403b0660(ObjectBinding* binding, uint32_t value)
{
    if ((binding->activationFlags & 1) && !(binding->updateFlags & 1))
    {
        BindingTarget* target = binding->target;
        if (target)
            target->value = value;
    }
}
}   // namespace f4m_1403b0660

// @f4 0x1403b0680
namespace f4m_1403b0680 {
struct Data1403b0680 {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct Value1403b0680 {
    char pad00[0x64];
    uint32_t value;
};

struct Object1403b0680 {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    Value1403b0680* data;     // 50
    char pad58[0x80];
    void* override;    // d8
    uint32_t FUN_1403b0680();
};

uint32_t FUN_140378de0(void* override);

uint32_t Object1403b0680::FUN_1403b0680()
{
    if (flags & 1) {
        Value1403b0680* d = data;
        if (d) {
            if (reinterpret_cast<Data1403b0680*>(d)->flags & 4) {
                void* o = override;
                if (o)
                    return FUN_140378de0(o);
            }
            return d->value;
        }
    }
    return 0;
}
}   // namespace f4m_1403b0680

// @f4 0x1403b06c0
namespace f4m_1403b06c0 {
struct Data1403b06c0 {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct Value1403b06c0 {
    char pad00[0x68];
    uint32_t value;
};

struct Object1403b06c0 {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    Value1403b06c0* data;     // 50
    char pad58[0x80];
    void* override;    // d8
    uint32_t FUN_1403b06c0();
};

uint32_t FUN_140378df0(void* override);

uint32_t Object1403b06c0::FUN_1403b06c0()
{
    if (flags & 1) {
        Value1403b06c0* d = data;
        if (d) {
            if (reinterpret_cast<Data1403b06c0*>(d)->flags & 4) {
                void* o = override;
                if (o)
                    return FUN_140378df0(o);
            }
            return d->value;
        }
    }
    return 0;
}
}   // namespace f4m_1403b06c0

// @f4 0x1403b0700
namespace f4m_1403b0700 {
extern "C" int FUN_140378de0(void* self);
extern "C" float FUN_140378fe0(void* self);
extern "C" float DAT_142c5b73c;

struct Cls_1403b0700 {
    uint8_t unk00[0x40];
    uint8_t unk40;
    uint8_t unk41[0xf];
    void* unk50;
    uint8_t unk58[0x80];
    void* unk_d8;
};

extern "C" void FUN_1403b0700(Cls_1403b0700* self, float* out)
{
    uint32_t color;
    if ((self->unk40 & 1) != 0 && self->unk50 != nullptr) {
        uint8_t* p = static_cast<uint8_t*>(self->unk50);
        if ((p[0x58] & 4) != 0 && self->unk_d8 != nullptr) {
            color = static_cast<uint32_t>(FUN_140378de0(self->unk_d8));
        } else {
            color = *reinterpret_cast<uint32_t*>(p + 0x64);
        }
    } else {
        color = 0;
    }

    const float scale = DAT_142c5b73c;
    uint32_t c = color;
    uint32_t b0 = c & 0xff;
    uint16_t w = static_cast<uint16_t>(c);
    uint16_t secondWord = static_cast<uint16_t>(w >> 8);
    uint8_t b1 = static_cast<uint8_t>(secondWord);
    uint32_t b2 = (c >> 0x10) & 0xff;

    out[0] = static_cast<float>(static_cast<int>(b0)) * scale;
    out[1] = static_cast<float>(static_cast<int>(b1)) * scale;
    out[2] = static_cast<float>(static_cast<int>(b2)) * scale;

    float mul;
    if ((self->unk40 & 1) != 0 && self->unk50 != nullptr) {
        uint8_t* p = static_cast<uint8_t*>(self->unk50);
        if ((p[0x58] & 4) != 0 && self->unk_d8 != nullptr) {
            mul = FUN_140378fe0(self->unk_d8);
        } else {
            mul = *reinterpret_cast<float*>(p + 0x78);
        }
    } else {
        mul = 0.0f;
    }

    out[0] = mul * out[0];
    out[1] = mul * out[1];
    out[2] = mul * out[2];
}
}   // namespace f4m_1403b0700

// @f4 0x1403b0800
namespace f4m_1403b0800 {
// src: PC_PDB_2019 0x1403b0800

class NiColor;

class BGSLightingTemplate
{
public:
    float GetDataFogHighFarColorScale();
};

unsigned int FUN_140378df0(BGSLightingTemplate* pTemplate);

class NiColor
{
public:
    float r;                            // 0x00
    float g;                            // 0x04
    float b;                            // 0x08
};

// The data block an interior cell points at.
struct INTERIOR_DATA
{
    uint8_t  m_reserved[0x58];
    uint8_t  flags;                     // 0x58 bit 2: the lighting template overrides the block
    uint8_t  m_reserved2[0x0F];
    uint32_t uiFogHighFar;              // 0x68
    uint8_t  m_reserved3[0x10];
    float    fFogHighFarScale;          // 0x7C
};

class TESObjectCELL
{
public:
    void GetDataFogHighFarColor(NiColor& acolColor);

private:
    uint8_t m_reserved[0x40];
    uint16_t sCellFlags;                            // 0x40 bit 0: interior
    uint8_t m_reserved2[0x0E];
    INTERIOR_DATA* pCellData;                       // 0x50
    uint8_t m_reserved3[0x80];
    BGSLightingTemplate* pLightingTemplate;         // 0xD8
};

void TESObjectCELL::GetDataFogHighFarColor(NiColor& acolColor)
{
    unsigned int uiColor;
    if ((sCellFlags & 1) != 0 && pCellData != 0)
    {
        if ((pCellData->flags & 4) != 0 && pLightingTemplate != 0)
            uiColor = FUN_140378df0(pLightingTemplate);
        else
            uiColor = pCellData->uiFogHighFar;
    }
    else
    {
        uiColor = 0;
    }

    acolColor.r = (float)(int)(uiColor & 0xFF) * (1.0f / 255.0f);
    acolColor.g = (float)(unsigned char)((unsigned short)uiColor >> 8) * (1.0f / 255.0f);
    acolColor.b = (float)(int)((uiColor >> 16) & 0xFF) * (1.0f / 255.0f);

    float fScale;
    if ((sCellFlags & 1) != 0 && pCellData != 0)
    {
        if ((pCellData->flags & 4) != 0 && pLightingTemplate != 0)
            fScale = pLightingTemplate->GetDataFogHighFarColorScale();
        else
            fScale = pCellData->fFogHighFarScale;
    }
    else
    {
        fScale = 0.0f;
    }

    acolColor.r *= fScale;
    acolColor.g *= fScale;
    acolColor.b *= fScale;
}
}   // namespace f4m_1403b0800

// @f4 0x1403b0b00
namespace f4m_1403b0b00 {
extern "C" float FUN_140379040(void* self);

struct Obj_1403b0b00 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* ptr50;
    uint8_t unk58[0x80];
    void* ptrD8;
};

struct Sub_1403b0b00 {
    uint8_t unk00[0x0C];
    float value0C;
    uint8_t unk10[0x48];
    uint8_t flags58;
};

extern "C" float FUN_1403b0b00(Obj_1403b0b00* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub_1403b0b00* sub = static_cast<Sub_1403b0b00*>(self->ptr50);
        if (sub != nullptr) {
            if ((sub->flags58 & 8) != 0) {
                void* p = self->ptrD8;
                if (p != nullptr) {
                    return FUN_140379040(p);
                }
            }
            return sub->value0C;
        }
    }
    return 0.0f;
}
}   // namespace f4m_1403b0b00

// @f4 0x1403b0b40
namespace f4m_1403b0b40 {
struct FUN_1403b0b40_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0b40(FUN_1403b0b40_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(rax_val);
                target[0x0c / 4] = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0b40

// @f4 0x1403b0b70
namespace f4m_1403b0b70 {
struct Lookup50;
struct ObjectD8;

// Stand-in for the object owning the lookup pointer.
struct Owner {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0f];
    Lookup50* field50;
    uint8_t unk58[0x80];
    ObjectD8* fieldD8;
};

// Stand-in for the entry found at Owner+0x50.
struct Lookup50 {
    uint8_t unk00[0x10];
    float value10;
    uint8_t unk14[0x44];
    uint8_t flags58;
};

struct ObjectD8 {
    uint8_t unk00[0x30];
    float value30;
};

float FUN_140379060(ObjectD8* obj);

// Returns the lookup value; when the entry is flagged, the alternate
// object's value is used instead.
float FUN_1403b0b70(Owner* self)
{
    if ((self->flags40 & 1) != 0) {
        Lookup50* entry = self->field50;
        if (entry != 0) {
            if ((entry->flags58 & 0x10) != 0) {
                ObjectD8* other = self->fieldD8;
                if (other != 0)
                    return FUN_140379060(other);
            }
            return entry->value10;
        }
    }

    return 0.0f;
}
}   // namespace f4m_1403b0b70

// @f4 0x1403b0bb0
namespace f4m_1403b0bb0 {
struct FUN_1403b0bb0_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0bb0(FUN_1403b0bb0_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(rax_val);
                target[0x10 / 4] = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0bb0

// @f4 0x1403b0be0
namespace f4m_1403b0be0 {
struct ValueOverride;

struct ValueSettings
{
    uint8_t settingsStorage[0x58];
    uint32_t flags;
    float value;
};

struct ValueSource
{
    uint8_t sourceStorage[0x40];
    uint32_t flags;
    uint32_t updateFlags;
    void* owner;
    const ValueSettings* settings;
    uint8_t sourceState[0x80];
    const ValueOverride* overrideValue;
};

float FUN_140379080(const ValueOverride* overrideValue);

float FUN_1403b0be0(const ValueSource* source)
{
    if (source->flags & 1)
    {
        if (const ValueSettings* settings = source->settings)
        {
            if ((settings->flags & 4) && source->overrideValue)
            {
                return FUN_140379080(source->overrideValue);
            }
            return settings->value;
        }
    }
    return 0.0f;
}
}   // namespace f4m_1403b0be0

// @f4 0x1403b0c20
namespace f4m_1403b0c20 {
struct FUN_1403b0c20_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0c20(FUN_1403b0c20_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x5c);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0c20

// @f4 0x1403b0c50
namespace f4m_1403b0c50 {
extern "C" float FUN_1403790a0(void* self);

struct Obj_1403b0c50 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* ptr50;
    uint8_t unk58[0x80];
    void* ptrD8;
};

struct Sub_1403b0c50 {
    uint8_t unk00[0x58];
    uint8_t flags58;
    uint8_t unk59[0x06];
    float value60;
};

extern "C" float FUN_1403b0c50(Obj_1403b0c50* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub_1403b0c50* sub = static_cast<Sub_1403b0c50*>(self->ptr50);
        if (sub != nullptr) {
            if ((sub->flags58 & 4) != 0) {
                void* p = self->ptrD8;
                if (p != nullptr) {
                    return FUN_1403790a0(p);
                }
            }
            return sub->value60;
        }
    }
    return 0.0f;
}
}   // namespace f4m_1403b0c50

// @f4 0x1403b0c90
namespace f4m_1403b0c90 {
struct FUN_1403b0c90_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0c90(FUN_1403b0c90_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x60);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0c90

// @f4 0x1403b0cc0
namespace f4m_1403b0cc0 {
extern float FUN_1403790c0(const void *owner);
// src: reasoned lookup of a captured value with an optional owner override.
float GetCapturedOverrideScalar(const void *capture) {
  const uint8_t *data = static_cast<const uint8_t *>(capture);
  if (data[0x40] & 1) {
    const void *entry = *reinterpret_cast<void *const *>(data + 0x50);
    if (entry) {
      if (*reinterpret_cast<const uint32_t *>(static_cast<const uint8_t *>(entry) + 0x58) & 4) {
        const void *owner = *reinterpret_cast<void *const *>(data + 0xD8);
        if (owner)
          return FUN_1403790c0(owner);
      }
      return *reinterpret_cast<const float *>(static_cast<const uint8_t *>(entry) + 0x80);
    }
  }
  return 0;
}
}   // namespace f4m_1403b0cc0

// @f4 0x1403b0d00
namespace f4m_1403b0d00 {
struct FUN_1403b0d00_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0d00(FUN_1403b0d00_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x80);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0d00

// @f4 0x1403b0d30
namespace f4m_1403b0d30 {
struct EffectMagnitudeOverride;

struct EffectDefinition
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint32_t flags;
    uint32_t reserved5c;
    uint32_t reserved60;
    uint32_t reserved64;
    uint32_t reserved68;
    uint32_t reserved6c;
    uint32_t reserved70;
    uint32_t reserved74;
    uint32_t reserved78;
    uint32_t reserved7c;
    uint32_t reserved80;
    float magnitude;
};

struct EffectEntry
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint32_t flags;
    uint32_t reserved44;
    uint64_t reserved48;
    EffectDefinition* definition;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    EffectMagnitudeOverride* magnitudeOverride;
};

float FUN_1403790e0(const EffectMagnitudeOverride* magnitudeOverride);

float FUN_1403b0d30(const EffectEntry* entry)
{
    if ((entry->flags & 1) && entry->definition)
    {
        if ((entry->definition->flags & 4) && entry->magnitudeOverride)
        {
            return FUN_1403790e0(entry->magnitudeOverride);
        }
        return entry->definition->magnitude;
    }
    return 0.0f;
}
}   // namespace f4m_1403b0d30

// @f4 0x1403b0d70
namespace f4m_1403b0d70 {
struct FUN_1403b0d70_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0d70(FUN_1403b0d70_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x84);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0d70

// @f4 0x1403b0da0
namespace f4m_1403b0da0 {
extern float DAT_142c48d60;
extern float FUN_140379100(void* arg);

struct RefrData_1403b0da0
{
    char pad00[0x24];
    float scale;                 
};

// src: RTTI
struct TESObjectREFR
{
    char pad00[0x40];
    uint8_t flags;               
    char pad41[0x0f];
    RefrData_1403b0da0* pData;             
    char pad58[0x80];
    void* pExtraData;            
};

float FUN_1403b0da0(TESObjectREFR* pRefr)
{
    if ((pRefr->flags & 1) != 0)
    {
        RefrData_1403b0da0* pData = pRefr->pData;
        if (pData != NULL)
        {
            if ((*(uint32_t*)((char*)pData + 0x58) & 0x100) != 0)
            {
                void* pExtra = pRefr->pExtraData;
                if (pExtra != NULL)
                    return FUN_140379100(pExtra);
            }

            return pData->scale;
        }
    }

    return DAT_142c48d60;
}
}   // namespace f4m_1403b0da0

// @f4 0x1403b0de0
namespace f4m_1403b0de0 {
struct FUN_1403b0de0_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0de0(FUN_1403b0de0_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x24);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0de0

// @f4 0x1403b0e10
namespace f4m_1403b0e10 {
struct Source_1403b0e10 {
    char pad[0x4c];
    float value;            // 0x4c
    char pad50[0x58 - 0x50];
    uint32_t flags;         // 0x58
};

struct Provider_1403b0e10;

struct Owner_1403b0e10 {
    char pad0[0x40];
    uint8_t flags;                  // 0x40
    char pad41[0x50 - 0x41];
    Source_1403b0e10* source;       // 0x50
    char pad58[0xd8 - 0x58];
    Provider_1403b0e10* provider;   // 0xd8
};

extern float DAT_142c48d60;
float FUN_140379120(Provider_1403b0e10* p);

float FUN_1403b0e10(Owner_1403b0e10* self)
{
    if (self->flags & 1) {
        Source_1403b0e10* src = self->source;
        if (src) {
            if (src->flags & 0x200) {
                Provider_1403b0e10* p = self->provider;
                if (p)
                    return FUN_140379120(p);
            }
            return src->value;
        }
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1403b0e10

// @f4 0x1403b0e50
namespace f4m_1403b0e50 {
struct FUN_1403b0e50_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0e50(FUN_1403b0e50_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x4c);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0e50

// @f4 0x1403b0e80
namespace f4m_1403b0e80 {
struct ScaleSource {
    uint8_t unknown00[0x58];
    uint8_t flags;
    uint8_t unknown59[0x13];
    float scale;
};

struct ScaledObject {
    uint8_t unknown00[0x40];
    uint8_t flags;
    uint8_t unknown41[0xf];
    ScaleSource* source;
    uint8_t unknown58[0x80];
    void* scaleOverride;
};

float FUN_140379140(void* scaleOverride);

// src: reasoned name (reads the scale from the object's source, or from its override, else 1.0)
float GetObjectScale(ScaledObject* object)
{
    if (object->flags & 1) {
        ScaleSource* source = object->source;
        if (source) {
            if ((source->flags & 4) && object->scaleOverride) {
                return FUN_140379140(object->scaleOverride);
            }
            return source->scale;
        }
    }
    return 1.0f;
}
}   // namespace f4m_1403b0e80

// @f4 0x1403b0ec0
namespace f4m_1403b0ec0 {
struct FUN_1403b0ec0_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0ec0(FUN_1403b0ec0_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x6c);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0ec0

// @f4 0x1403b0ef0
namespace f4m_1403b0ef0 {
extern "C" float FUN_140379160(void* self);

struct Obj_1403b0ef0 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* ptr50;
    uint8_t unk58[0x80];
    void* ptrD8;
};

struct Sub_1403b0ef0 {
    uint8_t unk00[0x20];
    float value20;
    uint8_t unk24[0x34];
    uint8_t flags58;
};

extern "C" float FUN_1403b0ef0(Obj_1403b0ef0* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub_1403b0ef0* sub = static_cast<Sub_1403b0ef0*>(self->ptr50);
        if (sub != nullptr) {
            if ((sub->flags58 & 0x80) != 0) {
                void* p = self->ptrD8;
                if (p != nullptr) {
                    return FUN_140379160(p);
                }
            }
            return sub->value20;
        }
    }
    return 0.0f;
}
}   // namespace f4m_1403b0ef0

// @f4 0x1403b0f30
namespace f4m_1403b0f30 {
struct FUN_1403b0f30_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0f30(FUN_1403b0f30_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x20);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0f30

// @f4 0x1403b0f60
namespace f4m_1403b0f60 {
extern "C" float FUN_140379180(void* self);

struct Obj_1403b0f60 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* ptr50;
    uint8_t unk58[0x80];
    void* ptrD8;
};

struct Sub_1403b0f60 {
    uint8_t unk00[0x50];
    float value50;
    uint8_t unk54[0x04];
    uint32_t flags58;
};

extern "C" float FUN_1403b0f60(Obj_1403b0f60* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub_1403b0f60* sub = static_cast<Sub_1403b0f60*>(self->ptr50);
        if (sub != nullptr) {
            if ((sub->flags58 & 0x400) != 0) {
                if (self->ptrD8 != nullptr) {
                    return FUN_140379180(self->ptrD8);
                }
            }
            return sub->value50;
        }
    }
    return 0.0f;
}
}   // namespace f4m_1403b0f60

// @f4 0x1403b0fa0
namespace f4m_1403b0fa0 {
struct FUN_1403b0fa0_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b0fa0(FUN_1403b0fa0_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x50);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0fa0

// @f4 0x1403b0fd0
namespace f4m_1403b0fd0 {
extern float FUN_1403791a0(const void *owner);
// src: reasoned lookup of a captured value with an optional owner override.
float GetCapturedOverrideWeight(const void *capture) {
  const uint8_t *data = static_cast<const uint8_t *>(capture);
  if (data[0x40] & 1) {
    const void *entry = *reinterpret_cast<void *const *>(data + 0x50);
    if (entry) {
      if (*reinterpret_cast<const uint32_t *>(static_cast<const uint8_t *>(entry) + 0x58) & 1024) {
        const void *owner = *reinterpret_cast<void *const *>(data + 0xD8);
        if (owner)
          return FUN_1403791a0(owner);
      }
      return *reinterpret_cast<const float *>(static_cast<const uint8_t *>(entry) + 0x54);
    }
  }
  return 0;
}
}   // namespace f4m_1403b0fd0
