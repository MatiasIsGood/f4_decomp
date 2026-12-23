// src/f4staging/f4blk_1405a0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405ac280
namespace f4m_1405ac280 {
extern "C" void FUN_140152bc0(void* form);

struct TESForm_1405ac280 {
    uint8_t pad00[0x10];
    uint32_t formFlags;
};

struct Ctx_1405ac280 {
    int operator()(TESForm_1405ac280* form, bool& remove) const {
        if (!form || ((uint8_t)(form->formFlags >> 3) & 1)) {
            remove = true;
            return 1;
        }
        FUN_140152bc0(form);
        remove = false;
        return 1;
    }
};

struct Array_1405ac280 : public BSTArrayHeapAllocator, public BSTArrayBase {
    TESForm_1405ac280** Data() const { return static_cast<TESForm_1405ac280**>(data); }

    struct Iter {
        TESForm_1405ac280** ptr;
        Iter(TESForm_1405ac280** p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_1405ac280& ctx, bool fastRemove);
};

// Initializes valid non-initialized forms and removes null or already-initialized entries.
// src: PC_PDB_2019 0x1405ac280
void Array_1405ac280::ForEachRemovable(Ctx_1405ac280& ctx, bool fastRemove) {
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
                MoveItems(data, idx, size - count, count, sizeof(TESForm_1405ac280*));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(TESForm_1405ac280*));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_1405ac280
