// src/f4staging/f4blk_140590000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140592010
namespace f4m_140592010 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140592010(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140592010

// @f4 0x140592060
namespace f4m_140592060 {
// src: reasoned -- the engine array's append: the allocator's capacity is handed to
// BSTArrayBase::AddUninitialized and the new index is left in eax.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t Append(int value);
};

uint32_t IntArray::Append(int value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(int));
    if (index != UINT32_MAX) {
        int* slot = static_cast<int*>(data) + index;
        if (slot)
            *slot = value;
    }
    return index;
}
}   // namespace f4m_140592060

// @f4 0x1405920c0
namespace f4m_1405920c0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1405920c0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1405920c0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1405920c0

// @f4 0x1405920e0
namespace f4m_1405920e0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1405920e0(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1405920e0

// @f4 0x140592100
namespace f4m_140592100 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140592100: hash a 64-bit value with the supplied seed.
uint32_t FUN_140592100(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140592100

// @f4 0x140592120
namespace f4m_140592120 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140592120(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140592120

// @f4 0x140592140
namespace f4m_140592140 {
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
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140592140

// @f4 0x140592210
namespace f4m_140592210 {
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
bool ScatterTable64_Remove_140592210(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140592210

// @f4 0x1405922e0
namespace f4m_1405922e0 {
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
bool ScatterTable64_Remove_1405922e0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1405922e0

// @f4 0x140592440
namespace f4m_140592440 {
struct Entry;

struct EntryArray
{
    Entry** entries;
    uint64_t capacity;
    uint32_t count;
};

typedef bool (*EntryPredicate)(const Entry* entry, uint32_t key);

uint32_t FUN_140592440(const EntryArray* array, const uint32_t& key,
                       uint32_t start, EntryPredicate predicate)
{
    const uint32_t count = array->count;
    uint32_t match = uint32_t(-1);
    for (uint32_t index = start; index < count && match == uint32_t(-1); ++index)
    {
        Entry** entries = array->entries;
        if (predicate(entries[index], key))
            match = index;
    }
    return match;
}
}   // namespace f4m_140592440

// @f4 0x1405924d0
namespace f4m_1405924d0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1405924d0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405924d0

// @f4 0x140592520
namespace f4m_140592520 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140592520(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140592520

// @f4 0x140592570
namespace f4m_140592570 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140592570(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140592570

// @f4 0x1405925c0
namespace f4m_1405925c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1405925c0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405925c0

// @f4 0x140592610
namespace f4m_140592610 {
// addr: 0x140592610
// src: public symbol name, PC_PDB_2019 0x140592610
// BSTArray<BGSSceneAction*>::ForEach with the lambda that copies the actions of one phase into another

enum SCENE_ACTION_TYPE_140592610
{
    SCENE_ACTION_TYPE_DIALOGUE_140592610 = 0
};

class BGSSceneAction_140592610
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void Copy(BGSSceneAction_140592610* apSource);     // 0x28
    virtual void v06();
    virtual void v07();
    virtual SCENE_ACTION_TYPE_140592610 GetActionType();      // 0x40

    uint32_t uiUniqueID;                                        // 0x08
    uint16_t usStartPhase;                                      // 0x0c
    uint16_t usEndPhase;                                        // 0x0e
};

class BGSScene_140592610;

// BGSSceneAction::CreateAction
BGSSceneAction_140592610* FUN_140597410(SCENE_ACTION_TYPE_140592610 aeType);
// BGSScene::AddAction
void FUN_14058ae90(BGSScene_140592610* apScene, BGSSceneAction_140592610* apAction);

enum ForEachResult_140592610
{
    kStop_140592610 = 0,
    kContinue_140592610 = 1
};

// captures of the lambda: the source phase, the scene and the new phase
struct DuplicatePhaseLambda_140592610
{
    uint32_t* puiPhase;
    BGSScene_140592610* pScene;
    uint16_t* pusNewPhase;

    ForEachResult_140592610 operator()(BGSSceneAction_140592610* apAction) const
    {
        if (apAction->usStartPhase <= *puiPhase && *puiPhase <= apAction->usEndPhase)
        {
            BGSSceneAction_140592610* pNew = FUN_140597410(apAction->GetActionType());
            pNew->Copy(apAction);
            FUN_14058ae90(pScene, pNew);
            pNew->usStartPhase = *pusNewPhase;
            pNew->usEndPhase = *pusNewPhase;
        }
        return kContinue_140592610;
    }
};

struct ActionArray_140592610 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator_140592610
    {
        BGSSceneAction_140592610** p;
        BGSSceneAction_140592610*& operator*() const { return *p; }
        iterator_140592610& operator++() { ++p; return *this; }
        bool operator!=(BGSSceneAction_140592610** o) const { return p != o; }
    };
    iterator_140592610 begin() { iterator_140592610 r; r.p = 0; if (size) r.p = static_cast<BGSSceneAction_140592610**>(data); return r; }
    BGSSceneAction_140592610** end() { BGSSceneAction_140592610** r = 0; if (size) r = static_cast<BGSSceneAction_140592610**>(data) + size; return r; }

    ForEachResult_140592610 FUN_140592610(DuplicatePhaseLambda_140592610& arFunctor);
};

ForEachResult_140592610 ActionArray_140592610::FUN_140592610(DuplicatePhaseLambda_140592610& arFunctor)
{
    iterator_140592610 it = begin();
    BGSSceneAction_140592610** itEnd = end();
    for (; it != itEnd; ++it)
    {
        if (arFunctor(*it) == kStop_140592610)
            return kStop_140592610;
    }
    return kContinue_140592610;
}
}   // namespace f4m_140592610

// @f4 0x1405926e0
namespace f4m_1405926e0 {
class Visitor
{
public:
    uint32_t FUN_140591bd0(uint32_t value);
};

class ValueArray
{
public:
    uint32_t FUN_1405926e0(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_1405926e0(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140591bd0(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405926e0

// @f4 0x140592750
namespace f4m_140592750 {
class Visitor
{
public:
    uint32_t FUN_140590080(uint32_t value);
};

class ValueArray
{
public:
    uint32_t FUN_140592750(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140592750(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140590080(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140592750

// @f4 0x1405927c0
namespace f4m_1405927c0 {
struct Item;
struct Context;

uint32_t FUN_140590e30(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1405927c0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140590e30(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1405927c0

// @f4 0x140592830
namespace f4m_140592830 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESFile;
class BGSScene;

enum SCENE_ACTION_TYPE
{
    SAT_DIALOGUE = 0,
    SAT_PACKAGE = 1
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;
};

class BGSScene
{
public:
    uint8_t unk00[0xA8];
    TESQuest* pParentQuest;
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(BGSScene* apScene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction* apOther);
    virtual bool QIsLooping();
    virtual bool QFaceHeadTrackTarget(const BGSScene* apScene);
    virtual SCENE_ACTION_TYPE GetActionType();

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t iFlags;
    uint8_t bActive : 1;
    uint8_t bActionComplete : 1;
};

class BGSSceneActionPackage : public BGSSceneAction
{
public:
    void CalculateCurrentScenePackage(BGSScene* apScene, Actor* apActor);
};

// Finds the package action of the functor's actor and lets it pick the current scene package.
class CalculateActorScenePackageFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
    {
        if (apAction && apAction->bActive)
        {
            BSPointerHandle<TESObjectREFR> aliased = pParentScene->pParentQuest->GetAliasedRef(apAction->iActorID);
            if (aliased == pActor->GetHandle() && apAction->GetActionType() == SAT_PACKAGE)
            {
                static_cast<BGSSceneActionPackage*>(apAction)->CalculateCurrentScenePackage(pParentScene, pActor);
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }

    BGSScene* pParentScene;
    Actor* pActor;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        T* pEntry;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x140592830
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach<CalculateActorScenePackageFunctor>(CalculateActorScenePackageFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSSceneAction*& action : *this)
    {
        result = functor(action);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140592830

// @f4 0x140592910
namespace f4m_140592910 {
struct Item;
struct Context;

uint32_t FUN_1405915f0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140592910(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1405915f0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140592910

// @f4 0x140592980
namespace f4m_140592980 {
class Visitor
{
public:
    uint32_t FUN_140590990(uint32_t value);
};

class ValueArray
{
public:
    uint32_t FUN_140592980(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140592980(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140590990(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140592980

// @f4 0x1405929f0
namespace f4m_1405929f0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;

// src: PC_PDB_2019 (class name).  Reasoned layout: phase range and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };

    virtual ~BGSSceneAction();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual bool IsComplete();

    uint32_t uiID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    uint32_t uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class CompleteAllActionsFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && apAction->usEndPhase < iPhase) {
                if (!apAction->IsComplete()) {
                    apAction->cStatus |= BGSSceneAction::kStatus_Incomplete;
                }
                apAction->cStatus &= ~BGSSceneAction::kStatus_Running;
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
        unsigned int iPhase;
    };
};

// src: PC_PDB_2019 0x1405929f0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::CompleteAllActionsFunctor&);
}   // namespace f4m_1405929f0

// @f4 0x140592a70
namespace f4m_140592a70 {
struct Item;
struct Context;

uint32_t FUN_1405916f0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140592a70(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1405916f0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140592a70

// @f4 0x140592ae0
namespace f4m_140592ae0 {
struct Item;
struct Context;

uint32_t FUN_140590ff0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140592ae0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140590ff0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140592ae0

// @f4 0x140592b50
namespace f4m_140592b50 {
class Visitor
{
public:
    uint32_t FUN_1405911d0(uint32_t value);
};

class ValueArray
{
public:
    uint32_t FUN_140592b50(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140592b50(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_1405911d0(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140592b50

// @f4 0x140592bc0
namespace f4m_140592bc0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class name).  Reasoned layout: phase range and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };

    virtual ~BGSSceneAction();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual bool IsComplete();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool IsIgnoredForPhase();

    uint32_t uiID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    uint32_t uiFlags;
    uint8_t cStatus;
};

class BGSSceneActionStartScene : public BGSSceneAction {};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class GetOnlyStartSceneActionActiveInPhaseFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && apAction != pAction && !apAction->IsIgnoredForPhase() &&
                !(apAction->cStatus & BGSSceneAction::kStatus_Incomplete) && pAction->usEndPhase == apAction->usEndPhase) {
                bOnlyAction = false;
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
        BGSSceneActionStartScene* pAction;
        bool bOnlyAction;
    };
};

// src: PC_PDB_2019 0x140592bc0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::GetOnlyStartSceneActionActiveInPhaseFunctor&);
}   // namespace f4m_140592bc0

// @f4 0x140592c50
namespace f4m_140592c50 {
class Visitor
{
public:
    uint32_t FUN_140590f40(uint32_t value);
};

class ValueArray
{
public:
    uint32_t FUN_140592c50(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140592c50(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140590f40(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140592c50

// @f4 0x140592cc0
namespace f4m_140592cc0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;
class TESPackage;
class Actor;

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual functions: alias, phase range, flags and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };
    enum {
        kType_StartScene = 4
    };

    virtual ~BGSSceneAction();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual bool IsComplete();
    virtual void Unk38();
    virtual int GetType();
    virtual bool IsIgnoredForPhase();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void StartAction(BGSScene* apScene);

    bool GetInPhaseRange(unsigned int auiPhase);
    bool RunsOnEarlyExit() const { return ((uiFlags >> 12) & 1) != 0; }

    unsigned int uiAliasID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    unsigned int uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class IsScenePackageActionActiveFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && (apAction->cStatus & BGSSceneAction::kStatus_Running)) {
                bActive = apAction->IsPackageActive(pParentScene, pPackage, pActor);
            }
            return bActive ? BSContainer::Stop : BSContainer::Continue;
        }

        BGSScene* pParentScene;
        TESPackage* pPackage;
        bool bActive;
        Actor* pActor;
    };
};

// src: PC_PDB_2019 0x140592cc0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::IsScenePackageActionActiveFunctor&);
}   // namespace f4m_140592cc0

// @f4 0x140592d60
namespace f4m_140592d60 {
class Entry
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068(void* context);
};

class EntryArray
{
public:
    uint32_t FUN_140592d60();

    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t EntryArray::FUN_140592d60()
{
    Entry** current = count == 0 ? 0 : entries;
    Entry** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        if (entry != 0)
            entry->unknown068(0);
    }
    return 1;
}
}   // namespace f4m_140592d60

// @f4 0x140592db0
namespace f4m_140592db0 {
class BGSSceneAction;
class BGSSceneActionPlayerDialogue;
class BGSScene;

extern "C" int FUN_140592db0(BGSScene* object, BGSScene* functor);

class BGSSceneActionBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual uint32_t unknown040();
};

class BGSSceneActionArray
{
public:
    BGSSceneAction** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

class BGSScene
{
public:
    BGSSceneActionArray actions;
    uint8_t unknown018[0x58];
};

class BGSSceneActionPlayerDialogue : public BGSSceneActionBase
{
public:
    void ResetSpeechChallengeInfo();
};

int FUN_140592db0(BGSScene* object, BGSScene* functor)
{
    BGSSceneAction** current = object->actions.count == 0 ? 0 : object->actions.data;
    BGSSceneAction** end = object->actions.count == 0 ? 0 : object->actions.data + object->actions.count;
    for (; current != end; ++current)
    {
        BGSSceneActionBase* action = (BGSSceneActionBase*)*current;
        if (action->unknown040() == 3)
            ((BGSSceneActionPlayerDialogue*)action)->ResetSpeechChallengeInfo();
    }
    return 1;
}
}   // namespace f4m_140592db0

// @f4 0x140592e20
namespace f4m_140592e20 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;
class TESPackage;
class Actor;

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual functions: alias, phase range, flags and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };
    enum {
        kType_StartScene = 4
    };

    virtual ~BGSSceneAction();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual bool IsComplete();
    virtual void Unk38();
    virtual int GetType();
    virtual bool IsIgnoredForPhase();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void StartAction(BGSScene* apScene);

    bool GetInPhaseRange(unsigned int auiPhase);
    bool RunsOnEarlyExit() const { return ((uiFlags >> 12) & 1) != 0; }

    unsigned int uiAliasID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    unsigned int uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class RestartActionFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && ((apAction->cStatus & BGSSceneAction::kStatus_Running) || apAction->GetInPhaseRange(iCurrentPhase)) &&
                iAliasID == apAction->uiAliasID) {
                apAction->StartAction(pParentScene);
                apAction->cStatus &= ~BGSSceneAction::kStatus_Incomplete;
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
        unsigned int iAliasID;
        int iCurrentPhase;
    };
};

// src: PC_PDB_2019 0x140592e20
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::RestartActionFunctor&);
}   // namespace f4m_140592e20

// @f4 0x140592eb0
namespace f4m_140592eb0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;
class TESPackage;
class Actor;

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual functions: alias, phase range, flags and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };
    enum {
        kType_StartScene = 4
    };

    virtual ~BGSSceneAction();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual bool IsComplete();
    virtual void Unk38();
    virtual int GetType();
    virtual bool IsIgnoredForPhase();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void StartAction(BGSScene* apScene);

    bool GetInPhaseRange(unsigned int auiPhase);
    bool RunsOnEarlyExit() const { return ((uiFlags >> 12) & 1) != 0; }

    unsigned int uiAliasID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    unsigned int uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class RestartAllCurrentPhaseActionsFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction) {
                const uint8_t cStatus = apAction->cStatus;
                if ((cStatus & BGSSceneAction::kStatus_Running) && !(cStatus & BGSSceneAction::kStatus_Incomplete) &&
                    apAction->GetType() != 0 && apAction->GetType() != 3 && apAction->GetType() != 5) {
                    apAction->StartAction(pParentScene);
                }
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
    };
};

// src: PC_PDB_2019 0x140592eb0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::RestartAllCurrentPhaseActionsFunctor&);
}   // namespace f4m_140592eb0

// @f4 0x140592f60
namespace f4m_140592f60 {
struct Item;
struct Context;

uint32_t FUN_14058fde0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140592f60(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_14058fde0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140592f60

// @f4 0x140592fd0
namespace f4m_140592fd0 {
struct Item;
struct Context;

uint32_t FUN_1405908e0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140592fd0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1405908e0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140592fd0
