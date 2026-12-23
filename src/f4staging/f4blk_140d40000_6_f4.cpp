// src/f4staging/f4blk_140d40000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140d462b0
namespace f4m_140d462b0 {
// src: PC_PDB_2019 0x140d462b0
// BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >::~BSTArray()
// (Game/Misc/Main.cpp): destroys the elements, frees the storage and the BSTArrayBase part.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

class MovementControllerActiveSetDescription
{
public:
    // src: PC_PDB_2019 (MovementControllerActiveSetDescription::Description, 32 bytes, reduced)
    struct Description
    {
        BSFixedString kFirst;    // 00
        BSFixedString kSecond;   // 08
        char unk10[0x10];
    };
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

template class BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >;
}   // namespace f4m_140d462b0

// @f4 0x140d46340
namespace f4m_140d46340 {
// src: PC_PDB_2019 0x140d46340
// BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >::~BSTArray()
// (Game/Misc/Main.cpp): destroys the elements, frees the storage and the BSTArrayBase part.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

class MovementControllerActiveSetDescription
{
public:
    // src: PC_PDB_2019 (MovementControllerActiveSetDescription::Description, 32 bytes, reduced)
    struct Description
    {
        BSFixedString kFirst;    // 00
        BSFixedString kSecond;   // 08
        char unk10[0x10];
    };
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

template class BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >;
}   // namespace f4m_140d46340
