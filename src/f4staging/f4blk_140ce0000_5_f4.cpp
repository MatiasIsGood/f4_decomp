// src/f4staging/f4blk_140ce0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ce50b0
namespace f4m_140ce50b0 {
class BGSSaveLoadFile;
class BSStorage;
extern "C" void FUN_141b58ea0(BSStorage* storage);  // BSStorage destructor.

class BSStorage {
    const void* storageVtable;
    uint32_t streamBufferSize;
    void* streamBuffer;
    bool ownsStreamBuffer;
public:
    ~BSStorage() { FUN_141b58ea0(this); }
};

class LoadStorageWrapper : public BSStorage {
    BGSSaveLoadFile* file;
    uint32_t startPosition;
public:
    LoadStorageWrapper(BGSSaveLoadFile& file);
};

class BSInputEnableManager {
public:
    bool LoadGame(const BSStorage& storage);
};
class GameVM {
public:
    void LoadGame(const BSStorage& storage);
};

extern "C" BSInputEnableManager* DAT_1458d0780;
extern "C" GameVM* DAT_1458d3308;
extern "C" const char DAT_142d37468[];
void SaveGameWarning(const char* format, ...);

class BGSSaveLoadGlobalData {
public:
    static bool LoadGlobalData(uint32_t type, BGSSaveLoadFile* file);
};

// src: PC_PDB_2019 0x140ce50b0
bool BGSSaveLoadGlobalData::LoadGlobalData(uint32_t type, BGSSaveLoadFile* file) {
    LoadStorageWrapper storage(*file);
    bool loaded = false;
    switch (type) {
    case 9:
        loaded = DAT_1458d0780->LoadGame(storage);
        break;
    case 1001:
        DAT_1458d3308->LoadGame(storage);
        loaded = true;
        break;
    default:
        SaveGameWarning(DAT_142d37468, type);
        break;
    }
    return loaded;
}
}   // namespace f4m_140ce50b0
