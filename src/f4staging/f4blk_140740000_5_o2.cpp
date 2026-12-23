// src/f4staging/f4blk_140740000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x1407450b0
namespace f4m_1407450b0 {
class TESForm;
class NavMesh;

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
ConcreteFormFactory<NavMesh, 76>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(76, this);
}
}   // namespace f4m_1407450b0

// @f4 0x140745390
namespace f4m_140745390 {
struct BSNavmeshInfo;  // BSNavmeshInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140745390();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshInfoPtrArray::FUN_140745390()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140745390

// @f4 0x1407454c0
namespace f4m_1407454c0 {
class TESForm;
class NavMesh;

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
ConcreteFormFactory<NavMesh, 76>::~ConcreteFormFactory()
{
    FUN_140151c30(76);
    FUN_140151af0(this);
}
}   // namespace f4m_1407454c0

// @f4 0x1407455b0
namespace f4m_1407455b0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1407455b0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1407455b0 {
    RefCounted1407455b0* object;

    SmartPointer1407455b0* FUN_1407455b0(const SmartPointer1407455b0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1407455b0* SmartPointer1407455b0::FUN_1407455b0(const SmartPointer1407455b0& other)
{
    RefCounted1407455b0* newObject = other.object;
    RefCounted1407455b0* oldObject = object;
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
}   // namespace f4m_1407455b0

// @f4 0x1407455f0
namespace f4m_1407455f0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1407455f0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1407455f0 {
    RefCounted1407455f0* object;

    SmartPointer1407455f0* FUN_1407455f0(const SmartPointer1407455f0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1407455f0* SmartPointer1407455f0::FUN_1407455f0(const SmartPointer1407455f0& other)
{
    RefCounted1407455f0* newObject = other.object;
    RefCounted1407455f0* oldObject = object;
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
}   // namespace f4m_1407455f0

// @f4 0x140745630
namespace f4m_140745630 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140745630(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140745630(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140745630

// @f4 0x140745670
namespace f4m_140745670 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140745670(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140745670

// @f4 0x1407456b0
namespace f4m_1407456b0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1407456b0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1407456b0

// @f4 0x1407456f0
namespace f4m_1407456f0 {
struct RefCounted_1407456f0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_1407456f0 {
    RefCounted_1407456f0* ptr;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" Cls_1407456f0* FUN_1407456f0(Cls_1407456f0* self, Cls_1407456f0* other)
{
    RefCounted_1407456f0* rax = other->ptr;
    RefCounted_1407456f0* rcx = self->ptr;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                typedef void (*Fn)(RefCounted_1407456f0*, int);
                reinterpret_cast<Fn>(rcx->vtable[0])(rcx, 1);
            }
        }
    }
    self->unk08 = other->unk08;
    return self;
}
}   // namespace f4m_1407456f0

// @f4 0x140745770
namespace f4m_140745770 {
struct RefCounted_1407456f0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_1407456f0 {
    RefCounted_1407456f0* ptr;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" Cls_1407456f0* FUN_140745770(Cls_1407456f0* self, Cls_1407456f0* other)
{
    RefCounted_1407456f0* rax = other->ptr;
    RefCounted_1407456f0* rcx = self->ptr;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                typedef void (*Fn)(RefCounted_1407456f0*, int);
                reinterpret_cast<Fn>(rcx->vtable[0])(rcx, 1);
            }
        }
    }
    self->unk08 = other->unk08;
    return self;
}
}   // namespace f4m_140745770

// @f4 0x140745c20
namespace f4m_140745c20 {
void FUN_140748940(void*);

int FUN_140745c20(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_140748940(v1);
    return 1;
}
}   // namespace f4m_140745c20

// @f4 0x140745c40
namespace f4m_140745c40 {
void FUN_140036d30(void*);

int FUN_140745c40(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_140036d30(v1);
    return 1;
}
}   // namespace f4m_140745c40

// @f4 0x140745c60
namespace f4m_140745c60 {
void FUN_1400b5d00(void* apThis, void* apA, void* apB);

int FUN_140745c60(char** apThis, void* apA)
{
	FUN_1400b5d00(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace f4m_140745c60

// @f4 0x140745c80
namespace f4m_140745c80 {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void FUN_1400b5d00(uint8_t* field, void* source, void* other);

int FUN_140745c80(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    FUN_1400b5d00(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace f4m_140745c80

// @f4 0x140745cb0
namespace f4m_140745cb0 {
struct Vec3_140745cb0 {
    float x, y, z;
    Vec3_140745cb0() {}
    Vec3_140745cb0(const Vec3_140745cb0& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Scaled_140745cb0 {
    char pad[0x30];
    float body[3];
    float scale;
};

void FUN_141b92030(Scaled_140745cb0* obj, float* body, int flag, Vec3_140745cb0* scaled, Vec3_140745cb0* original);

struct Ref_140745cb0 {
    Scaled_140745cb0* object;

    int FUN_140745cb0(Vec3_140745cb0* v);
};

int Ref_140745cb0::FUN_140745cb0(Vec3_140745cb0* v)
{
    Scaled_140745cb0* obj = object;
    Vec3_140745cb0 scaled(*v);
    float scale = obj->scale;
    scaled.x *= scale;
    scaled.y *= scale;
    scaled.z *= scale;
    FUN_141b92030(obj, obj->body, 1, &scaled, v);
    return 1;
}
}   // namespace f4m_140745cb0

// @f4 0x140745d40
namespace f4m_140745d40 {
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

void* FUN_140745d40(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140745d40

// @f4 0x140745d90
namespace f4m_140745d90 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* block, bool aligned);

// The vtable of ConcreteFormFactory<NavMesh, 76>.  src: RTTI
extern const void* DAT_142cfe818[];

// Clears the factory registered for a form type.
void FUN_140151c30(uint8_t formType);

// The factory that makes NavMesh forms (form type 76).
struct NavMeshFormFactory {
    const void* const* vtable;  // 00

    NavMeshFormFactory* FUN_140745d90(uint32_t flags);
};

// The base factory destructor.
void FUN_140151af0(NavMeshFormFactory* factory);

// Deleting destructor: unregisters the NavMesh factory, runs the base destructor and frees the object when asked.
NavMeshFormFactory* NavMeshFormFactory::FUN_140745d90(uint32_t flags)
{
    vtable = DAT_142cfe818;
    FUN_140151c30(76);
    FUN_140151af0(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140745d90

// @f4 0x140745e00
namespace f4m_140745e00 {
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

void* FUN_140745e00(void** self, uint32_t flags) {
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
}   // namespace f4m_140745e00

// @f4 0x140745e70
namespace f4m_140745e70 {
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

void* FUN_140745e70(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140745e70

// @f4 0x140745ee0
namespace f4m_140745ee0 {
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

void* FUN_140745ee0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140745ee0

// @f4 0x140745f50
namespace f4m_140745f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14073da30(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140745f50(void* apArg1, int apArg2)
{
    FUN_14073da30(apArg1, apArg2);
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
}   // namespace f4m_140745f50

// @f4 0x140745ff0
namespace f4m_140745ff0 {
// The same machine code as BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::Add(hknpMotionPropertiesId&) (0x141d884b0); the declarations below are named after that copy's types.

// hknpMotionPropertiesId
struct HknpMotionPropertiesId {
    HknpMotionPropertiesId(const HknpMotionPropertiesId& other)
    {
        value0 = other.value0;
    }

    uint16_t value0;
};
class ScrapHeap;

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
struct HknpMotionPropertiesIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t FUN_140745ff0(const HknpMotionPropertiesId& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HknpMotionPropertiesIdArrayScrap::FUN_140745ff0(const HknpMotionPropertiesId& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpMotionPropertiesId));
    if (index != (uint32_t)-1) {
        new (&static_cast<HknpMotionPropertiesId*>(data)[index]) HknpMotionPropertiesId(item);
    }
    return index;
}
}   // namespace f4m_140745ff0
