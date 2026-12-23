// src/f4staging/f4blk_140070000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <type_traits>

// @f4 0x140079000
namespace f4m_140079000 {
extern "C" void* FUN_140072ce0();

// src: reasoned name from the lookup by entry identity.
void* FindEntryForCurrentIdentity(void* owner)
{
    unsigned char* bytes = static_cast<unsigned char*>(owner);
    BSTArrayHeapAllocator& allocator =
        *reinterpret_cast<BSTArrayHeapAllocator*>(bytes + 0x98);
    BSTArrayBase& entries = *reinterpret_cast<BSTArrayBase*>(bytes + 0xa8);

    for (uint32_t index = 0; index < entries.size; ++index) {
        unsigned char* entry = static_cast<unsigned char*>(
            static_cast<void**>(allocator.data)[index]);
        if (entry) {
            void* identity = *reinterpret_cast<void**>(entry + 0x10);
            if (identity == FUN_140072ce0())
                return static_cast<void**>(allocator.data)[index];
        }
    }

    return 0;
}
}   // namespace f4m_140079000

// @f4 0x140079130
namespace f4m_140079130 {
class BGSKeyword;
class TBO_InstanceData;
class EffectItem;

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// src: RTTI (vtable)
class MagicItemTraversalFunctor
{
public:
    MagicItemTraversalFunctor() : kResult() {}

    // Slot 0 is the scalar deleting destructor; a virtual destructor would give the stack functor an unwind frame
    // the game's code does not have.
    virtual MagicItemTraversalFunctor* DeleteThis(unsigned int auiFlags);
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect) throw() = 0;

    struct Result
    {
        int iIndex;            // 00
        unsigned int uiCount;  // 04
    };
    Result kResult;  // 08
};

// src: RTTI (vtable): visits effects until IsMatch says yes and remembers that effect's index
class MagicItemFindFunctor : public MagicItemTraversalFunctor
{
public:
    MagicItemFindFunctor() : uiCurrentIndex(0) { kResult.iIndex = -1; }
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect) throw();
    virtual bool IsMatch(EffectItem* apEffect) = 0;

    bool Found() const { return (unsigned int)kResult.iIndex < 0xFFFFFFFF; }

    unsigned int uiCurrentIndex;  // 10
};

// src: RTTI (vtable): finds an effect whose base effect carries the keyword
class MagicItemFindKeywordFunctor : public MagicItemFindFunctor
{
public:
    MagicItemFindKeywordFunctor(const BGSKeyword* apKeyword) : pKeyword(apKeyword) {}
    virtual bool IsMatch(EffectItem* apEffect);

    const BGSKeyword* pKeyword;  // 18
};

// src: PC_PDB_2019 (TESBoundObject, reduced)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();

    char unk08[0x68 - 0x08];
};

// src: PC_PDB_2019 (TESFullName, reduced)
class TESFullName
{
public:
    virtual ~TESFullName();

    const char* pFullName;  // 08
};

// src: PC_PDB_2019 (BaseFormComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PC_PDB_2019 (BGSKeywordForm, reduced)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywords;      // 10
    unsigned int uiNumKeywords;  // 18
};

// src: PC_PDB_2019 (MagicItem, reduced)
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;  // 98
};

// src: PC_PDB_2019 0x140079130 (Shared/Magic/MagicItem.cpp)
bool MagicItem::HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const
{
    bool bResult = BGSKeywordForm::HasKeyword(apKeyword, apData);
    if (!bResult) {
        MagicItemFindKeywordFunctor kFinder(apKeyword);
        MagicItemTraversalFunctor& rVisitor = kFinder;
        EffectItem* const* pIter = !listOfEffects.size ? 0 : (EffectItem* const*)listOfEffects.data;
        EffectItem* const* pEnd = !listOfEffects.size ? 0 : (EffectItem* const*)listOfEffects.data + listOfEffects.size;
        for (; pIter != pEnd; ++pIter) {
            if (rVisitor(*pIter) != BSContainer::kContinue)
                break;
        }
        bResult = kFinder.Found();
    }
    return bResult;
}
}   // namespace f4m_140079130

// @f4 0x1400793a0
namespace f4m_1400793a0 {
// Always false (a trivial override).
bool FUN_1400793a0()
{
    return false;
}
}   // namespace f4m_1400793a0

// @f4 0x1400793b0
namespace f4m_1400793b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1400798e0(void*);

void FUN_1400793b0(Object* apArg1)
{
    FUN_1400798e0(&apArg1->m98);
}
}   // namespace f4m_1400793b0

// @f4 0x1400793d0
namespace f4m_1400793d0 {
// The shared state the candidate points at.  src: reasoned name
struct CombatThing
{
    uint8_t m_auGap00[0x73];
    uint8_t m_ucFlags;   // +0x73
    uint8_t m_auGap74[0x80];
    int32_t m_iFieldF4;  // +0xf4
};

// A pathing candidate.  src: reasoned name
struct CombatCandidate
{
    uint8_t m_auGap00[0x10];
    CombatThing* m_pThing;  // +0x10
};

extern "C" float FUN_14006d3b0(CombatCandidate* self, int32_t aMode);
extern "C" int32_t FUN_14006d230(CombatCandidate* self);

// Offers the candidate when it beats the current best and matches the mode.
// src: reasoned name
void SelectCandidate(CombatCandidate* self, int32_t aMode, bool aCheck, CombatCandidate** apOut, int32_t* apBest)
{
    int32_t value = (int32_t)FUN_14006d3b0(self, 0);
    if ((self->m_pThing->m_ucFlags & 1) == 0)
    {
        if (value > *apBest)
        {
            if (aCheck)
            {
                if (FUN_14006d230(self) <= 0)
                    return;
            }
            if (aMode != 5)
            {
                int32_t mode = self->m_pThing ? self->m_pThing->m_iFieldF4 : 5;
                if (mode != aMode)
                    return;
            }
            *apOut = self;
            *apBest = value;
        }
    }
}
}   // namespace f4m_1400793d0

// @f4 0x140079470
namespace f4m_140079470 {
struct MagicItem;

enum SpellType : uint32_t
{
    Ability = 4,
    Enchantment = 6,
    Ingredient = 8,
    Addiction = 10
};

struct MagicItemDispatch
{
    void* formMethods[103];
    SpellType (*getSpellType)(const MagicItem* item);
    void* castingTypeMethod;
    uint32_t (*getDelivery)(const MagicItem* item);
    void* effectMethods[5];
    bool (*hasRestrictedCasting)(const MagicItem* item);
};

struct MagicItem
{
    const MagicItemDispatch* dispatch;

    bool FUN_140079470() const;
};

bool MagicItem::FUN_140079470() const
{
    if (dispatch->hasRestrictedCasting(this))
        return false;

    switch (dispatch->getSpellType(this))
    {
    case Ability:
    case Ingredient:
    case Addiction:
        return false;
    case Enchantment:
        return dispatch->getDelivery(this) != 0;
    default:
        return true;
    }
}
}   // namespace f4m_140079470

// @f4 0x1400794e0
namespace f4m_1400794e0 {
// Does nothing (an empty override or callback).
void FUN_1400794e0()
{
}
}   // namespace f4m_1400794e0

// @f4 0x1400794f0
namespace f4m_1400794f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1400794f0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1400794f0

// @f4 0x140079500
namespace f4m_140079500 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140079500(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140079500

// @f4 0x140079580
namespace f4m_140079580 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140079580(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140079580

// @f4 0x140079600
namespace f4m_140079600 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140079600(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140079600

// @f4 0x140079690
namespace f4m_140079690 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140079690(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140079690

// @f4 0x1400796b0
namespace f4m_1400796b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1400796b0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400796b0

// @f4 0x1400796e0
namespace f4m_1400796e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400796e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400796e0

// @f4 0x140079730
namespace f4m_140079730 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140079730(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140079730

// @f4 0x1400797b0
namespace f4m_1400797b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400797b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400797b0

// @f4 0x140079800
namespace f4m_140079800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140079800(ManagedObject* const& object)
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
}   // namespace f4m_140079800

// @f4 0x1400798e0
namespace f4m_1400798e0 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class EffectItem;

class MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemTraversalFunctor();
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);   // 0x08

    uint64_t result;        // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const { return size == 0 ? 0 : (const T*)data; }
    const T* end() const { return size == 0 ? 0 : (const T*)data + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

// src: PC_PDB_2019 0x1400798e0
template <>
template <>
BSContainer::ForEachResult BSTArray<EffectItem*, BSTArrayHeapAllocator>::ForEach<MagicItemTraversalFunctor>(MagicItemTraversalFunctor& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    EffectItem* const* it = begin();
    EffectItem* const* last = end();
    for (; it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1400798e0

// @f4 0x1400799f0
namespace f4m_1400799f0 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_14000eea0(void*, void*, uint32_t);
}
extern void* DAT_1458cd0a0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t FUN_1400799f0(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_1400799f0

// @f4 0x140079b10
namespace f4m_140079b10 {
// src: reasoned from the reference count and queued load state.
struct ModelResource {
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t state;

    bool IsQueued() const
    {
        return IsQueued(state);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        ModelResource* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;
        char pad_handle_array[0x18];

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    };
    HandleArray HandlesA;
    uint32_t BusyList;

    uint32_t FUN_140079b10();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString name;
};

struct ModelLoadQueue;

extern "C" ModelResource* FUN_14000e590(void* streamer, const ModelResource* resource, LoadArguments& args);
extern "C" bool FUN_14000e330(ModelLoadQueue* database, ModelResource* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct ModelLoadQueue {
    __forceinline uint32_t LoadIfQueued(ModelResource* resource)
    {
        const uint32_t state = resource->state;
        if (ModelResource::IsQueued(state)) {
            {
                LoadArguments args;
                if (FUN_14000e590(&streamer, resource, args)) {
                    FUN_14000e330(this, resource, args, false);
                }
            }
            return resource->state;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    ModelLoadQueue entryDatabase;
};

extern "C" ModelDatabase* DAT_1458cd0a0;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::FUN_140079b10()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            ModelResource* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = DAT_1458cd0a0;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace f4m_140079b10

// @f4 0x140079ca0
namespace f4m_140079ca0 {
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSModelDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const DAT_142c4f558[];
extern const void* const DAT_142c4f610[];
// base-class constructor
void FUN_141ca8880(BSQueuedResourceCollection_BSModelDB* collection);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>
BSQueuedResourceCollection_BSModelDB* ConstructBSQueuedResourceCollection_BSModelDB(BSQueuedResourceCollection_BSModelDB* collection)
{
    FUN_141ca8880(collection);
    collection->vtable = DAT_142c4f558;
    collection->postFlushNotifyVtable = DAT_142c4f610;
    collection->unk88 = 0x80000000;
    FUN_141b10d00(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace f4m_140079ca0

// @f4 0x140079cf0
namespace f4m_140079cf0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140079cf0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140079cf0

// @f4 0x140079d10
namespace f4m_140079d10 {
void FUN_141b10d00(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x34];
    uint8_t unknown038;
};

Object* FUN_140079d10(Object* object)
{
    object->unknown000 = 0x80000000;
    FUN_141b10d00(&object->unknown038);
    return object;
}
}   // namespace f4m_140079d10

// @f4 0x140079d50
namespace f4m_140079d50 {
extern "C" void FUN_141b10d00(void* p);

struct S { uint32_t f0; char pad[0x34]; };

S* FUN_140079d50(S* self)
{
    self->f0 = 0x80000000;
    FUN_141b10d00((char*)self + 0x38);
    return self;
}
}   // namespace f4m_140079d50

// @f4 0x140079f90
namespace f4m_140079f90 {
// vftables (src: RTTI): BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> and
// BSModelDB::QueuedHandles, each with its second vftable at +0x60.
extern const void* const DAT_142c4f558[];
extern const void* const DAT_142c4f610[];
extern const void* const DAT_142c4f638[];
extern const void* const DAT_142c4f6f0[];

// Stand-in for BSModelDB::QueuedHandles.
struct QueuedHandles140079f90 {
    const void* const* vftable;        // 00
    char pad08[0x58];
    const void* const* secondVftable;  // 60
    char pad68[0x20];
    uint32_t queueCapacity;            // 88
    char pad8c[0x34];
    BSTArrayBase handles;              // C0
    char padC4[4];
    int32_t current;                   // C8

    QueuedHandles140079f90* FUN_140079f90();
};
// Base class constructor.
void FUN_141ca8880(QueuedHandles140079f90* object);
// BSTArrayBase constructor.
void FUN_141b10d00(BSTArrayBase* array);

// src: RTTI - BSModelDB::QueuedHandles constructor.
QueuedHandles140079f90* QueuedHandles140079f90::FUN_140079f90()
{
    FUN_141ca8880(this);
    vftable = DAT_142c4f558;
    secondVftable = DAT_142c4f610;
    queueCapacity = 0x80000000;
    FUN_141b10d00(&handles);
    current = -1;
    vftable = DAT_142c4f638;
    secondVftable = DAT_142c4f6f0;
    return this;
}
}   // namespace f4m_140079f90
