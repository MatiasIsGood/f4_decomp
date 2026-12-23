// src/f4staging/f4blk_1402d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1402d5090
namespace f4m_1402d5090 {
struct InternedName
{
    const char* text;
};

struct KeywordComponent
{
    void* componentFunctions;
    void* keywordFunctions;
    void** keywords;
    uint32_t keywordCount;
};

struct KeywordEntry
{
    InternedName name;
    KeywordComponent keywords;
    uint64_t unknown28;
    uint64_t unknown30;
};

struct KeywordEntries
{
    KeywordEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct KeywordGroups
{
    void* virtualFunctions;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t unknown18;
    uint64_t unknown20;
    KeywordEntries groups[10];

    bool GetGroup(uint32_t index, KeywordEntries*& group)
    {
        if (index >= 10)
        {
            return false;
        }
        group = &groups[index];
        return true;
    }
};

void FUN_140140f30(KeywordComponent* keywords);
void FUN_141b427e0(InternedName* name);
void FUN_141b111f0(KeywordEntries* entries);

inline void ClearEntries(KeywordEntries& group)
{
    KeywordEntry* entry = group.entries;
    if (entry)
    {
        uint32_t count = group.count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                FUN_140140f30(&entry->keywords);
                FUN_141b427e0(&entry->name);
                ++entry;
            } while (--remaining);
        }
        FUN_141b111f0(&group);
        group.count = 0;
    }
}

void FUN_1402d5090(KeywordGroups* form)
{
    uint32_t index = 0;
    KeywordEntries* group;
    while (form->GetGroup(index, group))
    {
        ClearEntries(*group);
        ++index;
    }
}
}   // namespace f4m_1402d5090

// @f4 0x1402d5140
namespace f4m_1402d5140 {
// src: RTTI
class BGSInstanceNamingRules : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSInstanceNamingRules; returns whether the read worked.
bool FUN_1402d5140(Reader* reader, BGSInstanceNamingRules** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSInstanceNamingRules*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_1402d5140

// @f4 0x1402d51b0
namespace f4m_1402d51b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402d51b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402d51b0

// @f4 0x1402d51d0
namespace f4m_1402d51d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402d51d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402d51d0

// @f4 0x1402d5250
namespace f4m_1402d5250 {
class TESForm;
class BGSInstanceNamingRules;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSInstanceNamingRules, 147>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(147, this);
}
}   // namespace f4m_1402d5250

// @f4 0x1402d52c0
namespace f4m_1402d52c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402d52c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402d52c0

// @f4 0x1402d52e0
namespace f4m_1402d52e0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1402d52e0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1402d52e0

// @f4 0x1402d5320
namespace f4m_1402d5320 {
void FUN_140140f30(uint64_t);
void FUN_141b427e0(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_1402d5320(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_140140f30((uint64_t)(value1 + 8));
        FUN_141b427e0((uint64_t)(value1));
        value1 = value1 + 0x38;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1402d5320

// @f4 0x1402d53d0
namespace f4m_1402d53d0 {
class TESForm;
class BGSInstanceNamingRules;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSInstanceNamingRules, 147>::~ConcreteFormFactory()
{
    FUN_140151c30(147);
    FUN_140151af0(this);
}
}   // namespace f4m_1402d53d0

// @f4 0x1402d5430
namespace f4m_1402d5430 {
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();
void FUN_140140f30(void* sub) throw();
void FUN_141b427e0(void* item) throw();

class TESForm_FUN_140152030
{
public:
    ~TESForm_FUN_140152030() throw();
    char pad[0x28];
};

struct Item_1402d5430
{
    char pad00[8];
    char sub[0x30];             // 0x08

    void Destroy() throw()
    {
        FUN_140140f30(sub);
        FUN_141b427e0(this);
    }
};

struct ItemArray_1402d5430
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Destroy() throw()
    {
        if (allocator.data)
        {
            Item_1402d5430* e = (Item_1402d5430*)allocator.data;
            uint32_t n = entries.size;
            if (n != 0)
            {
                uint64_t i = n;
                do
                {
                    e->Destroy();
                    ++e;
                    --i;
                } while (i != 0);
            }
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

struct RawArray_1402d5430
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Destroy() throw()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

class Container_FUN_1402d5430 : public TESForm_FUN_140152030
{
public:
    ~Container_FUN_1402d5430() throw();

    ItemArray_1402d5430 lists[10];  // 0x28
    RawArray_1402d5430 tail;        // 0x118
};

Container_FUN_1402d5430::~Container_FUN_1402d5430() throw()
{
    tail.Destroy();
    int i = 10;
    ItemArray_1402d5430* p = lists + i;
    while (--i >= 0)
    {
        --p;
        p->Destroy();
    }
}
}   // namespace f4m_1402d5430

// @f4 0x1402d5510
namespace f4m_1402d5510 {
struct FixedString1402d5510 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b427e0(FixedString1402d5510* string);
// Destructor of the member at +8.
void FUN_140140f30(void* member);

// A named entry: the name, then its data.
struct NamedEntry1402d5510 {
    FixedString1402d5510 name;  // 00
    char data[8];               // 08

    void FUN_1402d5510();
};

// Destructor: destroy the data, then the name.
void NamedEntry1402d5510::FUN_1402d5510()
{
    FUN_140140f30(data);
    FUN_141b427e0(&name);
}
}   // namespace f4m_1402d5510

// @f4 0x1402d55f0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402d55f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSInstanceNamingRules;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSInstanceNamingRules, 147>* FUN_1402d55f0(ConcreteFormFactory<BGSInstanceNamingRules, 147>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSInstanceNamingRules, 147>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d55f0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d5660
namespace f4m_1402d5660 {
class BGSInstanceNamingRules;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(void* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

template<class Form, uint8_t FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};

class InstanceNamingRulesFactory : public ConcreteFormFactory<BGSInstanceNamingRules, 0x93>
{
public:
    InstanceNamingRulesFactory* FUN_1402d5660(uint32_t deletionFlags);
};

InstanceNamingRulesFactory* InstanceNamingRulesFactory::FUN_1402d5660(uint32_t deletionFlags)
{
    ConcreteFormFactory<BGSInstanceNamingRules, 0x93>::~ConcreteFormFactory();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402d5660

// @f4 0x1402d56d0
namespace f4m_1402d56d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct BGSInstanceNamingRules
{
    void FUN_1402d5430();
    BGSInstanceNamingRules* FUN_1402d56d0(uint32_t destructionFlags);
};

BGSInstanceNamingRules* BGSInstanceNamingRules::FUN_1402d56d0(uint32_t destructionFlags)
{
    FUN_1402d5430();
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402d56d0

// @f4 0x1402d5730
namespace f4m_1402d5730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_140140f30(void*, int);
void FUN_141b427e0(void*);

void* FUN_1402d5730(void* apArg1, int apArg2)
{
    FUN_140140f30((char*)apArg1 + 8, apArg2);
    FUN_141b427e0(apArg1);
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
}   // namespace f4m_1402d5730

// @f4 0x1402d57a0
namespace f4m_1402d57a0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_1402d57a0(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1402d57a0

// @f4 0x1402d58d0
namespace f4m_1402d58d0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_1402d58d0(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1402d58d0

// @f4 0x1402d5910
namespace f4m_1402d5910 {
struct BGSInstanceNamingRules_RuleData;  // BGSInstanceNamingRules::RuleData

// BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>
struct BGSInstanceNamingRules_RuleDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInstanceNamingRules_RuleDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BGSInstanceNamingRules::RuleData) */);
}
}   // namespace f4m_1402d5910

// @f4 0x1402d5950
namespace f4m_1402d5950 {
struct BGSInstanceNamingRules;  // BGSInstanceNamingRules

// BSTArray<BGSInstanceNamingRules*, BSTArrayHeapAllocator>
struct BGSInstanceNamingRulesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSInstanceNamingRulesPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402d5950

// @f4 0x1402d5980
namespace f4m_1402d5980 {
// The keyword list component embedded in each entry.  src: RTTI (vtable stored by its destructor)
struct BGSKeywordForm {
    const void* vtable;
    const void* keywordBaseVtable;
    void* keywords;
    uint32_t numKeywords;
};

// One 0x38-byte array element: a fixed-string name followed by a keyword form.
struct KeywordEntry {
    void* name;
    BGSKeywordForm keywordForm;
    uint64_t unk28;
    uint64_t unk30;
};

void FUN_140140f30(BGSKeywordForm* form);
void FUN_141b427e0(KeywordEntry* entry);

struct KeywordEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1402d5980(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
void KeywordEntryArray::FUN_1402d5980(bool freeMemory) {
    KeywordEntry* entries = static_cast<KeywordEntry*>(data);
    if (entries) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            FUN_140140f30(&entries[i].keywordForm);
            FUN_141b427e0(&entries[i]);
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402d5980

// @f4 0x1402d5a20
namespace f4m_1402d5a20 {
class BGSLocalizedString;
class BGSKeywordForm;
extern void FUN_1401b2cf0(BGSLocalizedString*) throw();
extern void FUN_140140f00(BGSKeywordForm*) throw();

class BGSLocalizedString {
    const char* text;
public:
    BGSLocalizedString() { FUN_1401b2cf0(this); }
};
class BGSKeywordForm {
    void* interfaces[2];
    void** keywords;
    unsigned numKeywords;
public:
    BGSKeywordForm() { FUN_140140f00(this); }
};
class BGSInstanceNamingRules {
public:
    class RuleData {
        BGSLocalizedString text;
        BGSKeywordForm keywords;
        float compareVal;
        signed char propertyBridgeArrayIndex, operatorType;
        unsigned short index;
        bool revert;
    public:
        RuleData() : propertyBridgeArrayIndex(-1), operatorType(0), index(10000), revert(false)
        {
            compareVal = 0.0f;
        }
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x1402d5a20
template <>
void BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef BGSInstanceNamingRules::RuleData RuleData;
    RuleData* next = static_cast<RuleData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) RuleData;
}
}   // namespace f4m_1402d5a20

// @f4 0x1402d5a90
namespace f4m_1402d5a90 {
class MemoryManager;
class BGSInstanceNamingRules;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSInstanceNamingRules* FUN_1402d2640(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSInstanceNamingRules, static_cast<ENUM_FORM_ID>(147)> {
public:
    virtual BGSInstanceNamingRules* FUN_1402d5a90();
};

// src: RTTI identifies the form factory specialization.
BGSInstanceNamingRules* ConcreteFormFactory<BGSInstanceNamingRules, static_cast<ENUM_FORM_ID>(147)>::FUN_1402d5a90()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x130;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1402d2640(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402d5a90

// @f4 0x1402d5af0
namespace f4m_1402d5af0 {
void FUN_140140f30(void* member);
void FUN_141b427e0(void* element);

struct Element_1402d5af0
{
    uint8_t unk00[8];
    uint8_t member[0x30];
};

struct ElementOwner_1402d5af0
{
    Element_1402d5af0* elements;
};

void FUN_1402d5af0(ElementOwner_1402d5af0* owner, uint32_t index, uint32_t count)
{
    Element_1402d5af0* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_140140f30(&element->member);
        FUN_141b427e0(element);
        ++element;
    }
}
}   // namespace f4m_1402d5af0

// @f4 0x1402d5b50
namespace f4m_1402d5b50 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSInstanceNamingRules factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSInstanceNamingRulesFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x93);
}
}   // namespace f4m_1402d5b50

// @f4 0x1402d5b60
namespace f4m_1402d5b60 {
struct Object_1402d5b60
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_1402d5b60(const Object_1402d5b60* object)
{
    return object->value;
}
}   // namespace f4m_1402d5b60

// @f4 0x1402d5b70
namespace f4m_1402d5b70 {
typedef uint8_t Entry[56];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count38ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}
}   // namespace f4m_1402d5b70

// @f4 0x1402d5ba0
namespace f4m_1402d5ba0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSInstanceNamingRules factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSInstanceNamingRulesFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402d5ba0

// @f4 0x1402d5bb0
namespace f4m_1402d5bb0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402d5bb0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402d5bb0

// @f4 0x1402d5bc0
namespace f4m_1402d5bc0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSInstanceNamingRules factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSInstanceNamingRulesFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x72);
}
}   // namespace f4m_1402d5bc0

// @f4 0x1402d5bd0
namespace f4m_1402d5bd0 {
extern "C" {
    void* FUN_140151b70();
}

struct UnkStruct_140151b70 {
    void* vtable;
    uint8_t unk08[0x38];
};

typedef void (*VFn_1402d5bd0)(void* self);

extern "C" void FUN_1402d5bd0()
{
    UnkStruct_140151b70* obj = (UnkStruct_140151b70*)FUN_140151b70();

    if (obj != nullptr)
    {
        void** vtable = (void**)obj->vtable;
        VFn_1402d5bd0 func = (VFn_1402d5bd0)vtable[0x38 / 8];
        func(obj);
    }
}
}   // namespace f4m_1402d5bd0

// @f4 0x1402d5c00
namespace f4m_1402d5c00 {
struct Element_1402d5c00 {
    uint64_t unk00;         
    uint64_t unk08;         
    uint64_t unk10;         
    uint64_t unk18;         
    uint64_t unk20;         
    uint32_t unk28;         
    uint8_t unk2c;          
    uint8_t unk2d;          
    uint16_t unk2e;         
    uint8_t unk30;          
    uint8_t unk31;          
    uint16_t unk32;         
    uint32_t unk34;         
};

struct ArrayBase_1402d5c00 {
    uint32_t size;          
};

struct Container_1402d5c00 {
    Element_1402d5c00* data;    
    uint32_t capacity;          
    uint32_t unk0c;             
    ArrayBase_1402d5c00 array;  
};

struct Functor_1402d5c00 {
    void* vtable;                    
    Container_1402d5c00* allocator;  
};

extern uint8_t DAT_142c4a948;
extern "C" bool FUN_141b10e10(ArrayBase_1402d5c00* array, Functor_1402d5c00* functor, Element_1402d5c00* data, uint32_t capacity, uint32_t count, uint32_t itemSize);
extern "C" void FUN_1401b2cf0(Element_1402d5c00* element);
extern "C" void FUN_140140f00(uint64_t* object);

bool FUN_1402d5c00(Container_1402d5c00* container, uint32_t count)
{
    Functor_1402d5c00 functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = container;

    bool result = FUN_141b10e10(&container->array, &functor, container->data, container->capacity, count, 0x38);
    if (result)
    {
        Element_1402d5c00* element = &container->data[count];
        if (element != 0)
        {
            FUN_1401b2cf0(element);
            FUN_140140f00(&element->unk08);
            element->unk2e = 10000;
            element->unk2c = 0xff;
            element->unk2d = 0;
            element->unk30 = 0;
            element->unk28 = 0;
        }
    }
    return result;
}
}   // namespace f4m_1402d5c00

// @f4 0x1402d5ca0
namespace f4m_1402d5ca0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1402d5ca0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1402d5ca0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 56);
}
}   // namespace f4m_1402d5ca0

// @f4 0x1402d5cf0
namespace f4m_1402d5cf0 {
struct BGSInstanceNamingRules_RuleData;  // BGSInstanceNamingRules::RuleData

// BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>
struct BGSInstanceNamingRules_RuleDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInstanceNamingRules_RuleDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 56  /* sizeof(BGSInstanceNamingRules::RuleData) */);
}
}   // namespace f4m_1402d5cf0

// @f4 0x1402d5d50
namespace f4m_1402d5d50 {
class Name_FUN_141b427e0
{
public:
    ~Name_FUN_141b427e0() throw();
    void* name;
};

class Sub_FUN_140140f30
{
public:
    ~Sub_FUN_140140f30() throw();
    char data[0x30];
};

struct Element_1402d5d50
{
    Name_FUN_141b427e0 name;        // 0x00
    Sub_FUN_140140f30 sub;          // 0x08
};

class ElementArray_1402d5d50
{
public:
    Element_1402d5d50* data;        // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void FUN_1402d5d50(uint32_t index, uint32_t count);
};

void ElementArray_1402d5d50::FUN_1402d5d50(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        Element_1402d5d50* it = data;
        if (it)
        {
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    it->~Element_1402d5d50();
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    Element_1402d5d50* it = data + index;
    if (count)
    {
        uint64_t i = count;
        do
        {
            it->~Element_1402d5d50();
            ++it;
            --i;
        } while (i != 0);
    }
    base.MoveItems(data, index, index + count, base.size - index - count, 0x38);
    base.size -= count;
}
}   // namespace f4m_1402d5d50

// @f4 0x1402d5e30
namespace f4m_1402d5e30 {
// An array element (opaque here).
struct Element
{
    unsigned char bytes[0x38];
};

// A compact array of elements.
struct Array
{
    Element* data;            // 0x00
    unsigned char pad08[8];
    uint32_t count;           // 0x10
};

extern "C" void FUN_1402d5d50(Array* self, uint32_t index, uint32_t count);

// Removes the element at the found position and returns the following slot.
extern "C" Element** FUN_1402d5e30(Array* self, Element** out, Element** position)
{
    uint32_t index = (uint32_t)(*position - self->data);
    FUN_1402d5d50(self, index, 1);
    if (self->count == 0)
        *out = 0;
    else
        *out = self->data + index;
    return out;
}
}   // namespace f4m_1402d5e30

// @f4 0x1402d5ec0
namespace f4m_1402d5ec0 {
struct Elem_1402d5ec0
{
    char pad[0x38];
};

class Array_1402d5ec0 : public BSTArrayHeapAllocator
{
public:
    Elem_1402d5ec0** FUN_1402d5ec0(Elem_1402d5ec0** result, Elem_1402d5ec0** position);
    void FUN_1402d5f50(uint32_t index, uint32_t count);

    BSTArrayBase base;  // 0x10
};

// Erases the element at the iterator and returns an iterator to the following one.
Elem_1402d5ec0** Array_1402d5ec0::FUN_1402d5ec0(Elem_1402d5ec0** result, Elem_1402d5ec0** position)
{
    uint32_t index = (uint32_t)(*position - (Elem_1402d5ec0*)data);
    FUN_1402d5f50(index, 1);
    if (base.size == 0)
        *result = 0;
    else
        *result = (Elem_1402d5ec0*)data + index;
    return result;
}
}   // namespace f4m_1402d5ec0

// @f4 0x1402d5f50
namespace f4m_1402d5f50 {
class Name_FUN_141b427e0
{
public:
    ~Name_FUN_141b427e0() throw();
    void* name;
};

class Sub_FUN_140140f30
{
public:
    ~Sub_FUN_140140f30() throw();
    char data[0x30];
};

struct Element_1402d5f50
{
    Name_FUN_141b427e0 name;        // 0x00
    Sub_FUN_140140f30 sub;          // 0x08
};

class ElementArray_1402d5f50
{
public:
    Element_1402d5f50* data;        // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void FUN_1402d5f50(uint32_t index, uint32_t count);
};

void ElementArray_1402d5f50::FUN_1402d5f50(uint32_t index, uint32_t count)
{
    uint32_t tail = base.size - index - count;
    uint32_t moveCount = count;
    if (tail < count)
        moveCount = tail;
    Element_1402d5f50* it = data + index;
    if (count)
    {
        uint64_t i = count;
        do
        {
            it->~Element_1402d5f50();
            ++it;
            --i;
        } while (i != 0);
    }
    base.MoveItems(data, index, base.size - moveCount, moveCount, 0x38);
    base.size -= count;
}
}   // namespace f4m_1402d5f50
