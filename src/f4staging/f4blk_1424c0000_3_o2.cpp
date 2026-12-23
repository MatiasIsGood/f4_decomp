// src/f4staging/f4blk_1424c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include <new>

// @f4 0x1424c3020
namespace f4m_1424c3020 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_1424c3020

// @f4 0x1424c3070
namespace f4m_1424c3070 {
extern const uint8_t DAT_14302e680;
extern const uint8_t DAT_14302e6c0;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_1424c3070(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_14302e680;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_14302e6c0;
    return factory;
}
}   // namespace f4m_1424c3070

// @f4 0x1424c3130
namespace f4m_1424c3130 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1424c3130(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1424c3130

// @f4 0x1424c3290
namespace f4m_1424c3290 {
extern "C" {
    void FUN_142488de0(void* param1);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint32_t unk_field_0x30;
};

TargetObject* FUN_1424c3290(TargetObject* self, TargetObject* source) {
    FUN_142488de0(self);
    uint32_t val = source->unk_field_0x30;
    self->unk_field_0x30 = val;
    return self;
}
}   // namespace f4m_1424c3290

// @f4 0x1424c32c0
namespace f4m_1424c32c0 {
void FUN_142488da0(void* object);

// Sets up the common part (FUN_142488da0), stores the value at +0x30 and the two low flag bits of the byte at +0x2B;
// returns the object.
char* FUN_1424c32c0(char* object, uint32_t flags, float value)
{
    FUN_142488da0(object);
    *reinterpret_cast<float*>(object + 0x30) = value;
    object[0x2B] &= ~3;
    object[0x2B] |= static_cast<char>(flags);
    return object;
}
}   // namespace f4m_1424c32c0

// @f4 0x1424c3360
namespace f4m_1424c3360 {
extern void FUN_1424891c0(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_1424c3360(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1424891c0(data);
                data += 0x38;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_1424c3360

// @f4 0x1424c3460
namespace f4m_1424c3460 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1424c3460 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1424c3460 {
    RefCounted1424c3460* object;

    SmartPointer1424c3460* FUN_1424c3460(const SmartPointer1424c3460& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1424c3460* SmartPointer1424c3460::FUN_1424c3460(const SmartPointer1424c3460& other)
{
    RefCounted1424c3460* newObject = other.object;
    RefCounted1424c3460* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1424c3460

// @f4 0x1424c34a0
namespace f4m_1424c34a0 {
struct SharedRefCount_1424c34a0 {
    virtual void unk00(int flags);

    long refCount;     
};

struct ValueRecord_1424c34a0 {
    uint32_t x;            
    uint32_t y;            
    uint32_t z;            
    uint32_t unk0C;        
    uint32_t unk10_pad;    
    uint32_t unk14;        
    uint32_t unk18;        
    uint8_t flag;          
};

ValueRecord_1424c34a0* FUN_1424c34a0(ValueRecord_1424c34a0* dest, ValueRecord_1424c34a0* src)
{
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;

    SharedRefCount_1424c34a0* incoming = *(SharedRefCount_1424c34a0**)&src->unk10_pad;
    SharedRefCount_1424c34a0* current = *(SharedRefCount_1424c34a0**)&dest->unk10_pad;
    if (incoming != current) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *(SharedRefCount_1424c34a0**)&dest->unk10_pad = incoming;
        if (current != 0) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->unk00(1);
            }
        }
    }

    dest->unk18 = src->unk18;
    dest->flag = src->flag;
    return dest;
}
}   // namespace f4m_1424c34a0

// @f4 0x1424c3510
namespace f4m_1424c3510 {
extern "C" void FUN_1406d84d0(void* ptr);

struct RefCounted_1424c3510 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

struct Cls_1424c3510 {
    void* ptr;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" Cls_1424c3510* FUN_1424c3510(Cls_1424c3510* self, Cls_1424c3510* other)
{
    RefCounted_1424c3510* rax = static_cast<RefCounted_1424c3510*>(other->ptr);
    void* rcx = self->ptr;
    if (rcx != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rcx != nullptr) {
            FUN_1406d84d0(rcx);
        }
    }
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk10 = other->unk10;
    self->unk14 = other->unk14;
    return self;
}
}   // namespace f4m_1424c3510

// @f4 0x1424c3590
namespace f4m_1424c3590 {
extern "C" {
    void FUN_1424891f0(void* param1);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint32_t unk_field_0x30;
};

TargetObject* FUN_1424c3590(TargetObject* self, TargetObject* source) {
    FUN_1424891f0(self);
    uint32_t val = source->unk_field_0x30;
    self->unk_field_0x30 = val;
    return self;
}
}   // namespace f4m_1424c3590

// @f4 0x1424c3620
namespace f4m_1424c3620 {
class BSPathingRequest;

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
//   AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424c3620

// @f4 0x1424c3670
namespace f4m_1424c3670 {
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

class BSPathingRequest;

// Interface for objects that create instances of T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() const = 0;
};

// Factory registered for pathing requests.
class PathingRequestFactory : public IBSTCreator<BSPathingRequest>
{
public:
    virtual BSPathingRequest* Create() const;

    PathingRequestFactory* FUN_1424c3670(uint32_t flags);
};

// Deleting destructor: destroys the factory and frees it when asked to.
PathingRequestFactory* PathingRequestFactory::FUN_1424c3670(uint32_t flags)
{
    this->PathingRequestFactory::~PathingRequestFactory();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1424c3670

// @f4 0x1424c36c0
namespace f4m_1424c36c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424c36c0(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::FUN_1424c36c0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424c36c0

// @f4 0x1424c3710
namespace f4m_1424c3710 {
class BSPathingRequest;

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
//   BSTDerivedCreator<BSPathingRequest, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424c3710

// @f4 0x1424c3760
namespace f4m_1424c3760 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424c2110(void*, int);

void* FUN_1424c3760(void* apArg1, int apArg2)
{
    FUN_1424c2110(apArg1, apArg2);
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
}   // namespace f4m_1424c3760

// @f4 0x1424c37c0
namespace f4m_1424c37c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142520460(void*, int);

void* FUN_1424c37c0(void* apArg1, int apArg2)
{
    FUN_142520460(apArg1, apArg2);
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
}   // namespace f4m_1424c37c0

// @f4 0x1424c3820
namespace f4m_1424c3820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142520570(void*, int);

void* FUN_1424c3820(void* apArg1, int apArg2)
{
    FUN_142520570(apArg1, apArg2);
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
}   // namespace f4m_1424c3820

// @f4 0x1424c3880
namespace f4m_1424c3880 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void FUN_142488de0(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_1424c3880 {
    void* vftable;
    void* m_pArray;
};

struct Elem_1424c3880 {
    uint8_t m_o0[0x30];
    uint32_t m_o30;
    uint8_t m_o34[0x4];
};

struct Array_1424c3880 {
    void* m_o0;
    uint32_t m_o8;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t FUN_1424c3880(Array_1424c3880* pThis, const Elem_1424c3880* pSrc) {
    BSTArrayAllocatorFunctor_1424c3880 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_pArray = pThis;

    uint32_t idx = FUN_141b10d80(&pThis->m_o10, &functor, pThis->m_o8, 0x38);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        Elem_1424c3880* pElem = reinterpret_cast<Elem_1424c3880*>(
            reinterpret_cast<uint8_t*>(pThis->m_o0) + static_cast<size_t>(idx) * 0x38);
        if (pElem != nullptr) {
            FUN_142488de0(pElem, pSrc);
            pElem->m_o30 = pSrc->m_o30;
        }
    }

    return idx;
}
}   // namespace f4m_1424c3880

// @f4 0x1424c3920
namespace f4m_1424c3920 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424c3920Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown1424c3920NavmeshInfo;
class Unknown1424c3920Navmeshes;
class Unknown1424c3920Cell;

// A point on the navmesh.  src: PC_PDB_2019 BSPathingLocation, f4decomp_symbols.json (constructor)
class BSPathingLocation {
public:
    BSPathingLocation() throw();

    void SetClientData(uint8_t value) { uiClientData = (uiClientData & 0xfc) | value; }

    float x;
    float y;
    float z;
    const Unknown1424c3920NavmeshInfo* pNavMesh;
    const Unknown1424c3920Navmeshes* pNavMeshes;
    Unknown1424c3920Cell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// The start of a path: a location and a tangent.  src: PC_PDB_2019 BSPathingStart
class Unknown1424c3920Start {
public:
    Unknown1424c3920Start()
    {
        tangent = FLT_MAX;
        location.SetClientData(0);
    }

    BSPathingLocation location;
    float tangent;
};

// A BSTArray of path starts on the heap allocator.
class Unknown1424c3920Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default-constructed start and returns its index.
    // src: PC_PDB_2019 0x1424c3920 (BSTArray<BSPathingStart,BSTArrayHeapAllocator>::Add)
    uint32_t FUN_1424c3920();
};

uint32_t Unknown1424c3920Array::FUN_1424c3920()
{
    Unknown1424c3920Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1424c3920Start));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown1424c3920Start*>(data) + index) Unknown1424c3920Start();
    }
    return index;
}
}   // namespace f4m_1424c3920

// @f4 0x1424c39b0
namespace f4m_1424c39b0 {
struct BSPathingStart;  // BSPathingStart

// BSTArray<BSPathingStart, BSTArrayHeapAllocator>
struct BSPathingStartArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingStartArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BSPathingStart) */);
}
}   // namespace f4m_1424c39b0

// @f4 0x1424c39f0
namespace f4m_1424c39f0 {
// An element of the start array occupies 0x38 bytes; only the fields written here need names.
struct BSPathingStartStub {
    char reserved0[0x2b];
    unsigned char flags;
    char reserved1[4];
    float distance;
    char reserved2[4];
};

// Default constructor of BSPathingLocation; bound to its address in the shared symbol map.
void FUN_142488da0(BSPathingStartStub* item);

struct PathArrayView {
    BSPathingStartStub* data;
};

void FUN_1424c39f0(PathArrayView* array, unsigned int start, unsigned int count) {
    BSPathingStartStub* item = array->data + start;
    for (unsigned int i = 0; i < count; ++i) {
        if (item) {
            FUN_142488da0(item);
            float* distance = &item->distance;
            unsigned char* flags = &item->flags;
            *distance = FLT_MAX;
            *flags = static_cast<unsigned char>(*flags & 0xfc);
        }
        ++item;
    }
}
}   // namespace f4m_1424c39f0

// @f4 0x1424c3a40
namespace f4m_1424c3a40 {
class BSFixedString;
class FactoryManager_1424c3a40;

class FactoryCreator_1424c3a40
{
public:
    virtual ~FactoryCreator_1424c3a40();
    virtual void* Create();
};

FactoryManager_1424c3a40* FUN_140f23f40();
FactoryCreator_1424c3a40* FUN_1424c3c10(FactoryManager_1424c3a40* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1424c3a40(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1424c3a40* creator = FUN_1424c3c10(FUN_140f23f40(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1424c3a40

// @f4 0x1424c3a80
namespace f4m_1424c3a80 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* FUN_1424c1f50(void* memory);  // BSPathingRequest's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<BSPathingRequest, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new BSPathingRequest on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<BSPathingRequest, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x140, 0, false);
    if (memory) {
        return FUN_1424c1f50(memory);
    }
    return 0;
}
}   // namespace f4m_1424c3a80

// @f4 0x1424c3ad0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1424c3ad0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_1424c3ad0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1424c3ad0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1424c3af0
namespace f4m_1424c3af0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1424c3b60(void*);

void FUN_1424c3af0(Object* apArg1)
{
    FUN_1424c3b60(&apArg1->m8);
}
}   // namespace f4m_1424c3af0

// @f4 0x1424c3b00
namespace f4m_1424c3b00 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1424c3b00(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1424c3b00(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1424c3b00

// @f4 0x1424c3b60
namespace f4m_1424c3b60 {
struct HashEntry_1424c3b60
{
    uint32_t key;                     // 0x00
    uint32_t pad04;
    uint64_t value;                   // 0x08
    HashEntry_1424c3b60* next;        // 0x10
};

struct HashTable_1424c3b60
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    HashEntry_1424c3b60* sentinel;    // 0x10
    char pad18[0x600];
    HashEntry_1424c3b60* entries;     // 0x618
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_1424c3b60* Find_1424c3b60(HashTable_1424c3b60* table, HashEntry_1424c3b60* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_1424c3b60* result = 0;
    if (entries)
    {
        HashEntry_1424c3b60* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool FUN_1424c3b60(HashTable_1424c3b60* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry_1424c3b60* entry = Find_1424c3b60(table, table->entries, hash, key);
    bool found = entry ? true : false;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_1424c3b60

// @f4 0x1424c3c10
namespace f4m_1424c3c10 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_1424c3c10 { uint32_t key; void* value; ScatterEntry_1424c3c10* next; };

struct ScatterTable_1424c3c10 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1424c3c10* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_1424c3c10* entries;

    __forceinline ScatterEntry_1424c3c10* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        ScatterEntry_1424c3c10* result = 0;
        if (entries) {
            ScatterEntry_1424c3c10* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1424c3c10 {
    uint8_t pad0[0x8];
    ScatterTable_1424c3c10 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1424c3c10(Owner_1424c3c10* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_1424c3c10* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1424c3c10

// @f4 0x1424c3cf0
namespace f4m_1424c3cf0 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPathingAvoidNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 36  /* sizeof(BSPathingAvoidNode) */);
}
}   // namespace f4m_1424c3cf0

// @f4 0x1424c3d40
namespace f4m_1424c3d40 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_146593ea4;
extern uint32_t DAT_146593eb0;
extern StaticObject DAT_146593ea8;
extern char DAT_14302e638;
extern void DAT_142c021b0();

void FUN_142936bcc(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* FUN_1424c3d40()
{
    int state = BeginInit(&DAT_146593ea4);
    if ((DAT_146593eb0 & 1) == 0) {
        DAT_146593eb0 |= 1;
        DAT_146593ea8.vtable = &DAT_14302e638;
        FUN_142936bcc(DAT_142c021b0);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_146593ea4 = 2;
    }
    return &DAT_146593ea8;
}
}   // namespace f4m_1424c3d40

// @f4 0x1424c3e00
namespace f4m_1424c3e00 {
struct BSStream_1424c3e00 {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream_1424c3e00*, uint32_t&))vtbl[4])(this, out);
    }
};

struct PathingObj_1424c3e00 {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream_1424c3e00* stream) {
        ((void (*)(PathingObj_1424c3e00*, BSStream_1424c3e00*))vtbl[8])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(PathingObj_1424c3e00*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator_1424c3e00 {
    void (**vtbl)(void);
    __forceinline PathingObj_1424c3e00* Create() {
        return ((PathingObj_1424c3e00* (*)(Creator_1424c3e00*))vtbl[1])(this);
    }
};

struct FactoryEntry_1424c3e00 {
    uint32_t key;
    uint32_t unk04;
    Creator_1424c3e00* creator;
    FactoryEntry_1424c3e00* next;
};

struct FactoryManager_1424c3e00 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry_1424c3e00* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry_1424c3e00* entries;

    __forceinline FactoryEntry_1424c3e00* Find(uint32_t key, uint32_t hash) {
        FactoryEntry_1424c3e00* found = 0;
        if (entries != 0) {
            FactoryEntry_1424c3e00* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr_1424c3e00 {
    PathingObj_1424c3e00* ptr;

    __forceinline void Assign(PathingObj_1424c3e00* p) {
        PathingObj_1424c3e00* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            PathingObj_1424c3e00* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager_1424c3e00& FUN_140f23f40();
void FUN_141b107a0(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x1424c3e00
bool Read_1424c3e00(BSStream_1424c3e00* stream, SmartPtr_1424c3e00& outPtr) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        PathingObj_1424c3e00* created = 0;
        FactoryManager_1424c3e00& mgr = FUN_140f23f40();
        uint32_t crc;
        FUN_141b107a0(crc, typeId, 0);
        FactoryEntry_1424c3e00* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        outPtr.Assign(created);
        outPtr.ptr->Read(stream);
    } else {
        outPtr.Clear();
    }
    return true;
}
}   // namespace f4m_1424c3e00

// @f4 0x1424c3f20
namespace f4m_1424c3f20 {
void FUN_1424c3f20(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 36);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1424c3f20

// @f4 0x1424c3f80
namespace f4m_1424c3f80 {
struct Node {
    uint32_t a; // +0x0
    uint32_t b; // +0x4
    uint32_t c; // +0x8
    uint32_t d; // +0xc
    uint32_t e; // +0x10
    uint32_t f; // +0x14
    uint32_t g; // +0x18
    uint32_t h; // +0x1c
    uint32_t i; // +0x20
};

struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    Node* ptr; // +0x0
    Iter(Node* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter FUN_1424c3f80(const VoltIter& it);
};

Iter NodeArray::FUN_1424c3f80(const VoltIter& it)
{
    uint32_t index = (uint32_t)(((__int64)it.ptr - (__int64)data) / (__int64)sizeof(Node));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(Node));
        --size;
    }
    return Iter(size == 0 ? 0 : (Node*)data + index);
}
}   // namespace f4m_1424c3f80
