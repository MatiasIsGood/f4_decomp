// src/f4staging/f4blk_1411e0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1411e8b80
namespace f4m_1411e8b80 {
struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct NavmeshPtr_1411e8b80 {
    BSNavmesh* pPtr;

    ~NavmeshPtr_1411e8b80() {
        BSNavmesh* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                delete p;
            }
        }
    }
};

struct Array_1411e8b80;

extern "C" {
uint32_t FUN_1411ea1c0(const Array_1411e8b80* arr, const NavmeshPtr_1411e8b80* val);
void FUN_1411ebde0(Array_1411e8b80* arr, uint32_t idx, uint32_t count);
}

struct Ctx_1411e8b80 {
    const Array_1411e8b80* other;
};

struct Iter_1411e8b80 {
    NavmeshPtr_1411e8b80* ptr;
    Iter_1411e8b80() : ptr(0) {}
    Iter_1411e8b80(NavmeshPtr_1411e8b80* p) : ptr(p) {}
};

struct EndIter_1411e8b80 {
    NavmeshPtr_1411e8b80* ptr;
    EndIter_1411e8b80(NavmeshPtr_1411e8b80* p) : ptr(p) {}
    ~EndIter_1411e8b80() {}
};

struct Array_1411e8b80 : public BSScrapArrayAllocator, public BSTArrayBase {
    NavmeshPtr_1411e8b80* Data() const { return static_cast<NavmeshPtr_1411e8b80*>(data); }

    Iter_1411e8b80 Begin() const {
        if (size == 0) {
            return Iter_1411e8b80(0);
        }
        return Iter_1411e8b80(Data());
    }

    EndIter_1411e8b80 End(uint32_t sz) const {
        return EndIter_1411e8b80(!sz ? 0 : (Data() + sz));
    }

    Iter_1411e8b80 RemoveFastAt(Iter_1411e8b80 it, uint32_t curSize) {
        uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
        uint32_t count = 1;
        uint32_t remain = curSize - idx - 1;
        if (remain < count) {
            count = remain;
        }
        Data()[idx].~NavmeshPtr_1411e8b80();
        MoveItems(data, idx, size - count, count, sizeof(NavmeshPtr_1411e8b80));
        if (--size == 0) {
            return Iter_1411e8b80(0);
        }
        return Iter_1411e8b80(Data() + idx);
    }

    Iter_1411e8b80 RemoveOrderedAt(Iter_1411e8b80 it) {
        uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
        FUN_1411ebde0(this, idx, 1);
        if (size == 0) {
            return Iter_1411e8b80(0);
        }
        return Iter_1411e8b80(Data() + idx);
    }

    void FUN_1411e8b80(Ctx_1411e8b80* ctx, bool fastRemove);
};

// Iterates navmesh smart pointers and removes entries absent from the sorted target array.
// src: PC_PDB_2019 0x1411e8b80
void Array_1411e8b80::FUN_1411e8b80(Ctx_1411e8b80* ctx, bool fastRemove) {
    Iter_1411e8b80 it = Begin();
    int result = 1;
    uint32_t curSize;
    while (it.ptr != End(curSize = size).ptr && result == 1) {
        Iter_1411e8b80& ref = it;
        if (FUN_1411ea1c0(ctx->other, ref.ptr) == 0xFFFFFFFFu) {
            if (fastRemove) {
                it = RemoveFastAt(ref, curSize);
            } else {
                it = RemoveOrderedAt(ref);
            }
        } else {
            ++ref.ptr;
        }
    }
}
}   // namespace f4m_1411e8b80
