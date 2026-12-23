// src/f4staging/f4blk_140490000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140493070
namespace f4m_140493070 {
class TESWorldSpace;

// The terrain and LOD manager of a world space.  src: PC_PDB_2019 (size 0x100)
class BGSTerrainManager
{
public:
    BGSTerrainManager(TESWorldSpace* apWorld);         // 0x1407c0ec0

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    char cData[0x100];
};

// A world space; only what this function reads is declared.  src: PC_PDB_2019 (names and offsets)
class TESWorldSpace
{
public:
    // What a child world space takes from its parent: one bit each in sParentUseFlags.
    enum PARENT_USE_FLAG
    {
        PARENT_USE_LAND = 0,
        PARENT_USE_LOD = 1,
        PARENT_USE_MAP = 2,
        PARENT_USE_WATER = 3,
        PARENT_USE_CLIMATE = 4,
        PARENT_USE_IMAGE_SPACE = 5,
        PARENT_USE_SKY_CELL = 6
    };

    BGSTerrainManager* GetTerrainManager(bool abAllowCreate);

    // The parent world when this one takes eFlag's data from it (or for a flag out of range), else null. The game
    // keeps a copy at 0x1404935a0 and inlines it here.
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG eFlag) const
    {
        if (pParentWorld && static_cast<uint32_t>(eFlag) <= PARENT_USE_SKY_CELL && !(sParentUseFlags & static_cast<uint8_t>(1 << eFlag)))
            return 0;
        return pParentWorld;
    }

    char cFormData[0x78];                               // 0x00 TESForm, TESFullName, TESTexture, CellMap, pPersistentCell
    BGSTerrainManager* pTerrainManager;                 // 0x78
    char cClimateData[0x8A - 0x80];                     // 0x80 pClimate, cFlags
    uint16_t sParentUseFlags;                           // 0x8A
    char cWorldData[0x188 - 0x8C];                      // 0x8C cWorldFlags ... spPortalSharedNode
    TESWorldSpace* pParentWorld;                        // 0x188
};

// src: PC_PDB_2019 0x140493070
// The terrain manager of the top world this one takes its LOD data from; created there on request.
BGSTerrainManager* TESWorldSpace::GetTerrainManager(bool abAllowCreate)
{
    TESWorldSpace* pWorld = this;
    while (pWorld->GetParentWorld(PARENT_USE_LOD))
        pWorld = pWorld->GetParentWorld(PARENT_USE_LOD);
    if (abAllowCreate && !pWorld->pTerrainManager)
        pWorld->pTerrainManager = new BGSTerrainManager(pWorld);
    return pWorld->pTerrainManager;
}
}   // namespace f4m_140493070

// @f4 0x1404937f0
namespace f4m_1404937f0 {
// src: PC_PDB_2019 0x1404937f0
// Shared/TESForms/World/TESWorldSpace.cpp

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pData;  // 0x00
};

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~BSMemoryContext()
    {
        DAT_146a8c9c0 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString name;  // 0x08
};

class TESTexture : public BaseFormComponent
{
public:
    BSFixedString name;  // 0x08
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
};

struct WORLD_MAP_DATA
{
    uint32_t unk00;  // 0x00
    uint32_t unk04;  // 0x04
    uint32_t unk08;  // 0x08
    uint32_t unk0c;  // 0x0c
};

class TESClimate;
class TESWaterForm;

class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    void ClearSharableData();

    uint64_t unk40;  // 0x40
    uint64_t unk48;  // 0x48
    uint64_t unk50;  // 0x50
    uint64_t unk58;  // 0x58
    uint64_t unk60;  // 0x60
    uint64_t unk68;  // 0x68
    uint64_t unk70;  // 0x70
    uint64_t unk78;  // 0x78
    TESClimate* pClimate;  // 0x80
    uint64_t unk88;  // 0x88
    uint64_t unk90;  // 0x90
    uint64_t unk98;  // 0x98
    uint64_t unkA0;  // 0xA0
    uint64_t unkA8;  // 0xA8
    uint64_t unkB0;  // 0xB0
    uint64_t unkB8;  // 0xB8
    uint64_t unkC0;  // 0xC0
    uint64_t unkC8;  // 0xC8
    uint64_t unkD0;  // 0xD0
    uint64_t unkD8;  // 0xD8
    uint64_t unkE0;  // 0xE0
    uint64_t unkE8;  // 0xE8
    uint64_t unkF0;  // 0xF0
    uint64_t unkF8;  // 0xF8
    uint64_t unk100; // 0x100
    uint64_t unk108; // 0x108
    uint64_t unk110; // 0x110
    uint64_t unk118; // 0x118
    uint64_t unk120; // 0x120
    uint64_t unk128; // 0x128
    uint64_t unk130; // 0x130
    uint64_t unk138; // 0x138
    uint64_t unk140; // 0x140
    uint64_t unk148; // 0x148
    uint64_t unk150; // 0x150
    uint64_t unk158; // 0x158
    uint64_t unk160; // 0x160
    uint64_t unk168; // 0x168
    uint64_t unk170; // 0x170
    uint64_t unk178; // 0x178
    uint64_t unk180; // 0x180
    uint64_t unk188; // 0x188
    uint64_t unk190; // 0x190
    TESWaterForm* pWorldWater;  // 0x198
    TESWaterForm* pLODWater;    // 0x1A0
    float fLODWaterHeight;      // 0x1A8
    WORLD_MAP_DATA WorldMapData;  // 0x1AC
    uint32_t unk1BC;  // 0x1BC
    uint32_t unk1C0;  // 0x1C0
    uint32_t unk1C4;  // 0x1C4
    uint32_t unk1C8;  // 0x1C8
    uint32_t unk1CC;  // 0x1CC
    void* pMusicType;  // 0x1D0
    uint64_t MinimumCoords;  // 0x1D8
    uint64_t MaximumCoords;  // 0x1E0
    uint64_t unk1E8;  // 0x1E8
    uint64_t unk1F0;  // 0x1F0
    uint64_t unk1F8;  // 0x1F8
    uint64_t unk200;  // 0x200
    BSFixedString cEditorID;  // 0x208
    uint64_t unk210;  // 0x210
    float fDefaultLandHeight;   // 0x218
    float fDefaultWaterHeight;  // 0x21C
};

void TESWorldSpace::ClearSharableData()
{
    fDefaultLandHeight = -2048.0f;
    pClimate = 0;
    pWorldWater = 0;
    pLODWater = 0;
    fLODWaterHeight = 0.0f;
    fDefaultWaterHeight = 0.0f;

    {
        BSMemoryContext context(0x62);
        TESTexture::name = 0;
    }

    memset(&WorldMapData, 0, sizeof(WorldMapData));
}
}   // namespace f4m_1404937f0

// @f4 0x140493f20
namespace f4m_140493f20 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetNewEntry();

    template <class T>
    int SetAtIfNotPresent(Entry* table, unsigned int hash, const Key& key, const T& value, Value& previous);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14049a2a0
template <class Traits>
template <class T>
int BSTScatterTableKernel<Traits>::SetAtIfNotPresent(Entry* table, unsigned int hash, const Key& key, const T& value, Value& previous)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return 1;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                previous = current->GetValue();
                return -1;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    template <class T>
    __forceinline bool SetAtIfNotPresent(const typename Kernel::Key& key, const T& value, typename Kernel::Value& previous)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        int result;
        while (!(result = Kernel::SetAtIfNotPresent(this->entries, hash, key, value, previous)))
            Rehash();
        return result == 1;
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    template <class T>
    bool SetAtIfNotPresent(const K& key, const T& value, V& previous) { return table.SetAtIfNotPresent(key, value, previous); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESWorldSpace;

class TESObjectCELL : public TESForm {
public:
    bool IsInterior() const { return sCellFlags & 1; }
    bool GetPersistentCell() const;
    void GetDataXandY(int& ariCellX, int& ariCellY) const;
    void SetWorldSpace(TESWorldSpace* apWorldSpace);

    uint64_t unk20;
    uint64_t unk28;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
};

class TESWorldSpace {
public:
    bool AddCell(TESObjectCELL* apCell);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable> CellMap;
    TESObjectCELL* pPersistentCell;
};

extern BSSpinLock DAT_1459d97d8;

// src: PC_PDB_2019 0x140493f20
bool TESWorldSpace::AddCell(TESObjectCELL* apCell)
{
    AutoMemContext context(0x68);

    if (!apCell || apCell->IsInterior())
        return false;

    if (apCell->GetPersistentCell()) {
        if (pPersistentCell)
            return false;
        pPersistentCell = apCell;
    } else {
        BSAutoLock<BSSpinLock> lock(DAT_1459d97d8);
        int icellx;
        int icelly;
        apCell->GetDataXandY(icellx, icelly);
        int key = (static_cast<int16_t>(icellx) << 16) | static_cast<uint16_t>(icelly);
        TESObjectCELL* pprev;
        if (!CellMap.SetAtIfNotPresent(key, apCell, pprev))
            return false;
    }

    apCell->SetWorldSpace(this);
    return true;
}
}   // namespace f4m_140493f20
