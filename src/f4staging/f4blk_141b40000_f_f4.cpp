// src/f4staging/f4blk_141b40000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <string.h>
#include <new>

// @f4 0x141b4f7d0
namespace f4m_141b4f7d0 {
// Adds a search path to the file finder, with a trailing backslash added when it lacks one.

// Files the thread's allocations under one memory context for the life of the object.
class ScopedMemoryContext_
{
public:
    explicit ScopedMemoryContext_(uint32_t auiContext) : uiOldContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext_() { DAT_146a8c9c0 = uiOldContext; }

    uint32_t uiOldContext;
};

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(data)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

class FileFinder
{
public:
    void _AddPath(const char* apPath);

    BSTArray<const char*> PathA;
};

// src: PC_PDB_2019 0x141b4f7d0
void FileFinder::_AddPath(const char* apPath)
{
    ScopedMemoryContext_ context(9);
    if (!apPath)
        return;

    size_t uiLength = strlen(apPath);
    bool bAddSlash = apPath[uiLength - 1] != '\\';
    size_t uiSize = strlen(apPath) + (bAddSlash ? 2 : 1);
    char* pPath = static_cast<char*>(MemoryManager::GetSingleton().Allocate(uiSize, 0, false));
    strcpy_s(pPath, uiSize, apPath);
    if (bAddSlash)
    {
        pPath[uiLength] = '\\';
        pPath[uiLength + 1] = '\0';
    }
    PathA.Add(pPath);
}
}   // namespace f4m_141b4f7d0
