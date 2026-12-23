// ObjectReference script binding (BGSTESObjectREFRBindings.cpp); std::function and the functors are stand-ins.
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// src: PC_PDB_2019 (class ScrapHeap; Allocate 0x141b13f70)
class ScrapHeap
{
public:
	void* Allocate(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
};

class TESForm;
class BGSKeyword;
template <class T> class BSScrapArray;
namespace BSScript { class Variable; }
// BSTThreadScrapSTLAllocator<T>: STL allocator over the thread scrap heap. Its user-declared destructor matters:
// VS2012 std::function's _Do_alloc default-constructs one as a conditional temporary (the placement-new argument
// in the small-buffer branch), and that temporary's destruction flag is the 4-byte zero at +0x07.
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
	typedef T value_type;
	typedef T* pointer;
	typedef unsigned __int64 size_type;
	template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };
	BSTThreadScrapSTLAllocator() {}
	template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
	~BSTThreadScrapSTLAllocator() {}
	pointer allocate(size_type n) { return static_cast<pointer>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8)); }
	void deallocate(pointer p, size_type);
};

// VS2012 std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>: the slots std::function calls
class FuncBase_14140dce0
{
public:
	virtual FuncBase_14140dce0* _Copy(void* apWhere) = 0;
	virtual FuncBase_14140dce0* _Move(void* apWhere) = 0;
	virtual bool _Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
	virtual const void* _Target_type() const = 0;
	virtual void _Delete_this(bool abDeallocate) = 0;
};

// The argument lambda's captures (copied from the event lambda: +0x08, +0x00, +0x10)
struct ArgsClosure_14140dce0
{
	BGSKeyword* pKeyword;
	const void* pItem;
};

// std::_Func_impl<_Callable_obj<(args lambda)>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>::`vftable'
extern const void* const DAT_142db0f28[];

// std::_Callable_obj<lambda> (VS2012): the wrapped closure, built by a forwarding constructor
struct CallableObj_14140dce0
{
	template <class T> CallableObj_14140dce0(T&& aVal) : kObject(static_cast<T&&>(aVal)) {}
	ArgsClosure_14140dce0 kObject;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, ...> (vptr, callee, allocator)
struct FuncImpl_14140dce0
{
	typedef BSTThreadScrapSTLAllocator<FuncImpl_14140dce0> Myalty;

	FuncImpl_14140dce0(ArgsClosure_14140dce0& arVal, const Myalty& arAx = Myalty()) : pVtbl(DAT_142db0f28), kCallee(arVal), kMyal(arAx) {}

	const void* const* pVtbl;
	CallableObj_14140dce0 kCallee;
	Myalty kMyal;
};

class ScrapFunction_14140dce0
{
public:
	template <class Alloc>
	ScrapFunction_14140dce0(ArgsClosure_14140dce0 aFunc, const Alloc& aAx)
	{
		Reset_alloc(aFunc, aAx);
	}
	~ScrapFunction_14140dce0()
	{
		Tidy();
	}

private:
	template <class Alloc>
	void Reset_alloc(ArgsClosure_14140dce0& aVal, Alloc aAx)
	{
		Do_alloc(aVal, aAx);
	}
	template <class Alloc>
	void Do_alloc(ArgsClosure_14140dce0& aVal, Alloc aAx)
	{
		void* pVptr = 0;
		FuncImpl_14140dce0* pPtr = 0;
		if (sizeof (FuncImpl_14140dce0) <= sizeof (kSpace))
		{
			pVptr = &kSpace;
			pPtr = ::new (pVptr) FuncImpl_14140dce0(aVal);
		}
		else
		{
			typename Alloc::template rebind<FuncImpl_14140dce0>::other kAl = aAx;
			pVptr = kAl.allocate(1);
			pPtr = ::new (pVptr) FuncImpl_14140dce0(aVal, kAl);
		}
		pImpl = reinterpret_cast<FuncBase_14140dce0*>(pPtr);
	}
	void Tidy()
	{
		if (pImpl != 0)
		{
			pImpl->_Delete_this(!Local());
			pImpl = 0;
		}
	}
	bool Local() const
	{
		return (void*)pImpl == (void*)&kSpace;
	}

	union Space
	{
		double dAlign;
		char cPad[0x18];
	} kSpace;
	FuncBase_14140dce0* pImpl;
};


enum EXTRA_FLAGS_ENUM { EXTRA_FLAGS_NONE = 0 };

class ExtraDataList
{
public:
	void RemoveKeywordOverride(const BGSKeyword& arKeyword);
	void SetOwnership(TESForm* apOwner, bool abValue);
	void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue);
};

namespace BGSInventoryItem
{
	class StackDataCompareFunctor
	{
	public:
		const void* pVtbl;
	};

	class StackDataWriteFunctor
	{
	public:
		StackDataWriteFunctor() : bFlag0(1), bFlag1(0) {}
		const void* pVtbl;
		unsigned char bFlag0;
		unsigned char bFlag1;
	};
}

class TESObjectREFR
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v0a();
	virtual void v0b();
	virtual void v0c();
	virtual void AddChange(unsigned int auiFlags);
	void PostKeywordsModified();
	void FindAndWriteStackDataForInventoryItem(BGSInventoryItem::StackDataCompareFunctor& arCompare, BGSInventoryItem::StackDataWriteFunctor& arWrite, bool abValue);

	char pad08[0xf8];
	ExtraDataList* pExtra;
};

namespace Workshop
{
	bool IsWorkshopActi(const TESObjectREFR& arRef);
	void CopyLinkedContainerContents(TESObjectREFR& arRef);
}

// The script argument: a placed reference, or an item inside a container
struct ItemRef_14140dce0
{
	TESObjectREFR* pRef;
	TESObjectREFR* pContainer;
	unsigned short usUniqueID;
};

extern const void* const DAT_142da6e10[];   // UniqueIDCompareFunctor::`vftable'
extern const void* const DAT_142da6e28[];   // WriteStackWrapper::`vftable'

struct UniqueIDCompareFunctor_14140dce0 : BGSInventoryItem::StackDataCompareFunctor
{
	UniqueIDCompareFunctor_14140dce0(unsigned short ausID)
	{
		pVtbl = DAT_142da6e10;
		usID = ausID;
	}
	unsigned short usID;
};

struct WriteStackBase_14140dce0 : BGSInventoryItem::StackDataWriteFunctor
{
	WriteStackBase_14140dce0() { pVtbl = DAT_142da6e28; }
};

struct WriteStackWrapper_14140dce0 : WriteStackBase_14140dce0
{
	WriteStackWrapper_14140dce0(ArgsClosure_14140dce0 aFunc) : kFunc(aFunc, BSTThreadScrapSTLAllocator<void>()) { bFlag0 = 1; bFlag1 = 0; }
	ScrapFunction_14140dce0 kFunc;
};

namespace BSScript
{
	class ICachedErrorMessage
	{
	public:
		ICachedErrorMessage();
		virtual ~ICachedErrorMessage();
	};
}

extern const void* const DAT_142d8dce0[];   // CachedErrorMessageImpl<lambda>::`vftable'

struct __declspec(novtable) ErrorMessageBase_14140dce0 : BSScript::ICachedErrorMessage
{
	ErrorMessageBase_14140dce0() { *reinterpret_cast<const void**>(this) = DAT_142d8dce0; }
};

class VirtualMachine_14140dce0
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v0a();
	virtual void v0b();
	virtual void v0c();
	virtual void v0d();
	virtual void v0e();
	virtual void v0f();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v1a();
	virtual void v1b();
	virtual void v1c();
	virtual void v1d();
	virtual void v1e();
	virtual void v1f();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v2a();
	virtual void v2b();
	virtual void v2c();
	virtual void v2d();
	virtual void v2e();
	virtual void v2f();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v3a();
	virtual void v3b();
	virtual void PostError(const BSScript::ICachedErrorMessage& arMessage, unsigned int auiStackID, int aiSeverity);
};
class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();
	void* pData;
};

struct __declspec(novtable) ErrorMessage_14140dce0 : ErrorMessageBase_14140dce0
{
	ErrorMessage_14140dce0(const char* apText) : pText(apText) {}
	const char* pText;
	BSFixedString sMessage;
};

// src: PC_PDB_2019 0x14140dce0
void FUN_14140dce0(VirtualMachine_14140dce0& arVM, unsigned int auiStackID, ItemRef_14140dce0& arItem, BGSKeyword* apKeyword)
{
	if (apKeyword)
	{
		if (arItem.pRef)
		{
			arItem.pRef->pExtra->RemoveKeywordOverride(*apKeyword);
			if (arItem.pRef)
				arItem.pRef->PostKeywordsModified();
		}
		else
		{
			TESObjectREFR* pContainer = arItem.pContainer;
			UniqueIDCompareFunctor_14140dce0 kCompare(arItem.usUniqueID);
			ArgsClosure_14140dce0 kArgs = { apKeyword, &arItem };
			WriteStackWrapper_14140dce0 kWrite(kArgs);
			pContainer->FindAndWriteStackDataForInventoryItem(kCompare, kWrite, false);
		}
	}
	else
	{
		ErrorMessage_14140dce0 kError("Cannot reset a None keyword");
		arVM.PostError(kError, auiStackID, 2);
	}
}
