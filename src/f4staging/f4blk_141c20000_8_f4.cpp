// src/f4staging/f4blk_141c20000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c289d0
namespace f4m_141c289d0 {
// Grows the accumulated-transform array to the new blend array size, keeping the old items.

// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// Base of Gamebryo objects that use the engine heap.  src: Gamebryo
class NiMemObject {
public:
    static void* operator new[](size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete[](void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }
};

// src: PC_PDB_2019 (class name)
class NiBlendInterpolator {
public:
    virtual ~NiBlendInterpolator();

protected:
    // src: PC_PDB_2019 0x141c2ab00
    virtual bool ReallocateArrays();

    uint64_t unk08;
    uint64_t unk10;
    uint8_t flags;          // 18
    uint8_t arraySize;      // 19  src: Gamebryo (m_ucArraySize)
};

// src: RTTI
class NiBlendTransformInterpolator : public NiBlendInterpolator {
};

// src: RTTI
class NiBlendAccumTransformInterpolator : public NiBlendTransformInterpolator {
public:
    // src: PC_PDB_2019 (class name)
    class AccumArrayItem : public NiMemObject {
    public:
        // src: PC_PDB_2019 0x141c26890
        AccumArrayItem();
        // src: PC_PDB_2019 0x141c29720
        AccumArrayItem& operator=(const AccumArrayItem& other);

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
    };

protected:
    virtual bool ReallocateArrays();

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    AccumArrayItem* accumArray;   // 68  src: Gamebryo (m_pkAccumArray)
};

// src: PC_PDB_2019 0x141c289d0
bool NiBlendAccumTransformInterpolator::ReallocateArrays()
{
    uint8_t oldArraySize = arraySize;
    bool reallocated = NiBlendInterpolator::ReallocateArrays();
    if (reallocated) {
        AccumArrayItem* newAccumArray = new AccumArrayItem[arraySize];
        for (uint8_t i = 0; i < oldArraySize; i++) {
            newAccumArray[i] = accumArray[i];
        }
        delete[] accumArray;
        accumArray = newAccumArray;
    }
    return reallocated;
}
}   // namespace f4m_141c289d0
