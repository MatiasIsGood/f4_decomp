// src/f4staging/f4blk_141340000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x14134c3e0
namespace f4m_14134c3e0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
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
        new (&entry.first) K(key);
        new (&entry.second) V(value);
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

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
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
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14134e6e0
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

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            FUN_141352920();
    }

protected:
    ~BSTScatterTableBase();

private:
    void FUN_141352920();
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits> {
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTable<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class IVirtualMachine;
}
class TESQuest;
TESForm* FUN_140152c90(unsigned int auiFormID);

namespace GameScript {
struct SuspendedScript;

namespace {
class WaitingOnQuestStageItemScripts : public BSIntrusiveRefCounted {
public:
    WaitingOnQuestStageItemScripts(TESQuest* apQuest, unsigned int auiStage);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void FUN_1413513e0(unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    BSTArray<SuspendedScript, BSTArrayHeapAllocator> unk08;
    BSTHashMap<unsigned int, bool, BSTDefaultScatterTable> unk20;
    uint64_t unk50;
};
}

namespace QuestMgrInternal {
class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    bool AddWaitingScript(unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    unsigned int uiQuestFormID;
    BSTHashMap<unsigned int, BSTSmartPointer<WaitingOnQuestStageItemScripts>, BSTDefaultScatterTable> kStages;
};

// src: PC_PDB_2019 0x14134c3e0
bool WaitingOnQuestStageScripts::AddWaitingScript(unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    BSTSmartPointer<WaitingOnQuestStageItemScripts> pwaitingScripts;
    if (!kStages.GetAt(auiStageToWaitFor, pwaitingScripts) || !pwaitingScripts) {
        TESForm* form = FUN_140152c90(uiQuestFormID);
        if (form->cFormType == 0x50) {
            pwaitingScripts = new WaitingOnQuestStageItemScripts(reinterpret_cast<TESQuest*>(form), auiStageToWaitFor);
            kStages.SetAt(auiStageToWaitFor, pwaitingScripts);
        }
    }
    if (pwaitingScripts)
        pwaitingScripts->FUN_1413513e0(auiStackID, apVM);
    return pwaitingScripts.pPtr != 0;
}
}
}
}   // namespace f4m_14134c3e0

// @f4 0x14134c600
namespace f4m_14134c600 {
namespace BSCRC32 {
void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void*, bool);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct BSIntrusiveRefCounted {
    mutable long refCount;
};

namespace GameScript {
struct PendingStackTable;
struct SuspendedScriptArray;
}

void FUN_1401249a0(GameScript::PendingStackTable*);
void FUN_14134f750(GameScript::SuspendedScriptArray*);

namespace GameScript {
struct PendingStackTable {
    unsigned long long tableState[5];
    ~PendingStackTable() { FUN_1401249a0(this); }
};

struct SuspendedScriptArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~SuspendedScriptArray() { FUN_14134f750(this); }
};

namespace {
struct WaitingOnQuestStageItemScripts : BSIntrusiveRefCounted {
    SuspendedScriptArray kSuspendedScripts;
    unsigned long long kPendingStacksBase;
    PendingStackTable kPendingStacks;
    unsigned int uiPendingItems;

    static void operator delete(void* memory) {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }
};
}
}

void FUN_14134b960(GameScript::WaitingOnQuestStageItemScripts*, unsigned int);

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* next = other.pointer;
        if (next != pointer) {
            if (next)
                _InterlockedIncrement(&next->refCount);
            Release();
            pointer = next;
        }
        return *this;
    }
    ~BSTSmartPointer() { Release(); }
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    void Release() {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }

    T* pointer;
};

struct StageEntry {
    unsigned int stage;
    BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts> scripts;
    StageEntry* next;
};

struct StageTableKernel {
    struct AlwaysMatchFunctor {};

    const StageEntry* FindEntry(const StageEntry* table, unsigned int hash, unsigned int stage) const {
        const StageEntry* result = nullptr;
        if (table) {
            const StageEntry* entry = table + ((capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->stage == stage) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        return result;
    }

    bool GetAt(const StageEntry* table, unsigned int hash, unsigned int stage,
               BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts>& scripts) const {
        const StageEntry* entry = FindEntry(table, hash, stage);
        const bool found = entry != nullptr;
        if (found)
            scripts = entry->scripts;
        return found;
    }

    void Remove(const unsigned int& stage);

    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    StageEntry* end;
    unsigned long long reservedAllocator;
    StageEntry* entries;
};

bool FUN_14134d320(StageTableKernel*, StageEntry*, unsigned int, const unsigned int&,
                   const StageTableKernel::AlwaysMatchFunctor&);

inline void StageTableKernel::Remove(const unsigned int& stage) {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, stage, 0);
    const StageTableKernel::AlwaysMatchFunctor match;
    FUN_14134d320(this, entries, hash, stage, match);
}

struct StageMap {
    unsigned long long reserved;
    StageTableKernel table;
};

namespace GameScript {
namespace QuestMgrInternal {
class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    void ClearWait(unsigned int auiStageToWaitFor, unsigned int auiStackID);

private:
    unsigned int uiQuestFormID;
    StageMap kStages;
};

// src: PC_PDB_2019 0x14134c600
void WaitingOnQuestStageScripts::ClearWait(unsigned int auiStageToWaitFor, unsigned int auiStackID) {
    StageTableKernel& table = kStages.table;
    const unsigned int stage = auiStageToWaitFor;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, stage, 0);
    BSTSmartPointer<WaitingOnQuestStageItemScripts> scripts;
    if (table.GetAt(table.entries, hash, stage, scripts) && scripts) {
        FUN_14134b960(scripts.operator->(), auiStackID);
        if (scripts->kSuspendedScripts.size == 0)
            table.Remove(auiStageToWaitFor);
    }
}
}
}
}   // namespace f4m_14134c600

// @f4 0x14134c720
namespace f4m_14134c720 {
namespace BSCRC32 {
void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void*, bool);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct BSIntrusiveRefCounted {
    mutable long refCount;
};

namespace GameScript {
struct PendingStackTable;
struct SuspendedScriptArray;
}

void FUN_1401249a0(GameScript::PendingStackTable*);
void FUN_14134f750(GameScript::SuspendedScriptArray*);

namespace GameScript {
struct PendingStackTable {
    unsigned long long tableState[5];
    ~PendingStackTable() { FUN_1401249a0(this); }
};

struct SuspendedScriptArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~SuspendedScriptArray() { FUN_14134f750(this); }
};

namespace {
struct WaitingOnQuestStageItemScripts : BSIntrusiveRefCounted {
    SuspendedScriptArray kSuspendedScripts;
    unsigned long long kPendingStacksBase;
    PendingStackTable kPendingStacks;
    unsigned int uiPendingItems;

    static void operator delete(void* memory) {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }
};
}
}

void FUN_14134ba60(GameScript::WaitingOnQuestStageItemScripts*, unsigned int);

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* next = other.pointer;
        if (next != pointer) {
            if (next)
                _InterlockedIncrement(&next->refCount);
            Release();
            pointer = next;
        }
        return *this;
    }
    ~BSTSmartPointer() { Release(); }
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    void Release() {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }

    T* pointer;
};

struct StageEntry {
    unsigned int stage;
    BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts> scripts;
    StageEntry* next;
};

struct StageTableKernel {
    struct AlwaysMatchFunctor {};

    const StageEntry* FindEntry(const StageEntry* table, unsigned int hash, unsigned int stage) const {
        const StageEntry* result = nullptr;
        if (table) {
            const StageEntry* entry = table + ((capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->stage == stage) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        return result;
    }

    bool GetAt(const StageEntry* table, unsigned int hash, unsigned int stage,
               BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts>& scripts) const {
        const StageEntry* entry = FindEntry(table, hash, stage);
        const bool found = entry != nullptr;
        if (found)
            scripts = entry->scripts;
        return found;
    }

    void Remove(const unsigned int& stage);

    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    StageEntry* end;
    unsigned long long reservedAllocator;
    StageEntry* entries;
};

bool FUN_14134d320(StageTableKernel*, StageEntry*, unsigned int, const unsigned int&,
                   const StageTableKernel::AlwaysMatchFunctor&);

inline void StageTableKernel::Remove(const unsigned int& stage) {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, stage, 0);
    const StageTableKernel::AlwaysMatchFunctor match;
    FUN_14134d320(this, entries, hash, stage, match);
}

struct StageMap {
    unsigned long long reserved;
    StageTableKernel table;
};

namespace GameScript {
namespace QuestMgrInternal {
class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    void HandleItemDone(unsigned int auiStageToWaitFor, unsigned int auiStackID);

private:
    unsigned int uiQuestFormID;
    StageMap kStages;
};

// src: PC_PDB_2019 0x14134c720
void WaitingOnQuestStageScripts::HandleItemDone(unsigned int auiStageToWaitFor, unsigned int auiStackID) {
    StageTableKernel& table = kStages.table;
    const unsigned int stage = auiStageToWaitFor;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, stage, 0);
    BSTSmartPointer<WaitingOnQuestStageItemScripts> scripts;
    if (table.GetAt(table.entries, hash, stage, scripts) && scripts) {
        FUN_14134ba60(scripts.operator->(), auiStackID);
        if (scripts->kSuspendedScripts.size == 0)
            table.Remove(auiStageToWaitFor);
    }
}
}
}
}   // namespace f4m_14134c720

// @f4 0x14134cba0
namespace f4m_14134cba0 {
struct BSIntrusiveRefCounted
{
    volatile long uiRefCount;
};

namespace BSScript
{

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        data.pComplexType = 0;
        data.eRawType = aeType;
    }

    union
    {
        void* pComplexType;
        RawType eRawType;
    } data;
};

class Variable
{
public:
    explicit Variable(bool abValue) : varType(TypeInfo::kNone)
    {
        data.pValue = 0;
        SetBool(abValue);
    }
    void SetBool(bool abValue)
    {
        varType = TypeInfo(TypeInfo::kBool);
        if (abValue)
            data.uiValue = 1;
        else
            data.uiValue = 0;
    }
    ~Variable() { Cleanup(); }

private:
    void Cleanup();

    TypeInfo varType;
    union Value
    {
        void* pValue;
        uint64_t uiValue;
        bool bValue;
    };
    Value data;
};

class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arReturnValue);
};

}

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace GameScript
{

struct ScriptWithStage
{
    uint64_t uiStage;
    uint32_t uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};

// The waiting script list: a heap array of scripts with their owning virtual machine.
class ScriptArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    ScriptWithStage& operator[](uint32_t auiIndex) { return static_cast<ScriptWithStage*>(data)[auiIndex]; }
    static void DestructItems(ScriptWithStage* apItems, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            apItems->~ScriptWithStage();
            ++apItems;
        }
    }
    void Clear()
    {
        if (data)
        {
            DestructItems(static_cast<ScriptWithStage*>(data), size);
            Deallocate();
            size = 0;
        }
    }
};

namespace QuestMgrInternal
{

class WaitingOnProcessEventScripts : public BSIntrusiveRefCounted
{
public:
    void ResumeAllScripts(bool abQuestStarted);

    ScriptArray kScripts;
};

// Hands every waiting script its latent result, then empties the list.
// src: PC_PDB_2019 0x14134cba0
void WaitingOnProcessEventScripts::ResumeAllScripts(bool abQuestStarted)
{
    for (uint32_t i = 0; i < kScripts.GetSize(); ++i)
    {
        ScriptWithStage& kScript = kScripts[i];
        kScript.spVM->ReturnFromLatent(kScript.uiStackID, BSScript::Variable(abQuestStarted));
    }
    kScripts.Clear();
}

}
}
}   // namespace f4m_14134cba0

// @f4 0x14134cef0
namespace f4m_14134cef0 {
struct FuncBase_14134cef0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14134cef0 {
    ~SmallBufGuard_14134cef0() {}
};

struct ScrapFunc_14134cef0 {
    void* storage[3];
    FuncBase_14134cef0* impl;

    ScrapFunc_14134cef0() : impl(0) {}
    ScrapFunc_14134cef0(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14134cef0() : SmallBufGuard_14134cef0());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14134cef0*>(storage);
    }
    ~ScrapFunc_14134cef0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14134cef0*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern void* DAT_145adcfc0;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct HandlePolicy_14134cef0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14134cef0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14134cef0 {
    CallbackObj_14134cef0* ptr;
    SmartPtr_14134cef0() : ptr(0) {}
    ~SmartPtr_14134cef0() {
        CallbackObj_14134cef0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Visitor_14134cef0 {
    HandlePolicy_14134cef0* handlePolicy;
    void* vm;

    // Dispatches a Papyrus event for the visited form object.
    // src: PC_PDB_2019 0x14134cef0
    uint32_t Visit(const void* obj);
};

uint32_t Visitor_14134cef0::Visit(const void* obj) {
    uint64_t handle = handlePolicy->GetHandleForObject(0xa0, obj);
    ScrapFunc_14134cef0 filterFunc;
    ScrapFunc_14134cef0 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
    SmartPtr_14134cef0 callback;
    FUN_141374fb0(vm, handle, &DAT_145adcfc0, &argFunc, &filterFunc, &callback);
    return 1;
}
}   // namespace f4m_14134cef0
