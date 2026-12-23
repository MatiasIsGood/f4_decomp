// src/f4staging/f4blk_142920000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string>
#include <vector>

// @f4 0x14292f2a0
namespace f4m_14292f2a0 {
extern "C" {
extern const char DAT_142cea648[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void* FUN_1402627d0(void* str, const char* src, unsigned __int64 count);
void FUN_141b0f450(void* cbuffer, void* fence);
void FUN_141b0f2e0(void* cbuffer, void* ptr, bool freeIt);
bool FUN_142931720(void* bfile, unsigned int* egmKey, unsigned int* egtKey,
                   unsigned int* dum1, unsigned int* dum2,
                   void* coordGs, void* coordGa, void* coordTs, void* coordTa);
}

union StringStorage {
    char buf[0x10];
    char* ptr;
};

struct LocalString {
    StringStorage storage;
    size_t len;
    size_t cap;
};

struct FutBinaryFileC {
    char data[0x48];
    FutBinaryFileC(const std::string& fileName);
    virtual bool openForRead(const std::string& fname);
    virtual ~FutBinaryFileC();
};

// src: PDB 1.10.155
template<class T> struct FR2MatrixVTC {
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

// src: PC_PDB_2019 0x14292f2a0
bool fanReadFgFile(std::string const& fname, unsigned int& egmKey, unsigned int& egtKey,
                   FR2MatrixVTC<float>& coordGs, FR2MatrixVTC<float>& coordGa,
                   FR2MatrixVTC<float>& coordTs, FR2MatrixVTC<float>& coordTa)
{
    LocalString fileId;
    fileId.cap = 15;
    fileId.len = 0;
    fileId.storage.buf[0] = 0;

    unsigned int dum1;
    unsigned int dum2;

    FUN_1402627d0(&fileId, DAT_142cea648, 8);
    __nop();
    FutBinaryFileC bfile(reinterpret_cast<const std::string&>(fileId));

    if (fileId.cap >= 0x10) {
        char* oldPtr = fileId.storage.ptr;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldPtr, false);
    }
    fileId.cap = 15;
    fileId.len = 0;
    fileId.storage.buf[0] = 0;

    bool ok;
    if (!bfile.openForRead(fname))
        ok = false;
    else
        ok = FUN_142931720(&bfile, &egmKey, &egtKey, &dum1, &dum2,
                           &coordGs, &coordGa, &coordTs, &coordTa);
    return ok;
}
}   // namespace f4m_14292f2a0
