// src/f4staging/f4blk_141bb0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bbe2b0
namespace f4m_141bbe2b0 {
// Allocates an array of empty fixed strings on the engine heap.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // Returns the heap, setting it up on first use.  src: reasoned name
    static MemoryManager& Get();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Get()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// A pooled, reference-counted string.  src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    static void* operator new[](size_t size) { return MemoryManager::Get().Allocate(size, 0, false); }
    static void operator delete[](void* block);

    const char* data;
};

BSFixedString* FUN_141bbe2b0(uint32_t count)
{
    return new BSFixedString[count];
}
}   // namespace f4m_141bbe2b0

// @f4 0x141bbea90
namespace f4m_141bbea90 {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arSource);

    void* pData;
};

template <class T>
class NiTNewInterface
{
};

template <class T, class Interface>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();
    void RemoveAll();

    T* m_pBase;                 // 0x08
    unsigned int m_uiMaxSize;   // 0x10
    unsigned int m_uiSize;      // 0x14
    unsigned int m_uiESize;     // 0x18
    unsigned int m_uiGrowBy;    // 0x1c
};

// src: PC_PDB_2019 0x141bbea90
template <class T, class Interface>
void NiTLargeArray<T, Interface>::RemoveAll()
{
    for (unsigned int i = 0; i < m_uiSize; i++)
        m_pBase[i] = BSFixedString((const char*)0);
    m_uiSize = 0;
    m_uiESize = 0;
}

template void NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >::RemoveAll();
}   // namespace f4m_141bbea90
