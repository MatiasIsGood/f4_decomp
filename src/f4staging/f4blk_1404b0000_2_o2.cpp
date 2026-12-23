// src/f4staging/f4blk_1404b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1404b2040
namespace f4m_1404b2040 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404b2040(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404b2040

// @f4 0x1404b20d0
namespace f4m_1404b20d0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404b20d0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404b20d0

// @f4 0x1404b20f0
namespace f4m_1404b20f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404b20f0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404b20f0

// @f4 0x1404b2120
namespace f4m_1404b2120 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_1404b2120(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1404b2120

// @f4 0x1404b2190
namespace f4m_1404b2190 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_1404b2190(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1404b2190

// @f4 0x1404b22d0
namespace f4m_1404b22d0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1404b26e0(void* context, void* item);

void FUN_1404b22d0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1404b26e0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1404b22d0

// @f4 0x1404b2350
namespace f4m_1404b2350 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1404b2350(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1404b2350

// @f4 0x1404b2370
namespace f4m_1404b2370 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1404b2370(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1404b2370

// @f4 0x1404b2390
namespace f4m_1404b2390 {
class TESForm_FUN_140151e30;
class BGSMaterialObject;

void FUN_140151bd0(uint8_t type, void* factory);

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    ConcreteFormFactory(void* owner);
    virtual TESForm_FUN_140151e30* Create();

    void* owner;   // 0x08
};

template <>
ConcreteFormFactory<BGSMaterialObject, 0x82>::ConcreteFormFactory(void* owner)
{
    this->owner = owner;
    FUN_140151bd0(0x82, this);
}
}   // namespace f4m_1404b2390

// @f4 0x1404b2440
namespace f4m_1404b2440 {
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
class BSTArray_1404b2440 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1404b2440() throw() {}
};

struct Params_1404b2440
{
    Params_1404b2440() : f08(0.4f), f0c(0.4f), f10(512.0f), f14(512.0f), f18(0.0f), f1c(0), f20(-1.0f), f24(1.0f), f28(0.0f) {}
    float f08, f0c, f10, f14, f18;
    uint32_t f1c;
    float f20, f24, f28;
};

struct Tail_1404b2440
{
    Tail_1404b2440() : f2c(0), f30(0), f34(0) {}
    uint32_t f2c, f30, f34;
};

class BSMaterialObject
{
public:
    BSMaterialObject();
    virtual ~BSMaterialObject();

    Params_1404b2440 params;            // 0x08
    Tail_1404b2440 tail;                // 0x2c
    BSTArray_1404b2440<void*> array;    // 0x38
};

BSMaterialObject::BSMaterialObject()
{
}
}   // namespace f4m_1404b2440

// @f4 0x1404b2500
namespace f4m_1404b2500 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct BufferEntry
{
    void* data;
    uint32_t length;
    uint32_t capacity;

    void Release()
    {
        void* memory = data;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
};

struct BufferArrayStorage
{
    BufferEntry* entries;
    uint32_t capacity;
};

struct BufferArray
{
    BufferArrayStorage storage;
    uint32_t count;
};

void FUN_141b111f0(BufferArrayStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(BufferArrayStorage* storage);

void FUN_1404b2500(BufferArray* array)
{
    BufferEntry* entry = array->storage.entries;
    if (entry)
    {
        if (array->count)
        {
            size_t remaining = array->count;
            do
            {
                entry->Release();
                ++entry;
            } while (--remaining);
        }
        FUN_141b111f0(&array->storage);
        array->count = 0;
    }
    FUN_141b10fc0(&array->count);
    return FUN_141b11250(&array->storage);
}
}   // namespace f4m_1404b2500

// @f4 0x1404b25a0
namespace f4m_1404b25a0 {
struct RefBase_1404b25a0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1404b25a0 { RefBase_1404b25a0* obj; };

struct ScrapArr_1404b25a0 {
    Elem_1404b25a0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1404b25a0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1404b25a0::FUN_1404b25a0() {
    Elem_1404b25a0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1404b25a0

// @f4 0x1404b2610
namespace f4m_1404b2610 {
class TESForm;
class BGSMaterialObject;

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
ConcreteFormFactory<BGSMaterialObject, 130>::~ConcreteFormFactory()
{
    FUN_140151c30(130);
    FUN_140151af0(this);
}
}   // namespace f4m_1404b2610

// @f4 0x1404b2690
namespace f4m_1404b2690 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1404b2690(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1404b2690

// @f4 0x1404b26e0
namespace f4m_1404b26e0 {
// addr: 0x1404b26e0
// src: PC_PDB_2019 0x1404b26e0
// src: public symbol name BGSMaterialObject::PropertyFreeFunc::operator()

// The reference-counted base of every engine object. The second vtable slot
// frees the object once its last reference is gone.
class NiRefObject_1404b26e0
{
public:
    virtual void Unused();     // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1

    long refCount;             // 0x08

    void DecRefCount()
    {
        long newCount = _InterlockedDecrement(&refCount);
        if (newCount == 0)
            DeleteThis();
    }
};

// A pointer that keeps its target alive and releases it when the pointer dies.
class NiPointer_1404b26e0
{
public:
    ~NiPointer_1404b26e0()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiRefObject_1404b26e0* m_pObject; // 0x00
};

// The engine's dynamic array of property pointers: the heap block first, then the element count.
class PropertyArray_1404b26e0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    __forceinline void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        NiPointer_1404b26e0* item = static_cast<NiPointer_1404b26e0*>(this->data) + aiStartIndex;
        if (aiCount == 0)
            return;
        size_t remaining = aiCount;
        do
        {
            item->~NiPointer_1404b26e0();
            ++item;
        } while (--remaining);
    }

    __forceinline void clear()
    {
        if (this->data)
        {
            DestructItems(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }
};

class TESForm_1404b26e0
{
public:
    void* m_vtable;               // +0x00
    uint64_t m_sourceFiles;       // +0x08
    uint32_t m_iFormFlags;        // +0x10
    uint32_t m_iFormID;           // +0x14
    uint16_t m_sInGameFormFlags;  // +0x18
    uint8_t m_cFormType;          // +0x1A
    uint8_t m_unk1B;              // +0x1B
    uint32_t m_unk1C;             // +0x1C
};

class BGSMaterialObject_1404b26e0 : public TESForm_1404b26e0
{
public:
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58;
    uint64_t m_unk60, m_unk68, m_unk70, m_unk78;
    uint64_t m_unk80;
    PropertyArray_1404b26e0 m_properties;  // +0x88
};

// Frees the material properties of every material object form; always continues.
struct PropertyFreeFunc_1404b26e0
{
    int FUN_1404b26e0(TESForm_1404b26e0* apForm);
};

int PropertyFreeFunc_1404b26e0::FUN_1404b26e0(TESForm_1404b26e0* apForm)
{
    if (apForm && apForm->m_cFormType == 0x82)
    {
        BGSMaterialObject_1404b26e0* pObject = static_cast<BGSMaterialObject_1404b26e0*>(apForm);
        pObject->m_properties.clear();
    }

    return 1;
}
}   // namespace f4m_1404b26e0

// @f4 0x1404b2780
namespace f4m_1404b2780 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSMaterialObject (form type 0x82).
struct BGSMaterialObjectFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c90168; // ConcreteFormFactory<BGSMaterialObject, 130> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSMaterialObjectFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMaterialObject,130> (scalar deleting destructor)
BGSMaterialObjectFormFactory* BGSMaterialObjectFormFactory_DeletingDestructor(BGSMaterialObjectFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c90168;
    FUN_140151c30(0x82);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404b2780

// @f4 0x1404b27f0
namespace f4m_1404b27f0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c90168[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMaterialObject; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMaterialObject(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c90168;
    FUN_140151c30(130);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404b27f0

// @f4 0x1404b2860
namespace f4m_1404b2860 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1404b2860(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1404b2860

// @f4 0x1404b28d0
namespace f4m_1404b28d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404b1720(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404b28d0(void* object, uint32_t flags)
{
    FUN_1404b1720(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b28d0

// @f4 0x1404b2930
namespace f4m_1404b2930 {
// BSMaterialObject::`scalar deleting destructor'  // src: PDB 1.10.155
// Tears the object down and, when asked to, frees it through the memory manager.

class BSMaterialObject;

extern unsigned char DAT_1438cc980[];  // memory manager initialization buffer
extern unsigned DAT_1438cce00;         // memory manager initialization fence

void FUN_142841930(BSMaterialObject* obj);  // ~BSMaterialObject
void FUN_141b0f2e0(void* buffer, const void* memory, bool aligned);  // MemoryManager::Deallocate
void FUN_141b0f450(void* buffer, unsigned* fence);                   // MemoryManager::UpdateInitState

BSMaterialObject* FUN_1404b2930(BSMaterialObject* self, int flags)
{
    FUN_142841930(self);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1404b2930

// @f4 0x1404b2990
namespace f4m_1404b2990 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

struct ReleasedObject_1404b2990
{
    void* unk00;                     
};

ReleasedObject_1404b2990* FUN_1404b2990(ReleasedObject_1404b2990* object, int flags)
{
    void* block = object->unk00;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_1404b2990

// @f4 0x1404b2a20
namespace f4m_1404b2a20 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1404b2a20(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1404b2a20

// @f4 0x1404b2a90
namespace f4m_1404b2a90 {
// NiProperty base class  // src: PDB 1.10.155
struct NiProperty {
    char pad_0[8];
    volatile long m_uiRefCount;
};

// NiPointer<NiProperty>  // src: PDB 1.10.155
struct NiPointer_NiProperty {
    NiProperty* m_pObject;
};

// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PropArray
{
    NiPointer_NiProperty* pBuffer; // +0x00
    uint32_t iAllocSize;           // +0x08
    uint32_t pad;                  // +0x0c
    BSTArrayBase base;             // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    PropArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t FUN_141b10d80(BSTArrayBase* base, HeapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t __fastcall FUN_1404b2a90(PropArray* array, const NiPointer_NiProperty* value)
{
    HeapAllocatorFunctor functor;
    functor.vftable = (const void*)DAT_142c4a948;
    functor.owner = array;
    uint32_t index = FUN_141b10d80(&array->base, &functor, array->iAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        NiPointer_NiProperty* element = &array->pBuffer[index];
        if (element != nullptr)
        {
            element->m_pObject = value->m_pObject;
            NiProperty* obj = value->m_pObject;
            if (obj != nullptr)
            {
                _InterlockedIncrement(&obj->m_uiRefCount);
            }
            element->m_pObject = obj;
        }
    }
    return index;
}
}   // namespace f4m_1404b2a90

// @f4 0x1404b2b00
namespace f4m_1404b2b00 {
struct BGSMaterialObject_FILE_DATA;  // BGSMaterialObject::FILE_DATA

// BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator>
struct BGSMaterialObject_FILE_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMaterialObject_FILE_DATAArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSMaterialObject::FILE_DATA) */);
}
}   // namespace f4m_1404b2b00

// @f4 0x1404b2b40
namespace f4m_1404b2b40 {
struct NiPointerNiProperty;  // NiPointer<NiProperty>

// BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>
struct NiPointerNiPropertyArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiPropertyArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiProperty>) */);
}
}   // namespace f4m_1404b2b40

// @f4 0x1404b2b80
namespace f4m_1404b2b80 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_1404b2b80(int64_t *argument1,char argument2)

{
  uint64_t value1;
  uint64_t *value2;
  uint64_t value3;
  
  value2 = (uint64_t *)*argument1;
  if (value2 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value2;
        if (DAT_1438cce00 != 2) {
          FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
        value2 = value2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1404b2b80

// @f4 0x1404b2c20
namespace f4m_1404b2c20 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiProperty : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>
struct NiPointerNiPropertyArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: releases every item; frees the block too when freeMemory is set.
void NiPointerNiPropertyArray::Clear(bool freeMemory)
{
    if (data) {
        NiPointer<NiProperty>* items = (NiPointer<NiProperty>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<NiProperty>();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1404b2c20

// @f4 0x1404b2ca0
namespace f4m_1404b2ca0 {
struct MemoryManager;
struct BGSMaterialObject;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BGSMaterialObject* FUN_1404b16a0(void* memory);

BGSMaterialObject* FUN_1404b2ca0()
{
    const size_t materialObjectSize = 0xb8;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, materialObjectSize, 0, false);
    return memory ? FUN_1404b16a0(memory) : 0;
}
}   // namespace f4m_1404b2ca0

// @f4 0x1404b2cf0
namespace f4m_1404b2cf0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);

struct Slot16_1404b2cf0
{
    void* unk00;
    void* unk08;
};

struct SlotArrayOwner_1404b2cf0
{
    Slot16_1404b2cf0* slots;
};

void FUN_1404b2cf0(SlotArrayOwner_1404b2cf0* owner, uint32_t index, uint32_t count)
{
    Slot16_1404b2cf0* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        void* block = slot->unk00;

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        ++slot;
    }
}
}   // namespace f4m_1404b2cf0

// @f4 0x1404b2d60
namespace f4m_1404b2d60 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1404b2d60(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1404b2d60

// @f4 0x1404b2dc0
namespace f4m_1404b2dc0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMaterialObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMaterialObjectFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x82);
}
}   // namespace f4m_1404b2dc0

// @f4 0x1404b2dd0
namespace f4m_1404b2dd0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404b2dd0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b2dd0

// @f4 0x1404b2de0
namespace f4m_1404b2de0 {
// FUN_1404b2de0: returns entry a_index of the pointer array whose data is at +0x360.
// src: reasoned (name unknown)
struct Object_1404b2de0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    void**   data;  // 360

    void* FUN_1404b2de0(uint32_t a_index);
};

void* Object_1404b2de0::FUN_1404b2de0(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_1404b2de0

// @f4 0x1404b2df0
namespace f4m_1404b2df0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMaterialObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMaterialObjectFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404b2df0

// @f4 0x1404b2e00
namespace f4m_1404b2e00 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404b2e00(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b2e00

// @f4 0x1404b2e10
namespace f4m_1404b2e10 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSMaterialObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSMaterialObjectFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x55);
}
}   // namespace f4m_1404b2e10

// @f4 0x1404b2e20
namespace f4m_1404b2e20 {
uintptr_t FUN_1404b2e20(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_1404b2e20

// @f4 0x1404b2e30
namespace f4m_1404b2e30 {
extern "C" void FUN_140151e30(void* self);
extern "C" void FUN_14015fd20(void* self);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void* DAT_142c90218;
extern "C" uint32_t DAT_143848c20;
extern "C" uint32_t DAT_143848c24;
extern "C" uint32_t DAT_143848c28;

struct BGSMaterialType_1404b2e30 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    uint64_t unk20;
    uint8_t unk28[0x28];
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60[0x8];
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
};

extern "C" BGSMaterialType_1404b2e30* FUN_1404b2e30(BGSMaterialType_1404b2e30* self)
{
    FUN_140151e30(self);
    self->vtable = &DAT_142c90218;
    FUN_14015fd20(&self->unk20);
    self->unk50 = 0;
    self->unk58 = 0;
    FUN_141b41ca0(&self->unk60);
    self->unk68 = 0;
    self->unk6c = DAT_143848c20;
    self->unk70 = DAT_143848c24;
    self->unk74 = DAT_143848c28;
    self->unk78 = 0x3f800000U;
    self->unk7c = 0;
    self->unk1a = 0x66;
    return self;
}
}   // namespace f4m_1404b2e30
