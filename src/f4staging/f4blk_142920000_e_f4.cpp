// src/f4staging/f4blk_142920000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdio.h>
#include <sstream>

// @f4 0x14292e470
namespace f4m_14292e470 {
// src: PC_PDB_2019 0x14292e470
// FutBinaryFileC::openForOverwrite -- reopen the file, discarding its previous contents.

extern char DAT_142df65c4[];

enum FutErrorCodeE {
    FutErrorNone = 0,
    FutErrorOpenFailed = 5
};

void futSetLastError(FutErrorCodeE a_code, std::string a_message);

static std::string duplicateName(const std::string& a_fname)
{
    std::string copy;
    copy.assign(a_fname);
    return copy;
}

class FutBinaryFileC {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual bool writeHeader(const char* a_data, unsigned int a_length, int a_flag);
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void close();
    virtual bool openForOverwrite(const std::string& a_fname);

private:
    std::string m_fname;
    std::string fileId;
    FILE* fptr;
};

bool FutBinaryFileC::openForOverwrite(const std::string& a_fname)
{
    close();

    fptr = fopen(a_fname.c_str(), DAT_142df65c4);
    if (!fptr) {
        futSetLastError(FutErrorOpenFailed, duplicateName(a_fname));
        return false;
    }

    if (!writeHeader(fileId.c_str(), (unsigned int)fileId.size(), 1)) {
        futSetLastError(FutErrorOpenFailed, duplicateName(a_fname));
        close();
        return false;
    }

    if (&m_fname != &a_fname)
        m_fname.assign(a_fname);
    return true;
}
}   // namespace f4m_14292e470
