// src/f4staging/f4blk_140300000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x14030e010
namespace f4m_14030e010 {
class TESForm;
class TESAmmo;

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
ConcreteFormFactory<TESAmmo, 44>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(44, this);
}
}   // namespace f4m_14030e010

// @f4 0x14030e090
namespace f4m_14030e090 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void FUN_14029f6b0(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* FUN_14030e090(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_14029f6b0(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_14030e090

// @f4 0x14030e0c0
namespace f4m_14030e0c0 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c49db8;

struct BSScrapArrayAllocator;

struct Cls_14030e0c0 {
    void* unk00;
    uint8_t unk08[0x18];
    uint8_t unk20[0x18];
};

extern "C" Cls_14030e0c0* FUN_14030e0c0(Cls_14030e0c0* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    self->unk00 = nullptr;
    *reinterpret_cast<void**>(rbx) = nullptr;
    *reinterpret_cast<void**>(rbx + 8) = nullptr;
    *reinterpret_cast<uint32_t*>(rbx + 0x10) = 0;
    FUN_141b10d00(rbx + 0x18);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(rbx));
    *reinterpret_cast<void**>(&functor) = &DAT_142c49db8;
    FUN_141b10d50(rbx + 0x18, &functor, 0x20, 4);
    return self;
}
}   // namespace f4m_14030e0c0

// @f4 0x14030e140
namespace f4m_14030e140 {
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b114b0(uint64_t);

void FUN_14030e140(int64_t argument1)
{
  uint32_t *value1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = (uint32_t *)(*(int64_t *)(argument1 + 8) + 0x20);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + -4) != 0) {
          FUN_141b114b0((uint64_t)(value1 + -6));
          *value1 = 0;
        }
        FUN_141b10fc0((uint64_t)(value1));
        value1 = value1 + 10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b114b0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_14030e140

// @f4 0x14030e1e0
namespace f4m_14030e1e0 {
class TESForm;
class TESAmmo;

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
ConcreteFormFactory<TESAmmo, 44>::~ConcreteFormFactory()
{
    FUN_140151c30(44);
    FUN_140151af0(this);
}
}   // namespace f4m_14030e1e0

// @f4 0x14030e240
namespace f4m_14030e240 {
extern "C" {
    void FUN_141b114b0(void* param);
    void FUN_141b10fc0(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void FUN_14030e240(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        FUN_141b114b0(sub_obj);
        sub_obj->field_18 = 0;
    }

    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace f4m_14030e240

// @f4 0x14030e330
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14030e330 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESAmmo;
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

ConcreteFormFactory<TESAmmo, 44>* FUN_14030e330(ConcreteFormFactory<TESAmmo, 44>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESAmmo, 44>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14030e330
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030e3a0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14030e3a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESAmmo;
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

ConcreteFormFactory<TESAmmo, 44>* FUN_14030e3a0(ConcreteFormFactory<TESAmmo, 44>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESAmmo, 44>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14030e3a0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030e410
namespace f4m_14030e410 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pScrapHeap;         // 00
    void* pBuffer;            // 08
    unsigned int uiCapacity;  // 10
};

// BSTArrayBase::~BSTArrayBase (protected; called by placeholder until BSTArray.h declares it)
void FUN_141b10fc0(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

namespace bhkUtilFunctions {
    class bhkPhysicsSystem;

    // src: PC_PDB_2019 (struct and member names, layout)
    struct SystemIndexData {
        static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        bhkPhysicsSystem* pOldSystem;          // 00
        BSScrapArray<unsigned int> BodyIdxA;   // 08
    };

    // src: PC_PDB_2019 0x14030e410 (the compiler-generated scalar deleting destructor, emitted by these deletes)
    inline void DeleteSystemIndexData(SystemIndexData** appData)
    {
        for (int i = 0; i < 3; ++i)
            delete appData[i];
    }

    extern void (*const spfnDeleteSystemIndexData)(SystemIndexData**) = &DeleteSystemIndexData;
}
}   // namespace f4m_14030e410

// @f4 0x14030e490
namespace f4m_14030e490 {
struct TESAmmo;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14030c880(TESAmmo* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

TESAmmo* FUN_14030e490(TESAmmo* object, uint32_t deletionFlags)
{
    FUN_14030c880(object);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14030e490

// @f4 0x14030e4f0
namespace f4m_14030e4f0 {
extern const void* const DAT_142c49db8[];
extern void FUN_14030e620(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultScrapEntryOfSize28(uint8_t* fields) {
    const void* callback[] = {DAT_142c49db8, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x10);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x28);
    if (index != UINT32_MAX) {
        FUN_14030e620(fields, index, 1);
    }
    return index;
}
}   // namespace f4m_14030e4f0

// @f4 0x14030e550
namespace f4m_14030e550 {
struct BhkUtilFunctions_SystemIndexData;  // bhkUtilFunctions::SystemIndexData
class ScrapHeap;

// BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>
struct BhkUtilFunctions_SystemIndexDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkUtilFunctions_SystemIndexDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(bhkUtilFunctions::SystemIndexData) */);
}
}   // namespace f4m_14030e550

// @f4 0x14030e590
namespace f4m_14030e590 {
void FUN_141b114b0(uint64_t);
void FUN_141b10fc0(uint64_t);

void FUN_14030e590(int64_t argument1,char argument2)

{
  uint32_t *destination1;
  uint64_t value2;
  
  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      destination1 = (uint32_t *)(*(int64_t *)(argument1 + 8) + 0x20);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(destination1 + -4) != 0) {
          FUN_141b114b0((uint64_t)(destination1 + -6));
          *destination1 = 0;
        }
        FUN_141b10fc0((uint64_t)(destination1));
        destination1 = destination1 + 10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b114b0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_14030e590

// @f4 0x14030e6f0
namespace f4m_14030e6f0 {
class MemoryManager;
class TESAmmo;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESAmmo* FUN_14030c6b0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESAmmo, static_cast<ENUM_FORM_ID>(44)> {
public:
    virtual TESAmmo* FUN_14030e6f0();
};

// src: RTTI identifies the form factory specialization.
TESAmmo* ConcreteFormFactory<TESAmmo, static_cast<ENUM_FORM_ID>(44)>::FUN_14030e6f0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1b0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14030c6b0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14030e6f0

// @f4 0x14030e740
namespace f4m_14030e740 {
struct ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
    uint32_t unknown14;
};

struct ElementArray {
    ScrapAllocator allocator;
    BSTArrayBase base;

    void Destroy();
};

struct Element {
    void* unknown00;
    ElementArray array;
};

struct ElementContainer {
    void* heap;
    Element* data;
    uint32_t capacity;
    uint32_t unknown14;
};

void FUN_141b114b0(ScrapAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* base);

void ElementArray::Destroy()
{
    if (allocator.data != 0) {
        FUN_141b114b0(&allocator);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}

void FUN_14030e740(ElementContainer* self, uint32_t index, uint32_t count)
{
    Element* element = self->data + index;
    for (uint32_t i = 0; i < count; ++i, ++element) {
        element->array.Destroy();
    }
}
}   // namespace f4m_14030e740

// @f4 0x14030e7b0
namespace f4m_14030e7b0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESAmmo factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESAmmoFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2c);
}
}   // namespace f4m_14030e7b0

// @f4 0x14030e7c0
namespace f4m_14030e7c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14030e7c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14030e7c0

// @f4 0x14030e7d0
namespace f4m_14030e7d0 {
// Reasoned: true while bit 1 of the flag byte at 0x16c is clear.
struct FUN_14030e7d0_Object
{
    bool FUN_14030e7d0() const;
    bool IsBit1() const { return bit1 ? true : false; }

    uint8_t unk000[0x16c];
    uint8_t bit0 : 1; // 0x16c
    uint8_t bit1 : 1;
    uint8_t unkHigh : 6;
};

bool FUN_14030e7d0_Object::FUN_14030e7d0() const
{
    return IsBit1() ? false : true;
}
}   // namespace f4m_14030e7d0

// @f4 0x14030e7e0
namespace f4m_14030e7e0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESAmmo factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESAmmoFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_14030e7e0

// @f4 0x14030e7f0
namespace f4m_14030e7f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14030e7f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14030e7f0

// @f4 0x14030e800
namespace f4m_14030e800 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESAmmo factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESAmmoFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x14);
}
}   // namespace f4m_14030e800

// @f4 0x14030e810
namespace f4m_14030e810 {
// Playable unless bit 0x2 of the data flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class TBO_InstanceData;

// Private stand-ins until include/ has the types; data after CommonLibF4 TESBoundObjects.h (flags read unsigned,
// as the code reads them).
struct AMMO_DATA
{
    unsigned char unknown00[0xC];
    uint8_t flags;
};

// src: RTTI (TESAmmo)
class TESAmmo
{
public:
    virtual ~TESAmmo();
    bool FUN_14030e810(const TBO_InstanceData* instance) const;   // GetPlayable (src: CommonLibF4 TESForms.h, slot 0x1D)

    unsigned char unknown008[0x158];
    AMMO_DATA data;
};

bool TESAmmo::FUN_14030e810(const TBO_InstanceData* instance) const
{
    if (data.flags & 0x2)
        return false;
    return true;
}
}   // namespace f4m_14030e810

// @f4 0x14030e820
namespace f4m_14030e820 {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void* FUN_14030e820(Obj* self) { return self->m_value; }
}   // namespace f4m_14030e820

// @f4 0x14030e830
namespace f4m_14030e830 {
struct Obj_14030e830 {
    char pad[0x16c];
    uint8_t a:2; uint8_t b:1; uint8_t c:5;
};
uint8_t FUN_14030e830(Obj_14030e830* self)
{
    return self->b;
}
}   // namespace f4m_14030e830

// @f4 0x14030e840
namespace f4m_14030e840 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14030e840(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14030e840(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 40);
}
}   // namespace f4m_14030e840

// @f4 0x14030e8b0
namespace f4m_14030e8b0 {
class TESAmmo;

// src: RTTI and CommonLibF4, TESAmmo::QSupportsCountPerInstance, slot 0x5A.
extern "C" bool FUN_14030e8b0(const TESAmmo*)
{
    return true;
}
}   // namespace f4m_14030e8b0

// @f4 0x14030e8c0
namespace f4m_14030e8c0 {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void FUN_14030e8c0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14030e8c0

// @f4 0x14030e8d0
namespace f4m_14030e8d0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

uint64_t* FUN_14030e8d0(Object* object, uint64_t* result)
{
    if (object->unknown018 == 0)
    {
        *result = 0;
    }
    else
    {
        *result = object->unknown008;
    }
    return result;
}
}   // namespace f4m_14030e8d0

// @f4 0x14030e8f0
namespace f4m_14030e8f0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;

    uint64_t** FUN_14030e8f0(uint64_t** result);
};

uint64_t** Object::FUN_14030e8f0(uint64_t** result)
{
    if (count == 0)
    {
        *result = 0;
        return result;
    }
    uint64_t index = (uint64_t)count * 5;
    *result = entries + index;
    return result;
}
}   // namespace f4m_14030e8f0

// @f4 0x14030e920
namespace f4m_14030e920 {
// Returns the float stored at offset 0x20 of the object.
float FUN_14030e920(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x20);
}
}   // namespace f4m_14030e920

// @f4 0x14030e930
namespace f4m_14030e930 {
// Returns the float stored at offset 0x24 of the object.
float FUN_14030e930(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x24);
}
}   // namespace f4m_14030e930

// @f4 0x14030e940
namespace f4m_14030e940 {
// Returns the float stored at offset 0x28 of the object.
float FUN_14030e940(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x28);
}
}   // namespace f4m_14030e940

// @f4 0x14030e950
namespace f4m_14030e950 {
// Returns the float stored at offset 0x44 of the object.
float FUN_14030e950(float* self)
{
    return self[17];
}
}   // namespace f4m_14030e950

// @f4 0x14030e960
namespace f4m_14030e960 {
// Returns the float stored at offset 0x48 of the object.
float FUN_14030e960(float* self)
{
    return self[18];
}
}   // namespace f4m_14030e960

// @f4 0x14030e970
namespace f4m_14030e970 {
// Returns the float stored at offset 0x4c of the object.
float FUN_14030e970(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x4c);
}
}   // namespace f4m_14030e970

// @f4 0x14030e980
namespace f4m_14030e980 {
// Returns the float stored at offset 0x2c of the object.
float FUN_14030e980(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x2c);
}
}   // namespace f4m_14030e980

// @f4 0x14030e990
namespace f4m_14030e990 {
// Returns the float stored at offset 0x34 of the object.
float FUN_14030e990(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x34);
}
}   // namespace f4m_14030e990

// @f4 0x14030e9a0
namespace f4m_14030e9a0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    float unk30;
};

float FUN_14030e9a0(C* self)
{
    return self->unk30;
}
}   // namespace f4m_14030e9a0

// @f4 0x14030e9b0
namespace f4m_14030e9b0 {
// Owner of a float at 0x38; the class is not identified yet.
class Unknown14030e9b0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    float unk38;

    float FUN_14030e9b0() const;
};

// Returns the float stored at 0x38.
float Unknown14030e9b0::FUN_14030e9b0() const
{
    return unk38;
}
}   // namespace f4m_14030e9b0

// @f4 0x14030e9c0
namespace f4m_14030e9c0 {
// Returns the float stored at offset 0x3c of the object.
float FUN_14030e9c0(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x3c);
}
}   // namespace f4m_14030e9c0

// @f4 0x14030e9d0
namespace f4m_14030e9d0 {
// Owner of a float at 0x40; the class is not identified yet.
class Unknown14030e9d0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    float unk40;

    float FUN_14030e9d0() const;
};

// Returns the float stored at 0x40.
float Unknown14030e9d0::FUN_14030e9d0() const
{
    return unk40;
}
}   // namespace f4m_14030e9d0

// @f4 0x14030e9e0
namespace f4m_14030e9e0 {
// Owner of a float at 0x50; the class is not identified yet.
class Unknown14030e9e0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    float unk50;

    float FUN_14030e9e0() const;
};

// Returns the float stored at 0x50.
float Unknown14030e9e0::FUN_14030e9e0() const
{
    return unk50;
}
}   // namespace f4m_14030e9e0

// @f4 0x14030e9f0
namespace f4m_14030e9f0 {
// Returns the float stored at offset 0x74 of the object.
float FUN_14030e9f0(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x74);
}
}   // namespace f4m_14030e9f0

// @f4 0x14030ea00
namespace f4m_14030ea00 {
// Owner of a float at 0x54; the class is not identified yet.
class Unknown14030ea00 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    int unk50;
    float unk54;

    float FUN_14030ea00() const;
};

// Returns the float stored at 0x54.
float Unknown14030ea00::FUN_14030ea00() const
{
    return unk54;
}
}   // namespace f4m_14030ea00

// @f4 0x14030ea10
namespace f4m_14030ea10 {
// Owner of a float at 0x58; the class is not identified yet.
class Unknown14030ea10 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    float unk58;

    float FUN_14030ea10() const;
};

// Returns the float stored at 0x58.
float Unknown14030ea10::FUN_14030ea10() const
{
    return unk58;
}
}   // namespace f4m_14030ea10

// @f4 0x14030ea20
namespace f4m_14030ea20 {
// Owner of a float at 0x5c; the class is not identified yet.
class Unknown14030ea20 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    int unk58;
    float unk5c;

    float FUN_14030ea20() const;
};

// Returns the float stored at 0x5c.
float Unknown14030ea20::FUN_14030ea20() const
{
    return unk5c;
}
}   // namespace f4m_14030ea20

// @f4 0x14030ea30
namespace f4m_14030ea30 {
// Owner of a float at 0x60; the class is not identified yet.
class Unknown14030ea30 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    float unk60;

    float FUN_14030ea30() const;
};

// Returns the float stored at 0x60.
float Unknown14030ea30::FUN_14030ea30() const
{
    return unk60;
}
}   // namespace f4m_14030ea30

// @f4 0x14030ea40
namespace f4m_14030ea40 {
// Owner of a float at 0x64; the class is not identified yet.
class Unknown14030ea40 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    int unk60;
    float unk64;

    float FUN_14030ea40() const;
};

// Returns the float stored at 0x64.
float Unknown14030ea40::FUN_14030ea40() const
{
    return unk64;
}
}   // namespace f4m_14030ea40

// @f4 0x14030ea50
namespace f4m_14030ea50 {
// Owner of a float at 0x68; the class is not identified yet.
class Unknown14030ea50 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    float unk68;

    float FUN_14030ea50() const;
};

// Returns the float stored at 0x68.
float Unknown14030ea50::FUN_14030ea50() const
{
    return unk68;
}
}   // namespace f4m_14030ea50

// @f4 0x14030ea60
namespace f4m_14030ea60 {
// Owner of a float at 0x70; the class is not identified yet.
class Unknown14030ea60 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    float unk70;

    float FUN_14030ea60() const;
};

// Returns the float stored at 0x70.
float Unknown14030ea60::FUN_14030ea60() const
{
    return unk70;
}
}   // namespace f4m_14030ea60

// @f4 0x14030ea70
namespace f4m_14030ea70 {
// Owner of a float at 0x6c; the class is not identified yet.
class Unknown14030ea70 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    int unk68;
    float unk6c;

    float FUN_14030ea70() const;
};

// Returns the float stored at 0x6c.
float Unknown14030ea70::FUN_14030ea70() const
{
    return unk6c;
}
}   // namespace f4m_14030ea70

// @f4 0x14030ea80
namespace f4m_14030ea80 {
// Owner of a float at 0x78; the class is not identified yet.
class Unknown14030ea80 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    float unk78;

    float FUN_14030ea80() const;
};

// Returns the float stored at 0x78.
float Unknown14030ea80::FUN_14030ea80() const
{
    return unk78;
}
}   // namespace f4m_14030ea80

// @f4 0x14030ea90
namespace f4m_14030ea90 {
// Owner of a float at 0x7c; the class is not identified yet.
class Unknown14030ea90 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    int unk78;
    float unk7c;

    float FUN_14030ea90() const;
};

// Returns the float stored at 0x7c.
float Unknown14030ea90::FUN_14030ea90() const
{
    return unk7c;
}
}   // namespace f4m_14030ea90

// @f4 0x14030eaa0
namespace f4m_14030eaa0 {
struct Obj {
    char m_pad_0x0[0x80];
    float m_value;
};

float FUN_14030eaa0(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eaa0

// @f4 0x14030eab0
namespace f4m_14030eab0 {
struct Obj {
    char m_pad_0x0[0x84];
    float m_value;
};

float FUN_14030eab0(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eab0

// @f4 0x14030eac0
namespace f4m_14030eac0 {
struct Obj {
    char m_pad_0x0[0xa4];
    float m_value;
};

float FUN_14030eac0(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eac0

// @f4 0x14030ead0
namespace f4m_14030ead0 {
struct Obj {
    char m_pad_0x0[0x88];
    float m_value;
};

float FUN_14030ead0(Obj* self) { return self->m_value; }
}   // namespace f4m_14030ead0

// @f4 0x14030eae0
namespace f4m_14030eae0 {
struct Obj {
    char m_pad_0x0[0xa8];
    float m_value;
};

float FUN_14030eae0(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eae0

// @f4 0x14030eaf0
namespace f4m_14030eaf0 {
struct Obj {
    char m_pad_0x0[0xac];
    float m_value;
};

float FUN_14030eaf0(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eaf0

// @f4 0x14030eb00
namespace f4m_14030eb00 {
struct Obj {
    char m_pad_0x0[0xb0];
    float m_value;
};

float FUN_14030eb00(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb00

// @f4 0x14030eb10
namespace f4m_14030eb10 {
struct Obj {
    char m_pad_0x0[0xb4];
    float m_value;
};

float FUN_14030eb10(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb10

// @f4 0x14030eb20
namespace f4m_14030eb20 {
struct Obj {
    char m_pad_0x0[0xb8];
    float m_value;
};

float FUN_14030eb20(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb20

// @f4 0x14030eb30
namespace f4m_14030eb30 {
struct Obj {
    char m_pad_0x0[0xbc];
    float m_value;
};

float FUN_14030eb30(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb30

// @f4 0x14030eb40
namespace f4m_14030eb40 {
struct Obj {
    char m_pad_0x0[0xc0];
    float m_value;
};

float FUN_14030eb40(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb40

// @f4 0x14030eb50
namespace f4m_14030eb50 {
struct Obj {
    char m_pad_0x0[0xc4];
    float m_value;
};

float FUN_14030eb50(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb50

// @f4 0x14030eb60
namespace f4m_14030eb60 {
struct Obj {
    char m_pad_0x0[0xc8];
    float m_value;
};

float FUN_14030eb60(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb60

// @f4 0x14030eb70
namespace f4m_14030eb70 {
struct Obj {
    char m_pad_0x0[0xcc];
    float m_value;
};

float FUN_14030eb70(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb70

// @f4 0x14030eb80
namespace f4m_14030eb80 {
struct Obj {
    char m_pad_0x0[0xd0];
    float m_value;
};

float FUN_14030eb80(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb80

// @f4 0x14030eb90
namespace f4m_14030eb90 {
struct Obj {
    char m_pad_0x0[0xd4];
    float m_value;
};

float FUN_14030eb90(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eb90

// @f4 0x14030eba0
namespace f4m_14030eba0 {
struct Obj {
    char m_pad_0x0[0xd8];
    float m_value;
};

float FUN_14030eba0(Obj* self) { return self->m_value; }
}   // namespace f4m_14030eba0

// @f4 0x14030ebb0
namespace f4m_14030ebb0 {
float FUN_14030ebb0(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}
}   // namespace f4m_14030ebb0

// @f4 0x14030ebc0
namespace f4m_14030ebc0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14030ebc0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14030ebc0

// @f4 0x14030ebe0
namespace f4m_14030ebe0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14030ebe0(void **item);
};

bool HolderStub::FUN_14030ebe0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14030ebe0

// @f4 0x14030ec20
namespace f4m_14030ec20 {
struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};


Object* FUN_14030ec20(Object* apThis)
{
	apThis->u0 = 0x3f000000;
	apThis->u4 = 0x3f000000;
	apThis->u8 = 0x3f800000;
	apThis->uc = 0x3f800000;
	apThis->u10 = 0x3f800000;
	apThis->u14 = 0x3f800000;
	apThis->u18 = 0x3f800000;
	apThis->u1c = 0x3f800000;
	apThis->u20 = 0x3f800000;
	apThis->u24 = 0x3e4ccccd;
	apThis->u28 = 0x3e4ccccd;
	apThis->u2c = 0x3e4ccccd;
	return apThis;
}
}   // namespace f4m_14030ec20

// @f4 0x14030ec80
namespace f4m_14030ec80 {
struct FUN_14030ec80_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" FUN_14030ec80_Struct* FUN_14030ec80(FUN_14030ec80_Struct* self)
{
    self->unk00 = 0x3F800000U;
    self->unk04 = 0x3F800000U;
    self->unk08 = 0x3F800000U;
    self->unk0c = 0x3F800000U;
    self->unk10 = 0x3F800000U;
    self->unk14 = 0x3F800000U;
    self->unk18 = 0x3F800000U;
    self->unk1c = 0x3DCCCCCDU;
    self->unk20 = 0x3F800000U;
    self->unk24 = 0x3F800000U;
    return self;
}
}   // namespace f4m_14030ec80

// @f4 0x14030ecd0
namespace f4m_14030ecd0 {
struct Object_14030ecd0
{
    Object_14030ecd0* FUN_14030ecd0();

    uint32_t value; // 0x00
};

// Constructor: sets the field at 0x0 to 0x3f400000.
Object_14030ecd0* Object_14030ecd0::FUN_14030ecd0()
{
    value = 0x3f400000;
    return this;
}
}   // namespace f4m_14030ecd0

// @f4 0x14030ece0
namespace f4m_14030ece0 {
struct FUN_14030ece0_Struct
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    float unk28;
};

extern "C" FUN_14030ece0_Struct* FUN_14030ece0(FUN_14030ece0_Struct* self)
{
    self->unk00 = 0.2f;
    self->unk04 = 0.2f;
    self->unk08 = 0.2f;
    self->unk0c = 0.2f;
    self->unk10 = 0x3e4ccccd;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk24 = 1;
    self->unk28 = 0.5f;
    return self;
}
}   // namespace f4m_14030ece0

// @f4 0x14030ed30
namespace f4m_14030ed30 {
struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};


Object* FUN_14030ed30(Object* apThis)
{
	apThis->u0 = 0x3f000000;
	apThis->u4 = 0x3f000000;
	apThis->u8 = 0x3f000000;
	apThis->uc = 0x3f000000;
	apThis->u10 = 0x3f000000;
	return apThis;
}
}   // namespace f4m_14030ed30

// @f4 0x14030ed60
namespace f4m_14030ed60 {
struct Object_14030ed60
{
    Object_14030ed60* FUN_14030ed60();

    uint32_t value; // 0x00
};

// Constructor: sets the field at 0x0 to 0x3f000000.
Object_14030ed60* Object_14030ed60::FUN_14030ed60()
{
    value = 0x3f000000;
    return this;
}
}   // namespace f4m_14030ed60

// @f4 0x14030ed70
namespace f4m_14030ed70 {
struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
};


Object* FUN_14030ed70(Object* apThis)
{
	apThis->u0 = 0x3f000000;
	apThis->u4 = 0x3f800000;
	apThis->u8 = 0x3f000000;
	apThis->uc = 0x3f000000;
	apThis->u10 = 0x3f000000;
	apThis->u14 = 0x3f000000;
	apThis->u18 = 0x3f000000;
	apThis->u1c = 0x3f400000;
	return apThis;
}
}   // namespace f4m_14030ed70

// @f4 0x14030efa0
namespace f4m_14030efa0 {
extern void *FUN_14006b2a0();
inline bool IsRegistryInitialized(const void *object) {
  return (*reinterpret_cast<const uint32_t *>(
              static_cast<const uint8_t *>(object) + 0x10) >>
          3) &
         1;
}
// src: reasoned — retrieves the selected registry object only after
// initialization.
void *GetInitializedRegistryObject25() {
  if (IsRegistryInitialized(FUN_14006b2a0())) {
    return *reinterpret_cast<void **>(static_cast<uint8_t *>(FUN_14006b2a0()) +
                                      0xE8);
  }
  return 0;
}
}   // namespace f4m_14030efa0

// @f4 0x14030efe0
namespace f4m_14030efe0 {
struct CombatStyleData20 {
    uint8_t bytes[0x5C];
};

struct CombatStyleData7C {
    uint8_t bytes[0x2C];
};

struct CombatStyleDataA8 {
    uint8_t bytes[0x10];
};

struct CombatStyleDataC0 {
    uint8_t bytes[0x24];
};

class TESCombatStyle;

struct DefaultCombatStyleInfo {
    uint8_t unk00[0x10];
    uint32_t bit0 : 1;
    uint32_t bit1 : 1;
    uint32_t bit2 : 1;
    uint32_t bit3 : 1;
    uint8_t unk14[0xD4];
    TESCombatStyle* defaultStyle;

    bool HasDefaultStyle() const {
        return bit3 != 0;
    }
};

extern "C" DefaultCombatStyleInfo* FUN_14006b2a0();

class TESCombatStyle {
public:
    uint8_t unk08[0x18];
    CombatStyleData20 data20;
    CombatStyleData7C data7C;
    CombatStyleDataA8 dataA8;
    uint32_t unkB8;
    uint32_t unkBC;
    CombatStyleDataC0 dataC0;

    virtual void InitializeData();
};

void TESCombatStyle::InitializeData() {
    if (FUN_14006b2a0()->HasDefaultStyle()) {
        TESCombatStyle* def = FUN_14006b2a0()->defaultStyle;
        if (def) {
            data20 = def->data20;
            data7C = def->data7C;
            dataA8 = def->dataA8;
            unkB8 = def->unkB8;
            unkBC = def->unkBC;
            dataC0 = def->dataC0;
        }
    }
}
}   // namespace f4m_14030efe0
