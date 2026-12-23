// src/f4staging/f4blk_140cd0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140cdb990
namespace f4m_140cdb990 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct SaveArray {
    SaveArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the save game's maps (0xDEADBEEF).  src: reasoned
extern uint32_t DAT_1437898b0;
extern uint32_t DAT_1436cdad4;

// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};
// The save game's form ID maps.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadFormIDMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadFormIDMap();
    ~BGSSaveLoadFormIDMap();
    void* data00;
    uint8_t pad08[0x60];
};
// The references a save game holds.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadReferencesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadReferencesMap();
    ~BGSSaveLoadReferencesMap();
    void* data00;
    uint8_t pad08[0x90];
};
// The forms to rebuild from every file.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSReconstructFormsInAllFilesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSReconstructFormsInAllFilesMap();
    ~BGSReconstructFormsInAllFilesMap();
    void* data00;
    uint8_t pad08[0x78];
};
// The queued sub-buffers of a save.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadQueuedSubBufferMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadQueuedSubBufferMap();
    ~BGSSaveLoadQueuedSubBufferMap();
    void* data00;
    uint8_t pad08[0x88];
};
// The save game's history.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadHistory {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadHistory();
    ~BGSSaveLoadHistory();
    void* data00;
    uint8_t pad08[0x10];
};
// The changed forms of a save game.  src: PC_PDB_2019 (class name)
class BGSSaveLoadChangesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadChangesMap();
    ~BGSSaveLoadChangesMap();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    void* data00;
    uint8_t pad08[0x30];
};

// The files a save game was made with: full and small (light) files.  src: PC_PDB_2019 (class name); layout src:
// modding community (CommonLibF4)
struct TESFileCollection {
    SaveArray files;        // +00
    SaveArray smallFiles;   // +18
};

class BGSLoadFormData;
// A save game being written or read.  src: PC_PDB_2019 (class name and layout)
class BGSSaveLoadGame {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadGame();

    TESFileCollection SavedFiles;                                  // +000
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;                      // +030
    BSTHashMap<&DAT_1437898b0> QueuedInitPackageLocationsActorMap; // +098  (uint32_t to an actor handle)
    SaveArray QueuedMoveToEditorLocationArray;                     // +0C8  (of reference handles)
    BGSSaveLoadReferencesMap ReferencesMap;                        // +0E0
    BSTHashMap<&DAT_1436cdad4> ChangedFormIDMap;                   // +178  (uint32_t to uint32_t)
    BGSReconstructFormsInAllFilesMap ReconstructForms;             // +1A8
    BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;             // +228
    BGSSaveLoadFormIDMap FormIDMap;                                // +2B8
    BGSSaveLoadHistory History;                                    // +320
    SaveArray FormDataArray;                                       // +338  (of BGSLoadFormData pointers)
    BGSSaveLoadChangesMap* pChangesMap;                            // +350
    BGSSaveLoadChangesMap* pOldChangesMap;                         // +358
    uint32_t iGlobalFlags;                                         // +360
    uint8_t cCurrentMinorVersion;                                  // +364
    BSFixedString SavedGameVersion;                                // +368
};

// Builds an empty save game and its changed-forms map.
// src: PC_PDB_2019 0x140cdb990
BGSSaveLoadGame::BGSSaveLoadGame() : pOldChangesMap(0), iGlobalFlags(0), cCurrentMinorVersion(0xff)
{
    iGlobalFlags |= 1;
    pChangesMap = new BGSSaveLoadChangesMap;
}
}   // namespace f4m_140cdb990
