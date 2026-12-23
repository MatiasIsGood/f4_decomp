// src/f4staging/f4blk_140c10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140c13880
namespace f4m_140c13880 {
// The object whose localized text is used.
struct Object
{
    unsigned char pad1a[0x1a];
    uint8_t type;             // 0x1a
};

// The owner of the destination pair.
struct Owner
{
    void* field0;             // 0x00
    void* field8;             // 0x08
};

extern "C" const char* FUN_14069f7f0(Object* object);
extern "C" BSFixedString* FUN_141b42740(BSFixedString* string, const char* text);
extern "C" void FUN_141b427e0(BSFixedString* string);
extern "C" void FUN_140c0f690(void* field0, BSFixedString* string, uint32_t flags, void* field8);

// Sends the object's localized text when it is the expected type.
extern "C" int32_t FUN_140c13880(Owner* owner, Object* object, uint32_t flags)
{
    if (object != 0 && object->type == 0x62)
    {
        const char* text = FUN_14069f7f0(object);
        if (text != 0 && text[0] != 0)
        {
            const char* message = FUN_14069f7f0(object);
            BSFixedString string;
            BSFixedString* built = FUN_141b42740(&string, message);
            FUN_140c0f690(owner->field0, built, flags, owner->field8);
            FUN_141b427e0(&string);
        }
    }
    return 1;
}
}   // namespace f4m_140c13880

// @f4 0x140c139d0
namespace f4m_140c139d0 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142d2a618;
extern uint8_t DAT_142d2a688;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_145a5fc90;
extern uint8_t DAT_145a69338;
extern uint8_t DAT_145a69348;
extern uint8_t DAT_145a69360;
uint8_t * FUN_140c152f0(uint8_t *);
uint8_t * FUN_140c156a0(uint8_t *, uint8_t *, uint8_t *);
void FUN_140c31a60(uint8_t *, uint8_t *, uint8_t *);
uint8_t FUN_140c47ac0(uint8_t *, uint64_t);
bool FUN_141270710(uint8_t *, uint8_t *);
uint8_t * FUN_141b0efd0(uint8_t *, uint64_t, uint32_t, bool);
void FUN_141b0f450(char *, uint32_t *);
uint64_t FUN_141b42740(uint8_t *, char *);
void FUN_141b427e0(uint8_t *);

struct Context_140c139d0 {
    uint8_t *owner;
    uint64_t FUN_140c139d0(uint8_t *a2,uint32_t a3);
};

uint64_t Context_140c139d0::FUN_140c139d0(uint8_t *a2,uint32_t a3)
{
    uint8_t PVar1;
    uint8_t *self;
    char *v2;
    uint8_t *v3;
    uint8_t *v4;
    uint64_t home_8;

    if ((a2 == (uint8_t *)0x0) || (a2[0x1a] != (uint8_t)0x8)) {
        a2 = (uint8_t *)0x0;
    }
    self = FUN_140c152f0(owner);
    v2 = (char *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(a2 + 0x68) + 0x40)))(a2 + 0x68);
    v3 = (uint8_t *)FUN_141b42740((uint8_t *)&home_8,v2);
    FUN_140c156a0(self,(uint8_t *)&DAT_145a69338,v3);
    FUN_141b427e0((uint8_t *)&home_8);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450((char *)(&DAT_1438cc980),(uint32_t *)&DAT_1438cce00);
    }
    v4 = FUN_141b0efd0((uint8_t *)&DAT_1438cc980,0x20,0,false);
    if (v4 != (uint8_t *)0x0) {
        FUN_140c47ac0(v4,(uint64_t)self);
        *(uint32_t *)(v4 + 0x18) = a3;
        *(uint8_t ***)v4 = (uint8_t **)(&DAT_142d2a688);
    }
    else {
        v4 = (uint8_t *)0x0;
    }
    FUN_140c31a60(self,(uint8_t *)&DAT_145a69348,v4);
    PVar1 = (uint8_t)FUN_141270710(DAT_145a5fc90,a2);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450((char *)(&DAT_1438cc980),(uint32_t *)&DAT_1438cce00);
    }
    v4 = FUN_141b0efd0((uint8_t *)&DAT_1438cc980,0x20,0,false);
    if (v4 != (uint8_t *)0x0) {
        FUN_140c47ac0(v4,(uint64_t)self);
        v4[0x18] = PVar1;
        *(uint8_t ***)v4 = (uint8_t **)(&DAT_142d2a618);
    }
    else {
        v4 = (uint8_t *)0x0;
    }
    FUN_140c31a60(self,(uint8_t *)&DAT_145a69360,v4);
    return 1;
}
}   // namespace f4m_140c139d0

// @f4 0x140c13b70
namespace f4m_140c13b70 {
// ---------------------------------------------------------------------------
// Types (PDB 1.10.155)
// ---------------------------------------------------------------------------
struct DynamicMemoryManagementPol
{
};

struct __declspec(align(8)) BSFixedStringCS  // src: PDB 1.10.155
{
	void* pData;
};

struct __declspec(align(8)) BSStringT : DynamicMemoryManagementPol  // src: PDB 1.10.155
{
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	unsigned int GetLength() const
	{
		if (sLen == 0xFFFF)
		{
			return (unsigned int)strlen(pString);
		}
		return sLen;
	}
};

struct TESConditionItem;  // src: PDB 1.10.155

struct TESCondition  // src: PDB 1.10.155
{
	TESConditionItem* pHead;
};

struct EffectItemData  // src: PDB 1.10.155
{
	float fMagnitude;
	int iArea;
	int iDuration;
};

struct ActorValueInfo;       // src: PDB 1.10.155
struct MagicItem;            // src: PDB 1.10.155
struct PipboyValue;          // src: PDB 1.10.155
struct PipboyObject;         // src: PDB 1.10.155
struct PipboyArray;          // src: PDB 1.10.155
struct PipboyInventoryData;  // src: PDB 1.10.155
struct TESObjectREFR;        // src: PDB 1.10.155

struct EffectSettingData  // src: PDB 1.10.155
{
	unsigned int iFlags;         // 0x00
	char pad0[0x5C];             // 0x04
	int eArchetype;              // 0x60
	ActorValueInfo* pPrimaryAV;  // 0x68
};

struct EffectSetting  // src: PDB 1.10.155
{
	char pad0[0x70];
	EffectSettingData data;  // 0x70
};

struct EffectItem  // src: PDB 1.10.155
{
	EffectItemData data;            // 0x00
	EffectSetting* pEffectSetting;  // 0x10
	float fRawCost;                 // 0x18
	TESCondition Conditions;        // 0x20
};

struct ActorValue  // src: PDB 1.10.155
{
	char pad0[0xD0];
	ActorValueInfo* pEXPERIENCE;  // 0xD0
};

// The outer locals the item-card callback captures by reference, in order.
struct ItemCardContext  // src: reasoned
{
	bool* pbIgnoreConditions;     // 0x00
	MagicItem** ppItem;           // 0x08
	float* pfHealthGain;          // 0x10
	PipboyInventoryData* pOwner;  // 0x18
	PipboyArray* pArray;          // 0x20
};

// A pipboy value that holds a bool.
struct PipboyPrimitiveValueBool  // src: reasoned
{
	void* __vftable;  // 0x00
	char pad0[0x10];  // 0x08
	bool value;       // 0x18
};

// Once the abbreviation text has been copied into the card entry its buffer is
// free, and the same storage holds the fixed string built from it.
union AbbrevStorage  // src: reasoned
{
	BSStringT text;        // 16 bytes of text
	BSFixedStringCS fixed;  // the first 8 bytes as a fixed string
};

// The array walk continues while the callback returns 1.
enum class ForEachResult : unsigned int
{
	kContinue = 1,
	kStop = 0
};

// ---------------------------------------------------------------------------
// Callees, by their real names
// ---------------------------------------------------------------------------
extern bool FUN_14072af80(TESCondition* apCondition, TESObjectREFR* apTarget, TESObjectREFR* apTarget2);  // TESCondition::IsTrue
extern bool FUN_140070090(EffectSetting* apEffectSetting, TESObjectREFR* apTarget, TESObjectREFR* apTarget2);  // EffectSetting::CheckConditions
extern void FUN_140bc4c60(MagicItem* apItem, EffectItem* apEffect, float* apfMagnitude, float* apfDuration);  // nsStatsMenuUtils::GetEffectDisplayInfo
extern void* FUN_14006b1f0();  // BSTSingletonImplicit<ActorValue>::QInstance
extern void FUN_140c0ce10(EffectItem* apEffect, BSStringT* apAbbrev);  // PipboyInventoryData::GetAbbrev
extern void FUN_14006d480(EffectItem* apEffect, BSStringT* apDescription, const char* apPrefix, const char* apSuffix, float afMagnitude, float afDuration);  // EffectItem::GetDescription
extern float FUN_1412c1530(MagicItem* apItem, EffectItem* apEffect, float afTime);  // UIUtils::GetEffectHPGain
extern PipboyObject* FUN_140c0f460(PipboyInventoryData* apThis, const BSFixedStringCS& arName, float afMagnitude, PipboyArray* apArray);  // PipboyInventoryData::AddItemCardInfoEntry
extern PipboyObject* FUN_140c0f690(PipboyInventoryData* apThis, const BSFixedStringCS* apName, int aValue, PipboyArray* apArray);  // PipboyInventoryData::AddItemCardInfoEntry
extern void FUN_140c155f0(PipboyObject* apThis, const BSFixedStringCS& arName, const float& arValue);  // PipboyObject::CreateMember<float>
extern void FUN_140c15760(PipboyObject* apThis, const BSFixedStringCS& arName, const bool& arValue);  // PipboyObject::CreateMember<bool>
extern void FUN_140c31a60(PipboyObject* apThis, const BSFixedStringCS& arName, PipboyValue* apValue);  // PipboyObject::AddMember
extern void FUN_140c47ac0(PipboyValue* apThis, PipboyObject* apParent);  // PipboyValue::PipboyValue
extern BSFixedStringCS* FUN_1400b3a20();  // BSFixedStringCS::QEmptyString
extern void* FUN_141b0efd0(char* apBuffer, unsigned int aSize, unsigned int aFlags, bool abFlag);  // MemoryManager::Allocate
extern void FUN_141b0f2e0(char* apBuffer, void* apBlock, unsigned int aFlags);  // MemoryManager::Deallocate
extern void FUN_141b0f450(char* apBuffer, unsigned int* apInitFence);  // MemoryManager::UpdateInitState
extern int FUN_142936bcc(void (*pFunc)(void));  // atexit
extern void FUN_142b543f0();  // atexit destructor of the shared empty string
extern void FUN_141b426a0(BSFixedStringCS* apString);  // BSFixedStringCS::BSFixedStringCS
extern BSFixedStringCS* FUN_141b42740(BSFixedStringCS* apDest, const char* apText);  // BSFixedStringCS::BSFixedStringCS
extern void FUN_141b427e0(BSFixedStringCS* apString);  // BSFixedStringCS::~BSFixedStringCS
extern void FUN_141b428c0(BSFixedStringCS* apDest, const BSFixedStringCS* apSource);  // BSFixedStringCS::operator=

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
extern const char DAT_142c4bb83[];            // the empty string literal
extern const unsigned char DAT_142d2a618[];   // vtable of the bool pipboy value
extern char DAT_1438cc980[];                  // the memory manager's buffer
extern unsigned int DAT_1438cce00;            // its one-time init state
extern BSFixedStringCS DAT_1458d0680;         // the shared empty fixed string
extern unsigned int DAT_1458d0688;            // its one-time init guard
extern unsigned __int64 DAT_145aa4388;        // the player reference
extern BSFixedStringCS DAT_145a693a0;         // the duration key
extern BSFixedStringCS DAT_145a69470;         // the show-as-percent key
extern BSFixedStringCS DAT_145a69478;         // the show-as-duration key
extern BSFixedStringCS DAT_145a69498;         // the show-as-description key

// <lambda_5333a19a0ad5104d4ceb386ef1b49ad0>::operator()
// src: PC_PDB_2019 0x140c13b70
// Adds the item-card line of one magic effect and adds the effect's health gain
// to the running total.
ForEachResult FUN_140c13b70(ItemCardContext* pContext, EffectItem* apItem)
{
	if (((unsigned char)(apItem->pEffectSetting->data.iFlags >> 15) & 1) != 0
		|| (!*pContext->pbIgnoreConditions
			&& (!FUN_14072af80(&apItem->Conditions, (TESObjectREFR*)DAT_145aa4388, (TESObjectREFR*)DAT_145aa4388)
				|| !FUN_140070090(apItem->pEffectSetting, (TESObjectREFR*)DAT_145aa4388, (TESObjectREFR*)DAT_145aa4388))))
	{
		return ForEachResult::kContinue;
	}

	float magnitude = 0.0f;
	float duration = 0.0f;
	FUN_140bc4c60(*pContext->ppItem, apItem, &magnitude, &duration);

	BSFixedStringCS entryText;
	FUN_141b426a0(&entryText);
	bool bShowAsPercent = false;
	AbbrevStorage abbrevStorage;
	BSStringT& abbrev = abbrevStorage.text;
	BSFixedStringCS& builtText = abbrevStorage.fixed;
	BSStringT effectDescription;
	effectDescription.pString = nullptr;
	effectDescription.sLen = 0;
	effectDescription.sMaxLen = 0;
	abbrev.pString = nullptr;
	abbrev.sLen = 0;
	abbrev.sMaxLen = 0;

	bool bShowAsDescription = true;
	bool bShowAsDuration = apItem->pEffectSetting->data.eArchetype == 0
		&& duration > 0.0f
		&& ((unsigned char)(apItem->pEffectSetting->data.iFlags >> 1) & 1) == 0;

	FUN_140c0ce10(apItem, &abbrev);

	char* pAbbrevText = abbrev.pString;
	if (abbrev.sLen != 0)
	{
		FUN_141b428c0(&entryText, FUN_141b42740(&builtText, pAbbrevText != nullptr ? pAbbrevText : ""));
		FUN_141b427e0(&builtText);
	}

	if (apItem->pEffectSetting->data.eArchetype == 0x1F)
	{
		bShowAsDescription = false;
		bShowAsPercent = true;
		bShowAsDuration = false;
	}
	else
	{
		ActorValueInfo* pPrimaryAV = apItem->pEffectSetting->data.pPrimaryAV;
		if (((ActorValue*)FUN_14006b1f0())->pEXPERIENCE == pPrimaryAV)
		{
			bShowAsPercent = true;
		}
		else if (entryText.pData == FUN_1400b3a20()->pData)
		{
			FUN_14006d480(apItem, &effectDescription, "", "", magnitude, duration);
			if (effectDescription.pString != nullptr)
			{
			char cFirst = effectDescription.pString != nullptr ? effectDescription.pString[0] : 0;
			if (cFirst == '$' || effectDescription.pString[0] == '%')
			{
				bShowAsPercent = effectDescription.pString[0] == '%';
				FUN_141b428c0(&entryText, FUN_141b42740(&builtText, effectDescription.pString + 1));
				FUN_141b427e0(&builtText);
			}
			}
		}
	}

	*pContext->pfHealthGain = FUN_1412c1530(*pContext->ppItem, apItem, 0.0f) + *pContext->pfHealthGain;

	if ((DAT_1458d0688 & 1) == 0)
	{
		DAT_1458d0688 |= 1;
		FUN_141b42740(&DAT_1458d0680, "");
		FUN_142936bcc(FUN_142b543f0);
	}

	if (entryText.pData != DAT_1458d0680.pData)
	{
		PipboyObject* pEntry = FUN_140c0f460(pContext->pOwner, entryText, magnitude, pContext->pArray);
		if (bShowAsDescription)
		{
			FUN_140c155f0(pEntry, DAT_145a693a0, duration);
		}

		if (DAT_1438cce00 != 2)
		{
			FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
		}
		PipboyPrimitiveValueBool* pPercentValue = (PipboyPrimitiveValueBool*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
		if (pPercentValue != nullptr)
		{
			FUN_140c47ac0((PipboyValue*)pPercentValue, pEntry);
			pPercentValue->__vftable = (void*)DAT_142d2a618;
			pPercentValue->value = bShowAsPercent;
		}
		else
		{
			pPercentValue = nullptr;
		}
		FUN_140c31a60(pEntry, DAT_145a69470, (PipboyValue*)pPercentValue);

		if (DAT_1438cce00 != 2)
		{
			FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
		}
		PipboyPrimitiveValueBool* pDurationValue = (PipboyPrimitiveValueBool*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
		if (pDurationValue != nullptr)
		{
			FUN_140c47ac0((PipboyValue*)pDurationValue, pEntry);
			pDurationValue->__vftable = (void*)DAT_142d2a618;
			pDurationValue->value = bShowAsDuration;
		}
		else
		{
			pDurationValue = nullptr;
		}
		FUN_140c31a60(pEntry, DAT_145a69478, (PipboyValue*)pDurationValue);
	}
	else if (effectDescription.GetLength() != 0)
	{
		PipboyObject* pEntry = FUN_140c0f690(pContext->pOwner,
			FUN_141b42740(&builtText, effectDescription.pString != nullptr ? effectDescription.pString : ""),
			0, pContext->pArray);
		FUN_141b427e0(&builtText);
		bShowAsDescription = true;
		FUN_140c15760(pEntry, DAT_145a69498, bShowAsDescription);
	}

	char* pDescriptionText = effectDescription.pString;
	if (pDescriptionText != nullptr)
	{
		if (DAT_1438cce00 != 2)
		{
			FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
		}
		FUN_141b0f2e0(DAT_1438cc980, pDescriptionText, 0);
		effectDescription.pString = nullptr;
	}

	if (pAbbrevText != nullptr)
	{
		if (DAT_1438cce00 != 2)
		{
			FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
		}
		FUN_141b0f2e0(DAT_1438cc980, pAbbrevText, 0);
	}

	FUN_141b427e0(&entryText);

	return ForEachResult::kContinue;
}
}   // namespace f4m_140c13b70
