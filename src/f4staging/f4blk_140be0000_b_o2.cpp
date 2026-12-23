// src/f4staging/f4blk_140be0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140beb060
namespace f4m_140beb060 {
struct FUN_140beb060_Owner {
    uint8_t unk0[0x310];
    BSTArrayHeapAllocator allocator; // 0x310
    BSTArrayBase base;               // 0x320
};

void FUN_140beb060(FUN_140beb060_Owner* owner, void* value) {
    BSTArrayHeapAllocator* allocator = &owner->allocator;
    BSTArrayBase* base = (BSTArrayBase*)(allocator + 1);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    uint32_t index = base->AddUninitialized(functor, allocator->capacity, 8);
    if (index != (uint32_t)-1) {
        void** data = (void**)allocator->data;
        void** slot = data + index;
        if (slot) {
            *slot = value;
        }
    }
}
}   // namespace f4m_140beb060

// @f4 0x140beb0d0
namespace f4m_140beb0d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x320];
    int m320; // +0x320
    uint8_t pad324[0x4];
    void* m328; // +0x328
    uint8_t pad330[0x6];
    unsigned char m336; // +0x336
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

extern unsigned char DAT_143783460[];
extern void* DAT_145b5b6d8;
void* FUN_141ac8040(void*);
void* FUN_141ac8110(void*);
unsigned char FUN_141ac81f0(void*, void*);
void* FUN_141ac9a70();
void* FUN_141aca5d0(void*, void*, void*, float, int, __int64);

void FUN_140beb0d0(Object* apArg1, Object2* apArg2)
{
    unsigned char result = FUN_141ac81f0(DAT_143783460, apArg2);
    if (result != 0)
    {
        FUN_141ac8110(DAT_143783460);
    }
    if (apArg1->m320 != 0)
    {
        apArg1->m336 = 1;
        apArg1->m328 = DAT_145b5b6d8;
        if (0 != apArg2)
        {
            FUN_141aca5d0((FUN_141ac9a70()), DAT_143783460, &apArg2->m20, 0.0f, 0x10, 0);
            FUN_141ac8040(DAT_143783460);
        }
    }
}
}   // namespace f4m_140beb0d0

// @f4 0x140beba10
namespace f4m_140beba10 {
class TESBoundObject;
class TESForm;

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);
void FUN_141b10d00(BSTArrayBase* a_base);

struct PerkRankArray
{
	PerkRankArray()
	{
		FUN_141b10fd0(&allocator);
		FUN_141b10d00(&base);
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

struct RequiredItemArray;

class BGSConstructibleObject
{
public:
	void FUN_1402e80e0(RequiredItemArray*& a_items, uint32_t a_tier) const;
};

class WorkbenchMenuBase
{
public:
	class ModChoiceData
	{
	public:
		ModChoiceData(BGSConstructibleObject* a_recipe, TESBoundObject* a_object, uint8_t a_tier);
		void FUN_140bebd00();

		TESBoundObject* object;              // 00
		BGSConstructibleObject* recipe;      // 08
		RequiredItemArray* requiredItems;    // 10
		PerkRankArray perkRanks;             // 18
		uint8_t tier;                        // 30
		int8_t perkRank;                     // 31
	};
};

// src: PC_PDB_2019 0x140beba10
WorkbenchMenuBase::ModChoiceData::ModChoiceData(BGSConstructibleObject* a_recipe, TESBoundObject* a_object, uint8_t a_tier) :
	object(a_object),
	recipe(a_recipe),
	requiredItems(0),
	tier(a_tier),
	perkRank(-1)
{
	if (recipe)
		recipe->FUN_1402e80e0(requiredItems, a_tier);
	FUN_140bebd00();
}
}   // namespace f4m_140beba10

// @f4 0x140bebbc0
namespace f4m_140bebbc0 {
// The engine's dynamic array, built on the shared allocator and base types.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator); // constructor
void FUN_141b10d00(BSTArrayBase* base);               // constructor
void FUN_140bed4f0(const ItemArray* source, ItemArray* destination);

struct SharedObject;
void FUN_1401553b0(SharedObject** reference, SharedObject* object); // assigns a counted reference

struct Record
{
    Record* FUN_140bebbc0(const Record& source);

    uint64_t      unk00;
    uint64_t      unk08;
    SharedObject* shared; // 0x10
    ItemArray     items;  // 0x18
    bool          unk30;
    bool          unk31;
};

// Copy constructor, written out by hand.
Record* Record::FUN_140bebbc0(const Record& source)
{
    unk00 = source.unk00;
    unk08 = source.unk08;
    shared = NULL;
    FUN_141b10fd0(&items.allocator);
    FUN_141b10d00(&items.base);
    unk30 = source.unk30;
    unk31 = source.unk31;
    FUN_1401553b0(&shared, source.shared);
    FUN_140bed4f0(&source.items, &items);
    return this;
}
}   // namespace f4m_140bebbc0

// @f4 0x140bebca0
namespace f4m_140bebca0 {
void FUN_1401553b0(char*, char*);
void FUN_140bed4f0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140bebca0(char* arg0, char* arg1)
{
    if (arg0 != arg1) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(((arg0 + 0x10) - 0x10)) = value1;
        char* value2 = *reinterpret_cast<char**>((arg1 + 0x8));
        *reinterpret_cast<char**>(((arg0 + 0x10) - 0x8)) = value2;
        uint8_t value3 = *reinterpret_cast<uint8_t*>((arg1 + 0x30));
        *reinterpret_cast<uint8_t*>(((arg0 + 0x10) + 0x20)) = value3;
        uint8_t value4 = *reinterpret_cast<uint8_t*>((arg1 + 0x31));
        *reinterpret_cast<uint8_t*>(((arg0 + 0x10) + 0x21)) = value4;
        char* value5 = *reinterpret_cast<char**>((arg1 + 0x10));
        FUN_1401553b0((arg0 + 0x10), value5);
        FUN_140bed4f0((arg1 + 0x18), (arg0 + 0x18));
    }
    return arg0;
}
}   // namespace f4m_140bebca0

// @f4 0x140bebe50
namespace f4m_140bebe50 {
// src: reasoned (layout by offset)
struct WorkbenchData {
    uint8_t pad000[0x178];
    int8_t workbenchType;  // src: reasoned
};

// A placed workbench.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct WorkbenchReference {
    uint8_t pad000[0xE0];
    WorkbenchData* baseObject;  // src: reasoned
};

// src: modding community (Buffout 4 PDB)
class WorkbenchMenuBase {
public:
    uint32_t GetInventoryFilterFlag();

    uint8_t pad000[0x2F8];
    WorkbenchReference* workbench;  // src: reasoned
};

// The inventory filter for the workbench type (2: 2, 7: 4, else 0).  src: modding community (Buffout 4 PDB, name);
// body src: reasoned
uint32_t WorkbenchMenuBase::GetInventoryFilterFlag()
{
    if (workbench) {
        int type = workbench->baseObject->workbenchType;
        switch (type) {
        case 2:
            return 2;
        case 7:
            return 4;
        }
    }
    return 0;
}
}   // namespace f4m_140bebe50

// @f4 0x140bebe90
namespace f4m_140bebe90 {
// src: PC_PDB_2019 0x140bebe90
// WorkbenchMenuBase::UpdateMenu

class TESForm;
class TESObjectREFR;
class NiRTTI;
class NiCamera;
class NiAVObject;
class NiNode;

extern const float DAT_142c48d60; // 1.0f
extern const char DAT_142d28830[]; // "RegisterComponents"
extern const char DAT_142d289d8[]; // "Interface/GunModMenu/ModMenuRenderMesh.nif"
extern const char DAT_142d28a08[]; // "ModMenuRenderMesh:0"
extern float DAT_1437833f0;        // fExamine3DScreenPositionX.uValue.i
extern float DAT_143783408;        // fExamine3DScreenPositionY.uValue.i
extern float DAT_143783438;        // fWorkbenchItemScreenScale.uValue.f
extern unsigned DAT_143783450;     // uModConsumptionSoundTime.uValue.u
extern BSFixedString DAT_145a690f8; // strWorkbenchItem3D
extern unsigned __int64 DAT_145b5b6d8; // appTimer.uiLastTime

void FUN_141b41ed0(BSFixedString* dst, const BSFixedString* src); // BSFixedString::operator=

class NiObject : public NiRefObject
{
public:
	virtual const NiRTTI* GetRTTI() const; // slot 2
	virtual NiNode* IsNode();              // slot 3
	virtual NiNode* IsFadeNode();          // slot 4
};

NiObject* FUN_141b94b00(NiObject* obj); // NiObject::Clone
void FUN_141ba3be0(NiAVObject* obj, void* updateData); // NiAVObject::Update

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

struct NiUpdateData
{
	float time;                   // 0x00
	NiCamera* camera;             // 0x08
	unsigned __int64 updateFlags; // 0x10
	unsigned int updatePass;      // 0x18
};

class NiAVObject : public NiObject
{
public:
	unsigned char pad010[0x50]; // 0x10..0x60
	NiPoint3 m_kLocalTranslate; // 0x60
};

class NiNode : public NiAVObject
{
};

namespace BSModelDB
{
struct DBTraits
{
	struct ArgsType
	{
		void* textureSubstitutions; // 0x00
		unsigned char flags;        // 0x08
		unsigned char pad09[7];     // 0x09
	};
};
}

void* FUN_141c8e0c0(const char* path, NiPointer<NiNode>* result, BSModelDB::DBTraits::ArgsType* args); // BSModelDB::Demand

namespace Interface3D
{
class Renderer
{
public:
	unsigned char pad00[0x54];
	bool bUseFullPremultAlpha; // 0x54
};
}

Interface3D::Renderer* FUN_140ae59b0(BSFixedString* name, unsigned int id, float f, bool b); // Interface3D::Renderer::Create
void FUN_140ae5bc0(Interface3D::Renderer* renderer, bool b); // Interface3D::Renderer::Enable
void FUN_140ae5eb0(Interface3D::Renderer* renderer, unsigned int mode); // Interface3D::Renderer::MainScreen_SetBackgroundMode
void FUN_140ae5ec0(Interface3D::Renderer* renderer, NiNode* node); // Interface3D::Renderer::MainScreen_SetScreenAttached3D
void FUN_140ae5f70(Interface3D::Renderer* renderer, NiNode* node); // Interface3D::Renderer::MainScreen_RegisterGeometryRequiringFullViewport
void FUN_140ae63d0(Interface3D::Renderer* renderer, unsigned int size); // Interface3D::Renderer::Offscreen_SetRenderTargetSize
void FUN_140ae6420(Interface3D::Renderer* renderer, unsigned int mode, const char* name, void* p); // Interface3D::Renderer::Offscreen_SetDisplayMode
void FUN_140ae6470(Interface3D::Renderer* renderer, unsigned int effect); // Interface3D::Renderer::Offscreen_SetPostEffect

class Inventory3DManager
{
public:
	unsigned char pad000[0xC0];      // 0x000
	BSFixedString str3DRendererName; // 0x0C0
	unsigned char pad0C8[0x140 - 0xC8];
};

void FUN_14128a440(Inventory3DManager* mgr); // Inventory3DManager::Begin3D
void FUN_14128b630(Inventory3DManager* mgr, NiPoint3* pos, bool b); // Inventory3DManager::SetModelScreenPosition

class BGSInventoryList
{
public:
	unsigned char pad[0x80];
};

class ExtraDataList;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
	T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount
{
};

namespace Rumble
{
struct AutoRumblePause
{
	bool bPaused;
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
	Allocator _allocator; // 0x00: data, capacity
	BSTArrayBase _base;   // 0x10: size
};

class GameMenuBase
{
public:
	virtual ~GameMenuBase();
	void* unk08;                  // 0x08
	void* unk10;                  // 0x10
	void* unk18;                  // 0x18
	void* pObjectInterface;       // 0x20
	unsigned int Type;            // 0x28
	unsigned int pad2C;           // 0x2C
	void* pStringManaged;         // 0x30
	unsigned char pad38[0xE0 - 0x38];
};

class WorkbenchMenuBase : public GameMenuBase
{
public:
	NiPointer<TESObjectREFR> spSharedContainerRef;                                // 0x0E0
	NiPointer<TESObjectREFR> spWorkbenchContainerRef;                              // 0x0E8
	BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> SharedContainersA;  // 0x0F0
	unsigned char pad108[8];                                                       // 0x108
	Inventory3DManager _3DModelManager;                                            // 0x110
	BGSInventoryList OptimizedAutoBuildInv;                                        // 0x250
	BSTArray<void*, BSTArrayHeapAllocator> ModChoiceArray;                         // 0x2D0
	unsigned int uiModChoiceIndex;                                                 // 0x2E8
	unsigned int uiLastModChoiceIndex;                                             // 0x2EC
	bool bRepairing;                                                               // 0x2F0
	bool bQueueHide;                                                               // 0x2F1
	bool bHiding;                                                                  // 0x2F2
	bool VATSWasEnabled;                                                           // 0x2F3
	unsigned int pad2F4;                                                           // 0x2F4
	NiPointer<TESObjectREFR> spWorkbenchRef;                                       // 0x2F8
	BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spRecipeExtraDataList; // 0x300
	NiPointer<NiNode> spdbItem3DGeometry;                                          // 0x308
	BSTArray<TESForm*, BSTArrayHeapAllocator> QueuedCraftingComponentsA;           // 0x310
	unsigned __int64 uiSoundTimer;                                                 // 0x328
	unsigned int eHighlightMode;                                                   // 0x330
	Rumble::AutoRumblePause AutoRumblePause;                                      // 0x334
	bool bInitialized;                                                             // 0x335
	bool bSoundsQueued;                                                            // 0x336

	// src: PC_PDB_2019 0x140bebe90
	virtual void UpdateMenu();
};

void FUN_140beafb0(WorkbenchMenuBase* menu, TESForm* form, bool last); // WorkbenchMenuBase::PlayCraftingUseSound
bool FUN_14210f680(WorkbenchMenuBase* menu); // IMenu::IsMenuDisplayEnabled
void FUN_14210f6c0(WorkbenchMenuBase* menu, bool canBeVisible); // IMenu::SetMenuCanBeVisible
void FUN_1420b1d20(void* objectInterface, void* stringManaged, void* a3, const char* method, void* a5, unsigned __int64 a6, bool a7); // Scaleform::GFx::Value::ObjectInterface::Invoke

// src: PC_PDB_2019 0x140bebe90
void WorkbenchMenuBase::UpdateMenu()
{
	if (!this->bInitialized)
	{
		struct InitLocals
		{
			BSModelDB::DBTraits::ArgsType dbArgs;
			NiPoint3 itemLoc;
		};
		InitLocals initLocals;
		NiUpdateData updateData;
		NiPointer<NiNode> spgeom;

		this->bInitialized = true;
		FUN_14128a440(&this->_3DModelManager);

		*(unsigned __int64*)&initLocals.dbArgs.textureSubstitutions = 0;
		initLocals.dbArgs.flags = (initLocals.dbArgs.flags & 0xC0) | 0x3D;

		spgeom.m_pObject = 0;
		FUN_141c8e0c0(DAT_142d289d8, &spgeom, &initLocals.dbArgs);

		NiNode* clonedNode;
		if (spgeom.m_pObject != 0)
		{
			NiObject* clonedObject = FUN_141b94b00(spgeom.m_pObject);
			clonedNode = clonedObject->IsFadeNode();
		}
		else
		{
			clonedNode = 0;
		}

		NiNode* oldNode = this->spdbItem3DGeometry.m_pObject;
		if (oldNode != clonedNode)
		{
			if (clonedNode != 0)
			{
				clonedNode->IncRefCount();
			}
			this->spdbItem3DGeometry.m_pObject = clonedNode;
			if (oldNode != 0)
			{
				oldNode->DecRefCount();
			}
		}

		Interface3D::Renderer* renderer = FUN_140ae59b0(&DAT_145a690f8, 7, 0.0f, false);
		FUN_140ae5eb0(renderer, 0);
		FUN_140ae5ec0(renderer, this->spdbItem3DGeometry.m_pObject);
		FUN_140ae5f70(renderer, this->spdbItem3DGeometry.m_pObject);
		FUN_140ae63d0(renderer, 1);
		FUN_140ae6420(renderer, 2, DAT_142d28a08, 0);

		unsigned int postEffect = 0;
		renderer->bUseFullPremultAlpha = true;
		if (this->spWorkbenchRef.m_pObject != 0)
		{
			unsigned int highlightMode = this->eHighlightMode;
			if (highlightMode == 0)
			{
				postEffect = 4;
			}
			else if (highlightMode == 1)
			{
				postEffect = 5;
			}
		}
		FUN_140ae6470(renderer, postEffect);

		NiNode* geometry = this->spdbItem3DGeometry.m_pObject;
		geometry->m_kLocalTranslate.x = 0.0f;
		*(unsigned __int64*)&geometry->m_kLocalTranslate.y = 0x0000000043BB8000ull;

		updateData.time = 0.0f;
		updateData.camera = 0;
		updateData.updateFlags = 0;
		updateData.updatePass = 0;
		FUN_141ba3be0(this->spdbItem3DGeometry.m_pObject, &updateData);

		FUN_141b41ed0(&this->_3DModelManager.str3DRendererName, &DAT_145a690f8);

		initLocals.itemLoc.x = DAT_1437833f0;
		initLocals.itemLoc.y = DAT_143783408;
		initLocals.itemLoc.z = DAT_142c48d60 / DAT_143783438;
		FUN_14128b630(&this->_3DModelManager, &initLocals.itemLoc, true);

		FUN_1420b1d20(this->pObjectInterface, this->pStringManaged, 0, DAT_142d28830, 0, 0i64, (this->Type & 0x8Fu) == 10);

		FUN_14210f6c0(this, true);
		if (FUN_14210f680(this))
		{
			FUN_140ae5bc0(renderer, false);
		}

		NiNode* spgeomNode = spgeom.m_pObject;
		if (spgeomNode != 0)
		{
			spgeomNode->DecRefCount();
		}
	}

	if (this->bSoundsQueued)
	{
		unsigned __int64 lastTime = DAT_145b5b6d8;
		if (lastTime - this->uiSoundTimer > DAT_143783450)
		{
			unsigned int size = this->QueuedCraftingComponentsA._base.size;
			if (size != 0)
			{
				TESForm** buffer = (TESForm**)this->QueuedCraftingComponentsA._allocator.data;
				FUN_140beafb0(this, buffer[size - 1], size == 1);
				--this->QueuedCraftingComponentsA._base.size;
				lastTime = DAT_145b5b6d8;
			}
			this->uiSoundTimer = lastTime;
		}
	}
}
}   // namespace f4m_140bebe90
