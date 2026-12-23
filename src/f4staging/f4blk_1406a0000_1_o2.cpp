// src/f4staging/f4blk_1406a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <xmemory>
#include <memory>

// @f4 0x1406a10c0
namespace f4m_1406a10c0 {
struct ActorValueInfo;  // ActorValueInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>
struct ActorValueInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1406a10c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ActorValueInfoPtrArray::FUN_1406a10c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1406a10c0

// @f4 0x1406a1110
namespace f4m_1406a1110 {
class TESForm;
class ActorValueInfo;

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
ConcreteFormFactory<ActorValueInfo, 98>::~ConcreteFormFactory()
{
    FUN_140151c30(98);
    FUN_140151af0(this);
}
}   // namespace f4m_1406a1110

// @f4 0x1406a1140
namespace f4m_1406a1140 {
extern char DAT_142ceccd8;

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(void* object);

struct ConcreteFormFactoryActorValueInfo {
    void* vtable;
};

void FUN_1406a1140(ConcreteFormFactoryActorValueInfo* object) {
    object->vtable = &DAT_142ceccd8;
    FUN_140151c30(0x62);
    return FUN_140151af0(object);
}
}   // namespace f4m_1406a1140

// @f4 0x1406a1190
namespace f4m_1406a1190 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1406a1190(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1406a1190

// @f4 0x1406a11c0
namespace f4m_1406a11c0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1406a11c0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1406a11c0

// @f4 0x1406a1210
namespace f4m_1406a1210 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1406a1210();
};

void ObjectStub::FUN_1406a1210()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1406a1210

// @f4 0x1406a1260
namespace f4m_1406a1260 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1406a1260();
};

void ObjectStub::FUN_1406a1260()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1406a1260

// @f4 0x1406a12b0
namespace f4m_1406a12b0 {
class FuncImpl_1406a12b0
{
public:
    virtual FuncImpl_1406a12b0* Copy(void* where);
    virtual FuncImpl_1406a12b0* Move(void* where);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Delete(bool dealloc);
};

class Function_1406a12b0
{
public:
    char buffer[0x18];
    FuncImpl_1406a12b0* impl;           // 0x18

    Function_1406a12b0* FUN_1406a12b0(Function_1406a12b0* other);
};

Function_1406a12b0* Function_1406a12b0::FUN_1406a12b0(Function_1406a12b0* other)
{
    if (this != other)
    {
        if (impl)
        {
            impl->Delete(impl != (FuncImpl_1406a12b0*)this);
            impl = 0;
        }
        FuncImpl_1406a12b0* src = other->impl;
        if (src == 0)
            impl = 0;
        else if (src == (FuncImpl_1406a12b0*)other)
            impl = src->Copy(this);
        else
            impl = src->Copy(0);
    }
    return this;
}
}   // namespace f4m_1406a12b0

// @f4 0x1406a1320
namespace f4m_1406a1320 {
// The stored target of a callback, kept inline or on the heap.
struct CallbackImpl
{
    virtual CallbackImpl* Copy(void* where) = 0;
    virtual CallbackImpl* Move(void* where) = 0;
    virtual void Call() = 0;
    virtual const void* TargetType() const = 0;
    virtual void DeleteThis(bool freeMemory) = 0;
};

// A copyable callback: small targets live in the inline space, others on the heap.
struct Callback
{
    void* space[3];
    CallbackImpl* impl;  // 0x18

    bool IsLocal() const { return static_cast<void*>(impl) == static_cast<const void*>(space); }

    Callback& FUN_1406a1320(const Callback& other);
};

// Copy assignment: drops the current target, then copies the other's.
Callback& Callback::FUN_1406a1320(const Callback& other)
{
    if (this != &other) {
        if (impl != 0) {
            impl->DeleteThis(!IsLocal());
            impl = 0;
        }
        if (other.impl == 0)
            impl = 0;
        else if (other.IsLocal())
            impl = other.impl->Copy(space);
        else
            impl = other.impl->Copy(0);
    }
    return *this;
}
}   // namespace f4m_1406a1320

// @f4 0x1406a13d0
namespace f4m_1406a13d0 {
// The callable's vtable: slot 2 takes the argument block.  src: reasoned name
struct CallableVtbl {
    void* m_pad00[2];
    void (*slot2)(void* self, void* pArgument);   // +0x10
};

// The callable stored by the functor.  src: reasoned name
struct Callable {
    CallableVtbl* m_pVtable;   // +0x00
};

// The functor that owns the callable.  src: reasoned name
struct Functor {
    uint8_t m_pad00[0x18];
    Callable* m_pCallable;     // +0x18
};

// Reports a call on an empty functor.  src: symbol (std::_Xbad_function_call)
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

// Invokes the stored callable with the argument.  src: reasoned name
void FUN_1406a13d0(Functor* self, void* pArgument)
{
    Callable* pCallable = self->m_pCallable;
    if (pCallable == NULL)
        std::_Xbad_function_call();

    pCallable->m_pVtable->slot2(pCallable, &pArgument);
}
}   // namespace f4m_1406a13d0

// @f4 0x1406a1400
namespace f4m_1406a1400 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

struct Target_1406a1400
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* arg1, void* arg2, void* arg3, void* arg4, void* arg5) = 0;
};

struct Wrapper_1406a1400
{
    void* unk00;                  
    void* unk08;                  
    void* unk10;                  
    Target_1406a1400* target;     
};

void FUN_1406a1400(Wrapper_1406a1400* wrapper, uint64_t arg2, void* arg3, float arg4, uint64_t arg5, uint64_t arg6)
{
    Target_1406a1400* target = wrapper->target;
    if (!target)
        std::_Xbad_function_call();
    target->unk10(&arg2, arg3, &arg4, &arg5, &arg6);
}
}   // namespace f4m_1406a1400

// @f4 0x1406a1460
namespace f4m_1406a1460 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142ceccd8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfActorValueInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfActorValueInfo(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142ceccd8;
    FUN_140151c30(98);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1406a1460

// @f4 0x1406a14d0
namespace f4m_1406a14d0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142ceccd8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfActorValueInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfActorValueInfo(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142ceccd8;
    FUN_140151c30(98);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1406a14d0

// @f4 0x1406a1540
namespace f4m_1406a1540 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cedc18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406a1540(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cedc18;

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
}   // namespace f4m_1406a1540

// @f4 0x1406a1590
namespace f4m_1406a1590 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cedbd8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406a1590(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cedbd8;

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
}   // namespace f4m_1406a1590

// @f4 0x1406a15e0
namespace f4m_1406a15e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cedc18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406a15e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cedc18;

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
}   // namespace f4m_1406a15e0

// @f4 0x1406a1630
namespace f4m_1406a1630 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cedbd8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406a1630(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cedbd8;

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
}   // namespace f4m_1406a1630

// @f4 0x1406a1680
namespace f4m_1406a1680 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14069f4b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406a1680(void* object, uint32_t flags)
{
    FUN_14069f4b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406a1680

// @f4 0x1406a16e0
namespace f4m_1406a16e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1406a16e0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1406a16e0

// @f4 0x1406a1740
namespace f4m_1406a1740 {
struct ActorValueInfo;  // ActorValueInfo

// BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>
struct ActorValueInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActorValueInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ActorValueInfo*));
}
}   // namespace f4m_1406a1740

// @f4 0x1406a1780
namespace f4m_1406a1780 {
struct ActorValueInfo;  // ActorValueInfo

// BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>
struct ActorValueInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ActorValueInfoPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406a1780

// @f4 0x1406a17b0
namespace f4m_1406a17b0 {
struct MemoryManager;
struct ActorValueInfo;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
ActorValueInfo* FUN_14069f380(void* storage);

ActorValueInfo* FUN_1406a17b0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x190, 0, false);
    return storage ? FUN_14069f380(storage) : 0;
}
}   // namespace f4m_1406a17b0

// @f4 0x1406a1810
namespace f4m_1406a1810 {
extern const char DAT_142c4bb83[]; // ""

// Reasoned: the name at 0x68, or "" when there is none.
struct FUN_1406a1810_Object
{
    const char* FUN_1406a1810() const;

    uint8_t     unk00[0x68];
    const char* name; // 0x68
};

const char* FUN_1406a1810_Object::FUN_1406a1810() const
{
    return (uintptr_t)name >= 1 ? name : DAT_142c4bb83;
}
}   // namespace f4m_1406a1810

// @f4 0x1406a1830
namespace f4m_1406a1830 {
// Reasoned: the name length (0x70), measured from the text (0x68) when not cached (0xffff).
struct FUN_1406a1830_Name
{
    size_t FUN_1406a1830() const;

    uint8_t     unk00[0x68];
    const char* text;   // 0x68
    uint16_t    length; // 0x70
};

size_t FUN_1406a1830_Name::FUN_1406a1830() const
{
    if (length == 0xffff)
        return strlen(text);
    return length;
}
}   // namespace f4m_1406a1830

// @f4 0x1406a1860
namespace f4m_1406a1860 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class ActorValueInfo;

const ENUM_FORM_ID kAVIF = static_cast<ENUM_FORM_ID>(0x62);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<ActorValueInfo, kAVIF>*)
{
    return kAVIF;
}
}   // namespace f4m_1406a1860

// @f4 0x1406a1870
namespace f4m_1406a1870 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1406a1870(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406a1870

// @f4 0x1406a1880
namespace f4m_1406a1880 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class ActorValueInfo;

const OBJECT_CATEGORY_TYPE kActorValueInfoObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(4);
typedef ConcreteObjectFormFactory<
    ActorValueInfo, static_cast<ENUM_FORM_ID>(0x62),
    static_cast<OBJECT_TYPE>(119), kActorValueInfoObjectCategory> ActorValueInfoObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const ActorValueInfoObjectFactory*)
{
    return kActorValueInfoObjectCategory;
}
}   // namespace f4m_1406a1880

// @f4 0x1406a1890
namespace f4m_1406a1890 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1406a1890(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406a1890

// @f4 0x1406a18a0
namespace f4m_1406a18a0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class ActorValueInfo;

const OBJECT_TYPE kActorValueInfoObjectType = static_cast<OBJECT_TYPE>(119);
typedef ConcreteObjectFormFactory<
    ActorValueInfo, static_cast<ENUM_FORM_ID>(0x62),
    kActorValueInfoObjectType, static_cast<OBJECT_CATEGORY_TYPE>(4)> ActorValueInfoObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const ActorValueInfoObjectFactory*)
{
    return kActorValueInfoObjectType;
}
}   // namespace f4m_1406a18a0

// @f4 0x1406a18b0
namespace f4m_1406a18b0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    unsigned char pad178;
    unsigned char pad179;
    unsigned char pad17a;
    unsigned char pad17b;
    unsigned int unk17c;
};

unsigned int FUN_1406a18b0(C* self)
{
    return self->unk17c;
}
}   // namespace f4m_1406a18b0

// @f4 0x1406a18c0
namespace f4m_1406a18c0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    unsigned int unk180;
};

unsigned int FUN_1406a18c0(C* self)
{
    return self->unk180;
}
}   // namespace f4m_1406a18c0

// @f4 0x1406a18d0
namespace f4m_1406a18d0 {
// An object with 32-bit flags at +0x16c.  src: reasoned name
struct Flags {
    char unknown000[0x16c];
    uint32_t bits;

    void FUN_1406a18d0(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::FUN_1406a18d0(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_1406a18d0

// @f4 0x1406a18f0
namespace f4m_1406a18f0 {
extern "C" void FUN_1406a1320(void* self);

struct Cls_1406a18f0 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void FUN_1406a18f0(Cls_1406a18f0* self, Cls_1406a18f0* other)
{
    FUN_1406a1320(reinterpret_cast<uint8_t*>(self) + 0x48);
    void* p = other->ptr18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != other);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        other->ptr18 = nullptr;
    }
    void* q = other->ptr18;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        bool flag = (q != other);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(q, flag);
        other->ptr18 = nullptr;
    }
}
}   // namespace f4m_1406a18f0

// @f4 0x1406a1950
namespace f4m_1406a1950 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142cedc58;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1406a1950(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142cedc58;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1406a1950

// @f4 0x1406a19c0
namespace f4m_1406a19c0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142cedc98;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1406a19c0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142cedc98;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1406a19c0

// @f4 0x1406a1a30
namespace f4m_1406a1a30 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<float (*)(const ActorValueOwner*, const ActorValueInfo&)>, std::allocator<std::function<float (const ActorValueOwner*, const ActorValueInfo&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct ActorValueFunctionFuncImpl
{
    virtual ActorValueFunctionFuncImpl* _Copy(void* where) = 0;
    virtual ActorValueFunctionFuncImpl* _Move(void* where) = 0;
    virtual float _Do_call(const void* owner, const void* info) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ActorValueFunctionFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ActorValueFunctionFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1406a1a30

// @f4 0x1406a1a90
namespace f4m_1406a1a90 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// std::function storage for a void(Actor*, const ActorValueInfo&, float, float, Actor*) callback.
class ActorValueCallbackImpl
{
public:
    virtual ActorValueCallbackImpl* _Copy(void* where) const;
    virtual void _Do_call(void* actor, const void* info, float oldValue, float delta, void* source);
    virtual const void* _Target_type() const;
    virtual const void* _Get() const;
    virtual void _Delete_this(bool deallocate);
    virtual ~ActorValueCallbackImpl();
};

// src: RTTI std::_Func_impl<...>, virtual slot 4 (_Delete_this)
void ActorValueCallbackImpl::_Delete_this(bool deallocate)
{
    this->~ActorValueCallbackImpl();
    if (deallocate) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
}
}   // namespace f4m_1406a1a90

// @f4 0x1406a1af0
namespace f4m_1406a1af0 {
// Reasoned: a stored callback (function pointer at 0x08).
struct FUN_1406a1af0_Callback
{
    void* unk00;
    void* (*function)(void* object, void* argument); // 0x08

    void* FUN_1406a1af0(void* const* object, void* argument) const;
};

void* FUN_1406a1af0_Callback::FUN_1406a1af0(void* const* object, void* argument) const
{
    return function(*object, argument);
}
}   // namespace f4m_1406a1af0

// @f4 0x1406a1b00
namespace f4m_1406a1b00 {
typedef uint64_t (*HelperCallback1406a1b00_36)(uint64_t, uint64_t, float, float, uint64_t);

void FUN_1406a1b00(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const float value111 = *reinterpret_cast<const float*>(arg4);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg6);
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg2);
    const float value411 = *reinterpret_cast<const float*>(arg5);
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    reinterpret_cast<HelperCallback1406a1b00_36>(value451)(value301, arg3, value111, value411, value191);
}
}   // namespace f4m_1406a1b00

// @f4 0x1406a1b80
namespace f4m_1406a1b80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406a1b80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406a1b80

// @f4 0x1406a1b90
namespace f4m_1406a1b90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406a1b90(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406a1b90

// @f4 0x1406a1ba0
namespace f4m_1406a1ba0 {
class NiPointer {
public:
    bool FUN_1406a1ba0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_1406a1ba0()
{
    return pointer == this;
}
}   // namespace f4m_1406a1ba0

// @f4 0x1406a1bb0
namespace f4m_1406a1bb0 {
class NiPointer {
public:
    bool FUN_1406a1bb0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_1406a1bb0()
{
    return pointer == this;
}
}   // namespace f4m_1406a1bb0

// @f4 0x1406a1bc0
namespace f4m_1406a1bc0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142cedc58;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1406a1bc0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142cedc58;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1406a1bc0

// @f4 0x1406a1c30
namespace f4m_1406a1c30 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142cedc98;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1406a1c30(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142cedc98;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1406a1c30

// @f4 0x1406a1ca0
namespace f4m_1406a1ca0 {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void FUN_1406a1ca0(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace f4m_1406a1ca0

// @f4 0x1406a1d00
namespace f4m_1406a1d00 {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void FUN_1406a1d00(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace f4m_1406a1d00

// @f4 0x1406a1d80
namespace f4m_1406a1d80 {
extern void* DAT_143734890;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143734890.
void* FUN_1406a1d80()
{
    return &DAT_143734890;
}
}   // namespace f4m_1406a1d80

// @f4 0x1406a1d90
namespace f4m_1406a1d90 {
extern void* DAT_1437348d8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437348d8.
void* FUN_1406a1d90()
{
    return &DAT_1437348d8;
}
}   // namespace f4m_1406a1d90

// @f4 0x1406a1da0
namespace f4m_1406a1da0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1406a1da0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1406a1da0

// @f4 0x1406a1dd0
namespace f4m_1406a1dd0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1406a1dd0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1406a1dd0

// @f4 0x1406a1e00
namespace f4m_1406a1e00 {
struct MemoryManager;
struct ListNode
{
    ListNode* next;
    ListNode* previous;
    void* value;
};
struct ListAllocator;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline ListNode* AllocateNodes(size_t count)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return static_cast<ListNode*>(
        FUN_141b0efd0(&DAT_1438cc980, count * sizeof(ListNode), 0, false));
}

ListNode* FUN_1406a1e00(ListAllocator*, size_t count)
{
    ListNode* nodes = 0;
    if (count)
    {
        if (count > size_t(-1) / sizeof(ListNode) || !(nodes = AllocateNodes(count)))
        {
            std::_Xbad_alloc();
        }
    }
    return nodes;
}
}   // namespace f4m_1406a1e00

// @f4 0x1406a1e70
namespace f4m_1406a1e70 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1406a1e70(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_1406a1e70

// @f4 0x1406a1ee0
namespace f4m_1406a1ee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1406a1ee0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1406a1ee0

// @f4 0x1406a1f20
namespace f4m_1406a1f20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1406a1f20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1406a1f20

// @f4 0x1406a1f60
namespace f4m_1406a1f60 {
class ActorValueOwner;

bool FUN_1406a1f60(const ActorValueOwner*)
{
    return false;
}
}   // namespace f4m_1406a1f60

// @f4 0x1406a1f70
namespace f4m_1406a1f70 {
struct FUN_1406a1f70_Target;
void FUN_14069f6a0(FUN_1406a1f70_Target* target, float value);

// Reasoned: passes this object's value (virtual at 0x08) to the target.
class FUN_1406a1f70_Object
{
public:
    virtual void  Unk000();
    virtual float GetValue(); // 0x08

    void FUN_1406a1f70(FUN_1406a1f70_Target* target);
};

void FUN_1406a1f70_Object::FUN_1406a1f70(FUN_1406a1f70_Target* target)
{
    FUN_14069f6a0(target, GetValue());
}
}   // namespace f4m_1406a1f70

// @f4 0x1406a1fb0
namespace f4m_1406a1fb0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a1fb0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a1fb0
