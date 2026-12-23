// src/f4staging/f4blk_1402e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1402ef040
namespace f4m_1402ef040 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402ef040(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ef040

// @f4 0x1402ef0c0
namespace f4m_1402ef0c0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402ef0c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ef0c0

// @f4 0x1402ef140
namespace f4m_1402ef140 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402ef140(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ef140

// @f4 0x1402ef1d0
namespace f4m_1402ef1d0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402ef1d0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402ef1d0

// @f4 0x1402ef1f0
namespace f4m_1402ef1f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402ef1f0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402ef1f0

// @f4 0x1402ef220
namespace f4m_1402ef220 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ef220(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402ef220

// @f4 0x1402ef270
namespace f4m_1402ef270 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ef270(ManagedObject* const& object)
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
}   // namespace f4m_1402ef270

// @f4 0x1402ef2f0
namespace f4m_1402ef2f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ef2f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402ef2f0

// @f4 0x1402ef340
namespace f4m_1402ef340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ef340(ManagedObject* const& object)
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
}   // namespace f4m_1402ef340

// @f4 0x1402ef420
namespace f4m_1402ef420 {
class TESForm;
class BGSHazard;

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
ConcreteFormFactory<BGSHazard, 52>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(52, this);
}
}   // namespace f4m_1402ef420

// @f4 0x1402ef4c0
namespace f4m_1402ef4c0 {
class TESForm;
class BGSHazard;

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
ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory()
{
    FUN_140151c30(52);
    FUN_140151af0(this);
}
}   // namespace f4m_1402ef4c0

// @f4 0x1402ef550
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402ef550 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSHazard;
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

ConcreteFormFactory<BGSHazard, 52>* FUN_1402ef550(ConcreteFormFactory<BGSHazard, 52>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402ef550
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ef5c0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402ef5c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSHazard;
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

ConcreteFormFactory<BGSHazard, 52>* FUN_1402ef5c0(ConcreteFormFactory<BGSHazard, 52>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402ef5c0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ef630
namespace f4m_1402ef630 {
// FUN_1402ef630: BGSHazard, virtual function slot 0 (the deleting
// destructor). Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class BGSHazard
{
public:
    virtual BGSHazard* FUN_1402ef630(unsigned int a_flags);

    void FUN_1402ee9f0();
};

BGSHazard* BGSHazard::FUN_1402ef630(unsigned int a_flags)
{
    FUN_1402ee9f0();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1402ef630

// @f4 0x1402ef690
namespace f4m_1402ef690 {
class MemoryManager;
class BGSHazard;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSHazard* FUN_1402ee8c0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSHazard, static_cast<ENUM_FORM_ID>(52)> {
public:
    virtual BGSHazard* FUN_1402ef690();
};

// src: RTTI identifies the form factory specialization.
BGSHazard* ConcreteFormFactory<BGSHazard, static_cast<ENUM_FORM_ID>(52)>::FUN_1402ef690()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x108;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1402ee8c0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402ef690

// @f4 0x1402ef6e0
namespace f4m_1402ef6e0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSHazard;

const ENUM_FORM_ID kHAZD = static_cast<ENUM_FORM_ID>(0x34);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSHazard, kHAZD>*)
{
    return kHAZD;
}
}   // namespace f4m_1402ef6e0

// @f4 0x1402ef6f0
namespace f4m_1402ef6f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402ef6f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ef6f0

// @f4 0x1402ef700
namespace f4m_1402ef700 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSHazard factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSHazardFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1402ef700

// @f4 0x1402ef710
namespace f4m_1402ef710 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402ef710(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ef710

// @f4 0x1402ef720
namespace f4m_1402ef720 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSHazard factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSHazardFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x5c);
}
}   // namespace f4m_1402ef720

// @f4 0x1402ef730
namespace f4m_1402ef730 {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* FUN_1402ef730(Obj* self) { return self->m_value; }
}   // namespace f4m_1402ef730

// @f4 0x1402ef740
namespace f4m_1402ef740 {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
void FUN_140151e30(void* self);

// Stand-in for the base form; its out-of-line constructor does the real work.
class __declspec(novtable) TESForm {
public:
    TESForm() { FUN_140151e30(this); }
    virtual void Unk00();

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
};

struct BSLensFlareSpriteArray {
    BSLensFlareSpriteArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

union LensFlarePair {
    LensFlarePair()
    {
        first = 0;
        second = 0;
    }

    struct {
        volatile uint32_t first;
        volatile uint32_t second;
    };
    volatile uint64_t whole;
};

class BSLensFlareRenderData {
public:
    BSLensFlareRenderData()
    {
        unk48 = 0;
    }

    float fadeDistRadiusScale;
    float colorInfluence;
    BSLensFlareSpriteArray sprites;
    LensFlarePair unk40;
    uint32_t unk48;
};

// src: PC_PDB_2019 0x1402ef740
class BGSLensFlare : public TESForm, public BSLensFlareRenderData {
public:
    BGSLensFlare();
};

BGSLensFlare::BGSLensFlare()
{
    formType = 0x9b;
    fadeDistRadiusScale = 1.0f;
    colorInfluence = 0.0f;
}
}   // namespace f4m_1402ef740

// @f4 0x1402ef7a0
namespace f4m_1402ef7a0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&m_refCount);
        if (count == 0) {
            DeleteThis();
        }
        return count;
    }
    volatile long m_refCount;
};

class BSLensFlareSpriteRenderData : public NiRefObject {
public:
    uint64_t unk10;
};

template <class T>
class NiPointer {
public:
    ~NiPointer() throw()
    {
        if (m_object) {
            m_object->DecRefCount();
        }
    }
    T* m_object;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() throw();
    T* GetData() { return static_cast<T*>(this->data); }
    void Clear()
    {
        T* pItems = GetData();
        if (pItems) {
            uint32_t count = this->size;
            if (count) {
                uint64_t remaining = count;
                do {
                    pItems->~T();
                    ++pItems;
                    --remaining;
                } while (remaining);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

class TESForm {
public:
    virtual ~TESForm() throw();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class BSLensFlareRenderData {
public:
    uint64_t unk00;
    BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator> sprites;
    uint64_t unk20;
    uint64_t unk28;
};

class BGSLensFlare : public TESForm, public BSLensFlareRenderData {
public:
    virtual ~BGSLensFlare() throw();
};

// src: PC_PDB_2019 0x1402ef7a0
BGSLensFlare::~BGSLensFlare() throw()
{
    sprites.Clear();
}
}   // namespace f4m_1402ef7a0

// @f4 0x1402efbb0
namespace f4m_1402efbb0 {
// addr: 0x1402efbb0
// src: RTTI (BGSLensFlare, virtual slot 8 ClearData)

class NiRefObject_1402efbb0
{
public:
    virtual ~NiRefObject_1402efbb0();
    virtual void DeleteThis();

    long DecRefCount() throw()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

    volatile long m_uiRefCount;
};

template <class T>
struct NiPointer_1402efbb0
{
    ~NiPointer_1402efbb0() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct SpriteArray_1402efbb0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear()
    {
        NiPointer_1402efbb0<NiRefObject_1402efbb0>* items = (NiPointer_1402efbb0<NiRefObject_1402efbb0>*)data;
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items->~NiPointer_1402efbb0<NiRefObject_1402efbb0>();
                ++items;
            }
            Deallocate();
            size = 0;
        }
    }
};

class BGSLensFlare_1402efbb0
{
public:
    virtual ~BGSLensFlare_1402efbb0();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void FUN_1402efbb0();

    char unk08[0x28 - 0x08];
    SpriteArray_1402efbb0 sprites;
};

void BGSLensFlare_1402efbb0::FUN_1402efbb0()
{
    sprites.Clear();
}
}   // namespace f4m_1402efbb0

// @f4 0x1402efc20
namespace f4m_1402efc20 {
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
unsigned int FUN_1402efc20(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1402efc20

// @f4 0x1402efcc0
namespace f4m_1402efcc0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402efcc0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402efcc0

// @f4 0x1402efce0
namespace f4m_1402efce0 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142c70e38[];

uint64_t FUN_1402efce0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c70e38);
    FUN_140151bd0(0x9b, arg1);
    return arg1;
}
}   // namespace f4m_1402efce0

// @f4 0x1402efd70
namespace f4m_1402efd70 {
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

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// What is drawn for one lens flare.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSLensFlareRenderData {
public:
    BSLensFlareRenderData();

    uint64_t unknown00;
    BSTArray sprites;
    BSReadWriteLock lock;
    uint32_t count;
};

// src: modding community (Buffout 4 PDB)
BSLensFlareRenderData::BSLensFlareRenderData() : count(0)
{
}
}   // namespace f4m_1402efd70

// @f4 0x1402efdb0
namespace f4m_1402efdb0 {
struct RefBase_1402efdb0 {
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

struct Elem_1402efdb0 { RefBase_1402efdb0* obj; };

struct ScrapArr_1402efdb0 {
    Elem_1402efdb0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1402efdb0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1402efdb0::FUN_1402efdb0() {
    Elem_1402efdb0* p = data;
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
}   // namespace f4m_1402efdb0

// @f4 0x1402efe20
namespace f4m_1402efe20 {
class TESForm;
class BGSLensFlare;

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
ConcreteFormFactory<BGSLensFlare, 155>::~ConcreteFormFactory()
{
    FUN_140151c30(155);
    FUN_140151af0(this);
}
}   // namespace f4m_1402efe20

// @f4 0x1402efeb0
namespace f4m_1402efeb0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSLensFlare (form type 0x9b).
struct BGSLensFlareFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c70e38; // ConcreteFormFactory<BGSLensFlare, 155> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSLensFlareFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSLensFlare,155> (scalar deleting destructor)
BGSLensFlareFormFactory* BGSLensFlareFormFactory_DeletingDestructor(BGSLensFlareFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c70e38;
    FUN_140151c30(0x9b);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1402efeb0

// @f4 0x1402eff20
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402eff20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSLensFlare;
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

ConcreteFormFactory<BGSLensFlare, 155>* FUN_1402eff20(ConcreteFormFactory<BGSLensFlare, 155>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLensFlare, 155>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402eff20
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402eff90
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402eff90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_1402eff90(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402eff90
#pragma pop_macro("NI_REF_OBJECT_DECLARED")
