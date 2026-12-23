// src/f4staging/f4blk_1405a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSimpleList.h"

// @f4 0x1405a00b0
namespace f4m_1405a00b0 {
extern "C" void* DAT_142cb7de0;
extern "C" void* DAT_142c178f8;
extern "C" void FUN_140434400(void* self);

struct Cls_1405a00b0 {
    void* vtable;
    char name[0x50];
    void* unk58;
};

extern "C" Cls_1405a00b0* FUN_1405a00b0(Cls_1405a00b0* self, const char* src)
{
    self->unk58 = nullptr;
    self->vtable = &DAT_142cb7de0;
    strncpy_s(self->name, 0x50, src, 0x4F);
    FUN_140434400(self);
    return self;
}
}   // namespace f4m_1405a00b0

// @f4 0x1405a0180
namespace f4m_1405a0180 {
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

void FUN_1405a0880(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1405a0180(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1405a0880(entry, &entry->owner);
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
}   // namespace f4m_1405a0180

// @f4 0x1405a0280
namespace f4m_1405a0280 {
extern void* DAT_142cb7de0[];
void FUN_140434490(void* apThis);
void FUN_140434360(void* apThis);

void FUN_1405a0280(void** apThis)
{
	*apThis = DAT_142cb7de0;
	FUN_140434490(apThis);
	FUN_140434360(apThis);
}
}   // namespace f4m_1405a0280

// @f4 0x1405a02e0
namespace f4m_1405a02e0 {
extern "C" void* FUN_140152c90(uint32_t id);

struct Obj_1405a02e0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct Res_1405a02e0 {
    uint8_t unk00[0x28];
    uint8_t flags;
    uint8_t unk29[0x07];
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t count;
};

extern "C" void FUN_1405a02e0(Obj_1405a02e0* self)
{
    uint32_t index = self->unk14;
    Res_1405a02e0* res = static_cast<Res_1405a02e0*>(FUN_140152c90(self->unk10));
    if (res != nullptr && (res->flags & 1) != 0 && res->count > index) {
        void** items = static_cast<void**>(res->unk30);
        uint8_t* item = static_cast<uint8_t*>(items[index]);
        if (item != nullptr) {
            item[0x14] = 1;
        }
    }
}
}   // namespace f4m_1405a02e0

// @f4 0x1405a0320
namespace f4m_1405a0320 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1405a0320(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405a0320

// @f4 0x1405a0370
namespace f4m_1405a0370 {
void FUN_140434490(void* object);
extern const void* const DAT_142cb7de0[];
void FUN_140434360(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfScenePhaseResultsCallBack; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfScenePhaseResultsCallBack(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb7de0;
    FUN_140434490(object);
    FUN_140434360(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a0370

// @f4 0x1405a03e0
namespace f4m_1405a03e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404340a0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405a03e0(void* object, uint32_t flags)
{
    FUN_1404340a0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405a03e0

// @f4 0x1405a0450
namespace f4m_1405a0450 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1405a0450(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405a0450

// @f4 0x1405a04c0
namespace f4m_1405a04c0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace REFREventCallbacks
{
class IEventCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IEventCallback();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

class IEventCallbackFactory
{
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const = 0;
};

template <class T>
class ConcreteEventCallbackFactory : public IEventCallbackFactory
{
public:
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const;
};

template <class T>
void ConcreteEventCallbackFactory<T>::Create(BSTSmartPointer<IEventCallback>& apNewObj) const
{
    apNewObj = new T();
}
}

namespace
{
class ScenePhaseResultsCallBack : public REFREventCallbacks::IEventCallback
{
public:
    ScenePhaseResultsCallBack() : uiUnk10(0), uiUnk14(0) {}
    virtual ~ScenePhaseResultsCallBack();
    unsigned int uiUnk10;
    unsigned int uiUnk14;
};
}

// src: PC_PDB_2019 0x1405a04c0
template class REFREventCallbacks::ConcreteEventCallbackFactory<ScenePhaseResultsCallBack>;
}   // namespace f4m_1405a04c0

// @f4 0x1405a0560
namespace f4m_1405a0560 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1405a0560(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405a0560

// @f4 0x1405a05c0
namespace f4m_1405a05c0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1405a05c0(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405a05c0

// @f4 0x1405a0620
namespace f4m_1405a0620 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_1405a0620(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_1405a0620

// @f4 0x1405a06c0
namespace f4m_1405a06c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405a06c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405a06c0

// @f4 0x1405a06d0
namespace f4m_1405a06d0 {
struct ScatterSlot {
    void* key;
    void* value;
    void* link;
};

struct ScatterState {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t count;
    uint32_t hint;
};

// src: reasoned name; masked probe of scatter-table slots beside BSTScatterTable::Grow at 0x1405a0900.
ScatterSlot* FindFreeScatterSlot(ScatterState* state, ScatterSlot* slots) {
    ScatterSlot* result = nullptr;
    if (state->count == 0) {
        return result;
    }
    uint32_t mask = state->capacity - 1;
    size_t hint = state->hint;
    do {
        uint32_t index = uint32_t(hint - 1) & mask;
        hint = index;
        ScatterSlot* slot = &slots[index];
        state->hint = uint32_t(hint);
        if (slot->link == nullptr) {
            result = slot;
        }
    } while (result == nullptr);
    --state->count;
    return result;
}
}   // namespace f4m_1405a06d0

// @f4 0x1405a0730
namespace f4m_1405a0730 {
struct ObjectWithPointer58 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  void *pointer58;
};

void *FUN_1405a0730(ObjectWithPointer58 *object) { return object->pointer58; }
}   // namespace f4m_1405a0730

// @f4 0x1405a0740
namespace f4m_1405a0740 {
extern void* DAT_1459daae0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459daae0.
void* FUN_1405a0740()
{
    return &DAT_1459daae0;
}
}   // namespace f4m_1405a0740

// @f4 0x1405a0750
namespace f4m_1405a0750 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_1405a0750(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1405a0750

// @f4 0x1405a07e0
namespace f4m_1405a07e0 {
// Storage interface used by the save/load stream. The Read method occupies
// virtual slot 4 of its vtable. // src: reasoned
struct BSStorage
{
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Slot3() {}
    virtual int Read(unsigned int aSize, unsigned char* aBuffer) { return 0; }
};

// Compact three-byte numeric form ID as stored in the save file. // src: PDB 1.10.155
struct BGSNumericIDIndex
{
    unsigned char cData1;
    unsigned char cData2;
    unsigned char cData3;
};

// Scene-phase result callback state. // src: PDB 1.10.155
struct ScenePhaseResultsCallBack
{
    char pad0[0x10];
    unsigned int uiSceneFormID;
    unsigned int uiPhaseID;
};

extern "C" {
    char FUN_140434350(ScenePhaseResultsCallBack* apThis, BSStorage* apStorage);
    unsigned int FUN_140cff490(BGSNumericIDIndex* apIndex);
}

// `anonymous namespace'::ScenePhaseResultsCallBack::Load  // src: PDB 1.10.155
char FUN_1405a07e0(ScenePhaseResultsCallBack* apThis, BSStorage* apStorage)
{
    char loaded = FUN_140434350(apThis, apStorage);

    BGSNumericIDIndex formIDIndex;
    formIDIndex.cData1 = 0;
    formIDIndex.cData2 = 0;
    formIDIndex.cData3 = 0;

    bool ok = loaded != 0 && apStorage->Read(3, (unsigned char*)&formIDIndex) == 0;
    apThis->uiSceneFormID = FUN_140cff490(&formIDIndex);
    unsigned int phaseID;
    if (!ok || apStorage->Read(4, (unsigned char*)&phaseID) != 0)
        return 0;
    apThis->uiPhaseID = phaseID;

    return 1;
}
}   // namespace f4m_1405a07e0

// @f4 0x1405a0880
namespace f4m_1405a0880 {
// Does nothing (an empty override or callback).
void FUN_1405a0880()
{
}
}   // namespace f4m_1405a0880

// @f4 0x1405a0890
namespace f4m_1405a0890 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405a0890(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405a0890

// @f4 0x1405a08a0
namespace f4m_1405a08a0 {
// Returns the object itself.
void* FUN_1405a08a0(void* self) { return self; }
}   // namespace f4m_1405a08a0

// @f4 0x1405a08b0
namespace f4m_1405a08b0 {
// Returns the object itself.
void* FUN_1405a08b0(void* self) { return self; }
}   // namespace f4m_1405a08b0

// @f4 0x1405a08c0
namespace f4m_1405a08c0 {
// Returns the object itself.
void* FUN_1405a08c0(void* self) { return self; }
}   // namespace f4m_1405a08c0

// @f4 0x1405a08d0
namespace f4m_1405a08d0 {
extern void* DAT_143714c38;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143714c38.
void* FUN_1405a08d0()
{
    return &DAT_143714c38;
}
}   // namespace f4m_1405a08d0

// @f4 0x1405a08e0
namespace f4m_1405a08e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405a08e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405a08e0

// @f4 0x1405a08f0
namespace f4m_1405a08f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405a08f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405a08f0

// @f4 0x1405a0900
namespace f4m_1405a0900 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct ActorCombatTargetMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorCombatTargetMapTag> ActorCombatTargetScatterTable;

// src: reasoned
extern "C" void FUN_1405a0be0(
    ActorCombatTargetScatterTable* table,
    ActorCombatTargetScatterTable::Entry* entries,
    uint32_t hash,
    ActorCombatTargetScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorCombatTargetMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorCombatTargetMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1405a0be0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1405a0900

// @f4 0x1405a0a10
namespace f4m_1405a0a10 {
struct UnkTable_1405a0a10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1405a0a10
{
    uint64_t unk00;
    UnkTable_1405a0a10 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14059fba0(UnkTable_1405a0a10* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1405a0a10(UnkOwner_1405a0a10* owner, uint64_t* key)
{
    UnkTable_1405a0a10* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_14059fba0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1405a0a10

// @f4 0x1405a0a60
namespace f4m_1405a0a60 {
uintptr_t FUN_14059fba0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1405a0a60(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14059fba0(self, a, b, c, scratch);
}
}   // namespace f4m_1405a0a60

// @f4 0x1405a0a80
namespace f4m_1405a0a80 {
struct HashMap_1405a0a80
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_14059fba0(HashMap_1405a0a80* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1405a0a80(HashMap_1405a0a80* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_14059fba0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1405a0a80

// @f4 0x1405a0ad0
namespace f4m_1405a0ad0 {
// FUN_1405a0ad0: saves the object: its base part, then the 3-byte index of the form ID at +0x10, then the 32-bit
// value at +0x14. Returns false on the first failed write.
// src: reasoned (name unknown; the shape of a save into a storage stream)

// A form ID as a 3-byte index into the save's form-ID table.
struct FormIndex_1405a0ad0 {
    FormIndex_1405a0ad0() { bytes[0] = 0; bytes[1] = 0; bytes[2] = 0; }

    uint8_t bytes[3];  // 00

    void FUN_140cff4e0(uint32_t a_formID);  // sets it from a form ID
};

struct StorageBuffer_1405a0ad0 {
    uint64_t unk00;   // 00
    uint64_t unk08;   // 08
    uint8_t* cursor;  // 10
};

class Storage_1405a0ad0 {
public:
    virtual void    Unk00();
    virtual void    Unk01();
    virtual void    Unk02();
    virtual void    Unk03();
    virtual void    Unk04();
    virtual int32_t Write(uint32_t a_size, const void* a_data);  // 28

    int32_t FUN_140466520(uint32_t a_size);  // makes room for a_size bytes in the buffer

    template <class T>
    int32_t WriteValue(const T& a_value)
    {
        if (direct && buffer) {
            int32_t result = FUN_140466520(sizeof(T));
            if (result != 0) {
                return result;
            }
            StorageBuffer_1405a0ad0* buf = buffer;
            *reinterpret_cast<T*>(buf->cursor) = a_value;
            buf->cursor += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &a_value);
    }

    uint64_t                 unk08;   // 08
    StorageBuffer_1405a0ad0* buffer;  // 10
    bool                     direct;  // 18
};

class Base_1405a0ad0 {
public:
    bool FUN_1404340c0(Storage_1405a0ad0* a_storage);  // saves the base part
};

class Object_1405a0ad0 : public Base_1405a0ad0 {
public:
    bool FUN_1405a0ad0(Storage_1405a0ad0* a_storage);

    uint64_t unk00;   // 00
    uint64_t unk08;   // 08
    uint32_t formID;  // 10
    uint32_t value;   // 14
};

bool Object_1405a0ad0::FUN_1405a0ad0(Storage_1405a0ad0* a_storage)
{
    bool saved = FUN_1404340c0(a_storage);
    FormIndex_1405a0ad0 index;
    index.FUN_140cff4e0(formID);
    if (saved && a_storage->Write(3, &index) == 0) {
        uint32_t v = value;
        if (a_storage->WriteValue(v) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1405a0ad0

// @f4 0x1405a0be0
namespace f4m_1405a0be0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1405a06d0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1405a0be0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1405a06d0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1405a0be0

// @f4 0x1405a0d30
namespace f4m_1405a0d30 {
struct HashMap_1405a0d30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14059fda0(HashMap_1405a0d30* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1405a0900(HashMap_1405a0d30* map);

void FUN_1405a0d30(HashMap_1405a0d30* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14059fda0(map, map->entries, keyHash, key, value, &result))
        FUN_1405a0900(map);
}
}   // namespace f4m_1405a0d30

// @f4 0x1405a0de0
namespace f4m_1405a0de0 {
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58_1405a0de0
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58_1405a0de0* a_previous);
};

struct Owner58_1405a0de0
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58_1405a0de0* current;
};

void FUN_1405a0de0(Owner58_1405a0de0* a_this, Handler58_1405a0de0* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}
}   // namespace f4m_1405a0de0

// @f4 0x1405a0e50
namespace f4m_1405a0e50 {
struct Record_1405a0e50
{
    unsigned int first;
    unsigned int second;
};

// src: reasoned - clears both record fields and returns the record.
Record_1405a0e50* ClearRecordFields_1405a0e50(Record_1405a0e50* record)
{
    record->first = 0;
    record->second = 0;
    return record;
}
}   // namespace f4m_1405a0e50

// @f4 0x1405a0e60
namespace f4m_1405a0e60 {
// The object whose leading two 32-bit fields this function clears.
struct UnkPairHolder_1405a0e60
{
    int32_t unk00;     // 00
    int32_t unk04;     // 04
};

void FUN_1405a0e60(UnkPairHolder_1405a0e60* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
}
}   // namespace f4m_1405a0e60

// @f4 0x1405a0e70
namespace f4m_1405a0e70 {
// addr: 0x1405a0e70
// src: Fallout 4 0x1405a0e70

struct TESForm_1405a0e70;
struct TESObjectREFR_1405a0e70;
struct TESTopic_1405a0e70;
struct TESTopicInfo_1405a0e70;
struct BGSDialogueBranch_1405a0e70;
struct BGSKeyword_1405a0e70;
struct BGSStoryTeller_1405a0e70;
struct DialogueItem_1405a0e70;

struct SubtypeData_1405a0e70
{
    int type;
    int pad[9];
};

struct BGSTopicSubtypeUnion_1405a0e70
{
    int eMode;
    union
    {
        int eGeneralTopicSubtype;
        unsigned int uiSpecificTopicID;
    };
};

extern SubtypeData_1405a0e70 DAT_143716438[];
extern BGSStoryTeller_1405a0e70* DAT_1458d0778;

TESForm_1405a0e70* FUN_140152c90(unsigned int id);
TESTopicInfo_1405a0e70* FUN_14061a820(
    const TESTopic_1405a0e70* topic,
    bool& dispositionFailure,
    TESObjectREFR_1405a0e70* speaker,
    TESObjectREFR_1405a0e70* talkTarget,
    bool flag,
    TESTopic_1405a0e70* p5,
    BSSimpleList<DialogueItem_1405a0e70*>* p6,
    TESTopicInfo_1405a0e70* p7);
TESTopicInfo_1405a0e70* FUN_1407fa8e0(
    BGSStoryTeller_1405a0e70* storyTeller,
    int type,
    int subtype,
    TESObjectREFR_1405a0e70* speaker,
    TESObjectREFR_1405a0e70* talkTarget,
    TESTopic_1405a0e70* topic,
    BGSDialogueBranch_1405a0e70* branch,
    BGSKeyword_1405a0e70* keyword);

TESTopicInfo_1405a0e70* FUN_1405a0e70(
    const BGSTopicSubtypeUnion_1405a0e70* self,
    TESObjectREFR_1405a0e70* apSpeaker,
    TESObjectREFR_1405a0e70* apTalkTarget,
    bool& arbDispositionFailureOut)
{
    TESTopicInfo_1405a0e70* result = nullptr;
    arbDispositionFailureOut = false;

    if (self->eMode == 0)
    {
        TESTopic_1405a0e70* topic = (TESTopic_1405a0e70*)FUN_140152c90(self->uiSpecificTopicID);
        if (topic)
        {
            result = FUN_14061a820(topic, arbDispositionFailureOut, apSpeaker, apTalkTarget, false, nullptr, nullptr, nullptr);
        }
    }
    else
    {
        int subtype = self->eGeneralTopicSubtype;
        int type = (subtype < 0x7d) ? DAT_143716438[subtype].type : 8;
        result = FUN_1407fa8e0(DAT_1458d0778, type, subtype, apSpeaker, apTalkTarget, nullptr, nullptr, nullptr);
    }

    return result;
}
}   // namespace f4m_1405a0e70

// @f4 0x1405a0f30
namespace f4m_1405a0f30 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint32_t FUN_140152c90(uint32_t val);

extern "C" uint32_t FUN_1405a0f30(TargetStruct* self)
{
    if (self->unk00 == 0)
    {
        return FUN_140152c90(self->unk04);
    }
    return 0;
}
}   // namespace f4m_1405a0f30

// @f4 0x1405a0f50
namespace f4m_1405a0f50 {
uint32_t FUN_1405a0f50(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    if (arg2 == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0;
        return 0;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value2;
    return value2;
}
}   // namespace f4m_1405a0f50

// @f4 0x1405a0f70
namespace f4m_1405a0f70 {
// A 32-bit kind at +0x0 and a 32-bit value at +0x4.
struct KindAndValue_1405a0f70
{
	int m_kind;   // 00
	int m_value;  // 04

	void FUN_1405a0f70(int a_value);
};

// Sets the kind to 1 and stores the value.
void KindAndValue_1405a0f70::FUN_1405a0f70(int a_value)
{
	m_kind = 1;
	m_value = a_value;
}
}   // namespace f4m_1405a0f70

// @f4 0x1405a0f80
namespace f4m_1405a0f80 {
class BSString;
int FormatBSString(BSString* out, const char* format, ...);

struct Entry_1405a0f80
{
    const char* name;
    char pad[0x20];
};

struct Named_1405a0f80
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

extern const char DAT_142c57b00[];
extern Entry_1405a0f80 DAT_143716430[];

Named_1405a0f80* FUN_140152c90(uint32_t id);

struct Reference_1405a0f80
{
    int kind;
    int index;

    int FUN_1405a0f80(BSString* out);
};

int Reference_1405a0f80::FUN_1405a0f80(BSString* out)
{
    if (kind == 0) {
        Named_1405a0f80* object = FUN_140152c90(index);
        const char* name = object ? object->GetName() : "NONE";
        return FormatBSString(out, DAT_142c57b00, name);
    }
    return FormatBSString(out, "(%s)", DAT_143716430[index].name);
}
}   // namespace f4m_1405a0f80
