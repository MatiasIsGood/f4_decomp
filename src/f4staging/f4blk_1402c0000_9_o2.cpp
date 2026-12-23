// src/f4staging/f4blk_1402c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"

// @f4 0x1402c9030
namespace f4m_1402c9030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c9030(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402c9030

// @f4 0x1402c9080
namespace f4m_1402c9080 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c9080(ManagedObject* const& object)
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
}   // namespace f4m_1402c9080

// @f4 0x1402c9100
namespace f4m_1402c9100 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402c9100(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402c9100

// @f4 0x1402c9120
namespace f4m_1402c9120 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1402c9120(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1402c9120

// @f4 0x1402c9150
namespace f4m_1402c9150 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1402c9150: hash a 64-bit value with the supplied seed.
uint32_t FUN_1402c9150(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402c9150

// @f4 0x1402c9170
namespace f4m_1402c9170 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_1402c9170(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1402c9170

// @f4 0x1402c9190
namespace f4m_1402c9190 {
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// TESCondition // src: PDB 1.10.155
struct TESCondition
{
    unsigned __int64 data[3];
};

struct BGSScene; // src: PDB 1.10.155
struct TESQuest; // src: PDB 1.10.155

// One queued "start scene" action entry.  src: PDB 1.10.155
struct STARTSCENEACTIONDATA
{
    BGSScene* pScene;
    unsigned __int16 usSceneStartPhase;
    TESQuest* pParentQuest;
    TESCondition SceneConditions;
};

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator> // src: PDB 1.10.155
struct StartSceneActionArray : BSTArrayHeapAllocator, BSTArrayBase
{
    STARTSCENEACTIONDATA** Items() { return (STARTSCENEACTIONDATA**)data; }
};

extern "C" void FUN_14072aa20(void* pCondition);    // TESCondition::~TESCondition // src: PDB 1.10.155
extern "C" void FUN_141b0f450(void*, void*);        // MemoryManager::UpdateInitState
extern "C" void FUN_141b0f2e0(void*, void*, bool);  // MemoryManager::Deallocate

// ClearArray<STARTSCENEACTIONDATA, BSTArrayHeapAllocator> // src: PDB 1.10.155
// Frees every entry of the action's start-scene array.
void FUN_1402c9190(StartSceneActionArray* arArray, bool abFreeMemory)
{
    unsigned int iSize = arArray->size;

    STARTSCENEACTIONDATA** pBuffer = (iSize == 0) ? (STARTSCENEACTIONDATA**)nullptr : arArray->Items();

    STARTSCENEACTIONDATA** pEnd;
    if (iSize == 0)
    {
        pEnd = (STARTSCENEACTIONDATA**)nullptr;
    }
    else
    {
        pEnd = (STARTSCENEACTIONDATA**)((char*)arArray->data + iSize * sizeof(void*));
    }

    for (; pBuffer != pEnd; ++pBuffer)
    {
        STARTSCENEACTIONDATA* pEntry = *pBuffer;
        if (pEntry != nullptr)
        {
            FUN_14072aa20(&pEntry->SceneConditions);
            if (DAT_1438cce00 != 2u)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, pEntry, false);
        }
    }

    if (arArray->data != nullptr)
    {
        if (abFreeMemory)
        {
            arArray->Deallocate();
        }
        arArray->size = 0;
    }
}
}   // namespace f4m_1402c9190

// @f4 0x1402c9290
namespace f4m_1402c9290 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A condition on a form.  src: RTTI
class TESCondition {
public:
    // TESCondition::~TESCondition  // src: modding community (Buffout 4 PDB)
    void FUN_14072aa20();

    void* head;
};

// The data of a scene action that starts a scene.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct STARTSCENEACTIONDATA {
    ~STARTSCENEACTIONDATA() { conditions.FUN_14072aa20(); }

    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    uint8_t pad00[0x18];
    TESCondition conditions;  // src: reasoned (+0x18)
};

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>::ForEach<
    BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA> >(BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA>& functor)
{
    for (STARTSCENEACTIONDATA*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1402c9290

// @f4 0x1402c9390
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESQuest_DEFINED")
namespace f4m_1402c9390 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESQuest_DEFINED
#define F4_FORM_REFERENCE_TESQuest_DEFINED
class TESQuest : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1402c9390(FormReference<TESQuest>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESQuest*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402c9390
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESQuest_DEFINED")

// @f4 0x1402c9420
namespace f4m_1402c9420 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402c9420(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402c9420

// @f4 0x1402c9460
namespace f4m_1402c9460 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned __int64 u10;
	Member18_Object k18;
};

void FUN_14072aa00(void*);

Object* FUN_1402c9460(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14072aa00(&apThis->k18);
	apThis->u10 = auiArg1;
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1402c9460

// @f4 0x1402c94a0
namespace f4m_1402c94a0 {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1402c94a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void STARTSCENEACTIONDATAPtrArray::FUN_1402c94a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1402c94a0

// @f4 0x1402c9560
namespace f4m_1402c9560 {
extern "C" void FUN_14072aa20(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" int FUN_1402c9560(void* self, void* obj)
{
    if (obj != nullptr) {
        FUN_14072aa20(reinterpret_cast<uint8_t*>(obj) + 0x18);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_1402c9560

// @f4 0x1402c95b0
namespace f4m_1402c95b0 {
// src: RTTI
class TESQuest : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESQuest.
TESQuest* FUN_1402c95b0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESQuest*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1402c95b0

// @f4 0x1402c95e0
namespace f4m_1402c95e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    int m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6b658[];
extern unsigned char DAT_142c6bd88[];
extern unsigned char DAT_1438cc980[];
void* FUN_1402c9190(void*, unsigned char);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void* FUN_1402c95e0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c6bd88;
    FUN_1402c9190(&apArg1->m20, 1);
    if (apArg1->m20 != 0)
    {
        FUN_141b111f0(&apArg1->m20);
        apArg1->m30 = 0;
    }
    FUN_141b10fc0(&apArg1->m30);
    FUN_141b11250(&apArg1->m20);
    apArg1->m0 = DAT_142c6b658;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1402c95e0

// @f4 0x1402c9690
namespace f4m_1402c9690 {
extern "C" void FUN_14072aa20(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* FUN_1402c9690(void* self, uint32_t flags)
{
    void* obj = self;
    FUN_14072aa20(static_cast<uint8_t*>(self) + 0x18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, obj, false);
    }
    return obj;
}
}   // namespace f4m_1402c9690

// @f4 0x1402c96f0
namespace f4m_1402c96f0 {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1402c96f0(STARTSCENEACTIONDATA* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t STARTSCENEACTIONDATAPtrArray::FUN_1402c96f0(STARTSCENEACTIONDATA* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(STARTSCENEACTIONDATA*));
    if (index != (uint32_t)-1) {
        new (&static_cast<STARTSCENEACTIONDATA**>(data)[index]) STARTSCENEACTIONDATA*(item);
    }
    return index;
}
}   // namespace f4m_1402c96f0

// @f4 0x1402c9750
namespace f4m_1402c9750 {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t STARTSCENEACTIONDATAPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(STARTSCENEACTIONDATA*));
}
}   // namespace f4m_1402c9750

// @f4 0x1402c9790
namespace f4m_1402c9790 {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void STARTSCENEACTIONDATAPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402c9790

// @f4 0x1402c97e0
namespace f4m_1402c97e0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1402c97e0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1402c97e0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1402c97e0

// @f4 0x1402c9840
namespace f4m_1402c9840 {
struct BGSScene;

struct SceneEntry1402c9840
{
    BGSScene* key;
    float value;
    SceneEntry1402c9840* next;
};

struct SceneTable1402c9840
{
    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x8];
    SceneEntry1402c9840* sentinel;
    uint8_t pad18[0x8];
    SceneEntry1402c9840* entries;
};

extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1402c9840
bool FUN_1402c9840(const SceneTable1402c9840* table, BGSScene* const& aKey, float& aValue)
{
    uint32_t hash;
    FUN_141b10830(&hash, (uint64_t)aKey, 0);
    SceneEntry1402c9840* result = 0;
    SceneEntry1402c9840* buckets = table->entries;
    if (buckets) {
        SceneEntry1402c9840* entry = &buckets[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_1402c9840

// @f4 0x1402c9910
namespace f4m_1402c9910 {
// src: RTTI (class key)
class BGSScene;


// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the max-dialogue-distance-raw hash table.  src: reasoned (key, value, next: 24 bytes)
struct MaxDialogueDistanceRawEntry {
    const BGSScene* key;
    float value;
    MaxDialogueDistanceRawEntry* next;
};

// A hash table from scene to max dialogue distance raw.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct MaxDialogueDistanceRawMap {
    MaxDialogueDistanceRawEntry* Find(const BGSScene* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        MaxDialogueDistanceRawEntry* entry = &entries[hash & (capacity - 1)];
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
    MaxDialogueDistanceRawEntry* sentinel;
    uint64_t pad20;
    MaxDialogueDistanceRawEntry* entries;
};

// The max dialogue distance raw of each scene.  src: reasoned (read by GetMaxDialogueDistanceRaw)
extern MaxDialogueDistanceRawMap DAT_143714688;

// src: RTTI
class BGSScene {
public:
    float GetMaxDialogueDistanceRaw() const;
};

// The max dialogue distance raw of this scene.  src: modding community (Buffout 4 PDB)
float BGSScene::GetMaxDialogueDistanceRaw() const
{
    float result = 0.0f;
    MaxDialogueDistanceRawEntry* entry = DAT_143714688.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1402c9910

// @f4 0x1402c9990
namespace f4m_1402c9990 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_1402c9990(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1402c9990

// @f4 0x1402c9b20
namespace f4m_1402c9b20 {
// The class's three vtables and the second base's vtable.  src: RTTI
// ??_7BGSAudioEffectChain@@6B@ / ??_7BGSAudioEffectChain@@6BBSIAudioEffectChain@@@
extern "C" char DAT_142c6beb8[];
extern "C" char DAT_142c6c110[];

// Finishes the base form setup.  src: traced callee
extern "C" void FUN_140151e30(void* object);
// Constructs the heap-allocator part of the array member.  src: traced callee
extern "C" void FUN_141b10fd0(void* allocator);
// Constructs the count part of the array member.  src: traced callee
extern "C" void FUN_141b10d00(void* base);
// Finishes the form setup.  src: traced callee
extern "C" void FUN_140152130(void* object);

// The audio-effect-chain base installed at +0x20.  src: RTTI
class BSIAudioEffectChain
{
public:
    virtual void Slot00();
};

// The form base.  Its constructor is the out-of-line initialiser at 0x140151e30;
// novtable keeps that initialiser as the only writer of the base vtable (the
// function below is not the real base constructor).
// src: reasoned name
class __declspec(novtable) TESForm
{
public:
    TESForm() { FUN_140151e30(this); }
    virtual void Slot00();

    uint8_t m_auGap08[0x12]; // 0x08
    uint8_t m_byte1a;        // 0x1a
    uint8_t m_auGap1b[0x05]; // 0x1b
};

// The heap-allocated array member at +0x28.  src: reasoned name
struct EffectArray
{
    void* m_pData;        // 0x00
    uint32_t m_uCapacity; // 0x08
    uint32_t m_uPad0c;    // 0x0c
    uint32_t m_uSize;     // 0x10

    EffectArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(&m_uSize);
    }
};

// The audio effect chain form.  src: RTTI
class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain
{
public:
    BGSAudioEffectChain();
    virtual void Slot00();
    EffectArray m_kArray;  // 0x28
};

// src: reasoned name — constructs the audio effect chain form.
BGSAudioEffectChain::BGSAudioEffectChain()
{
    m_byte1a = 0x95;
    FUN_140152130(this);
}
}   // namespace f4m_1402c9b20

// @f4 0x1402c9c00
namespace f4m_1402c9c00 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402c9c00 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int FUN_1402c9c00(Owner_1402c9c00* p) { return p->value; }
}   // namespace f4m_1402c9c00

// @f4 0x1402c9c10
namespace f4m_1402c9c10 {
struct VirtualTable_1402c9c10 {
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    void* unk28;   
    void* unk30;   
    void* unk38;   
    void* unk40;   
    void* unk48;   
    void* unk50;   
    void* unk58;   
    void* unk60;   
    void* unk68;   
    void* unk70;   
    void* unk78;   
    void* unk80;   
    void* unk88;   
    void* unk90;   
    void* unk98;   
    void* unkA0;   
    void* unkA8;   
    void* unkB0;   
    void* unkB8;   
    void* unkC0;   
    void* unkC8;   
    void* unkD0;   
    void* unkD8;   
    void* unkE0;   
    void* unkE8;   
    void* unkF0;   
    void* unkF8;   
    void* unk100;  
    void* unk108;  
    void* unk110;  
    void* unk118;  
    void* unk120;  
    void* unk128;  
    void* unk130;  
    void* unk138;  
    void* unk140;  
    void* unk148;  
    void* unk150;  
    void* unk158;  
    void* unk160;  
    void* unk168;  
    void* unk170;  
    void* unk178;  
    void* unk180;  
    void* unk188;  
    void* unk190;  
    void* unk198;  
    void* unk1A0;  
    void* unk1A8;  
    void* unk1B0;  
    void* unk1B8;  
    void* unk1C0;  
    void* unk1C8;  
    void* unk1D0;  
};

struct VirtualObject_1402c9c10 {
    VirtualTable_1402c9c10* vtable;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
};

void FUN_1402c9c10(VirtualObject_1402c9c10* self)
{
    VirtualObject_1402c9c10* base = reinterpret_cast<VirtualObject_1402c9c10*>(reinterpret_cast<char*>(self) - 0x20);
    typedef void (*VirtualMethod)(VirtualObject_1402c9c10*);
    reinterpret_cast<VirtualMethod>(base->vtable->unk1D0)(base);
}
}   // namespace f4m_1402c9c10

// @f4 0x1402c9c30
namespace f4m_1402c9c30 {
// addr: 0x1402c9c30
// src: public symbol name, PC_PDB_2019 0x1402c9c30

struct BSIAudioEffectParameters_1402c9c30;

void FUN_141b107a0(unsigned int& arHash, unsigned int auiKey, unsigned int auiSeed);

struct IBSTCreator_1402c9c30 {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Destroy(const BSIAudioEffectParameters_1402c9c30* apEffect) const = 0;
};

struct BSIAudioEffectParameters_1402c9c30 {
    virtual void Unk00();
    virtual unsigned int GetKey() const = 0;
};

struct FactoryEntry_1402c9c30 {
    unsigned int Key;
    unsigned int pad;
    const IBSTCreator_1402c9c30* Value;
    FactoryEntry_1402c9c30* Next;
};

class BSTFactoryManager_1402c9c30 {
public:
    __forceinline const FactoryEntry_1402c9c30* FindEntry(unsigned int auiKey, unsigned int& auiHash) const
    {
        FUN_141b107a0(auiHash, auiKey, 0);
        const FactoryEntry_1402c9c30* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[auiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->Next)
                {
                    do
                    {
                        if (pEntry->Key == auiKey)
                            return pEntry;
                        pEntry = pEntry->Next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;
    unsigned int m_uiUnk08;
    unsigned int m_uiCapacity;
    void* m_pUnk10;
    FactoryEntry_1402c9c30* m_pSentinel;
    char m_Entries[0xc0];
    FactoryEntry_1402c9c30* m_pTable;
};

BSTFactoryManager_1402c9c30& FUN_1402cb120();
void FUN_141b111f0(void* apArray);

struct EffectArray_1402c9c30 {
    __forceinline const BSIAudioEffectParameters_1402c9c30** Items() { return (const BSIAudioEffectParameters_1402c9c30**)m_pData; }
    void* m_pData;
    unsigned int m_uiCapacity;
    unsigned int m_uiPad;
    unsigned int m_uiSize;
};

struct EffectIter_1402c9c30 {
    const BSIAudioEffectParameters_1402c9c30** p;
    __forceinline const BSIAudioEffectParameters_1402c9c30* operator*() const { return *p; }
    __forceinline void operator++() { ++p; }
    __forceinline bool operator!=(const EffectIter_1402c9c30& a) const { return p != a.p; }
};

struct BGSAudioEffectChain_1402c9c30 {
    void FUN_1402c9c30();
    void* m_pVftable;
    char m_Pad[0x20];
    EffectArray_1402c9c30 m_Effects;
};

void BGSAudioEffectChain_1402c9c30::FUN_1402c9c30()
{
    EffectArray_1402c9c30* pEffectA = &m_Effects;
    unsigned int uiSize = pEffectA->m_uiSize;

    const BSIAudioEffectParameters_1402c9c30** pBuffer = (uiSize == 0) ? (const BSIAudioEffectParameters_1402c9c30**)nullptr : pEffectA->Items();

    const BSIAudioEffectParameters_1402c9c30** pEnd;
    if (uiSize == 0)
    {
        pEnd = nullptr;
    }
    else
    {
        pEnd = (const BSIAudioEffectParameters_1402c9c30**)((char*)pEffectA->m_pData + uiSize * sizeof(void*));
    }

    EffectIter_1402c9c30 it = { pBuffer };
    EffectIter_1402c9c30 itEnd = { pEnd };
    for (; it != itEnd; ++it)
    {
        const BSIAudioEffectParameters_1402c9c30* pEffect = *it;
        unsigned int uiKey = pEffect->GetKey();
        unsigned int uiHash;
        const FactoryEntry_1402c9c30* pEntry = FUN_1402cb120().FindEntry(uiKey, uiHash);
        if (pEntry)
        {
            const IBSTCreator_1402c9c30* pCreator = pEntry->Value;
            if (pCreator)
                pCreator->Destroy(pEffect);
        }
    }

    if (pEffectA->m_pData)
    {
        FUN_141b111f0(pEffectA);
        pEffectA->m_uiSize = 0;
    }
}
}   // namespace f4m_1402c9c30
