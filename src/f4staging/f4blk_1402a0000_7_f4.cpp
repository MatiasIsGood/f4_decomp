// src/f4staging/f4blk_1402a0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402a7fa0
namespace f4m_1402a7fa0 {
namespace BGSCharacterTint {
namespace Template {
class Entry;
class Group;
}

class Entry
{
public:
    virtual ~Entry();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual bool IsInvalid(Template::Entry* apTemplateEntry);

    uint64_t unk08;
    uint16_t usUniqueID;
};
}

struct FindEntryFunctor
{
    uint16_t* pID;
    BGSCharacterTint::Template::Entry** ppFound;
};

struct GroupForEachFunctor
{
    FindEntryFunctor* pInner;
};

void FUN_1402a8e00(void* apGroups, const GroupForEachFunctor& aFunctor);

struct GroupContainer
{
    void* pGroups;

    BGSCharacterTint::Template::Entry* GetEntryByUniqueID(uint16_t aUniqueID) const
    {
        BGSCharacterTint::Template::Entry* pFound = 0;
        void* groups = pGroups;
        FindEntryFunctor inner = { &aUniqueID, &pFound };
        GroupForEachFunctor outer = { &inner };
        FUN_1402a8e00(groups, outer);
        return pFound;
    }
};

struct RemoveInvalidFunctor
{
    GroupContainer* pContainer;

    bool operator()(BGSCharacterTint::Entry* apEntry) const
    {
        BGSCharacterTint::Template::Entry* pFound = pContainer->GetEntryByUniqueID(apEntry->usUniqueID);
        return pFound == 0 || apEntry->IsInvalid(pFound);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    iterator begin()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data));
    }

    iterator end()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    void Clear()
    {
        if (this->data)
        {
            this->size = 0;
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t moveCount = auiCount;
        uint32_t tail = this->size - auiIndex - auiCount;
        if (tail < moveCount)
            moveCount = tail;
        this->MoveItems(this->data, auiIndex, this->size - moveCount, moveCount, sizeof(T));
        this->size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == this->size)
        {
            Clear();
        }
        else
        {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator EraseFast(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        RemoveFast(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }

    iterator Erase(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }

    void FUN_1402a7fa0(const RemoveInvalidFunctor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1402a7fa0
template <class T, class Allocator>
void BSTArray<T, Allocator>::FUN_1402a7fa0(const RemoveInvalidFunctor& aFunctor, bool abRemoveFast)
{
    iterator it = begin();
    while (this != 0 && it != end())
    {
        if (aFunctor(*it))
        {
            if (abRemoveFast)
                it = EraseFast(it);
            else
                it = Erase(it);
        }
        else
        {
            ++it;
        }
    }
}

template void BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>::FUN_1402a7fa0(const RemoveInvalidFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_1402a7fa0
