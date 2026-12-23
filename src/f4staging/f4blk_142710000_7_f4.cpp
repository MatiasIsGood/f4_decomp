// src/f4staging/f4blk_142710000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1427174d0
namespace f4m_1427174d0 {
// src: PC_PDB_2019 0x1427174d0
// static void BSTSmartPointerIntrusiveRefCount<BSScript::Internal::ReadableTypeTable::SaveTypeInfo>::Release(SaveTypeInfo*)
// (BSScript/BSScriptUtilities.cpp): drops a reference; the last one destroys the type info and returns it to the scrap
// heap it came from.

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

// src: PC_PDB_2019 (ScrapHeap)
class ScrapHeap
{
public:
    void Deallocate(void* apMemory);
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;   // 00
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
        // Allocated from a scrap heap; the heap is recorded just before the object.
        static void operator delete(void* apMemory)
        {
            ScrapHeap** pBlock = (ScrapHeap**)apMemory - 1;
            (*pBlock)->Deallocate(pBlock);
        }

        BSFixedString asParentType;                   // 08
        BSScrapArray<unsigned int> VariableIndicies;  // 10
    };
};

}   // namespace Internal
}   // namespace BSScript

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

template struct BSTSmartPointerIntrusiveRefCount<BSScript::Internal::ReadableTypeTable::SaveTypeInfo>;
}   // namespace f4m_1427174d0
