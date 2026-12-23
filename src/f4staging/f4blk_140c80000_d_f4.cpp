// src/f4staging/f4blk_140c80000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140c8dcc0
namespace f4m_140c8dcc0 {
class BGSSoundCategorySnapshot;

namespace BSTArrayInternal {
    void SwapElements(void* first, void* second, void* scratch, unsigned int itemSize);
}

struct SnapshotEntry {
    const BGSSoundCategorySnapshot* snapshot;
    float transitionSeconds;
};

class SnapshotEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SnapshotEntry& operator[](unsigned int index) {
        return static_cast<SnapshotEntry*>(data)[index];
    }

    unsigned int FUN_140c9c680(unsigned int index);

    void Remove(unsigned int index) {
        if (index == size - 1) {
            --size;
        } else {
            SnapshotEntry scratch;
            BSTArrayInternal::SwapElements(&(*this)[index], &(*this)[size - 1], &scratch, sizeof(scratch));
            --size;
            FUN_140c9c680(index);
        }
    }
};

extern BSSpinLock DAT_145a6b3c0;
extern SnapshotEntryArray DAT_145a6b3c8;

namespace TESAudio {
    // src: PC_PDB_2019 0x140c8dcc0
    void RemoveCategorySnapshot(const BGSSoundCategorySnapshot* snapshot) {
        BSAutoLock<BSSpinLock> lock(DAT_145a6b3c0);
        for (unsigned int index = 0; index < DAT_145a6b3c8.size; ++index) {
            if (DAT_145a6b3c8[index].snapshot == snapshot) {
                DAT_145a6b3c8.Remove(index);
                index = DAT_145a6b3c8.size;
            }
        }
    }
}
}   // namespace f4m_140c8dcc0
