// src/f4staging/f4blk_1407f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1407f5120
namespace f4m_1407f5120 {
// src: RTTI (class key)
class TESQuest;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the quest-flags hash table.  src: reasoned (key, value, next: 24 bytes)
struct QuestFlagsEntry {
    const TESQuest* key;
    uint32_t value;
    QuestFlagsEntry* next;
};

// A hash table from quest to its flags.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct QuestFlagsMap {
    QuestFlagsEntry* Find(const TESQuest* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        QuestFlagsEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    QuestFlagsEntry* sentinel;
    uint64_t pad20;
    QuestFlagsEntry* entries;
};

// A story manager node that holds a list of quests.  src: RTTI
class BGSStoryManagerQuestNode {
public:
    uint32_t GetQuestFlags(TESQuest* quest) const;

    uint8_t pad000[0x60];
    QuestFlagsMap questFlags;  // src: reasoned (the table at +0x60)
};

// The flags this node keeps for a quest, or 0.  src: modding community (Buffout 4 PDB)
uint32_t BGSStoryManagerQuestNode::GetQuestFlags(TESQuest* quest) const
{
    uint32_t result = 0;
    QuestFlagsEntry* entry = questFlags.Find(quest);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1407f5120

// @f4 0x1407f5440
namespace f4m_1407f5440 {
// FUN_1407f5440: returns entry a_index of the pointer array whose data is at +0x48.
// src: reasoned (name unknown)
struct Object_1407f5440 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    void**   data;  // 48

    void* FUN_1407f5440(uint32_t a_index);
};

void* Object_1407f5440::FUN_1407f5440(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_1407f5440

// @f4 0x1407f5460
namespace f4m_1407f5460 {
class TESQuest;

template <class Value> struct QuestStateEntry {
    TESQuest* quest;
    Value value;
    QuestStateEntry* next;
};

extern "C" void FUN_1407f7ed0(TESQuest**, unsigned int*);
extern "C" void FUN_1407f7ee0(TESQuest**, float*);

template <class Value> struct QuestStateTable {
    char allocatorState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    QuestStateEntry<Value>* sentinel;
    char storageState[8];
    QuestStateEntry<Value>* entries;

    void Clear(void (*release)(TESQuest**, Value*)) {
        if (entries) {
            QuestStateEntry<Value>* entry = entries;
            unsigned int remaining = capacity;
            while (remaining) {
                --remaining;
                if (entry->next) {
                    release(&entry->quest, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeIndex = capacity;
    }
};

struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BGSStoryManagerNodeBase {
public:
    virtual void ClearData();

protected:
    char formState[0x34];
    unsigned int nodeFlags;
    char nodeState[8];
};

class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
    QuestArray quests;
    QuestStateTable<unsigned int> questFlags;
    QuestStateTable<float> questResetHours;
    unsigned int nextQuestIndex;

public:
    virtual void ClearData();
};

// src: PC_PDB_2019 0x1407f5460
void BGSStoryManagerQuestNode::ClearData() {
    nextQuestIndex = 1;
    BGSStoryManagerNodeBase::ClearData();
    quests.Clear();
    questResetHours.Clear(FUN_1407f7ee0);
    questFlags.Clear(FUN_1407f7ed0);
    nodeFlags |= 0x20000;
}
}   // namespace f4m_1407f5460

// @f4 0x1407f5550
namespace f4m_1407f5550 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407f5550Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;
class TESQuest;

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_FNAM = 0x4d414e46,
    CHUNK_HNAM = 0x4d414e48,
    CHUNK_MNAM = 0x4d414e4d,
    CHUNK_QNAM = 0x4d414e51,
    CHUNK_RNAM = 0x4d414e52
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile members)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
};

// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aData, unsigned int auiSeed);
}

// A form.  src: PC_PDB_2019 TESForm (layout), f4decomp_symbols.json (members)
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// LoadFormChunks: reads the chunks every chunked form has.  src: f4decomp_symbols.json 0x1407f1e10
bool FUN_1407f1e10(TESForm* apForm, TESFile* apFile);

struct NoOpPreviousValueFunctor {
};

struct Unknown1407f5550FlagEntry;
struct Unknown1407f5550HoursEntry;
class Unknown1407f5550FlagTable;
class Unknown1407f5550HoursTable;

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> and BSTScatterTableBase<...>::Rehash of the
// BSTHashMap<TESQuest*, unsigned int> and BSTHashMap<TESQuest*, float> tables.
// src: f4decomp_symbols.json 0x1407f6a10, 0x1407f7fa0, 0x1407f6b80, 0x1407f80b0
bool FUN_1407f6a10(Unknown1407f5550FlagTable* table, Unknown1407f5550FlagEntry* apTable, unsigned int auiHashValue, TESQuest* const& aKey,
                   const unsigned int& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
void FUN_1407f7fa0(Unknown1407f5550FlagTable* table);
bool FUN_1407f6b80(Unknown1407f5550HoursTable* table, Unknown1407f5550HoursEntry* apTable, unsigned int auiHashValue, TESQuest* const& aKey,
                   const float& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
void FUN_1407f80b0(Unknown1407f5550HoursTable* table);

// A BSTDefaultScatterTable<TESQuest*, unsigned int>.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown1407f5550FlagTable {
public:
    void Insert(TESQuest* aKey, const unsigned int& aValue, NoOpPreviousValueFunctor& handler)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(aKey), 0);
        unsigned int hash = crc;
        while (!FUN_1407f6a10(this, pTable, hash, aKey, aValue, handler)) {
            FUN_1407f7fa0(this);
        }
    }

    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk14;
    uint64_t unk18;
    Unknown1407f5550FlagEntry* pTable;
};

// A BSTDefaultScatterTable<TESQuest*, float>.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown1407f5550HoursTable {
public:
    void Insert(TESQuest* aKey, const float& aValue, NoOpPreviousValueFunctor& handler)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(aKey), 0);
        unsigned int hash = crc;
        while (!FUN_1407f6b80(this, pTable, hash, aKey, aValue, handler)) {
            FUN_1407f80b0(this);
        }
    }

    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk14;
    uint64_t unk18;
    Unknown1407f5550HoursEntry* pTable;
};

// A BSTHashMap<TESQuest*, unsigned int>: its traits and its table.  src: PC_PDB_2019 (BSTHashMapBase layout)
struct Unknown1407f5550FlagMap {
    uint64_t traits;
    Unknown1407f5550FlagTable table;
};

// A BSTHashMap<TESQuest*, float>: its traits and its table.  src: PC_PDB_2019 (BSTHashMapBase layout)
struct Unknown1407f5550HoursMap {
    uint64_t traits;
    Unknown1407f5550HoursTable table;
};

// A BSTArray<TESQuest*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1407f5550QuestArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(TESQuest* const& item)
    {
        Unknown1407f5550Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESQuest*));
        functor.vtable = DAT_142c496c8;
        TESQuest** slot = static_cast<TESQuest**>(data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

// A form of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerTreeForm
class BGSStoryManagerTreeForm : public TESForm {
public:
    uint32_t iLastVisitorID;
};

class BGSStoryManagerBranchNode;

// The condition list of a form.  src: PC_PDB_2019 TESCondition
class TESCondition {
public:
    void* pHead;
};

// A node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerNodeBase
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    uint32_t iMaxQuests;
    uint32_t iFlags;
    TESCondition Conditions;
};

// The array of last run times of a quest node.  src: PC_PDB_2019 (BSTArray<float> layout)
class Unknown1407f5550FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A story manager node that starts quests.  src: PC_PDB_2019 BGSStoryManagerQuestNode
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
public:
    virtual bool Load(TESFile* apFile);

    Unknown1407f5550QuestArray Children;
    Unknown1407f5550FlagMap PerQuestFlags;
    Unknown1407f5550HoursMap PerQuestHoursUntilReset;
    uint32_t uiNumQuestsToStart;
    Unknown1407f5550FloatArray ChildrenLastRunA;
};

// Reads the node: the number of quests to start, the default reset time, and per quest its flags and reset time.
// src: PC_PDB_2019 0x1407f5550
bool BGSStoryManagerQuestNode::Load(TESFile* apFile)
{
    NoOpPreviousValueFunctor handler;
    if (!FUN_1407f1e10(this, apFile)) {
        return false;
    }
    if (apFile->GetTESChunk() == CHUNK_MNAM) {
        apFile->GetChunkData(&uiNumQuestsToStart, 4);
        apFile->NextChunk();
    }
    if (apFile->GetTESChunk() == CHUNK_HNAM) {
        float fhours = 0.0f;
        apFile->GetChunkData(&fhours, 4);
        PerQuestHoursUntilReset.table.Insert(nullptr, fhours, handler);
        apFile->NextChunk();
    }
    if (apFile->GetTESChunk() == CHUNK_QNAM) {
        uint32_t iquestCount = 0;
        apFile->GetChunkData(&iquestCount, 4);
        apFile->NextChunk();
        for (uint32_t i = 0; i < iquestCount; ++i) {
            uint32_t id = 0;
            apFile->GetChunkData(&id, 4);
            apFile->NextChunk();
            AddCompileIndex(id, GetFile(-1));
            Children.Add(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)));
            if (apFile->GetTESChunk() == CHUNK_FNAM) {
                uint32_t iflags = 0;
                apFile->GetChunkData(&iflags, 4);
                apFile->NextChunk();
                PerQuestFlags.table.Insert(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)), iflags, handler);
                if (iflags & 1) {
                    PerQuestHoursUntilReset.table.Insert(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)), 24.0f, handler);
                }
            }
            if (apFile->GetTESChunk() == CHUNK_RNAM) {
                float ftime = 0.0f;
                apFile->GetChunkData(&ftime, 4);
                apFile->NextChunk();
                PerQuestHoursUntilReset.table.Insert(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)), ftime, handler);
            }
        }
    }
    return true;
}
}   // namespace f4m_1407f5550

// @f4 0x1407f5f80
namespace f4m_1407f5f80 {
class FUN_1407f5f80_Visitor
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Visit(void* object, bool flag); // 0x10
};

// Reasoned: presents this object to a visitor (with the flag set).
struct FUN_1407f5f80_Object
{
    void FUN_1407f5f80(FUN_1407f5f80_Visitor* visitor);
};

void FUN_1407f5f80_Object::FUN_1407f5f80(FUN_1407f5f80_Visitor* visitor)
{
    visitor->Visit(this, true);
}
}   // namespace f4m_1407f5f80

// @f4 0x1407f5fa0
namespace f4m_1407f5fa0 {
extern uint64_t DAT_1458d0778;

int FUN_1407f5fa0(int64_t argument1)

{
  int64_t value1;
  uint32_t value2;
  uint32_t value3;
  uint64_t value4;
  int value5;
  int64_t *value6;
  int64_t value7;
  
  value5 = 0;
  if (*(uint32_t *)(argument1 + 0x58) != 0) {
    value6 = *(int64_t **)(argument1 + 0x48);
    value4 = (uint64_t)*(uint32_t *)(argument1 + 0x58);
    do {
      value1 = *value6;
      value2 = 0xffffffff;
      value3 = 0;
      if (*(uint32_t *)(DAT_1458d0778 + 0x68) == 0) {
finish:
        value2 = 0xffffffff;
        value3 = 0;
        if (*(uint32_t *)(DAT_1458d0778 + 0x50) != 0) {
          value7 = 0;
          do {
            if (value2 != 0xffffffff) goto done;
            if (*(int64_t *)(value7 + *(int64_t *)(DAT_1458d0778 + 0x40)) == value1) {
              value2 = value3;
            }
            value3 = value3 + 1;
            value7 = value7 + 8;
          } while (value3 < *(uint32_t *)(DAT_1458d0778 + 0x50));
          if (value2 != 0xffffffff) goto done;
        }
        value2 = 0xffffffff;
        value3 = 0;
        if (*(uint32_t *)(DAT_1458d0778 + 0x80) != 0) {
          value7 = 0;
          do {
            if (value2 != 0xffffffff) goto done;
            if (*(int64_t *)(value7 + *(int64_t *)(DAT_1458d0778 + 0x70)) == value1) {
              value2 = value3;
            }
            value3 = value3 + 1;
            value7 = value7 + 8;
          } while (value3 < *(uint32_t *)(DAT_1458d0778 + 0x80));
          if (value2 != 0xffffffff) goto done;
        }
      }
      else {
        value7 = 0;
        do {
          if (value2 != 0xffffffff) goto done;
          if (*(int64_t *)(value7 + *(int64_t *)(DAT_1458d0778 + 0x58)) == value1) {
            value2 = value3;
          }
          value3 = value3 + 1;
          value7 = value7 + 8;
        } while (value3 < *(uint32_t *)(DAT_1458d0778 + 0x68));
        if (value2 == 0xffffffff) goto finish;
done:
        value5 = value5 + 1;
      }
      value6 = value6 + 1;
      value4 = value4 - 1;
    } while (value4 != 0);
  }
  return value5;
}
}   // namespace f4m_1407f5fa0
