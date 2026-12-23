// src/f4staging/f4blk_1402f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1402f80c0
namespace f4m_1402f80c0 {
class DispatchInterface1402f80c0_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1402f7d70(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_1402f80c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1402f80c0_16*>(arg2)->Invoke();
    return FUN_1402f7d70(arg1, arg2, callResult1, 0);
}
}   // namespace f4m_1402f80c0

// @f4 0x1402f8100
namespace f4m_1402f8100 {
struct Arg1;

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x28];
	Member28_Arg1 k28;
};

unsigned __int64 FUN_140d06470(void*);
void FUN_1402f7f00(unsigned __int64, Arg1*, unsigned __int64);

void FUN_1402f8100(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned __int64 r0 = FUN_140d06470(&apArg1->k28);
	FUN_1402f7f00(auiArg0, apArg1, r0);
}
}   // namespace f4m_1402f8100

// @f4 0x1402f8150
namespace f4m_1402f8150 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402f8150(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f8150

// @f4 0x1402f81d0
namespace f4m_1402f81d0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402f81d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f81d0

// @f4 0x1402f8260
namespace f4m_1402f8260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402f8260(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402f8260

// @f4 0x1402f82b0
namespace f4m_1402f82b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402f82b0(ManagedObject* const& object)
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
}   // namespace f4m_1402f82b0

// @f4 0x1402f8330
namespace f4m_1402f8330 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402f8330(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402f8330

// @f4 0x1402f8350
namespace f4m_1402f8350 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402f8350(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402f8350

// @f4 0x1402f83c0
namespace f4m_1402f83c0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1402f83c0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1402f83c0() throw() {}
};

class TESForm_FUN_140151e30
{
public:
    TESForm_FUN_140151e30() throw();
    virtual ~TESForm_FUN_140151e30();

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void FUN_140152130(void* form) throw();

class BGSOutfit : public TESForm_FUN_140151e30
{
public:
    BGSOutfit();
    virtual ~BGSOutfit();

    BSTArray_1402f83c0<void*> items;    // 0x20
};

BGSOutfit::BGSOutfit()
{
    FUN_140152130(this);
    formType = 0x80;
}
}   // namespace f4m_1402f83c0

// @f4 0x1402f89c0
namespace f4m_1402f89c0 {
struct EightByteArrayStorage {
    uint64_t* data;
    uint32_t capacity;
};
struct EightByteArray : EightByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    EightByteArray* array;
};
extern "C" const void* const DAT_142c4a948[];
extern "C" bool FUN_141b10f40(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void FUN_1402f89c0(EightByteArray* array, uint32_t additional)
{
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        HeapAllocatorView allocator = { DAT_142c4a948, array };
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, sizeof(uint64_t));
    }
}
}   // namespace f4m_1402f89c0

// @f4 0x1402f8a10
namespace f4m_1402f8a10 {
class TESForm;
class BGSOutfit;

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
ConcreteFormFactory<BGSOutfit, 128>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(128, this);
}
}   // namespace f4m_1402f8a10

// @f4 0x1402f8a80
namespace f4m_1402f8a80 {
class TESForm;
class BGSOutfit;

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
ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory()
{
    FUN_140151c30(128);
    FUN_140151af0(this);
}
}   // namespace f4m_1402f8a80

// @f4 0x1402f8ae0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402f8ae0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSOutfit;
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

ConcreteFormFactory<BGSOutfit, 128>* FUN_1402f8ae0(ConcreteFormFactory<BGSOutfit, 128>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402f8ae0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f8b50
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402f8b50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSOutfit;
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

ConcreteFormFactory<BGSOutfit, 128>* FUN_1402f8b50(ConcreteFormFactory<BGSOutfit, 128>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402f8b50
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f8bc0
namespace f4m_1402f8bc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402f8410(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402f8bc0(void* object, uint32_t flags)
{
    FUN_1402f8410(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402f8bc0

// @f4 0x1402f8c20
namespace f4m_1402f8c20 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_1402f8c20(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1402f8c20

// @f4 0x1402f8c80
namespace f4m_1402f8c80 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1402f8c80 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1402f8c80() throw() {}
};

class TESForm_FUN_140151e30
{
public:
    TESForm_FUN_140151e30() throw();
    virtual ~TESForm_FUN_140151e30();

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void FUN_140152130(void* form) throw();

class BGSOutfit : public TESForm_FUN_140151e30
{
public:
    BGSOutfit() throw()
    {
        FUN_140152130(this);
        formType = 0x80;
    }
    virtual ~BGSOutfit();

    BSTArray_1402f8c80<void*> items;    // 0x20
};

BGSOutfit* FUN_1402f8c80()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x38, 0, false);
    return memory ? new (memory) BGSOutfit() : 0;
}
}   // namespace f4m_1402f8c80

// @f4 0x1402f8d10
namespace f4m_1402f8d10 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSOutfit factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSOutfitFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x80);
}
}   // namespace f4m_1402f8d10

// @f4 0x1402f8d20
namespace f4m_1402f8d20 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402f8d20(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f8d20

// @f4 0x1402f8d30
namespace f4m_1402f8d30 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSOutfit factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSOutfitFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_1402f8d30

// @f4 0x1402f8d40
namespace f4m_1402f8d40 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402f8d40(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f8d40

// @f4 0x1402f8d50
namespace f4m_1402f8d50 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSOutfit factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSOutfitFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x53);
}
}   // namespace f4m_1402f8d50

// @f4 0x1402f8d60
namespace f4m_1402f8d60 {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int FUN_1402f8d60(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1402f8d60

// @f4 0x1402f8d70
namespace f4m_1402f8d70 {
struct TESForm;  // TESForm
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void TESFormPtrArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, sizeof(TESForm*));
}
}   // namespace f4m_1402f8d70

// @f4 0x1402f8e10
namespace f4m_1402f8e10 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char uiValue;
};
extern void* DAT_142c72268[];
void FUN_140151e30(Object* apThis);

Object* FUN_1402f8e10(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable = DAT_142c72268;
	apThis->uiValue = 0x8b;
	return apThis;
}
}   // namespace f4m_1402f8e10
