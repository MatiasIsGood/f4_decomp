// src/f4staging/f4blk_140ae0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ae1160
namespace f4m_140ae1160 {
// Returns the value the guard is built from.  src: reasoned name
extern "C" void* FUN_1401a64c0(void* aSelf);

// Builds the guard.  src: reasoned name
extern "C" void FUN_141b42740(void** aGuard, void* aValue);

// Destroys the guard.  src: reasoned name
extern "C" void FUN_141b427e0(void** aGuard);

// Lazily creates the global table.  src: reasoned name
extern "C" void* FUN_140a4a660(void* aStorage, void* aArgument);

// Inserts the entry into the table.  src: reasoned name
extern "C" void FUN_140ae1a70(void* aTable, void* aEntry);

// The lazily created global table.
// src: reasoned name
struct GlobalTable
{
    char pad0[0x10];
    char m_body;  // +0x10
};

// The table pointer.  src: reasoned name
extern "C" GlobalTable* DAT_145a620d0;

// Storage for the global table.  src: reasoned name
extern "C" char DAT_145a620e0[];

// The descriptor the table is created from.
// src: reasoned name
struct TableDescriptor
{
    char pad0[0x10];
    char m_field10;  // +0x10
};

// The descriptor itself.  src: reasoned name
extern "C" TableDescriptor* DAT_1458cec18;

// One insert request.
// src: reasoned name
struct InsertEntry
{
    void* m_pSelf;            // +0x00
    void* m_pGuard;           // +0x08
    unsigned int m_uiCount;   // +0x10
    unsigned int m_uiField14; // +0x14
};

void FUN_140ae1160(void* self, void* a2, unsigned int aCount)
{
    if (aCount == 0)
        return;

    InsertEntry entry;
    void* guardValue = FUN_1401a64c0(self);
    entry.m_pSelf = self;
    FUN_141b42740(&entry.m_pGuard, guardValue);
    entry.m_uiCount = aCount;
    entry.m_uiField14 = 0;

    if (!DAT_145a620d0)
        DAT_145a620d0 = (GlobalTable*)FUN_140a4a660(DAT_145a620e0, &DAT_1458cec18->m_field10);

    FUN_140ae1a70(&DAT_145a620d0->m_body, &entry);
    FUN_141b427e0(&entry.m_pGuard);
}
}   // namespace f4m_140ae1160

// @f4 0x140ae11f0
namespace f4m_140ae11f0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	unsigned int u10;
	unsigned int u14;
};

void FUN_141b42740(void*, unsigned __int64);

Object* FUN_140ae11f0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	apThis->u0 = auiArg1;
	FUN_141b42740(&apThis->k8, auiArg2);
	apThis->u10 = (unsigned int)auiArg3;
	apThis->u14 = (unsigned int)auiArg4;
	return apThis;
}
}   // namespace f4m_140ae11f0

// @f4 0x140ae1230
namespace f4m_140ae1230 {
// src: reasoned name. The fields this function touches.
struct Record_140ae1230 {
    char unk0[0x8];
    void* key;  // 8
};

// src: reasoned name. Whether both records hold the same key.
bool FUN_140ae1230(const Record_140ae1230* record, const Record_140ae1230* other)
{
    return record->key == other->key;
}
}   // namespace f4m_140ae1230

// @f4 0x140ae1250
namespace f4m_140ae1250 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An array that keeps its first items in the object itself.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <int Size>
struct BSTSmallArray {
    BSTSmallArray() : capacity(0x80000000) { FUN_141b10d00(&size); }

    uint32_t capacity;
    union {
        void* heap;
        uint8_t local[Size];
    };
    uint32_t size;
};

class TESBoundObject;

// Collects inventory changes and shows them on the HUD when it ends.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ScopedHUDInventoryChangeMessageHelper {
public:
    ScopedHUDInventoryChangeMessageHelper(TESBoundObject* object);

    TESBoundObject* object;
    BSTSmallArray<0x60> changes;
};

// src: modding community (Buffout 4 PDB)
ScopedHUDInventoryChangeMessageHelper::ScopedHUDInventoryChangeMessageHelper(TESBoundObject* object) : object(object)
{
}
}   // namespace f4m_140ae1250

// @f4 0x140ae1280
namespace f4m_140ae1280 {
struct String_140ae1280
{
    void* value;                            
};

struct Event_140ae1280
{
    uint64_t unk00;                         
    String_140ae1280 text;                  
    uint64_t unk10;                         
};

struct Base_140ae1280
{
    uint32_t size;                          
};

struct Array_140ae1280
{
    uint32_t capacityAndStorage;            
    uint32_t unk04;                         
    union
    {
        Event_140ae1280* heapEntries;       
        Event_140ae1280 inlineStorage[4];   
    };
    Base_140ae1280 base;                    

    Event_140ae1280* begin()
    {
        if (!base.size)
            return 0;
        if (capacityAndStorage & 0x80000000u)
            return inlineStorage;
        return heapEntries;
    }

    Event_140ae1280* end()
    {
        if (!base.size)
            return 0;
        Event_140ae1280* entries;
        if (capacityAndStorage & 0x80000000u)
            entries = inlineStorage;
        else
            entries = heapEntries;
        return entries + base.size;
    }
};

struct Scope_140ae1280
{
    void* boundObject;                      
    Array_140ae1280 array;                  
};

struct Notifier_140ae1280
{
    uint8_t unk00[0x10];                    
};

struct EventSource_140ae1280
{
    uint8_t unk00[0x10];                    
    Notifier_140ae1280 notifier;            
};

struct KillSource_140ae1280
{
    uint8_t unk00[0x10];                    
};

extern EventSource_140ae1280* DAT_145a620d0;
extern EventSource_140ae1280 DAT_145a620e0;
extern KillSource_140ae1280* DAT_1458cec18;

EventSource_140ae1280* FUN_140a4a660(EventSource_140ae1280* source, KillSource_140ae1280* kill);
void FUN_140ae1a70(Notifier_140ae1280* notifier, const Event_140ae1280* event);
void FUN_141b427e0(String_140ae1280* text);
void FUN_141b11be0(Array_140ae1280* array);
void FUN_141b10fc0(Base_140ae1280* base);

// src: PC_PDB_2019 0x140ae1280
void FUN_140ae1280(Scope_140ae1280* self)
{
    Event_140ae1280* it = self->array.begin();
    Event_140ae1280* last = self->array.end();
    Array_140ae1280* array = &self->array;

    for (; it != last; ++it)
    {
        EventSource_140ae1280* source = DAT_145a620d0;
        if (!source)
        {
            source = FUN_140a4a660(&DAT_145a620e0, DAT_1458cec18 + 1);
            DAT_145a620d0 = source;
        }
        FUN_140ae1a70(&source->notifier, it);
    }

    uint32_t isInline = array->capacityAndStorage >> 31;
    Event_140ae1280* data = isInline ? array->inlineStorage : array->heapEntries;

    if (data)
    {
        uint32_t elementCount = array->base.size;
        Event_140ae1280* elements = isInline ? array->inlineStorage : array->heapEntries;

        for (uint32_t i = 0; i < elementCount; ++i)
            FUN_141b427e0(&elements[i].text);

        FUN_141b11be0(array);
        array->base.size = 0;
    }

    return FUN_141b10fc0(&array->base);
}
}   // namespace f4m_140ae1280

// @f4 0x140ae1480
namespace f4m_140ae1480 {
class BGSLocalizedString;
extern void FUN_141b42770(BGSLocalizedString*, const BGSLocalizedString&) throw();
class BGSLocalizedString {
    const void* entry;
public:
    BGSLocalizedString(const BGSLocalizedString& other) { FUN_141b42770(this, other); }
};

class TESBoundObject;
struct HUDInventoryChangeMessageEvent {
    TESBoundObject* item;
    BGSLocalizedString name;
    int count;
    unsigned flags;
};

template<unsigned N> class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* GetData() { return (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140ae1480
void BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::ConstructItems<const HUDInventoryChangeMessageEvent&>(
    unsigned aiStartIndex, unsigned aiCount, const HUDInventoryChangeMessageEvent& aP0)
{
    typedef HUDInventoryChangeMessageEvent Element;
    Element* next = static_cast<Element*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Element(aP0);
}
}   // namespace f4m_140ae1480

// @f4 0x140ae1500
namespace f4m_140ae1500 {
struct Cls_140ae1500 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x58];
    uint32_t count;
};

extern "C" uint32_t FUN_140ae1500(Cls_140ae1500* self, void* arg2, uint32_t start, bool (**pred)(void*, void*))
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    if (i < count) {
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void* base;
            if (self->flags & 0x80000000U) {
                base = &self->data;
            } else {
                base = self->data;
            }
            void* elem = static_cast<uint8_t*>(base) + static_cast<uint64_t>(i) * 24;
            if ((*pred)(elem, arg2)) {
                idx = i;
            }
            ++i;
        } while (i < count);
    }
    return idx;
}
}   // namespace f4m_140ae1500

// @f4 0x140ae1580
namespace f4m_140ae1580 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a620d0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a620e0;
Owner* FUN_140a4a660(Pool* pool, Part* part);
void FUN_140ae1a70(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ae1580(Item* item)
{
    if (!DAT_145a620d0)
        DAT_145a620d0 = FUN_140a4a660(&DAT_145a620e0, &DAT_1458cec18->part);
    FUN_140ae1a70(&DAT_145a620d0->part, item);
}
}   // namespace f4m_140ae1580

// @f4 0x140ae15d0
namespace f4m_140ae15d0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline (count after the inline space).
struct SmallArray60 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray60* FUN_140ae15d0(SmallArray60* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_140ae15d0

// @f4 0x140ae1640
namespace f4m_140ae1640 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline (count after the inline space).
struct SmallArray60 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray60* FUN_140ae1640(SmallArray60* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_140ae1640

// @f4 0x140ae1670
namespace f4m_140ae1670 {
// A fixed game string holds one pointer to its character data.
struct BSFixedStringCS {
    const char* data;
};

// Defined in another unit.
void FUN_141b42770(BSFixedStringCS* dest, const BSFixedStringCS* src);

// src: PDB 1.10.155 - HUDInventoryChangeMessageEvent
struct HUDInventoryChangeMessageEvent {
    void* pBoundObject;               // 0x00
    BSFixedStringCS FullDisplayName;  // 0x08
    int Count;                        // 0x10
    int eChangeType;                  // 0x14
};

// src: PDB 1.10.155 - HUDInventoryChangeMessageEvent::HUDInventoryChangeMessageEvent
HUDInventoryChangeMessageEvent* FUN_140ae1670(
    HUDInventoryChangeMessageEvent* this_ptr,
    const HUDInventoryChangeMessageEvent* that)
{
    this_ptr->pBoundObject = that->pBoundObject;
    FUN_141b42770(&this_ptr->FullDisplayName, &that->FullDisplayName);
    this_ptr->Count = that->Count;
    this_ptr->eChangeType = that->eChangeType;
    return this_ptr;
}
}   // namespace f4m_140ae1670

// @f4 0x140ae16b0
namespace f4m_140ae16b0 {
// src: reasoned name (BSTSmallArray<T, 0x60-byte inline buffer> destructor) for a 0x18-byte entry whose member at
// +8 is destroyed by FUN_141b427e0: destroys the entries, frees the block (FUN_141b11be0), empties the array, then
// the BSTArrayBase part (FUN_141b10fc0).

void FUN_141b10fc0(BSTArrayBase* base) throw();   // ~BSTArrayBase

struct Value140ae16b0
{
    ~Value140ae16b0() throw() { FUN_141b427e0(); }
    void FUN_141b427e0() throw();

    void* data;
};

struct Entry140ae16b0
{
    void* key;                // 00
    Value140ae16b0 value;     // 08
    void* unk10;              // 10
};

// src: RTTI (BSTSmallArrayHeapAllocator<N>): the top bit of the capacity word marks the inline buffer
template <uint32_t N>
class BSTSmallArrayHeapAllocator140ae16b0
{
public:
    uint32_t IsLocal() const { return capacity >> 31; }
    void* GetData() { return IsLocal() ? (void*)local : heap; }
    void FUN_141b11be0() throw();   // Deallocate

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

struct EntrySmallArray140ae16b0 : BSTSmallArrayHeapAllocator140ae16b0<0x60>
{
    ~EntrySmallArray140ae16b0() throw();

    BSTArrayBase base;   // 68
};

EntrySmallArray140ae16b0::~EntrySmallArray140ae16b0() throw()
{
    if (GetData()) {
        uint32_t count = base.size;
        Entry140ae16b0* items = (Entry140ae16b0*)GetData();
        for (uint32_t i = 0; i < count; ++i) {
            items->~Entry140ae16b0();
            ++items;
        }
        FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140ae16b0

// @f4 0x140ae1830
namespace f4m_140ae1830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(void*, int);

void* FUN_140ae1830(void* apArg1, int apArg2)
{
    FUN_141b427e0((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140ae1830

// @f4 0x140ae1940
namespace f4m_140ae1940 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline (count after the inline space).
struct SmallArray60 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_140ae1940(SmallArray60* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x18);
}
}   // namespace f4m_140ae1940

// @f4 0x140ae1980
namespace f4m_140ae1980 {
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b11be0(void* self);

struct Cls_140ae1980 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x58];
    uint32_t unk68;
};

extern "C" void FUN_140ae1980(Cls_140ae1980* self, uint8_t flag)
{
    uint32_t eax = self->flags >> 0x1f;
    void** rbx = &self->data;
    void* rcx;
    if (eax != 0) {
        rcx = rbx;
    } else {
        rcx = *rbx;
    }
    if (rcx != nullptr) {
        uint32_t ecx = self->unk68;
        if (eax == 0) {
            rbx = static_cast<void**>(*rbx);
        }
        if (ecx != 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(rbx) + 8;
            uint64_t count = ecx;
            do {
                FUN_141b427e0(p);
                p += 0x18;
            } while (--count);
        }
        if (flag != 0) {
            FUN_141b11be0(self);
        }
        self->unk68 = 0;
    }
}
}   // namespace f4m_140ae1980

// @f4 0x140ae1a10
namespace f4m_140ae1a10 {
struct Item {
    void* field_0;
    void* field_8;
    void* field_10;
};

// An array with room for its first elements inside itself: the top bit of the capacity word says the elements
// live in the inline storage; otherwise the storage holds a pointer to a heap block.
struct ItemArray {
    uint32_t capacityAndFlags;
    uint32_t field_4;
    union {
        Item* heapItems;
        Item inlineItems[1];
    };

    Item* GetItems() { return (capacityAndFlags & 0x80000000) ? inlineItems : heapItems; }
};

void FUN_141b427e0(void* object);

// Releases the member at +8 of each element in [index, index + count).
void FUN_140ae1a10(ItemArray* array, uint32_t index, uint32_t count)
{
    Item* item = &array->GetItems()[index];
    if (count != 0) {
        size_t remaining = count;
        do {
            FUN_141b427e0(&item->field_8);
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140ae1a10

// @f4 0x140ae1a70
namespace f4m_140ae1a70 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae1a70Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ae1a70Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ae1a70;
class Unknown140ae1a70;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ae1a70 {
public:
    virtual ~UnknownSink140ae1a70();
    virtual int ProcessEvent(const UnknownEvent140ae1a70* event, Unknown140ae1a70* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ae1a70 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ae1a70*> sinks;
    BSTArray<UnknownSink140ae1a70*> pendingRegisters;
    BSTArray<UnknownSink140ae1a70*> pendingUnregisters;
    int8_t notifying;

    void FUN_140ae1a70(const UnknownEvent140ae1a70* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ae1a70::FUN_140ae1a70(const UnknownEvent140ae1a70* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ae1a70

// @f4 0x140ae1ff0
namespace f4m_140ae1ff0 {
// src: reasoned name. The global the request goes to.
struct HandleQueueGlobal;
extern HandleQueueGlobal DAT_145a60bf8;  // the queue

// src: reasoned name. A 64-bit handle.
struct QueuedHandle {
    uint64_t value;  // 00
};

const QueuedHandle* FUN_140a50980();  // the empty handle
void FUN_140ae2ed0(HandleQueueGlobal* queue, bool add, QueuedHandle* handle);  // queues the request

// src: reasoned name (one instance of a template). Queues an add request for the handle unless it is empty.
void FUN_140ae1ff0(QueuedHandle* handle)
{
    if (handle->value != FUN_140a50980()->value) {
        FUN_140ae2ed0(&DAT_145a60bf8, true, handle);
    }
}
}   // namespace f4m_140ae1ff0
