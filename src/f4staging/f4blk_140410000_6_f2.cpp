// src/f4staging/f4blk_140410000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140416090
namespace f4m_140416090 {
// <lambda_588fdbb5bb064797202acd47243c5d9e>::operator()
// src: PC_PDB_2019 0x140416090
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI DAT_145c09018; // RTTI the light must derive from

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

class NiLight
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual const NiRTTI* GetRTTI() const;
    char pad08[0x170];
    float fValue; // +0x178
};

class NiAVObject_140416090
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Fn03(); virtual void Fn04(); virtual void Fn05(); virtual void Fn06(); virtual void Fn07();
    virtual void Fn08(); virtual void Fn09(); virtual void Fn10(); virtual void Fn11(); virtual void Fn12();
    virtual void Fn13(); virtual void Fn14(); virtual void Fn15(); virtual void Fn16(); virtual void Fn17();
    virtual void Fn18(); virtual void Fn19();
    virtual NiLight* IsLight(); // slot 20
};

class BSLight;
class ShadowSceneNode
{
public:
    BSLight* GetLight(NiLight* apLight);
    BSLight* AddLight(NiLight* apLight, bool abFlag);
};

struct Lambda_140416090
{
    ShadowSceneNode*& rpNode;
    BSVisit::BSVisitControl operator()(NiAVObject_140416090* apObject) const;
};

BSVisit::BSVisitControl Lambda_140416090::operator()(NiAVObject_140416090* apObject) const
{
    if (apObject)
    {
        NiLight* light = apObject->IsLight();
        if (light && !rpNode->GetLight(light))
        {
            for (const NiRTTI* rtti = light->GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
            {
                if (rtti == &DAT_145c09018)
                {
                    if (light->fValue == 0.0f)
                        light->fValue = 2.0f;
                    break;
                }
            }
            rpNode->AddLight(light, true);
        }
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_140416090

// @f4 0x140416a70
namespace f4m_140416a70 {
enum ENUM_FORM_ID
{
	FORM_SOUN = 0x12, // TESSound
	FORM_ACTI = 0x1b, // TESObjectACTI
	FORM_DOOR = 0x20, // TESObjectDOOR
	FORM_LIGH = 0x22, // TESObjectLIGH
	FORM_MSTT = 0x26, // BGSMovableStatic
	FORM_TERM = 0x37  // BGSTerminal
};

class BGSSoundDescriptorForm;

class TESForm
{
public:
	char pad00[0x1a];
	unsigned char formType;
};

class TESSound : public TESForm
{
public:
	char pad1b[0x68 - 0x1b];
	BGSSoundDescriptorForm* pDescriptor;
	float fRepeatMin;
	float fRepeatMax;
};

class TESObjectACTI : public TESForm
{
public:
	char pad1b[0x128 - 0x1b];
	BGSSoundDescriptorForm* pSoundLoop;
};

class TESObjectLIGH : public TESForm
{
public:
	char pad1b[0x188 - 0x1b];
	BGSSoundDescriptorForm* pSound;
};

class BGSMovableStatic : public TESForm
{
public:
	char pad1b[0x118 - 0x1b];
	BGSSoundDescriptorForm* pSoundLoop;
};

struct OBJ_REFR
{
	char pad00[0x20];
	TESForm* pObjectReference;
};

class TESObjectREFR
{
public:
	char pad00[0xc0];
	OBJ_REFR data;
};

const BGSSoundDescriptorForm* FUN_14082fb10(); // the default terminal sound

namespace
{
	// src: PC_PDB_2019 0x140416a70 (Shared/TESForms/World/TESObjectREFR.cpp)
	const BGSSoundDescriptorForm* GetSoundForBaseObj(const TESObjectREFR& arRef)
	{
		const BGSSoundDescriptorForm* pSound = 0;
		TESForm* pBase = arRef.data.pObjectReference;
		switch (pBase->formType)
		{
		case FORM_TERM:
			pSound = static_cast<TESObjectACTI*>(pBase)->pSoundLoop;
			if (!pSound)
				pSound = FUN_14082fb10();
			break;
		case FORM_MSTT:
			pSound = static_cast<BGSMovableStatic*>(pBase)->pSoundLoop;
			break;
		case FORM_ACTI:
		case FORM_DOOR:
			pSound = static_cast<TESObjectACTI*>(pBase)->pSoundLoop;
			break;
		case FORM_LIGH:
			pSound = static_cast<TESObjectLIGH*>(pBase)->pSound;
			break;
		case FORM_SOUN:
		{
			TESSound* pSoundForm = static_cast<TESSound*>(pBase);
			if (pSoundForm->fRepeatMin == 0.0f && pSoundForm->fRepeatMax == 0.0f)
				pSound = pSoundForm->pDescriptor;
			break;
		}
		}
		return pSound;
	}
}

const BGSSoundDescriptorForm* (*const keep_GetSoundForBaseObj)(const TESObjectREFR&) = &GetSoundForBaseObj;
}   // namespace f4m_140416a70
