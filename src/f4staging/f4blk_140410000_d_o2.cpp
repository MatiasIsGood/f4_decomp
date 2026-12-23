// src/f4staging/f4blk_140410000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"

// @f4 0x14041d010
namespace f4m_14041d010 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140428930(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_14041d010(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140428930(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14041d010

// @f4 0x14041d080
namespace f4m_14041d080 {
struct DispatchVisitor;

struct DispatchEntry;
struct DispatchEntries
{
    DispatchEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
};

struct DispatchList
{
    DispatchEntries storage;
    uint32_t count;
};

struct DispatchLock
{
    uint32_t writerThread;
    uint32_t lockState;
};

struct DispatchTable
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    DispatchList list;
    uint64_t unknown70;
    DispatchLock listLock;
};

void FUN_141b10930(DispatchLock* lock);
void FUN_141b10bf0(DispatchLock* lock);
int FUN_14041d010(DispatchList* list, DispatchVisitor* visitor);

struct ReadGuard
{
    DispatchLock* lock;

    void Enter(DispatchLock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

void FUN_14041d080(DispatchTable* table, DispatchVisitor* visitor)
{
    ReadGuard guard;
    guard.Enter(&table->listLock);
    FUN_14041d010(&table->list, visitor);
    guard.Leave();
}
}   // namespace f4m_14041d080

// @f4 0x14041d0d0
namespace f4m_14041d0d0 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0)
        {
            p = static_cast<T*>(data);
        }
        return p;
    }
    T* end() const
    {
        T* p = nullptr;
        if (size != 0)
        {
            p = static_cast<T*>(data) + size;
        }
        return p;
    }
};

struct TESBoundObject;  // src: PDB 1.10.155

// One entry of a BGSInventoryList's item array.  src: PDB 1.10.155
struct BGSInventoryItem
{
    TESBoundObject* pObject;
    void* spStackData;  // BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount>
};

// src: PDB 1.10.155
struct GetBestLightFunctor
{
};

// InventoryScoringFunctor::operator()  // src: PDB 1.10.155
BSContainer::ForEachResult FUN_140428930(GetBestLightFunctor* functor, const BGSInventoryItem* item);

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<GetBestLightFunctor>  // src: PDB 1.10.155
BSContainer::ForEachResult FUN_14041d0d0(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>* inventoryArray,
                                        GetBestLightFunctor* functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem* it = inventoryArray->begin(), *itEnd = inventoryArray->end(); it != itEnd; ++it)
    {
        result = FUN_140428930(functor, it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_14041d0d0

// @f4 0x14041d140
namespace f4m_14041d140 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041d140 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041d140* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041d140* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041d140 {
    explicit ReadLockGuard14041d140(ReadWriteLock14041d140* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041d140() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041d140* lock;
};

struct Collection14041d140 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041d140 lock;  // 78

    void FUN_14041d140(void* argument);
};
// Work on the items with `argument`.
void FUN_14041d0d0(void* items, void* argument) throw();

// Run FUN_14041d0d0 on the items under the read lock.
void Collection14041d140::FUN_14041d140(void* argument)
{
    ReadLockGuard14041d140 guard(&lock);
    FUN_14041d0d0(items, argument);
}
}   // namespace f4m_14041d140

// @f4 0x14041d190
namespace f4m_14041d190 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140428930(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_14041d190(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140428930(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14041d190

// @f4 0x14041d200
namespace f4m_14041d200 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041d200 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041d200* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041d200* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041d200 {
    explicit ReadLockGuard14041d200(ReadWriteLock14041d200* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041d200() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041d200* lock;
};

struct Collection14041d200 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041d200 lock;  // 78

    void FUN_14041d200(void* argument);
};
// Work on the items with `argument`.
void FUN_14041d190(void* items, void* argument) throw();

// Run FUN_14041d190 on the items under the read lock.
void Collection14041d200::FUN_14041d200(void* argument)
{
    ReadLockGuard14041d200 guard(&lock);
    FUN_14041d190(items, argument);
}
}   // namespace f4m_14041d200

// @f4 0x14041d250
namespace f4m_14041d250 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1404284d0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_14041d250(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1404284d0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14041d250

// @f4 0x14041d2c0
namespace f4m_14041d2c0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041d2c0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041d2c0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041d2c0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041d2c0 {
    explicit ReadLockGuard14041d2c0(ReadWriteLock14041d2c0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041d2c0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041d2c0* lock;
};

struct Collection14041d2c0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041d2c0 lock;  // 78

    void FUN_14041d2c0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041d250(void* items, void* argument) throw();

// Run FUN_14041d250 on the items under the read lock.
void Collection14041d2c0::FUN_14041d2c0(void* argument)
{
    ReadLockGuard14041d2c0 guard(&lock);
    FUN_14041d250(items, argument);
}
}   // namespace f4m_14041d2c0

// @f4 0x14041d310
namespace f4m_14041d310 {
struct Form;
struct InventoryStack;

typedef uint32_t (*GetSlotMask)(const Form* form);

struct Form
{
    const GetSlotMask* virtualMethods;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t type;

    uint32_t GetFilledSlots() const
    {
        const size_t getFilledSlotsIndex = 0x47;
        return virtualMethods[getFilledSlotsIndex](this);
    }
};

struct InventoryItem
{
    Form* form;
    InventoryStack* stacks;
};

struct InventoryItems
{
    InventoryItem* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    InventoryItem* At(uint32_t index) const
    {
        InventoryItem* item = 0;
        if (count)
            item = entries + index;
        return item;
    }
};

bool FUN_1401a6c20(const InventoryItem* item, uint32_t stackIndex);

uint32_t FUN_14041d310(const InventoryItems* inventory, uint32_t* slotMask)
{
    const uint8_t light = 0x22;
    const uint8_t weapon = 0x2B;
    const uint8_t ammo = 0x2C;

    InventoryItem* item = inventory->At(0);
    InventoryItem* end = inventory->At(inventory->count);
    for (; item != end; ++item)
    {
        if (!item->form || !FUN_1401a6c20(item, 0))
            continue;

        Form* form = item->form;
        const uint32_t type = form->type;
        if (type != light && type - weapon > ammo - weapon)
            *slotMask |= form->GetFilledSlots();
    }
    return 1;
}
}   // namespace f4m_14041d310

// @f4 0x14041d3a0
namespace f4m_14041d3a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041d3a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041d3a0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041d3a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041d3a0 {
    explicit ReadLockGuard14041d3a0(ReadWriteLock14041d3a0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041d3a0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041d3a0* lock;
};

struct Collection14041d3a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041d3a0 lock;  // 78

    void FUN_14041d3a0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041d310(void* items, void* argument) throw();

// Run FUN_14041d310 on the items under the read lock.
void Collection14041d3a0::FUN_14041d3a0(void* argument)
{
    ReadLockGuard14041d3a0 guard(&lock);
    FUN_14041d310(items, argument);
}
}   // namespace f4m_14041d3a0

// @f4 0x14041d3f0
namespace f4m_14041d3f0 {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    virtual uint32_t unknown000(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_14041d3f0(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_14041d3f0(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->unknown000(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14041d3f0

// @f4 0x14041d460
namespace f4m_14041d460 {
struct Entry {
    void* a;
    void* b;
};

struct EntryArray {
    Entry* entries;
    uint32_t capacity;
    uint32_t pad;
    uint32_t count;
};

bool FUN_1401a6d20(Entry* entry, uint32_t flag);

inline int VisitEntry(Entry* entry, bool* found) {
    int result = 1;
    if (FUN_1401a6d20(entry, 0x88)) {
        *found = true;
        result = 0;
    }
    return result;
}

int FUN_14041d460(EntryArray* array, bool* found) {
    Entry* it = array->count == 0 ? 0 : array->entries;
    Entry* end = array->count == 0 ? 0 : array->entries + array->count;
    int result = 1;
    for (; it != end; ++it) {
        result = VisitEntry(it, found);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14041d460

// @f4 0x14041d500
namespace f4m_14041d500 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041d500 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041d500* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041d500* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041d500 {
    explicit ReadLockGuard14041d500(ReadWriteLock14041d500* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041d500() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041d500* lock;
};

struct Collection14041d500 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041d500 lock;  // 78

    void FUN_14041d500(void* argument);
};
// Work on the items with `argument`.
void FUN_14041d460(void* items, void* argument) throw();

// Run FUN_14041d460 on the items under the read lock.
void Collection14041d500::FUN_14041d500(void* argument)
{
    ReadLockGuard14041d500 guard(&lock);
    FUN_14041d460(items, argument);
}
}   // namespace f4m_14041d500

// @f4 0x14041d550
namespace f4m_14041d550 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

class TESBoundObject;
class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint8_t storage[0x10];
        Stack* nextStack;
        ExtraDataList* extra;
    };

    TESBoundObject* object;
    Stack* stackData;
};

class HasQuestObjectFunctor {
public:
    bool bFound;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        const BGSInventoryItem::Stack* stack = item.stackData;
        while (result == BSContainer::Continue && stack) {
            result = BSContainer::Continue;
            if (stack->extra->HasQuestObjectAlias()) {
                bFound = true;
                result = BSContainer::Stop;
            }
            stack = stack->nextStack;
        }
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }
};

template<class T> class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : current(p) {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    template<class F> BSContainer::ForEachResult ForEach(F& functor) const;
};

// src: PC_PDB_2019 0x14041d550
template<class T, class Allocator> template<class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(HasQuestObjectFunctor&) const;
}   // namespace f4m_14041d550

// @f4 0x14041d610
namespace f4m_14041d610 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041d610 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041d610* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041d610* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041d610 {
    explicit ReadLockGuard14041d610(ReadWriteLock14041d610* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041d610() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041d610* lock;
};

struct Collection14041d610 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041d610 lock;  // 78

    void FUN_14041d610(void* argument);
};
// Work on the items with `argument`.
void FUN_14041d550(void* items, void* argument) throw();

// Run FUN_14041d550 on the items under the read lock.
void Collection14041d610::FUN_14041d610(void* argument)
{
    ReadLockGuard14041d610 guard(&lock);
    FUN_14041d550(items, argument);
}
}   // namespace f4m_14041d610

// @f4 0x14041d660
namespace f4m_14041d660 {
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

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject : public TESForm {
};

// src: RTTI
class TESAmmo : public TESBoundObject {
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kARMO = 0x1d,
    kLIGH = 0x22,
    kWEAP = 0x2b,
    kAMMO = 0x2c
};

struct InitWornFunctor;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachStack<InitWornFunctor>  // src: modding community (Buffout 4 PDB)
    void FUN_140421a10(InitWornFunctor& functor);

    TESBoundObject* object;
    void* stacks;
};

// The parts an actor wears.  src: RTTI
class BipedAnim {
public:
    // BipedAnim::SetBipedAmmo  // src: modding community (Buffout 4 PDB)
    void FUN_1401c0960(TESAmmo* ammo);
};

// Sets up the worn items of an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct InitWornFunctor {
    // InitWornFunctor::ItemQualifies  // src: modding community (Buffout 4 PDB)
    bool FUN_14042bd80(BGSInventoryItem& item);

    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (FUN_14042bd80(item)) {
            ammoSet = false;
            object = item.object;
            if (object) {
                switch (object->formType) {
                case kARMO:
                case kLIGH:
                case kWEAP:
                    formType = object->formType;
                    item.FUN_140421a10(*this);
                    break;
                case kAMMO:
                    (*biped)->FUN_1401c0960(static_cast<TESAmmo*>(object));
                    ammoSet = true;
                    break;
                }
            }
        }
        return BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    BipedAnim** biped;        // src: reasoned (+0x8)
    uint8_t pad10[0x4];
    uint32_t formType;        // src: reasoned (+0x14)
    TESBoundObject* object;   // src: reasoned (+0x18)
    uint8_t pad20[0x1];
    bool ammoSet;             // src: reasoned (+0x21)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<InitWornFunctor>(InitWornFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14041d660

// @f4 0x14041d710
namespace f4m_14041d710 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041d710 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041d710* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041d710* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041d710 {
    explicit ReadLockGuard14041d710(ReadWriteLock14041d710* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041d710() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041d710* lock;
};

struct Collection14041d710 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041d710 lock;  // 78

    void FUN_14041d710(void* argument);
};
// Work on the items with `argument`.
void FUN_14041d660(void* items, void* argument) throw();

// Run FUN_14041d660 on the items under the read lock.
void Collection14041d710::FUN_14041d710(void* argument)
{
    ReadLockGuard14041d710 guard(&lock);
    FUN_14041d660(items, argument);
}
}   // namespace f4m_14041d710

// @f4 0x14041d760
namespace f4m_14041d760 {
struct Form;
struct InventoryStack;

struct InventoryItem
{
    Form* form;
    InventoryStack* stacks;
};

enum InventoryVisitResult : uint32_t
{
    ContinueTraversal = 1
};

struct InventoryVisitor
{
    virtual ~InventoryVisitor();
    virtual InventoryVisitResult Visit(const InventoryItem& item) = 0;
};

struct InventoryItems
{
    InventoryItem* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    const InventoryItem* At(uint32_t index) const
    {
        const InventoryItem* item = 0;
        if (count)
            item = entries + index;
        return item;
    }
};

InventoryVisitResult FUN_14041d760(const InventoryItems* inventory, InventoryVisitor* visitor)
{
    const InventoryItem* current = inventory->At(0);
    const InventoryItem* end = inventory->At(inventory->count);
    InventoryVisitResult result = ContinueTraversal;
    for (; current != end; ++current)
    {
        result = visitor->Visit(*current);
        if (result != ContinueTraversal)
            break;
    }
    return result;
}
}   // namespace f4m_14041d760

// @f4 0x14041d7d0
namespace f4m_14041d7d0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041d7d0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041d7d0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041d7d0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041d7d0 {
    explicit ReadLockGuard14041d7d0(ReadWriteLock14041d7d0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041d7d0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041d7d0* lock;
};

struct Collection14041d7d0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041d7d0 lock;  // 78

    void FUN_14041d7d0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041d760(void* items, void* argument) throw();

// Run FUN_14041d760 on the items under the read lock.
void Collection14041d7d0::FUN_14041d7d0(void* argument)
{
    ReadLockGuard14041d7d0 guard(&lock);
    FUN_14041d760(items, argument);
}
}   // namespace f4m_14041d7d0

// @f4 0x14041da80
namespace f4m_14041da80 {
struct InventoryVisitor;

struct Inventory
{
    virtual ~Inventory();
    long referenceCount;
};

struct InventoryReference
{
    Inventory* inventory;

    InventoryReference() : inventory(0) {}

    void Release()
    {
        Inventory* value = inventory;
        if (value && _InterlockedDecrement(&value->referenceCount) == 0)
        {
            delete value;
        }
    }
};

struct InventoryProvider
{
    virtual ~InventoryProvider();
    virtual void* GetOwner();
    virtual void* GetContext();
    virtual bool HasInventory();
    virtual bool GetInventory(InventoryReference& inventory);

    void FUN_14041da80(InventoryVisitor* visitor);
};

void FUN_14041d9a0(Inventory* inventory, InventoryVisitor* visitor);

void InventoryProvider::FUN_14041da80(InventoryVisitor* visitor)
{
    InventoryReference inventory;
    if (GetInventory(inventory))
    {
        FUN_14041d9a0(inventory.inventory, visitor);
    }
    inventory.Release();
}
}   // namespace f4m_14041da80

// @f4 0x14041dad0
namespace f4m_14041dad0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_14041dad0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_14041dad0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_14041dad0

// @f4 0x14041dba0
namespace f4m_14041dba0 {
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> class BSTSmartPointer {
public:
    T* pPtr;
};
template <class TObject>
class NiPointer
{
public:
    NiPointer(TObject& object) : m_pObject(&object) { m_pObject = Acquire(object); }
    static TObject* Acquire(TObject& object)
    {
        object.IncRefCount();
        return &object;
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
private:
    TObject* m_pObject;
};

class TESForm;
class NiTimeController;
class NiExtraDataContainer;

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiNode;

class NiAVObject : public NiObjectNET
{
public:
    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }

    NiNode* m_pkParent;

};

class NiNode : public NiAVObject
{
};

class TBO_InstanceData;
class WeaponAnimationGraphManagerHolder;
class ModelReferenceEffect;
class BGSObjectInstanceExtra;
class TESObjectARMA;
class TESModel;
class BGSTextureSet;

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

namespace BSModelDB
{
    class HandleList;

    class HandleListHead
    {
    public:
        HandleList* pHead;
    };
}

struct BIPOBJECT
{
    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
};

typedef NiPointer<NiAVObject> ParentBonePointer;

struct ObjectPage
{
    ParentBonePointer entries[32];
    ObjectPage* next;
};

struct ObjectIterator
{
    ParentBonePointer* position;
    ObjectPage* page;

};

struct ParentBoneArena
{
    class ScrapHeap* allocator;
    ObjectPage* firstPage;
    ObjectPage** tailLink;
    ObjectPage* lastPage;
    ObjectPage* freePages;
    ParentBonePointer* end;
    ParentBonePointer* begin;
    uint32_t size;

    ParentBonePointer* EndPosition() const
    {
        ParentBonePointer* position = end;
        if (lastPage && position >= lastPage->entries + 32 && lastPage->next)
            position = lastPage->next->entries;
        return position;
    }

};

void* FUN_1403056e0(ParentBoneArena* arena);

struct CullBoneHelperVisit {
    ParentBoneArena& parentBones;
};

class TESObjectREFR;
class BipedAnim : public BSIntrusiveRefCounted {
public:
    void FUN_14041dba0(const CullBoneHelperVisit& visitor) const;
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hActorRef;
};

void BipedAnim::FUN_14041dba0(const CullBoneHelperVisit& visitor) const
{
    for (unsigned int i = 0; i < 44; ++i)
    {
        const BIPOBJECT& slot = object[i];
        if (slot.spPartClone.getPtr() && slot.spPartClone->GetParent())
        {
            NiAVObject* parent = slot.spPartClone->GetParent();
            parent->IncRefCount();
            ParentBoneArena& parents = visitor.parentBones;
            int foundIndex = -1;
            int index = 0;
            ObjectIterator front;
            ObjectIterator back;
            const ObjectIterator* first;
            if (parents.begin == parents.end)
            {
                back.position = parents.EndPosition();
                back.page = 0;
                first = &back;
            }
            else
            {
                ObjectPage* page = parents.firstPage;
                front.position = page ? parents.begin : 0;
                front.page = page;
                first = &front;
            }
            ParentBonePointer* position = first->position;
            ObjectPage* page = first->page;
            ParentBonePointer* limit = parents.EndPosition();
            while (position != limit)
            {
                if (position->getPtr() == parent)
                {
                    foundIndex = index;
                    break;
                }
                ParentBonePointer* pageEnd = page->entries + 32;
                ++position;
                ++index;
                if (position >= pageEnd)
                {
                    page = page->next;
                    if (page)
                        position = page->entries;
                }
            }
            if (foundIndex == -1)
            {
                void* storage = FUN_1403056e0(&parents);
                if (storage)
                    new (storage) NiPointer<NiAVObject>(*parent);
            }
            parent->DecRefCount();
        }
    }
}
}   // namespace f4m_14041dba0

// @f4 0x14041dcf0
namespace f4m_14041dcf0 {
struct Condition;

struct ConditionSet {
    uint8_t conditionState[0x128];
    Condition** entries;
    uint16_t capacity;
    uint16_t count;
};

struct ConditionVisit {
    bool* matched;
    const uint8_t* mode;
};

extern bool FUN_1404163c0(Condition* condition, uint8_t mode);

uint32_t FUN_14041dcf0(const ConditionSet* conditions, const ConditionVisit* visit) {
    uint32_t index = 0;
    uint32_t status = 1;
    do {
        if (index >= conditions->count)
            break;
        Condition* condition = conditions->entries[index];
        if (condition) {
            *visit->matched = FUN_1404163c0(condition, *visit->mode);
            status = *visit->matched ? 0 : 1;
        }
        ++index;
    } while (status == 1);
    return status;
}
}   // namespace f4m_14041dcf0

// @f4 0x14041dd70
namespace f4m_14041dd70 {
// Walks a node's children, forwarding a matching body-part node to the task
// queue and refreshing the actor's AI process with the remaining node tree.
// src: PC_PDB_2019 0x14041dd70

class NiAVObject;
class NiNode;
class AIProcess;
class BGSBodyPartData;
class Actor;
class TaskQueueInterface;

extern void* DAT_1458d5010;
extern TaskQueueInterface* DAT_145ac64f0;

class NiAVObject {
public:
    virtual void* FirstVirtual() = 0;
    virtual void* SecondVirtual() = 0;
    virtual void* ThirdVirtual() = 0;
    virtual void* FourthVirtual() = 0;
    virtual void* GetMatchingNode() = 0;

    void* m_unused;
    void* m_typeTag;
};

class NiNode {
public:
    char m_padding[0x128];
    NiAVObject** m_children;
    char m_padding2[2];
    uint16_t m_childCount;
};

class BGSBodyPartData {};
class AIProcess {};

class Actor {
public:
    char m_padding[0x300];
    AIProcess* m_process;
};

class TaskQueueInterface {};

void FUN_140d58ae0(TaskQueueInterface* queue, NiAVObject* node);
BGSBodyPartData* FUN_140d6fdc0(Actor* actor);
void FUN_140e783c0(AIProcess* process, NiNode* node, BGSBodyPartData* parts);

struct Functor {
    Actor** m_actor;
    NiNode** m_node;
};

int FUN_14041dd70(const NiNode* node, const Functor& functor) {
    int result = 1;
    unsigned int i = 0;
    while (result == 1) {
        unsigned int count = node->m_childCount;
        if (i >= count)
            break;
        NiAVObject* child = node->m_children[i];
        if (child) {
            if (child->GetMatchingNode() && child->m_typeTag == DAT_1458d5010) {
                FUN_140d58ae0(DAT_145ac64f0, child);
                Actor* actor = *functor.m_actor;
                if (actor) {
                    AIProcess* process = actor->m_process;
                    if (process) {
                        FUN_140e783c0(process, *functor.m_node, FUN_140d6fdc0(actor));
                    }
                }
                result = 0;
            } else {
                result = 1;
            }
        }
        ++i;
    }
    return result;
}
}   // namespace f4m_14041dd70

// @f4 0x14041de40
namespace f4m_14041de40 {
struct Node_14041de40 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void* unk40() = 0;
};

struct Info_14041de40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t flags;
    uint8_t byteValue;
};

struct BigObject_14041de40 {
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t flags108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    void* expected2e0;
};

struct Self_14041de40 {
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    Node_14041de40** nodes;
    uint16_t unk130;
    uint16_t count;
};

struct Context_14041de40 {
    uint8_t* value;
    BigObject_14041de40** target;
    void* lookupContext;
    BigObject_14041de40** flagTarget;
};

extern char DAT_146542bd8;
extern void* DAT_145ac64f0;

Info_14041de40* FUN_141b97a10(Node_14041de40* node, const char* name);
void* FUN_14003ca20(uint32_t flags, const uint8_t* data, uint8_t value);
void* FUN_140411410(void* context, uint64_t* out);
void FUN_140d58c80(void* manager, void* item, Node_14041de40* node, bool flag);

int FUN_14041de40(Self_14041de40* self, Context_14041de40* context)
{
    int result = 1;
    uint32_t index = 0;
    for (; result == 1; ++index)
    {
        if (index >= self->count)
            break;
        Node_14041de40* node = self->nodes[index];
        if (node == 0)
            continue;
        result = 1;
        if (node->unk40() == 0)
            continue;
        Info_14041de40* info = FUN_141b97a10(node, &DAT_146542bd8);
        if (info == 0)
            continue;
        uint32_t flags = info->flags;
        if (flags == 0)
            continue;
        uint8_t* valuePtr = context->value;
        uint8_t value = *valuePtr;
        if (value != 0xff && info->byteValue != value)
            continue;
        void* found = FUN_14003ca20(flags, valuePtr, value);
        if (found != context->target[0]->expected2e0)
            continue;
        void* manager = DAT_145ac64f0;
        uint64_t scratch;
        void* item = FUN_140411410(context->lookupContext, &scratch);
        FUN_140d58c80(manager, item, node, true);
        context->flagTarget[0]->flags108 &= 0xffffffffbfffffffULL;
        result = 0;
    }
    return result;
}
}   // namespace f4m_14041de40

// @f4 0x14041df40
namespace f4m_14041df40 {
typedef uint64_t code_t(...);

void FUN_141b9cd00(void*);

static bool HasNext(void* node, uint32_t index)
{
    return index < *(uint16_t*)((uint8_t*)node + 0x132) && node != 0;
}

int FUN_14041df40(void* node)
{
    uint32_t i = 0;
    while (HasNext(node, i))
    {
        void** children = *(void***)((uint8_t*)node + 0x128);
        void* child = children[i];
        if (child != 0)
        {
            void* step = (void*)((code_t**)*(void**)child)[8](child);
            if (step != 0)
            {
                uint64_t result = ((code_t**)*(void**)step)[0x1d8 / 8](step);
                if (result != 0)
                {
                    FUN_141b9cd00((void*)result);
                }
            }
        }
        ++i;
    }
    return 1;
}
}   // namespace f4m_14041df40

// @f4 0x14041dfb0
namespace f4m_14041dfb0 {
// Walks a list of entries in order: each entry present becomes the target's current object (with its count, at
// least 1, passed to the target's helper when it has one) and is handed to the context's step. The walk ends
// early when a step answers other than 1; returns the last answer, or 1.

typedef unsigned int uint32_t;

class Object;
class Context;

struct Entry
{
    uint32_t count;
    Object* object;
};

struct Helper
{
    unsigned char unknown000[0x20];
    uint32_t count;
};

struct Target
{
    void SetCurrent(Object* object, uint32_t count)
    {
        current = object;
        if (helper)
            helper->count = count < 1 ? 1 : count;
    }

    Object* current;
    Helper* helper;
};

uint32_t FUN_1404284d0(Context* context, Target* target);  // one step

struct StepArguments
{
    uint32_t Visit(Entry* entry) const
    {
        uint32_t result = 1;
        if (entry)
        {
            target->SetCurrent(entry->object, entry->count);
            result = FUN_1404284d0(context, target);
        }
        return result;
    }

    Target* target;
    Context* context;
};


class EntryList
{
public:
    uint32_t FUN_14041dfb0(const StepArguments& arguments);

    unsigned char unknown000[8];
    Entry** entries;
    uint32_t count;
};

uint32_t EntryList::FUN_14041dfb0(const StepArguments& arguments)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < count; ++index)
    {
        result = arguments.Visit(entries[index]);
        if (result != 1)
            index = count;
    }
    return result;
}
}   // namespace f4m_14041dfb0
