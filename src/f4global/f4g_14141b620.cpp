#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

extern const void* const DAT_142db0ea8[];

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment);
};

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    const char* pData;
};

struct ExtraDataList;

struct ExtraDataListLambda
{
    BSFixedString kName;
    void* pContext;
};

struct FuncBase
{
    FuncBase()
        : pVtable(DAT_142db0ea8)
    {
    }

    const void* const* pVtable;
};

template <class T>
struct CallableObj
{
    CallableObj(const T& arVal)
        : m_Obj(arVal)
    {
    }

    T m_Obj;
};

struct BSTThreadScrapSTLAllocator
{
    ~BSTThreadScrapSTLAllocator() {}

    void* allocate(size_t aSize)
    {
        return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(aSize, 8);
    }
};

template <class Callable, class Alloc>
struct FuncImpl : public FuncBase
{
    FuncImpl(const ExtraDataListLambda& arVal, const Alloc&)
        : m_Callee(arVal)
    {
    }

    Callable m_Callee;
    uint64_t unk18;
};

struct ExtraDataListFunction
{
    void* pStorage0;
    void* pStorage1;
    void* pStorage2;
    FuncBase* pImpl;
};

// Allocates and constructs a std::_Func_impl for an ExtraDataList lambda using the thread scrap heap.
// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, void, ExtraDataList&>)
ExtraDataListFunction* FUN_14141b620(
    ExtraDataListFunction* apThis,
    void* apAllocatorArg,
    void* apAllocator,
    ExtraDataListLambda aCapture)
{
    BSTThreadScrapSTLAllocator kAlloc;
    void* pMem = kAlloc.allocate(sizeof(FuncImpl<CallableObj<ExtraDataListLambda>, BSTThreadScrapSTLAllocator>));
    apThis->pImpl = new (pMem) FuncImpl<CallableObj<ExtraDataListLambda>, BSTThreadScrapSTLAllocator>(aCapture, BSTThreadScrapSTLAllocator());
    return apThis;
}
