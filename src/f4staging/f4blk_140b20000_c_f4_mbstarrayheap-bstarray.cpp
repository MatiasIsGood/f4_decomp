// src/f4staging/f4blk_140b20000_c_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <string.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140b2c3f0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b2c3f0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// BSFixedString::BSFixedString(const char*) and ~BSFixedString, on the shared layout
BSFixedString* FUN_141b41d40(BSFixedString* apString, const char* apText);
void FUN_141b41e60(BSFixedString* apString);

class NiNode;

class NiAVObject : public NiRefObject
{
public:
	virtual void Unk10();
	virtual void Unk18();
	virtual NiNode* IsNode();   // 20
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual void Unk40();
	virtual void Unk48();
	virtual void Unk50();
	virtual void Unk58();
	virtual void Unk60();
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual void Unk88();
	virtual void Unk90();
	virtual void Unk98();
	virtual void UnkA0();
	virtual void UnkA8();
	virtual void UnkB0();
	virtual void UnkB8();
	virtual void UnkC0();
	virtual void UnkC8();
	virtual void UnkD0();
	virtual void UnkD8();
	virtual void UnkE0();
	virtual void UnkE8();
	virtual void UnkF0();
	virtual void UnkF8();
	virtual void Unk100();
	virtual void Unk108();
	virtual void Unk110();
	virtual void Unk118();
	virtual void Unk120();
	virtual void Unk128();
	virtual void Unk130();
	virtual void Unk138();
	virtual void Unk140();
	virtual void Unk148();
	virtual void Unk150();
	virtual void Unk158();
	virtual void Unk160();
	virtual void Unk168();
	virtual NiAVObject* GetObjectByName(const BSFixedString& arName);   // 170

	static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
	static void operator delete(void* apMemory);
};

class NiNode : public NiAVObject
{
public:
	NiNode(unsigned int auiChildCount);

	char pad010[0x130];
};

// NiObjectNET::SetName
void FUN_141b97820(NiAVObject* apObject, const BSFixedString& arName);

// A counted reference to a Gamebryo object.
template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	NiPointer(T* apObject) : m_pObject(apObject)
	{
		if (m_pObject)
			m_pObject->IncRefCount();
	}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

class BGSKeyword
{
public:
	virtual ~BGSKeyword();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual void Unk40();
	virtual void Unk48();
	virtual void Unk50();
	virtual void Unk58();
	virtual void Unk60();
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual void Unk88();
	virtual void Unk90();
	virtual void Unk98();
	virtual void UnkA0();
	virtual void UnkA8();
	virtual void UnkB0();
	virtual void UnkB8();
	virtual void UnkC0();
	virtual void UnkC8();
	virtual void UnkD0();
	virtual void UnkD8();
	virtual void UnkE0();
	virtual void UnkE8();
	virtual void UnkF0();
	virtual void UnkF8();
	virtual void Unk100();
	virtual void Unk108();
	virtual void Unk110();
	virtual void Unk118();
	virtual void Unk120();
	virtual void Unk128();
	virtual void Unk130();
	virtual void Unk138();
	virtual void Unk140();
	virtual void Unk148();
	virtual void Unk150();
	virtual void Unk158();
	virtual void Unk160();
	virtual void Unk168();
	virtual void Unk170();
	virtual void Unk178();
	virtual void Unk180();
	virtual void Unk188();
	virtual void Unk190();
	virtual void Unk198();
	virtual void Unk1A0();
	virtual void Unk1A8();
	virtual void Unk1B0();
	virtual void Unk1B8();
	virtual void Unk1C0();
	virtual void Unk1C8();
	virtual const char* GetFormEditorID() const;   // 1D0
	const char* GetDisplayName() const;
};

template <class T1, class T2>
struct BSTTuple
{
	BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

	T1 first;    // 00
	T2 second;   // 08
};

typedef BSTTuple<NiAVObject*, const BGSKeyword*> NodeKeyword;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool Insert(uint32_t auiIndex, const T& arItem)
	{
		bool bOk = InsertUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QBuffer(), QAllocSize(), auiIndex, sizeof(T));
		if (!bOk) return false;
		new (static_cast<T*>(QBuffer()) + auiIndex) T(arItem);
		return true;
	}

	template <class Less>
	void InsertSorted(const T& arItem, void* apContext);
};

// The sort order of the keyword nodes (a lambda in the game).
struct NodeKeywordLess
{
	NodeKeywordLess() {}
};

// FindFirstGreaterEqualSorted<BSTTuple<NiAVObject*, const BGSKeyword*>, ...>
uint32_t FUN_140b2a640(BSTArray<NodeKeyword>* apArray, const NodeKeyword& arItem, void* apContext,
                       const NodeKeywordLess& arLess);

template <class T>
template <class Less>
void BSTArray<T>::InsertSorted(const T& arItem, void* apContext)
{
	uint32_t uiIndex = FUN_140b2a640(this, arItem, apContext, Less());
	if (uiIndex != 0xFFFFFFFF)
		Insert(uiIndex, arItem);
}

class ExamineMenu
{
public:
	virtual ~ExamineMenu();
	virtual void Unk8();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual void Unk40();
	virtual void Unk48();
	virtual void Unk50();
	virtual void Unk58();
	virtual void Unk60();
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual void Unk88();
	virtual void Unk90();
	virtual void Unk98();
	virtual void UnkA0();
	virtual void UnkA8();
	virtual void UnkB0();
	virtual void UnkB8();
	virtual void UnkC0();
	virtual void UnkC8();
	virtual void UnkD0();
	virtual void UnkD8();
	virtual void UnkE0();
	virtual void UnkE8();
	virtual void UnkF0();
	virtual void UnkF8();
	virtual void Unk100();
	virtual void Unk108();
	virtual void Unk110();
	virtual void Unk118();
	virtual void Unk120();
	virtual void Unk128();
	virtual void Unk130();
	virtual void Unk138();
	virtual void Unk140();
	virtual void Unk148();
	virtual void Unk150();
	virtual void Unk158();
	virtual void Unk160();
	virtual void Unk168();
	virtual void Unk170();
	virtual void Unk178();
	virtual void Unk180();
	virtual void Unk188();
	virtual void Unk190();
	virtual NiAVObject* GetPreviewRoot();   // 198
	virtual void Unk1A0();
	virtual void Unk1A8();
	virtual void Unk1B0();
	virtual void Unk1B8();
	virtual void Unk1C0();
	virtual void Unk1C8();
	virtual void Unk1D0();
	virtual void Unk1D8();
	virtual void Unk1E0();
	virtual void Unk1E8();
	virtual void Unk1F0();
	virtual void Unk1F8();
	virtual void Unk200();
	virtual void Unk208();
	virtual void Unk210();
	virtual void Unk218();
	virtual void Unk220();
	virtual bool IsKeywordShown(const BGSKeyword* apKeyword);   // 228

	char pad008[0x438];
	BSTArray<NodeKeyword> KeywordNodesA;   // 440
};

class TaskQueueInterface
{
public:
	void QueueNodeAttach(NiAVObject* __restrict apObject, NiNode* __restrict apParent, bool abFirst, bool abForce);
};

// Q14: the task queue, a global without a name in the symbol map
extern TaskQueueInterface* DAT_145ac64f0;


// BGSKeyword::GetTypedKeywordByIndex
BGSKeyword* FUN_140569070(int aeType, unsigned short ausIndex);

template <int N>
struct BGSTypedKeywordValue
{
	unsigned short sIndex;   // 00
};

// A form's keywords of one type, stored as indices into that type's keyword list.
template <int N>
class BGSTypedKeywordValueArray
{
public:
	template <class F>
	void ForEachKeyword(F& aFunc) const;

	BGSTypedKeywordValue<N>* pArray;   // 00
	unsigned int uiSize;               // 08
};

// The captures of the lambda ExamineMenu runs over an item's keywords.
struct KeywordNodeClosure
{
	ExamineMenu* pMenu;   // 00
	void* pContext;       // 08

	// Finds or makes the preview node named after the keyword (the part of its editor ID after the last '_') and
	// files it, with the keyword, in the menu's sorted list.
	int operator()(const BGSKeyword* aKeyword) const
	{
		NiPointer<NiAVObject> spRoot;
		const char* pName = aKeyword->GetFormEditorID();
		const char* p = pName;
		for (int c = *p++; c; c = *p++)
			if (c == '_')
				pName = p;

		spRoot = pMenu->GetPreviewRoot();
		if (spRoot && pName && *pName)
		{
			char nodeName[260] = "\0";
			strcpy_s(nodeName, 260, "P-");
			strcat_s(nodeName, 260, pName);
			if (pMenu->IsKeywordShown(aKeyword))
			{
				BSFixedString kName;
				NiAVObject* pNode = spRoot->GetObjectByName(*FUN_141b41d40(&kName, nodeName));
				FUN_141b41e60(&kName);
				if (pNode)
				{
					if (strlen(aKeyword->GetDisplayName()))
					{
						pMenu->KeywordNodesA.InsertSorted<NodeKeywordLess>(NodeKeyword(pNode, aKeyword), pContext);
					}
				}
				else
				{
					NiNode* pNewNode = new NiNode(0);
					TaskQueueInterface* pQueue = DAT_145ac64f0;
					pQueue->QueueNodeAttach(pNewNode, spRoot->IsNode(), true, false);
					BSFixedString kNewName;
					FUN_141b97820(pNewNode, *FUN_141b41d40(&kNewName, nodeName));
					FUN_141b41e60(&kNewName);
					pMenu->KeywordNodesA.InsertSorted<NodeKeywordLess>(NodeKeyword(pNewNode, aKeyword), pContext);
				}
			}
		}
		return 1;
	}
};

// src: PC_PDB_2019 0x140b2c3f0 (BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_aaf486ae635a32037f39251aafe5c0ac> >)
// Runs the function on each of the keywords, looked up by index in the keyword list of type 2.
template <>
template <>
void BGSTypedKeywordValueArray<2>::ForEachKeyword<KeywordNodeClosure>(KeywordNodeClosure& aFunc) const
{
	for (unsigned int i = 0; i < uiSize; ++i)
		aFunc(FUN_140569070(2, pArray[i].sIndex));
}
}   // namespace f4m_140b2c3f0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
