// src/f4staging/f4blk_141410000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14141bd70
namespace f4m_14141bd70 {
struct Elem_14141bd70 { uint32_t id; uint32_t pad; };
struct Ctx_14141bd70 {
    uint32_t* target;
    int operator()(const Elem_14141bd70& e, bool& remove) const {
        remove = (e.id == *target);
        return remove ? 0 : 1;
    }
};

struct Array_14141bd70 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_14141bd70* Data() const { return static_cast<Elem_14141bd70*>(data); }

    struct Iter {
        Elem_14141bd70* ptr;
        Iter(Elem_14141bd70* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_14141bd70& ctx, bool fastRemove);
};

// Iterates array entries and removes the first element matching the target identifier.
// src: PC_PDB_2019 0x14141bd70
void Array_14141bd70::ForEachRemovable(Ctx_14141bd70& ctx, bool fastRemove) {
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
                MoveItems(data, idx, size - count, count, sizeof(Elem_14141bd70));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_14141bd70));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_14141bd70
