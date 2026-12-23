// src/f4staging/f4blk_141580000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1415830c0
namespace f4m_1415830c0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& n);
};

unsigned short* FUN_1415830c0(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut + reqNumInOut;
    void* result = object->unknown018(n);
    reqNumInOut = n / 2;
    return (unsigned short*)result;
}
}   // namespace f4m_1415830c0

// @f4 0x141583100
namespace f4m_141583100 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkcdStaticMeshTreeCommonConfig;
struct hknpCompressedMeshShapeTreeDataRun;

struct hkcdStaticMeshTree
{
    uint8_t unknown000[0x30];
};

struct RootToSectionData
{
    uint8_t unknown000[0x18];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

RootToSectionData* FUN_141583100(hkMemoryAllocator* object, uint32_t& value)
{
    int bytes = (int)(value * 0x830);
    void* memory = object->unknown018(bytes);
    value = bytes / 0x830;
    return static_cast<RootToSectionData*>(memory);
}
}   // namespace f4m_141583100

// @f4 0x141583150
namespace f4m_141583150 {
struct Object_141583150 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(uint32_t* size);
};

void* FUN_141583150(Object_141583150* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->unk18(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141583150
