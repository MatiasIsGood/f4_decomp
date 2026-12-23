// src/f4staging/f4blk_142500000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14250ee60
namespace f4m_14250ee60 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* ptr, bool aligned);
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSNavmeshBounds
{
public:
    uint64_t data[6];
};

class BSCompressedNavmeshBounds
{
public:
    BSCompressedNavmeshBounds();
    ~BSCompressedNavmeshBounds();
    void FromBSNavmeshBounds(const BSNavmeshBounds& bounds);

    uint64_t data[6];
};

class BSNavmeshInfo
{
public:
    void SetBounds(BSNavmeshBounds* bounds);

private:
    uint64_t field00, field08, field10, field18, field20, field28, field30, field38, field40;
    BSCompressedNavmeshBounds* compressedBounds; // +0x48
    uint64_t field50;
    uint16_t field58;
    uint8_t flags; // +0x5a
};

// src: PC_PDB_2019 0x14250ee60
void BSNavmeshInfo::SetBounds(BSNavmeshBounds* bounds)
{
    BSCompressedNavmeshBounds* oldBounds = compressedBounds;
    BSNavmeshBounds* newBounds = bounds;
    if (oldBounds)
    {
        oldBounds->~BSCompressedNavmeshBounds();
        MemoryManager::GetSingleton().Deallocate(oldBounds, false);
    }
    if (newBounds)
    {
        void* mem = MemoryManager::GetSingleton().Allocate(0x30, 0, false);
        BSCompressedNavmeshBounds* p = new (mem) BSCompressedNavmeshBounds;
        compressedBounds = p;
        p->FromBSNavmeshBounds(*newBounds);
        flags |= 0x20;
    }
    else
    {
        compressedBounds = 0;
        flags &= ~0x20;
    }
}
}   // namespace f4m_14250ee60
