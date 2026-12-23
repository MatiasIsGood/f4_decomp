// src/f4staging/f4blk_142740000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14274e3d0
namespace f4m_14274e3d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14274e3d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown14274e3d0Functor& functor, uint32_t count, uint32_t itemSize);

namespace BSScript {

// The type of a script value.  src: PC_PDB_2019 BSScript::TypeInfo
class TypeInfo {
public:
    enum RawType {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct
    };

    TypeInfo(RawType aType)
    {
        uData.uiRawType = 0;
        uData.eRawType = aType;
    }

    union Data {
        RawType eRawType;
        uint64_t uiRawType;
    } uData;
};

// A script value.  src: PC_PDB_2019 0x14274e3d0 (callee BSScript::Variable::Assign)
class Variable {
public:
    Variable(const Variable& aOther) : VarType(TypeInfo::kNone), uiValue(0) { Assign(aOther); }

private:
    void Assign(const Variable& aOther);

public:
    TypeInfo VarType;
    uint64_t uiValue;
};

}  // namespace BSScript

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A position in an array of script values.
class Unknown14274e3d0Iterator {
public:
    explicit Unknown14274e3d0Iterator(const BSScript::Variable* item) : item(item) {}
    const BSScript::Variable& operator*() const { return *item; }
    Unknown14274e3d0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown14274e3d0Iterator& other) const { return item != other.item; }

    const BSScript::Variable* item;
};

// A BSScrapArray<BSScript::Variable>.  src: PC_PDB_2019 0x14274e3d0 (parameter type)
class Unknown14274e3d0ScrapArray {
public:
    Unknown14274e3d0Iterator begin() const
    {
        const BSScript::Variable* first = nullptr;
        if (base.size) {
            first = static_cast<const BSScript::Variable*>(allocator.pBuffer);
        }
        return Unknown14274e3d0Iterator(first);
    }
    Unknown14274e3d0Iterator end() const
    {
        const BSScript::Variable* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSScript::Variable*>(allocator.pBuffer) + base.size;
        }
        return Unknown14274e3d0Iterator(last);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<BSScript::Variable, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x14274e3d0
class Unknown14274e3d0Array {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown14274e3d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(BSScript::Variable));
    }

    void Add(const BSScript::Variable& item)
    {
        Unknown14274e3d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSScript::Variable));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSScript::Variable*>(allocator.data) + index) BSScript::Variable(item);
        }
    }

    // Builds the array from a copy of a scrap array.
    Unknown14274e3d0Array* FUN_14274e3d0(const Unknown14274e3d0ScrapArray& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown14274e3d0Array* Unknown14274e3d0Array::FUN_14274e3d0(const Unknown14274e3d0ScrapArray& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_14274e3d0

// @f4 0x14274e830
namespace f4m_14274e830 {
// src: PC_PDB_2019 0x14274e830

struct BSIntrusiveRefCounted
{
    volatile long uiRefCount;
};

namespace BSScript
{
    class Stack : public BSIntrusiveRefCounted
    {
    };

    namespace Internal
    {
        class IFuncCallQuery
        {
        public:
            virtual ~IFuncCallQuery();
            volatile long uiRefCount;
        };
    }
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer()
    {
    }

    T* pPtr;
};

namespace BSScript
{
    namespace Internal
    {
        struct MessageType
        {
            unsigned int value;

            MessageType& operator=(const MessageType& arOther)
            {
                value = arOther.value;
                return *this;
            }
        };

        struct FunctionMessage
        {
            enum Type
            {
                kCall
            };

            FunctionMessage()
            {
            }

            MessageType eType;
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> pStack;
            BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;

            ~FunctionMessage();
        };
    }
}

template <class T>
struct BSTFreeListElem
{
    unsigned char RawElem[sizeof(T)];
    BSTFreeListElem* pNext;
};

template <class T>
class BSTFreeList
{
public:
    virtual ~BSTFreeList();

    template <class P0>
    bool Allocate(BSTFreeListElem<T>*& apResult, P0 aP0);

    void Lock()
    {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }

    volatile long uiLock;
    BSTFreeListElem<T>* pFree;
};

template <>
template <>
bool BSTFreeList<BSScript::Internal::FunctionMessage>::Allocate<BSScript::Internal::FunctionMessage>(
    BSTFreeListElem<BSScript::Internal::FunctionMessage>*& apResult, BSScript::Internal::FunctionMessage aP0)
{
    Lock();
    bool bResult;
    if (pFree)
    {
        apResult = pFree;
        pFree = apResult->pNext;
        apResult->pNext = nullptr;
        bResult = true;
    }
    else
    {
        bResult = false;
        apResult = nullptr;
    }
    Unlock();

    if (bResult)
    {
        BSScript::Internal::FunctionMessage kElement;
        BSScript::Stack* pStack = aP0.pStack.pPtr;
        kElement.eType = aP0.eType;
        kElement.pStack.pPtr = pStack;
        if (pStack)
        {
            _InterlockedIncrement(&pStack->uiRefCount);
            pStack = kElement.pStack.pPtr;
        }
        BSScript::Internal::IFuncCallQuery* pFuncQuery = aP0.pFuncQuery.pPtr;
        kElement.pFuncQuery.pPtr = pFuncQuery;
        if (pFuncQuery)
        {
            _InterlockedIncrement(&pFuncQuery->uiRefCount);
            pFuncQuery = kElement.pFuncQuery.pPtr;
            pStack = kElement.pStack.pPtr;
        }
        BSScript::Internal::FunctionMessage* pDest =
            reinterpret_cast<BSScript::Internal::FunctionMessage*>(apResult);
        if (pDest)
        {
            pDest->eType = kElement.eType;
            pDest->pStack.pPtr = pStack;
            if (pStack)
            {
                _InterlockedIncrement(&pStack->uiRefCount);
                pFuncQuery = kElement.pFuncQuery.pPtr;
            }
            pDest->pFuncQuery.pPtr = pFuncQuery;
            if (pFuncQuery)
                _InterlockedIncrement(&pFuncQuery->uiRefCount);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14274e830
