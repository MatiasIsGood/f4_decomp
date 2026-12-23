// src/f4staging/f4blk_142840000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x14284b470
namespace f4m_14284b470 {
class BSParticleShaderCubeEmitter;

bool FUN_14284b470(const BSParticleShaderCubeEmitter*)
{
    return false;
}
}   // namespace f4m_14284b470

// @f4 0x14284b480
namespace f4m_14284b480 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14284b480(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14284b480

// @f4 0x14284b490
namespace f4m_14284b490 {
struct Manager14284b490 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager14284b490* DAT_1458d0800;
// Register (id, object) in the manager's handle table.
void FUN_14010d0b0(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor14284b490 {
    uint32_t id;

    bool FUN_14284b490(void* const* object);
};

bool Visitor14284b490::FUN_14284b490(void* const* object)
{
    if (*object != NULL)
    {
        FUN_14010d0b0(DAT_1458d0800->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_14284b490

// @f4 0x14284b520
namespace f4m_14284b520 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14284b520(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14284b520

// @f4 0x14284b540
namespace f4m_14284b540 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14284b540(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14284b540

// @f4 0x14284b570
namespace f4m_14284b570 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern unsigned char DAT_142c4a948[];
int FUN_141b10d80(__int64, __int64, int, int);
void FUN_14284b650(__int64, int, int, __int64, __int64);

int FUN_14284b570(__int64 obj, __int64 obj2, __int64 obj3)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        int fourth;
        int fifth;
        __int64 sixth;
        int seventh;
        int eighth;
    } locals;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value4;
    __int64 value5;
    int value6;
    unsigned int value = *(int*)((char*)obj + 8);
    locals.second = obj;
    __int64 value2 = (__int64)&locals;
    __int64 value3 = obj + 16;
    locals.first = (__int64)DAT_142c4a948;
    unsigned int result = FUN_141b10d80(value3, value2, value, 32);
    if (result != -1) {
        ptr = *(__int64*)obj3;
        if (ptr != 0) {
            _InterlockedIncrement((long*)((char*)ptr + 8));
        }
        ptr2 = *(__int64*)obj2;
        locals.third = ptr;
        locals.fourth = (unsigned int)*(int*)((char*)obj3 + 8);
        if (ptr2 != 0) {
            _InterlockedIncrement((long*)((char*)ptr2 + 8));
        }
        locals.sixth = ptr2;
        value4 = *(int*)((char*)obj2 + 8);
        value5 = (__int64)&locals.sixth;
        locals.seventh = value4;
        FUN_14284b650(obj, result, 1, value5, (__int64)&locals.third);
    }
    __int64 ptr3 = *(__int64*)obj2;
    if (ptr3 != 0) {
        if (_InterlockedDecrement((long*)((char*)ptr3 + 8)) == 0) {
            ((VObject*)ptr3)->Unk_01();
        }
    }
    __int64 ptr4 = *(__int64*)obj3;
    if (ptr4 != 0) {
        value6 = _InterlockedDecrement((long*)((char*)ptr4 + 8));
        if (value6 == 0) {
            ((VObject2*)ptr4)->Unk_01();
        }
    }
    return result;
}
}   // namespace f4m_14284b570

// @f4 0x14284b710
namespace f4m_14284b710 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14284b710: construct the array allocator and base, then return it.
void* FUN_14284b710(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14284b710

// @f4 0x14284b7c0
namespace f4m_14284b7c0 {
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

namespace BSParticleShaderGeometryEmitter {
// A geometry particles are sent from.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class EmissionSource {
public:
    EmissionSource();

    void* geometry;
    BSTArray triangles;
};

// src: modding community (Buffout 4 PDB)
EmissionSource::EmissionSource() : geometry(0)
{
}
}
}   // namespace f4m_14284b7c0

// @f4 0x14284b800
namespace f4m_14284b800 {
struct Resource;
struct ResourceEntry {
    uint64_t key;
    void* context;
    Resource* resource;
    void* auxiliary;
};

struct ResourceStorage {
    ResourceEntry* entries;
    uint32_t capacity;
};

struct ResourceArray {
    ResourceStorage storage;
    uint32_t count;
};

void FUN_14284b8d0(ResourceEntry*);
void FUN_141b111f0(ResourceStorage*);
void FUN_141b10fc0(uint32_t*);
void FUN_141b11250(ResourceStorage*);

void FUN_14284b800(ResourceArray* array)
{
    ResourceEntry* entry = array->storage.entries;
    if (entry) {
        const uint32_t count = array->count;
        if (count) {
            size_t remaining = count;
            do {
                FUN_14284b8d0(entry);
                ++entry;
            } while (--remaining);
        }
        FUN_141b111f0(&array->storage);
        array->count = 0;
    }
    FUN_141b10fc0(&array->count);
    return FUN_141b11250(&array->storage);
}
}   // namespace f4m_14284b800

// @f4 0x14284b870
namespace f4m_14284b870 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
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

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// A holder whose reference-counted pointer sits at +0.
struct PointerHolder
{
	NiPointer<NiRefObject> m_object;  // 00

	void FUN_14284b870();
};

// Releases the pointer, then sets it to null releasing what it held, then releases it once more (a teardown that
// drops the reference, clears the pointer and runs the pointer's destructor).
void PointerHolder::FUN_14284b870()
{
	NiRefObject* object = m_object.m_object;
	if (object) {
		object->DecRefCount();
		object = m_object.m_object;
		if (object) {
			m_object.m_object = 0;
			object->DecRefCount();
		}
	}
	object = m_object.m_object;
	if (object) {
		object->DecRefCount();
	}
}
}   // namespace f4m_14284b870

// @f4 0x14284b8d0
namespace f4m_14284b8d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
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

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// An owner of two reference-counted pointers, at +0 and +0x10.
struct PointerPairOwner
{
	NiPointer<NiRefObject> m_first;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_second;  // 10

	void FUN_14284b8d0();
};

// Tears down the pointer at +0x10, then the one at +0: each is released, then cleared to null releasing what it
// held, then released once more (the same steps as FUN_14284b870 on each).
void PointerPairOwner::FUN_14284b8d0()
{
	NiRefObject* object = m_second.m_object;
	if (object) {
		object->DecRefCount();
		object = m_second.m_object;
		if (object) {
			m_second.m_object = 0;
			object->DecRefCount();
		}
	}
	object = m_second.m_object;
	if (object) {
		object->DecRefCount();
	}
	object = m_first.m_object;
	if (object) {
		object->DecRefCount();
		object = m_first.m_object;
		if (object) {
			m_first.m_object = 0;
			object->DecRefCount();
		}
	}
	object = m_first.m_object;
	if (object) {
		object->DecRefCount();
	}
}
}   // namespace f4m_14284b8d0

// @f4 0x14284b9a0
namespace f4m_14284b9a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14284b8d0(void*, int);

void* FUN_14284b9a0(void* apArg1, int apArg2)
{
    FUN_14284b8d0(apArg1, apArg2);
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
}   // namespace f4m_14284b9a0

// @f4 0x14284ba00
namespace f4m_14284ba00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14284ba00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();

class Unknown14284ba00Geometry;

// A BSTArray of bone pairs on the heap allocator.
class Unknown14284ba00Bones {
public:
    Unknown14284ba00Bones()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An emission source: its geometry and its bones.  src: PC_PDB_2019 BSParticleShaderGeometryEmitter::EmissionSource
struct Unknown14284ba00Source {
    Unknown14284ba00Source() : geom(nullptr) {}

    Unknown14284ba00Geometry* geom;
    Unknown14284ba00Bones bones;
};

// A BSTArray of emission sources on the heap allocator.
class Unknown14284ba00Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default-constructed source and returns its index.
    // src: PC_PDB_2019 0x14284ba00 (BSTArray<BSParticleShaderGeometryEmitter::EmissionSource,BSTArrayHeapAllocator>::Add)
    uint32_t FUN_14284ba00();
};

uint32_t Unknown14284ba00Array::FUN_14284ba00()
{
    Unknown14284ba00Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14284ba00Source));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown14284ba00Source*>(data) + index) Unknown14284ba00Source();
    }
    return index;
}
}   // namespace f4m_14284ba00

// @f4 0x14284baa0
namespace f4m_14284baa0 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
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
class NiNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x14284baa0
template <>
unsigned int NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode> > >::AddFirstEmpty(const NiPointer<NiNode>& element)
{
    if (element == NiPointer<NiNode>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<NiNode>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace f4m_14284baa0

// @f4 0x14284bb80
namespace f4m_14284bb80 {
struct BSParticleShaderGeometryEmitter_BonePair;  // BSParticleShaderGeometryEmitter::BonePair

// BSTArray<BSParticleShaderGeometryEmitter::BonePair, BSTArrayHeapAllocator>
struct BSParticleShaderGeometryEmitter_BonePairArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSParticleShaderGeometryEmitter_BonePairArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSParticleShaderGeometryEmitter::BonePair) */);
}
}   // namespace f4m_14284bb80

// @f4 0x14284bbc0
namespace f4m_14284bbc0 {
struct BSParticleShaderGeometryEmitter_EmissionSource;  // BSParticleShaderGeometryEmitter::EmissionSource

// BSTArray<BSParticleShaderGeometryEmitter::EmissionSource, BSTArrayHeapAllocator>
struct BSParticleShaderGeometryEmitter_EmissionSourceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSParticleShaderGeometryEmitter_EmissionSourceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSParticleShaderGeometryEmitter::EmissionSource) */);
}
}   // namespace f4m_14284bbc0

// @f4 0x14284bca0
namespace f4m_14284bca0 {
extern "C" void FUN_14284b8d0(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_14284bca0(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_14284b8d0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_14284bca0

// @f4 0x14284bd10
namespace f4m_14284bd10 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14284bd10_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14284bd10_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_14284bd10(uint64_t arg1)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value91 == 0)) {
        const uint32_t atomicValue171 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value91)->value));
        if (!(atomicValue171 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value91);
            reinterpret_cast<DispatchInterface14284bd10_1f*>(value91)->Invoke();
        }
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value341 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1) = 0;
            const uint32_t atomicValue491 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
            if (!(atomicValue491 != 0)) {
                const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value341);
                reinterpret_cast<DispatchInterface14284bd10_3a*>(value341)->Invoke();
            }
        }
    }
}
}   // namespace f4m_14284bd10

// @f4 0x14284bdc0
namespace f4m_14284bdc0 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void FUN_14284bdc0(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_14284bdc0

// @f4 0x14284be60
namespace f4m_14284be60 {
void FUN_14284b8d0(void* entry);

struct EntryArrayOwner_14284be60
{
    uint8_t* entries;
};

void FUN_14284be60(EntryArrayOwner_14284be60* owner, uint32_t index, uint32_t count)
{
    uint8_t* entry = owner->entries + ((uint64_t)index << 5);
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_14284b8d0(entry);
        entry += 0x20;
    }
}
}   // namespace f4m_14284be60

// @f4 0x14284bfc0
namespace f4m_14284bfc0 {
struct NiRefObject;

struct NiRefObject_vtbl
{
    void (*dtr_NiRefObject)(NiRefObject *);
    void (*DeleteThis)(NiRefObject *);
};

struct NiRefObject
{
    NiRefObject_vtbl *__vftable;
    volatile unsigned int m_uiRefCount;
};

struct FlattenedBone;

struct NiAVObject : NiRefObject
{
    char pad0[0x18];
    NiAVObject *m_pkParent;
    char pad1[0x118];
    FlattenedBone *m_pBones;
};

struct FlattenedBone
{
    char pad0[0x80];
    short ParentIndex;
    char pad1[0x1E];
};

struct NiPointer_NiAVObject
{
    NiAVObject *m_pObject;
};

struct BSFlattenedBoneRef
{
    NiPointer_NiAVObject spBaseObj;
    int iBone;

    // BSFlattenedBoneRef::GetParent  // src: PDB 1.10.155
    bool FUN_14284bfc0(BSFlattenedBoneRef *arOutParent, __int64 a3);
};

bool BSFlattenedBoneRef::FUN_14284bfc0(BSFlattenedBoneRef *arOutParent, __int64 a3)
{
    NiAVObject *base = this->spBaseObj.m_pObject;
    if (base != nullptr)
    {
        int iBoneIndex = this->iBone;
        NiAVObject **outSlot = &arOutParent->spBaseObj.m_pObject;
        if (iBoneIndex >= 0)
        {
            arOutParent->iBone = base->m_pBones[iBoneIndex].ParentIndex;
            NiAVObject *oldObject = *outSlot;
            NiAVObject *newObject = this->spBaseObj.m_pObject;
            if (*outSlot != newObject)
            {
                if (newObject != nullptr)
                    _InterlockedIncrement((long *)&newObject->m_uiRefCount);
                *outSlot = newObject;
                if (oldObject != nullptr)
                {
                    if (_InterlockedDecrement((long *)&oldObject->m_uiRefCount) == 0)
                        oldObject->__vftable->DeleteThis(oldObject);
                }
            }
            return true;
        }
        else
        {
            arOutParent->iBone = -1;
            NiAVObject *oldObject = *outSlot;
            NiAVObject *parent = this->spBaseObj.m_pObject->m_pkParent;
            if (*outSlot != parent)
            {
                if (parent != nullptr)
                    _InterlockedIncrement((long *)&parent->m_uiRefCount);
                *outSlot = parent;
                if (oldObject != nullptr)
                {
                    if (_InterlockedDecrement((long *)&oldObject->m_uiRefCount) == 0)
                        oldObject->__vftable->DeleteThis(oldObject);
                }
            }
            return *outSlot != nullptr ? true : false;
        }
    }
    else
    {
        arOutParent->iBone = -1;
        NiAVObject **outSlot = &arOutParent->spBaseObj.m_pObject;
        if (*outSlot != nullptr)
        {
            NiAVObject *oldObject = *outSlot;
            *outSlot = nullptr;
            if (_InterlockedDecrement((long *)&oldObject->m_uiRefCount) == 0)
                oldObject->__vftable->DeleteThis(oldObject);
        }
        return false;
    }
}
}   // namespace f4m_14284bfc0
