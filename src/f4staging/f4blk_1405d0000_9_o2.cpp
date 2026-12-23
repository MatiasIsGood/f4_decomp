// src/f4staging/f4blk_1405d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x1405d9420
namespace f4m_1405d9420 {
void FUN_1405d9430();

void FUN_1405d9420(void)
{
    FUN_1405d9430();
    return;
}
}   // namespace f4m_1405d9420

// @f4 0x1405d9430
namespace f4m_1405d9430 {
class Actor {
public:
    uint8_t pad0[0xf4];
    uint16_t flags;
};

class FormList {
public:
    uint8_t pad0[0x7e8];
    Actor** data;
    uint32_t capacity;
    uint32_t pad7f4;
    uint32_t size;

    Actor** begin() const { return size == 0 ? 0 : data; }
    Actor** end() const { return size == 0 ? 0 : data + size; }
};

extern FormList* DAT_1458cf080;
extern void* DAT_1458d0778;

uint8_t FUN_1400d9f10(void* owner, Actor* actor);
void FUN_1405de630(Actor* actor, int value);

void FUN_1405d9430()
{
    FormList* list = DAT_1458cf080;
    Actor** it = list->begin();
    Actor** last = list->end();
    for (; it != last; ++it) {
        Actor* actor = *it;
        if (actor) {
            uint16_t f = actor->flags;
            if (((uint8_t)(f >> 15) & 1)) {
                if (!(((uint8_t)(f >> 14) & 1))) {
                    if (FUN_1400d9f10(DAT_1458d0778, actor)) {
                        continue;
                    }
                }
                FUN_1405de630(actor, 0);
            }
        }
    }
}
}   // namespace f4m_1405d9430

// @f4 0x1405d94d0
namespace f4m_1405d94d0 {
struct Local10;

struct Local10
{
	void* p0;
};

extern unsigned int DAT_143715a2c;
extern unsigned int DAT_143715a30;
extern char DAT_143715a28[];
void FUN_140d09c70(unsigned __int64, unsigned int);
void FUN_1405e9c20(void*, void*);
void FUN_14058f810(unsigned __int64);

void FUN_1405d94d0(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	FUN_140d09c70(auiArg0, DAT_143715a2c - DAT_143715a30);
	kLocal10.p0 = &auiArg0;
	FUN_1405e9c20(DAT_143715a28, &kLocal10);
	FUN_14058f810(auiArg0);
}
}   // namespace f4m_1405d94d0

// @f4 0x1405d9520
namespace f4m_1405d9520 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, (uint32_t)hash, arKey, arValue, functor))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<uint32_t, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FormIDCountTraits;

extern BSTScatterTable<FormIDCountTraits> DAT_143715a28;     // quest form ID -> reserve count map (static)

// src: PC_PDB_2019
class BGSScene
{
public:
    static void LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019
class TESQuest
{
public:
    static void LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1405d9520
void TESQuest::LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        uint32_t uiformID;
        apLoadGameBuffer->LoadFormID(uiformID);
        uint32_t uireservecount;
        apLoadGameBuffer->LoadDataEndian(&uireservecount, sizeof(uireservecount), sizeof(uireservecount));
        DAT_143715a28.SetAt(uiformID, uireservecount);
    }
    BGSScene::LoadGameStaticData(apLoadGameBuffer);
}
}   // namespace f4m_1405d9520

// @f4 0x1405d9620
namespace f4m_1405d9620 {
void FUN_14058f8f0(void*);
void FUN_1405d9650(void*);
void FUN_1405dbe80();

void FUN_1405d9620(void* apArg1)
{
    FUN_1405d9650(apArg1);
    FUN_1405dbe80();
    FUN_14058f8f0(apArg1);
}
}   // namespace f4m_1405d9620

// @f4 0x1405d9650
namespace f4m_1405d9650 {
extern "C" void FUN_1405dadd0(void* self);
extern "C" void FUN_1405e7280(void* self, void* out);
extern "C" void FUN_1405dd490();
extern "C" void FUN_141b111f0(void* self);
extern "C" void* DAT_1459dafa8;
extern "C" void* DAT_1459db068;
extern "C" uint32_t DAT_1459db078;
extern "C" uint32_t DAT_1459dafb0;

extern "C" void FUN_1405d9650()
{
    void* ptr = DAT_1459dafa8;
    if (ptr != nullptr) {
        FUN_1405dadd0(ptr);
        void* out;
        DAT_1459dafa8 = nullptr;
        FUN_1405e7280(&DAT_1459db068, &out);
        if (DAT_1459db068 != nullptr) {
            FUN_141b111f0(&DAT_1459db068);
            DAT_1459db078 = 0;
        }
    }
    FUN_1405dd490();
    DAT_1459dafb0 = 0;
}
}   // namespace f4m_1405d9650

// @f4 0x1405d96c0
namespace f4m_1405d96c0 {
// src: PC_PDB_2019 0x1405d96c0 (TESQuest::UpdateCurrentInstanceGlobal, apGlobal)
// src: PC_PDB_2019 0x1405ebd30 (IsInArray<TESGlobal*, BSTArrayHeapAllocator, TESGlobal*>)

class BGSBaseAlias;
class BGSLocation;
class TESFile;
class TESQuestStage;
class BGSQuestObjective;
class BGSScene;
class TESTopic;
class BGSStoryEvent;
class TESGlobal;
template <class T, class U> struct BSTTuple;

// @f4-second-body 0x1405ebd30
template <class T, class TAllocator, class TValue>
bool IsInArray(const BSTArray<T, TAllocator>& arArray, const TValue& arValue)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (static_cast<const T*>(arArray.data)[i] == arValue)
            uiIndex = i;
    }
    return uiIndex != 0xFFFFFFFF;
}

// src: PC_PDB_2019 0x1405752e0, 0x140574fc0 (BGSQuestInstanceText)
class BGSQuestInstanceText
{
public:
    struct StringData;
    struct GlobalValueData;

    bool UpdateValueForGlobal(const TESGlobal* apGlobal);
    void AddGlobal(const TESGlobal* apGlobal);

    unsigned int uiID;
    unsigned int pad04;
    BSTArray<StringData, BSTArrayHeapAllocator> StringDataA;
    BSTArray<GlobalValueData, BSTArrayHeapAllocator> ValueDataA;
    unsigned short usJournalStage;
    unsigned char ucJournalStageItem;
    unsigned char pad3B[5];
};

// src: PC_PDB_2019 0x1405d96c0 (TESQuest layout from PDB)
class TESQuest
{
public:
    bool UpdateCurrentInstanceGlobal(TESGlobal* apGlobal);
    void ClearCachedTextDataOnAliases();

    BGSQuestInstanceText* GetCurrentInstanceText() const
    {
        BGSQuestInstanceText* pInstance = 0;
        for (unsigned int i = 0; i < InstanceDataA.size && pInstance == 0; ++i)
        {
            BGSQuestInstanceText* pText = static_cast<BGSQuestInstanceText* const*>(InstanceDataA.data)[i];
            if (pText && pText->uiID == uiCurrentInstanceID)
                pInstance = pText;
        }
        return pInstance;
    }

    uint8_t bgsStoryManagerTreeForm[0x28];
    uint8_t tesFullName[0x10];
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    unsigned int pad54;
    BSTArray<BSTTuple<TESFile*, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
    uint8_t pAliasedLocMap[0x30];
    uint8_t hAliasedHandlesA[0x18];
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    uint8_t data[8];
    unsigned int uiEventID;
    unsigned int padFC;
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;
    uint8_t StageTable[0x20];
    uint8_t ObjectiveTable[0x20];
    uint8_t AliasesTable[0x20];
    uint8_t objConditions[8];
    uint8_t StoryManagerConditions[8];
    uint8_t BranchedDialogueA[0x60];
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;
    BSTArray<TESGlobal*, BSTArrayHeapAllocator>* pTextGlobalA;
    unsigned int uiTotalRefsAliased;
    unsigned short usCurrentStage;
    bool bAlreadyRun;
    uint8_t pad2B7;
    uint8_t cFormEditorID[0x10];
    const BGSStoryEvent* pStartEventData;
    uint8_t spPromoteTask[8];
    uint8_t PromotedRefsArray[0x18];
};

bool TESQuest::UpdateCurrentInstanceGlobal(TESGlobal* apGlobal)
{
    bool bResult = false;
    BGSQuestInstanceText* pInstance = GetCurrentInstanceText();
    if (pInstance && apGlobal)
    {
        bResult = pInstance->UpdateValueForGlobal(apGlobal);
        if (!bResult && pTextGlobalA && IsInArray(*pTextGlobalA, apGlobal))
            pInstance->AddGlobal(apGlobal);
        ClearCachedTextDataOnAliases();
    }
    return bResult;
}
}   // namespace f4m_1405d96c0

// @f4 0x1405d97a0
namespace f4m_1405d97a0 {
// Frees the instance data of the quest's current instance and removes it from the quest's instance list.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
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

// The data one quest instance keeps.
class ArrayPair {
public:
    // src: PC_PDB_2019 0x140574810
    ~ArrayPair();

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t instanceID;
};

// The engine's dynamic array: the heap block followed by the element count.  src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            clear();
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (class name)
class TESQuest {
public:
    void FreeCurrentInstanceData();

    virtual ~TESQuest();
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    BSTArray<ArrayPair*> instanceData;
    uint32_t currentInstanceID;
};

// src: PC_PDB_2019 0x1405d97a0
void TESQuest::FreeCurrentInstanceData()
{
    for (uint32_t i = 0; i < instanceData.size; ++i) {
        ArrayPair* instance = instanceData[i];
        if (instance && instance->instanceID == currentInstanceID) {
            delete instance;
            instanceData.RemoveAt(i);
            i = instanceData.size;
        }
    }
}
}   // namespace f4m_1405d97a0

// @f4 0x1405d9880
namespace f4m_1405d9880 {
struct Item;

// What is run on every item; it returns 1 to go on.
struct Visitor {
    uint32_t FUN_1405f0bd0(Item* item) throw();
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    Item** begin() throw()
    {
        Item** result = 0;
        if (size) {
            result = static_cast<Item**>(data);
        }
        return result;
    }
    Item** end() throw()
    {
        Item** result = 0;
        if (size) {
            result = static_cast<Item**>(data) + size;
        }
        return result;
    }
};

struct Holder {
    void FUN_1405d9880() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    ItemArray items;
};

// Runs the visitor on the items in order until it asks to stop.
void Holder::FUN_1405d9880() throw()
{
    Visitor visitor;
    Item** it = items.begin();
    Item** last = items.end();
    for (; it != last; ++it) {
        if (visitor.FUN_1405f0bd0(*it) != 1) {
            break;
        }
    }
}
}   // namespace f4m_1405d9880

// @f4 0x1405d98e0
namespace f4m_1405d98e0 {
extern "C" void* DAT_1459dafb8;
extern "C" uint32_t FUN_1405e2ba0(void* self, int id);

extern "C" void* FUN_1405d98e0(void* self, int id)
{
    if (id == -2) {
        return DAT_1459dafb8;
    }
    uint32_t idx = FUN_1405e2ba0(self, id);
    if (idx != 0xFFFFFFFF) {
        void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x70);
        return table[idx];
    }
    return nullptr;
}
}   // namespace f4m_1405d98e0

// @f4 0x1405d9930
namespace f4m_1405d9930 {
struct SearchElement_1405d9930
{
    uint64_t unk00;                     
    uint64_t key;                       
};

struct SearchContext_1405d9930
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    uint64_t unk40;                     
    uint64_t unk48;                     
    uint64_t unk50;                     
    uint64_t unk58;                     
    uint64_t unk60;                     
    uint64_t unk68;                     
    SearchElement_1405d9930** elements; 
    uint64_t unk78;                     
    uint32_t count;                     
};

SearchElement_1405d9930* FUN_1405d9930(SearchContext_1405d9930* context, uint64_t* key)
{
    uint32_t count = context->count;
    uint32_t index = 0;
    if (count == 0)
        return 0;

    SearchElement_1405d9930** elements = context->elements;
    SearchElement_1405d9930** cursor = elements;
    do
    {
        SearchElement_1405d9930* element = *cursor;
        if (element != 0 && element->key == *key)
            return elements[index];
        ++index;
        ++cursor;
    } while (index < count);

    return 0;
}
}   // namespace f4m_1405d9930

// @f4 0x1405d9980
namespace f4m_1405d9980 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (BGSBaseAlias: its type name from the fourth virtual)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(void* apFile);
    virtual void InitItem(void* apForm);
    virtual const BSFixedString& QType() const;
};

// src: PC_PDB_2019 (BGSRefAlias)
class BGSRefAlias : public BGSBaseAlias
{
};

// The alias returned for the special alias ID -2, and the type names of reference and reference collection aliases.
extern BGSBaseAlias* DAT_1459dafb8;
extern BSFixedString DAT_1459da838;
extern BSFixedString DAT_1458e29a8;

// src: PC_PDB_2019 (TESQuest, 752 bytes: pAliasesA at 0x70)
class TESQuest
{
public:
    BGSRefAlias* GetRefAlias(unsigned int aiAliasID) const;

private:
    unsigned int GetAliasIndex(unsigned int aiAliasID) const;
    BGSBaseAlias* LookUpAlias(unsigned int aiAliasID) const;

    char cFormData[0x70];
    BSTArray<BGSBaseAlias*> pAliasesA;
};

// The alias with this ID (the inline form of GetAlias), or null.
inline BGSBaseAlias* TESQuest::LookUpAlias(unsigned int aiAliasID) const
{
    BGSBaseAlias* pAlias = 0;
    if (aiAliasID == -2)
        pAlias = DAT_1459dafb8;
    else
    {
        unsigned int uiIndex = GetAliasIndex(aiAliasID);
        if (uiIndex != -1)
            pAlias = pAliasesA[uiIndex];
    }
    return pAlias;
}

// src: PC_PDB_2019 0x1405d9980
BGSRefAlias* TESQuest::GetRefAlias(unsigned int aiAliasID) const
{
    BGSBaseAlias* pAlias = LookUpAlias(aiAliasID);
    BGSRefAlias* pRefAlias = 0;
    if (pAlias && (pAlias->QType().pData == DAT_1459da838.pData || pAlias->QType().pData == DAT_1458e29a8.pData))
        pRefAlias = static_cast<BGSRefAlias*>(pAlias);
    return pRefAlias;
}
}   // namespace f4m_1405d9980

// @f4 0x1405d9a10
namespace f4m_1405d9a10 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t DAT_1459da588;
extern uint64_t DAT_1459dafb8;
extern uint64_t FUN_1405e2ba0(void);

int64_t * FUN_1405d9a10(int64_t argument1,int argument2)
{
  uint32_t value1;
  int64_t *value2;
  int64_t *value3;
  int64_t *value4;

  value3 = (int64_t *)0x0;
  if (argument2 == -2) {
    value3 = (int64_t *)DAT_1459dafb8;
  }
  else {
    value1 = (uint32_t)FUN_1405e2ba0();
    if (value1 != 0xffffffff) {
      value3 = *(int64_t **)(*(int64_t *)(argument1 + 0x70) + (uint64_t)value1 * 8);
    }
  }
  value4 = (int64_t *)0x0;
  if (value3 != (int64_t *)0x0) {
    value2 = (int64_t *)((Callback1R)(*(uint64_t *)(*value3 + 0x18)))((uint64_t)(value3));
    if (*value2 == DAT_1459da588) {
      value4 = value3;
    }
  }
  return value4;
}
}   // namespace f4m_1405d9a10

// @f4 0x1405d9a80
namespace f4m_1405d9a80 {
uint64_t FUN_1405e75b0(uint64_t, uint64_t);

uint32_t FUN_1405d9a80(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint8_t value1;
        uint32_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = static_cast<uint32_t>(arg2);
    localState1.value1 = 0;
    FUN_1405e75b0((arg1 + 0x70), reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value4 = localState1.value1;
    return static_cast<uint32_t>(value4);
}
}   // namespace f4m_1405d9a80

// @f4 0x1405d9ab0
namespace f4m_1405d9ab0 {
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t id;
    uint32_t flags;
};

// What a search over the items is looking for, and whether it found it.
struct IdSearch {
    IdSearch(uint32_t id) : found(false), id(id) {}

    bool found;
    uint32_t id;
};

// An array of item pointers, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(data) + size; }

    void FUN_1405e75b0(IdSearch& search);
};

struct Owner {
    void FUN_1405d9ab0();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    ItemArray items;
};

// Sets or clears flag 0x800 on every item according to whether the search for the item's id among the items
// succeeds.
void Owner::FUN_1405d9ab0()
{
    Item** current = items.begin();
    Item** last = items.end();
    for (; current != last; ++current) {
        Item* item = *current;
        IdSearch search(item->id);
        items.FUN_1405e75b0(search);
        if (search.found) {
            item->flags |= 0x800;
        } else {
            item->flags &= ~0x800;
        }
    }
}
}   // namespace f4m_1405d9ab0
