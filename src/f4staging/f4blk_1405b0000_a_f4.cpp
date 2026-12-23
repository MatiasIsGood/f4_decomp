// src/f4staging/f4blk_1405b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1405ba2e0
namespace f4m_1405ba2e0 {
class TESNPC;
class TESRace;
class ScrapHeap;
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    void Deallocate(void*, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned* initializationState);
};

struct BSTScatterTableDefaultKVStorage;

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits;

template <class Traits>
struct BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();

private:
    unsigned char unmodeledScatterState[0x28];
};

typedef BSTScatterTableDefaultKVStorage FacePresetStorage;
typedef BSTScatterTableEntry<unsigned, float, FacePresetStorage> FacePresetEntry;
typedef BSTScatterTableTraits<unsigned, float, FacePresetStorage, BSTScatterTableDefaultHashPolicy<unsigned>,
                              BSTScatterTableHeapAllocator<FacePresetEntry>, 8> FacePresetTraits;

struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

private:
    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned bytes) const;
};

class BGSCharacterMorph {
public:
    struct Group;
};

template <class Key, class Value, class Entry, class Allocator, unsigned NodeSize, unsigned Flags>
class BSTBTreePolicy : private Allocator {
    enum { kEntriesPerNode = 6 };

public:
    BSTBTreePolicy() : entriesUsed(0), capacity(kEntriesPerNode), root(nullptr), freeNodes(nullptr) {
        Node* node = new (this->Allocate(NodeSize)) Node;
        node->size = 0;
        node->children[0] = nullptr;
        root = node;
    }
    ~BSTBTreePolicy();

private:
    struct Node {
        Entry entries[kEntriesPerNode];
        Node* children[kEntriesPerNode + 1];
        unsigned size;
    };

    unsigned entriesUsed;
    unsigned capacity;
    Node* root;
    Node* freeNodes;
};

template <class T>
class BSTScrapSet {
public:
    struct Entry {
        T value;
    };

private:
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> tree;
};

typedef BSTScrapSet<const BGSCharacterMorph::Group*> UsedMorphGroups;

enum SEX : int;

class BitFlags32 {
public:
    bool Test(unsigned bit) const { return (static_cast<unsigned char>(bits >> bit) & 1u) != 0; }

private:
    unsigned bits;
};

class TESRace {
public:
    unsigned char unmodeledRaceData[0x1a0];
    enum { kFaceGenHeadBit = 1 };
    BitFlags32 raceFlags;
};

struct ReplaceFacePresetsVisitor {
    TESRace** race;
    SEX* sex;
    bool* useDefaultPresets;
    UsedMorphGroups* usedGroups;
    TESNPC* actor;
};

struct Table_1405c4d10 : BSTScatterTableBase<FacePresetTraits> {
    // The table traversal takes the visitor state as an opaque pointer.
    void ForEachRemovable(void* visitor);
    void ForEachRemovable(TESNPC* actor, TESRace*& race, SEX& sex, bool& useDefaultPresets,
                         UsedMorphGroups& usedGroups);
};

struct FacePresetData {
    unsigned char unmodeledMorphData[8];
    Table_1405c4d10 presets;

    static void operator delete(void* data) { MemoryManager::GetSingleton().Deallocate(data, false); }
};

inline void Table_1405c4d10::ForEachRemovable(TESNPC* actor, TESRace*& race, SEX& sex, bool& useDefaultPresets,
                                           UsedMorphGroups& usedGroups) {
    ReplaceFacePresetsVisitor visitor = {&race, &sex, &useDefaultPresets, &usedGroups, actor};
    ForEachRemovable(&visitor);
}

class TESNPC {
public:
    SEX GetSex();
    void ReplaceInvalidFacePresets(bool useDefaultPresets);

private:
    unsigned char unmodeledActorData[0x1b8];
    TESRace* race;
    unsigned char unmodeledCustomizationData[0x138];
    FacePresetData* facePresetData;
};

// src: PC_PDB_2019 0x1405ba2e0
void TESNPC::ReplaceInvalidFacePresets(bool useDefaultPresets) {
    if (!facePresetData) {
        return;
    }

    TESRace* currentRace = race;
    if (!currentRace) {
        return;
    }

    if (currentRace->raceFlags.Test(TESRace::kFaceGenHeadBit)) {
        SEX sex = GetSex();
        UsedMorphGroups usedGroups;
        facePresetData->presets.ForEachRemovable(this, currentRace, sex, useDefaultPresets, usedGroups);
        return;
    }

    delete facePresetData;
    facePresetData = nullptr;
}
}   // namespace f4m_1405ba2e0
