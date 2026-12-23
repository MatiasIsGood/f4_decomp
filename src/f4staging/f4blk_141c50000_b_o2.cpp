// src/f4staging/f4blk_141c50000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141c5b000
namespace f4m_141c5b000 {
// Constructor helper calls.  src: PDB 1.10.155
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* base);

// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
// constructor: initializes the allocator base and the element-count base.  src: PDB 1.10.155
struct FloatArrayArray {
    BSTArrayHeapAllocator allocator; // offset 0
    BSTArrayBase base;               // offset 0x10
};

FloatArrayArray* FUN_141c5b000(FloatArrayArray* self) {
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_141c5b000

// @f4 0x141c5b050
namespace f4m_141c5b050 {
// NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_BSTriShape {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>> (src: RTTI)
extern const void* const DAT_142e25d78[];
// NiTNewInterface allocation (count elements)
void* FUN_141c5bac0(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>(maxSize, growBy)
NiTArray_NiPointer_BSTriShape* ConstructNiTArray_NiPointer_BSTriShape(NiTArray_NiPointer_BSTriShape* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e25d78;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141c5bac0(maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141c5b050

// @f4 0x141c5b0a0
namespace f4m_141c5b0a0 {
// NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_NiGeometry {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>> (src: RTTI)
extern const void* const DAT_142e25d98[];
// NiTNewInterface allocation (count elements)
void* FUN_141c5bb60(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>(maxSize, growBy)
NiTArray_NiPointer_NiGeometry* ConstructNiTArray_NiPointer_NiGeometry(NiTArray_NiPointer_NiGeometry* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e25d98;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141c5bb60(maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141c5b0a0

// @f4 0x141c5b0f0
namespace f4m_141c5b0f0 {
// src: RTTI (the vftable names the element type as NiPointer<BSTriShape>)
class BSTriShape {};
template <class T> class NiPointer {};
template <class T> class NiTNewInterface {};

// Allocates and zero-fills the element block for the requested capacity.
void* FUN_141c5bac0(uint32_t count);

#pragma pack(push, 2)
// src: RTTI (vftable of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>)
template <class T, class Alloc>
class NiTArray {
public:
    NiTArray(uint16_t count, uint16_t growBy);
    virtual void Unk00() {}
    T* m_pBase;
    uint16_t m_uiSize;
    uint32_t m_uiAllocated;
    uint16_t m_uiGrowBy;
};

// src: RTTI (vftable of NiTObjectArray<NiPointer<BSTriShape>>)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray(uint16_t count, uint16_t growBy)
        : NiTArray<T, NiTNewInterface<T> >(count, growBy) {}
};
#pragma pack(pop)

template <class T, class Alloc>
NiTArray<T, Alloc>::NiTArray(uint16_t count, uint16_t growBy)
{
    m_uiSize = count;
    m_uiGrowBy = growBy;
    m_uiAllocated = 0;
    if (count)
        m_pBase = static_cast<T*>(FUN_141c5bac0(count));
    else
        m_pBase = nullptr;
}

template class NiTObjectArray<NiPointer<BSTriShape> >;
}   // namespace f4m_141c5b0f0

// @f4 0x141c5b150
namespace f4m_141c5b150 {
struct NiTArray_NiGeometry_141c5b150 { const void* const* vtable; void** m_pBase; uint16_t m_usMaxSize; uint16_t m_usSize; uint16_t m_usESize; uint16_t m_usGrowBy; };
extern const void* const DAT_142e25d98[]; extern const void* const DAT_142e25da8[];
void* FUN_141c5bb60(size_t count);
NiTArray_NiGeometry_141c5b150* ConstructNiTObjectArray_NiPointer_NiGeometry(NiTArray_NiGeometry_141c5b150* a, uint16_t maxSize, uint16_t growBy) { a->vtable = DAT_142e25d98; a->m_usMaxSize = maxSize; a->m_usGrowBy = growBy; a->m_usSize = 0; a->m_usESize = 0; if (maxSize) a->m_pBase = (void**)FUN_141c5bb60(maxSize); else a->m_pBase = nullptr; a->vtable = DAT_142e25da8; return a; }
}   // namespace f4m_141c5b150

// @f4 0x141c5b1b0
namespace f4m_141c5b1b0 {
// One BSTArray as laid out in memory: the heap block, then the element count.
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys an array whose elements are themselves arrays.
void FUN_141c5b1b0(ArrayStorage* array)
{
    ArrayStorage* items = static_cast<ArrayStorage*>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            ArrayStorage* item = &items[i];
            if (item->allocator.data) {
                item->allocator.Deallocate();
                item->base.size = 0;
            }
            FUN_141b10fc0(&item->base);
            FUN_141b11250(&item->allocator);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_141c5b1b0

// @f4 0x141c5b2f0
namespace f4m_141c5b2f0 {
class NiGeometry;
class BSTriShape;

template<class T> class NiPointer {
public:
    T* object;
};

void FUN_141c5be70(NiPointer<NiGeometry>* items);
void FUN_141c5bdd0(NiPointer<BSTriShape>* items);

template<class T> class NiTNewInterface {
public:
    static void Deallocate(T* items);
};

template<> inline void NiTNewInterface<NiPointer<NiGeometry> >::Deallocate(NiPointer<NiGeometry>* items) {
    FUN_141c5be70(items);
}

template<> inline void NiTNewInterface<NiPointer<BSTriShape> >::Deallocate(NiPointer<BSTriShape>* items) {
    FUN_141c5bdd0(items);
}

template<class T, class Alloc> class NiTArray {
public:
    __forceinline virtual ~NiTArray() {
        Alloc::Deallocate(base);
    }

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t escapeSize;
    uint16_t growBy;
};

typedef NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > > GeometryArray;
typedef NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > > TriShapeArray;

struct ShapeGroup;
void FUN_141c5b1b0(ShapeGroup* group);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct ShapeGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct GeometryCollector;
void FUN_141c65250(GeometryCollector* collector);

struct ShapeArray {
    __forceinline void Destroy() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct GeometryCollector {
    void FUN_141c5b2f0();

    uint8_t unk00[0x70];
    ShapeArray array;
    ShapeGroup group;
    TriShapeArray shapes;
    GeometryArray geometries;
};

// Destroys the members, then the base.
void GeometryCollector::FUN_141c5b2f0() {
    geometries.GeometryArray::~GeometryArray();
    shapes.TriShapeArray::~TriShapeArray();
    FUN_141c5b1b0(&group);
    array.Destroy();
    FUN_141c65250(this);
}
}   // namespace f4m_141c5b2f0

// @f4 0x141c5b380
namespace f4m_141c5b380 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141c5b380(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141c5b380

// @f4 0x141c5b3d0
namespace f4m_141c5b3d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141c5b3d0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141c5b3d0

// @f4 0x141c5b410
namespace f4m_141c5b410 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c5b410(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141c5b410

// @f4 0x141c5b4a0
namespace f4m_141c5b4a0 {
// src: PC_PDB_2019 0x141c5b4a0

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct BSTriShape
{
    void** vtbl;
    volatile long m_uiRefCount;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiPointerArrayCookie
{
    int count;
    uint32_t alignment;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(BSTriShape* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(BSTriShape*))vt[1])(o);
        }
    }
}

void* DestroyBSTriShapePointers(NiPointer<BSTriShape>* self, unsigned int flags)
{
    if (flags & 2)
    {
        NiPointerArrayCookie* header = reinterpret_cast<NiPointerArrayCookie*>(self) - 1;
        int count = header->count;
        NiPointer<BSTriShape>* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_141c5b4a0

// @f4 0x141c5b590
namespace f4m_141c5b590 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* FUN_141c5b590(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_141c5b590

// @f4 0x141c5b680
namespace f4m_141c5b680 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e25d78;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141c5bdd0(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c5b680(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e25d78;
    FUN_141c5bdd0(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c5b680

// @f4 0x141c5b6f0
namespace f4m_141c5b6f0 {
// The NiTArray vtable address installed by the deleting destructor.  src: RTTI (class key) via the shared symbol map
extern "C" uint8_t DAT_142e25d98[];

// Releases the array's elements and its backing block.  src: reasoned name
extern "C" void FUN_141c5be70(void* elements);

extern "C" void FUN_141b0f450(MemoryManager* manager, int* state);
extern "C" MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// The array object being destroyed: the vtable and the element block pointer.  src: reasoned name
struct NiGeometryArray {
    void* vtable;       // 0x00
    void* elements;     // 0x08
};

// Tears down the array, releases its elements and returns the block to the engine heap when the low flag bit is
// set.  src: reasoned name
void* NiGeometryArray_Delete(NiGeometryArray* self, uint32_t flags)
{
    *(void**)self = DAT_142e25d98;
    FUN_141c5be70(self->elements);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_141c5b6f0

// @f4 0x141c5b760
namespace f4m_141c5b760 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e25d78;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141c5bdd0(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c5b760(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e25d78;
    FUN_141c5bdd0(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c5b760

// @f4 0x141c5b7d0
namespace f4m_141c5b7d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e25d98;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141c5be70(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c5b7d0(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e25d98;
    FUN_141c5be70(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c5b7d0

// @f4 0x141c5b840
namespace f4m_141c5b840 {
extern int DAT_1438cce00;      // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141c5b2f0(void* object);
void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

// Scalar deleting destructor: destroys the object and frees it through the game heap when asked.
void* FUN_141c5b840(void* object, uint32_t flags)
{
    FUN_141c5b2f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141c5b840

// @f4 0x141c5b8b0
namespace f4m_141c5b8b0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void FUN_141c5c390(Object* object, uint32_t count, uint16_t capacity);
void FUN_141c5c050(Object* object, uint32_t count, void* source);

uint32_t FUN_141c5b8b0(Object* object, void* source)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        FUN_141c5c390(object, count + object->unknown016, capacity);
    FUN_141c5c050(object, count, source);
    return count;
}
}   // namespace f4m_141c5b8b0

// @f4 0x141c5b900
namespace f4m_141c5b900 {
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
class BSTriShape : public NiRefObject {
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
// src: PC_PDB_2019 0x141c5b900
template <>
unsigned int NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >::AddFirstEmpty(const NiPointer<BSTriShape>& element)
{
    if (element == NiPointer<BSTriShape>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<BSTriShape>(0)) {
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
}   // namespace f4m_141c5b900

// @f4 0x141c5b9e0
namespace f4m_141c5b9e0 {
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
class NiGeometry : public NiRefObject {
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
// src: PC_PDB_2019 0x141c5b9e0
template <>
unsigned int NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >::AddFirstEmpty(const NiPointer<NiGeometry>& element)
{
    if (element == NiPointer<NiGeometry>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<NiGeometry>(0)) {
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
}   // namespace f4m_141c5b9e0

// @f4 0x141c5bca0
namespace f4m_141c5bca0 {
// A BSTArray laid out as its heap block followed by the array base.
struct Array141c5bca0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys every inner array, frees the outer storage when asked to and empties it.
void FUN_141c5bca0(Array141c5bca0* array, bool freeMemory)
{
    Array141c5bca0* inner = static_cast<Array141c5bca0*>(array->allocator.data);
    if (inner) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            if (inner->allocator.data) {
                inner->allocator.Deallocate();
                inner->base.size = 0;
            }
            FUN_141b10fc0(&inner->base);
            FUN_141b11250(&inner->allocator);
            ++inner;
        }
        if (freeMemory)
            array->allocator.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace f4m_141c5bca0

// @f4 0x141c5bd30
namespace f4m_141c5bd30 {
struct ArraySlot24_141c5bd30 { char bytes[0x18]; };
void FUN_141b10fd0(void* p); void FUN_141b10d00(void* p);
struct ArraySlotArray_141c5bd30 { ArraySlot24_141c5bd30* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray_141c5bd30::ConstructRange(uint32_t index, uint32_t count) { ArraySlot24_141c5bd30* p = data + index; for (uint32_t i = 0; i < count; i++) { ArraySlot24_141c5bd30* e = &p[i]; if (e) { FUN_141b10fd0(e); FUN_141b10d00(e->bytes + 0x10); } } }
}   // namespace f4m_141c5bd30

// @f4 0x141c5bd80
namespace f4m_141c5bd80 {
float FUN_140261cc0(uint32_t);

float FUN_141c5bd80(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2);
    const float callResult1 = FUN_140261cc0(static_cast<uint32_t>(value1));
    *reinterpret_cast<float*>(arg1) = callResult1;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arg2 + 0x2);
    const float callResult2 = FUN_140261cc0(static_cast<uint32_t>(value4));
    *reinterpret_cast<float*>(arg1 + 0x4) = callResult2;
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(arg2 + 0x4);
    const float callResult3 = FUN_140261cc0(static_cast<uint32_t>(value7));
    *reinterpret_cast<float*>(arg1 + 0x8) = callResult3;
    return callResult3;
}
}   // namespace f4m_141c5bd80

// @f4 0x141c5bdd0
namespace f4m_141c5bdd0 {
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
void FUN_141c5bdd0(RefCounted** items)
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
}   // namespace f4m_141c5bdd0

// @f4 0x141c5be70
namespace f4m_141c5be70 {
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
void FUN_141c5be70(RefCounted** items)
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
}   // namespace f4m_141c5be70

// @f4 0x141c5bf10
namespace f4m_141c5bf10 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct InnerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

struct InnerArrayArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_141c5bf10(uint32_t index, uint32_t count);
};

// Destroys count inner arrays starting at index.
void InnerArrayArray::FUN_141c5bf10(uint32_t index, uint32_t count)
{
    InnerArray* item = static_cast<InnerArray*>(data) + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        item->Destroy();
        ++item;
    }
}
}   // namespace f4m_141c5bf10

// @f4 0x141c5bfb0
namespace f4m_141c5bfb0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bd68;

class NiPSysMeshEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysMeshEmitter::GetRTTI() const
{
    return &DAT_145c0bd68;
}
}   // namespace f4m_141c5bfb0

// @f4 0x141c5bfc0
namespace f4m_141c5bfc0 {
// The owner class of this getter is not in the shared headers yet; declare the
// fields the function touches, by name, at their offsets.
class Struct_141c5bfc0
{
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t FUN_141c5bfc0();
};

// src: unknown (no class binding in the pack); placeholder name
uint16_t Struct_141c5bfc0::FUN_141c5bfc0()
{
    return unk12;
}
}   // namespace f4m_141c5bfc0

// @f4 0x141c5bfd0
namespace f4m_141c5bfd0 {
void FUN_141b12e50(float, float);

void FUN_141c5bfd0()
{
    FUN_141b12e50(-1.0f, 1.0f);
}
}   // namespace f4m_141c5bfd0

// @f4 0x141c5bff0
namespace f4m_141c5bff0 {
void FUN_141b12ec0();

void FUN_141c5bff0(void)
{
    FUN_141b12ec0();
    return;
}
}   // namespace f4m_141c5bff0
