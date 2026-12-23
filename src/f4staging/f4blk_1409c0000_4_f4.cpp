// src/f4staging/f4blk_1409c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1409c4890
namespace f4m_1409c4890 {
extern char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;  // uiinitFence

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
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

namespace BSStringPool { struct Entry; }

class BSFixedString
{
public:
    BSFixedString();

private:
    BSStringPool::Entry* pData;
};

namespace
{
    struct NMFM_InternalInstanceData
    {
        NMFM_InternalInstanceData* next;
        uint64_t uiUnknown08; // meaning unknown
        uint32_t* channelValues;
        BSFixedString* channelNames;
        uint64_t uiUnknown20; // meaning unknown
        int32_t uiUnknown28; // meaning unknown
        uint16_t uiUnknown2C; // meaning unknown
        unsigned int numChannels;

        NMFM_InternalInstanceData()
            : next(0), uiUnknown08(0), uiUnknown20(0), uiUnknown28(-1), uiUnknown2C(0)
        {}

    };
}

extern BSSpinLock DAT_145a5f438;                   // ProtectInternalDataLock
extern NMFM_InternalInstanceData* DAT_145a5e418;   // pFreeList
extern NMFM_InternalInstanceData* DAT_145a5e410;   // pUpdateList

namespace
{
// src: PC_PDB_2019 0x1409c4890
NMFM_InternalInstanceData* RetrieveInternalHandle(unsigned int auiNumChannels)
{
    BSAutoLock<BSSpinLock> guard(DAT_145a5f438);
    NMFM_InternalInstanceData* entry;
    if (auiNumChannels <= 6 && DAT_145a5e418)
    {
        entry = DAT_145a5e418;
        DAT_145a5e418 = entry->next;
        entry->numChannels = auiNumChannels;
        memset(entry->channelValues, 0, auiNumChannels * sizeof(*entry->channelValues));
    }
    else
    {
        MemoryManager& manager = MemoryManager::GetSingleton();
        size_t size = sizeof(*entry) + auiNumChannels * (sizeof(uint32_t) + sizeof(BSFixedString));
        entry = new (manager.Allocate(size, 0, false)) NMFM_InternalInstanceData;
        if (entry)
        {
            entry->numChannels = auiNumChannels;
            entry->channelValues = reinterpret_cast<uint32_t*>(entry + 1);
            memset(entry->channelValues, 0, auiNumChannels * sizeof(*entry->channelValues));
            entry->channelNames = reinterpret_cast<BSFixedString*>(entry->channelValues + entry->numChannels);
            for (unsigned int i = 0; i < entry->numChannels; ++i)
                new (entry->channelNames + i) BSFixedString;
        }
    }
    entry->next = DAT_145a5e410;
    DAT_145a5e410 = entry;
    return entry;
}
}
}   // namespace f4m_1409c4890
