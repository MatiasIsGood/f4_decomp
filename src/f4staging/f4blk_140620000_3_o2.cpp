// src/f4staging/f4blk_140620000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140623100
namespace f4m_140623100 {
uint64_t FUN_14061f190(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_140623df0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_140623100(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value1 == 0)) {
        return FUN_140623df0(value1, arg2, arg3, arg4);
    }
    if (!(arg2 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        return FUN_14061f190(arg2, value2, arg3, arg4);
    }
    return arg2;
}
}   // namespace f4m_140623100

// @f4 0x140623130
namespace f4m_140623130 {
// Reasoned: FUN_140623150 with a scratch output it does not use.
struct FUN_140623130_Object
{
    void* FUN_140623150(uint32_t* scratch, void* a, void* b);
    void* FUN_140623130(void* a, void* b);
};

void* FUN_140623130_Object::FUN_140623130(void* a, void* b)
{
    uint32_t scratch;
    return FUN_140623150(&scratch, a, b);
}
}   // namespace f4m_140623130

// @f4 0x140623150
namespace f4m_140623150 {
class TESForm
{
public:
    void* vtbl;
    char pad08[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    char pad1b[5];

    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

class Actor : public TESObjectREFR
{
public:
    bool GetPlayerActivated();
};

class TESCondition
{
public:
    void* pHead;
    bool IsTrue(struct ConditionCheckParams& arParams) const;
};

class TESQuest : public TESForm
{
public:
    char pad20[0x190 - 0x20];
    TESCondition objDialogueConditions;
};

class TESTopic : public TESForm
{
public:
    char pad20[0x32 - 0x20];
    unsigned short usSubtype;
    char pad34[0x40 - 0x34];
    TESQuest* pOwnerQuest;
};

struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apQuest);

    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    TESQuest* pQuest;
    char pad18[0x64 - 0x18];
    bool bDispositionFailure;
    char pad65[0x70 - 0x65];
};

struct TOPIC_INFO_DATA
{
    unsigned short sFlags;
    unsigned short sResetHours;
    bool SayOnce() const { return ((sFlags >> 2) & 1) != 0; }
    bool PlayerActivated() const { return ((sFlags >> 3) & 1) != 0; }
};

class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;
    void* pResetGlobal;
    TESTopicInfo* pDataInfo;
    TESCondition objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;

    bool CheckCondition(bool& abDispositionFailure, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef);
};

// src: PC_PDB_2019 0x140623150
bool TESTopicInfo::CheckCondition(bool& abDispositionFailure, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef)
{
    if (IsDeleted())
        return false;
    TOPIC_INFO_DATA& data = m_Data;
    if (data.SayOnce() && bSaidOnce)
        return false;
    Actor* pActor = apActionRef->cFormType == 0x41 ? static_cast<Actor*>(apActionRef) : 0;
    if (pActor && data.PlayerActivated() && !pActor->GetPlayerActivated())
        return false;

    bool bResult = false;
    ConditionCheckParams paramdata(apActionRef, apTargetRef, pParentTopic->pOwnerQuest);
    if (!paramdata.pQuest || pParentTopic->usSubtype == 0x11 || paramdata.pQuest->objDialogueConditions.IsTrue(paramdata))
        bResult = objConditions.IsTrue(paramdata);
    abDispositionFailure = paramdata.bDispositionFailure;
    return bResult;
}
}   // namespace f4m_140623150

// @f4 0x140623660
namespace f4m_140623660 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned int);
	char pad08[0x3b];
	unsigned char u43;
};



void FUN_140623660(Object* apThis)
{
	apThis->u43 = 0;
	apThis->V14(0x80000000);
}
}   // namespace f4m_140623660

// @f4 0x140623960
namespace f4m_140623960 {
extern "C" void FUN_140d09c70(void* self, uint32_t count);
extern "C" void FUN_140624c10(void* a, void* b);
extern "C" uint32_t DAT_143717b94;
extern "C" uint32_t DAT_143717b98;
extern "C" char DAT_143717b90;

extern "C" void FUN_140623960(void* self)
{
    uint32_t count = DAT_143717b94 - DAT_143717b98;
    FUN_140d09c70(self, count);
    void* p = &self;
    FUN_140624c10(&DAT_143717b90, &p);
}
}   // namespace f4m_140623960

// @f4 0x1406239a0
namespace f4m_1406239a0 {
// src: PC_PDB_2019 0x1406239a0

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

enum CHARISMA_CHALLENGE_SUCCESS {
    CHARISMA_CHALLENGE_SUCCESS_NONE = -1
};

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSLoadGameBuffer {
public:
    unsigned int LoadVariableSizedValue();
    bool LoadFormID(unsigned int& arFormID);
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
};

class TESTopicInfo : public TESForm {
public:
    static void LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer);
};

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
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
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

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    Entry* GetNewEntry(Entry* table)
    {
Entry* found = 0;
 if (freeCount) {
 do {
 --lastFree;
 lastFree &= size - 1;
 Entry* entry = &table[lastFree];
 if (entry->IsEmpty())
 found = entry;
 } while (!found);
 --freeCount;
 }
 return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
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
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        typename Kernel::Entry* entry = this->Find(this->entries, Traits::Hasher::Hash(key), key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V>
class BSTHashMap {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

extern BSTHashMap<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS> DAT_143717b88;

void TESTopicInfo::LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uiCount; ++i) {
        unsigned int uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        const TESTopicInfo* pTopicInfo = dynamic_cast<TESTopicInfo*>(TESForm::GetFormByNumericID(uiFormID));
        CHARISMA_CHALLENGE_SUCCESS esuccess;
        apLoadGameBuffer->LoadDataEndian(&esuccess, 4, 4);
        DAT_143717b88.table.SetAt(pTopicInfo, esuccess);
    }
}
}   // namespace f4m_1406239a0

// @f4 0x140623c00
namespace f4m_140623c00 {
// TESTopicInfo::RevertStaticData: on revert, empties the per-info charisma challenge results and frees the
// per-info lists of child infos said.

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

class TESTopicInfo;
enum CHARISMA_CHALLENGE_SUCCESS
{
};

namespace BSContainer
{
    template <class Key, class Value>
    class HashMapDeleter
    {
    public:
        void operator()(Key& arKey, Value& arValue) const { delete arValue; }
    };
}

// BSTScatterTableKernel<...CHARISMA_CHALLENGE_SUCCESS...>::NoOpFunctor (empty; no decorated name in the symbols).
void FUN_14062be50(const TESTopicInfo* const& arKey, const CHARISMA_CHALLENGE_SUCCESS& arValue);

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    friend class TESTopicInfo;

    // Destroy every entry and keep the storage.
    void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    FUN_14062be50(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

private:
    template <class D>
    void KillTable(D& arDeleter, bool abFree);

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
template <class D>
void BSTScatterTableBase<Traits>::KillTable(D& arDeleter, bool abFree)
{
    if (pEntries)
    {
        entry_type* pEntry = pEntries;
        entry_type* pEnd = pEntries + uiCapacity;
        for (; pEntry < pEnd; ++pEntry)
        {
            if (pEntry->pNext)
            {
                arDeleter(pEntry->kKey, pEntry->kValue);
                pEntry->pNext = 0;
            }
        }
        if (abFree)
        {
            MemoryManager::Instance().Deallocate(pEntries, false);
            pEntries = 0;
            uiCapacity = 0;
        }
    }
    uiFree = uiCapacity;
    uiGood = uiCapacity;
}


typedef BSTScatterTableTraits<const TESTopicInfo*, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> >, 8>
    ChildInfoSaidTraits;
typedef BSTScatterTableTraits<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS, BSTScatterTableDefaultKVStorage> >, 8>
    CharismaChallengeTraits;

extern BSTScatterTableBase<ChildInfoSaidTraits> DAT_143717a70;          // the child form IDs said, per info
extern BSTScatterTableBase<CharismaChallengeTraits> DAT_143717b90;      // the charisma challenge results, per info

class BGSLoadGameBuffer;

class TESTopicInfo
{
public:
    static void RevertStaticData(BGSLoadGameBuffer* apBuffer);
};

// src: PC_PDB_2019 0x140623c00
void TESTopicInfo::RevertStaticData(BGSLoadGameBuffer*)
{
    DAT_143717b90.Clear();
    BSContainer::HashMapDeleter<const TESTopicInfo*, BSTArray<unsigned int, BSTArrayHeapAllocator>*> kDeleter;
    DAT_143717a70.KillTable(kDeleter, true);
}
}   // namespace f4m_140623c00

// @f4 0x140623ca0
namespace f4m_140623ca0 {
struct SaveReader
{
    const void* vtable;
    const void* data;
    uint64_t readState10;
    uint64_t readState18;
    uint32_t formatFlags;
    uint32_t position;
    uint32_t formId;
    uint32_t formType;
    uint64_t formState30;
    uint64_t formState38;
    uint32_t changeFlags;
};

struct TESTopicInfo
{
    typedef void (*VirtualFunction)();
    const VirtualFunction* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
    void* parentTopic;
    void* responses;
    void* conditions;
    void* responseData;
    uint16_t responseCount;
    uint8_t responseState;
    bool hasBeenSaid;
    uint16_t topicFlags;

    void AddChange(uint32_t change)
    {
        typedef void (*MarkChanged)(TESTopicInfo*, uint32_t);
        reinterpret_cast<MarkChanged>(vtable[13])(this, change);
    }

    void FUN_140623ca0(SaveReader* reader);
};

void FUN_140152a90(TESTopicInfo* form, SaveReader* reader);

void TESTopicInfo::FUN_140623ca0(SaveReader* reader)
{
    FUN_140152a90(this, reader);
    const uint32_t saidChange = 0x80000000u;
    const uint32_t flagsChange = 0x40000000u;
    if (reader->changeFlags & saidChange)
        hasBeenSaid = true;
    if ((static_cast<uint8_t>(reader->changeFlags >> 30) & uint8_t(1)) != 0)
    {
        AddChange(flagsChange);
        topicFlags |= uint16_t(0x4000);
    }
}
}   // namespace f4m_140623ca0

// @f4 0x140623d00
namespace f4m_140623d00 {
struct Arg1;
class Object;

struct Arg1
{
	char pad00[0x44];
	unsigned int u44;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned int);
	char pad08[0x3b];
	unsigned char u43;
	unsigned short u44;
};

void FUN_140152bb0();

void FUN_140623d00(Object* apThis, Arg1* apArg1)
{
	FUN_140152bb0();
	if ((apArg1->u44 & 0x80000000))
	{
	apThis->u43 = 0;
	}
	if (((unsigned char)(apArg1->u44 >> 0x1e) & 1))
	{
	apThis->V14(0x40000000);
	apThis->u44 = apThis->u44 & 0xbfff;
	}
}
}   // namespace f4m_140623d00

// @f4 0x140623d60
namespace f4m_140623d60 {
uint64_t FUN_140623f50();
uint64_t FUN_140d74610(uint64_t);
uint64_t FUN_141b427f0(uint64_t, uint64_t);
uint64_t FUN_141b41e70(uint64_t, uint64_t);

extern uint64_t DAT_145aa4388;
extern uint64_t DAT_143717a40;
extern uint64_t DAT_143717a58;
extern uint64_t DAT_143717a10;
extern uint64_t DAT_143717a28;

uint8_t FUN_140623d60(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_140623f50();
    if (!(static_cast<uint8_t>(callResult1) != 0)) {
        const uint64_t value2 = DAT_145aa4388;
        const uint64_t callResult2 = FUN_140d74610(value2);
        if (!(static_cast<uint32_t>(callResult2) != 0)) {
            const uint64_t value4 = DAT_143717a10;
            const uint64_t callResult3 = FUN_141b427f0(arg2, value4);
            const uint64_t value6 = DAT_143717a28;
            const uint64_t callResult4 = FUN_141b41e70(arg3, value6);
            return 0;
        }
        const uint64_t value4 = DAT_143717a40;
        const uint64_t callResult3 = FUN_141b427f0(arg2, value4);
        const uint64_t value6 = DAT_143717a58;
        const uint64_t callResult4 = FUN_141b41e70(arg3, value6);
        return 0;
    }
    return 1;
}
}   // namespace f4m_140623d60

// @f4 0x140623df0
namespace f4m_140623df0 {
struct Node
{
    uint8_t unknown000[0x30];
    Node* unknown030;
    uint8_t unknown038[0x10];
    void* unknown048;
};

void FUN_14061f190(void*, void*);

void* FUN_140623df0(Node* object, void* value)
{
    Node* next = object->unknown030;
    while (next != NULL)
    {
        object = next;
        next = next->unknown030;
    }
    if (value != NULL)
    {
        FUN_14061f190(value, object->unknown048);
        return value;
    }
    return &object->unknown048;
}
}   // namespace f4m_140623df0

// @f4 0x140623e80
namespace f4m_140623e80 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_140623e80(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140623e80

// @f4 0x140623eb0
namespace f4m_140623eb0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140623eb0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140623eb0

// @f4 0x140623ef0
namespace f4m_140623ef0 {
// The object that is configured by the two calls.  src: reasoned name
struct ConfigObject;

// An owner that holds the object pointer by pointer.  src: reasoned name
struct ConfigOwner {
    ConfigObject** object;  // +0x00
};

// The argument that supplies the first value.  src: reasoned name
struct ConfigArg {
    void* value;  // +0x00
};

// Stores a value on the object.  src: reasoned name
extern "C" void FUN_140d09aa0(ConfigObject* object, void* value, uint32_t flags);

// Applies the second batch of settings to the object.  src: reasoned name
extern "C" void FUN_140d09eb0(ConfigObject* object, void* value, uint32_t first, uint32_t second, uint32_t third);

// Configures the object owned by the slot.  src: reasoned name
int ConfigureObject(ConfigOwner* self, ConfigArg* arg, void* value)
{
    FUN_140d09aa0(*self->object, arg->value, 0);
    FUN_140d09eb0(*self->object, value, 4, 4, 0);
    return 1;
}
}   // namespace f4m_140623ef0

// @f4 0x140623ff0
namespace f4m_140623ff0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140623ff0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140623ff0
