// src/f4staging/f4blk_1417c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417c16a0
namespace f4m_1417c16a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;
extern "C" void FUN_1416550a0(void* dst, const void* src, int nbytes);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter {
    unsigned char pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkpHingeLimitsData {
public:
    unsigned char pad[0x20];
    unsigned char m_atoms[0x90];

    void* operator new(size_t nbytes) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        return router->m_heap->blockAlloc(static_cast<int>(nbytes));
    }

    hkpHingeLimitsData();
};

template <typename T>
T* hkpConstraintDataUtils_copyAtoms(const T* data);

// src: PC_PDB_2019 0x1417c16a0
template <>
hkpHingeLimitsData* hkpConstraintDataUtils_copyAtoms<hkpHingeLimitsData>(const hkpHingeLimitsData* data) {
    hkpHingeLimitsData* newData = new hkpHingeLimitsData();
    FUN_1416550a0(newData->m_atoms, data->m_atoms, sizeof(newData->m_atoms));
    return newData;
}
}   // namespace f4m_1417c16a0
