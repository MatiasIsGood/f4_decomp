// src/f4staging/f4blk_142710000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x142715290
namespace f4m_142715290 {
// src: PC_PDB_2019 0x142715290
// ~BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<SaveTypeInfo>>: releases the value's type info
// (freeing it from the scrap heap when the last reference goes) and then the key string.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;
};

class ScrapHeap
{
public:
    void Deallocate(void* apMem);
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

void FUN_141b10fc0(BSTArrayBase* apArray);  // BSTArrayBase::~BSTArrayBase

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static __forceinline void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
        {
            apObject->~T();
            T::operator delete(apObject);
        }
    }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    __forceinline ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }

    T* pPtr;
};

namespace BSScript
{
namespace Internal
{
namespace ReadableTypeTable
{
class SaveTypeInfo
{
public:
    static void operator delete(void* apMem)
    {
        ScrapHeap** ppHeap = static_cast<ScrapHeap**>(apMem) - 1;
        (*ppHeap)->Deallocate(ppHeap);
    }

    volatile long iRefCount;
    BSFixedString kName;
    BSScrapArray<uint32_t> kMembers;
};
}
}
}

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    K Key;
    V Value;
};

typedef BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> SaveTypeInfoPtr;

template <>
BSTScatterTableDefaultKVStorage<BSFixedString, SaveTypeInfoPtr>::~BSTScatterTableDefaultKVStorage()
{
}
}   // namespace f4m_142715290

// @f4 0x142715460
namespace f4m_142715460 {
void FUN_141b10fc0(BSTArrayBase* base);

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { FUN_141b10fc0(this); }
};

class ScrapHeap
{
public:
    void Deallocate(void* apMem);
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    unsigned int capacity;
};

template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer();

    T* pObject;
};

template <class T, class Policy>
BSTSmartPointer<T, Policy>::~BSTSmartPointer()
{
    T* pTemp = pObject;
    if (pTemp)
    {
        if (pTemp->DecRef() == 0)
            delete pTemp;
    }
}

namespace BSScript {
namespace Internal {

class ReadableTypeTable
{
public:
    class SaveTypeInfo
    {
    public:
        unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

        void operator delete(void* apMem)
        {
            ScrapHeap** ppHeap = static_cast<ScrapHeap**>(apMem) - 1;
            (*ppHeap)->Deallocate(ppHeap);
        }

        volatile long uiRefCount;
        BSFixedString ParentType;
        BSScrapArray<void*> Variables;
    };
};

}
}

// src: PC_PDB_2019 0x142715460
template class BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount>;
}   // namespace f4m_142715460

// @f4 0x142715670
namespace f4m_142715670 {
// src: PC_PDB_2019 0x142715670
// BSScript::Internal::ReadableTypeTable::SaveTypeInfo::~SaveTypeInfo() (BSScript/BSScriptUtilities.cpp): frees the
// variable index list, then the parent type name.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;   // 00
};

namespace BSScript {
namespace Internal {

// src: PC_PDB_2019 (BSScript::Internal::ReadableTypeTable)
class ReadableTypeTable
{
public:
    // src: PC_PDB_2019 (BSScript::Internal::ReadableTypeTable::SaveTypeInfo)
    class SaveTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        ~SaveTypeInfo();

        BSFixedString asParentType;                   // 08
        BSScrapArray<unsigned int> VariableIndicies;  // 10
    };
};

ReadableTypeTable::SaveTypeInfo::~SaveTypeInfo()
{
}

}   // namespace Internal
}   // namespace BSScript
}   // namespace f4m_142715670

// @f4 0x1427159f0
namespace f4m_1427159f0 {
class ScrapHeap {
public:
    void FUN_141b14580(void*);
};
extern void FUN_141b10fc0(BSTArrayBase*);

template<class T> class BSScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase arrayBase;
public:
    ~BSScrapArray() {
        if (allocator.data) {
            allocator.Deallocate();
            arrayBase.size = 0;
        }
        FUN_141b10fc0(&arrayBase);
    }
};

class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

struct BSIntrusiveRefCounted {
    long refCount;
};

namespace BSScript {
namespace Internal {
class ReadableTypeTable {
public:
    class SaveTypeInfo : public BSIntrusiveRefCounted {
        BSFixedString asParentType;
        BSScrapArray<unsigned> VariableIndicies;
    public:
        static void operator delete(void* object) {
            ScrapHeap** header = static_cast<ScrapHeap**>(object) - 1;
            (*header)->FUN_141b14580(header);
        }
    };
};
}
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
};
typedef BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> TypeInfoPointer;

template<>
// src: PC_PDB_2019 0x1427159f0
const TypeInfoPointer& TypeInfoPointer::operator=(const TypeInfoPointer& aRhs) {
    BSScript::Internal::ReadableTypeTable::SaveTypeInfo* next = aRhs.pPtr;
    BSScript::Internal::ReadableTypeTable::SaveTypeInfo* old = pPtr;
    if (next != old) {
        if (next)
            _InterlockedIncrement(&next->refCount);
        pPtr = next;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
    return *this;
}
}   // namespace f4m_1427159f0
