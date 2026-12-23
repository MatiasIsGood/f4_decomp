// src/f4staging/f4blk_140e30000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140e34e60
namespace f4m_140e34e60 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t, unsigned int, bool);
    void Deallocate(void*, bool);
};

struct MiddleLowProcessData {
    MiddleLowProcessData() : flags(0) {}

    unsigned int flags;
};

class MiddleHighProcessData {
public:
    MiddleHighProcessData();

private:
    char data[0x4c0];
};

class HighProcessData {
public:
    ~HighProcessData();
};

class CachedValues {
public:
    CachedValues();

private:
    char data[0x60];
};

class AIProcess {
public:
    void MoveToMiddleHigh();

private:
    enum PROCESS_LEVEL { kMiddleHigh = 1 };
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    HighProcessData* high;
    char precedingCachedValues[0x40];
    CachedValues* cachedValues;
    char precedingProcessLevel[0x7f];
    unsigned char processLevel;
};

// src: PC_PDB_2019 0x140e34e60
void AIProcess::MoveToMiddleHigh()
{
    processLevel = kMiddleHigh;
    if (!middleHigh) {
        if (!middleLow) {
            void* storage = MemoryManager::GetSingleton().Allocate(sizeof(MiddleLowProcessData), 0, false);
            middleLow = storage ? ::new (storage) MiddleLowProcessData() : nullptr;
        }
        void* storage = MemoryManager::GetSingleton().Allocate(sizeof(MiddleHighProcessData), 0, false);
        middleHigh = storage ? ::new (storage) MiddleHighProcessData : nullptr;
        if (!cachedValues) {
            void* cacheStorage = MemoryManager::GetSingleton().Allocate(sizeof(CachedValues), 0, false);
            cachedValues = cacheStorage ? ::new (cacheStorage) CachedValues : nullptr;
        }
    } else if (high) {
        HighProcessData* oldHigh = high;
        oldHigh->~HighProcessData();
        MemoryManager::GetSingleton().Deallocate(oldHigh, false);
        high = nullptr;
    }
}
}   // namespace f4m_140e34e60
