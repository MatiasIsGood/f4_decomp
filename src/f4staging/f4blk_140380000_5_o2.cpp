// src/f4staging/f4blk_140380000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"

// @f4 0x140385060
namespace f4m_140385060 {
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

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kLCTN = 0x6b
};

// A location.  src: RTTI
class BGSLocation : public TESForm {
};

// _lambda_15106a3c1d8b865cc749c66cef9b00d1_: the work done on each location (its type has no name in C++).
struct LocationWork15106a3c {
    // _lambda_15106a3c1d8b865cc749c66cef9b00d1_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140383260(BGSLocation* location);

    BSContainer::ForEachResult operator()(BGSLocation* location) { return FUN_140383260(location); }
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfTypeT<BGSLocation,_lambda_15106a3c1d8b865cc749c66cef9b00d1_>  // src: modding community (Buffout 4 PDB)
    template <class T, class F>
    void FUN_140385060(F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the lambda on each location until it says to stop.
template <>
void TESDataHandler::FUN_140385060<BGSLocation, LocationWork15106a3c>(LocationWork15106a3c& functor)
{
    for (TESForm*& form : formArrays[kLCTN]) {
        if (form && functor(static_cast<BGSLocation*>(form)) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_140385060

// @f4 0x1403850d0
namespace f4m_1403850d0 {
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

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void FUN_140d09a20(uint32_t formID, uint32_t flags);
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void FUN_140d09aa0(TESForm* form, uint32_t flags);
    // BGSSaveGameBuffer::SaveDataEndian  // src: modding community (Buffout 4 PDB)
    void FUN_140d09eb0(void* data, uint32_t size, uint32_t elementSize, uint32_t flags);
};

// The data of a special reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (8 bytes)
struct SpecialRefMetaData {
    uint32_t data[2];
};

// A hash table: form ids to special reference data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SpecialRefTable {
public:
    struct Entry {
        uint32_t key;
        SpecialRefMetaData value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_b76d3fb3e5be4f827fe5a29525598bbe_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1403850d0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_b76d3fb3e5be4f827fe5a29525598bbe_: saves each form id with its data (its type has no name in C++).
struct SaveSpecialRefs {
    BSContainer::ForEachResult operator()(uint32_t& formID, SpecialRefMetaData& data)
    {
        buffer->FUN_140d09a20(formID, 0);
        buffer->FUN_140d09eb0(&data, 8, 1, 0);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SpecialRefTable::FUN_1403850d0<SaveSpecialRefs>(SaveSpecialRefs& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403850d0

// @f4 0x1403851a0
namespace f4m_1403851a0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The base of every form.  src: PC_PDB_2019 (BaseFormComponent, TESForm layouts), f4decomp_symbols.json
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (BSScrapArrayAllocator layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

class Unknown1403851a0Array;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1403851a0Functor {
    const void* const* vtable;
    Unknown1403851a0Array* allocator;
};

// A BSTArray<BGSLocation*, BSScrapArrayAllocator>.
class Unknown1403851a0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(TESForm* const& item)
    {
        Unknown1403851a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(TESForm*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<TESForm**>(pBuffer) + index) TESForm*(item);
    }
};

// The lambda of a location: collects every other location of a set of form IDs.
struct Unknown1403851a0Lambda {
    void operator()(const uint32_t& id) const
    {
        if (id != location->iFormID) {
            TESForm* form = TESForm::GetFormByNumericID(id);
            if (form && form->cFormType == 0x6b) {
                locations->Add(form);
            }
        }
    }

    TESForm* location;
    Unknown1403851a0Array* locations;
};

// BSTSetBase<...>::SetForEachConstShimFunctor<lambda>: hands each key to the lambda.
struct Unknown1403851a0Shim {
    bool operator()(const uint32_t& key) const
    {
        functor(key);
        return true;
    }

    const Unknown1403851a0Lambda& functor;
};

// One entry of a BSTSet<unsigned int>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown1403851a0Entry {
    uint32_t key;
    Unknown1403851a0Entry* pNext;
};

// Whether entry is a free entry before last.
inline bool Unknown1403851a0SkipEntry(const Unknown1403851a0Entry* entry, const Unknown1403851a0Entry* last)
{
    return entry < last && !entry->pNext;
}

// src: PC_PDB_2019 (empty bases of BSTScatterTableKernel and BSTScatterTableBase)
struct Unknown1403851a0Traits {
};
struct Unknown1403851a0HashPolicy {
};
struct Unknown1403851a0HeapAllocator {
};

// src: PC_PDB_2019 (BSTScatterTableKernel layout)
class Unknown1403851a0Kernel : public Unknown1403851a0Traits, public Unknown1403851a0HashPolicy {
public:
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Unknown1403851a0Entry* pTerminator;
};

// A BSTScatterTableBase of a BSTSet<unsigned int>.  src: PC_PDB_2019 0x1403851a0
class Unknown1403851a0Table : public Unknown1403851a0Kernel, public Unknown1403851a0HeapAllocator {
protected:
    // Calls aFunctor on every key of the table.
    void FUN_1403851a0(const Unknown1403851a0Shim& aFunctor) const;

public:
    Unknown1403851a0Entry* pTable;
};

void Unknown1403851a0Table::FUN_1403851a0(const Unknown1403851a0Shim& aFunctor) const
{
    Unknown1403851a0Entry* entry = nullptr;
    Unknown1403851a0Entry* last = nullptr;
    if (pTable) {
        entry = pTable;
        last = pTable + uiSize;
        while (Unknown1403851a0SkipEntry(entry, last)) {
            ++entry;
        }
    }
    Unknown1403851a0Entry* end;
    if (pTable) {
        end = pTable + uiSize;
    } else {
        end = nullptr;
    }
    while (entry != end) {
        aFunctor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace f4m_1403851a0

// @f4 0x1403852c0
namespace f4m_1403852c0 {
// src: PC_PDB_2019 (FormType, reduced)
enum FormType
{
    kLCRT = 5   // BGSLocationRefType
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    char pad08[0x1a - 0x08];
    unsigned char formType;   // 1a
};

class BGSLocation;

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced to iteration)
template <class T>
class BSTHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return !size ? 0 : (T*)data; }

    T* end() const { return !size ? 0 : (T*)data + size; }
};

// src: PC_PDB_2019 (BGSListForm, reduced)
class BGSListForm : public TESForm
{
public:
    template <class Func>
    void ForEachInList(const Func& arFunc)
    {
        TESForm** it = ArrayOfForms.begin();
        TESForm** last = ArrayOfForms.end();
        for (; it != last; ++it)
            arFunc(*it);
    }


    BSTHeapArray<TESForm*> ArrayOfForms;   // 20
};

// The counting lambda handed down to the special-reference walk (captures the count by reference).
struct CountRefFunc
{
    unsigned int& ruiCount;

private:
    CountRefFunc& operator=(const CountRefFunc&);
};

// The per-reference lambda of BGSLocation::ForEachSpecialRef (captures by reference).
struct MatchRefTypeFunc
{
    TESForm*& rpRefType;
    bool& rbFound;
    CountRefFunc& rCounter;

private:
    MatchRefTypeFunc& operator=(const MatchRefTypeFunc&);
};

// BGSLocation::ForEachSpecialRef<lambda>
void FUN_140385660(BGSLocation* apLocation, const MatchRefTypeFunc& arFunc);

// The lambda of the original: counts the location's special references of each ref type in the list.
struct CountSpecialRefsFunc
{
    void operator()(TESForm* apForm) const
    {
        if (apForm && apForm->formType == kLCRT)
        {
            bool bFound = false;
            unsigned int uiCount = 0;
            CountRefFunc counter = { uiCount };
            TESForm* pRefType = apForm;
            MatchRefTypeFunc func = { pRefType, bFound, counter };
            FUN_140385660(pLocation, func);
            ruiTotal += uiCount;
        }
    }

    BGSLocation* pLocation;
    unsigned int& ruiTotal;

private:
    CountSpecialRefsFunc& operator=(const CountSpecialRefsFunc&);
};

// src: PC_PDB_2019 0x1403852c0
template void BGSListForm::ForEachInList<CountSpecialRefsFunc>(const CountSpecialRefsFunc& arFunc);
}   // namespace f4m_1403852c0

// @f4 0x140385370
namespace f4m_140385370 {
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
};

struct FormTarget;

bool FUN_140480d10(FormTarget* target, TESForm* form);

// Search state: where to write the answer and what to look for.
struct FormSearch
{
    bool* found;         // 0x00
    FormTarget* target;  // 0x08
};

struct FormArray
{
    uint8_t pad00[0x20];
    TESForm** forms;     // 0x20
    uint8_t pad28[8];
    uint32_t count;      // 0x30

    TESForm** begin() { return count == 0 ? 0 : forms; }
    TESForm** end() { return count == 0 ? 0 : forms + count; }

    void FUN_140385370(FormSearch* search);
};

// Stops at the first type-5 form the target accepts, recording whether one was found.
void FormArray::FUN_140385370(FormSearch* search)
{
    TESForm** it = begin();
    TESForm** last = end();
    for (; it != last; ++it)
    {
        TESForm* form = *it;
        *search->found = form && form->formType == 5 && FUN_140480d10(search->target, form);
        if (*search->found)
            break;
    }
}
}   // namespace f4m_140385370

// @f4 0x140385400
namespace f4m_140385400 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSLocation;
class TESObjectCELL {
public:
    BGSLocation* GetLocation();
    void SetDetachTime(unsigned int detachTime, bool update);
};

struct ResetDetachTime {
    BGSLocation* location;

    BSContainer::ForEachResult operator()(TESObjectCELL* cell) const {
        if (cell->GetLocation() == location)
            cell->SetDetachTime(~0u, false);
        return BSContainer::kContinue;
    }
};

template<class T> struct NiTPrimitiveArray {
    virtual ~NiTPrimitiveArray();
    T* data;
    uint16_t capacity, size, effectiveSize, growBy;
};

class TESDataHandler {
public:
    uint8_t precedingFields[3928];
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;

    template<class F> BSContainer::ForEachResult ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt);
};

// src: PC_PDB_2019 0x140385400
template<class F> BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt)
{
    unsigned int count = arrayInteriorCells.size;
    unsigned int i = 0;
    if (apStartInt) {
        for (; i < count; ++i)
            if (apStartInt == arrayInteriorCells.data[i])
                break;
    }
    for (; i < count; ++i) {
        TESObjectCELL* cell = arrayInteriorCells.data[i];
        if (cell && arFunc(cell) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const ResetDetachTime&, TESObjectCELL*);
}   // namespace f4m_140385400

// @f4 0x140385510
namespace f4m_140385510 {
struct ReadWriteLock
{
    uint32_t writerThread;
    uint32_t lockCount;
};

void FUN_141b10930(ReadWriteLock* lock);
void FUN_141b10bf0(ReadWriteLock* lock);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* source)
    {
        lock = source;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct ExtraDataList
{
    void* first;
    void* last;
    const uint8_t* presence;
};

struct EntryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};
struct Visitor;
struct ExtraData
{
    void* vtable;
    ExtraData* next;
    uint16_t flags;
    uint8_t type;
};

ExtraData* FUN_140080680(const ExtraDataList* extraData, uint8_t type);
void FUN_140384980(EntryArray* entries, Visitor* visitor);

struct ArrayExtra
{
    ExtraData header;
    EntryArray entries;
};

struct LockedExtraDataList
{
    void* owner;
    ExtraDataList extraData;
    ReadWriteLock lock;

    void FUN_140385510(Visitor* visitor);
};

void LockedExtraDataList::FUN_140385510(Visitor* visitor)
{
    ReadScope scope;
    scope.Enter(&lock);
    ArrayExtra* extra = reinterpret_cast<ArrayExtra*>(FUN_140080680(&extraData, 0x8b));
    scope.Leave();

    if (extra)
        FUN_140384980(&extra->entries, visitor);
}
}   // namespace f4m_140385510

// @f4 0x140385660
namespace f4m_140385660 {
struct RefCounted {
    int32_t refCount;
};

struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
    uint64_t field_10;
};

struct Query {
    uint64_t* key;
    uint8_t* found;
    RefCounted** target;
};

struct Range {
    uint64_t first;
    uint64_t second;
    uint32_t bounds;
};

struct Collector {
    Range* range;
    uint32_t* result;
    Query* query;
};

struct Registry {
    char field_00[0x80];
    Entry* entries;
    char field_88[8];
    uint32_t entryCount;
    char field_94[0x3c];
    char table[1];
};

bool FUN_1405dbd90(uint32_t value);
bool FUN_140380600(uint32_t value);
bool FUN_140380820(uint32_t value);
void FUN_140384b90(void* table, Collector* collector);

uint32_t FUN_140385660(Registry* registry, Query* query)
{
    uint32_t result = 1;
    uint32_t count = registry->entryCount;
    for (uint32_t i = 0; i < count && result == 1; ++i) {
        Entry* entry = &registry->entries[i];
        if (entry->key == *query->key) {
            uint32_t value = entry->value;
            if (!FUN_1405dbd90(value) && !FUN_140380600(value) && !FUN_140380820(value)) {
                *query->found = 1;
            }
            RefCounted* target = *query->target;
            if (target) {
                ++target->refCount;
            }
        }
        result = (!*query->found || *query->target != 0) ? 1 : 0;
    }
    if (result == 1) {
        Range range = { 0, 0, 0x7fff7fff };
        Collector collector = { &range, &result, query };
        FUN_140384b90(registry->table, &collector);
    }
    return result;
}
}   // namespace f4m_140385660

// @f4 0x140385790
namespace f4m_140385790 {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct Container
{
    uint8_t gap0[0x80];
    ItemList items;
    uint8_t gap1[0x38];
    PairList pairs;
};

extern int FUN_140382ce0(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int FUN_140385790(Container* container, void* context)
{
    int result = 1;
    uint32_t count = container->items.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->items.allocator.data);
        result = FUN_140382ce0(context, entries + index);
    }
    if (result == 1) {
        Item item = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->pairs.begin(), *end = container->pairs.end(); pair != end; ++pair) {
            item.first = pair->first;
            item.second = pair->second;
            result = FUN_140382ce0(context, &item);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace f4m_140385790

// @f4 0x140385880
namespace f4m_140385880 {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct Container
{
    uint8_t gap0[0x80];
    ItemList items;
    uint8_t gap1[0x38];
    PairList pairs;
};

extern int FUN_140388a30(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int FUN_140385880(Container* container, void* context)
{
    int result = 1;
    uint32_t count = container->items.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->items.allocator.data);
        result = FUN_140388a30(context, entries + index);
    }
    if (result == 1) {
        Item item = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->pairs.begin(), *end = container->pairs.end(); pair != end; ++pair) {
            item.first = pair->first;
            item.second = pair->second;
            result = FUN_140388a30(context, &item);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace f4m_140385880

// @f4 0x1403859d0
namespace f4m_1403859d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1403859d0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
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
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1403859d0

// @f4 0x140385a40
namespace f4m_140385a40 {
struct HashEntry_140385a40 {
    uint32_t key;      
    uint32_t value;    
    uint8_t flag;      
    uint8_t pad[7];    
    HashEntry_140385a40* next;   
};

struct HashTable_140385a40 {
    uint32_t unk00;       
    uint32_t bucketCount; 
    uint32_t unk08;       
    uint32_t unk0c;       
    HashEntry_140385a40* end;       
};

struct Result {
    uint32_t value;  
    uint8_t flag;    
};

bool FUN_140385a40(HashTable_140385a40* table, HashEntry_140385a40* buckets, uint32_t hash, uint32_t* key, Result* out)
{
    HashEntry_140385a40* found = 0;
    if (buckets != 0) {
        HashEntry_140385a40* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        out->value = found->value;
        out->flag = found->flag;
    }
    return ok;
}
}   // namespace f4m_140385a40

// @f4 0x140385ab0
namespace f4m_140385ab0 {
struct HashEntry_140385ab0 {
    uint32_t key;      
    uint32_t value0;   
    uint32_t value1;   
    uint32_t unk0c;    
    HashEntry_140385ab0* next;   
};

struct HashTable_140385ab0 {
    uint32_t unk00;       
    uint32_t bucketCount; 
    uint32_t unk08;       
    uint32_t unk0c;       
    HashEntry_140385ab0* end;       
};

bool FUN_140385ab0(HashTable_140385ab0* table, HashEntry_140385ab0* buckets, uint32_t hash, const uint32_t* key, uint32_t* out)
{
    HashEntry_140385ab0* found = 0;
    if (buckets != 0) {
        HashEntry_140385ab0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        out[0] = found->value0;
        out[1] = found->value1;
    }
    return ok;
}
}   // namespace f4m_140385ab0

// @f4 0x140385ba0
namespace f4m_140385ba0 {
struct PluginFile;

struct ScratchBuffer
{
    uint8_t* data;
    uint32_t size;
};

struct SubrecordHeader
{
    uint16_t recordTag;
    uint32_t compressionFlags;
    uint32_t size;
};

struct SubrecordReader
{
    const uint8_t* cursor;
    uint16_t recordTag;

    void ReadByte(uint8_t& destination)
    {
        uint8_t byte = *cursor;
        ++cursor;
        destination = byte;
    }

    void ReadWord(void* destination)
    {
        uint8_t* bytes = static_cast<uint8_t*>(destination);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct LoadedEntry
{
    uint64_t identifier;
    uint8_t payload[12];
};

struct BufferedSubrecord
{
    ScratchBuffer storage;
    SubrecordReader reader;
};

void FUN_141b47f50(BufferedSubrecord* buffer);
void FUN_141b47fb0(BufferedSubrecord* buffer);
bool FUN_1401317f0(PluginFile* file, void* buffer, uint32_t size);

bool FUN_140385ba0(PluginFile* file, LoadedEntry* entries, uint32_t count)
{
    const SubrecordHeader& subrecord = *reinterpret_cast<const SubrecordHeader*>(
        reinterpret_cast<const uint8_t*>(file) + 0x2b0);
    BufferedSubrecord buffer;
    buffer.storage.size = subrecord.size;
    FUN_141b47f50(&buffer);

    buffer.reader.cursor = buffer.storage.data;
    buffer.reader.recordTag = subrecord.recordTag;
    bool loaded = FUN_1401317f0(file, buffer.storage.data, subrecord.size);
    if (loaded)
    {
        for (uint32_t index = 0; index < count; ++index)
        {
            uint32_t identifier = 0;
            buffer.reader.ReadWord(&identifier);
            buffer.reader.ReadWord(entries[index].payload);
            buffer.reader.ReadWord(entries[index].payload + 4);
            buffer.reader.ReadWord(entries[index].payload + 8);
            entries[index].identifier = identifier;
        }
    }

    FUN_141b47fb0(&buffer);
    return loaded;
}
}   // namespace f4m_140385ba0

// @f4 0x140385d30
namespace f4m_140385d30 {
struct TESFile;
struct UniqueNPCData;
bool FUN_140385d30(TESFile* self, UniqueNPCData* apData, unsigned int auiCount);

struct BSStreamer {
    struct ScrapAllocator {
        void* pData;
        uint32_t uiSize;
        uint32_t pad;
    protected:
        friend bool FUN_140385d30(TESFile* self, UniqueNPCData* apData, unsigned int auiCount);
        void Allocate();
        void Free();
    };
};

struct TESFile {
    uint8_t unk00[0x2b0];
    uint16_t usChunkFlags;
    uint8_t unk2b2[6];
    uint32_t uiActualChunkSize;
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
};

struct UniqueNPCData {
    uint64_t first;
    uint32_t mid;
    uint32_t pad;
    uint64_t third;
};

struct ChunkStream : BSStreamer::ScrapAllocator {
    const uint8_t* pCursor;
    uint16_t usFlags;
    __forceinline void Read(uint32_t& value)
    {
        uint8_t* dst = (uint8_t*)&value;
        dst[0] = *pCursor++;
        dst[1] = *pCursor++;
        dst[2] = *pCursor++;
        dst[3] = *pCursor++;
    }
};

union StreamWord {
    uint32_t value;
    uint8_t bytes[4];
};

// src: PC_PDB_2019 0x140385d30
bool FUN_140385d30(TESFile* self, UniqueNPCData* apData, unsigned int auiCount)
{
    ChunkStream streamer;
    streamer.uiSize = self->uiActualChunkSize;
    streamer.Allocate();
    streamer.pCursor = (const uint8_t*)streamer.pData;
    streamer.usFlags = self->usChunkFlags;
    bool ok = self->GetChunkData(streamer.pData, self->uiActualChunkSize);
    if (ok) {
        for (unsigned int i = 0; i < auiCount; i++) {
            uint32_t a = 0;
            streamer.Read(a);
            streamer.Read(apData[i].mid);
            uint32_t c = 0;
            streamer.Read(c);
            apData[i].first = a;
            apData[i].third = c;
        }
    }
    streamer.Free();
    return ok;
}
}   // namespace f4m_140385d30

// @f4 0x140385f40
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESFaction_DEFINED")
namespace f4m_140385f40 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESFaction_DEFINED
#define F4_FORM_REFERENCE_TESFaction_DEFINED
class TESFaction : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140385f40(FormReference<TESFaction>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESFaction*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140385f40
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESFaction_DEFINED")

// @f4 0x140385fc0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESNPC_DEFINED")
namespace f4m_140385fc0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESNPC_DEFINED
#define F4_FORM_REFERENCE_TESNPC_DEFINED
class TESNPC : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140385fc0(FormReference<TESNPC>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESNPC*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140385fc0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESNPC_DEFINED")
