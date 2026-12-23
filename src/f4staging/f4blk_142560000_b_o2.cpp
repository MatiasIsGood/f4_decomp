// src/f4staging/f4blk_142560000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>

// @f4 0x14256b040
namespace f4m_14256b040 {
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void Read(float& arValue);

    void Read(NiPoint3& arPoint)
    {
        Read(arPoint.x);
        Read(arPoint.y);
        Read(arPoint.z);
    }
};

struct MovementErrorFrame
{
    void Read(BSPathingStreamRead& arStream);

    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;
};

// Reads the four position/displacement vectors and frame delta from the pathing stream.
// src: PC_PDB_2019 0x14256b040
void MovementErrorFrame::Read(BSPathingStreamRead& arStream)
{
    arStream.Read(PredictedLocation);
    arStream.Read(ActualLocation);
    arStream.Read(PredictedDisplacement);
    arStream.Read(ActualDisplacement);
    arStream.Read(fFrameDelta);
}
}   // namespace f4m_14256b040

// @f4 0x14256b110
namespace f4m_14256b110 {
struct Vector3 {
    float x, y, z;
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}
};

struct MovementSample {
    Vector3 start, end;
    Vector3 linearMotion, angularMotion;
    float duration;
};

// src: reasoned from the movement history buffer that appends a sample
void ConstructMovementHistorySamples(BSTArrayHeapAllocator* storage, unsigned first, unsigned count,
                   const MovementSample& value)
{
    MovementSample* next = static_cast<MovementSample*>(storage->data) + first;
    for (unsigned index = 0; index < count; ++index, ++next)
        new (next) MovementSample(value);
}
}   // namespace f4m_14256b110

// @f4 0x14256b370
namespace f4m_14256b370 {
extern "C" void FUN_14256baa0(void* self, uint32_t count);
extern "C" void FUN_14256b040(void* item, void* arg);

struct Cls_14256b370 {
    void* vtable;
};

struct Arr_14256b370 {
    void* data;
    uint32_t size;
};

extern "C" bool FUN_14256b370(Cls_14256b370* self, Arr_14256b370* arr)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*GetCountFn)(Cls_14256b370*, uint32_t*);
    GetCountFn fn = reinterpret_cast<GetCountFn>(vtbl[4]);
    fn(self, &count);
    FUN_14256baa0(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arr->data) + static_cast<uint64_t>(i) * 0x34;
            FUN_14256b040(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14256b370

// @f4 0x14256b3d0
namespace f4m_14256b3d0 {
extern "C" void FUN_14256af60(void* elem, void* dst);

uint8_t FUN_14256b3d0(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_14256af60(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 52;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_14256b3d0

// @f4 0x14256b440
namespace f4m_14256b440 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// BSTArray: the shared heap block followed by the element count.
struct GenericArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;  // 0x10

    GenericArray* FUN_14256b440();
};

// Constructor: an empty array.
GenericArray* GenericArray::FUN_14256b440()
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    return this;
}
}   // namespace f4m_14256b440

// @f4 0x14256b600
namespace f4m_14256b600 {
struct MovementErrorFrame;  // MovementErrorFrame
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14256b600();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MovementErrorFrameArray::FUN_14256b600()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14256b600

// @f4 0x14256b6b0
namespace f4m_14256b6b0 {
// A 52-byte array element; its fields are copied as 13 dwords.  src: reasoned (layout from the copy)
struct Item34 {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0C;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t field1C;
    uint32_t field20;
    uint32_t field24;
    uint32_t field28;
    uint32_t field2C;
    uint32_t field30;
};

// A BSTArray of Item34 with the heap allocator: the block, then the element count.  src: reasoned (BSTArray layout)
struct Item34Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of item and returns its index.  src: reasoned (BSTArray push_back for 0x34-byte items)
uint32_t FUN_14256b6b0(Item34Array* array, const Item34& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Item34));
    Item34* slot = static_cast<Item34*>(array->allocator.data) + index;
    new (slot) Item34(item);
    return index;
}
}   // namespace f4m_14256b6b0

// @f4 0x14256b760
namespace f4m_14256b760 {
extern void FUN_14256b110(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize34(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x34);
    if (index != UINT32_MAX) {
        FUN_14256b110(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_14256b760

// @f4 0x14256b7d0
namespace f4m_14256b7d0 {
struct MovementErrorFrame;  // MovementErrorFrame

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MovementErrorFrameArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 52  /* sizeof(MovementErrorFrame) */);
}
}   // namespace f4m_14256b7d0

// @f4 0x14256b810
namespace f4m_14256b810 {
struct MovementErrorFrame;  // MovementErrorFrame

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MovementErrorFrameArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14256b810

// @f4 0x14256b840
namespace f4m_14256b840 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 DAT_1438487e0;

struct MovementErrorFrame {
    NiPoint3 PredictedLocation, ActualLocation, PredictedDisplacement, ActualDisplacement;
    float fFrameDelta;

    MovementErrorFrame()
        : PredictedLocation(DAT_1438487e0), ActualLocation(DAT_1438487e0),
          PredictedDisplacement(DAT_1438487e0), ActualDisplacement(DAT_1438487e0), fFrameDelta(FLT_MAX) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14256b840
void BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    MovementErrorFrame* next = static_cast<MovementErrorFrame*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MovementErrorFrame;
}
}   // namespace f4m_14256b840

// @f4 0x14256b920
namespace f4m_14256b920 {
// Does nothing (an empty override or callback).
void FUN_14256b920()
{
}
}   // namespace f4m_14256b920

// @f4 0x14256b9a0
namespace f4m_14256b9a0 {
struct Vec3_14256b9a0 {
    float x;
    float y;
    float z;
};

struct Src_14256b9a0 {
    Vec3_14256b9a0 pos;
    Vec3_14256b9a0 offset;
};

extern "C" void FUN_14256b9a0(Src_14256b9a0* self, Vec3_14256b9a0* out)
{
    out->x = self->pos.x;
    out->y = self->pos.y;
    out->z = self->pos.z;
    out->x -= self->offset.x;
    out->y -= self->offset.y;
    out->z -= self->offset.z;
}
}   // namespace f4m_14256b9a0

// @f4 0x14256b9e0
namespace f4m_14256b9e0 {
// src: reasoned name

void FUN_14256b040(void*, void*);

bool FUN_14256b9e0(char* rcx, char* rdx)
{
    FUN_14256b040(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256b9e0

// @f4 0x14256ba00
namespace f4m_14256ba00 {
extern "C" void FUN_14256baa0(void* self, uint32_t count);
extern "C" void FUN_14256b040(void* item, void* arg);

struct Cls_14256b370 {
    void* vtable;
};

struct Arr_14256b370 {
    void* data;
    uint32_t size;
};

extern "C" bool FUN_14256ba00(Cls_14256b370* self, Arr_14256b370* arr)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*GetCountFn)(Cls_14256b370*, uint32_t*);
    GetCountFn fn = reinterpret_cast<GetCountFn>(vtbl[4]);
    fn(self, &count);
    FUN_14256baa0(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arr->data) + static_cast<uint64_t>(i) * 0x34;
            FUN_14256b040(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14256ba00

// @f4 0x14256ba60
namespace f4m_14256ba60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14256ba60(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14256ba60(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 52);
}
}   // namespace f4m_14256ba60

// @f4 0x14256baa0
namespace f4m_14256baa0 {
struct MovementErrorFrame;  // MovementErrorFrame
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_14256b840(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool MovementErrorFrameArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 52  /* sizeof(MovementErrorFrame) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 52  /* sizeof(MovementErrorFrame) */);
        }
        if (result) {
            FUN_14256b840(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_14256b840(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14256baa0

// @f4 0x14256bb40
namespace f4m_14256bb40 {
// src: reasoned name

void FUN_14256af60(void*, void*);

bool FUN_14256bb40(char* rcx, char* rdx)
{
    FUN_14256af60(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256bb40

// @f4 0x14256bb60
namespace f4m_14256bb60 {
// A 52-byte record holding thirteen floating-point channel values.
struct ChannelRecord {
    float channel[13];
};

// A list of records, with the data buffer and the number of valid entries.
struct RecordList {
    ChannelRecord* data; // 0x00
    uint32_t unk08;      // 0x08
    uint32_t unk0c;      // 0x0c
    uint32_t count;      // 0x10
};

// A destination that receives the channel values through a virtual interface.
struct FloatSink {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void prepare(uint32_t count) = 0;
};

void FUN_14256af60(ChannelRecord* record, FloatSink* sink);

// Copies every record of the list into the sink.
bool FUN_14256bb60(FloatSink* sink, RecordList* list) {
    uint32_t count = list->count;
    sink->prepare(count);
    if (count == 0) {
        return true;
    }
    for (uint32_t i = 0; i < count; ++i) {
        FUN_14256af60(&list->data[i], sink);
    }
    return true;
}
}   // namespace f4m_14256bb60

// @f4 0x14256bbc0
namespace f4m_14256bbc0 {
void FUN_14248b260(void* object, void* target);

struct Stream_14256bbc0 {
    virtual void Unused0();
    virtual void WriteFloat(float value);
};

// Writes the object's common part (FUN_14248b260), then its three floats at +0x30, +0x34 and +0x38 to the stream.
void FUN_14256bbc0(char* object, Stream_14256bbc0* stream)
{
    FUN_14248b260(object, stream);
    stream->WriteFloat(*reinterpret_cast<float*>(object + 0x30));
    stream->WriteFloat(*reinterpret_cast<float*>(object + 0x34));
    stream->WriteFloat(*reinterpret_cast<float*>(object + 0x38));
}
}   // namespace f4m_14256bbc0

// @f4 0x14256bc10
namespace f4m_14256bc10 {
void FUN_14248b130(void* object, void* target);

struct Stream_14256bc10 {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Passes the object's common part (FUN_14248b130), then its three 32-bit values at +0x30, +0x34 and +0x38, through
// the stream.
void FUN_14256bc10(char* object, Stream_14256bc10* stream)
{
    FUN_14248b130(object, stream);
    stream->Transfer(object + 0x30);
    stream->Transfer(object + 0x34);
    stream->Transfer(object + 0x38);
}
}   // namespace f4m_14256bc10

// @f4 0x14256bc60
namespace f4m_14256bc60 {
struct Cls_14256bc60 {
    float f00;
    float f04;
    float f08;
    float f0c;
};

struct Vtbl_14256bc60 {
    void* unk00;
    void (__fastcall* fn08)(void* self, float value);
};

extern "C" void FUN_14256bc60(Cls_14256bc60* self, void* obj)
{
    Vtbl_14256bc60* vtbl = *reinterpret_cast<Vtbl_14256bc60**>(obj);
    vtbl->fn08(obj, self->f00);
    vtbl = *reinterpret_cast<Vtbl_14256bc60**>(obj);
    vtbl->fn08(obj, self->f04);
    vtbl = *reinterpret_cast<Vtbl_14256bc60**>(obj);
    vtbl->fn08(obj, self->f08);
    vtbl = *reinterpret_cast<Vtbl_14256bc60**>(obj);
    vtbl->fn08(obj, self->f0c);
}
}   // namespace f4m_14256bc60

// @f4 0x14256bcc0
namespace f4m_14256bcc0 {
class DispatchInterface14256bcc0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14256bcc0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14256bcc0_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14256bcc0_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_14256bcc0(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface14256bcc0_19*>(arg2)->Invoke(arg1);
    reinterpret_cast<DispatchInterface14256bcc0_26*>(arg2)->Invoke(arg1 + 0x4);
    reinterpret_cast<DispatchInterface14256bcc0_33*>(arg2)->Invoke(arg1 + 0x8);
    return reinterpret_cast<DispatchInterface14256bcc0_4a*>(arg2)->Invoke(arg1 + 0xc);
}
}   // namespace f4m_14256bcc0

// @f4 0x14256bd10
namespace f4m_14256bd10 {
// Returns the fixed value 0x9205e; what the value means is not known yet.
int FUN_14256bd10()
{
    return 0x9205e;
}
}   // namespace f4m_14256bd10

// @f4 0x14256bd20
namespace f4m_14256bd20 {
extern void* DAT_1438ad8e8;

void* FUN_14256bd20()
{
    return DAT_1438ad8e8;
}
}   // namespace f4m_14256bd20

// @f4 0x14256bd30
namespace f4m_14256bd30 {
// src: reasoned name

extern unsigned char DAT_143036a78[];

void* FUN_14256bd30()
{
    return DAT_143036a78;
}
}   // namespace f4m_14256bd30

// @f4 0x14256be00
namespace f4m_14256be00 {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope_14256be00
{
    FunctorScope_14256be00(A* apAllocator) : functor(apAllocator) {}
    ~FunctorScope_14256be00() { functor.allocator = 0; }
    BSTArrayAllocatorFunctor<A> functor;
};

// The element store is reserved while the functor lives; the item is written after it is gone.
static __forceinline uint32_t Reserve(BSTArrayHeapAllocator* apAllocator, BSTArrayBase* apBase)
{
    FunctorScope_14256be00<BSTArrayHeapAllocator> scope(apAllocator);
    return apBase->AddUninitialized(scope.functor, apAllocator->capacity, 4);
}

namespace BSPlatform {
class BSBNetAccountInfo {
public:
    void AcceptLegalDocument(int aiDocumentId);
    char pad0[0x28];
    typedef struct {
        void* data;
        uint32_t capacity;
        char pad_c[4];
        BSTArrayBase base;
    } Array;
    Array AcceptedLegalDocuments;
};
}

// src: PC_PDB_2019 0x14256be00
void BSPlatform::BSBNetAccountInfo::AcceptLegalDocument(int aiDocumentId)
{
    typedef struct { uint32_t v; } I; I i; i.v = 0;
    typedef struct { uint32_t v; } N; N n; n.v = AcceptedLegalDocuments.base.size;
    if (n.v != 0) {
        typedef struct { int* p; } P; P d; d.p = (int*)AcceptedLegalDocuments.data;
        do { if (d.p[i.v] == aiDocumentId) return; ++i.v; } while (i.v < n.v);
    }
    BSPlatform::BSBNetAccountInfo::Array* a = &AcceptedLegalDocuments;
    BSTArrayHeapAllocator* alloc = (BSTArrayHeapAllocator*)a;
    uint32_t index = Reserve(alloc, &a->base);
    if (index == 0xffffffff) return;
    int* item = (int*)a->data + index;
    if (item) *item = aiDocumentId;
}
}   // namespace f4m_14256be00

// @f4 0x14256be90
namespace f4m_14256be90 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void FUN_14256bf20(void*);

void FUN_14256be90(Object* apArg1)
{
    FUN_14256bf20(&apArg1->m28);
}
}   // namespace f4m_14256be90

// @f4 0x14256bea0
namespace f4m_14256bea0 {
// src: PC_PDB_2019 0x14256bea0
// void BSPlatform::BSBNetAccountInfo::Clear() (BSPlatform/BSBNetAccountInfo.cpp): empties the account details.

extern const char DAT_142c4bb83[];   // ""

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>)
template <class T, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    bool Set(const T* string, uint64_t maxLength = 0);

    T* pString;         // 00
    uint16_t sLen;      // 08
    uint16_t sMaxLen;   // 0a
};

// The heap array of accepted legal documents (BSTArray<int, BSTArrayHeapAllocator>).
struct IntArray14256bea0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear(bool abFreeMemory)
    {
        if (data) {
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

// src: PC_PDB_2019 (BSPlatform::BSBNetAccountInfo)
class BSBNetAccountInfo
{
public:
    void Clear();

    BSStringT<char, -1, DynamicMemoryManagementPol> sEmailAddress;   // 00
    BSStringT<char, -1, DynamicMemoryManagementPol> sUsername;       // 10
    bool bNewsOptIn;                                                 // 20
    bool bCoppaCompliant;                                            // 21
    IntArray14256bea0 AcceptedLegalDocuments;                        // 28
};

void BSBNetAccountInfo::Clear()
{
    sEmailAddress.Set(DAT_142c4bb83);
    sUsername.Set(DAT_142c4bb83);
    bNewsOptIn = false;
    bCoppaCompliant = false;
    AcceptedLegalDocuments.Clear(true);
}

}   // namespace BSPlatform
}   // namespace f4m_14256bea0

// @f4 0x14256bf00
namespace f4m_14256bf00 {
// Answers whether the 16-bit count at offset 0x8 is non-zero and the flag at offset 0x21 is set.
bool FUN_14256bf00(const char* object)
{
    return *reinterpret_cast<const unsigned short*>(object + 0x8) != 0 && object[0x21] != 0;
}
}   // namespace f4m_14256bf00
