// src/f4staging/f4blk_141ff0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141ffc8a0
namespace f4m_141ffc8a0 {
// hkFindUniquePositionsUtil::setBuffer
// src: PDB 1.10.155 0x141ffc8a0

void FUN_1416dc550(void* self, void* buffer, int sizeInBytes);

// Binds the map constructor at FUN_1416dc550 by address: the real
// hkMapBase constructor has no bound name in the shared symbol map.
class hkMapInit
{
public:
    hkMapInit(void* buffer, int sizeInBytes)
    {
        FUN_1416dc550(this, buffer, sizeInBytes);
    }
};

class hkFindUniquePositionsUtil
{
public:
    void setBuffer(void* buffer, int numVertices);

private:
    hkArray<hkVector4> m_positions;    // 0x00
    hkMap<hkUint64, hkUint64> m_map;   // 0x10
    hkArray<hkUint64> m_hashes;        // 0x20
};

void hkFindUniquePositionsUtil::setBuffer(void* buffer, int numVertices)
{
    char* base = static_cast<char*>(buffer);
    int positionBytes = numVertices * 16;

    m_positions.setDataUserFree(reinterpret_cast<hkVector4*>(base), 0, numVertices);

    hkUint64* hashes = reinterpret_cast<hkUint64*>(base + positionBytes);
    m_hashes.setDataUserFree(hashes, 0, numVertices);

    int mapOffset = positionBytes + ((numVertices * 8 + 15) & ~15);

    hkMap<hkUint64, hkUint64>* map = &m_map;
    if (map)
    {
        new (map) hkMapInit(base + mapOffset,
                            hkMap<hkUint64, hkUint64>::getSizeInBytesFor(numVertices));
    }
}
}   // namespace f4m_141ffc8a0
