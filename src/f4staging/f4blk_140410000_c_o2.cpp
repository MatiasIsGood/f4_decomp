// src/f4staging/f4blk_140410000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x14041c010
namespace f4m_14041c010 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESBoundObject : public TESForm {};
class BGSKeyword;
class BGSKeywordForm {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm*);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

class BGSInventoryItem {
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BSScrapArrayAllocator;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* entry) : pEntry(entry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
    private:
        const T* pEntry;
    };

    const_iterator begin() const {
        if (!size) return const_iterator(0);
        return const_iterator(static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        if (!size) return const_iterator(0);
        return const_iterator(static_cast<const T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

typedef BSTArray<unsigned int, BSScrapArrayAllocator> StackIndices;

// Capture names inferred from the stack visitor's keyword and inventory value checks.
struct lambda_aac15f3f0eb51315cf55832b00da3185 {
    const BGSInventoryItem& item;
    const BGSKeyword*& excludedKeyword;
    BGSKeywordForm*& keywordForm;
    const BGSInventoryItem*& bestItem;
    int& bestValue;
    StackIndices& indices;
    unsigned int& stackIndex;
};

BSContainer::ForEachResult FUN_140421500(const BGSInventoryItem* item,
    const lambda_aac15f3f0eb51315cf55832b00da3185& functor);

struct lambda_aa46ac5a19399fc874b078246864fa45 {
    const BGSKeyword*& excludedKeyword;
    const BGSInventoryItem*& bestItem;
    int& bestValue;
    StackIndices& indices;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const {
        unsigned int stackIndex = 0;
        BGSKeywordForm* keywordForm = BGSKeywordForm::GetFormAsKeywordForm(item.pObject);
        lambda_aac15f3f0eb51315cf55832b00da3185 visit = {
            item, excludedKeyword, keywordForm, bestItem, bestValue, indices, stackIndex
        };
        FUN_140421500(&item, visit);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14041c010
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor) const {
    const_iterator item = begin();
    const_iterator last = end();
    for (; item != last; ++item) {
        if (functor(*item) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult
BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(const lambda_aa46ac5a19399fc874b078246864fa45&) const;
}   // namespace f4m_14041c010

// @f4 0x14041c0d0
namespace f4m_14041c0d0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041c0d0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041c0d0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041c0d0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041c0d0 {
    explicit ReadLockGuard14041c0d0(ReadWriteLock14041c0d0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041c0d0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041c0d0* lock;
};

struct Collection14041c0d0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041c0d0 lock;  // 78

    void FUN_14041c0d0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041c010(void* items, void* argument) throw();

// Run FUN_14041c010 on the items under the read lock.
void Collection14041c0d0::FUN_14041c0d0(void* argument)
{
    ReadLockGuard14041c0d0 guard(&lock);
    FUN_14041c010(items, argument);
}
}   // namespace f4m_14041c0d0

// @f4 0x14041c120
namespace f4m_14041c120 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& arOther) const;
};

template <class T>
class BSTSmartPointer {
public:
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        BSTSmartPointer<ExtraDataList> spExtra;   // 18
    };
    const Stack* GetStackAt(uint32_t auiIndex) const;
};

class ScrapHeap;

class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;        // 00
    void* pBuffer;           // 08
    uint32_t uiBufferSize;   // 10
};

// The functor of the stack search: flags whether the stack at an index differs from the reference stack.
struct FindDifferentStackFunctor {
    BSContainer::ForEachResult operator()(const uint32_t& auiIndex) const {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(auiIndex);
        *pbDifferent = pStack && !pReference->spExtra->CompareListForUI(*pStack->spExtra);
        return *pbDifferent ? BSContainer::kContinue : BSContainer::kStop;
    }
    const BGSInventoryItem* pItem;             // 00
    bool* pbDifferent;                         // 08
    const BGSInventoryItem::Stack* pReference; // 10
};

class ScrapIndexArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(uint32_t* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        uint32_t& operator*() const { return *pItem; }
        uint32_t* pItem;
    };
    iterator begin() const { return iterator(size == 0 ? 0 : static_cast<uint32_t*>(pBuffer)); }
    iterator end() const { return iterator(size == 0 ? 0 : static_cast<uint32_t*>(pBuffer) + size); }

    BSContainer::ForEachResult FUN_14041c120(const FindDifferentStackFunctor& arFunctor) const;
};

BSContainer::ForEachResult ScrapIndexArray::FUN_14041c120(const FindDifferentStackFunctor& arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_14041c120

// @f4 0x14041c1e0
namespace f4m_14041c1e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    int GetInventoryValue(bool abUseInstance) const;

    TESBoundObject* pObject;
    void* pStackData;
};

// The lambda in TESObjectREFR.cpp that adds up the value of the inventory.
class lambda_c68653e89c518e8054d2831584be46f5
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        riValue += arItem.GetInventoryValue(true);
        return BSContainer::Continue;
    }

    int& riValue;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x14041c1e0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_c68653e89c518e8054d2831584be46f5>(const lambda_c68653e89c518e8054d2831584be46f5& functor) const;
}   // namespace f4m_14041c1e0

// @f4 0x14041c260
namespace f4m_14041c260 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041c260 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041c260* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041c260* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041c260 {
    explicit ReadLockGuard14041c260(ReadWriteLock14041c260* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041c260() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041c260* lock;
};

struct Collection14041c260 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041c260 lock;  // 78

    void FUN_14041c260(void* argument);
};
// Work on the items with `argument`.
void FUN_14041c1e0(void* items, void* argument) throw();

// Run FUN_14041c1e0 on the items under the read lock.
void Collection14041c260::FUN_14041c260(void* argument)
{
    ReadLockGuard14041c260 guard(&lock);
    FUN_14041c1e0(items, argument);
}
}   // namespace f4m_14041c260

// @f4 0x14041c3a0
namespace f4m_14041c3a0 {
struct Node_14041c3a0
{
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Element_14041c3a0
{
    Node_14041c3a0* object;
    uint64_t unk08;
};

struct Settings_14041c3a0
{
    uint8_t unk00[0xf8];
    uint64_t condition;
};

struct Context_14041c3a0
{
    Settings_14041c3a0* settings;
    int32_t* total;
};

struct Object_14041c3a0
{
    Element_14041c3a0* data;
    uint8_t unk08[8];
    uint32_t count;
};

int FUN_1401a61d0(Element_14041c3a0* element);

int FUN_14041c3a0(Object_14041c3a0* array, Context_14041c3a0* context)
{
    Element_14041c3a0* end = 0;
    Element_14041c3a0* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (Element_14041c3a0* element = begin; element != end; ++element)
    {
        if (context->settings->condition != 0 || element->object->type != 0x38)
            *context->total += FUN_1401a61d0(element);
    }
    return 1;
}
}   // namespace f4m_14041c3a0

// @f4 0x14041c430
namespace f4m_14041c430 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041c430 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041c430* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041c430* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041c430 {
    explicit ReadLockGuard14041c430(ReadWriteLock14041c430* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041c430() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041c430* lock;
};

struct Collection14041c430 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041c430 lock;  // 78

    void FUN_14041c430(void* argument);
};
// Work on the items with `argument`.
void FUN_14041c3a0(void* items, void* argument) throw();

// Run FUN_14041c3a0 on the items under the read lock.
void Collection14041c430::FUN_14041c430(void* argument)
{
    ReadLockGuard14041c430 guard(&lock);
    FUN_14041c3a0(items, argument);
}
}   // namespace f4m_14041c430

// @f4 0x14041c480
namespace f4m_14041c480 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool FUN_1401a6c20(Element* element, int flags);
extern int FUN_1404281f0(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_1404281f0(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_14041c480(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14041c480

// @f4 0x14041c510
namespace f4m_14041c510 {
struct ReadWriteLock
{
    uint32_t writerThread;
    uint32_t state;
};

struct RegistryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
    void* allocator;
};

struct Registry
{
    RegistryArray active;
    RegistryArray pending;
    void* context;
    void* owner;
    uint64_t generation;
    RegistryArray records;
    ReadWriteLock recordsLock;
};

struct Visitor;

void FUN_141b10930(ReadWriteLock* lock);
void FUN_141b10bf0(ReadWriteLock* lock);
int FUN_14041c480(RegistryArray* records, Visitor* visitor);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* readLock)
    {
        lock = readLock;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

void FUN_14041c510(Registry* registry, Visitor* visitor)
{
    ReadScope scope;
    scope.Enter(&registry->recordsLock);
    FUN_14041c480(&registry->records, visitor);
    scope.Leave();
}
}   // namespace f4m_14041c510

// @f4 0x14041c560
namespace f4m_14041c560 {
struct Object_14041c560
{
    uint8_t unk00[0x1a];       
    uint8_t kind;              
    uint8_t unk1b[0x28d];      
    uint32_t flags;            
    uint8_t unk2ac[0x34];      
    void* target;              
};

struct Object2_14041c560
{
    Object_14041c560* object;  
    uint64_t unk08;            
};

struct EntryArray_14041c560
{
    Object2_14041c560* data;     
    uint8_t unk08[8];          
    uint32_t count;            
};

struct Context_14041c560
{
    void* unk00;               
    void** unk08;              
};

void FUN_1404044f0(void* first, Object_14041c560* object, void* third);

int FUN_14041c560(EntryArray_14041c560* array, Context_14041c560* context)
{
    Object2_14041c560* end = 0;
    Object2_14041c560* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (Object2_14041c560* entry = begin; entry != end; ++entry)
    {
        Object_14041c560* object = entry->object;
        if (object->kind == 0x2b &&
            ((uint8_t)(object->flags >> 0x13) & 1) != 0 &&
            object->target != 0)
        {
            FUN_1404044f0(context->unk00, object, *context->unk08);
        }
    }
    return 1;
}
}   // namespace f4m_14041c560

// @f4 0x14041c5e0
namespace f4m_14041c5e0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041c5e0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041c5e0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041c5e0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041c5e0 {
    explicit ReadLockGuard14041c5e0(ReadWriteLock14041c5e0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041c5e0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041c5e0* lock;
};

struct Collection14041c5e0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041c5e0 lock;  // 78

    void FUN_14041c5e0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041c560(void* items, void* argument) throw();

// Run FUN_14041c560 on the items under the read lock.
void Collection14041c5e0::FUN_14041c5e0(void* argument)
{
    ReadLockGuard14041c5e0 guard(&lock);
    FUN_14041c560(items, argument);
}
}   // namespace f4m_14041c5e0

// @f4 0x14041c630
namespace f4m_14041c630 {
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

uint32_t FUN_140419410(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_14041c630(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140419410(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14041c630

// @f4 0x14041c6a0
namespace f4m_14041c6a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041c6a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041c6a0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041c6a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041c6a0 {
    explicit ReadLockGuard14041c6a0(ReadWriteLock14041c6a0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041c6a0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041c6a0* lock;
};

struct Collection14041c6a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041c6a0 lock;  // 78

    void FUN_14041c6a0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041c630(void* items, void* argument) throw();

// Run FUN_14041c630 on the items under the read lock.
void Collection14041c6a0::FUN_14041c6a0(void* argument)
{
    ReadLockGuard14041c6a0 guard(&lock);
    FUN_14041c630(items, argument);
}
}   // namespace f4m_14041c6a0

// @f4 0x14041c6f0
namespace f4m_14041c6f0 {
struct Elem88 {  // src: reasoned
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
};

int32_t FUN_1404279d0(void* visitor, const Elem88* elem);

struct ElemArray {  // src: reasoned
    uint64_t unk00;
    Elem88* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t count;

    int32_t FUN_14041c6f0(void* visitor) const;  // src: reasoned
};

int32_t ElemArray::FUN_14041c6f0(void* visitor) const {
    const Elem88* last = nullptr;
    const Elem88* it = nullptr;
    if (count != 0) {
        it = data;
        last = it + count;
    }
    int32_t res = 1;
    for (; it != last; ++it) {
        res = FUN_1404279d0(visitor, it);
        if (res != 1) {
            break;
        }
    }
    return res;
}
}   // namespace f4m_14041c6f0

// @f4 0x14041c760
namespace f4m_14041c760 {
struct Item;
struct Context;

uint32_t FUN_140400c00(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_14041c760(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140400c00(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14041c760

// @f4 0x14041c7d0
namespace f4m_14041c7d0 {
// One 0x10-byte element of the array.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x10];
};

// The array: the data pointer at +0x00 and the count at +0x10.
// src: reasoned name
struct ElementArray {
    Element* m_pData;      // +0x00
    uint8_t m_pad08[0x08]; // +0x08
    uint32_t m_uiCount;    // +0x10
};

// Applies the visitor to one element.  src: reasoned name
extern "C" void FUN_14041fa30(Element* pElement, void* pArg);

// Visits every element and returns true.  src: reasoned name
int32_t FUN_14041c7d0(ElementArray* pArray, void* pArg)
{
    Element* pEnd = NULL;
    Element* pBegin = NULL;

    if (pArray->m_uiCount != 0)
        pBegin = pArray->m_pData;
    if (pArray->m_uiCount != 0)
        pEnd = pArray->m_pData + pArray->m_uiCount;

    for (Element* p = pBegin; p != pEnd; ++p)
        FUN_14041fa30(p, pArg);

    return true;
}
}   // namespace f4m_14041c7d0

// @f4 0x14041c8c0
namespace f4m_14041c8c0 {
// One entry of the list.
struct Entry {
    uint64_t storage[2];
};

struct Collector;
bool FUN_1401a6c20(Entry* entry, uint32_t flags);
void FUN_1401aba00(Collector* collector, Entry* entry);

// What decides which entries are collected, and where they go.
struct CollectRequest {
    bool includeAll;
    Collector* collector;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    Entry* begin()
    {
        Entry* result = 0;
        if (size) {
            result = static_cast<Entry*>(data);
        }
        return result;
    }
    Entry* end()
    {
        Entry* result = 0;
        if (size) {
            result = static_cast<Entry*>(data) + size;
        }
        return result;
    }

    uint32_t FUN_14041c8c0(CollectRequest* request);
};

// Gives the collector every entry, or only those FUN_1401a6c20 rejects when not all are asked for.
uint32_t EntryArray::FUN_14041c8c0(CollectRequest* request)
{
    Entry* entry = begin();
    Entry* last = end();
    for (; entry != last; ++entry) {
        if (request->includeAll || !FUN_1401a6c20(entry, 0)) {
            FUN_1401aba00(request->collector, entry);
        }
    }
    return 1;
}
}   // namespace f4m_14041c8c0

// @f4 0x14041c930
namespace f4m_14041c930 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041c930 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041c930* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041c930* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041c930 {
    explicit ReadLockGuard14041c930(ReadWriteLock14041c930* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041c930() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041c930* lock;
};

struct Collection14041c930 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041c930 lock;  // 78

    void FUN_14041c930(void* argument);
};
// Work on the items with `argument`.
void FUN_14041c8c0(void* items, void* argument) throw();

// Run FUN_14041c8c0 on the items under the read lock.
void Collection14041c930::FUN_14041c930(void* argument)
{
    ReadLockGuard14041c930 guard(&lock);
    FUN_14041c8c0(items, argument);
}
}   // namespace f4m_14041c930

// @f4 0x14041c980
namespace f4m_14041c980 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;
class TBO_InstanceData;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESFormLayout
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, extra data at 0x18, count at 0x20, flags at 0x24)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
        unsigned short usFlags;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Counts the items of an inventory (only playable or only equipped ones if asked).  src: PC_PDB_2019 (CountInventoryFunctor, 16 bytes)
class CountInventoryFunctor
{
public:
    bool IsPlayable(TESBoundObject* apObject, const TBO_InstanceData* apInstanceData);

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
    {
        if ((!bOnlyCountPlayable || IsPlayable(pObject, arStack.spExtra->GetInstanceData())) && (!bOnlyCountEquipped || (arStack.usFlags & 7)))
            uiCount += arStack.iCount < 1 ? 1 : arStack.iCount;
        return BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (reinterpret_cast<const TESFormLayout*>(arItem.pObject)->cFormType != 0x38)
        {
            pObject = arItem.pObject;
            arItem.ForEachStack(*this);
            pObject = 0;
        }
        return BSContainer::Continue;
    }

    TESBoundObject* pObject;
    unsigned int uiCount;
    bool bOnlyCountPlayable;
    bool bOnlyCountEquipped;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x14041c980
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<CountInventoryFunctor>(CountInventoryFunctor& functor) const;
}   // namespace f4m_14041c980

// @f4 0x14041ca50
namespace f4m_14041ca50 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041ca50 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041ca50* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041ca50* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041ca50 {
    explicit ReadLockGuard14041ca50(ReadWriteLock14041ca50* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041ca50() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041ca50* lock;
};

struct Collection14041ca50 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041ca50 lock;  // 78

    void FUN_14041ca50(void* argument);
};
// Work on the items with `argument`.
void FUN_14041c980(void* items, void* argument) throw();

// Run FUN_14041c980 on the items under the read lock.
void Collection14041ca50::FUN_14041ca50(void* argument)
{
    ReadLockGuard14041ca50 guard(&lock);
    FUN_14041c980(items, argument);
}
}   // namespace f4m_14041ca50

// @f4 0x14041caa0
namespace f4m_14041caa0 {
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
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community (TESForm, +0x14)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<FindFormIDFunctor>  // src: modding community (Buffout 4 PDB)
    void FUN_14041fb30(struct FindFormIDFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds an item by form id, in the items or in their extra data.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct FindFormIDFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (item.object->formID == formID) {
            found = true;
        } else if (!objectsOnly) {
            item.FUN_14041fb30(*this);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t formID;
    bool objectsOnly;  // src: reasoned (+0x4)
    bool found;        // src: reasoned (+0x5)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindFormIDFunctor>(FindFormIDFunctor& functor)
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
}   // namespace f4m_14041caa0

// @f4 0x14041cb40
namespace f4m_14041cb40 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041cb40 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041cb40* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041cb40* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041cb40 {
    explicit ReadLockGuard14041cb40(ReadWriteLock14041cb40* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041cb40() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041cb40* lock;
};

struct Collection14041cb40 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041cb40 lock;  // 78

    void FUN_14041cb40(void* argument);
};
// Work on the items with `argument`.
void FUN_14041caa0(void* items, void* argument) throw();

// Run FUN_14041caa0 on the items under the read lock.
void Collection14041cb40::FUN_14041cb40(void* argument)
{
    ReadLockGuard14041cb40 guard(&lock);
    FUN_14041caa0(items, argument);
}
}   // namespace f4m_14041cb40

// @f4 0x14041cb90
namespace f4m_14041cb90 {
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
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        bool IsEquippedInSlot(unsigned int auiSlot) const { return (usFlags & (1 << auiSlot)) != 0; }

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint16_t usFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    unsigned int GetExtraLevelItemFormID() const;
};

class TESObjectREFR {
public:
    // src: PC_PDB_2019 (class and field names)
    class FindLeveledItemObjectFunctor {
    public:
        BSContainer::ForEachResult VisitStack(const BGSInventoryItem::Stack& arStack)
        {
            if (arStack.pExtra->GetExtraLevelItemFormID() == iLevItemFormID) {
                pFoundObj = pCurrentItem->pObject;
                uiCount = arStack.uiCount;
                return BSContainer::Stop;
            }
            ++uiStackID;
            pFoundObj = nullptr;
            uiCount = 0;
            return BSContainer::Continue;
        }

        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
        {
            pCurrentItem = &arItem;
            uiStackID = 0;
            BSContainer::ForEachResult eStackResult = BSContainer::Continue;
            BGSInventoryItem::Stack* pStack = arItem.pStackData;
            while (eStackResult == BSContainer::Continue) {
                if (!pStack) {
                    break;
                }
                eStackResult = VisitStack(*pStack);
                pStack = pStack->pNextStack;
            }
            return pFoundObj ? BSContainer::Stop : BSContainer::Continue;
        }

        unsigned int iLevItemFormID;
        TESBoundObject* pFoundObj;
        const BGSInventoryItem* pCurrentItem;
        unsigned int uiStackID;
        unsigned int uiCount;
    };
};

// src: PC_PDB_2019 0x14041cb90
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(TESObjectREFR::FindLeveledItemObjectFunctor&) const;
}   // namespace f4m_14041cb90

// @f4 0x14041cc60
namespace f4m_14041cc60 {
void FUN_141b10930(void* lock) throw();
void FUN_141b10bf0(void* lock) throw();
void FUN_14041cb90(void* sub, void* arg) throw();

struct AutoLock {  // src: reasoned
    void* lock;

    explicit AutoLock(void* l) throw() : lock(l) {
        FUN_141b10930(lock);
    }

    ~AutoLock() throw() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct LockOwner {  // src: reasoned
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
    uint64_t sub58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t lock78;

    void FUN_14041cc60(void* arg);  // src: reasoned
};

void LockOwner::FUN_14041cc60(void* arg) {
    AutoLock guard(&lock78);
    FUN_14041cb90(&sub58, arg);
}
}   // namespace f4m_14041cc60

// @f4 0x14041ccb0
namespace f4m_14041ccb0 {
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
class TESForm;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<FindOutfitFunctor>  // src: modding community (Buffout 4 PDB)
    void FUN_14041fbd0(struct FindOutfitFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds an outfit item in the extra data of the items (of one object when one is given).  src: modding community
// (Buffout 4 PDB, name); layout src: reasoned
struct FindOutfitFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (!object || object == item.object) {
            item.FUN_14041fbd0(*this);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    TESForm* object;  // src: reasoned (+0x8)
    bool found;       // src: reasoned (+0x10)
};


// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindOutfitFunctor>(FindOutfitFunctor& functor)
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
}   // namespace f4m_14041ccb0

// @f4 0x14041cd40
namespace f4m_14041cd40 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041cd40 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041cd40* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041cd40* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041cd40 {
    explicit ReadLockGuard14041cd40(ReadWriteLock14041cd40* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041cd40() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041cd40* lock;
};

struct Collection14041cd40 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041cd40 lock;  // 78

    void FUN_14041cd40(void* argument);
};
// Work on the items with `argument`.
void FUN_14041ccb0(void* items, void* argument) throw();

// Run FUN_14041ccb0 on the items under the read lock.
void Collection14041cd40::FUN_14041cd40(void* argument)
{
    ReadLockGuard14041cd40 guard(&lock);
    FUN_14041ccb0(items, argument);
}
}   // namespace f4m_14041cd40

// @f4 0x14041cd90
namespace f4m_14041cd90 {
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
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community (TESForm, +0x14)
};

// A reference.  src: RTTI
class TESObjectREFR {
public:
    struct FindRefFunctor;

    uint8_t pad000[0xe0];
    TESForm* baseObject;  // src: modding community (TESObjectREFR, +0xe0)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<TESObjectREFR::FindRefFunctor>  // src: modding community (Buffout 4 PDB)
    void FUN_14041fc80(TESObjectREFR::FindRefFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds the inventory item of a reference's base object, and looks in its extra data.  src: modding community (Buffout
// 4 PDB, name); layout src: reasoned
struct TESObjectREFR::FindRefFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (item.object == ref->baseObject) {
            item.FUN_14041fc80(*this);
            result = BSContainer::kStop;
        }
        return result;
    }

    TESObjectREFR* ref;
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<TESObjectREFR::FindRefFunctor>(TESObjectREFR::FindRefFunctor& functor)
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
}   // namespace f4m_14041cd90

// @f4 0x14041ce30
namespace f4m_14041ce30 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041ce30 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041ce30* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041ce30* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041ce30 {
    explicit ReadLockGuard14041ce30(ReadWriteLock14041ce30* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041ce30() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041ce30* lock;
};

struct Collection14041ce30 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041ce30 lock;  // 78

    void FUN_14041ce30(void* argument);
};
// Work on the items with `argument`.
void FUN_14041cd90(void* items, void* argument) throw();

// Run FUN_14041cd90 on the items under the read lock.
void Collection14041ce30::FUN_14041ce30(void* argument)
{
    ReadLockGuard14041ce30 guard(&lock);
    FUN_14041cd90(items, argument);
}
}   // namespace f4m_14041ce30

// @f4 0x14041ce80
namespace f4m_14041ce80 {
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
class TESForm;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<FindTextDataFunctor>  // src: modding community (Buffout 4 PDB)
    void FUN_14041fd20(struct FindTextDataFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds the text data of an item in its extra data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct FindTextDataFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        item.FUN_14041fd20(*this);
        return result;
    }

    uint8_t pad00[0x10];
    BSContainer::ForEachResult result;  // src: reasoned (+0x10)
};


// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindTextDataFunctor>(FindTextDataFunctor& functor)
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
}   // namespace f4m_14041ce80

// @f4 0x14041cf00
namespace f4m_14041cf00 {
struct InventoryStackVisitor;

struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase size;
};

struct InventoryEventSource
{
    BSSpinLock sinkLock;
    HeapArray sinks;
    HeapArray pendingRegistrations;
    HeapArray pendingRemovals;
    uint8_t notifying;
};

struct ReadWriteLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct InventoryList
{
    InventoryEventSource inventoryEvents;
    HeapArray items;
    float cachedWeight;
    uint32_t ownerHandle;
    ReadWriteLock lock;

    void FUN_14041cf00(InventoryStackVisitor* visitor);
};

void FUN_141b10930(ReadWriteLock* lock);
void FUN_141b10bf0(ReadWriteLock* lock);
uint32_t FUN_14041ce80(HeapArray* items, InventoryStackVisitor* visitor);

struct InventoryReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& inventoryLock)
    {
        lock = &inventoryLock;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

static_assert(offsetof(InventoryList, items) == 0x58, "inventory items offset");
static_assert(offsetof(InventoryList, lock) == 0x78, "inventory lock offset");

void InventoryList::FUN_14041cf00(InventoryStackVisitor* visitor)
{
    InventoryReadScope scope;
    scope.Enter(lock);
    FUN_14041ce80(&items, visitor);
    scope.Leave();
}
}   // namespace f4m_14041cf00

// @f4 0x14041cf50
namespace f4m_14041cf50 {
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
uint32_t FUN_14041cf50(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140428930(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14041cf50

// @f4 0x14041cfc0
namespace f4m_14041cfc0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041cfc0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041cfc0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041cfc0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041cfc0 {
    explicit ReadLockGuard14041cfc0(ReadWriteLock14041cfc0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041cfc0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041cfc0* lock;
};

struct Collection14041cfc0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041cfc0 lock;  // 78

    void FUN_14041cfc0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041cf50(void* items, void* argument) throw();

// Run FUN_14041cf50 on the items under the read lock.
void Collection14041cfc0::FUN_14041cfc0(void* argument)
{
    ReadLockGuard14041cfc0 guard(&lock);
    FUN_14041cf50(items, argument);
}
}   // namespace f4m_14041cfc0
