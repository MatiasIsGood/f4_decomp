// src/f4staging/f4blk_1400d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1400d6aa0
namespace f4m_1400d6aa0 {
// src: PC_PDB_2019 0x1400d6aa0
// Shared/ExtraData/ExtraDataObjects.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void FUN_141b10fc0(BSTArrayBase* pBase);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocalFlag;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() { return (uiCapacityAndLocalFlag & 0x80000000) ? static_cast<void*>(acLocal) : pHeap; }

    union
    {
        void* pHeap;
        char acLocal[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer())
        {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class TESObjectREFR;
class BGSKeyword;

// src: modding community (CommonLibF4 field names)
class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cType;
};

class ExtraLinkedRefChildren : public BSExtraData
{
public:
    struct LinkedRefChild
    {
        unsigned int hChild;     // ObjectRefHandle
        BGSKeyword* pKeyword;
    };

    virtual ~ExtraLinkedRefChildren() {}

    BSTSmallArray<LinkedRefChild, 1> LinkedChildrenA;
};

// ExtraLinkedRefChildren::`scalar deleting destructor'
void* FUN_1400d6aa0(ExtraLinkedRefChildren* p, unsigned int uiFlags)
{
    p->ExtraLinkedRefChildren::~ExtraLinkedRefChildren();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_1400d6aa0
