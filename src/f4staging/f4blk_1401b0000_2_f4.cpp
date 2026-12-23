// src/f4staging/f4blk_1401b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401b2410
namespace f4m_1401b2410 {
// src: PC_PDB_2019 0x1401b2410
// Shared/misc/BGSKeywordFunc.cpp: BSConnectPoint::ChildOrigin::`vector deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject
{
};

class NiNode : public NiObject
{
};

class NiExtraData : public NiObject
{
public:
    virtual ~NiExtraData();

    const char* m_kName;
};

namespace BSConnectPoint
{
class ChildOrigin : public NiExtraData
{
public:
    virtual ~ChildOrigin()
    {
        // A weak origin does not hold a reference.
        NiNode* pNode = pOrigin;
        if (!WeakOrigin && pNode)
            pNode->DecRefCount();
    }

    bool WeakOrigin;
    NiNode* pOrigin;
    unsigned int uiID;
    unsigned char cIndex;
    bool bKeptBones;
};
}

void* FUN_1401b2410(BSConnectPoint::ChildOrigin* pOrigin, unsigned int uiFlags)
{
    pOrigin->BSConnectPoint::ChildOrigin::~ChildOrigin();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pOrigin, false);
    return pOrigin;
}
}   // namespace f4m_1401b2410
