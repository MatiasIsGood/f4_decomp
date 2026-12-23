// src/f4staging/f4blk_140b10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b130c0
namespace f4m_140b130c0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140b12d60(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140b130c0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140b12d60(range, items, low, high);
        if (split != 0) {
            FUN_140b130c0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140b130c0

// @f4 0x140b13150
namespace f4m_140b13150 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140b12eb0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140b13150(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140b12eb0(range, items, low, high);
        if (split != 0) {
            FUN_140b13150(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140b13150

// @f4 0x140b131e0
namespace f4m_140b131e0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140b12fd0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140b131e0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140b12fd0(range, items, low, high);
        if (split != 0) {
            FUN_140b131e0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140b131e0

// @f4 0x140b13310
namespace f4m_140b13310 {
class TESForm;
class TESBoundObject;
class BGSPerk;
class BGSConstructibleObject;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class First, class Second> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* mod;
            TESBoundObject* object;
        };
        const BGSConstructibleObject* recipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* requiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned> > requiredPerks;
        unsigned char rank;
        unsigned char index;
    };
};

typedef WorkbenchMenuBase::ModChoiceData ModChoice;
extern ModChoice* FUN_140bebbc0(ModChoice*, const ModChoice&);

template<> template<>
// src: PC_PDB_2019 0x140b13310
void BSTArray<ModChoice>::ConstructItems<const ModChoice&>(unsigned aiStartIndex, unsigned aiCount, const ModChoice& aP0)
{
    ModChoice* next = static_cast<ModChoice*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            FUN_140bebbc0(next, aP0);
    }
}
}   // namespace f4m_140b13310

// @f4 0x140b13360
namespace f4m_140b13360 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140b13360(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b13360

// @f4 0x140b133b0
namespace f4m_140b133b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140b133b0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b133b0

// @f4 0x140b13400
namespace f4m_140b13400 {
struct PairKey_140b13400
{
    uint64_t first;
    uint64_t second;
};

struct PairArray_140b13400
{
    PairKey_140b13400* data;      
    uint64_t unk08;
    uint32_t size;      
};

uint32_t FUN_140b13400(PairArray_140b13400* array, const PairKey_140b13400* key, uint32_t startIndex)
{
    uint32_t found = UINT32_MAX;
    uint32_t size = array->size;
    uint32_t index = startIndex;

    if (startIndex < size)
    {
        uint64_t offset = static_cast<uint64_t>(startIndex) << 4;
        do
        {
            if (found != UINT32_MAX)
                break;

            PairKey_140b13400* data = array->data;
            if (data[index].first == key->first && data[index].second == key->second)
                found = index;

            ++index;
            offset += 0x10;
        } while (index < size);
    }

    return found;
}
}   // namespace f4m_140b13400

// @f4 0x140b13450
namespace f4m_140b13450 {
struct PairKey_140b13450 {
    void* first;   
    void* second;  
};

struct PairArray_140b13450 {
    PairKey_140b13450* items;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t size;       
};

uint32_t FUN_140b13450(PairArray_140b13450* array, const PairKey_140b13450* key)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < array->size && found == UINT32_MAX; ++index)
    {
        if (array->items[index].first == key->first && array->items[index].second == key->second)
            found = index;
    }
    return found;
}
}   // namespace f4m_140b13450

// @f4 0x140b134a0
namespace f4m_140b134a0 {
struct Pair {
    uint64_t a;
    uint64_t b;
};

struct PairArray {
    Pair* items;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

int FUN_140b125d0(void* self, Pair* p);

int FUN_140b134a0(PairArray* arr, void* self)
{
    Pair* end = nullptr;
    Pair* it = nullptr;
    if (arr->count != 0) {
        it = arr->items;
        end = it + arr->count;
    }
    int result = 1;
    while (it != end) {
        Pair tmp = *it;
        result = FUN_140b125d0(self, &tmp);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140b134a0

// @f4 0x140b13530
namespace f4m_140b13530 {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t FUN_140b121b0(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_140b13530(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140b13530(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_140b121b0(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b13530

// @f4 0x140b135c0
namespace f4m_140b135c0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140b11c90(void* context, void* item);

void FUN_140b135c0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140b11c90(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140b135c0

// @f4 0x140b13720
namespace f4m_140b13720 {
// The vftable of BSTArrayBase::IAllocatorFunctor.
extern char DAT_142c496c8[];

class BGSKeyword {
public:
    enum KeywordType : int;
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, unsigned short value);
};

class TESForm;

// One element of a typed keyword array: the keyword's value.
typedef unsigned short BGSTypedKeywordValue;

// The typed keyword array being enumerated.  src: PC_PDB_2019 0x140b13720
struct BGSTypedKeywordValueArray9 {
    const BGSTypedKeywordValue* pArray;
    uint32_t uiSize;

    void ForEachKeyword(const struct lambda_c5bc5cb9f6b409596c335538c40e21a3& aFunc) const;
};

// An entry of the collected keyword list.  src: reasoned name
struct KeywordEntry {
    TESForm* form;
    BGSKeyword* keyword;
};

// A heap-allocated array whose element count lives in its BSTArrayBase tail.
struct KeywordArray : BSTArrayHeapAllocator, BSTArrayBase {};

// The object the enumeration feeds.  src: reasoned name
struct CookingTarget {
    char reserved[0x440];
    KeywordArray keywordArray;
};

// The enumeration callback and its captured target.  src: PC_PDB_2019 0x140b13720
struct lambda_c5bc5cb9f6b409596c335538c40e21a3 {
    CookingTarget** target;
};

// src: PC_PDB_2019 0x140b13720
void BGSTypedKeywordValueArray9::ForEachKeyword(const lambda_c5bc5cb9f6b409596c335538c40e21a3& aFunc) const {
    const BGSTypedKeywordValueArray9* self = this;
    for (uint32_t i = 0; i < self->uiSize; ++i) {
        BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(9), self->pArray[i]);

        KeywordArray* array = &(*aFunc.target)->keywordArray;
        void* baseVtable = DAT_142c496c8;
        uint32_t count = array->size;
        uint32_t found = static_cast<uint32_t>(-1);
        uint32_t k = 0;
        for (; k < count && found == static_cast<uint32_t>(-1); ++k) {
            KeywordEntry* entry = static_cast<KeywordEntry*>(array->data) + k;
            if (entry->form == nullptr && entry->keyword == keyword)
                found = k;
        }
        if (found == static_cast<uint32_t>(-1)) {
            uint32_t index;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
                index = array->AddUninitialized(allocator, array->capacity, sizeof(KeywordEntry));
                *(void**)(&allocator) = baseVtable;
            }
            if (index != static_cast<uint32_t>(-1)) {
                KeywordEntry* slot = static_cast<KeywordEntry*>(array->data) + index;
                if (slot != nullptr) {
                    slot->form = nullptr;
                    slot->keyword = keyword;
                }
            }
        }
    }
}
}   // namespace f4m_140b13720

// @f4 0x140b13830
namespace f4m_140b13830 {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TutorialEvent>*, BSTEventSink<TutorialEvent>*>: tells whether two items are the same.
struct BSTEventSinkTutorialEventEqualFunctor {
    bool operator()(const BSTEventSinkTutorialEvent* a, const BSTEventSinkTutorialEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkTutorialEventPtrArray& array, BSTEventSinkTutorialEvent*& key, BSTEventSinkTutorialEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTutorialEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b13830

// @f4 0x140b13890
namespace f4m_140b13890 {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTutorialEventPtrArray& array, BSTEventSinkTutorialEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTutorialEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b13890

// @f4 0x140b13900
namespace f4m_140b13900 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140b12d60(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140b130c0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140b13900(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140b12d60(list, key, 0, last);
            if (found != 0) {
                FUN_140b130c0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140b130c0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140b13900

// @f4 0x140b13980
namespace f4m_140b13980 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140b12eb0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140b13150(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140b13980(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140b12eb0(list, key, 0, last);
            if (found != 0) {
                FUN_140b13150(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140b13150(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140b13980

// @f4 0x140b13a00
namespace f4m_140b13a00 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140b12fd0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140b131e0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140b13a00(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140b12fd0(list, key, 0, last);
            if (found != 0) {
                FUN_140b131e0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140b131e0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140b13a00

// @f4 0x140b13a80
namespace f4m_140b13a80 {
struct Node_140b13a80;
struct Leaf_140b13a80;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140b13a80 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140b13a80* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140b13a80* AsLeaf();
};

struct Node_140b13a80 {
    uint8_t unk00[0x128];
    Object_140b13a80** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_140b11ba0(void* visitor, Leaf_140b13a80* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_140b13a80(Object_140b13a80* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140b13a80* leaf = object->AsLeaf()) {
            result = FUN_140b11ba0(visitor, leaf);
        } else if (Node_140b13a80* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140b13a80* child = node->children[i];
                result = FUN_140b13a80(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140b13a80

// @f4 0x140b13b40
namespace f4m_140b13b40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b13b40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b13b40

// @f4 0x140b13c30
namespace f4m_140b13c30 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b14380(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the CookingMenu creator with the UI, creating the UI on first use.  src: STRING "CookingMenu"
Registration* FUN_140b13c30(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "CookingMenu", FUN_140b14380, argument);
    return registration;
}
}   // namespace f4m_140b13c30

// @f4 0x140b13c90
namespace f4m_140b13c90 {
void FUN_141b41d70(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140b13c90(char* p0, void* p1, char* p2)
{
    FUN_141b41d70(p0);
    *reinterpret_cast<char**>((p0 + 0x8)) = p2;
    return p0;
}
}   // namespace f4m_140b13c90

// @f4 0x140b13cc0
namespace f4m_140b13cc0 {
struct BGSConstructibleObject;  // BGSConstructibleObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>
struct BGSConstructibleObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b13cc0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSConstructibleObjectPtrArray::FUN_140b13cc0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b13cc0

// @f4 0x140b13f30
namespace f4m_140b13f30 {
extern "C" void FUN_140b10ce0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140b13f30(unsigned int flag);
};

void *ObjectStub::FUN_140b13f30(unsigned int flag)
{
    FUN_140b10ce0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b13f30

// @f4 0x140b13f70
namespace f4m_140b13f70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140bebc50(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140b13f70(void* apArg1, int apArg2)
{
    FUN_140bebc50(apArg1, apArg2);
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
}   // namespace f4m_140b13f70

// @f4 0x140b13fd0
namespace f4m_140b13fd0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b13fd0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140b13fd0
