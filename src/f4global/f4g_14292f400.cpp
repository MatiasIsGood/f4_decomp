#include "f4_common.h"
#include <string>

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > Str;

template <class T> class FR2MatrixVTC { char storage[32]; };

class FutBinaryFileC {
public:
    FutBinaryFileC(const Str&);
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const Str&);
private:
    char m_data[72];
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void Deallocate(void*, bool);
    friend void operator delete(void*) throw();
};

inline void operator delete(void* p) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
}

extern "C" void FUN_141b0f450(char*, unsigned int*);
extern "C" void FUN_141b0f2e0(char*, void*, bool);
extern "C" bool FUN_142931720(void*, unsigned int&, unsigned int&, unsigned int&, unsigned int&,
    FR2MatrixVTC<float>&, FR2MatrixVTC<float>&, FR2MatrixVTC<float>&, FR2MatrixVTC<float>&);

// src: PC_PDB_2019 0x14292f400
bool fanReadFgFile(const Str& fname, unsigned int& egmKey, unsigned int& egtKey, FR2MatrixVTC<float> (* const coord)[2])
{
    FutBinaryFileC bfile(Str("FRFG0001"));
    bool result;
    if (!bfile.openForRead(fname)) {
        result = false;
    } else {
        unsigned int dum1;
        unsigned int dum2;
        result = FUN_142931720(&bfile, egmKey, egtKey, dum1, dum2,
            coord[0][0], coord[0][1], coord[1][0], coord[1][1]);
    }
    return result;
}
