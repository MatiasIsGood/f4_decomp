#include "f4_common.h"

// Storage of the memory manager singleton and its initialisation state (2 = ready).
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class ScrapHeap
{
public:
    void* Allocate(unsigned __int64 size, unsigned __int64 alignment);
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager& GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace BGSSaveLoadUtilities
{
    template <unsigned int SIZE>
    class ScrapBuffer
    {
    public:
        ScrapBuffer(unsigned int auiSize);

        char InternalBuffer[SIZE];
        char* pBuffer;
    };

    // src: PC_PDB_2019 0x140ce20c0
    template <>
    ScrapBuffer<4096>::ScrapBuffer(unsigned int auiSize)
    {
        if (auiSize > 4096)
            pBuffer = static_cast<char*>(MemoryManager::GetInstance().GetThreadScrapHeap()->Allocate(auiSize, 8));
        else
            pBuffer = InternalBuffer;
    }
}
