// src/f4staging/f4blk_140490000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1404902c0
namespace f4m_1404902c0 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A form's texture.  src: PC_PDB_2019 (class name)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    void* textureName;
};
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
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};
// Gamebryo's heap.  src: PC_PDB_2019 (bound name)
void* NiMalloc(size_t size);

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct WorldArray {
    WorldArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    // One slot: key, value and the next slot of its chain (0 when the slot is free).  src: reasoned
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    // Starts with room for at least 16 entries (a power of two).
    __forceinline explicit BSTHashMap(uint32_t minCapacity)
    {
        uint32_t size = 1;
        uint32_t bits = 31;
        do {
            if (bits-- == 0)
                break;
            size *= 2;
        } while (size < minCapacity);
        capacity = size;
        free = size;
        lastFree = size;
        sentinel = Sentinel;
        entries = static_cast<Entry*>(MemoryManager::GetSingleton().Allocate(size * sizeof(Entry), 0, false));
        if (entries) {
            Entry* entry = entries;
            for (uint32_t i = capacity; i; --i, ++entry)
                entry->next = 0;
        }
    }

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    Entry* entries;
};
// The end marks of the world space's maps.  src: reasoned
extern uint32_t DAT_1436eb460;
extern uint32_t DAT_1436eb464;
extern uint32_t DAT_1436eb468;
extern uint32_t DAT_1436eb46c;

// Gamebryo's default map item allocator.  src: PC_PDB_2019 (class name)
template <class T>
class DFALL {
};
// One entry of a Gamebryo map.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class TKEY, class TVAL>
class NiTMapItem {
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};
// Gamebryo's chained hash map.  src: PC_PDB_2019 (class name); layout and constructor src: modding community
// (CommonLibF4, Gamebryo's NiTMapBase)
template <class TheAllocator, class TKEY, class TVAL>
class NiTMapBase {
public:
    typedef NiTMapItem<TKEY, TVAL> ItemType;
    NiTMapBase(unsigned int uiHashSize = 37)
    {
        m_uiHashSize = uiHashSize;
        m_uiCount = 0;
        unsigned int uiSize = sizeof(ItemType*) * m_uiHashSize;
        m_ppkHashTable = static_cast<ItemType**>(NiMalloc(uiSize));
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(ItemType*));
    }
    virtual ~NiTMapBase();

    unsigned int m_uiHashSize;     // +08
    ItemType** m_ppkHashTable;     // +10
    unsigned int m_uiCount;        // +18
};
// A Gamebryo map with the default allocator.  src: PC_PDB_2019 (class name)
template <class TKEY, class TVAL>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<TKEY, TVAL> >, TKEY, TVAL> {
public:
    NiTMap(unsigned int uiHashSize = 37) : NiTMapBase<DFALL<NiTMapItem<TKEY, TVAL> >, TKEY, TVAL>(uiHashSize) {}
    virtual ~NiTMap();
};
// The persistent references of a world space.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
class BGSLargeRefData {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLargeRefData();
    ~BGSLargeRefData();
    void* data00;
    uint8_t pad08[0x58];
};

// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
// A point on the floor.  src: reasoned (one 2-D point; NiPoint2's layout)
struct NiPoint2 {
    float x;
    float y;
};
// The heap policy of a string.  src: PC_PDB_2019 (class name)
class DynamicMemoryManagementPol {
};
// A string with its own buffer.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class CharT, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    ~BSStringT();
    CharT* pString;
    uint16_t sLength;
    uint16_t sMaxLength;
};

class TESFile;
class TESObjectCELL;
class BGSTerrainManager;
class TESClimate;
class BSPortalGraph;
class BSMultiBoundNode;
class NiNode;
class BGSLightingTemplate;
class TESWaterForm;
class BGSMusicType;
class BGSEncounterZone;
class BGSLocation;
// A world space.  src: PC_PDB_2019 (class name, bases and layout)
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    // src: PC_PDB_2019 (bound name)
    TESWorldSpace();
    virtual ~TESWorldSpace();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    // Where a file's records for this world space are.  src: PC_PDB_2019 (struct name)
    struct OFFSET_DATA;
    // A cell position.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct ShortPoint {
        ShortPoint() : x(0), y(0) {}
        int16_t x;
        int16_t y;
    };
    // The world map's size and corners.  src: PC_PDB_2019 (struct name); size src: PC_PDB_2019 (field offsets)
    struct WORLD_MAP_DATA {
        uint8_t data[0x10];
    };
    // The world map's offset and scale.  src: PC_PDB_2019 (struct name); size src: PC_PDB_2019 (field offsets)
    struct WORLD_MAP_OFFSET_DATA {
        uint8_t data[0x14];
    };

    BSTHashMap<&DAT_1436eb460> CellMap;                     // +40   (int to TESObjectCELL*)
    TESObjectCELL* pPersistentCell;                         // +70
    BGSTerrainManager* pTerrainManager;                     // +78
    TESClimate* pClimate;                                   // +80
    uint8_t cFlags;                                         // +88
    uint16_t sParentUseFlags;                               // +8A
    uint8_t cWorldFlags;                                    // +8C
    ShortPoint FixedCenter;                                 // +8E
    BSTHashMap<&DAT_1436eb464> FixedPersistentRefMap;       // +98   (uint32_t to a reference array)
    WorldArray MobilePersistentRefs;                        // +C8
    BSTHashMap<&DAT_1436eb468> OverlappedMultiboundMap;     // +E0   (uint32_t to a reference list)
    TESObjectCELL* pSkyCell;                                // +110
    BSTHashMap<&DAT_1436eb46c> LocationMap;                 // +118  (uint32_t to BGSLocation*)
    WorldArray TeleportDoorCache;                           // +148
    NiPointer<BSPortalGraph> spPortalGraph;                 // +160
    void* pMultiboundRefMap;                                // +168
    void* pRefMultiboundMap;                                // +170
    NiPointer<NiNode> spMultiboundNode;                     // +178
    NiPointer<NiNode> spPortalSharedNode;                   // +180
    TESWorldSpace* pParentWorld;                            // +188
    BGSLightingTemplate* pLightingTemplate;                 // +190
    TESWaterForm* pWorldWater;                              // +198
    TESWaterForm* pLODWater;                                // +1A0
    float fLODWaterHeight;                                  // +1A8
    WORLD_MAP_DATA WorldMapData;                            // +1AC
    WORLD_MAP_OFFSET_DATA WorldMapOffsetData;               // +1BC
    BGSMusicType* pMusicType;                               // +1D0
    NiPoint2 MinimumCoords;                                 // +1D8
    NiPoint2 MaximumCoords;                                 // +1E0
    NiTMap<TESFile*, OFFSET_DATA*> OffsetDataMap;           // +1E8
    BSStringT<char, -1, DynamicMemoryManagementPol> cEditorID; // +208
    float fDefaultLandHeight;                               // +218
    float fDefaultWaterHeight;                              // +21C
    float fDistantLODMult;                                  // +220
    BGSEncounterZone* pEncounterZone;                       // +228
    BGSLocation* pLocation;                                 // +230
    TESTexture CanopyShadowTexture;                         // +238
    TESTexture WaterEnvMap;                                 // +248
    BGSLargeRefData LargeRefData;                           // +258
    float fNorthRotation;                                   // +2B8
    char LvlDataCellStartX;                                 // +2BC
    char LvlDataCellStartY;                                 // +2BD
    uint8_t LvlDataCellWidthX;                              // +2BE
    uint8_t LvlDataCellWidthY;                              // +2BF
    uint8_t* pLvlDataCellA;                                 // +2C0
    uint8_t* pMaxHeightData;                                // +2C8
};

// Builds an empty world space with an unbounded area, then sets the data defaults.
// src: PC_PDB_2019 0x1404902c0
TESWorldSpace::TESWorldSpace()
    : CellMap(16), pPersistentCell(0), pTerrainManager(0), pSkyCell(0), pMaxHeightData(0)
{
    formType = 0x4a;
    MinimumCoords.y = 3.402823466e+38f;
    MinimumCoords.x = 3.402823466e+38f;
    MaximumCoords.y = -3.402823466e+38f;
    MaximumCoords.x = -3.402823466e+38f;
    InitializeData();
}
}   // namespace f4m_1404902c0

// @f4 0x140490540
namespace f4m_140490540 {
// Destroys a worldspace: clears its references, cells and terrain under the worldspace memory context, then its
// members and base components.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT {
    MC_UNK_68 = 0x68
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext {
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// src: PC_PDB_2019 0x141b3d920
void NiFree(void* memory);

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        // The game keeps the decremented count in a local; testing the call result directly gives a different frame.
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

// src: RTTI
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    uint32_t unk0C;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 0x141b427e0
    ~BSFixedStringCS();

    const char* data;
};

// Destructors of the shared array types (not declared in BSTArray.h yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array over the shared base types.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    ~BSTArray();

    Allocator allocator;
    BSTArrayBase base;
};

// The engine's array destructor, written out from the template (defined outside the class, as the game's header does:
// the compiler inlines it for plain elements and calls it for NiPointer elements).
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    if (allocator.data) {
        T* items = static_cast<T*>(allocator.data);
        for (uint32_t i = 0; i < base.size; ++i) {
            items[i].~T();
        }
        allocator.Deallocate();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
    FUN_141b11250(&allocator);
}

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Allocator AllocatorType;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    typename Traits::EntryType* sentinel;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
protected:
    // src: PC_PDB_2019 (one instantiation per table: 0x14049b0d0, 0x14049b190, 0x14049b250, 0x14049b310)
    ~BSTScatterTableBase();

public:
    typename Traits::AllocatorType allocator;
};

// src: PC_PDB_2019 (class name)
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
};

// src: PC_PDB_2019 (Gamebryo)
template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key key;
    Value value;
};

// src: PC_PDB_2019 (Gamebryo)
template <class T>
class DFALL {
};

// src: RTTI
template <class TheAllocator, class Key, class Value>
class NiTMapBase {
public:
    virtual ~NiTMapBase()
    {
        RemoveAll();
        NiFree(hashTable);
    }

    // src: PC_PDB_2019 0x14049dd30 (this instantiation)
    void RemoveAll();

protected:
    virtual uint32_t KeyToHashCode(Key key) const;
    virtual bool IsKeysEqual(Key key1, Key key2) const;
    virtual void SetValue(NiTMapItem<Key, Value>* item, Key key, Value value);
    virtual void ClearValue(NiTMapItem<Key, Value>* item);
    virtual NiTMapItem<Key, Value>* NewItem() = 0;
    virtual void DeleteItem(NiTMapItem<Key, Value>* item) = 0;

public:
    uint32_t hashSize;
    NiTMapItem<Key, Value>** hashTable;
    uint32_t count;
};

// src: RTTI
template <class Key, class Value>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<Key, Value> >, Key, Value> {
public:
    virtual ~NiTMap() { this->RemoveAll(); }

protected:
    virtual NiTMapItem<Key, Value>* NewItem();
    virtual void DeleteItem(NiTMapItem<Key, Value>* item);
};

class TESFile;
class TESObjectCELL;
class TESObjectREFR;
class BGSLocation;

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};

// src: RTTI
class TESForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 0x140152030
    virtual ~TESForm();
    // src: PC_PDB_2019 0x140152220
    virtual void ClearData();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint64_t unk18;
};

// src: RTTI (first two bases; the event sinks and interfaces that follow are not needed here)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI
class TESFullName : public BaseFormComponent {
public:
    BSFixedStringCS fullName;
};

// src: RTTI
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 0x1401690c0
    virtual ~TESTexture();

    BSFixedStringCS textureName;
};

// src: PC_PDB_2019 (class name)
class BGSTerrainManager {
public:
    // The engine's heap operator delete, which the class declares.
    void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    // src: PC_PDB_2019 0x1407c1640
    ~BGSTerrainManager();
};

// src: PC_PDB_2019 (class name)
class BGSLargeRefData {
public:
    // src: PC_PDB_2019 0x140374640
    ~BGSLargeRefData();

    uint64_t unk00;
};

// An object the worldspace owns through a pointer (deleted through its virtual destructor); the class is not
// identified yet.
class Unknown140490540Object {
public:
    virtual ~Unknown140490540Object();
};

// A heap block the worldspace owns; the member's type is not identified yet, so this stands in for it with the
// destructor the game inlines here.
struct Unknown140490540Block {
    ~Unknown140490540Block()
    {
        // The game reads the pointer once and frees that value.
        void* block = memory;
        if (block) {
            MemoryManager::Instance().Deallocate(block, false);
            memory = 0;
        }
    }

    void* memory;
};

// src: RTTI
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    // src: PC_PDB_2019
    struct OFFSET_DATA;

    // src: PC_PDB_2019 0x140490540
    virtual ~TESWorldSpace();
    // src: PC_PDB_2019 0x140490910
    virtual void ClearData();

    // src: PC_PDB_2019 0x1404956d0
    void ClearPersistentRefData();
    // src: PC_PDB_2019 0x1404948c0
    void ClearMultiBoundRefs();
    // src: PC_PDB_2019 0x140494260
    void ClearCellMap();

protected:
    // src: PC_PDB_2019 0x140498410
    void FreeOffsetData();

public:
    uint64_t unk040;
    BSTHashMap<int, TESObjectCELL*> cellMap;                                                // 048
    Unknown140490540Object* unk070;                                                         // 070
    BGSTerrainManager* terrainManager;                                                      // 078
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    BSTHashMap<uint32_t, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>*> unk0a0;  // 0a0
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> unk0c8;                       // 0c8
    uint64_t unk0e0;
    BSTHashMap<uint32_t, BSSimpleList<TESObjectREFR*>*> unk0e8;                             // 0e8
    Unknown140490540Object* unk110;                                                         // 110
    uint64_t unk118;
    BSTHashMap<uint32_t, BGSLocation*> unk120;                                              // 120
    BSTArray<uint32_t, BSTArrayHeapAllocator> unk148;                                       // 148
    NiPointer<NiRefObject> unk160;                                                          // 160
    uint64_t unk168;
    uint64_t unk170;
    NiPointer<NiRefObject> unk178;                                                          // 178
    NiPointer<NiRefObject> unk180;                                                          // 180
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    NiTMap<TESFile*, OFFSET_DATA*> offsetMap;                                              // 1e8
    Unknown140490540Block unk208;                                                           // 208
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    TESTexture unk238;                                                                      // 238
    TESTexture unk248;                                                                      // 248
    BGSLargeRefData largeRefData;                                                           // 258
};

// The worldspace the game is in.  src: reasoned name
extern TESWorldSpace* DAT_1458d3050;

// src: PC_PDB_2019 0x140490540
TESWorldSpace::~TESWorldSpace()
{
    AutoMemContext context(MC_UNK_68, false, 0, 0);
    ClearPersistentRefData();
    ClearMultiBoundRefs();
    delete unk110;
    unk110 = 0;
    if (terrainManager) {
        delete terrainManager;
        terrainManager = 0;
    }
    ClearData();
    ClearCellMap();
    delete unk070;
    unk070 = 0;
    if (DAT_1458d3050 == this) {
        DAT_1458d3050 = 0;
    }
    FreeOffsetData();
}
}   // namespace f4m_140490540

// @f4 0x140490b10
namespace f4m_140490b10 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class TESObjectCELL;

template <class Key, class T>
struct BSTScatterTableEntry
{
    Key key;
    T value;
    BSTScatterTableEntry* pNext;
};

void FUN_14049d630(const int& arKey, TESObjectCELL* const& arValue);

struct BSTDefaultScatterTable;

template <class Key, class T, class Table>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, T> Entry;

    class iterator
    {
    public:
        iterator(Entry* apTable, uint32_t auiSize) : pCur(0), pEnd(0)
        {
            if (apTable)
            {
                pCur = apTable;
                pEnd = apTable + auiSize;
                while (pCur < pEnd ? !pCur->pNext : false)
                    ++pCur;
            }
        }
        iterator(Entry* apEnd) : pCur(apEnd), pEnd(0) {}
        iterator& operator++()
        {
            do
            {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& arRhs) const { return pCur != arRhs.pCur; }
        Entry* operator->() const { return pCur; }

        Entry* pCur;
        Entry* pEnd;
    };

    iterator begin() { return iterator(pEntries, uiCapacity); }
    iterator end() { return iterator(pEntries ? pEntries + uiCapacity : 0); }

    __forceinline void Clear()
    {
        if (pEntries)
        {
            uint32_t uiCount = uiCapacity;
            Entry* pEntry = pEntries;
            if (uiCount)
            {
                do
                {
                    --uiCount;
                    if (pEntry->pNext)
                    {
                        FUN_14049d630(pEntry->key, pEntry->value);
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                } while (uiCount);
            }
            Entry* pOld = pEntries;
            GetMemoryManager().Deallocate(pOld, false);
            uiCapacity = 0;
            pEntries = 0;
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    uint64_t uiPad0;
    uint32_t uiPad8;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t uiPad20;
    Entry* pEntries;
};

class TESWorldSpace;

class TESForm
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0a();
    virtual void Unk_0b();
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual void Unk_0d();
    virtual void Unk_0e();
    virtual void Unk_0f();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1a();
    virtual void Unk_1b();
    virtual void Unk_1c();
    virtual void Unk_1d();
    virtual void Unk_1e();
    virtual void Unk_1f();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void SetAltered(bool abAltered);

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectCELL : public TESForm
{
public:
    void AssignPersistentRefsToCellsInWorld(TESWorldSpace* apWorld);
};

class TESWorldSpace : public TESForm
{
public:
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    bool AddCell(TESObjectCELL* apCell);

    char pad20[0x40 - 0x20];
    BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable> CellMap;
    TESObjectCELL* pPersistentCell;
};

TESForm* TESWorldSpace::CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap)
{
    MemoryContextScope context(0x68);
    TESWorldSpace* pNewWorld = dynamic_cast<TESWorldSpace*>(TESForm::CreateDuplicateForm(abCreateEditorID, apCopyMap));
    pNewWorld->CellMap.Clear();
    for (BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable>::iterator it = CellMap.begin(), e = CellMap.end(); it != e; ++it)
    {
        TESObjectCELL* pCell = it.pCur ? it->value : 0;
        if (pCell)
        {
            TESObjectCELL* pNewCell = dynamic_cast<TESObjectCELL*>(pCell->CreateDuplicateForm(false, apCopyMap));
            if (pNewCell)
            {
                pNewCell->SetAltered(true);
                pNewWorld->AddCell(pNewCell);
            }
        }
    }
    if (pPersistentCell)
    {
        TESObjectCELL* pNewCell = dynamic_cast<TESObjectCELL*>(pPersistentCell->CreateDuplicateForm(false, apCopyMap));
        if (pNewCell)
        {
            pNewWorld->pPersistentCell = pNewCell;
            pNewCell->SetAltered(true);
        }
    }
    if (pNewWorld->pPersistentCell)
        pNewWorld->pPersistentCell->AssignPersistentRefsToCellsInWorld(pNewWorld);
    return pNewWorld;
}
}   // namespace f4m_140490b10
