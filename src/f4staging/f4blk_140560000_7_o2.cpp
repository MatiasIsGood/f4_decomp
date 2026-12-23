// src/f4staging/f4blk_140560000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140567100
namespace f4m_140567100 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140567100(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140567100

// @f4 0x140567140
namespace f4m_140567140 {
class TESForm;
class BGSHeadPart;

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
ConcreteFormFactory<BGSHeadPart, 15>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(15, this);
}
}   // namespace f4m_140567140

// @f4 0x140567170
namespace f4m_140567170 {
// Registers a form factory in the game's factory table.  src: FUN_140151bd0 in the executable
void FUN_140151bd0(unsigned char index, void* factory);

// src: RTTI (class BGSHeadPart)
class BGSHeadPart {};

// src: RTTI (vftable of ConcreteFormFactory<BGSHeadPart, 15>)
template <class T, int FormType>
class ConcreteFormFactory {
public:
    virtual T* DoCreate();
    ConcreteFormFactory(const char* name);

    const char* name;
};

template <class T, int FormType>
ConcreteFormFactory<T, FormType>::ConcreteFormFactory(const char* aName) : name(aName) {
    FUN_140151bd0(FormType, this);
}

// src: RTTI (vftable of ConcreteObjectFormFactory<BGSHeadPart, 15, 52, 5>)
template <class T, int FormType, int ObjectType, int ObjectCategory>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FormType> {
public:
    ConcreteObjectFormFactory(const char* name);
};

template <class T, int FormType, int ObjectType, int ObjectCategory>
ConcreteObjectFormFactory<T, FormType, ObjectType, ObjectCategory>::ConcreteObjectFormFactory(const char* aName)
    : ConcreteFormFactory<T, FormType>(aName) {}

template class ConcreteObjectFormFactory<BGSHeadPart, 15, 52, 5>;
}   // namespace f4m_140567170

// @f4 0x1405671b0
namespace f4m_1405671b0 {
extern char DAT_142cb47f8;

struct VtableObject {
    void* vtable;
};

void FUN_14015fd20(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1405671b0(VtableObject* object)
{
    FUN_14015fd20(object);
    object->vtable = &DAT_142cb47f8;
    return object;
}
}   // namespace f4m_1405671b0

// @f4 0x1405671e0
namespace f4m_1405671e0 {
struct BGSHeadPart;  // BGSHeadPart
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>
struct BGSHeadPartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405671e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSHeadPartPtrArray::FUN_1405671e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405671e0

// @f4 0x140567220
namespace f4m_140567220 {
class TESForm;
class BGSHeadPart;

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
ConcreteFormFactory<BGSHeadPart, 15>::~ConcreteFormFactory()
{
    FUN_140151c30(15);
    FUN_140151af0(this);
}
}   // namespace f4m_140567220

// @f4 0x140567350
namespace f4m_140567350 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSHeadPart (form type 0xf).
struct BGSHeadPartFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb4b68; // ConcreteFormFactory<BGSHeadPart, 15> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSHeadPartFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSHeadPart, 15, 52, 5> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSHeadPartFormFactory* ConcreteObjectFormFactory_BGSHeadPart_ScalarDeletingDestructor(BGSHeadPartFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb4b68;
    FUN_140151c30(0xf);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_140567350

// @f4 0x1405673c0
namespace f4m_1405673c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140566190(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405673c0(void* object, uint32_t flags)
{
    FUN_140566190(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405673c0

// @f4 0x140567420
namespace f4m_140567420 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14015fd60(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140567420(void* object, uint32_t flags)
{
    FUN_14015fd60(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140567420

// @f4 0x140567480
namespace f4m_140567480 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140567480(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140567480

// @f4 0x1405674e0
namespace f4m_1405674e0 {
struct BGSHeadPart;  // BGSHeadPart

// BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>
struct BGSHeadPartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSHeadPartPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSHeadPart*));
}
}   // namespace f4m_1405674e0

// @f4 0x140567520
namespace f4m_140567520 {
struct BGSHeadPart;  // BGSHeadPart

// BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>
struct BGSHeadPartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSHeadPartPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140567520

// @f4 0x140567560
namespace f4m_140567560 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

class TESForm;

// BGSHeadPart: a form class (0x178 bytes).
class BGSHeadPart {
public:
    // BGSHeadPart::BGSHeadPart  // src: modding community (Buffout 4 PDB)
    TESForm* FUN_1405660a0();
};

// ConcreteFormFactory<BGSHeadPart, 15>: makes the forms of type 15.
class BGSHeadPartFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new BGSHeadPart.
TESForm* BGSHeadPartFormFactory::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x178, 0, false);  // sizeof(BGSHeadPart)
    if (memory) {
        return static_cast<BGSHeadPart*>(memory)->FUN_1405660a0();
    }
    return nullptr;
}
}   // namespace f4m_140567560

// @f4 0x1405675c0
namespace f4m_1405675c0 {
extern const char *FUN_141b41fe0(const void *string);
extern const char DAT_142c4bb83[];
// src: RTTI for BGSHeadPart, reasoned optional fixed-string name with an empty
// default.
const char *GetHeadPartName(const void *part) {
  const void *name = static_cast<const uint8_t *>(part) + 0x170;
  if (FUN_141b41fe0(name))
    return FUN_141b41fe0(name);
  return DAT_142c4bb83;
}
}   // namespace f4m_1405675c0

// @f4 0x140567600
namespace f4m_140567600 {
struct Object;

struct Object
{
    uint8_t pad0[0x170];
    unsigned char m8; // +0x8
};

void FUN_141b42170(void*);

void FUN_140567600(Object* apArg1)
{
    FUN_141b42170(&apArg1->m8);
}
}   // namespace f4m_140567600

// @f4 0x140567610
namespace f4m_140567610 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSHeadPart;

const ENUM_FORM_ID kHDPT = static_cast<ENUM_FORM_ID>(0x0F);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSHeadPart, kHDPT>*)
{
    return kHDPT;
}
}   // namespace f4m_140567610

// @f4 0x140567620
namespace f4m_140567620 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140567620(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140567620

// @f4 0x140567630
namespace f4m_140567630 {
int64_t FUN_140567630(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140567630

// @f4 0x140567640
namespace f4m_140567640 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSHeadPart;

const OBJECT_CATEGORY_TYPE kBGSHeadPartObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSHeadPart, static_cast<ENUM_FORM_ID>(0x0F),
    static_cast<OBJECT_TYPE>(52), kBGSHeadPartObjectCategory> BGSHeadPartObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSHeadPartObjectFactory*)
{
    return kBGSHeadPartObjectCategory;
}
}   // namespace f4m_140567640

// @f4 0x140567650
namespace f4m_140567650 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140567650(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140567650

// @f4 0x140567660
namespace f4m_140567660 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSHeadPart;

const OBJECT_TYPE kBGSHeadPartObjectType = static_cast<OBJECT_TYPE>(52);
typedef ConcreteObjectFormFactory<
    BGSHeadPart, static_cast<ENUM_FORM_ID>(0x0F),
    kBGSHeadPartObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSHeadPartObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSHeadPartObjectFactory*)
{
    return kBGSHeadPartObjectType;
}
}   // namespace f4m_140567660

// @f4 0x140567670
namespace f4m_140567670 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140567670(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140567670

// @f4 0x1405676e0
namespace f4m_1405676e0 {
uint64_t FUN_141b10e10(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

uint64_t FUN_1405676e0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    const uint64_t callResult1 = FUN_141b10e10((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 8);
    return callResult1;
}
}   // namespace f4m_1405676e0

// @f4 0x140567720
namespace f4m_140567720 {
struct BGSHeadPart;  // BGSHeadPart

// BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>
struct BGSHeadPartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSHeadPartPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSHeadPart*));
}
}   // namespace f4m_140567720

// @f4 0x140567790
namespace f4m_140567790 {
void FUN_140567790(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140567790

// @f4 0x1405677f0
namespace f4m_1405677f0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1405677f0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1405677f0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1405677f0

// @f4 0x140567890
namespace f4m_140567890 {
struct BGSHeadPart;  // BGSHeadPart
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>
struct BGSHeadPartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSHeadPartPtrArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, sizeof(BGSHeadPart*));
}
}   // namespace f4m_140567890

// @f4 0x1405678e0
namespace f4m_1405678e0 {
// Sets a head part's editor ID: the string takes the text from the string pool.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; fields after CommonLibF4 BGSHeadPart.h and BSFixedString.h.
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);   // src: the shared symbol map

    const char* _data;
};

// src: RTTI (BGSHeadPart)
class BGSHeadPart
{
public:
    virtual ~BGSHeadPart();
    bool FUN_1405678e0(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x168];
    BSFixedString formEditorID;
};

bool BGSHeadPart::FUN_1405678e0(const char* editorID)
{
    formEditorID = editorID;
    return true;
}
}   // namespace f4m_1405678e0

// @f4 0x140567900
namespace f4m_140567900 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140567900 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140567900(PointerArray_140567900* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140567900

// @f4 0x140567a00
namespace f4m_140567a00 {
uint64_t FUN_140324310();
uint64_t FUN_140140f00(uint64_t);
uint64_t FUN_14015fd20(uint64_t);
uint64_t FUN_14013fe50(uint64_t);

extern unsigned char DAT_142cb4c78[];
extern unsigned char DAT_142cb4fb8[];
extern unsigned char DAT_142cb5000[];
extern unsigned char DAT_142cb5028[];
extern unsigned char DAT_142cb5088[];

uint64_t FUN_140567a00(uint64_t arg1)
{
    FUN_140324310();
    FUN_140140f00(arg1 + 0x68);
    FUN_14015fd20(arg1 + 0x88);
    FUN_14013fe50(arg1 + 0xb8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x31;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb4c78);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142cb4fb8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x70) = reinterpret_cast<uintptr_t>(DAT_142cb5000);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = reinterpret_cast<uintptr_t>(DAT_142cb5028);
    *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = reinterpret_cast<uintptr_t>(DAT_142cb5088);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0xe0) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_140567a00

// @f4 0x140567ab0
namespace f4m_140567ab0 {
uint64_t FUN_14013fe80(uint64_t);
uint64_t FUN_14015fd60(uint64_t);
uint64_t FUN_140140f30(uint64_t);
uint64_t FUN_140324400(uint64_t);

extern unsigned char DAT_142cb4c78[];
extern unsigned char DAT_142cb4fb8[];
extern unsigned char DAT_142cb5000[];
extern unsigned char DAT_142cb5028[];
extern unsigned char DAT_142cb5088[];

uint64_t FUN_140567ab0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0xb8) - 0xb8) = reinterpret_cast<uintptr_t>(DAT_142cb4c78);
    *reinterpret_cast<uint64_t*>((arg1 + 0xb8) - 0x50) = reinterpret_cast<uintptr_t>(DAT_142cb4fb8);
    *reinterpret_cast<uint64_t*>((arg1 + 0xb8) - 0x48) = reinterpret_cast<uintptr_t>(DAT_142cb5000);
    *reinterpret_cast<uint64_t*>((arg1 + 0xb8) - 0x30) = reinterpret_cast<uintptr_t>(DAT_142cb5028);
    *reinterpret_cast<uint64_t*>((arg1 + 0xb8)) = reinterpret_cast<uintptr_t>(DAT_142cb5088);
    FUN_14013fe80((arg1 + 0xb8));
    FUN_14015fd60(arg1 + 0x88);
    FUN_140140f30(arg1 + 0x68);
    return FUN_140324400(arg1);
}
}   // namespace f4m_140567ab0

// @f4 0x140567ee0
namespace f4m_140567ee0 {
struct TESForm;

struct ModelNode
{
    void** vtable;
};

union KeywordSlot
{
    uint32_t formID;
    TESForm* form;
};

struct BGSIdleMarker
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags10;
    uint32_t unk14;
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
    ModelNode node88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    KeywordSlot keyword1;
    KeywordSlot keyword2;

    void FUN_140567ee0();
};

extern bool DAT_14378f110;
extern void* DAT_1436cb140;   // RTTI type descriptor of TESForm (src: RTTI)
extern void* DAT_1436cdf48;   // RTTI type descriptor of BGSKeyword (src: RTTI)

int FUN_141b42170(void* object);
void* FUN_140153690(BGSIdleMarker* self, int32_t value);
void FUN_1401549f0(uint32_t* formID, void* handle);
TESForm* FUN_140152c90(uint32_t formID);
void FUN_140153d70(BGSIdleMarker* self, bool value);

// Runtime helper of the cast operator: object, base offset, source and target type descriptors, is-reference.
extern "C" void* FUN_142936c62(void* object, int32_t baseOffset, void* sourceType, void* targetType, int32_t isReference);

void BGSIdleMarker::FUN_140567ee0()
{
    uint8_t flags = (uint8_t)(this->flags10 >> 3);
    if (flags & 1)
        return;

    if (DAT_14378f110)
    {
        if (!FUN_141b42170(&this->unk90))
            ((void (*)(ModelNode*, const char*))this->node88.vtable[8])(&this->node88, "marker_idle.nif");
    }

    uint32_t formID = this->keyword1.formID;
    if (formID)
    {
        FUN_1401549f0(&formID, FUN_140153690(this, -1));
        this->keyword1.form = (TESForm*)FUN_142936c62(FUN_140152c90(formID), 0, &DAT_1436cb140, &DAT_1436cdf48, 0);
    }

    formID = this->keyword2.formID;
    if (formID)
    {
        FUN_1401549f0(&formID, FUN_140153690(this, -1));
        this->keyword2.form = (TESForm*)FUN_142936c62(FUN_140152c90(formID), 0, &DAT_1436cb140, &DAT_1436cdf48, 0);
    }

    FUN_140153d70(this, true);
}
}   // namespace f4m_140567ee0

// @f4 0x140567ff0
namespace f4m_140567ff0 {
class BSFixedString;
class MemoryManager;
void FUN_140567ff0(uint8_t *self,uint8_t *a1,uint8_t *a2);
class BSFixedString {
public:
    unsigned int QLength() const;
};
class MemoryManager {
    friend void FUN_140567ff0(uint8_t *self,uint8_t *a1,uint8_t *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern char DAT_14378f110;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1403252b0(uint8_t *, uint8_t *, uint8_t *, uint8_t *, char *, float);

uint64_t FUN_141b41ca0(uint8_t *);
uint64_t FUN_141b41d40(uint8_t *, char *);
void FUN_141b41e60(uint8_t *);

uint8_t FUN_141b97820(uint64_t, uint64_t);
uint64_t FUN_1427d04c0(uint8_t *);

inline uint32_t decref_17(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v2 + 8))(v2);
    }
    return count;
}

void FUN_140567ff0(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    int64_t *v1;
    int64_t *v2;
    uint64_t v3;
    uint32_t v4;
    char *v5;
    uint8_t *v6;
    uint8_t *this_00;
    int64_t *v7;
    uint64_t v8;
    uint64_t home_20;
    uint8_t s28[16];

    v2 = *(int64_t **)a2;
    v7 = (int64_t *)0x0;
    if (v2 != (int64_t *)0x0) {
        *(uint64_t *)a2 = 0;
        v1 = v2 + 1;
        decref_17(v1, v2);
    }
    if (DAT_14378f110 != '\0') {
        v4 = ((BSFixedString *)((uint8_t *)(self + 0x90)))->QLength();
        if (v4 != 0) {
            v5 = (char *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)(self + 0x88) + 0x38))(self + 0x88);
        }
        else {
            v5 = "marker_idle.nif";
        }
        v6 = (uint8_t *)FUN_141b41ca0((uint8_t *)(&home_20));
        FUN_1403252b0((uint8_t *)self,(uint8_t *)0x0,a2,v6,v5,1.0f);
        v6 = (uint8_t *)(&home_20);
    }
    else {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x1c0, 0x10, true)));
        if (this_00 != (uint8_t *)0x0) {
            v7 = (int64_t *)FUN_1427d04c0(this_00);
        }
        v2 = *(int64_t **)a2;
        if (v2 != v7) {
            if (v7 != (int64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v7 + 1));
            }
            *(int64_t **)a2 = v7;
            if (v2 != (int64_t *)0x0) {
                v7 = v2 + 1;
                if (_InterlockedDecrement((long *)&*(int *)v7) == 0) {
                    (*(void (**)(int64_t *))(*v2 + 8))(v2);
                }
            }
        }
        v3 = *(uint64_t *)a2;
        v5 = (char *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)self + 0x1d0))(self);
        v8 = FUN_141b41d40(s28,v5);
        FUN_141b97820(v3,v8);
        v6 = s28;
    }
    FUN_141b41e60(v6);
    return;
}
}   // namespace f4m_140567ff0
