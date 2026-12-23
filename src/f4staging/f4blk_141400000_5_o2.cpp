// src/f4staging/f4blk_141400000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141405240
namespace f4m_141405240 {
struct Form_141405240 {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct Data_141405240 {
    uint8_t unk00[0x20];
    uint32_t count;
};

struct Handle_141405240 {
    Form_141405240* form;
    Data_141405240* data;
};

Handle_141405240* FUN_1403fdf40(void* object, uint32_t flags);
void FUN_141405020(void* self, uint32_t id, void* object, Form_141405240* form, uint32_t count, uint8_t flag);

void FUN_141405240(void* self, uint32_t id, void* object, uint8_t flag)
{
    Handle_141405240* handle = FUN_1403fdf40(object, 0);
    uint32_t count = 1;
    Form_141405240* form;
    if (handle)
    {
        form = handle->form;
        if (form && form->formType == 0x2c)
            count = handle->data->count;
    }
    else
        form = 0;
    FUN_141405020(self, id, object, form, count, flag);
}
}   // namespace f4m_141405240

// @f4 0x1414052d0
namespace f4m_1414052d0 {
void FUN_141405020(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char);

void FUN_1414052d0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	FUN_141405020(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, 0);
}
}   // namespace f4m_1414052d0

// @f4 0x141405500
namespace f4m_141405500 {
// src: reasoned name (queue a scatter job with the default argument slot).

extern "C" void FUN_141405300(void* target, uint8_t kind, uint8_t enabled, void* owner,
                              int32_t value);

void FUN_141405500(void* owner, int32_t value, void* target, uint8_t kind)
{
    FUN_141405300(target, kind, 1, owner, value);
}
}   // namespace f4m_141405500

// @f4 0x141405530
namespace f4m_141405530 {
// src: reasoned (a reference with a change-flag setter in slot 13)
class TESObjectREFR_141405530
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void AddChange(uint32_t flags); // slot 13
};

void* FUN_14047fcc0(TESObjectREFR_141405530* ref);                    // the map marker data, or NULL
void  FUN_1400dea80(void* marker, bool flag);                         // sets the marker's flag
void* FUN_140411410(TESObjectREFR_141405530* ref, uint32_t* buffer);  // the reference's handle
void  FUN_140e96e20(void* handle, void* marker, void* unk1, void* unk2);
void  FUN_141359110(TESObjectREFR_141405530* ref, const char* error, void* vm, uint32_t stackId, uint32_t severity);

// Papyrus native: sets the map marker flag of the reference, or reports that it is not a map marker.
void FUN_141405530(void* vm, uint32_t stackId, TESObjectREFR_141405530* ref, bool flag)
{
    if (FUN_14047fcc0(ref))
    {
        FUN_1400dea80(FUN_14047fcc0(ref), flag);
        ref->AddChange(0x80000000);
        void* marker = FUN_14047fcc0(ref);
        uint32_t buffer;
        FUN_140e96e20(FUN_140411410(ref, &buffer), marker, NULL, NULL);
    }
    else
    {
        FUN_141359110(ref, "is not a map marker", vm, stackId, 2);
    }
}
}   // namespace f4m_141405530

// @f4 0x1414055e0
namespace f4m_1414055e0 {
// src: PC_PDB_2019 0x1414055e0
// GameScript::`anonymous namespace'::mem_ObjectReference_EnableLinkChain
// (Game/Script/Bindings/BGSTESObjectREFRBindings.cpp)

class BGSKeyword;

namespace BSScript
{
	class IVirtualMachine;
}

class TESObjectREFR
{
public:
	TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) throw();
};

struct BSTObjectArenaScrapAllocBase
{
	BSTObjectArenaScrapAllocBase();

	void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
	void* Allocate(unsigned int auiSize) const throw();
};

template <class T>
class BSTScrapSet
{
public:
	struct Entry
	{
	};
};

template <class Key, class Value, class EntryT, class Allocator, unsigned int NODE_SIZE, unsigned int FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
	struct Node
	{
		Key keys[6];
		Node* children[7];
		unsigned int uiCount;
	};

	BSTBTreePolicy() : uiSize(0), uiMaxKeys(6), pRoot(0), pFreeNode(0)
	{
		Node* pNode = (Node*)this->Allocate(NODE_SIZE);
		pNode->uiCount = 0;
		pNode->children[0] = 0;
		pRoot = pNode;
	}

	~BSTBTreePolicy();

	bool SetAtImpl(const Key& arKey, const Value& arValue) throw();

	bool Contains(const Key& arKey) const
	{
		for (const Node* pNode = pRoot; pNode; )
		{
			unsigned int uiLow = 0;
			unsigned int uiHigh = pNode->uiCount;
			if (uiHigh)
			{
				do
				{
					unsigned int uiMid = (uiLow + uiHigh) >> 1;
					if (arKey <= pNode->keys[uiMid])
						uiHigh = uiMid;
					else
						uiLow = uiMid + 1;
				} while (uiLow < uiHigh);
				if (uiHigh < pNode->uiCount && pNode->keys[uiHigh] == arKey)
					return true;
			}
			pNode = pNode->children[uiHigh];
		}
		return false;
	}

	unsigned int uiSize;
	unsigned int uiMaxKeys;
	Node* pRoot;
	Node* pFreeNode;
};

void FUN_141405300(TESObjectREFR* apRef, bool abFadeIn, bool abUnused, BSScript::IVirtualMachine* apVM, unsigned int auiStackID) throw();

namespace GameScript
{
	namespace
	{
		void mem_ObjectReference_EnableLinkChain(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, BGSKeyword* arg1, bool arg2)
		{
			TESObjectREFR* pnext = apSelf->GetLinkedRef(arg1);
			BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> alreadyFoundSet;
			while (pnext)
			{
				alreadyFoundSet.SetAtImpl(pnext, pnext);
				FUN_141405300(pnext, arg2, false, apVM, auiStackID);
				pnext = pnext->GetLinkedRef(arg1);
				if (pnext && alreadyFoundSet.Contains(pnext))
					pnext = 0;
			}
		}
	}
}
}   // namespace f4m_1414055e0

// @f4 0x141405740
namespace f4m_141405740 {
void FUN_141405300(void*, uint8_t, uint32_t, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_141405740(void* p0, uint32_t p1, void* p2, uint8_t p3)
{
    FUN_141405300(p2, p3, 0, p0, p1);
}
}   // namespace f4m_141405740

// @f4 0x141405ab0
namespace f4m_141405ab0 {
// <lambda_f0f57a000f897cf3460a25989eb48a00>::operator()  src: PDB 1.10.155
// Collector body of the reference-binding pass: appends every bound object whose form
// the pass visits to the caller's array, and always continues the walk.

// Element vtable slots of the form hierarchy up to IsBoundObject (slot 0x2E, first at the
// base component's destructor).  src: PDB 1.10.155
class BaseFormComponent {
public:
    virtual void Destroy(bool a_delete);      // 00
    virtual uint32_t GetFormComponentType();  // 01
    virtual void InitializeDataComponent();   // 02
    virtual void ClearDataComponent();        // 03
    virtual void InitComponent();             // 04
    virtual void CopyComponent();             // 05
    virtual void CopyComponentTo();           // 06
};

class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();                             // 07
    virtual void ClearData();                                  // 08
    virtual bool Load(void* apFile);                           // 09
    virtual bool LoadPartial(void* apFile);                    // 0A
    virtual bool LoadEdit(void* apFile);                       // 0B
    virtual TESForm* CreateDuplicateForm(bool a_newEditorID);  // 0C
    virtual bool AddChange(uint32_t a_flags);                  // 0D
    virtual void RemoveChange(uint32_t a_flags);               // 0E
    virtual bool FindInFileFast(void* apFile);                  // 0F
    virtual bool CheckSaveGame(void* apBuffer);                 // 10
    virtual void SaveGame(void* apBuffer);                      // 11
    virtual void LoadGame(void* apBuffer);                      // 12
    virtual void InitLoadGame(void* apBuffer);                  // 13
    virtual void FinishLoadGame(void* apBuffer);                // 14
    virtual void Revert(void* apBuffer);                        // 15
    virtual void InitItemImpl();                                // 16
    virtual void* GetRevertFile();                              // 17
    virtual void* GetDescriptionOwnerFile();                    // 18
    virtual int32_t GetSavedFormType();                         // 19
    virtual void GetFormDetailedString(char* apDest, uint32_t a_size);  // 1A
    virtual bool GetKnown();                                    // 1B
    virtual bool GetRandomAnim();                               // 1C
    virtual bool GetPlayable(void* apData);                     // 1D
    virtual bool IsHeadingMarker();                             // 1E
    virtual bool IsHeadtrackMarker();                           // 1F
    virtual bool GetDangerous();                                // 20
    virtual bool QHasCurrents();                                // 21
    virtual bool GetObstacle();                                 // 22
    virtual bool QIsLODLandObject();                            // 23
    virtual bool GetOnLocalMap();                               // 24
    virtual bool GetMustUpdate();                               // 25
    virtual void SetOnLocalMap(bool a_val);                      // 26
    virtual bool GetIgnoredBySandbox();                         // 27
    virtual void SetDelete(bool a_deleted);                      // 28
    virtual void SetAltered(bool a_altered);                     // 29
    virtual void SaveObjectBound();                              // 2A
    virtual void LoadObjectBound(void* apFile);                  // 2B
    virtual void SavePreviewTransform(int32_t a_chunk);           // 2C
    virtual void LoadPreviewTransform(void* apFile);              // 2D
    virtual bool IsBoundObject();                                // 2E
};

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>; its layout is the callee's business.
class BSTArrayScrapBoundObjects;

uint32_t FUN_14141bb90(BSTArrayScrapBoundObjects* apArray, TESForm* const* apItem);

__int64 FUN_141405ab0(BSTArrayScrapBoundObjects** apArray, TESForm* apOther)
{
    if (apOther != nullptr && apOther->IsBoundObject()) {
        TESForm* apItem = apOther;
        FUN_14141bb90(*apArray, &apItem);
    }
    return 1;
}
}   // namespace f4m_141405ab0

// @f4 0x141405e30
namespace f4m_141405e30 {
uint64_t FUN_140047b80(uint64_t, uint64_t);

uint32_t FUN_141405e30(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
    if (value1 != 4) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = arg2;
    FUN_140047b80(value2, reinterpret_cast<uintptr_t>(&outputValue1));
    return 1;
}
}   // namespace f4m_141405e30
