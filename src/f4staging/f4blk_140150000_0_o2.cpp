// src/f4staging/f4blk_140150000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140150290
namespace f4m_140150290 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140150290(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140150290

// @f4 0x140150300
namespace f4m_140150300 {
// A string built from three pieces; its storage lives in the object itself.
class BSString {
public:
    const char* value;      // 0x00
    uint32_t unk08;         // 0x08
    uint32_t unk0c;         // 0x0c
    const char* prefix;     // 0x10
    const char* suffix;     // 0x18
};

void FUN_140044040(void* dst, const char* text, uint32_t arg);
int FormatBSString(BSString* target, const char* format, ...);
extern "C" const char DAT_142c4bb83[];

// Rebuild the name from its stored prefix/suffix around the supplied text,
// then hand back the resulting string or the empty fallback.
const char* FUN_140150300(BSString* self, const char* text)
{
    const char* fallback = DAT_142c4bb83;
    FUN_140044040(self, fallback, 0);
    FormatBSString(self, "%s%s%s", self->prefix, text, self->suffix);
    return self->value ? self->value : fallback;
}
}   // namespace f4m_140150300

// @f4 0x140150370
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140150370 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_140150370(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140150370
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140150420
namespace f4m_140150420 {
extern void* DAT_142c59048[]; // ??_7TESEnchantableForm@@6B@

class TESEnchantableForm {
public:
    TESEnchantableForm* FUN_140150420();

    void**   vtable;      // 0x00
    void*    enchantment; // 0x08
    uint32_t castingType; // 0x10
};

TESEnchantableForm* TESEnchantableForm::FUN_140150420()
{
    castingType = 3;
    vtable = DAT_142c59048;
    memset(&enchantment, 0, 8);
    return this;
}
}   // namespace f4m_140150420

// @f4 0x140150450
namespace f4m_140150450 {
// Sets an enchantable-form component's data to its defaults: no enchantment, casting type 3, no amount.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class EnchantmentItem;

// src: RTTI (TESEnchantableForm)
class TESEnchantableForm
{
public:
    virtual ~TESEnchantableForm();

    void FUN_140150450();

    EnchantmentItem* formEnchanting;
    uint16_t castingType;
    uint16_t amountOfEnchantment;
};

void TESEnchantableForm::FUN_140150450()
{
    castingType = 3;
    amountOfEnchantment = 0;
    formEnchanting = 0;
}
}   // namespace f4m_140150450

// @f4 0x140150470
namespace f4m_140150470 {
// Does nothing (an empty override or callback).
void FUN_140150470()
{
}
}   // namespace f4m_140150470

// @f4 0x140150480
namespace f4m_140150480 {
class EnchantmentItem : public TESForm
{
};
struct FormOperations
{
    void* baseOperations[57];
    void (*ResolveMissingEnchantment)(TESForm* form);
};
struct PluginFile;
struct EnchantmentSlot
{
    void* vtable;
    union
    {
        uintptr_t serializedFormId;
        EnchantmentItem* enchantment;
    };
};

PluginFile* FUN_140153690(TESForm* form, int32_t index);
void FUN_1401549f0(uint32_t* formId, PluginFile* file);
TESForm* FUN_140152c90(uint32_t formId);
bool FUN_1400736c0(EnchantmentItem* enchantment, TESForm* form);

void FUN_140150480(EnchantmentSlot* slot, TESForm* form)
{
    if (slot->serializedFormId)
    {
        uint32_t formId = static_cast<uint32_t>(slot->serializedFormId);
        if (form)
        {
            PluginFile* file = FUN_140153690(form, -1);
            FUN_1401549f0(&formId, file);
        }
        slot->enchantment = dynamic_cast<EnchantmentItem*>(FUN_140152c90(formId));
        if (!slot->enchantment && form)
        {
            const FormOperations* operations = *reinterpret_cast<const FormOperations* const*>(form);
            operations->ResolveMissingEnchantment(form);
        }
        if (slot->enchantment && form && !FUN_1400736c0(slot->enchantment, form))
            slot->enchantment = 0;
    }
}
}   // namespace f4m_140150480

// @f4 0x140150540
namespace f4m_140150540 {
// Copies the enchantment, its amount and the casting type of another enchantable-form component, when the other
// component is one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class EnchantmentItem;

// src: RTTI (TESEnchantableForm); its slot and fields after CommonLibF4 FormComponents.h.
class TESEnchantableForm : public BaseFormComponent
{
public:
    virtual int GetCastingType() const;   // slot 07

    void FUN_140150540(BaseFormComponent* copy);

    EnchantmentItem* formEnchanting;
    uint16_t castingType;
    uint16_t amountOfEnchantment;
};

void TESEnchantableForm::FUN_140150540(BaseFormComponent* copy)
{
    TESEnchantableForm* form = dynamic_cast<TESEnchantableForm*>(copy);
    if (form)
    {
        formEnchanting = form->formEnchanting;
        amountOfEnchantment = form->amountOfEnchantment;
        castingType = static_cast<uint16_t>(form->GetCastingType());
    }
}
}   // namespace f4m_140150540

// @f4 0x1401505a0
namespace f4m_1401505a0 {
extern "C" void* DAT_1436d61f8;
extern "C" void* DAT_1436cb140;
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void* FUN_140098fd0(void* self);

extern "C" void* FUN_1401505a0(void* self, void* arg)
{
    void* rbx = nullptr;
    void* rax = FUN_142936c62(self, nullptr, &DAT_1436cb140, &DAT_1436d61f8, 0);
    if (rax != nullptr) {
        rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 8);
        if (rbx != nullptr) {
            return rbx;
        }
    }
    if (arg != nullptr) {
        return FUN_140098fd0(arg);
    }
    return rbx;
}
}   // namespace f4m_1401505a0

// @f4 0x140150610
namespace f4m_140150610 {
// addr: 0x140150610
// src: RTTI

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d61f8[];

struct EnchantableFormData_140150610 {
    uint8_t unk00[0x12];
    uint16_t enchantmentId;
};

uint16_t FUN_140099000(void* form);

uint16_t FUN_140150610(void* form, void* fallback)
{
    uint16_t enchantmentId = 0;
    EnchantableFormData_140150610* enchantable =
        (EnchantableFormData_140150610*)__RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436d61f8, 0);
    if (enchantable != 0) {
        enchantmentId = enchantable->enchantmentId;
    }
    if (enchantmentId == 0 && fallback != 0) {
        return FUN_140099000(fallback);
    }
    return enchantmentId;
}
}   // namespace f4m_140150610

// @f4 0x140150690
namespace f4m_140150690 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140150690(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140150690

// @f4 0x140150710
namespace f4m_140150710 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140150710(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140150710

// @f4 0x1401507a0
namespace f4m_1401507a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_1401507a0(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401507a0

// @f4 0x1401507c0
namespace f4m_1401507c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1401507c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401507c0

// @f4 0x1401507f0
namespace f4m_1401507f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401507f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401507f0

// @f4 0x140150840
namespace f4m_140150840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140150840(ManagedObject* const& object)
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
}   // namespace f4m_140150840

// @f4 0x1401508b0
namespace f4m_1401508b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bf38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401508b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bf38;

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
}   // namespace f4m_1401508b0

// @f4 0x140150900
namespace f4m_140150900 {
class TESEnchantableForm {
public:
    uint32_t FUN_140150900() const;
};

uint32_t TESEnchantableForm::FUN_140150900() const
{
    return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const unsigned char*>(this) + 0x10);
}
}   // namespace f4m_140150900

// @f4 0x140150910
namespace f4m_140150910 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int FUN_140150910(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_140150910

// @f4 0x140150920
namespace f4m_140150920 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140150920(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140150920

// @f4 0x140150930
namespace f4m_140150930 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

void FUN_140150930(UnkObject* self, uint16_t value) {
    self->unk12 = value;
}
}   // namespace f4m_140150930

// @f4 0x140150940
namespace f4m_140150940 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void FUN_140150940(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_140150940

// @f4 0x140150950
namespace f4m_140150950 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

void FUN_140150950(UnkObject* self, uint16_t value) {
    self->unk10 = value;
}
}   // namespace f4m_140150950

// @f4 0x140150960
namespace f4m_140150960 {
extern uint32_t DAT_1458d36b0;
extern uint64_t DAT_1458d36a0;

uint64_t FUN_140150960(uint64_t arg1)
{
    const uint32_t value1 = DAT_1458d36b0;
    if (!(static_cast<uint32_t>(static_cast<uint8_t>(arg1)) >= value1)) {
        const uint64_t value2 = DAT_1458d36a0;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg1))) * 8));
        return value3;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140150960

// @f4 0x140150990
namespace f4m_140150990 {
extern uint32_t DAT_1458d36b0;
extern void** DAT_1458d36a0;

uint32_t FUN_140150990(void* object)
{
    uint32_t count = DAT_1458d36b0;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        void** entries = DAT_1458d36a0;
        do
        {
            if (found != -1)
                break;
            if (*entries == object)
                found = (int)index;
            ++index;
            ++entries;
        } while (index < count);
    }
    return found == -1 ? 0xffu : (uint32_t)found;
}
}   // namespace f4m_140150990

// @f4 0x1401509d0
namespace f4m_1401509d0 {
class TESFile;
class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
struct FilePool : BSTArrayHeapAllocator, BSTArrayBase {};
extern FilePool DAT_1458d36a0;

template <class T> class BSStaticArray {
public:
  T *data;
  unsigned size;
};

class TESFileArray : public BSStaticArray<TESFile *> {
  TESFileArray(const BSStaticArray<TESFile *> &arArray, TESFile *apFile) throw();

public:
  static void *operator new(size_t aSize) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
  }
  static void operator delete(void *) throw();

protected:
  const TESFileArray *Add(TESFile *apFile) const;
};

// src: PC_PDB_2019 0x1401509d0
const TESFileArray *TESFileArray::Add(TESFile *apFile) const {
  unsigned count = size;
  unsigned pos = 0;
  while (pos < count && data[pos] != apFile)
    ++pos;
  if (pos != count)
    return this;
  TESFileArray *found = 0;
  TESFileArray **entries = static_cast<TESFileArray **>(DAT_1458d36a0.data);
  for (unsigned i = 0; !found && i < DAT_1458d36a0.size; ++i) {
    TESFileArray *item = entries[i];
    bool same = item->size - 1 == count;
    unsigned j = 0;
    for (; same && j < count; ++j)
      same = item->data[j] == data[j];
    if (same)
      same = item->data[j] == apFile;
    if (same)
      found = item;
  }
  if (!found) {
    found = new TESFileArray(*this, apFile);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&DAT_1458d36a0);
    unsigned index = DAT_1458d36a0.AddUninitialized(allocator, DAT_1458d36a0.capacity, sizeof(found));
    if (index != -1)
      new (static_cast<TESFileArray **>(DAT_1458d36a0.data) + index) TESFileArray *(found);
  }
  return found;
}
}   // namespace f4m_1401509d0

// @f4 0x140150de0
namespace f4m_140150de0 {
// Elements of the source array are game objects carrying a flag at +0x334,
// tested by FUN_140131f50.
struct SourceObject;

// Layout of the input container: pointer array at +0, element count at +8.
struct SourceArray {
    SourceObject** objects;
    uint32_t count;
};

// A temporary array built on the stack while the filtered elements are gathered.
struct TempArray {
    void** data;
    void** cur;
    uint32_t capacity;
};

extern "C" {
bool FUN_140131f50(SourceObject* obj);
void* FUN_140151180(void** items, uint32_t count);
void FUN_141b0ecc0(void*** out, uint64_t byteCount, uint32_t itemSize);
void FUN_141b0ed40(void*** holder);
}

// FUN_140150de0: collects the flagged objects of the input array and returns the
// interned array object for the collected set (or null when nothing qualified).
void* FUN_140150de0(SourceArray* self)
{
    uint32_t n = self->count;
    if (n != 0) {
        TempArray temp;
        FUN_141b0ecc0(&temp.data, (uint64_t)n * 8u, 8u);
        temp.cur = temp.data;
        temp.capacity = n;

        void* result = nullptr;
        uint32_t kept = 0;
        for (uint32_t i = 0; i < self->count; ++i) {
            SourceObject* obj = self->objects[i];
            if (obj != nullptr && FUN_140131f50(obj))
                temp.cur[kept++] = obj;
        }

        if (kept != 0)
            result = FUN_140151180(temp.cur, kept);
        FUN_141b0ed40(&temp.data);
        return result;
    }
    return self;
}
}   // namespace f4m_140150de0

// @f4 0x140150ec0
namespace f4m_140150ec0 {
void FUN_140151180(void* const* item, uint32_t count);

void FUN_140150ec0(void* item)
{
    FUN_140151180(&item, 1);
}
}   // namespace f4m_140150ec0

// @f4 0x140150ef0
namespace f4m_140150ef0 {
// Reasoned: BSTArray-style find: the index of the pointer, or the count when absent.
struct FUN_140150ef0_Array
{
    uint32_t FUN_140150ef0(void* value) const;

    void**   data;  // 0x00
    uint32_t count; // 0x08
};

uint32_t FUN_140150ef0_Array::FUN_140150ef0(void* value) const
{
    uint32_t i = 0;
    for (; i < count; ++i)
    {
        if (data[i] == value)
            break;
    }
    return i;
}
}   // namespace f4m_140150ef0

// @f4 0x140150f20
namespace f4m_140150f20 {
// TESFileArray constructor: copy a file array and optionally append one file.

class TESFile;

template <class T>
class BSStaticArray {
public:
    void SetSize(uint32_t newSize);
    T* data;
    uint32_t size;
};

class TESFileArray : public BSStaticArray<TESFile*> {
};

TESFileArray* FUN_140150f20(TESFileArray* self, BSStaticArray<TESFile*>* source, TESFile* extra)
{
    self->data = 0;
    self->size = 0;
    uint32_t newSize = source->size + (extra ? 1 : -1);
    self->SetSize(newSize);
    uint32_t i = 0;
    for (; i < source->size; ++i) {
        if (i >= newSize)
            break;
        self->data[i] = source->data[i];
    }
    if (extra)
        self->data[i] = extra;
    return self;
}
}   // namespace f4m_140150f20

// @f4 0x140150fc0
namespace f4m_140150fc0 {
extern "C" void FUN_1401518d0(void* self);

struct Cls_140150fc0 {
    void* data;
    uint32_t count;
};

extern "C" Cls_140150fc0* FUN_140150fc0(Cls_140150fc0* self, uint64_t* src, uint32_t count)
{
    self->data = nullptr;
    self->count = count;
    FUN_1401518d0(self);
    if (self->count > 0) {
        uint32_t i = 0;
        do {
            uint64_t* dst = static_cast<uint64_t*>(self->data);
            dst[i] = src[i];
            ++i;
        } while (i < self->count);
    }
    return self;
}
}   // namespace f4m_140150fc0
