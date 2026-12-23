#include "f4_common.h"
#define BSTArrayBase RealBSTArrayBase
#include "BSTArray.h"
#undef BSTArrayBase
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"

// src: PC_PDB_2019 0x142935e40

template <class T>
class FR2Vect3TC {
public:
    T x;
    T y;
    T z;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();

    BSSpinLock lock;
    void* data;
    uint32_t capacity;
    uint32_t pad0C;
};

#define BASE_CLS BSTArrayBase
struct BASE_CLS;
void FUN_141b10fc0(BASE_CLS*);

struct BASE_CLS : RealBSTArrayBase {
protected:
    ~BASE_CLS() { FUN_141b10fc0(this); }
};
#undef BASE_CLS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();
};

BSTArray<FR2Vect3TC<float>, BSScrapArrayAllocator>::~BSTArray()
{
    if (data) {
        Deallocate();
        size = 0;
    }
}
