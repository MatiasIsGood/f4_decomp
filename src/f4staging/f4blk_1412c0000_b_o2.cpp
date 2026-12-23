// src/f4staging/f4blk_1412c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1412cbbf0
namespace f4m_1412cbbf0 {
struct BSString_1412cbbf0 {
    char buf[0x40];
    char* data;
    uint32_t size;
    uint32_t cap;
};

struct Functor_1412cbbf0 {
    void* vft;
    void** pArg;
    uint64_t f10;
};

struct Args_1412cbbf0 {
    BSString_1412cbbf0* str;
    uint64_t a3;
    uint64_t a4;
    void* a5;
};

extern "C" {
extern void* DAT_142d8e0e0;
extern void* DAT_142d8e120;
void __fastcall FUN_140a18c60(BSString_1412cbbf0* s, void* fmt, void* a2);
void __fastcall FUN_14270a120(Functor_1412cbbf0* fn);
void __fastcall FUN_141b41ca0(uint64_t* s);
void __fastcall FUN_14270a8f0(void* a5, Functor_1412cbbf0* fn, uint32_t z);
void __fastcall FUN_141b41e60(uint64_t* s);
void __fastcall FUN_14270a140(Functor_1412cbbf0* fn);
void __fastcall FUN_1412cdcf0(void* map, Args_1412cbbf0* args);
}

class AnimCallbackMgr_1412cbbf0 {
public:
    uint32_t f00;
    BSSpinLock lock;
    uint32_t f0c;
    uint64_t f10;
    uint64_t map[4];

    void __fastcall DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5);
};

// src: PC_PDB_2019 0x1412cbbf0
void __fastcall AnimCallbackMgr_1412cbbf0::DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5) {
    BSString_1412cbbf0 str;
    str.data = 0;
    str.size = 0;
    FUN_140a18c60(&str, &DAT_142d8e0e0, a2);
    {
        void* argCopy = a2;
        Functor_1412cbbf0 fn;
        FUN_14270a120(&fn);
        fn.vft = &DAT_142d8e120;
        fn.pArg = &argCopy;
        FUN_141b41ca0(&fn.f10);
        FUN_14270a8f0(a5, &fn, 0);
        FUN_141b41e60(&fn.f10);
        FUN_14270a140(&fn);
    }
    BSAutoLock<BSSpinLock> guard(lock);
    Args_1412cbbf0 args;
    args.str = &str;
    args.a3 = a3;
    args.a4 = a4;
    args.a5 = a5;
    FUN_1412cdcf0(map, &args);
}
}   // namespace f4m_1412cbbf0
