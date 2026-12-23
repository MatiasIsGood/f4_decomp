// src/f4staging/f4blk_140350000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "TESForm.h"
#include <new>

// @f4 0x140358100
namespace f4m_140358100 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142c81738[];
extern unsigned char DAT_142c817d8[];

uint64_t FUN_140358100(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c81738);
    FUN_140151bd0(0x2b, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c817d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    return arg1;
}
}   // namespace f4m_140358100

// @f4 0x140358150
namespace f4m_140358150 {
class TESForm;
class TESObjectWEAP;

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
ConcreteFormFactory<TESObjectWEAP, 43>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(43, this);
}
}   // namespace f4m_140358150

// @f4 0x140358280
namespace f4m_140358280 {
extern char DAT_142c7f3b8;

struct VtableObject {
    void* vtable;
};

void FUN_1403483f0(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140358280(VtableObject* object)
{
    FUN_1403483f0(object);
    object->vtable = &DAT_142c7f3b8;
    return object;
}
}   // namespace f4m_140358280

// @f4 0x1403582c0
namespace f4m_1403582c0 {
void FUN_1414a5bd0(void* apThis);

void* FUN_1403582c0(void* apThis)
{
	FUN_1414a5bd0(apThis);
	return apThis;
}
}   // namespace f4m_1403582c0

// @f4 0x140358310
namespace f4m_140358310 {
void FUN_1414a5bd0(void*);

void* FUN_140358310(void* apArg1)
{
    FUN_1414a5bd0(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace f4m_140358310

// @f4 0x140358370
namespace f4m_140358370 {
struct NiPoint2;  // NiPoint2
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<NiPoint2, BSScrapArrayAllocator>
struct NiPoint2ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140358370();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiPoint2ArrayScrap::FUN_140358370()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140358370

// @f4 0x1403583a0
namespace f4m_1403583a0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1403583a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWeaponFiredEventPtrArray::FUN_1403583a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1403583a0

// @f4 0x1403583e0
namespace f4m_1403583e0 {
extern "C" void FUN_141b114b0(void* self);
extern "C" void FUN_141b10fc0(void* self);

typedef void (*FUN_VTABLE_DTOR_1403583e0)(void*);

struct RefCounted_1403583e0 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Element_1403583e0 {
    RefCounted_1403583e0* ptr;
};

struct Array_1403583e0 {
    uint64_t unk00;
    Element_1403583e0* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" void FUN_1403583e0(Array_1403583e0* self)
{
    Element_1403583e0* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_1403583e0* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                RefCounted_1403583e0* obj = p->ptr;
                if (obj != nullptr) {
                    RefCounted_1403583e0* inner = reinterpret_cast<RefCounted_1403583e0*>(
                        reinterpret_cast<uint8_t*>(obj) + 0x20);
                    long prev = _InterlockedExchangeAdd(&inner->refCount, -1);
                    if ((prev - 1) & 0x3ff) {
                    } else {
                        FUN_VTABLE_DTOR_1403583e0 dtor =
                            reinterpret_cast<FUN_VTABLE_DTOR_1403583e0>(inner->vtable[1]);
                        dtor(inner);
                    }
                }
                ++p;
            }
        }
        FUN_141b114b0(self);
        self->size = 0;
    }
    FUN_141b10fc0(&self->size);
}
}   // namespace f4m_1403583e0

// @f4 0x140358460
namespace f4m_140358460 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140358460();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140358460()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140358460

// @f4 0x1403584c0
namespace f4m_1403584c0 {
struct WeaponFiredEventSink;  // BSTEventSink<WeaponFiredEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct WeaponFiredEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<WeaponFiredEvent>
struct WeaponFiredEventSource {
    BSSpinLock lock;
    WeaponFiredEventSinkPtrArray sinks;
    WeaponFiredEventSinkPtrArray pendingRegisters;
    WeaponFiredEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_1403584c0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void WeaponFiredEventSource::FUN_1403584c0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1403584c0

// @f4 0x140358590
namespace f4m_140358590 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_14035a1d0(void* key, void* val);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140358590(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                FUN_14035a1d0(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_140358590

// @f4 0x1403586b0
namespace f4m_1403586b0 {
class TESForm;
class TESObjectWEAP;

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
ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory()
{
    FUN_140151c30(43);
    FUN_140151af0(this);
}
}   // namespace f4m_1403586b0

// @f4 0x140358760
namespace f4m_140358760 {
extern void* DAT_142c7f318[];
void FUN_140349070(void* apThis);
void FUN_140324160(void* apThis);

void FUN_140358760(void** apThis)
{
	*apThis = DAT_142c7f318;
	FUN_140349070(apThis);
	FUN_140324160(apThis);
}
}   // namespace f4m_140358760

// @f4 0x1403587b0
namespace f4m_1403587b0 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* FUN_1403587b0(RefObject* rhs);
};

PtrHolder* PtrHolder::FUN_1403587b0(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_1403587b0

// @f4 0x140358810
namespace f4m_140358810 {
void FUN_140348550(void* apThis);

void* FUN_140358810(void* apThis)
{
	FUN_140348550(apThis);
	return apThis;
}
}   // namespace f4m_140358810

// @f4 0x140358890
namespace f4m_140358890 {
extern int (*DAT_142c18038)(const char *, const char *);

bool FUN_140358890(const void *object, const char *other) {
  const char *first = *reinterpret_cast<char *const *>(
      static_cast<const char *>(object) + 0x10);
  return first && other ? DAT_142c18038(first, other) == 0 : false;
}
}   // namespace f4m_140358890

// @f4 0x1403588e0
namespace f4m_1403588e0 {
unsigned char FUN_140348370();

bool FUN_1403588e0()
{
    unsigned char result = FUN_140348370();
    return result == 0;
}
}   // namespace f4m_1403588e0

// @f4 0x1403589c0
namespace f4m_1403589c0 {
// src: RTTI
class BGSAimModel : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSAimModel.
BGSAimModel* FUN_1403589c0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSAimModel*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1403589c0

// @f4 0x1403589f0
namespace f4m_1403589f0 {
// src: RTTI
class BGSZoomData : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSZoomData.
BGSZoomData* FUN_1403589f0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSZoomData*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1403589f0

// @f4 0x140358a20
namespace f4m_140358a20 {
// src: RTTI
class TESAmmo : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESAmmo.
TESAmmo* FUN_140358a20(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESAmmo*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140358a20

// @f4 0x140358a50
namespace f4m_140358a50 {
// src: RTTI
class TESLevItem : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESLevItem.
TESLevItem* FUN_140358a50(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESLevItem*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140358a50

// @f4 0x140358a90
namespace f4m_140358a90 {
extern "C" void FUN_140358a90(void* self, void* a2, void* a3, void* a4, uint8_t a5)
{
    typedef void (*TargetFn)(void*, void*, void*, uint8_t);
    TargetFn fn = *reinterpret_cast<TargetFn*>(self);
    if (fn != nullptr) {
        fn(a2, a3, a4, a5);
    }
}
}   // namespace f4m_140358a90

// @f4 0x140358ba0
namespace f4m_140358ba0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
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

// BSTScatterTableEntry<uint, MELEE_ATTACK_SPEED>: one slot of the hash table.
struct UintMELEE_ATTACK_SPEEDEntry {
    uint32_t key;
    uint32_t value;
    UintMELEE_ATTACK_SPEEDEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintMELEE_ATTACK_SPEEDEntry* FUN_140358ba0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintMELEE_ATTACK_SPEEDEntry* UintMELEE_ATTACK_SPEEDEntry::FUN_140358ba0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140358ba0

// @f4 0x140358bf0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140358bf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectWEAP;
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

ConcreteFormFactory<TESObjectWEAP, 43>* FUN_140358bf0(ConcreteFormFactory<TESObjectWEAP, 43>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358bf0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140358c60
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140358c60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectWEAP;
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

ConcreteFormFactory<TESObjectWEAP, 43>* FUN_140358c60(ConcreteFormFactory<TESObjectWEAP, 43>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358c60
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140358cd0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140358cd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectWEAP;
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

ConcreteFormFactory<TESObjectWEAP, 43>* FUN_140358cd0(ConcreteFormFactory<TESObjectWEAP, 43>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358cd0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140358d40
namespace f4m_140358d40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void FUN_141b0f2e0(void* manager, void* memory, bool aligned) throw();

class Counted_140358d40
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target_140358d40
{
    char pad00[0x20];
    Counted_140358d40 counted;  // 0x20
};

struct Ref_140358d40
{
    ~Ref_140358d40()
    {
        if (ptr)
        {
            Counted_140358d40* c = &ptr->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }
    Target_140358d40* ptr;
};

struct Holder_140358d40
{
    static void operator delete(void* p)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, false);
    }

    void* FUN_140358d40(uint32_t flags);

    Ref_140358d40 ref;
};

void* Holder_140358d40::FUN_140358d40(uint32_t flags)
{
    this->~Holder_140358d40();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140358d40

// @f4 0x140358dc0
namespace f4m_140358dc0 {
void FUN_140349070(void* object);
extern const void* const DAT_142c7f318[];
void FUN_140324160(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI TESObjectWEAPData; REASONED destroys the object and conditionally releases its storage.
void* DeleteTESObjectWEAPData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c7f318;
    FUN_140349070(object);
    FUN_140324160(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358dc0

// @f4 0x140358e30
namespace f4m_140358e30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140358e30(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140358e30

// @f4 0x140358e80
namespace f4m_140358e80 {
void FUN_140349070(void* object);
extern const void* const DAT_142c7f318[];
void FUN_140324160(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI TESObjectWEAPInstanceData; REASONED destroys the object and conditionally releases its storage.
void* DeleteTESObjectWEAPInstanceData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c7f318;
    FUN_140349070(object);
    FUN_140324160(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358e80

// @f4 0x140358ef0
namespace f4m_140358ef0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14034b0c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140358ef0(void* object, uint32_t flags)
{
    FUN_14034b0c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140358ef0

// @f4 0x140358f70
namespace f4m_140358f70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140358f70(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140358f70

// @f4 0x140358fd0
namespace f4m_140358fd0 {
uint32_t FUN_141b10d80( void* base, void* functor, uint32_t capacity, uint32_t elemSize );

struct BSTArrayBase // src: RTTI
{
    struct IAllocatorFunctor // src: RTTI
    {
        virtual bool Allocate( uint32_t num, uint32_t elemSize ) = 0;
        virtual bool Resize( uint32_t needCapacity, uint32_t copyCount, uint32_t arg3, uint32_t arg4, uint32_t elemSize ) = 0;
    };

    uint32_t size;
};

template <class Allocator>
struct BSTArrayAllocatorFunctor : BSTArrayBase::IAllocatorFunctor // src: RTTI
{
    Allocator* allocator;

    BSTArrayAllocatorFunctor( Allocator* alloc ) : allocator( alloc ) {}
    virtual bool Allocate( uint32_t num, uint32_t elemSize );
    virtual bool Resize( uint32_t needCapacity, uint32_t copyCount, uint32_t arg3, uint32_t arg4, uint32_t elemSize );
};

class BSScrapArrayAllocator // src: RTTI
{
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

template <class T>
struct ScrapArray : BSScrapArrayAllocator // src: reasoned
{
    BSTArrayBase base;

    uint32_t FUN_140358fd0( const T& item );
};

template <class T>
uint32_t ScrapArray<T>::FUN_140358fd0( const T& item )
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor( this );
    uint32_t idx = FUN_141b10d80( &base, &functor, capacity, sizeof( T ) );
    if ( idx != static_cast<uint32_t>( -1 ) )
    {
        T* entries = static_cast<T*>( data );
        new ( &entries[idx] ) T( item );
    }
    return idx;
}

template struct ScrapArray<uint64_t>;
}   // namespace f4m_140358fd0
