// src/f4staging/f4blk_1424e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1424e30f0
namespace f4m_1424e30f0 {
extern const char DAT_1438a3fb0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_1424e30f0(Entry* entry)
{
    entry->field_10 = DAT_1438a3fb0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1424e30f0

// @f4 0x1424e3150
namespace f4m_1424e3150 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438a3fb0;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_1424e3150(InitObject* self)
{
    self->vtable = &DAT_1438a3fb0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1424e3150

// @f4 0x1424e31b0
namespace f4m_1424e31b0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1424e31b0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1424e31b0

// @f4 0x1424e31f0
namespace f4m_1424e31f0 {
extern const char DAT_1438a3fb0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_1424e31f0(Entry* entry)
{
    entry->field_10 = DAT_1438a3fb0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1424e31f0

// @f4 0x1424e3270
namespace f4m_1424e3270 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1424e3270(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1424e3270

// @f4 0x1424e32b0
namespace f4m_1424e32b0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1424e32b0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1424e32b0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1424e32b0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438a3fb0;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1424e32b0* FUN_1424e32b0(InitObject_1424e32b0* self)
{
    self->vtable = &DAT_1438a3fb0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1424e32b0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1424e32b0

// @f4 0x1424e3390
namespace f4m_1424e3390 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;

    ArrayStorage();
};

struct ArrayCount
{
    uint32_t count;

    ArrayCount();
};

struct Array
{
    ArrayStorage storage;
    ArrayCount length;
};

struct Collection
{
    uint32_t state;
    Array pending;
    Array active;
    Array completed;

    Collection() : state(0) {}
    Collection* FUN_1424e3390();
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
ArrayCount* FUN_141b10d00(ArrayCount* count);

inline ArrayStorage::ArrayStorage()
{
    FUN_141b10fd0(this);
}

inline ArrayCount::ArrayCount()
{
    FUN_141b10d00(this);
}

Collection* Collection::FUN_1424e3390()
{
    this->Collection::Collection();
    return this;
}
}   // namespace f4m_1424e3390

// @f4 0x1424e3480
namespace f4m_1424e3480 {
extern "C" void FUN_1424e2ec0(void* dst, void* src);

struct Cls_1424e3480 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
    uint8_t unk18[0x18];
};

struct RefCounted_1424e3480 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" Cls_1424e3480* FUN_1424e3480(Cls_1424e3480* self, Cls_1424e3480* src)
{
    self->ptr00 = src->ptr00;
    self->ptr08 = src->ptr08;
    void* p08 = src->ptr08;
    if (p08 != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted_1424e3480*>(p08)->refCount);
    }
    self->ptr10 = src->ptr10;
    void* p10 = src->ptr10;
    if (p10 != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted_1424e3480*>(p10)->refCount);
    }
    FUN_1424e2ec0(reinterpret_cast<uint8_t*>(self) + 0x18, reinterpret_cast<uint8_t*>(src) + 0x18);
    return self;
}
}   // namespace f4m_1424e3480

// @f4 0x1424e34d0
namespace f4m_1424e34d0 {
class NavMesh;
class BSNavmeshObstacleData;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy> class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer();

private:
    T* pointer;
};

template <class T> class NiPointer;

// The shared array declarations do not yet expose these constructors.
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray {
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&arrayBase);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class DynamicNavmesh {
    class BuildThread {
        struct NavmeshReplacementRecord {
            NavmeshReplacementRecord();

            uint64_t navmeshKey;
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> previousNavmesh;
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> replacementNavmesh;
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> obstacles;
        };
    };
};

// src: PC_PDB_2019 0x1424e34d0
DynamicNavmesh::BuildThread::NavmeshReplacementRecord::NavmeshReplacementRecord() {}
}   // namespace f4m_1424e34d0

// @f4 0x1424e3510
namespace f4m_1424e3510 {
__declspec(align(16)) struct NiMatrix3 {
    float entry[3][4];

    void CopyFrom(const NiMatrix3& other)
    {
        _mm_store_ps(entry[0], _mm_load_ps(other.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(other.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(other.entry[2]));
    }
};

__declspec(align(16)) struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    void CopyFrom(const NiTransform& other)
    {
        rotate.CopyFrom(other.rotate);
        scale = 1.0f;
        _mm_store_ps(&translate.x, _mm_load_ps(&other.translate.x));
    }
};

// Object counted by an intrusive reference count at +0x30.
struct CountedObject;

// BSTArray of counted pointers; FUN_1424e2ec0 is its copy constructor.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    PointerArray* FUN_1424e2ec0(const PointerArray& other);
};

struct Entry {
    uint32_t unk00;
    uint8_t unk04;
    NiTransform transform;
    NiPoint3 unk50;
    NiPoint3 unk5C;
    uint64_t unk68;
    CountedObject* unk70;
    NiPoint3 unk78;
    NiPoint3 unk84;
    PointerArray unk90;
    PointerArray unkA8;

    Entry* FUN_1424e3510(const Entry& other);
};

// Copies every member of other into this entry, taking a reference on the counted object.
Entry* Entry::FUN_1424e3510(const Entry& other)
{
    unk00 = other.unk00;
    unk04 = other.unk04;
    transform.CopyFrom(other.transform);
    unk50 = other.unk50;
    unk5C = other.unk5C;
    unk70 = other.unk70;
    if (other.unk70)
        _InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(other.unk70) + 0x30));
    unk78 = other.unk78;
    unk84 = other.unk84;
    unk90.FUN_1424e2ec0(other.unk90);
    unkA8.FUN_1424e2ec0(other.unkA8);
    return this;
}
}   // namespace f4m_1424e3510

// @f4 0x1424e35f0
namespace f4m_1424e35f0 {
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

namespace DynamicNavmesh {
// One change made to a navmesh at run time.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class OperationRecord {
public:
    OperationRecord();

    uint8_t unknown00[0x4c];
    float scale;
    uint8_t unknown50[0x20];
    void* navmesh;
    uint8_t unknown78[0x18];
    BSTArray triangles;
    BSTArray vertices;
};

// src: modding community (Buffout 4 PDB)
OperationRecord::OperationRecord() : scale(1.0f), navmesh(0)
{
}
}
}   // namespace f4m_1424e35f0

// @f4 0x1424e3660
namespace f4m_1424e3660 {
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

    void FUN_1424e3660();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424e3660()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424e3660

// @f4 0x1424e3690
namespace f4m_1424e3690 {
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

    void FUN_1424e3690();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424e3690()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424e3690

// @f4 0x1424e36c0
namespace f4m_1424e36c0 {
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

    void FUN_1424e36c0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424e36c0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424e36c0

// @f4 0x1424e36f0
namespace f4m_1424e36f0 {
struct NavMeshInfo;  // NavMeshInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424e36f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NavMeshInfoPtrArray::FUN_1424e36f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424e36f0

// @f4 0x1424e3730
namespace f4m_1424e3730 {
struct RefA {
    void** vtable;
    volatile long refCount;
};

struct RefB {
    void** vtable;
    uint8_t body[0x28];
    volatile long refCount;
};

struct Entry {
    RefA* first;
    RefB* second;
    uint8_t tail[0x10];
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10fc0(void* p);
void FUN_141b11250(void* p);

typedef void (*DtorFnA)(RefA*, int);
typedef void (*DtorFnB)(RefB*, int);

static inline void ReleaseA(RefA* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            ((DtorFnA)obj->vtable[0])(obj, 1);
        }
    }
}

static inline void ReleaseB(RefB* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            ((DtorFnB)obj->vtable[0])(obj, 1);
        }
    }
}

void FUN_1424e3730(EntryArray* arr)
{
    if (arr->data) {
        if (arr->size) {
            uint8_t* base = (uint8_t*)arr->data + 8;
            Entry* e = (Entry*)base;
            uint64_t count = arr->size;
            do {
                ReleaseB(*(RefB**)((uint8_t*)e + 0x10));
                ReleaseA(*(RefA**)e);
                e = (Entry*)((uint8_t*)e + 0x20);
                --count;
            } while (count != 0);
        }
        arr->Deallocate();
        arr->size = 0;
    }
    FUN_141b10fc0((uint8_t*)arr + 0x10);
    FUN_141b11250(arr);
}
}   // namespace f4m_1424e3730

// @f4 0x1424e37c0
namespace f4m_1424e37c0 {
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

    void FUN_1424e37c0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424e37c0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424e37c0

// @f4 0x1424e37f0
namespace f4m_1424e37f0 {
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

    void FUN_1424e37f0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424e37f0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424e37f0

// @f4 0x1424e3820
namespace f4m_1424e3820 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_1424e55a0(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_1424e3820(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		FUN_1424e55a0(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	FUN_141b10fc0(&apThis->kBase);
	FUN_141b11250(&apThis->kAlloc);
}
}   // namespace f4m_1424e3820

// @f4 0x1424e3860
namespace f4m_1424e3860 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_1424e5690(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_1424e3860(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		FUN_1424e5690(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	FUN_141b10fc0(&apThis->kBase);
	FUN_141b11250(&apThis->kAlloc);
}
}   // namespace f4m_1424e3860

// @f4 0x1424e38a0
namespace f4m_1424e38a0 {
struct DynamicNavmesh_PrecutActivationRecord;  // DynamicNavmesh::PrecutActivationRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_PrecutActivationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424e38a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DynamicNavmesh_PrecutActivationRecordArray::FUN_1424e38a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424e38a0

// @f4 0x1424e38e0
namespace f4m_1424e38e0 {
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

    void FUN_1424e38e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424e38e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424e38e0

// @f4 0x1424e3a20
namespace f4m_1424e3a20 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);
struct RefObj_1424e3a20 {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long refCount;
};
struct SmartPtr_1424e3a20 {
    RefObj_1424e3a20* ptr;
    ~SmartPtr_1424e3a20() {
        RefObj_1424e3a20* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) p->ReleaseThis(1);
    }
};
struct Page_1424e3a20 { SmartPtr_1424e3a20 items[32]; Page_1424e3a20* next; };
// Releases remaining smart pointers and resets queue pages.
// src: reasoned name
struct ChunkQueue_1424e3a20 {
    uint64_t unk00; Page_1424e3a20* head; Page_1424e3a20** tailNext; Page_1424e3a20* tail;
    Page_1424e3a20* freeList; SmartPtr_1424e3a20* headPtr; SmartPtr_1424e3a20* curItem; uint32_t count;
    void PopFront() {
        Page_1424e3a20* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, head); head = next;
    }
    ~ChunkQueue_1424e3a20();
};
ChunkQueue_1424e3a20::~ChunkQueue_1424e3a20() {
    while (count != 0) { curItem->~SmartPtr_1424e3a20(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1424e3a20* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_1424e3a20

// @f4 0x1424e3b50
namespace f4m_1424e3b50 {
struct ScatterEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    ScatterEntry* next;
};

void FUN_1424e5bd0(uint16_t* key, uint16_t* value);

struct ScrapHeap
{
    void FUN_141b14580(void* memory);
};

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    ScrapHeap* heap;
    ScatterEntry* entries;

    void FUN_1424e3b50();
};

void ScatterTable::FUN_1424e3b50()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                FUN_1424e5bd0(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        heap->FUN_141b14580(entries);
        capacity = 0;
        free = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        free = 0;
    }
    lastFree = 0;
}
}   // namespace f4m_1424e3b50

// @f4 0x1424e3c50
namespace f4m_1424e3c50 {
struct MemoryManager;
struct PathingData
{
    long references;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1424e3cb0(PathingData* data);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* buffer, bool aligned);

struct PathingDataReference
{
    PathingData* data;

    void FUN_1424e3c50();
};

void PathingDataReference::FUN_1424e3c50()
{
    PathingData* held = data;
    if (held && !_InterlockedDecrement(&held->references))
    {
        FUN_1424e3cb0(held);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, held, false);
    }
}
}   // namespace f4m_1424e3c50

// @f4 0x1424e3cb0
namespace f4m_1424e3cb0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray of plain elements.
struct PlainArray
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

// BSTArray whose elements have destructors.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1424e5690(uint32_t start, uint32_t count);

    void Destroy()
    {
        if (allocator.data)
        {
            FUN_1424e5690(0, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

struct ArrayOwner
{
    const void* const* vtable;
    ItemArray items;
    PlainArray second;
    PlainArray third;

    void FUN_1424e3cb0();
};

// Tears the three arrays down in reverse order.
void ArrayOwner::FUN_1424e3cb0()
{
    third.Destroy();
    second.Destroy();
    items.Destroy();
}
}   // namespace f4m_1424e3cb0

// @f4 0x1424e3d60
namespace f4m_1424e3d60 {
struct Object;
struct Type1_a8;

struct Member68_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x50];
	BSTArrayHeapAllocator k50;
	unsigned int u60;
	char pad64[0x4];
	Member68_Object k68;
	BSTArrayHeapAllocator k80;
	unsigned int u90;
	char pad94[0x4];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	Type1_a8* pa8;
};

struct Type1_a8
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_1424e3cb0(Type1_a8*);
void FUN_141b0f450(void*, void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_1424e3730(void*);
void FUN_1424e55a0(void*, unsigned int, unsigned int);
void FUN_141b159c0(Object*);

void FUN_1424e3d60(Object* apThis)
{
	Type1_a8* v0 = apThis->pa8;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	FUN_1424e3cb0(v0);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	CloseHandle((void*)apThis->ua0);
	CloseHandle((void*)apThis->u98);
	if (apThis->k80.data)
	{
	apThis->k80.Deallocate();
	apThis->u90 = 0;
	}
	FUN_141b10fc0(&apThis->u90);
	FUN_141b11250(&apThis->k80);
	FUN_1424e3730(&apThis->k68);
	if (apThis->k50.data)
	{
	FUN_1424e55a0(&apThis->k50, 0, apThis->u60);
	apThis->k50.Deallocate();
	apThis->u60 = 0;
	}
	FUN_141b10fc0(&apThis->u60);
	FUN_141b11250(&apThis->k50);
	FUN_141b159c0(apThis);
}
}   // namespace f4m_1424e3d60

// @f4 0x1424e3e60
namespace f4m_1424e3e60 {
struct Cls_1424e3e60_18 {
    void* vtable;
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Cls_1424e3e60_08 {
    void* vtable;
    volatile long refCount;
};

struct Cls_1424e3e60 {
    uint8_t unk00[0x8];
    Cls_1424e3e60_08* ptr08;
    uint8_t unk10[0x8];
    Cls_1424e3e60_18* ptr18;
};

extern "C" void FUN_1424e3e60(Cls_1424e3e60* self)
{
    Cls_1424e3e60_18* p18 = self->ptr18;
    if (p18 != nullptr) {
        if (_InterlockedDecrement(&p18->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p18);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p18, 1);
        }
    }
    Cls_1424e3e60_08* p08 = self->ptr08;
    if (p08 != nullptr) {
        if (_InterlockedDecrement(&p08->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p08);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p08, 1);
        }
    }
}
}   // namespace f4m_1424e3e60

// @f4 0x1424e3eb0
namespace f4m_1424e3eb0 {
extern "C" void FUN_1407620b0(void* self);

struct RefCounted_1424e3eb0 {
    virtual void FUN_0000(int flags);
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Cls_1424e3eb0 {
    uint8_t unk00[0x8];
    RefCounted_1424e3eb0* ptr08;
    RefCounted_1424e3eb0* ptr10;
    uint8_t unk18[0x8];
};

extern "C" void FUN_1424e3eb0(Cls_1424e3eb0* self)
{
    FUN_1407620b0(reinterpret_cast<uint8_t*>(self) + 0x18);
    RefCounted_1424e3eb0* p10 = self->ptr10;
    if (p10 != nullptr) {
        if (_InterlockedDecrement(&p10->refCount) == 0) {
            p10->FUN_0000(1);
        }
    }
    RefCounted_1424e3eb0* p08 = self->ptr08;
    if (p08 != nullptr) {
        if (_InterlockedDecrement(&p08->refCount) == 0) {
            p08->FUN_0000(1);
        }
    }
}
}   // namespace f4m_1424e3eb0

// @f4 0x1424e3f10
namespace f4m_1424e3f10 {
extern "C" void FUN_1407620b0(void* self);

struct RefCounted_1424e3f10 {
    virtual void Release(uint32_t flags);
    uint32_t unk08[10];
    volatile long refCount;
};

struct Object_1424e3f10 {
    uint64_t unk00[14];
    RefCounted_1424e3f10* unk70;
    uint64_t unk78[3];
    uint64_t unk90[3];
    uint64_t unkA8[3];
};

extern "C" void FUN_1424e3f10(Object_1424e3f10* self)
{
    FUN_1407620b0(&self->unkA8);
    FUN_1407620b0(&self->unk90);
    RefCounted_1424e3f10* obj = self->unk70;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            obj->Release(1);
        }
    }
}
}   // namespace f4m_1424e3f10

// @f4 0x1424e3f80
namespace f4m_1424e3f80 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_1424e3cb0(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_1424e3f80(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1424e3cb0(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_1424e3f80
