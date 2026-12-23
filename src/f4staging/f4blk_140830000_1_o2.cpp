// src/f4staging/f4blk_140830000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x140831010
namespace f4m_140831010 {
struct Entry
{
    uint32_t value;
    uint8_t unknown004[0xc];
};

struct SearchValue
{
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

int FUN_140831010(Object* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    uint32_t index = startIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (object->entries[index].value == target->value)
            result = (int)index;
    }
    return result;
}
}   // namespace f4m_140831010

// @f4 0x140831060
namespace f4m_140831060 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class BGSKeyword;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140831060Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<const BGSKeyword*>.
class Unknown140831060ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const BGSKeyword* const& item)
    {
        Unknown140831060Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(const BGSKeyword*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            const BGSKeyword** slot = static_cast<const BGSKeyword**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A pair of a key and a keyword.  src: PC_PDB_2019 (BSTTuple<unsigned int,BGSKeyword const *>)
struct Unknown140831060Tuple {
    uint32_t first;
    const BGSKeyword* second;
};

// The lambda visited on every pair: copies its keyword into a scrap array.
struct Unknown140831060Lambda {
    Unknown140831060ScrapArray* pArray;

    BSContainer::ForEachResult operator()(const Unknown140831060Tuple& item) const
    {
        pArray->Add(item.second);
        return BSContainer::kContinue;
    }
};

// A position in the array.
class Unknown140831060Iterator {
public:
    explicit Unknown140831060Iterator(Unknown140831060Tuple* item) : item(item) {}
    Unknown140831060Tuple*& Get() { return item; }
    Unknown140831060Tuple& operator*() const { return *item; }
    Unknown140831060Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140831060Iterator& other) const { return item != other.item; }

    Unknown140831060Tuple* item;
};

// A BSScrapArray<BSTTuple<unsigned int, const BGSKeyword*> >.
class Unknown140831060Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown140831060Iterator begin()
    {
        Unknown140831060Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown140831060Tuple*>(data);
        }
        return Unknown140831060Iterator(first);
    }
    Unknown140831060Iterator end()
    {
        Unknown140831060Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140831060Tuple*>(data) + size;
        }
        return Unknown140831060Iterator(last);
    }

    // Visits every pair with the lambda.  src: PC_PDB_2019 0x140831060
    BSContainer::ForEachResult FUN_140831060(const Unknown140831060Lambda& functor);
};

BSContainer::ForEachResult Unknown140831060Array::FUN_140831060(const Unknown140831060Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Unknown140831060Tuple& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140831060

// @f4 0x140831120
namespace f4m_140831120 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140830340(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_140831120(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140831120(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_140830340(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140831120

// @f4 0x140831190
namespace f4m_140831190 {
class BGSKeyword;
struct KeywordNode;

struct KeywordNodeArray
{
    KeywordNode** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    uint32_t Find(const BGSKeyword* keyword) const;
};

struct KeywordNode
{
    KeywordNodeArray children;
    const BGSKeyword* keyword;
};

inline uint32_t KeywordNodeArray::Find(const BGSKeyword* keyword) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (data[i]->keyword == keyword)
            index = i;
    }
    return index;
}

uint32_t FUN_140831af0(KeywordNode* node, const BGSKeyword* keyword);

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct DescendKeywordTree
{
    KeywordNode** ppNode;

    ForEachResult operator()(const BGSKeyword* keyword) const
    {
        KeywordNode* node = *ppNode;
        uint32_t index = node->children.Find(keyword);
        if (index == 0xFFFFFFFF)
            index = FUN_140831af0(node, keyword);
        *ppNode = (*ppNode)->children.data[index];
        return kContinue;
    }
};

struct BSScrapArrayAllocator
{
    void* allocator;
    const BGSKeyword** data;
    uint32_t capacity;
};

struct KeywordArray : BSScrapArrayAllocator
{
    uint32_t size;

    const BGSKeyword** begin() const { return size == 0 ? 0 : data; }
    const BGSKeyword** end() const { return size == 0 ? 0 : data + size; }

    ForEachResult FUN_140831190(const DescendKeywordTree& functor) const;
};

ForEachResult KeywordArray::FUN_140831190(const DescendKeywordTree& functor) const
{
    const BGSKeyword** it = begin();
    const BGSKeyword** last = end();
    for (; it != last; ++it)
    {
        if (functor(*it) == kStop)
            return kStop;
    }
    return kContinue;
}
}   // namespace f4m_140831190

// @f4 0x140831320
namespace f4m_140831320 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140830680(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_140831320(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140831320(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_140830680(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140831320

// @f4 0x140831410
namespace f4m_140831410 {
// Hands every form in bucket `bucket` (arrays of form pointers at +0x68, 0x18 bytes apiece) that doesn't have flag
// bit 5 (+0x10) to the manager in DAT_145a58a20 (FUN_140831ef0). Real names unknown.

struct Form140831410
{
    bool IsBit5Set() const { return (flags >> 5) & 1; }

    char unk00[0x10];
    uint32_t flags;   // 10
};

struct Manager140831410;
extern Manager140831410 DAT_145a58a20;
void FUN_140831ef0(Manager140831410* manager, Form140831410* form);

struct Bucket140831410 : BSTArrayHeapAllocator, BSTArrayBase
{
    Form140831410** begin() { Form140831410** p = 0; if (size) p = (Form140831410**)data; return p; }
    Form140831410** end() { Form140831410** p = 0; if (size) p = (Form140831410**)data + size; return p; }
};

struct Buckets140831410
{
    void Flush(int bucket);

    char unk00[0x68];
    Bucket140831410 buckets[1];   // 68
};

void Buckets140831410::Flush(int bucket)
{
    Bucket140831410& forms = buckets[bucket];
    for (Form140831410** it = forms.begin(), **last = forms.end(); it != last; ++it) {
        Form140831410* form = *it;
        if (form && !form->IsBit5Set())
            FUN_140831ef0(&DAT_145a58a20, form);
    }
}
}   // namespace f4m_140831410

// @f4 0x140831480
namespace f4m_140831480 {
struct FormHeader {
    bool IsLoaded() const { return ((flags >> 3) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[6];
    uint8_t formType;
    uint8_t unk1b[5];
};

// The interface a typed form exposes at +0x20.
struct FormInterface {
    uint64_t unk00;
};

struct InterfaceForm : FormHeader, FormInterface {
};

struct OwnerForm : FormHeader {
    uint8_t unk20[0x48];
    InterfaceForm* target;
};

void FUN_140152bc0(FormHeader* form);

// Gets the form's interface (from its target for type 0x12, from itself for type 0x84).
bool FUN_140831480(FormHeader* form, FormInterface** result) {
    *result = 0;
    if (form) {
        if (form->formType == 0x12) {
            if (!form->IsLoaded()) {
                FUN_140152bc0(form);
            }
            *result = static_cast<OwnerForm*>(form)->target;
        } else if (form->formType == 0x84) {
            *result = static_cast<InterfaceForm*>(form);
        }
    }
    return *result != 0;
}
}   // namespace f4m_140831480

// @f4 0x140831500
namespace f4m_140831500 {
uint64_t FUN_140152bc0();

bool FUN_140831500(uint64_t arg1, uint64_t arg2)
{
    bool result;
    *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
    if (!(arg1 == 0)) {
        const uint8_t value311 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value311)) != 0x12)) {
            const uint32_t value391 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
            if (!((static_cast<uint8_t>((value391 >> 3)) & 1) != 0)) {
                FUN_140152bc0();
            }
            const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
            *reinterpret_cast<uint64_t*>(arg2) = value541;
        } else {
            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value311)) != 0x84)) {
                *reinterpret_cast<uint64_t*>(arg2) = arg1;
            }
        }
    }
    const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg2);
    result = value701 != static_cast<uint64_t>(0);
    return result;
}
}   // namespace f4m_140831500

// @f4 0x140831560
namespace f4m_140831560 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_140830ab0(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_140830ba0(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_140831560(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_140830ab0(list, context, 0, last);
            if (pivot != 0)
                FUN_140830ba0(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_140830ba0(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_140831560

// @f4 0x1408315e0
namespace f4m_1408315e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1408315e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1408315e0

// @f4 0x1408316a0
namespace f4m_1408316a0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

void FUN_141b10fd0();
void FUN_141b10d00(void*);

Object* FUN_1408316a0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141b10fd0();
	FUN_141b10d00(&apThis->k10);
	apThis->u18 = auiArg1;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_1408316a0

// @f4 0x1408316e0
namespace f4m_1408316e0 {
// src: reasoned name. The fields this function touches.
struct Record_1408316e0 {
    void* allocator;  // 0
    char unk8[0x8];
    uint32_t base;  // 10
    char unk14[0x4];
    void* first;  // 18
    void* second;  // 20
};

void FUN_141b10fd0(void* allocator);  // sets the allocator up
void FUN_141b10d00(void* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name. Sets up the array parts, clears the two pointers and returns the record (a constructor, written out).
Record_1408316e0* FUN_1408316e0(Record_1408316e0* record)
{
    FUN_141b10fd0(&record->allocator);
    FUN_141b10d00(&record->base);
    record->first = 0;
    record->second = 0;
    return record;
}
}   // namespace f4m_1408316e0

// @f4 0x140831710
namespace f4m_140831710 {
extern "C" void* DAT_142d064b0;
extern "C" void* DAT_142d064c8;
extern "C" void* DAT_145a58f88;
extern "C" void FUN_141b7da30(void* self);

struct LooseAudioRegistrar_140831710 {
    void* vtable;
};

extern "C" LooseAudioRegistrar_140831710* FUN_140831710(LooseAudioRegistrar_140831710* self)
{
    self->vtable = &DAT_142d064b0;
    void* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145a58f88 = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        DAT_145a58f88 = nullptr;
    }
    self->vtable = &DAT_142d064c8;
    FUN_141b7da30(self);
    return self;
}
}   // namespace f4m_140831710

// @f4 0x140831760
namespace f4m_140831760 {
struct Anonymous_namespace_KeywordStringSearchNode;  // `anonymous_namespace'::KeywordStringSearchNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::KeywordStringSearchNode*, BSTArrayHeapAllocator>
struct Anonymous_namespace_KeywordStringSearchNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140831760();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_KeywordStringSearchNodePtrArray::FUN_140831760()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140831760

// @f4 0x140831800
namespace f4m_140831800 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140831800(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140831800

// @f4 0x140831840
namespace f4m_140831840 {
// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_140831840 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_140831840() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_140831840
{
public:
    ~Holder_140831840() throw();
    void FUN_140831260(void** out) throw();

    BSTArray_140831840<void*> items;    // 0x00
    void* unknown18;                    // 0x18
    void* cursor;                       // 0x20
};

Holder_140831840::~Holder_140831840() throw()
{
    void* result;
    FUN_140831260(&result);
    if (items.data)
    {
        items.Deallocate();
        items.size = 0;
    }
    cursor = 0;
}
}   // namespace f4m_140831840

// @f4 0x1408318a0
namespace f4m_1408318a0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145a58f88;
extern void* DAT_142d064c8[];
extern void* DAT_142d064b0[];
void FUN_141b7da50();

void FUN_1408318a0(Object* apThis)
{
	apThis->pVtable = DAT_142d064c8;
	FUN_141b7da50();
	DAT_145a58f88 = 0;
	apThis->pVtable = DAT_142d064b0;
}
}   // namespace f4m_1408318a0

// @f4 0x140831940
namespace f4m_140831940 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d064b0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140831940(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d064b0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140831940

// @f4 0x140831990
namespace f4m_140831990 {
// A heap-allocated BSTArray owned through the global pool.
struct PooledArray140831990 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: reasoned name (scalar deleting destructor of a pooled array)
PooledArray140831990* DestroyPooledArray(PooledArray140831990* array, uint32_t flags)
{
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->count.size = 0;
    }
    FUN_141b10fc0(&array->count);
    FUN_141b11250(&array->allocator);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, array, 0);
    }
    return array;
}
}   // namespace f4m_140831990

// @f4 0x140831a10
namespace f4m_140831a10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d064b0[];
extern unsigned char DAT_142d064c8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a58f88;
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b7da50(Object*, int);

void* FUN_140831a10(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d064c8;
    FUN_141b7da50(apArg1, apArg2);
    DAT_145a58f88 = 0;
    apArg1->m0 = DAT_142d064b0;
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
}   // namespace f4m_140831a10

// @f4 0x140831a90
namespace f4m_140831a90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140831a90(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140831a90

// @f4 0x140831bf0
namespace f4m_140831bf0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140831bf0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140831bf0

// @f4 0x140831c30
namespace f4m_140831c30 {
struct Anonymous_namespace_KeywordStringSearchNode;  // `anonymous_namespace'::KeywordStringSearchNode

// BSTArray<`anonymous_namespace'::KeywordStringSearchNode*, BSTArrayHeapAllocator>
struct Anonymous_namespace_KeywordStringSearchNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_KeywordStringSearchNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140831c30

// @f4 0x140831c60
namespace f4m_140831c60 {
// src: reasoned name. A heap array of items with a cursor after it.
struct ClearedHeapArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
    char unk14[0xc];
    void* cursor;                     // 20
};

// src: reasoned name. What the item destructor is told (an empty functor).
struct DestroyItemsTag {
    char unk;
};

void FUN_140831260(ClearedHeapArray* array, DestroyItemsTag* tag);  // destroys the items

// src: reasoned name (BSTArray<T>::clear with the block freed, one instance of the template). Destroys the items and
// frees the block, emptying the array.
void FUN_140831c60(ClearedHeapArray* array)
{
    DestroyItemsTag tag;
    FUN_140831260(array, &tag);
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace f4m_140831c60

// @f4 0x140831c90
namespace f4m_140831c90 {
// src: reasoned name. A heap array of items with a cursor after it.
struct ClearedHeapArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
    char unk14[0xc];
    void* cursor;                     // 20
};

// src: reasoned name. What the item destructor is told (an empty functor).
struct DestroyItemsTag {
    char unk;
};

void FUN_140831260(ClearedHeapArray* array, DestroyItemsTag* tag);  // destroys the items

// src: reasoned name (one instance of a template). Destroys the items, frees the block (emptying the array) and clears
// the cursor.
void FUN_140831c90(ClearedHeapArray* array)
{
    DestroyItemsTag tag;
    FUN_140831260(array, &tag);
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    array->cursor = 0;
}
}   // namespace f4m_140831c90

// @f4 0x140831cd0
namespace f4m_140831cd0 {
// src: PC_PDB_2019 0x140831cd0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145a58f88;
extern uint8_t DAT_142d064c8[];
extern uint8_t DAT_145a58f90[];
void FUN_141b7da30(uint8_t*);

uint64_t FUN_140831cd0()
{
    DAT_145a58f88 = (uint64_t)DAT_145a58f90;
    *(uint64_t*)DAT_145a58f90 = (uint64_t)DAT_142d064c8;
    FUN_141b7da30(DAT_145a58f90);
    return (uint64_t)DAT_145a58f90;
}
}   // namespace f4m_140831cd0

// @f4 0x140831d20
namespace f4m_140831d20 {
// Does nothing (an empty override or callback).
void FUN_140831d20()
{
}
}   // namespace f4m_140831d20

// @f4 0x140831d30
namespace f4m_140831d30 {
struct Entry_140831d30
{
    uint8_t unk00[0x18];
    void*   key; // 0x18
};

// A BSTArray of entry pointers.
struct Array_140831d30
{
    int32_t FUN_140831d30(void* key) const;

    Entry_140831d30** data;     // 0x00
    uint32_t           capacity; // 0x08
    uint32_t           pad0C;
    uint32_t           size;     // 0x10
};

int32_t Array_140831d30::FUN_140831d30(void* key) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size; ++i)
    {
        if (index != -1)
        {
            break;
        }
        if (data[i]->key == key)
        {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140831d30

// @f4 0x140831d80
namespace f4m_140831d80 {
class BGSKeyword;
class BGSSoundKeywordMapping;

// src: PC_PDB_2019 BSTArray::begin and BSTArray::end signatures.
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* item) : item(item) {}

    const T& operator*() const { return *item; }
    bool operator==(const BSTArrayConstIterator& other) const { return item == other.item; }
    bool operator!=(const BSTArrayConstIterator& other) const { return item != other.item; }

    BSTArrayConstIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    const T* item;
};

// src: PC_PDB_2019 array instantiations and shared allocator and count layouts.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data) + size);
    }

    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }

};

// src: PC_PDB_2019 scrap array instantiations.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace {

// src: PC_PDB_2019 AddChild and ClearChildFunctor symbols. Fields named for their roles.
struct KeywordStringSearchNode {
    BSTArray<KeywordStringSearchNode*> children;
    const BGSKeyword* keyword;
    const BGSSoundKeywordMapping* mapping;
};

// src: Reasoned name for the keyword traversal that tracks the deepest mapping.
struct ClosestMappingVisitor {
    enum Result {
        kStop,
        kContinue
    };

    const KeywordStringSearchNode* node;
    const BGSSoundKeywordMapping* closest;

    Result operator()(const BGSKeyword* const& keyword)
    {
        const Result result = node->children.size != 0 ? kContinue : kStop;
        if (result == kContinue) {
            const BGSKeyword* searchKeyword = keyword;

            uint32_t match = UINT32_MAX;
            for (uint32_t index = 0; index < node->children.size && match == UINT32_MAX; ++index) {
                if (node->children[index]->keyword == searchKeyword)
                    match = index;
            }

            if (match != UINT32_MAX) {
                node = node->children[match];
                if (node->mapping)
                    closest = node->mapping;
            }
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140831d80
class KeywordStringSearchTree {
public:
    const BGSSoundKeywordMapping* GetClosestMapping(const BSScrapArray<const BGSKeyword*>& arKeywordA) const;

private:
    KeywordStringSearchNode root;
};

// src: PC_PDB_2019 0x140831d80
const BGSSoundKeywordMapping* KeywordStringSearchTree::GetClosestMapping(
    const BSScrapArray<const BGSKeyword*>& arKeywordA) const
{
    ClosestMappingVisitor visitor = { &root, root.mapping };
    auto current = arKeywordA.begin();
    const auto last = arKeywordA.end();
    for (; current != last; ++current) {
        if (visitor(*current) != ClosestMappingVisitor::kContinue)
            break;
    }

    return visitor.closest;
}

}
}   // namespace f4m_140831d80

// @f4 0x140831e50
namespace f4m_140831e50 {
struct LooseAudioRegistrar
{
    const void* const* vtable;
};

extern const void* const DAT_142d064c8[];
extern LooseAudioRegistrar* DAT_145a58f88;
extern LooseAudioRegistrar DAT_145a58f90;

void FUN_141b7da30(LooseAudioRegistrar* registrar);

void FUN_140831e50()
{
    if (!DAT_145a58f88)
    {
        LooseAudioRegistrar* registrar = &DAT_145a58f90;
        DAT_145a58f88 = registrar;
        registrar->vtable = DAT_142d064c8;
        FUN_141b7da30(registrar);
        DAT_145a58f88 = registrar;
    }
}
}   // namespace f4m_140831e50

// @f4 0x140831ea0
namespace f4m_140831ea0 {
extern "C" void* DAT_142d064c8;
extern "C" void* DAT_145a58f88;
extern "C" void* DAT_145a58f90;
extern "C" void FUN_141b7da30(void* self);

extern "C" void FUN_140831ea0()
{
    if (DAT_145a58f88 == nullptr) {
        void** obj = &DAT_145a58f90;
        DAT_145a58f88 = obj;
        DAT_145a58f90 = &DAT_142d064c8;
        FUN_141b7da30(obj);
        DAT_145a58f88 = obj;
    }
}
}   // namespace f4m_140831ea0

// @f4 0x140831ef0
namespace f4m_140831ef0 {
// addr: 0x140831ef0
// src: PC_PDB_2019 0x140831ef0
// src: public symbol name, PC_PDB_2019 0x140831ef0 (KeywordStringSearchTree::Insert)

struct BGSKeyword;
struct BGSSoundKeywordMapping;

extern "C" {
void FUN_1402daeb0(const BGSSoundKeywordMapping* pMapping, void* pArray);
int  FUN_140831af0(void* pNode, const BGSKeyword* pKeyword);
void FUN_141b10d00(void* pBase);
void FUN_141b10fc0(void* pBase);
void FUN_141b114b0(void* pAllocator);
}

struct KeywordStringSearchTree_140831ef0 {
    KeywordStringSearchTree_140831ef0** children;
    uint64_t childCapacity;
    uint32_t childCount;
    uint32_t pad14;
    const BGSKeyword* keyword;
    const BGSSoundKeywordMapping* mapping;

    uint32_t GetChildIndex_140831ef0(const BGSKeyword* apKeyword)
    {
        uint32_t index = 0xffffffffu;
        const uint32_t count = childCount;
        for (uint32_t i = 0; i < count && index == 0xffffffffu; ++i) {
            if (children[i]->keyword == apKeyword)
                index = i;
        }
        return index;
    }

    void FUN_140831ef0(const BGSSoundKeywordMapping& arMapping);
};

struct SortedKeywordArray_140831ef0 {
    uint64_t allocatorData;
    const BGSKeyword** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

struct SortedKeywordIterator_140831ef0 {
    const BGSKeyword** ptr;
    const BGSKeyword*& operator*() const { return *ptr; }
    SortedKeywordIterator_140831ef0& operator++() { ++ptr; return *this; }
};

void KeywordStringSearchTree_140831ef0::FUN_140831ef0(const BGSSoundKeywordMapping& arMapping)
{
    SortedKeywordArray_140831ef0 sortedKeywords;
    sortedKeywords.allocatorData = 0;
    sortedKeywords.data = 0;
    sortedKeywords.capacity = 0;
    FUN_141b10d00(&sortedKeywords.size);
    FUN_1402daeb0(&arMapping, &sortedKeywords);

    SortedKeywordIterator_140831ef0 it;
    it.ptr = sortedKeywords.data;
    const BGSKeyword** pEnd = 0;
    it.ptr = (sortedKeywords.size == 0) ? 0 : it.ptr;
    if (sortedKeywords.size)
        pEnd = sortedKeywords.data + sortedKeywords.size;
    KeywordStringSearchTree_140831ef0* pNode = this;
    for (; it.ptr != pEnd; ++it) {
        const BGSKeyword* pKeyword = *it;
        uint32_t index = pNode->GetChildIndex_140831ef0(pKeyword);
        if (index == 0xffffffffu)
            index = static_cast<uint32_t>(FUN_140831af0(pNode, pKeyword));
        pNode = pNode->children[index];
    }
    pNode->mapping = &arMapping;
    if (sortedKeywords.data != 0) {
        FUN_141b114b0(&sortedKeywords);
        sortedKeywords.size = 0;
    }
    FUN_141b10fc0(&sortedKeywords.size);
}
}   // namespace f4m_140831ef0
