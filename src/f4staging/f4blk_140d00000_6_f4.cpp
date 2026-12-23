// src/f4staging/f4blk_140d00000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140d06c40
namespace f4m_140d06c40 {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// The engine's heap; it lives in a static buffer and is set up on first use.
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

// Takes a block from the engine's heap.
inline void* BSMalloc(size_t auiSize)
{
    return MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
}

// Switches the thread's allocation context for as long as it lives.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : m_uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = m_uiSaved; }

    uint32_t m_uiSaved;
};

// Reads a saved game from a memory buffer.
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();

    template <class T>
    void LoadData(T& arData)
    {
        arData = *reinterpret_cast<const T*>(m_pBuffer + m_uiPosition);
        m_uiPosition += sizeof(T);
    }

    void LoadData(void* apData, unsigned auiSize)
    {
        memcpy(apData, m_pBuffer + m_uiPosition, auiSize);
        m_uiPosition += auiSize;
    }

    char* LoadStringA(char* apString);

    char* m_pBuffer;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t m_uiPosition;
};

// src: PC_PDB_2019 0x140d06c40
char* BGSLoadGameBuffer::LoadStringA(char* apString)
{
    unsigned short usLength;
    LoadData(&usLength, sizeof(usLength));
    if (usLength != 0) {
        MemoryContextScope kScope(0x58);
        if (!apString) {
            apString = static_cast<char*>(BSMalloc(usLength + 1));
        }
        LoadData(apString, usLength);
        apString[usLength] = 0;
    } else if (apString) {
        *apString = 0;
    }
    return apString;
}
}   // namespace f4m_140d06c40
