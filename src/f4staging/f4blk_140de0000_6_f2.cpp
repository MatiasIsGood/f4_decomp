// src/f4staging/f4blk_140de0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x140de60a0
namespace f4m_140de60a0 {
struct Actor;
struct BGSKeyword;

// A reference-counted handle object; the virtual slot after the destructor frees the owner.
class BSHandleRefObject
{
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	volatile long	m_uiRefCount;	// 0x08
	long			unk0C;
};

// The keyword interface a form exposes; HasKeyword is its second virtual slot.
struct IKeywordFormBase
{
	virtual ~IKeywordFormBase();
	virtual bool HasKeyword(const BGSKeyword *keyword, void *unk);
};

struct Actor
{
	char				unk00[0x20];		// 0x000
	BSHandleRefObject	handleRefObject;	// 0x020
	char				unk30[0x20];		// 0x030
	IKeywordFormBase	keywordForm;		// 0x050
	char				unk58[0x3E4];		// 0x058
	uint32_t			uiFlags;			// 0x43C
};

// The collection of default objects (keyword 200 is the horse keyword).
struct BGSDefaultObjectManager
{
	char			unk00[0x20];		// 0x000
	BGSKeyword *	pObjectArray[256];	// 0x020
};

struct BSUntypedPointerHandle_21_5
{
	uint32_t	value;
};

struct BSPointerHandle
{
	BSUntypedPointerHandle_21_5	handle;
};

struct ActorSmartPointer
{
	Actor *	m_pObject;
};

struct FindHorsetoRideFunctor
{
	Actor *	pActor;		// 0x00
	Actor *	pHorse;		// 0x08
	bool	bSteal;		// 0x10

	// src: PC_PDB_2019 0x140de60a0
	bool operator()(BSPointerHandle *ahActor);
};

extern float DAT_14371c488;

void FUN_140023740(BSPointerHandle *ahActor, ActorSmartPointer *out);
BGSDefaultObjectManager *FUN_14006b2a0(void);
float FUN_14040f6f0(Actor *reference, Actor *other, bool arg2, bool arg3, bool arg4);
bool FUN_14047f770(Actor *reference, Actor *other, bool arg2, bool arg3);
bool FUN_1404de3d0(Actor *actor);

bool FindHorsetoRideFunctor::operator()(BSPointerHandle *ahActor)
{
	bool	result = true;
	ActorSmartPointer spactor;

	spactor.m_pObject = nullptr;
	FUN_140023740(ahActor, &spactor);

	Actor *m_pObject = spactor.m_pObject;
	if (m_pObject != nullptr)
	{
		BGSDefaultObjectManager *v5 = FUN_14006b2a0();
		if (m_pObject->keywordForm.HasKeyword(v5->pObjectArray[200], nullptr)
			&& !FUN_1404de3d0(m_pObject))
		{
			float f = DAT_14371c488;
			if (FUN_14040f6f0(m_pObject, this->pActor, false, false, true) <= (float)(f * f)
				&& (((unsigned char)(m_pObject->uiFlags >> 3)) & 1) == 0
				&& (this->bSteal || FUN_14047f770(m_pObject, this->pActor, true, true)))
			{
				this->pHorse = m_pObject;
				result = false;
			}
		}

		BSHandleRefObject *pHandleRef = &m_pObject->handleRefObject;
		if ((_InterlockedDecrement(&pHandleRef->m_uiRefCount) & 0x3FF) == 0)
			pHandleRef->DeleteThis();
	}

	return result;
}
}   // namespace f4m_140de60a0

// @f4 0x140de6400
namespace f4m_140de6400 {
struct ExtraDataList;

struct BGSInventoryItem
{
    TESForm* pObject;
    void* pInstanceData;
};

struct GetClothingValueVisitor
{
    float fBaseValue;
    float fScale;
    float fAddition;
};

extern float DAT_142c48d60;
float FUN_14008b320(ExtraDataList*);
void* FUN_1401a61f0(void*, int);
int32_t FUN_140169b10(void*, const void*);
float FUN_1406649f0(float, float);

int FUN_140de6400(GetClothingValueVisitor* self, const BGSInventoryItem* arItem)
{
    if (arItem->pObject && arItem->pObject->cFormType == 0x1d)
    {
        void* pInstanceData = arItem->pInstanceData;
        ExtraDataList* pExtraData = *(ExtraDataList**)((uint8_t*)pInstanceData + 0x18);
        float healthPerc = FUN_14008b320(pExtraData);
        float maxHealthPerc = DAT_142c48d60;
        if (healthPerc <= maxHealthPerc)
            healthPerc = maxHealthPerc;

        TESForm* form = arItem->pObject;
        void* instanceData = FUN_1401a61f0((void*)arItem, 0);
        int32_t formValue = FUN_140169b10(form, instanceData);
        float itemValue = FUN_1406649f0((float)formValue, healthPerc);

        float scaledValue = itemValue * 10.0f;
        int32_t value = (int32_t)scaledValue;
        float fraction = scaledValue - (float)value;
        value += fraction >= 0.5f ? 1 : 0;

        self->fBaseValue = (float)value * 0.1f * self->fScale + self->fAddition + self->fBaseValue;
    }
    return 1;
}
}   // namespace f4m_140de6400
