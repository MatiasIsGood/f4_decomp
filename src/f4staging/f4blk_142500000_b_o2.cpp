// src/f4staging/f4blk_142500000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14250b030
namespace f4m_14250b030 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_14250b030(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_14250b030

// @f4 0x14250b0a0
namespace f4m_14250b0a0 {
struct Stream_14250b0a0 {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Passes the three 32-bit values of the point through the stream's second virtual function; answers true.
bool FUN_14250b0a0(Stream_14250b0a0* stream, uint32_t* point)
{
    stream->Transfer(point);
    stream->Transfer(point + 1);
    stream->Transfer(point + 2);
    return true;
}
}   // namespace f4m_14250b0a0

// @f4 0x14250b0e0
namespace f4m_14250b0e0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source14250b0e0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_14250b0e0(Source14250b0e0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_14250b0e0

// @f4 0x14250b100
namespace f4m_14250b100 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source14250b100 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_14250b100(Source14250b100* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_14250b100

// @f4 0x14250b130
namespace f4m_14250b130 {
struct FUN_140281900_Struct
{
    void** vtable;
};

typedef void (*FUN_140281900_VFunc)(void*, float);

extern "C" bool FUN_14250b130(FUN_140281900_Struct* self, float* values)
{
    FUN_140281900_VFunc fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[0]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[1]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[2]);
    return true;
}
}   // namespace f4m_14250b130

// @f4 0x14250b190
namespace f4m_14250b190 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentPathFollowerStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementAgentPathFollowerStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementAgentPathFollowerStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_14250b190

// @f4 0x14250b1e0
namespace f4m_14250b1e0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentPathFollowerStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_14250b1e0

// @f4 0x14250b230
namespace f4m_14250b230 {
// Vtables stored into the object during construction.
extern void* DAT_143030c40;
extern void* DAT_143030c80;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_14250b230(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143030c40;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143030c80;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_14250b230

// @f4 0x14250b2a0
namespace f4m_14250b2a0 {
class ICheckEndReachedFunctor;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<ICheckEndReachedFunctor*>: a BSTArray<ICheckEndReachedFunctor*, BSScrapArrayAllocator>.
class ICheckEndReachedFunctorPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    ICheckEndReachedFunctorPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ICheckEndReachedFunctorPtrScrapArray* ICheckEndReachedFunctorPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(ICheckEndReachedFunctor*));
    return this;
}
}   // namespace f4m_14250b2a0

// @f4 0x14250b310
namespace f4m_14250b310 {
class ICheckEndReachedFunctor;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ICheckEndReachedFunctor*, BSScrapArrayAllocator>
class ICheckEndReachedFunctorPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    ICheckEndReachedFunctorPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ICheckEndReachedFunctorPtrScrapBSTArray* ICheckEndReachedFunctorPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(ICheckEndReachedFunctor*));
    return this;
}
}   // namespace f4m_14250b310

// @f4 0x14250b390
namespace f4m_14250b390 {
extern "C" {
    void FUN_14250b390_Callee(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* FUN_14250b390(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        
        
        
        
        
        void** vtable = *(void***)value;
        void (*func)(void*) = (void (*)(void*))vtable[2]; 
        func(value);
    }
    return self;
}
}   // namespace f4m_14250b390

// @f4 0x14250b3d0
namespace f4m_14250b3d0 {
extern "C" void FUN_141b10d00(void* self);
extern "C" bool FUN_141b10d50(void* self, void* functor, unsigned int count, unsigned int elemSize);
extern "C" unsigned int FUN_141b10d80(void* self, void* functor, unsigned int count, unsigned int elemSize);
extern "C" char DAT_143030cb0[];
extern "C" char DAT_142c49db8[];

struct Functor {
    void* m_vtable;
    void* m_owner;
    Functor(void* owner, const char* vt) : m_vtable((void*)vt), m_owner(owner) {}
};

struct Mapper {
    char m_data[0x100];

    // src: PC_PDB_2019 0x14250b3d0
    Mapper(const void* apFirst, const void* apSecond, const void* apThird);
};

// src: PC_PDB_2019 0x14250b3d0
Mapper::Mapper(const void* apFirst, const void* apSecond, const void* apThird) {
    const void* first = apFirst;
    const void* second = apSecond;
    const void* third = apThird;
    char* self = (char*)this;
    char* arr = self + 8;
    *(void**)self = DAT_143030cb0;
    *(void**)(arr + 0) = 0;
    *(void**)(arr + 8) = 0;
    *(int*)(arr + 0x10) = 0;
    FUN_141b10d00(arr + 0x18);

    const char* vt = DAT_142c49db8;
    {
        Functor f(arr, vt);
        FUN_141b10d50(arr + 0x18, &f, 3, 8);
    }
    {
        Functor f(arr, vt);
        unsigned int idx = FUN_141b10d80(arr + 0x18, &f, *(unsigned int*)(arr + 0x10), 8);
        if (idx != 0xffffffffu) {
            void** slot = *(void***)(arr + 8) + idx;
            if (slot) *slot = (void*)first;
        }
    }
    {
        Functor f(arr, vt);
        unsigned int idx = FUN_141b10d80(arr + 0x18, &f, *(unsigned int*)(arr + 0x10), 8);
        if (idx != 0xffffffffu) {
            void** slot = *(void***)(arr + 8) + idx;
            if (slot) *slot = (void*)second;
        }
    }
    {
        Functor f(arr, vt);
        unsigned int idx = FUN_141b10d80(arr + 0x18, &f, *(unsigned int*)(arr + 0x10), 8);
        if (idx != 0xffffffffu) {
            void** slot = *(void***)(arr + 8) + idx;
            if (slot) *slot = (void*)third;
        }
    }
}
}   // namespace f4m_14250b3d0

// @f4 0x14250b620
namespace f4m_14250b620 {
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

    void FUN_14250b620();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14250b620()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14250b620

// @f4 0x14250b650
namespace f4m_14250b650 {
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

    void FUN_14250b650();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14250b650()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14250b650

// @f4 0x14250b690
namespace f4m_14250b690 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_142536d40(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14250b690 {
    volatile long refCount;
    uint8_t unk04[0x16c];
    uint8_t unk170[0x8];
};

extern "C" void FUN_14250b690(Cls_14250b690** self)
{
    Cls_14250b690* obj = *self;
    if (obj == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    FUN_141b41e60(obj->unk170);
    FUN_142536d40(obj->unk04);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_14250b690

// @f4 0x14250b700
namespace f4m_14250b700 {
extern char DAT_143030cb0[];

void FUN_141b114b0(void*);
void FUN_141b10fc0(void*);
void FUN_142567940(void*);

struct CheckEndReachedFunctorMapperItems : public BSScrapArrayAllocator
{
    uint32_t size;

    ~CheckEndReachedFunctorMapperItems()
    {
        if (this->data != 0) {
            FUN_141b114b0(this);
            this->size = 0;
        }
        FUN_141b10fc0(&this->size);
    }
};

class CheckEndReachedFunctorMapper
{
public:
    void* vftable;
    CheckEndReachedFunctorMapperItems items;

    void FUN_14250b700();
};

void CheckEndReachedFunctorMapper::FUN_14250b700()
{
    ((void**)this)[0] = (void*)&DAT_143030cb0;
    this->items.~CheckEndReachedFunctorMapperItems();
    FUN_142567940(this);
}
}   // namespace f4m_14250b700

// @f4 0x14250b770
namespace f4m_14250b770 {
extern "C" void FUN_14249c4f0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14250b770 {
    volatile long refCount;
};

struct VtblRef_14250b770 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_14250b770 {
    uint8_t unk00[0x20];
    VtblRef_14250b770* unk20;
    uint8_t unk28[1];
};

extern "C" void FUN_14250b770(Cls_14250b770* self)
{
    RefCounted_14250b770* rdi = *reinterpret_cast<RefCounted_14250b770**>(reinterpret_cast<uint8_t*>(self) + 0x28);
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            FUN_14249c4f0(rdi);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
        }
    }
    VtblRef_14250b770* rcx = self->unk20;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
}
}   // namespace f4m_14250b770

// @f4 0x14250b7f0
namespace f4m_14250b7f0 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x4 and +0x170.  src: reasoned name
struct Owner {
    char unknown000[0x4];
    First first;
    char unknown005[0x16b];
    Second second;

    void FUN_14250b7f0();
};

void FUN_141b41e60(Second* second);
void FUN_142536d40(First* first);

// Tears the members down, last first.
void Owner::FUN_14250b7f0()
{
    FUN_141b41e60(&second);
    FUN_142536d40(&first);
}
}   // namespace f4m_14250b7f0

// @f4 0x14250b820
namespace f4m_14250b820 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void FUN_14250c270(RefObject* object);

RefPtr* FUN_14250b820(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        FUN_14250c270(previous);
    }
    return self;
}
}   // namespace f4m_14250b820

// @f4 0x14250b950
namespace f4m_14250b950 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14250b950(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14250b950(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250b950

// @f4 0x14250b9a0
namespace f4m_14250b9a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class MovementAgent;

template<class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    IBSTCreator* FUN_14250b9a0(uint32_t deleteFlags);
};

template<>
IBSTCreator<MovementAgent>* IBSTCreator<MovementAgent>::FUN_14250b9a0(uint32_t deleteFlags)
{
    this->IBSTCreator::~IBSTCreator();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14250b9a0

// @f4 0x14250b9f0
namespace f4m_14250b9f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14250b9f0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14250b9f0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250b9f0

// @f4 0x14250ba40
namespace f4m_14250ba40 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementAgentPathFollowerStandard_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14250ba40

// @f4 0x14250ba90
namespace f4m_14250ba90 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void FUN_141b0f450(char*, unsigned int*);
    void FUN_141b0f2e0(char*, void*, bool);
    void FUN_141b10fc0(void*);
    void FUN_141b114b0(void*);
    void FUN_142567940(void*);
    extern char DAT_143030cb0[];
}

typedef struct {
    void* scrapHeap;
    void* data;
    unsigned int capacity;
    char pad[4];
} Alloc;

typedef struct {
    void* vptr;
    Alloc alloc;
    unsigned int size;
} Obj;

// src: PC_PDB_2019 0x14250ba90
void* CheckEndReachedFunctorMapper_scalar_deleting_destructor(Obj* obj, unsigned int flags)
{
    void** pv = &obj->vptr;
    unsigned int* pSize = &obj->size;
    *pv = DAT_143030cb0;
    if (obj->alloc.data != 0) {
        FUN_141b114b0(&obj->alloc);
        *pSize = 0;
    }
    FUN_141b10fc0(pSize);
    FUN_142567940(obj);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, obj, false);
    }
    return obj;
}
}   // namespace f4m_14250ba90

// @f4 0x14250bb20
namespace f4m_14250bb20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_142567900(void* object);

// src: RTTI (CheckGoalReachedFunctor, vtable slot 0 is its scalar deleting destructor)
class CheckGoalReachedFunctor
{
public:
	virtual ~CheckGoalReachedFunctor() { FUN_142567900(this); }

	void* FUN_14250bb20(unsigned int flags);
};

void* CheckGoalReachedFunctor::FUN_14250bb20(unsigned int flags)
{
	this->CheckGoalReachedFunctor::~CheckGoalReachedFunctor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250bb20

// @f4 0x14250bb80
namespace f4m_14250bb80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_142567900(void* object);

// src: RTTI (CheckParameterReachedFunctor, vtable slot 0 is its scalar deleting destructor)
class CheckParameterReachedFunctor
{
public:
	virtual ~CheckParameterReachedFunctor() { FUN_142567900(this); }

	void* FUN_14250bb80(unsigned int flags);
};

void* CheckParameterReachedFunctor::FUN_14250bb80(unsigned int flags)
{
	this->CheckParameterReachedFunctor::~CheckParameterReachedFunctor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250bb80

// @f4 0x14250bbe0
namespace f4m_14250bbe0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_142567900(void* object);

// src: RTTI (CheckStoppedMovingFunctor, vtable slot 0 is its scalar deleting destructor)
class CheckStoppedMovingFunctor
{
public:
	virtual ~CheckStoppedMovingFunctor() { FUN_142567900(this); }

	void* FUN_14250bbe0(unsigned int flags);
};

void* CheckStoppedMovingFunctor::FUN_14250bbe0(unsigned int flags)
{
	this->CheckStoppedMovingFunctor::~CheckStoppedMovingFunctor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250bbe0

// @f4 0x14250bc40
namespace f4m_14250bc40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142567940(void*, int);

void* FUN_14250bc40(void* apArg1, int apArg2)
{
    FUN_142567940(apArg1, apArg2);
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
}   // namespace f4m_14250bc40

// @f4 0x14250bca0
namespace f4m_14250bca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424ef0f0(void*, int);

void* FUN_14250bca0(void* apArg1, int apArg2)
{
    FUN_1424ef0f0(apArg1, apArg2);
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
}   // namespace f4m_14250bca0

// @f4 0x14250bd00
namespace f4m_14250bd00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementQueryPathFollowing, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryPathFollowing
{
public:
	virtual ~IMovementQueryPathFollowing() { FUN_1424ef0d0(this); }

	void* FUN_14250bd00(unsigned int flags);
};

void* IMovementQueryPathFollowing::FUN_14250bd00(unsigned int flags)
{
	this->IMovementQueryPathFollowing::~IMovementQueryPathFollowing();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250bd00

// @f4 0x14250bd60
namespace f4m_14250bd60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementSetPathFollowing, vtable slot 0 is its scalar deleting destructor)
class IMovementSetPathFollowing
{
public:
	virtual ~IMovementSetPathFollowing() { FUN_1424ef0d0(this); }

	void* FUN_14250bd60(unsigned int flags);
};

void* IMovementSetPathFollowing::FUN_14250bd60(unsigned int flags)
{
	this->IMovementSetPathFollowing::~IMovementSetPathFollowing();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250bd60

// @f4 0x14250bdc0
namespace f4m_14250bdc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030638[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14250bdc0(void** self, uint32_t flags) {
    *self = DAT_143030638;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14250bdc0

// @f4 0x14250be10
namespace f4m_14250be10 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Path-follower action interface.  src: RTTI
class IPathFollowerAction
{
public:
    virtual ~IPathFollowerAction() {}

    IPathFollowerAction* FUN_14250be10(uint32_t flags);
};

// Deleting destructor: tears down the interface and frees the object when asked to.
IPathFollowerAction* IPathFollowerAction::FUN_14250be10(uint32_t flags)
{
    this->IPathFollowerAction::~IPathFollowerAction();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14250be10

// @f4 0x14250be60
namespace f4m_14250be60 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class MovementAgentPathFollowerStandard
{
public:
    MovementAgentPathFollowerStandard* FUN_14250be60(uint32_t flags);
};

void FUN_142504300(MovementAgentPathFollowerStandard* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
MovementAgentPathFollowerStandard* MovementAgentPathFollowerStandard::FUN_14250be60(uint32_t flags)
{
    FUN_142504300(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14250be60

// @f4 0x14250bec0
namespace f4m_14250bec0 {
// FUN_141b41e60 releases a tracked form handle held by an object.
extern "C" void FUN_141b41e60(void* form);
// FUN_142536d40 tears down the subobject stored just after the header.
extern "C" void FUN_142536d40(void* subobject);
extern "C" void FUN_141b0f450(void* manager, BSSpinLock* lock);
extern "C" void FUN_141b0f2e0(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

// ReleaseSubobjectsAndFree: tears down the two owned subobjects of a tracked
// allocation and, when the caller requests it, returns that allocation to the
// global block manager.  // src: reasoned name
void* ReleaseSubobjectsAndFree(void* object, uint32_t flags)
{
    char* self = static_cast<char*>(object);
    FUN_141b41e60(self + 0x170);
    FUN_142536d40(self + 4);
    if (flags & 1) {
        if (DAT_1438cce00.owningThread != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14250bec0

// @f4 0x14250bf40
namespace f4m_14250bf40 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_14250bf40(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_14250bf40

// @f4 0x14250bfa0
namespace f4m_14250bfa0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_14250bfa0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_14250bfa0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_14250bfa0

// @f4 0x14250bfe0
namespace f4m_14250bfe0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14250bfe0(bool enable);
};

void NiCamera::FUN_14250bfe0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14250bfe0
