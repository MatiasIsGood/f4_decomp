// latentST_Utility_CallGlobalFunction (BGSUtilityBindings.cpp); std::function is written out as stand-ins.
#include "f4_common.h"
#include "MemoryManager.h"
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& arOther);
	~BSFixedString();
	void* pData;
};
#include <intrin.h>
#include <new>

// src: PC_PDB_2019 (class ScrapHeap; Allocate 0x141b13f70)
class ScrapHeap
{
public:
	void* Allocate(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
};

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
class FuncBase_141451930
{
public:
	virtual FuncBase_141451930* _Copy(void* apWhere) = 0;
	virtual FuncBase_141451930* _Move(void* apWhere) = 0;
	virtual bool _Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
	virtual const void* _Target_type() const = 0;
	virtual void _Delete_this(bool abDeallocate) = 0;
};

// The argument lambda's captures (copied from the event lambda: +0x08, +0x00, +0x10)
struct ArgsClosure_141451930
{
	void* pArgs;
	void* pVM;
};

// std::_Func_impl<_Callable_obj<(args lambda)>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>::`vftable'
extern const void* const DAT_142db3de8[];

// std::_Callable_obj<lambda> (VS2012): the wrapped closure, built by a forwarding constructor
struct CallableObj_141451930
{
	template <class T> CallableObj_141451930(T&& aVal) : kObject(static_cast<T&&>(aVal)) {}
	ArgsClosure_141451930 kObject;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, ...> (vptr, callee, allocator)
struct FuncImpl_141451930
{
	typedef BSTThreadScrapSTLAllocator<FuncImpl_141451930> Myalty;

	FuncImpl_141451930(ArgsClosure_141451930& arVal, const Myalty& arAx = Myalty()) : pVtbl(DAT_142db3de8), kCallee(arVal), kMyal(arAx) {}

	const void* const* pVtbl;
	CallableObj_141451930 kCallee;
	Myalty kMyal;
};

template <class F> class BSTThreadScrapFunction;

template <>
class BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>
{
public:
	template <class Alloc>
	BSTThreadScrapFunction(ArgsClosure_141451930 aFunc, const Alloc& aAx)
	{
		Reset_alloc(aFunc, aAx);
	}
	~BSTThreadScrapFunction()
	{
		Tidy();
	}

private:
	template <class Alloc>
	void Reset_alloc(ArgsClosure_141451930& aVal, Alloc aAx)
	{
		Do_alloc(aVal, aAx);
	}
	template <class Alloc>
	void Do_alloc(ArgsClosure_141451930& aVal, Alloc aAx)
	{
		void* pVptr = 0;
		FuncImpl_141451930* pPtr = 0;
		if (sizeof (FuncImpl_141451930) <= sizeof (kSpace))
		{
			pVptr = &kSpace;
			pPtr = ::new (pVptr) FuncImpl_141451930(aVal);
		}
		else
		{
			typename Alloc::template rebind<FuncImpl_141451930>::other kAl = aAx;
			pVptr = kAl.allocate(1);
			pPtr = ::new (pVptr) FuncImpl_141451930(aVal, kAl);
		}
		pImpl = reinterpret_cast<FuncBase_141451930*>(pPtr);
	}
	void Tidy()
	{
		if (pImpl != 0)
		{
			pImpl->_Delete_this(!Local());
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
	FuncBase_141451930* pImpl;
};



namespace BSScript
{
	class Variable
	{
	public:
		~Variable() { Cleanup(); }
	private:
		void Cleanup();
		unsigned __int64 uiType;
		unsigned __int64 uiValue;
	};
}

class GameVM
{
public:
	void CallGlobalFunctionLatent(const BSFixedString& asScript, const BSFixedString& asFunction,
		const BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>& arArgs, unsigned int auiStackID);
};

extern GameVM* DAT_1458d3308;

struct VarHolder_141451930
{
	~VarHolder_141451930();
};

// src: PC_PDB_2019 0x141451930
bool FUN_141451930(void* apVM, unsigned int auiStackID, void*, const BSFixedString& asScript, const BSFixedString& asFunction, BSScript::Variable aArgs)
{
	BSFixedString sScript(asScript);
	BSFixedString sFunction(asFunction);
	ArgsClosure_141451930 kArgs = { &aArgs, apVM };
	BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)> kFunc(kArgs, BSTThreadScrapSTLAllocator<void>());
	DAT_1458d3308->CallGlobalFunctionLatent(sScript, sFunction, kFunc, auiStackID);
	return true;
}
