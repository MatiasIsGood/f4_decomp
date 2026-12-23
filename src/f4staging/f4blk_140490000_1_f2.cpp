// src/f4staging/f4blk_140490000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140491780
namespace f4m_140491780 {
// src: PC_PDB_2019 0x140491780

extern unsigned int _tls_index;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct TESFile;
struct TESWorldSpace;

struct OFFSET_DATA
{
    uint8_t pad[0x10];
    uint64_t minCoords;
    uint64_t maxCoords;
};

struct ShortPoint
{
    float x;
    float y;
};

struct TESWorldSpace
{
    uint8_t pad[0x1d8];
    float minX;
    float minY;
    float maxX;
    float maxY;
    uint8_t rest[0x250];

    bool LoadPartial(TESFile* apFile);
};

extern "C" int FUN_1401316e0(TESFile* file);
extern "C" bool FUN_140131730(TESFile* file);
extern "C" bool FUN_1401317f0(TESFile* file, void* data, unsigned int size);
extern "C" bool FUN_140131f50(const unsigned int* flags);
extern "C" OFFSET_DATA* FUN_1404982b0(TESWorldSpace* self, TESFile* file);


inline float Lower2(float a, float b) { return (b >= a) ? b : a; }

inline float Upper2(float a, float b) { return (b <= a) ? b : a; }

struct MemoryContext
{
    uint32_t saved;
    MemoryContext() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x68; }
    ~MemoryContext() { DAT_146a8c9c0 = saved; }
};

bool TESWorldSpace::LoadPartial(TESFile* apFile)
{
    MemoryContext context;

    int chunk = FUN_1401316e0(apFile);
    if (!chunk)
        return true;

    for (;;)
    {
        switch (chunk)
        {
        case 0x394d414e:
            ShortPoint highPoint;
            FUN_1401317f0(apFile, &highPoint, 8);
            maxX = (maxX > highPoint.x) ? maxX : highPoint.x;
            maxY = (maxY > highPoint.y) ? maxY : highPoint.y;
            if (FUN_140131f50((const unsigned int*)apFile))
            {
                OFFSET_DATA* data = FUN_1404982b0(this, apFile);
                data->maxCoords = *(uint64_t*)&highPoint;
            }
            break;
        case 0x304d414e:
            ShortPoint lowPoint;
            FUN_1401317f0(apFile, &lowPoint, 8);
            minX = (minX < lowPoint.x) ? minX : lowPoint.x;
            minY = (minY < lowPoint.y) ? minY : lowPoint.y;
            if (FUN_140131f50((const unsigned int*)apFile))
            {
                OFFSET_DATA* data = FUN_1404982b0(this, apFile);
                data->minCoords = *(uint64_t*)&lowPoint;
            }
            break;
        }

        if (!FUN_140131730(apFile))
            break;
        chunk = FUN_1401316e0(apFile);
        if (!chunk)
            break;
    }

    return true;
}
}   // namespace f4m_140491780
