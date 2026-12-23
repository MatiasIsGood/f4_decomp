// src/f4staging/f4blk_140150000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140155280
namespace f4m_140155280 {
void FUN_141b10fc0(void* apBase);        // BSTArrayBase::~BSTArrayBase
void FUN_141b11250(void* apAllocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void Deallocate(void* apMemory, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
__forceinline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class TESForm;

class BGSTypedFormValuePair {
public:
    union SharedVal {
        uint32_t uiValue;
        float fValue;
    };
    struct FormPair {   // BSTTuple<TESForm*, SharedVal>
        TESForm* first;
        SharedVal second;
    };
    class PairArray {   // BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>
    public:
        ~PairArray() {
            if (Allocator.data) {
                Allocator.Deallocate();
                Base.size = 0;
            }
            FUN_141b10fc0(&Base);
            FUN_141b11250(&Allocator);
        }
        FormPair* begin() const { return Base.size == 0 ? 0 : static_cast<FormPair*>(Allocator.data); }
        FormPair* end() const { return Base.size == 0 ? 0 : static_cast<FormPair*>(Allocator.data) + Base.size; }
        bool empty() const { return Base.size == 0; }
        __forceinline uint32_t Find(const TESForm* apForm) const {
            uint32_t uiIndex = 0;
            for (const FormPair* pPair = begin(), *pEnd = end(); pPair != pEnd; ++pPair, ++uiIndex) {
                if (pPair->first == apForm)
                    return uiIndex;
            }
            return 0xffffffff;
        }
        void RemoveAt(uint32_t auiIndex) {
            if (Base.size == 1) {
                if (Allocator.data)
                    Base.size = 0;
            } else {
                Base.MoveItems(Allocator.data, auiIndex, auiIndex + 1, Base.size - auiIndex - 1, sizeof(FormPair));
                --Base.size;
            }
        }
        BSTArrayHeapAllocator Allocator;   // 00
        BSTArrayBase Base;                 // 10
    };
    static void RemoveForm(PairArray*& arpPairs, const TESForm* apForm);
};

// src: PC_PDB_2019 0x140155280
void BGSTypedFormValuePair::RemoveForm(PairArray*& arpPairs, const TESForm* apForm) {
    if (arpPairs) {
        uint32_t uiIndex = arpPairs->Find(apForm);
        if (uiIndex != 0xffffffff) {
            arpPairs->RemoveAt(uiIndex);
            if (arpPairs->empty()) {
                PairArray* pPairs = arpPairs;
                if (pPairs) {
                    pPairs->~PairArray();
                    GetMemoryManager().Deallocate(pPairs, false);
                }
                arpPairs = 0;
            }
        }
    }
}
}   // namespace f4m_140155280

// @f4 0x1401553b0
namespace f4m_1401553b0 {
// A heap block holding an item array: the heap allocator lives at offset 0 and
// the element count at offset 0x10.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140155450(ItemArray** self);
void FUN_141b0f450(void* memoryManager, uint32_t* initState);
ItemArray* FUN_141b0efd0(void* memoryManager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_1401563d0(const ItemArray* src, ItemArray* dest);

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Replaces *self with a freshly allocated copy of src's items.
// src: reasoned name (deep-copies an item array into a new heap block)
void CopyItemArray(ItemArray** self, ItemArray* src)
{
    FUN_140155450(self);

    if (src) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        ItemArray* copy = FUN_141b0efd0(&DAT_1438cc980, sizeof(ItemArray), 0, false);
        if (copy) {
            FUN_141b10fd0(&copy->allocator);
            FUN_141b10d00(&copy->base);
        } else {
            copy = 0;
        }

        *self = copy;
        FUN_1401563d0(src, copy);
    }
}
}   // namespace f4m_1401553b0

// @f4 0x140155450
namespace f4m_140155450 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_140155450(int64_t *argument1)

{
  int64_t *value1;
  
  value1 = (int64_t *)*argument1;
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      FUN_141b111f0((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    FUN_141b10fc0((uint64_t)(value1 + 2));
    FUN_141b11250((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    *argument1 = 0;
    return;
  }
  *argument1 = 0;
  return;
}
}   // namespace f4m_140155450

// @f4 0x1401554f0
namespace f4m_1401554f0 {
// src: REASONED reads the selected field, or returns zero for a null pointer.
uint32_t ReadDwordAt10OrZero(const uint32_t* fields) {
    if (fields) {
        return fields[4];
    }
    return 0;
}
}   // namespace f4m_1401554f0

// @f4 0x140155510
namespace f4m_140155510 {
class TESForm;

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

// src: PC_PDB_2019 0x140155510
unsigned int FindIndexForForm(const TESForm* form, FormValues* values)
{
    if (values) {
        unsigned int index = 0;
        for (const Pair& pair : *values) {
            if (pair.first == form)
                return index;
            ++index;
        }
    }
    return static_cast<unsigned int>(-1);
}
}
}   // namespace f4m_140155510

// @f4 0x140155560
namespace f4m_140155560 {
struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase {};

// src: reasoned name; returns the selected sixteen-byte record when its index is in range.
void* GetArrayRecordIfInRange(const RecordArray* array, uint32_t index)
{
    if (array && index < array->size)
        return static_cast<uint8_t*>(array->data) + static_cast<uint64_t>(index) * 16;
    return 0;
}
}   // namespace f4m_140155560

// @f4 0x140155580
namespace f4m_140155580 {
struct Form;
struct ModifierContext;
struct ValueEntries;

struct ValueTable
{
    ValueEntries* entries;
};

struct ScaledValue
{
    uint32_t formId;
    float value;
    uint32_t flags;
    int16_t rankStepPercent;

    enum Mode
    {
        SetValue,
        AddScaledSource,
        AddValue
    };

    Mode GetMode() const
    {
        return static_cast<Mode>((flags >> 11) & 3);
    }
};

Form* FUN_1402fbe50(const ScaledValue* value);
uint32_t FUN_140154f60(const ValueEntries* entries, const Form* form);
void FUN_140155000(ValueTable* values, const Form* form, uint32_t value);

void FUN_140155580(ValueTable* values, const ScaledValue* modifier, const ModifierContext* context,
    const ValueEntries* source, uint8_t rank)
{
    Form* form = FUN_1402fbe50(modifier);
    if (form)
    {
        const int additionalRanks = rank ? rank - 1 : 0;
        const float amount = (modifier->rankStepPercent * 0.01f) * additionalRanks + modifier->value;
        switch (modifier->GetMode())
        {
        case ScaledValue::SetValue:
            FUN_140155000(values, form, static_cast<uint32_t>(amount));
            break;

        case ScaledValue::AddScaledSource:
        {
            float sourceAmount = static_cast<float>(FUN_140154f60(source, form)) * amount;
            sourceAmount += static_cast<float>(FUN_140154f60(values->entries, form));
            FUN_140155000(values, form, static_cast<uint32_t>(sourceAmount));
            break;
        }

        case ScaledValue::AddValue:
        {
            const float current = static_cast<float>(FUN_140154f60(values->entries, form));
            FUN_140155000(values, form, static_cast<uint32_t>(current + amount));
            break;
        }
        }
    }
}
}   // namespace f4m_140155580

// @f4 0x140155b50
namespace f4m_140155b50 {
class TESForm;

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* result = 0;
        if (size)
            result = static_cast<T*>(data);
        return result;
    }

    T* end()
    {
        T* result = 0;
        if (size)
            result = static_cast<T*>(data) + size;
        return result;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

// src: PC_PDB_2019 0x140155b50
void ChangeIntToFloat(FormValues*& values)
{
    if (values) {
        for (Pair& pair : *values)
            pair.second.real = static_cast<float>(pair.second.integer);
    }
}
}
}   // namespace f4m_140155b50

// @f4 0x140155bb0
namespace f4m_140155bb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140155bb0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140155bb0

// @f4 0x140155bc0
namespace f4m_140155bc0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140155bc0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140155bc0

// @f4 0x140155c10
namespace f4m_140155c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140155c10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140155c10

// @f4 0x140155c60
namespace f4m_140155c60 {
// src: PC_PDB_2019 0x140155c60

class IFormFactory
{
public:
    virtual ~IFormFactory();
    virtual unsigned int GetFormType();
    virtual const char* GetName();
};

extern bool DAT_1458d36c3;
extern IFormFactory* DAT_1458d3bf0[0x9F];

namespace
{
    IFormFactory* GetFormFactory(const char* apName)
    {
        IFormFactory* pFactory = nullptr;
        if (!DAT_1458d36c3)
        {
            memset(DAT_1458d3bf0, 0, sizeof(DAT_1458d3bf0));
            DAT_1458d36c3 = true;
        }

        for (uint32_t i = 0; i < 0x9F; i++)
        {
            if (DAT_1458d3bf0[i])
            {
                const char* pName = DAT_1458d3bf0[i]->GetName();
                if (pName && _stricmp(apName, pName) == 0)
                {
                    pFactory = DAT_1458d3bf0[i];
                    i = 0x9F;
                }
            }
        }

        return pFactory;
    }
}
}   // namespace f4m_140155c60

// @f4 0x140155d70
namespace f4m_140155d70 {
struct ObjectOperationContext {
    void** target;
};
extern void FUN_140d09a20(void* target, void* source, uint32_t options);

// src: reasoned name; applies the operation and continues traversal.
uint32_t DispatchObjectOperation(ObjectOperationContext* context, void* source)
{
    FUN_140d09a20(*context->target, source, 0);
    return 1;
}
}   // namespace f4m_140155d70

// @f4 0x140155da0
namespace f4m_140155da0 {
struct KeyedManager;
extern KeyedManager* DAT_145a73360;
extern void FUN_140cde0b0(KeyedManager* manager, uint32_t key);

uint32_t FUN_140155da0(void* context, uint32_t key)
{
    (void)context;
    FUN_140cde0b0(DAT_145a73360, key);
    return 1;
}
}   // namespace f4m_140155da0

// @f4 0x140155dc0
namespace f4m_140155dc0 {
struct KeyedManager;
extern KeyedManager* DAT_145a73360;
extern void FUN_140cde0b0(KeyedManager* manager, uint32_t key);

uint32_t FUN_140155dc0(uint32_t key)
{
    FUN_140cde0b0(DAT_145a73360, key);
    return 1;
}
}   // namespace f4m_140155dc0

// @f4 0x140155e10
namespace f4m_140155e10 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140155e10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140155e10

// @f4 0x140155e90
namespace f4m_140155e90 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140155e90(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140155e90

// @f4 0x140155f20
namespace f4m_140155f20 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140155f20(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140155f20

// @f4 0x140155f40
namespace f4m_140155f40 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140155f40(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140155f40

// @f4 0x140155f90
namespace f4m_140155f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140155f90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140155f90

// @f4 0x140155fe0
namespace f4m_140155fe0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140155fe0(ManagedObject* const& object)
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
}   // namespace f4m_140155fe0
