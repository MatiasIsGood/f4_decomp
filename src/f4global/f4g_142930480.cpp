#include "f4_common.h"

extern char DAT_1438cc980[];      // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The engine's global operator delete (header inline, routes every free through the MemoryManager).
inline void operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

#include <string>
#include <vector>

template <class T>
class FR2MatrixVTC {
public:
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

class FutBinaryFileC {
public:
    FutBinaryFileC(const std::string& magic);
    virtual ~FutBinaryFileC();
    virtual bool openForOverwrite(const std::string& fname);

    char pad08[0x50 - 0x08];
};

bool FUN_142931ba0(FutBinaryFileC& bfile, unsigned int egmKey, unsigned int egtKey, unsigned int a4, unsigned int a5,
                   const FR2MatrixVTC<float>& coordGs, const FR2MatrixVTC<float>& coordGa,
                   const FR2MatrixVTC<float>& coordTs, const FR2MatrixVTC<float>& coordTa);   // writeCoordData

// src: PC_PDB_2019 0x142930480
bool fanWriteFgFile(const std::string& fname, unsigned int egmKey, unsigned int egtKey,
                    const FR2MatrixVTC<float>& coordGs, const FR2MatrixVTC<float>& coordGa,
                    const FR2MatrixVTC<float>& coordTs, const FR2MatrixVTC<float>& coordTa)
{
    FutBinaryFileC bfile(std::string("FRFG0001"));
    if (!bfile.openForOverwrite(fname))
        return false;
    return FUN_142931ba0(bfile, egmKey, egtKey, 0, 0, coordGs, coordGa, coordTs, coordTa);
}
