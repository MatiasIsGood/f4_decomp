#include "f4_common.h"

// src: PC_PDB_2019 0x140e788b0

extern "C" char DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;

class HitData;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);

public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return (MemoryManager*)&DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiFlags, bool abAligned);
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
}

class HitData {
public:
    HitData(HitData const& arOther);

private:
    void Copy(HitData const& arOther);
    friend class AIProcess;

    char m_data[224];
};

class MiddleHighProcessData {
public:
    char m_pad0[0x228];
    HitData* pLastHitData;
};

class AIProcess {
public:
    void SetLastHitData(HitData const& arData);

private:
    char m_pad0[8];
    MiddleHighProcessData* pMiddleHigh;
};

void AIProcess::SetLastHitData(HitData const& arData)
{
    if (!pMiddleHigh)
        return;

    if (!pMiddleHigh->pLastHitData)
    {
        pMiddleHigh->pLastHitData = new HitData(arData);
    }
    else
    {
        pMiddleHigh->pLastHitData->Copy(arData);
    }
}


