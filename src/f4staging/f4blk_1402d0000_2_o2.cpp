// src/f4staging/f4blk_1402d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x1402d2020
namespace f4m_1402d2020 {
struct Obj {
    char m_pad_0x0[0x20];
    void* m_value;
};

void FUN_1402d2020(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1402d2020

// @f4 0x1402d2030
namespace f4m_1402d2030 {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void FUN_1402d2030(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1402d2030

// @f4 0x1402d2060
namespace f4m_1402d2060 {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSDefaultObject*, BGSDefaultObject*>: tells whether two items are the same.
struct BGSDefaultObjectEqualFunctor {
    bool operator()(const BGSDefaultObject* a, const BGSDefaultObject* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1402d2060(BGSDefaultObjectPtrArray& array, BGSDefaultObject*& key, uint32_t start, BGSDefaultObjectEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSDefaultObject**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402d2060

// @f4 0x1402d20b0
namespace f4m_1402d20b0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1402d20b0(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1402d20b0

// @f4 0x1402d2150
namespace f4m_1402d2150 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1402d2150(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1402d2150

// @f4 0x1402d21f0
namespace f4m_1402d21f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402d21f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402d21f0

// @f4 0x1402d2210
namespace f4m_1402d2210 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142c6d038[];

uint64_t FUN_1402d2210(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6d038);
    FUN_140151bd0(0x6f, arg1);
    return arg1;
}
}   // namespace f4m_1402d2210

// @f4 0x1402d2240
namespace f4m_1402d2240 {
uint64_t FUN_140151c30(uint8_t);
uint64_t FUN_140151af0(uint64_t);

extern unsigned char DAT_142c6d038[];

uint64_t FUN_1402d2240(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6d038);
    FUN_140151c30(0x6f);
    return FUN_140151af0(arg1);
}
}   // namespace f4m_1402d2240

// @f4 0x1402d2290
namespace f4m_1402d2290 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402d1cf0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402d2290(void* object, uint32_t flags)
{
    FUN_1402d1cf0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402d2290

// @f4 0x1402d22f0
namespace f4m_1402d22f0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c6d038[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI DefaultObjectFormFactory; REASONED destroys the object and conditionally releases its storage.
void* DeleteDefaultObjectFormFactory(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c6d038;
    FUN_140151c30(111);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d22f0

// @f4 0x1402d2360
namespace f4m_1402d2360 {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1402d2360(BGSDefaultObject* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSDefaultObjectPtrArray::FUN_1402d2360(BGSDefaultObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSDefaultObject*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSDefaultObject**>(data)[index]) BGSDefaultObject*(item);
    }
    return index;
}
}   // namespace f4m_1402d2360

// @f4 0x1402d23c0
namespace f4m_1402d23c0 {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDefaultObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSDefaultObject*));
}
}   // namespace f4m_1402d23c0

// @f4 0x1402d2400
namespace f4m_1402d2400 {
extern const char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_1402d1b70(void*, const char*, int, const char*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_1402d2400()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 56, 0, 0);
    if (result != 0) {
        FUN_1402d1b70(result, DAT_142c4bb83, 0, DAT_142c4bb83);
    }
}
}   // namespace f4m_1402d2400

// @f4 0x1402d2460
namespace f4m_1402d2460 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void* FUN_141b41fe0(void*);

void FUN_1402d2460(Object* apArg1)
{
    FUN_141b41fe0(&apArg1->m30);
}
}   // namespace f4m_1402d2460

// @f4 0x1402d2470
namespace f4m_1402d2470 {
enum class ENUM_FORM_ID : int32_t { kDFOB = 0x6F };
namespace {
class DefaultObjectFormFactory;
}

// src: RTTI and the modding community form factory interface.
ENUM_FORM_ID GetFormID(const DefaultObjectFormFactory*)
{
    return ENUM_FORM_ID::kDFOB;
}
}   // namespace f4m_1402d2470

// @f4 0x1402d2480
namespace f4m_1402d2480 {
class IFormFactory;

// src: DefaultObjectFormFactory RTTI, IFormFactory slot 2 and the returned literal.
const char* GetDefaultObjectFactoryFormName(const IFormFactory*)
{
    return "DefaultObject";
}
}   // namespace f4m_1402d2480

// @f4 0x1402d2490
namespace f4m_1402d2490 {
// Returns the constant 4.
int FUN_1402d2490()
{
    return 4;
}
}   // namespace f4m_1402d2490

// @f4 0x1402d24a0
namespace f4m_1402d24a0 {
class IFormFactory;

// src: DefaultObjectFormFactory RTTI, IFormFactory slot 4 and the returned literal.
const char* GetDefaultObjectFactoryObjectName(const IFormFactory*)
{
    return "DefaultObject";
}
}   // namespace f4m_1402d24a0

// @f4 0x1402d24b0
namespace f4m_1402d24b0 {
// Returns the fixed state value 107.
int FUN_1402d24b0()
{
    return 107;
}
}   // namespace f4m_1402d24b0

// @f4 0x1402d24c0
namespace f4m_1402d24c0 {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSDefaultObjectPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSDefaultObject*));
}
}   // namespace f4m_1402d24c0

// @f4 0x1402d24f0
namespace f4m_1402d24f0 {
void FUN_1402d24f0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1402d24f0

// @f4 0x1402d2550
namespace f4m_1402d2550 {
extern "C" void* FUN_141b41d40(void* string, const char* str);
extern "C" void  FUN_141b41fc0(void* a, void* b);
extern "C" void  FUN_141b41e60(void* string);
bool FUN_1402d2550(void* self, const char* str)
{
    uint8_t buffer[8];
    void* temp = FUN_141b41d40(buffer, str);
    FUN_141b41fc0((char*)self + 0x30, temp);
    FUN_141b41e60(buffer);
    return true;
}
}   // namespace f4m_1402d2550

// @f4 0x1402d25a0
namespace f4m_1402d25a0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402d25a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402d25a0

// @f4 0x1402d25f0
namespace f4m_1402d25f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402d25f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402d25f0

// @f4 0x1402d2640
namespace f4m_1402d2640 {
uint64_t FUN_140151e30(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141b10fd0(uint64_t);
uint64_t FUN_141b10d00(uint64_t);

extern unsigned char DAT_142c6d098[];

uint64_t FUN_1402d2640(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_140151e30(arg1, arg2, arg3, arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6d098);
    uint64_t loopValue1 = arg1 + 0x28;
    uint32_t loopValue2 = 9;
    for (;;) {
        FUN_141b10fd0(loopValue1);
        FUN_141b10d00(loopValue1 + 0x10);
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
        if (!(static_cast<int32_t>(loopValue2) >= 0)) {
            break;
        }
    }
    FUN_141b10fd0(arg1 + 0x118);
    FUN_141b10d00(arg1 + 0x128);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x93;
    return arg1;
}
}   // namespace f4m_1402d2640

// @f4 0x1402d26c0
namespace f4m_1402d26c0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void FUN_1402d26c0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_1402d26c0

// @f4 0x1402d26d0
namespace f4m_1402d26d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BGSKeywordForm, a BaseFormComponent; 0x20 bytes)
class BGSKeywordForm : public BaseFormComponent
{
public:
    void* pKeywords;
    unsigned int uiNumKeywords;
    unsigned int uiPad14;
    void* pTypedKeywords;
};

// src: PC_PDB_2019 (BGSInstanceNamingRules, 304 bytes: pRuleSetA[10] at 0x28)
class BGSInstanceNamingRules : public TESForm
{
public:
    enum
    {
        RULE_SET_COUNT = 10,
    };

    // One naming rule (0x38 bytes): its text, then the keywords it needs.  src: PC_PDB_2019 (layout from the offsets used)
    struct Rule
    {
        BSFixedString strText;
        BGSKeywordForm kKeywords;
        char cRule[0x38 - 0x28];
    };

    typedef BSTArray<Rule> RuleSet;

    template <class F>
    void ForEachRuleSet(const F& arFunctor);

    virtual void InitItemImpl();

    unsigned int eType;
    unsigned int uiPad24;
    RuleSet pRuleSetA[RULE_SET_COUNT];
};

// Visits every rule of every rule set until the functor stops.
template <class F>
void BGSInstanceNamingRules::ForEachRuleSet(const F& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; eResult == BSContainer::Continue && i < RULE_SET_COUNT; ++i)
        eResult = pRuleSetA[i].ForEach(arFunctor);
}

// Whether the form has been initialized (form flag 0x8).
inline bool IsFormInitialized(const TESForm* apForm)
{
    return ((apForm->iFormFlags >> 3) & 1) != 0;
}

// The lambda in BGSInstanceNamingRules.cpp that initializes the keywords of every rule: what it captures.
class InitRuleKeywordsFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSInstanceNamingRules::Rule& arRule) const
    {
        arRule.kKeywords.InitComponent(pThis);
        return BSContainer::Continue;
    }

    BGSInstanceNamingRules* pThis;
};

// Initializes the keywords of the rules once the forms are loaded.
// src: PC_PDB_2019 0x1402d26d0
void BGSInstanceNamingRules::InitItemImpl()
{
    if (!IsFormInitialized(this))
    {
        const InitRuleKeywordsFunctor func = { this };
        ForEachRuleSet(func);
    }
}
}   // namespace f4m_1402d26d0

// @f4 0x1402d2770
namespace f4m_1402d2770 {
class ElemBase_FUN_141b427e0
{
public:
    ~ElemBase_FUN_141b427e0() throw();
    char pad[8];
};

class ElemMember_FUN_140140f30
{
public:
    ~ElemMember_FUN_140140f30() throw();
    char pad[0x30];
};

class NamingElem_1402d2770 : public ElemBase_FUN_141b427e0
{
public:
    ElemMember_FUN_140140f30 member;    // 0x08
};

class NamingArray_1402d2770 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;                  // 0x10
    uint32_t pad;
};

// src: RTTI
class BGSInstanceNamingRules
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void FUN_1402d2770();

    char pad[0x18];
    uint32_t count;                     // 0x20
    char pad2[4];
    NamingArray_1402d2770 arrays[10];   // 0x28
};

void BGSInstanceNamingRules::FUN_1402d2770()
{
    count = 0;
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= 10)
        {
            done = true;
        }
        else
        {
            NamingArray_1402d2770* array = &arrays[i];
            NamingElem_1402d2770* element = (NamingElem_1402d2770*)array->data;
            if (element)
            {
                uint32_t n = array->base.size;
                for (uint32_t j = 0; j < n; ++j)
                    element[j].~NamingElem_1402d2770();
                array->Deallocate();
                array->base.size = 0;
            }
            ++i;
        }
    }
}
}   // namespace f4m_1402d2770

// @f4 0x1402d2bd0
namespace f4m_1402d2bd0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402d2bd0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::SetAllocSize)
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

// The localized text of a rule.  src: PC_PDB_2019 BGSLocalizedString
class Unknown1402d2bd0Name {
public:
    void* unk00;
};

// src: f4decomp_symbols.json (BSFixedStringCS::operator=)
void FUN_141b42850(Unknown1402d2bd0Name* name, const Unknown1402d2bd0Name* source);

// The keywords of a rule.  src: PC_PDB_2019 BGSKeywordForm
class Unknown1402d2bd0Keywords {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30(const Unknown1402d2bd0Keywords* source);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// One naming rule.  src: PC_PDB_2019 BGSInstanceNamingRules::RuleData
struct Unknown1402d2bd0Rule {
    Unknown1402d2bd0Rule& operator=(const Unknown1402d2bd0Rule& source)
    {
        FUN_141b42850(&strText, &source.strText);
        KeywordList.Unk30(&source.KeywordList);
        fCompareVal = source.fCompareVal;
        ucPropertyBridgeArrayIndex = source.ucPropertyBridgeArrayIndex;
        ucOperator = source.ucOperator;
        usIndex = source.usIndex;
        bRevert = source.bRevert;
        return *this;
    }

    Unknown1402d2bd0Name strText;
    Unknown1402d2bd0Keywords KeywordList;
    float fCompareVal;
    uint8_t ucPropertyBridgeArrayIndex;
    uint8_t ucOperator;
    uint16_t usIndex;
    bool bRevert;
};

// A BSTArray<BGSInstanceNamingRules::RuleData>.  src: PC_PDB_2019 BGSInstanceNamingRules::RuleSet
class Unknown1402d2bd0RuleSet {
public:
    Unknown1402d2bd0Rule& At(uint32_t index) { return static_cast<Unknown1402d2bd0Rule*>(unk00.data)[index]; }

    Unknown1402d2bd0Rule* begin()
    {
        Unknown1402d2bd0Rule* first;
        if (unk10.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown1402d2bd0Rule*>(unk00.data);
        }
        return first;
    }
    Unknown1402d2bd0Rule* end()
    {
        Unknown1402d2bd0Rule* last;
        if (unk10.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1402d2bd0Rule*>(unk00.data) + unk10.size;
        }
        return last;
    }

    void FUN_1402d6100(uint32_t count);
    void FUN_1402d5800(const Unknown1402d2bd0Rule* entry);

    // Copies the rules into dest.
    bool CopyTo(Unknown1402d2bd0RuleSet* dest)
    {
        if (dest->unk10.size >= unk10.size) {
            uint32_t index = 0;
            for (Unknown1402d2bd0Rule* it = begin(), *last = end(); it != last; ++it) {
                dest->At(index++) = *it;
            }
            dest->FUN_1402d6100(unk10.size);
            return true;
        }
        if (dest->unk00.capacity < unk10.size) {
            Unknown1402d2bd0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &dest->unk00;
            bool ok = FUN_141b10f40(&dest->unk10, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), dest->unk00.capacity, unk10.size, sizeof(Unknown1402d2bd0Rule));
            functor.vtable = DAT_142c496c8;
            if (!ok) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t destCount = dest->unk10.size;
        for (Unknown1402d2bd0Rule* it = begin(), *last = end(); it != last; ++it) {
            if (index < destCount) {
                dest->At(index++) = *it;
            } else {
                dest->FUN_1402d5800(it);
            }
        }
        return true;
    }

    BSTArrayHeapAllocator unk00;
    BSTArrayBase unk10;
};

// The base of every form.  src: f4decomp_symbols.json (TESForm::CopyAllComponents)
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();

    void CopyAllComponents(TESForm* apCopy);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019 BGSInstanceNamingRules
class BGSInstanceNamingRules : public TESForm {
public:
    virtual void Copy(TESForm* apCopy);

    uint32_t eType;
    Unknown1402d2bd0RuleSet pRuleSetA[10];
};

// Copies the components, the type and the ten rule sets of another naming-rules form.
// src: PC_PDB_2019 0x1402d2bd0
void BGSInstanceNamingRules::Copy(TESForm* apCopy)
{
    Unk40();
    CopyAllComponents(apCopy);
    if (apCopy && apCopy->formType == 0x93) {
        BGSInstanceNamingRules* source = static_cast<BGSInstanceNamingRules*>(apCopy);
        eType = source->eType;
        for (uint32_t i = 0; i < 10; ++i) {
            Unknown1402d2bd0RuleSet& dest = pRuleSetA[i];
            Unknown1402d2bd0RuleSet& src = source->pRuleSetA[i];
            src.CopyTo(&dest);
        }
    }
}
}   // namespace f4m_1402d2bd0

// @f4 0x1402d2fc0
namespace f4m_1402d2fc0 {
struct Obj_1402d2fc0
{
    char pad00[0x08];
    char member08[0x20];    // 0x08
    uint32_t field28;       // 0x28
    uint32_t field2c;       // 0x2c
    uint8_t field30;        // 0x30
};

void FUN_1401b2cf0(void* self) throw();
void FUN_140140f00(void* self) throw();

Obj_1402d2fc0* FUN_1402d2fc0(Obj_1402d2fc0* self)
{
    FUN_1401b2cf0(self);
    FUN_140140f00(self->member08);
    self->field2c = 0x271000ff;
    self->field30 = 0;
    self->field28 = 0;
    return self;
}
}   // namespace f4m_1402d2fc0
