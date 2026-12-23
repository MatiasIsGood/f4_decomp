// src/f4staging/f4blk_1400f0000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1400fc380
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1400fc380 {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

extern SettingT<INIPrefSettingCollection> uGridsToLoad;

class TESForm {
public:
    char unknown00[0x14];
    uint32_t formID;
};

class TESObjectCELL : public TESForm {
public:
    char unknown18[0x2c];
    uint8_t cellState;
};

class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell();
};

struct GridCell {
    TESObjectCELL* cell;
};

class GridCellArray {
public:
    GridCell* Get(uint32_t x, uint32_t y) const;

    char unknown00[0x10];
    uint32_t dimension;
};

class TESDataHandler {
public:
    bool IsFormIDCreated(uint32_t formID);
};

extern TESDataHandler* DAT_1458cf080;

class BGSSaveGameBuffer {
public:
    void SaveVariableSizedValue(uint32_t value);
    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveFormID(uint32_t formID, uint32_t flags);

    void SaveDataEndian(const void* data, uint32_t size, uint32_t count, uint32_t flags);

    template <class T>
    void SaveData(const T* data, uint32_t count, uint32_t flags) {
        if (count == 1) {
            T value = *data;
            uint32_t newPosition = position + sizeof(T);
            if (newPosition > capacity) {
                ExpandBuffer(newPosition);
            }
            *reinterpret_cast<T*>(buffer + position) = value;
            position = newPosition;
        } else {
            SaveDataEndian(data, sizeof(T), count, flags);
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

    uint64_t unknown00;
    char* buffer;
    uint32_t capacity;
    uint32_t position;
};

struct TESInteriorState {
    char unknown00[0x58];
    TESObjectCELL* interiorCell;
};

extern TESInteriorState* DAT_145aa4288;

class TESObjectREFR;

namespace {
// Collects the references of the loaded cells for the save.
struct GatherQueuedRefFunctor {
    BSTArray<TESObjectREFR*> refs;  // src: reasoned
};
}

namespace BSContainer {
enum ForEachResult {
    Stop = 0,      // src: reasoned
    Continue = 1,  // src: reasoned
};
}

struct BSTTupleActorCount {
    TESForm* first;
    uint16_t second;
};

class TES {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    char unknown00[0x18];
    GridCellArray* pGridCellA;
    char unknown20[0xb8];
    TESWorldSpace* pWorldSpace;
    BSTArray<BSTTupleActorCount> DeadCount;
};

BSContainer::ForEachResult FUN_140104160(TESObjectCELL* cell, const GatherQueuedRefFunctor& functor);

// src: PC_PDB_2019 0x1400fc380
void TES::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    const BSTArray<BSTTupleActorCount>* deadCount = &DeadCount;
    uint32_t deadCountSize = deadCount ? DeadCount.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(deadCountSize);
    for (uint32_t i = 0; i < deadCountSize; ++i) {
        const BSTTupleActorCount& entry = (*deadCount)[i];
        apSaveGameBuffer->SaveFormID(entry.first, 0);
        apSaveGameBuffer->SaveData(&entry.second, 1, 0);
    }
    uint32_t igridSize = uGridsToLoad.uValue.u;
    apSaveGameBuffer->SaveData(&igridSize, 1, 0);
    for (uint32_t x = 0; x < igridSize; ++x) {
        for (uint32_t y = 0; y < igridSize; ++y) {
            GridCellArray* grid = pGridCellA;
            TESObjectCELL* cell = grid->Get(x, y)->cell;
            apSaveGameBuffer->SaveFormID((cell && DAT_1458cf080->IsFormIDCreated(cell->formID)) ? cell->formID : 0, 0);
        }
    }
    GatherQueuedRefFunctor functor;
    if (DAT_145aa4288->interiorCell) {
        FUN_140104160(DAT_145aa4288->interiorCell, functor);
    } else {
        GridCellArray* grid = pGridCellA;
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (uint32_t x = 0; x < grid->dimension && result == BSContainer::Continue; ++x) {
            for (uint32_t y = 0; y < grid->dimension && result == BSContainer::Continue; ++y) {
                TESObjectCELL* cell = grid->Get(x, y)->cell;
                if (cell && cell->cellState == 8) {
                    result = FUN_140104160(cell, functor);
                }
            }
        }
        if (result == BSContainer::Continue && pWorldSpace) {
            TESObjectCELL* skyCell = pWorldSpace->GetSkyCell();
            if (skyCell && skyCell->cellState == 8) {
                FUN_140104160(skyCell, functor);
            }
        }
    }
    uint32_t refCount = functor.refs.size;
    apSaveGameBuffer->SaveVariableSizedValue(refCount);
    for (uint32_t i = 0; i < refCount; ++i) {
        apSaveGameBuffer->SaveFormID(reinterpret_cast<TESForm*>(functor.refs[i]), 0);
    }
}
}   // namespace f4m_1400fc380
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
