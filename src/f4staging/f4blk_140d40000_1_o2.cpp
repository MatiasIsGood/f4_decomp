// src/f4staging/f4blk_140d40000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140d414c0
namespace f4m_140d414c0 {
uint32_t FUN_1403c2110(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d414c0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = FUN_1403c2110(arg1);
    *reinterpret_cast<uint32_t*>(value1) += result2;
    return 1;
}
}   // namespace f4m_140d414c0

// @f4 0x140d41cb0
namespace f4m_140d41cb0 {
// addr: 0x140d41cb0
// src: reasoned from PC_PDB_2019 0x140d41cb0

void FUN_141b10d00(void* self);
void FUN_141b10fc0(void* self);
void FUN_141b10fd0(void* self);
void FUN_141b11250(void* self);
void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
void FUN_141b41e60(void* self);
void FUN_140046610(void* files, bool all);
int FUN_140d41dc0(void* loader, void* name);

struct FileArray_140d41cb0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

void FUN_140d41cb0()
{
    FileArray_140d41cb0 filenameA;
    char loader[8];
    FUN_141b10fd0(&filenameA.alloc);
    FUN_141b10d00(&filenameA.base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&filenameA.alloc);
    FUN_141b10d50(&filenameA.base, &functor, 32, 8);
    FUN_140046610(&filenameA, true);
    char* data = static_cast<char*>(filenameA.alloc.data);
    uint32_t n = filenameA.base.size;
    char* it = n == 0 ? 0 : data;
    char* end = n == 0 ? 0 : data + (size_t)n * 8;
    for (; it != end; it += 8) {
        if (FUN_140d41dc0(loader, it) != 1)
            break;
    }
    data = static_cast<char*>(filenameA.alloc.data);
    if (data) {
        n = filenameA.base.size;
        if (n) {
            for (size_t left = n; left != 0; --left) {
                FUN_141b41e60(data);
                data += 8;
            }
        }
        filenameA.alloc.Deallocate();
        filenameA.base.size = 0;
    }
    FUN_141b10fc0(&filenameA.base);
    FUN_141b11250(&filenameA.alloc);
}
}   // namespace f4m_140d41cb0
