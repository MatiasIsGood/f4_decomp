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
class FuncBase_14140e5b0
{
public:
	virtual FuncBase_14140e5b0* _Copy(void* apWhere) = 0;
	virtual FuncBase_14140e5b0* _Move(void* apWhere) = 0;
	virtual bool _Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
	virtual const void* _Target_type() const = 0;
	virtual void _Delete_this(bool abDeallocate) = 0;
};

// The argument lambda's captures (copied from the event lambda: +0x08, +0x00, +0x10)
struct ArgsClosure_14140e5b0
{
	TESForm* pOwner;
	bool bValue;
};

// std::_Func_impl<_Callable_obj<(args lambda)>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>::`vftable'
extern const void* const DAT_142db0f68[];

// std::_Callable_obj<lambda> (VS2012): the wrapped closure, built by a forwarding constructor
struct CallableObj_14140e5b0
{
	template <class T> CallableObj_14140e5b0(T&& aVal) : kObject(static_cast<T&&>(aVal)) {}
	ArgsClosure_14140e5b0 kObject;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, ...> (vptr, callee, allocator)
struct FuncImpl_14140e5b0
{
	typedef BSTThreadScrapSTLAllocator<FuncImpl_14140e5b0> Myalty;

	FuncImpl_14140e5b0(ArgsClosure_14140e5b0& arVal, const Myalty& arAx = Myalty()) : pVtbl(DAT_142db0f68), kCallee(arVal), kMyal(arAx) {}

	const void* const* pVtbl;
	CallableObj_14140e5b0 kCallee;
	Myalty kMyal;
};

class ScrapFunction_14140e5b0
{
public:
	template <class Alloc>
	ScrapFunction_14140e5b0(ArgsClosure_14140e5b0 aFunc, const Alloc& aAx)
	{
		Reset_alloc(aFunc, aAx);
	}
	~ScrapFunction_14140e5b0()
	{
		Tidy();
	}

private:
	template <class Alloc>
	void Reset_alloc(ArgsClosure_14140e5b0& aVal, Alloc aAx)
	{
		Do_alloc(aVal, aAx);
	}
	template <class Alloc>
	void Do_alloc(ArgsClosure_14140e5b0& aVal, Alloc aAx)
	{
		void* pVptr = 0;
		FuncImpl_14140e5b0* pPtr = 0;
		if (sizeof (FuncImpl_14140e5b0) <= sizeof (kSpace))
		{
			pVptr = &kSpace;
			pPtr = ::new (pVptr) FuncImpl_14140e5b0(aVal);
		}
		else
		{
			typename Alloc::template rebind<FuncImpl_14140e5b0>::other kAl = aAx;
			pVptr = kAl.allocate(1);
			pPtr = ::new (pVptr) FuncImpl_14140e5b0(aVal, kAl);
		}
		pImpl = reinterpret_cast<FuncBase_14140e5b0*>(pPtr);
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
	FuncBase_14140e5b0* pImpl;
};


enum EXTRA_FLAGS_ENUM { EXTRA_FLAGS_NONE = 0 };

class ExtraDataList
{
public:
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
struct ItemRef_14140e5b0
{
	TESObjectREFR* pRef;
	TESObjectREFR* pContainer;
	unsigned short usUniqueID;
};

extern const void* const DAT_142da6e10[];   // UniqueIDCompareFunctor::`vftable'
extern const void* const DAT_142da6e28[];   // WriteStackWrapper::`vftable'

struct UniqueIDCompareFunctor_14140e5b0 : BGSInventoryItem::StackDataCompareFunctor
{
	UniqueIDCompareFunctor_14140e5b0(unsigned short ausID)
	{
		pVtbl = DAT_142da6e10;
		usID = ausID;
	}
	unsigned short usID;
};

struct WriteStackBase_14140e5b0 : BGSInventoryItem::StackDataWriteFunctor
{
	WriteStackBase_14140e5b0() { pVtbl = DAT_142da6e28; }
};

struct WriteStackWrapper_14140e5b0 : WriteStackBase_14140e5b0
{
	WriteStackWrapper_14140e5b0(ArgsClosure_14140e5b0 aFunc) : kFunc(aFunc, BSTThreadScrapSTLAllocator<void>()) { bFlag0 = 1; bFlag1 = 0; }
	ScrapFunction_14140e5b0 kFunc;
};

// src: PC_PDB_2019 0x14140e5b0
void FUN_14140e5b0(void*, unsigned int, ItemRef_14140e5b0& arItem, TESForm* apOwner, bool abValue)
{
	ArgsClosure_14140e5b0 kArgs = { apOwner, abValue };
	if (arItem.pRef)
		arItem.pRef->pExtra->SetOwnership(apOwner, abValue);
	else
	{
		TESObjectREFR* pContainer = arItem.pContainer;
		UniqueIDCompareFunctor_14140e5b0 kCompare(arItem.usUniqueID);
		WriteStackWrapper_14140e5b0 kWrite(kArgs);
		pContainer->FindAndWriteStackDataForInventoryItem(kCompare, kWrite, false);
	}
	if (arItem.pRef)
	{
		arItem.pRef->AddChange(0x40);
		if (Workshop::IsWorkshopActi(*arItem.pRef))
			Workshop::CopyLinkedContainerContents(*arItem.pRef);
	}
}
