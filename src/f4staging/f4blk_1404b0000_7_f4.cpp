// src/f4staging/f4blk_1404b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1404b7010
namespace f4m_1404b7010 {
struct Ctx_1404b7010 {
    int operator()(void* const& e, bool& remove) const {
        remove = (e == 0); return 1;
    }
};

struct Array_1404b7010 : public BSTArrayHeapAllocator, public BSTArrayBase {
    void** Data() const { return static_cast<void**>(data); }

    struct Iter {
        void** ptr;
        Iter(void** p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_1404b7010& ctx, bool fastRemove);
};

// Iterates array entries and removes null pointer elements.
// src: PC_PDB_2019 0x1404b7010
void Array_1404b7010::ForEachRemovable(Ctx_1404b7010& ctx, bool fastRemove) {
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
                MoveItems(data, idx, size - count, count, sizeof(void*));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(void*));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_1404b7010
