// src/f4staging/f4blk_140590000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x14059d080
namespace f4m_14059d080 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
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

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSSceneActionTimer;

typedef BSTScatterTableTraits<const BGSSceneActionTimer*, uint16_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSSceneActionTimer*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSSceneActionTimer*, uint16_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> DAT_143714aa8;        // BGSSceneActionTimer -> quest stage

// src: PC_PDB_2019
class BGSSceneActionTimer
{
public:
    void SetQuestStage(uint16_t ausQuestStage);
};

extern const uint16_t DAT_142cbbbc0;    // the "no quest stage" value (0xffff)

// src: PC_PDB_2019 0x14059d080
void BGSSceneActionTimer::SetQuestStage(uint16_t ausQuestStage)
{
    if (ausQuestStage != DAT_142cbbbc0)
        DAT_143714aa8.SetAt(this, ausQuestStage);
    else
        DAT_143714aa8.Remove(this);
}
}   // namespace f4m_14059d080

// @f4 0x14059d1f0
namespace f4m_14059d1f0 {
// src: RTTI .?AVBGSSceneActionTimer@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneActionTimer {
public:
    virtual uint32_t FUN_14059d1f0();  // vtable slot 8
};

// Returns the constant 2 for this class.
uint32_t BGSSceneActionTimer::FUN_14059d1f0()
{
    return 2;
}
}   // namespace f4m_14059d1f0

// @f4 0x14059d240
namespace f4m_14059d240 {
// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

namespace REFREventCallbacks
{
    // src: PC_PDB_2019 (REFREventCallbacks::IEventCallback: told the results of a reference event)
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback() {}

        void* operator new(size_t auiSize) throw() { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };
}

namespace TESObjectREFR_Events
{
    void SendSceneAction(unsigned int auiSceneID, unsigned int auiActionID, unsigned int auiQuestID, unsigned int auiActorID,
                         unsigned short ausStage, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& arspCallback) throw();
}

class TESQuest;

// src: PC_PDB_2019 (BGSScene: its parent quest at 0xa8)
class BGSScene : public TESForm
{
public:
    char cSceneData[0xa8 - 0x20];
    TESQuest* pParentQuest;   // 0xa8
};

namespace
{
    // Takes the results of a scene action event back to the scene action.
    class SceneActionResultsCallBack : public REFREventCallbacks::IEventCallback
    {
    public:
        SceneActionResultsCallBack(unsigned int auiSceneID, unsigned int auiActionID) : uiSceneID(auiSceneID), uiActionID(auiActionID) {}

        unsigned int uiSceneID;    // 0x10
        unsigned int uiActionID;   // 0x14
    };
}

// src: PC_PDB_2019 (BGSSceneAction: the actor alias at 0x8, flags at 0x14, the action index at 0x18 (30 bits), the
// started and ending flags at 0x2c)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual bool IsDone() throw();   // slot 6 (name assumed)

    unsigned int uiActorID;      // 0x08
    char cData0c[0x14 - 0xc];
    unsigned char ucFlags;       // 0x14
    char cPad15[3];
    unsigned int uiIndex : 30;   // 0x18
    unsigned int uiIndexFlags : 2;
    char cData1c[0x2c - 0x1c];
    bool bStarted;               // 0x2c
    bool bEnding;                // 0x2d
};

// src: PC_PDB_2019 (BGSSceneActionTimer)
class BGSSceneActionTimer : public BGSSceneAction
{
public:
    virtual void EndAction(BGSScene* apParentScene);

    unsigned short GetQuestStage() const throw();
};

// Ends the timer: while it is ending only its state is reset; otherwise, the first time, the scene action event is sent.
// src: PC_PDB_2019 0x14059d240
void BGSSceneActionTimer::EndAction(BGSScene* apParentScene)
{
    if (bEnding)
    {
        ucFlags &= ~1;
        if (!IsDone())
            ucFlags |= 2;
        bStarted = false;
        bEnding = false;
    }
    else if (!bStarted)
    {
        BSTSmartPointer<REFREventCallbacks::IEventCallback> spCallback(new SceneActionResultsCallBack(apParentScene->iFormID, uiIndex));
        const unsigned int uiActor = uiActorID;
        const unsigned int uiQuestID = reinterpret_cast<TESForm*>(apParentScene->pParentQuest)->iFormID;
        const unsigned int uiActionID = uiIndex;
        const unsigned int uiSceneID = apParentScene->iFormID;
        TESObjectREFR_Events::SendSceneAction(uiSceneID, uiActionID, uiQuestID, uiActor, GetQuestStage(), spCallback);
        bStarted = true;
    }
}
}   // namespace f4m_14059d240

// @f4 0x14059d3b0
namespace f4m_14059d3b0 {
// Resets the timer action: the values at +0x28, +0x2C and +0x2D to zero, then the scene action's own reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    void FUN_1405978d0();   // the scene action's own reset at slot 0B
    void FUN_1405978f0();   // the scene action's own reset at slot 0D
};

// src: RTTI (BGSSceneActionTimer); the fields are named by their offset
class BGSSceneActionTimer : public BGSSceneAction
{
public:
    void FUN_14059d3b0();

    unsigned char unknown008[0x20];
    uint32_t unknown028;   // 028
    bool unknown02C;       // 02C
    bool unknown02D;       // 02D
    unsigned char unknown02E[0x2];
    uint32_t unknown030;   // 030
};

void BGSSceneActionTimer::FUN_14059d3b0()
{
    unknown028 = 0;
    unknown02C = false;
    unknown02D = false;
    BGSSceneAction::FUN_1405978f0();
}
}   // namespace f4m_14059d3b0

// @f4 0x14059d3d0
namespace f4m_14059d3d0 {
struct Object;

struct Member28_Object
{
	char data[0x4];
};

struct Member2c_Object
{
	char data[0x1];
};

struct Member2d_Object
{
	char data[0x3];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	Member2c_Object k2c;
	Member2d_Object k2d;
	Member30_Object k30;
};

void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);
void FUN_1405977c0(Object*, unsigned __int64, unsigned __int64);

void FUN_14059d3d0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_140d06e20(auiArg2, &apThis->k28, 4, 4);
	FUN_140d06e20(auiArg2, &apThis->k2d, 1, 1);
	FUN_140d06e20(auiArg2, &apThis->k2c, 1, 1);
	FUN_1405977c0(apThis, auiArg1, auiArg2);
	FUN_140d06e20(auiArg2, &apThis->k30, 4, 4);
}
}   // namespace f4m_14059d3d0

// @f4 0x14059d460
namespace f4m_14059d460 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);
extern "C" void FUN_140597830(void* self, void* dst);

struct Src_14059d460 {
    uint8_t unk00[0x28];
    float f28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e[2];
    float f30;
};

struct Dst_14059d460 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_14059d460(Src_14059d460* src, Dst_14059d460* dst)
{
    uint32_t idx = dst->size + 4;
    float f = src->f28;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint8_t b1 = src->unk2d;
    idx += 1;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    dst->data[dst->size] = b1;
    dst->size = idx;

    uint8_t b2 = src->unk2c;
    idx += 1;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    dst->data[dst->size] = b2;
    dst->size = idx;

    FUN_140597830(src, dst);

    idx = dst->size + 4;
    float f2 = src->f30;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f2;
    dst->size = idx;
}
}   // namespace f4m_14059d460

// @f4 0x14059d550
namespace f4m_14059d550 {
// Resets the timer action: the values at +0x28, +0x2C, +0x2D and +0x30 to zero, then the scene action's own reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    void FUN_1405978d0();   // the scene action's own reset at slot 0B
    void FUN_1405978f0();   // the scene action's own reset at slot 0D
};

// src: RTTI (BGSSceneActionTimer); the fields are named by their offset
class BGSSceneActionTimer : public BGSSceneAction
{
public:
    void FUN_14059d550();

    unsigned char unknown008[0x20];
    uint32_t unknown028;   // 028
    bool unknown02C;       // 02C
    bool unknown02D;       // 02D
    unsigned char unknown02E[0x2];
    uint32_t unknown030;   // 030
};

void BGSSceneActionTimer::FUN_14059d550()
{
    unknown028 = 0;
    unknown02C = false;
    unknown02D = false;
    unknown030 = 0;
    BGSSceneAction::FUN_1405978d0();
}
}   // namespace f4m_14059d550

// @f4 0x14059d570
namespace f4m_14059d570 {
struct TypedEntry_59d570_14059d570
{
    uint8_t unk00[0x18];
    uint32_t typeId;
    uint8_t unk1C[0x2d - 0x1c];
    uint8_t marked;
};

struct TypedEntryOwner_59d570_14059d570
{
    uint8_t unk00[0x90];
    TypedEntry_59d570_14059d570** entries;
    uint8_t unk98[0xa0 - 0x98];
    uint32_t entryCount;
};

TypedEntryOwner_59d570_14059d570* FUN_140152c90(void* key);

void FUN_14059d570(void* key, uint32_t typeId)
{
    TypedEntryOwner_59d570_14059d570* owner = FUN_140152c90(key);
    if (owner == 0)
        return;

    uint32_t count = owner->entryCount;
    uint32_t index = 0;
    if (count == 0)
        return;

    TypedEntry_59d570_14059d570** cursor = owner->entries;
    do
    {
        TypedEntry_59d570_14059d570* entry = *cursor;
        if ((entry->typeId & 0x3fffffff) == typeId)
        {
            TypedEntry_59d570_14059d570* match = owner->entries[index];
            if (match != 0)
                match->marked = 1;
            return;
        }
        ++index;
        ++cursor;
    } while (index < count);
}
}   // namespace f4m_14059d570

// @f4 0x14059d620
namespace f4m_14059d620 {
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
int FUN_14059d620(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14059d620

// @f4 0x14059d650
namespace f4m_14059d650 {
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
int FUN_14059d650(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14059d650

// @f4 0x14059d690
namespace f4m_14059d690 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14059d690(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14059d690

// @f4 0x14059d710
namespace f4m_14059d710 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14059d710(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14059d710

// @f4 0x14059d7a0
namespace f4m_14059d7a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_14059d7a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14059d7a0

// @f4 0x14059d7f0
namespace f4m_14059d7f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14059d7f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14059d7f0

// @f4 0x14059d870
namespace f4m_14059d870 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14059d870(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14059d870

// @f4 0x14059d890
namespace f4m_14059d890 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14059d890(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14059d890

// @f4 0x14059d8e0
namespace f4m_14059d8e0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14059d8e0: hash a 64-bit value with the supplied seed.
uint32_t FUN_14059d8e0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14059d8e0

// @f4 0x14059d900
namespace f4m_14059d900 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14059d900(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_14059d900

// @f4 0x14059d920
namespace f4m_14059d920 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_14059d920(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14059d920

// @f4 0x14059d9f0
namespace f4m_14059d9f0 {
struct MapKey;

// One slot of a hash map keyed by pointers; an unused slot has a null next.
struct HashEntry
{
    MapKey* key;
    uint16_t value;   // 0x08
    HashEntry* next;  // 0x10
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint8_t pad08[8];
    HashEntry* sentinel;  // 0x10 (end of chain)

    bool FUN_14059d9f0(HashEntry* entries, uint32_t hash, MapKey* const* key, uint16_t* value);
};

// Looks the key up in the given buckets; on success copies its value out.
bool HashMap::FUN_14059d9f0(HashEntry* entries, uint32_t hash, MapKey* const* key, uint16_t* value)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != sentinel);
        }
    }
    bool result = found != 0;
    if (result)
        *value = found->value;
    return result;
}
}   // namespace f4m_14059d9f0

// @f4 0x14059da60
namespace f4m_14059da60 {
struct TableKey { uint64_t value; };
struct TableValue { void* object; };

struct TableEntry
{
    TableKey key;
    TableValue value;
    TableEntry* next;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(TableEntry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

struct ScatterTable
{
    uint32_t capacityLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    TableEntry* chainEnd;
    MemoryManager* allocator;
    TableEntry* entries;

    void FUN_14059da60(void (*dispose)(TableKey&, TableValue&), bool releaseStorage);
};

void ScatterTable::FUN_14059da60(void (*dispose)(TableKey&, TableValue&), bool releaseStorage)
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                dispose(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (releaseStorage)
        {
            FreeEntries(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    nextFree = capacity;
}
}   // namespace f4m_14059da60

// @f4 0x14059db20
namespace f4m_14059db20 {
// BSTScatterTable<uint64_t, uint16_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint16_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint16_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_14059e4e0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint16_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_14059db20(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint16_t*    value);
};

bool BSTScatterTable::FUN_14059db20(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint16_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_14059e4e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14059db20

// @f4 0x14059dc90
namespace f4m_14059dc90 {
// BSTScatterTableBase<BGSSceneActionTimer const*, unsigned short>::SetAtImpl<NoOpPreviousValueFunctor>  // src: PDB 1.10.155
// Inserts a key into the scatter table, rehashing until the insertion succeeds.

struct SceneActionTimerTable {
    char reserved[0x20];
    void* pTable;  // src: PDB 1.10.155
};

extern "C" void FUN_141b10830(uint32_t* outCrc, uint64_t key, int seed);
extern "C" bool FUN_14059db20(SceneActionTimerTable* table, void* pTable,
                              uint32_t crc, const void** aKey, uint16_t* aValue,
                              void* previousValue);
extern "C" void FUN_14059e700(SceneActionTimerTable* table);

bool FUN_14059dc90(SceneActionTimerTable* table, const void** aKey,
                   uint16_t* aValue, void* previousValue)
{
    uint32_t crc;
    FUN_141b10830(&crc, (uint64_t)*aKey, 0);
    uint32_t hash = crc;

    bool inserted = FUN_14059db20(table, table->pTable, hash, aKey, aValue, previousValue);
    while (!inserted)
    {
        FUN_14059e700(table);
        inserted = FUN_14059db20(table, table->pTable, hash, aKey, aValue, previousValue);
    }
    return inserted;
}
}   // namespace f4m_14059dc90

// @f4 0x14059de40
namespace f4m_14059de40 {
extern "C" void* DAT_142cb7c48;
extern "C" __declspec(dllimport) int __cdecl strncpy_s(char* dest, size_t destSize, const char* src, size_t count);
extern "C" void FUN_140434400(void* self);

struct SceneActionResultsCallBack_14059de40 {
    void* vtable;
    char name[0x50];
    uint64_t unk58;
};

extern "C" SceneActionResultsCallBack_14059de40* FUN_14059de40(SceneActionResultsCallBack_14059de40* self, const char* src)
{
    self->unk58 = 0;
    self->vtable = &DAT_142cb7c48;
    strncpy_s(self->name, 0x50, src, 0x4F);
    FUN_140434400(self);
    return self;
}
}   // namespace f4m_14059de40

// @f4 0x14059df10
namespace f4m_14059df10 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14059e690(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14059df10(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14059e690(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14059df10
