// src/f4staging/f4blk_141a90000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141a98970
namespace f4m_141a98970 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int value) : value(value) {}
    int value;
};

class hkxVertexBuffer
{
public:
    hkxVertexBuffer(hkFinishLoadedObjectFlag flag);
};

class hkxVertexAnimation
{
public:
    hkxVertexAnimation(hkFinishLoadedObjectFlag flag) : vertexBuffer(flag) {}
    virtual void unknown000();
    uint8_t unknown008[0x10];
    hkxVertexBuffer vertexBuffer;
};

void FUN_141a98970(void* object, int finishing)
{
    if (object == nullptr)
        return;
    new (object) hkxVertexAnimation(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace f4m_141a98970
