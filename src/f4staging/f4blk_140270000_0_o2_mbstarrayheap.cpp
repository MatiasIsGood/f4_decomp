// src/f4staging/f4blk_140270000_0_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140270780
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140270780 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140270780 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's two accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (members, virtual slots 0 and 1, DecRefCount); the decremented count in a named local
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

protected:
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (a reference-counted object; its own members are not used here)
class NiAVObject : public NiRefObject
{
};

// src: PDB 1.10.155 (member, the default constructor and the destructor)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

namespace NVFlex
{
// src: PDB 1.10.155 (members, the default constructor); a private stand-in until include/ has it
struct Quaternion
{
    Quaternion() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}

    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155 (the nested instance type); a private stand-in until include/ has it
class Simulation
{
public:
    struct Instance;
};
}

// src: PDB 1.10.155 (the size, 0x40, the rotation and the node pointer, which the instance's compiler-generated
// constructor and destructor build and release; the other members are not used here); a private stand-in until
// include/ has it
struct NVFlex::Simulation::Instance
{
    NVFlex::Quaternion rotation;
    uint8_t unknown010[0x20];
    NiPointer<NiAVObject> node;
    uint8_t unknown038[0x8];
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: SetSize, Clear, ConstructDefaultItems,
// DestructItems and their parameters); Clear, ConstructDefaultItems and DestructItems with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. Size 0 empties the array; a
// larger size than the block holds grows the block first (a first allocation or a reallocation that keeps the items)
// and fails without changing the size when it cannot; new items are default-constructed, removed ones destroyed.
template <>
bool BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Clear(false);
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > QAllocSize())
    {
        if (QAllocSize() == 0)
            result = Allocate(aiNewSize, sizeof(NVFlex::Simulation::Instance));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(NVFlex::Simulation::Instance));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace f4m_140270780
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
