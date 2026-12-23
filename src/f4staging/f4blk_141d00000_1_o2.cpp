// src/f4staging/f4blk_141d00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141d01030
namespace f4m_141d01030 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cffdc0();

void FUN_141d01030(void)
{
    FUN_141cffdc0();
    return;
}
}   // namespace f4m_141d01030

// @f4 0x141d01050
namespace f4m_141d01050 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141d01050(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141d01050

// @f4 0x141d010e0
namespace f4m_141d010e0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141d010e0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141d010e0

// @f4 0x141d01100
namespace f4m_141d01100 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_141d01100(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_141d01100

// @f4 0x141d01160
namespace f4m_141d01160 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class NiBound {
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
public:
    NiBound(const NiBound& other) : m_kCenter(other.m_kCenter), m_fRadius(other.m_fRadius) {
        m_iRadiusAsInt = other.m_iRadiusAsInt;
    }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};


class BSCombinedTriShape {
public:
    struct WorldData {
        NiTransform local, world, previousWorld;
        NiBound localBound, worldBound;
        void* object;
    };
};
typedef BSCombinedTriShape::WorldData WorldData;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x141d01160
void BSTArray<WorldData, BSTArrayHeapAllocator>::ConstructItems<const WorldData&>(
    unsigned aiStartIndex, unsigned aiCount, const WorldData& aP0)
{
    WorldData* next = static_cast<WorldData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) WorldData(aP0);
}
}   // namespace f4m_141d01160

// @f4 0x141d012a0
namespace f4m_141d012a0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141d012a0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, Unknown141d012a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown141d012a0Point {
    float x;
    float y;
    float z;
};

// A rotation, translation and scale.  src: PC_PDB_2019 (NiTransform)
struct Unknown141d012a0Transform {
    __m128 rotate[3];
    Unknown141d012a0Point translate;
    float scale;
};

// A bounding sphere.  src: PC_PDB_2019 (NiBound)
struct Unknown141d012a0Bound {
    Unknown141d012a0Point center;
    float radius;
};

class NiNode;

// The world placement data of one combined shape.  src: PC_PDB_2019 (BSCombinedTriShape::WorldData layout)
struct Unknown141d012a0Record {
    Unknown141d012a0Transform NiLocalTransform;
    Unknown141d012a0Transform CachedParentWorldTransform;
    Unknown141d012a0Transform CachedParentPreviousWorldTransform;
    Unknown141d012a0Bound WorldBound;
    Unknown141d012a0Bound ModelBound;
    // operator= (folded with CopyVectorRecord).  src: f4decomp_symbols.json
    Unknown141d012a0Record& FUN_141d01ad0(const Unknown141d012a0Record& other);

    const NiNode* pParentNode;
};
// A position in the array.
class Unknown141d012a0Iterator {
public:
    explicit Unknown141d012a0Iterator(Unknown141d012a0Record* item) : item(item) {}
    Unknown141d012a0Record& operator*() const { return *item; }
    Unknown141d012a0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown141d012a0Iterator& other) const { return item != other.item; }

    Unknown141d012a0Record* item;
};

class Unknown141d012a0Array;

// BSTArray<BSCombinedTriShape::WorldData>::SetSize and ConstructItems.  src: f4decomp_symbols.json
bool FUN_141d024a0(Unknown141d012a0Array* array, uint32_t size);
void FUN_141d01160(Unknown141d012a0Array* array, uint32_t index, uint32_t count, const Unknown141d012a0Record& item);

// A BSTArray<BSCombinedTriShape::WorldData> on the heap allocator.
class Unknown141d012a0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown141d012a0Iterator begin()
    {
        Unknown141d012a0Record* first = nullptr;
        if (size) {
            first = static_cast<Unknown141d012a0Record*>(data);
        }
        return Unknown141d012a0Iterator(first);
    }
    Unknown141d012a0Iterator end()
    {
        Unknown141d012a0Record* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown141d012a0Record*>(data) + size;
        }
        return Unknown141d012a0Iterator(last);
    }

    Unknown141d012a0Record& operator[](uint32_t index) { return static_cast<Unknown141d012a0Record*>(data)[index]; }

    // Copies every record of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_141d012a0(Unknown141d012a0Array& arDestArray);
};

bool Unknown141d012a0Array::FUN_141d012a0(Unknown141d012a0Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++].FUN_141d01ad0(item);
        }
        FUN_141d024a0(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown141d012a0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown141d012a0Record))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++].FUN_141d01ad0(item);
            } else {
                Unknown141d012a0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown141d012a0Record));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    FUN_141d01160(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_141d012a0

// @f4 0x141d01420
namespace f4m_141d01420 {
struct Object;
struct Localm18;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* DAT_142c4a948[];
void FUN_141b10fd0();
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, unsigned int, unsigned int);

Object* FUN_141d01420(Object* apThis, unsigned int auiArg1)
{
	Localm18 kLocalm18;
	FUN_141b10fd0();
	FUN_141b10d00(&apThis->k10);
	kLocalm18.pVtable = DAT_142c4a948;
	kLocalm18.p8 = apThis;
	FUN_141b10d50(&apThis->k10, &kLocalm18, (unsigned int)auiArg1, 8);
	return apThis;
}
}   // namespace f4m_141d01420

// @f4 0x141d01480
namespace f4m_141d01480 {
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
RecordArray* FUN_141d01480(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141d01480

// @f4 0x141d014a0
namespace f4m_141d014a0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator); // constructor
void FUN_141b10d00(BSTArrayBase* base);               // constructor

struct Array_141d014a0
{
    Array_141d014a0* FUN_141d014a0(uint32_t count, uint32_t unk);
    void             FUN_141d022a0(uint32_t count, uint32_t unk); // fills the array

    BSTArrayHeapAllocator allocator; // 0x00
    BSTArrayBase          base;      // 0x10
};

// Constructor: an empty array, then filled.
Array_141d014a0* Array_141d014a0::FUN_141d014a0(uint32_t count, uint32_t unk)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    FUN_141d022a0(count, unk);
    return this;
}
}   // namespace f4m_141d014a0

// @f4 0x141d014f0
namespace f4m_141d014f0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d014f0: construct the array allocator and base, then return it.
void* FUN_141d014f0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d014f0

// @f4 0x141d017b0
namespace f4m_141d017b0 {
struct BSGraphics_Texture;  // BSGraphics::Texture
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141d017b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSGraphics_TexturePtrArray::FUN_141d017b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141d017b0

// @f4 0x141d017f0
namespace f4m_141d017f0 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141d017f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSCombinedTriShape_WorldDataArray::FUN_141d017f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141d017f0

// @f4 0x141d01850
namespace f4m_141d01850 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_141d018d0(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_141d01850(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_141d018d0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141d01850

// @f4 0x141d018d0
namespace f4m_141d018d0 {
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0f2e0
class MemoryManager {
public:
    void Deallocate(void* allocation, bool aligned);

    // src: reasoned name (returns the process-wide memory manager)
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 0x141b41e60
class BSFixedString {
public:
    ~BSFixedString();

private:
    // src: reasoned name (pointer to the interned string)
    const char* data;
};

// src: PC_PDB_2019 (base class of TextureFileNameArray)
class BSIntrusiveRefCounted {
protected:
    ~BSIntrusiveRefCounted() {}

    // src: reasoned name (intrusive reference count)
    mutable unsigned int refCount;
};

// src: PC_PDB_2019 0x141d018d0
class BSCombinedTriShape {
public:
    class TextureFileNameArray : public BSIntrusiveRefCounted {
    public:
        ~TextureFileNameArray();

    private:
        BSFixedString* pData;
    };
};

namespace {

// src: reasoned name (array allocation metadata before the first element)
struct __declspec(align(8)) ArrayCookie {
    int count;
};

} // namespace

// src: PC_PDB_2019 0x141d018d0
BSCombinedTriShape::TextureFileNameArray::~TextureFileNameArray()
{
    BSFixedString* data = pData;
    if (!data) {
        return;
    }

    ArrayCookie* allocation = reinterpret_cast<ArrayCookie*>(data) - 1;
    int count = allocation->count;
    BSFixedString* end = data + count;
    while (--count >= 0) {
        (--end)->~BSFixedString();
    }
    MemoryManager::GetSingleton().Deallocate(allocation, false);
}
}   // namespace f4m_141d018d0

// @f4 0x141d01960
namespace f4m_141d01960 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141d018d0(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_141d01960(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_141d018d0(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_141d01960

// @f4 0x141d019e0
namespace f4m_141d019e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141d018d0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_141d019e0(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            FUN_141d018d0(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_141d019e0

// @f4 0x141d01a50
namespace f4m_141d01a50 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141d01a50(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141d01a50

// @f4 0x141d01a90
namespace f4m_141d01a90 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141d01a90(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141d01a90

// @f4 0x141d01ad0
namespace f4m_141d01ad0 {
namespace vector_record {
struct Triplet {
    float x, y, z;
};
struct Entry {
    uint32_t tag;
    Triplet value;
    void Set(uint32_t newTag, float newX, float newY, float newZ) {
        tag = newTag;
        value.x = newX;
        value.y = newY;
        value.z = newZ;
    }
    void Assign(const Entry& source) {
        Set(source.tag, source.value.x, source.value.y, source.value.z);
    }
};
struct Block {
    Entry entries[3];
    uint32_t words[4];
    void Assign(const Block& source) {
        for (unsigned i = 0; i < 3; ++i)
            entries[i].Assign(source.entries[i]);
        for (unsigned i = 0; i < 4; ++i)
            words[i] = source.words[i];
    }
};
struct Tail {
    uint32_t words[3];
    float value;
    void Assign(const Tail& source) {
        const float savedValue = source.value;
        for (unsigned i = 0; i < 3; ++i)
            words[i] = source.words[i];
        value = savedValue;
    }
};
struct Record {
    Block blocks[3];
    Tail tails[2];
    void* last;
};
}

// src: reasoned from copying the three repeated blocks, two trailers and final pointer-sized field.
vector_record::Record* CopyVectorRecord(vector_record::Record* to, const vector_record::Record* from) {
    to->blocks[0].Assign(from->blocks[0]);
    to->blocks[1].Assign(from->blocks[1]);
    to->blocks[2].Assign(from->blocks[2]);
    to->tails[0].Assign(from->tails[0]);
    to->tails[1].Assign(from->tails[1]);
    to->last = from->last;
    return to;
}
}   // namespace f4m_141d01ad0

// @f4 0x141d01d40
namespace f4m_141d01d40 {
class NiObject {
public:
    bool FUN_141d01d40(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_141d01d40(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_141d01d40

// @f4 0x141d01d50
namespace f4m_141d01d50 {
// src: reasoned - returns an indexed element from an indirect 32-bit value array.
unsigned int* GetIndirectDwordElement(unsigned int* const* values, unsigned int index)
{
    return *values + index;
}
}   // namespace f4m_141d01d50

// @f4 0x141d01d60
namespace f4m_141d01d60 {
uint64_t FUN_141d01d60(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    return ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 0xf0) + value1);
}
}   // namespace f4m_141d01d60

// @f4 0x141d01d70
namespace f4m_141d01d70 {
struct Object_141d01d70
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_141d01d70(const Object_141d01d70* object)
{
    return object->value;
}
}   // namespace f4m_141d01d70

// @f4 0x141d01d80
namespace f4m_141d01d80 {
__int64 FUN_141d01d80(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d01d80

// @f4 0x141d01d90
namespace f4m_141d01d90 {
__int64 FUN_141d01d90(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d01d90

// @f4 0x141d01da0
namespace f4m_141d01da0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



Object* FUN_141d01da0(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0xf0;
	return apThis;
}
}   // namespace f4m_141d01da0

// @f4 0x141d01db0
namespace f4m_141d01db0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



Object* FUN_141d01db0(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0xf0;
	return apThis;
}
}   // namespace f4m_141d01db0

// @f4 0x141d01dc0
namespace f4m_141d01dc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141d00310(void*, int);

void* FUN_141d01dc0(void* apArg1, int apArg2)
{
    FUN_141d00310(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141d01dc0

// @f4 0x141d01e20
namespace f4m_141d01e20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d018d0(void*, int);

void* FUN_141d01e20(void* apArg1, int apArg2)
{
    FUN_141d018d0(apArg1, apArg2);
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
}   // namespace f4m_141d01e20

// @f4 0x141d01ea0
namespace f4m_141d01ea0 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141d01ea0(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_141d01ea0(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141d01ea0

// @f4 0x141d01f00
namespace f4m_141d01f00 {
uint64_t FUN_141d01160(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t FUN_141d01f00(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0xf0));
    if (!(callResult571 == 0xffffffffu)) {
        FUN_141d01160(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_141d01f00

// @f4 0x141d01f70
namespace f4m_141d01f70 {
struct BSGraphics_Texture;  // BSGraphics::Texture

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSGraphics_TexturePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSGraphics_Texture*));
}
}   // namespace f4m_141d01f70

// @f4 0x141d01fb0
namespace f4m_141d01fb0 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSCombinedTriShape_WorldDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 240  /* sizeof(BSCombinedTriShape::WorldData) */);
}
}   // namespace f4m_141d01fb0

// @f4 0x141d01ff0
namespace f4m_141d01ff0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void FUN_141b0f450(void*,int*);
void* FUN_141b0efd0(void*,size_t,uint32_t,bool);

struct ArrayOwner_141d01ff0
{
    void* data;
    uint32_t count;
};

void FUN_141d01ff0(ArrayOwner_141d01ff0* owner)
{
    uint32_t count = owner->count;
    if (count != 0)
    {
        uint64_t bytes = (uint64_t)count << 2;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((void*)&DAT_1438cc980, &DAT_1438cce00);
        owner->data = FUN_141b0efd0((void*)&DAT_1438cc980, bytes, 0, false);
    }
    else
    {
        owner->data = 0;
    }
}
}   // namespace f4m_141d01ff0
