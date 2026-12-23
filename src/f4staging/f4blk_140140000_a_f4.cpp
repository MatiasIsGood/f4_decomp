// src/f4staging/f4blk_140140000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14014a7c0
namespace f4m_14014a7c0 {
struct Elem_14014a7c0 { void* ptr; uint64_t pad; };
struct Ctx_14014a7c0 {
    int operator()(const Elem_14014a7c0& e, bool& remove) const {
        remove = (e.ptr == 0); return 1;
    }
};

struct Array_14014a7c0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_14014a7c0* Data() const { return static_cast<Elem_14014a7c0*>(data); }

    struct Iter {
        Elem_14014a7c0* ptr;
        Iter(Elem_14014a7c0* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_14014a7c0& ctx, bool fastRemove);
};

// Iterates array entries and removes null pointer elements.
// src: PC_PDB_2019 0x14014a7c0
void Array_14014a7c0::ForEachRemovable(Ctx_14014a7c0& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem_14014a7c0));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_14014a7c0));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_14014a7c0
