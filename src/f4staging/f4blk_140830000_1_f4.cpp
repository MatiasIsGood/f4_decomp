// src/f4staging/f4blk_140830000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>

// @f4 0x140831af0
namespace f4m_140831af0 {
class BGSKeyword;

extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

// Scope guard name inferred from its use.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }

    unsigned int Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(item);
        return index;
    }
};

namespace
{
class KeywordStringSearchNode
{
public:
    explicit KeywordStringSearchNode(const BGSKeyword* keyword) :
        pKeyword(keyword), uiUnknown20(0) {}

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    unsigned int AddChild(const BGSKeyword* apKeyword);

private:
    BSTArray<KeywordStringSearchNode*> children; // name inferred
    const BGSKeyword* pKeyword; // name inferred
    uint64_t uiUnknown20; // meaning unknown
};

// src: PC_PDB_2019 0x140831af0
unsigned int KeywordStringSearchNode::AddChild(const BGSKeyword* apKeyword)
{
    MemoryContextScope context(47);
    return children.Add(new KeywordStringSearchNode(apKeyword));
}
}
}   // namespace f4m_140831af0
