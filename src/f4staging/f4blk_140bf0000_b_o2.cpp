// src/f4staging/f4blk_140bf0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140bfb010
namespace f4m_140bfb010 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb010(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb010

// @f4 0x140bfb0a0
namespace f4m_140bfb0a0 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb0a0(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb0a0

// @f4 0x140bfb130
namespace f4m_140bfb130 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb130(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb130

// @f4 0x140bfb1c0
namespace f4m_140bfb1c0 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb1c0(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb1c0

// @f4 0x140bfb250
namespace f4m_140bfb250 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb250(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb250

// @f4 0x140bfb2e0
namespace f4m_140bfb2e0 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb2e0(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb2e0

// @f4 0x140bfb370
namespace f4m_140bfb370 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb370(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb370

// @f4 0x140bfb400
namespace f4m_140bfb400 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb400(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb400

// @f4 0x140bfb490
namespace f4m_140bfb490 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb490(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb490

// @f4 0x140bfb520
namespace f4m_140bfb520 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb520(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb520

// @f4 0x140bfb5b0
namespace f4m_140bfb5b0 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb5b0(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb5b0

// @f4 0x140bfb640
namespace f4m_140bfb640 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb640(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb640

// @f4 0x140bfb6d0
namespace f4m_140bfb6d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class Owner_140bfb6d0;

// Stand-in for the created object; its constructor is FUN_1420f1890.
class Created_FUN_1420f1890
{
public:
    Created_FUN_1420f1890(Owner_140bfb6d0* owner, void* argument) throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char data[0xb0];
};

struct Handle_140bfb6d0
{
    Created_FUN_1420f1890* object;

    Handle_140bfb6d0(Created_FUN_1420f1890* created) : object(created) {}
};

class Owner_140bfb6d0
{
public:
    Handle_140bfb6d0 FUN_140bfb6d0(void* argument);
};

// Creates the owner's 0xB0-byte object for the argument.
Handle_140bfb6d0 Owner_140bfb6d0::FUN_140bfb6d0(void* argument)
{
    return Handle_140bfb6d0(new Created_FUN_1420f1890(this, argument));
}
}   // namespace f4m_140bfb6d0

// @f4 0x140bfb760
namespace f4m_140bfb760 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb760(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb760

// @f4 0x140bfb7f0
namespace f4m_140bfb7f0 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb7f0(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb7f0

// @f4 0x140bfb880
namespace f4m_140bfb880 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb880(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb880

// @f4 0x140bfb910
namespace f4m_140bfb910 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfb910(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfb910

// @f4 0x140bfb9a0
namespace f4m_140bfb9a0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	float f0;
	float f4;
	float f8;
};



unsigned int FUN_140bfb9a0(Object* apThis, float afArg1, float afArg2, float afArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm48(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm48, v0, 0xc);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f0 = afArg1;
	v1->f4 = afArg2;
	v1->f8 = afArg3;
	}
	}
	return r0;
}
}   // namespace f4m_140bfb9a0

// @f4 0x140bfba30
namespace f4m_140bfba30 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140bfba30(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140bfba30

// @f4 0x140bfba90
namespace f4m_140bfba90 {
// addr: 0x140bfba90
// src: PC_PDB_2019 0x140bfba90
// src: public symbol BSTArray Add of a workshop menu item load task and a point

struct NiPoint3_140bfba90
{
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

class WorkshopMenuItemLoadTask_140bfba90;

struct LoadTaskArray_140bfba90 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;  // 0x10
};

void FUN_140bfbf50(LoadTaskArray_140bfba90* arr, unsigned int auiIndex, unsigned int auiCount,
                   WorkshopMenuItemLoadTask_140bfba90* aP0, NiPoint3_140bfba90 const& aP1);

unsigned int FUN_140bfba90(LoadTaskArray_140bfba90* arr, WorkshopMenuItemLoadTask_140bfba90* aP0,
                           NiPoint3_140bfba90 aP1)
{
    unsigned int cap = arr->capacity;
    unsigned int index = arr->base.AddUninitialized(
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(arr), cap, 0x18);
    if (index != 0xffffffff)
    {
        NiPoint3_140bfba90 point;
        point.x = aP1.x;
        point.y = aP1.y;
        point.z = aP1.z;
        FUN_140bfbf50(arr, index, 1, aP0, point);
    }
    return index;
}
}   // namespace f4m_140bfba90

// @f4 0x140bfbb40
namespace f4m_140bfbb40 {
// src: public symbol name, PC_PDB_2019 0x140bfbb40
// addr: 0x140bfbb40

struct LoadTaskObj_140bfbb40 {
    uint8_t pad0[0xD0];
    void* key;
    uint8_t pad1[0x14];
    uint32_t sub;
};

struct Elem_140bfbb40 {
    LoadTaskObj_140bfbb40* task;
    float v[3];
};

struct ElemArray_140bfbb40 {
    Elem_140bfbb40* data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;
};

extern "C" uint32_t FUN_140bff9f0(ElemArray_140bfbb40* arr, const Elem_140bfbb40* v);

uint32_t FUN_140bfbb40(ElemArray_140bfbb40* arr, const Elem_140bfbb40* v) {
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    while (i < arr->size) {
        if (found != 0xFFFFFFFF) break;
        LoadTaskObj_140bfbb40* a = arr->data[i].task;
        LoadTaskObj_140bfbb40* b = v->task;
        if (a->key == b->key && a->sub == b->sub) found = i;
        ++i;
    }
    uint32_t r = found;
    if (r == 0xFFFFFFFF) r = FUN_140bff9f0(arr, v);
    return r;
}
}   // namespace f4m_140bfbb40

// @f4 0x140bfbe00
namespace f4m_140bfbe00 {
class TESObjectREFR;
struct BaseLoadedInventoryModel;
extern void FUN_140bfe630(BaseLoadedInventoryModel*, const BaseLoadedInventoryModel&) throw();

struct __declspec(align(16)) BaseLoadedInventoryModel {
    unsigned char data[64];
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel& source) { FUN_140bfe630(this, source); }
};

struct DisplayItemModel : public BaseLoadedInventoryModel {
    float itemRotation;
    unsigned uniqueIndex;
    unsigned short column, index, row;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<DisplayItemModel, TESObjectREFR*> DisplayEntry;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140bfbe00
void BSTArray<DisplayEntry, BSTArrayHeapAllocator>::ConstructItems<const DisplayEntry&>(unsigned aiStartIndex, unsigned aiCount, const DisplayEntry& aP0) {
    DisplayEntry* next = static_cast<DisplayEntry*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) DisplayEntry(aP0);
}
}   // namespace f4m_140bfbe00

// @f4 0x140bfbf50
namespace f4m_140bfbf50 {
namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }

private:
    unsigned char taskState[0x28];
    long refCount;
};
class WorkshopMenuItemLoadTask : public NewInventoryMenuItemLoadTask {};
}

template <class T> class NiPointer {
public:
    NiPointer(T* task) : ptr(task) {
        if (task)
            task->IncRefCount();
    }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* task = other.ptr;
        if (task)
            task->IncRefCount();
        ptr = task;
    }

    ~NiPointer() {
        T* task = ptr;
        if (task) {
            const long newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T* ptr;
};

class NiPoint3 { public: float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const First& a, const Second& b) : first(a), second(b) {}
};
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;

typedef nsInventory3DManager::WorkshopMenuItemLoadTask WorkshopTask;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1);
};

template<> template<>
// src: PC_PDB_2019 0x140bfbf50
void BSTArray<LoadEntry, BSTArrayHeapAllocator>::ConstructItems<WorkshopTask*, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, WorkshopTask* aP0, NiPoint3 aP1)
{
    LoadEntry* next = static_cast<LoadEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) LoadEntry(aP0, aP1);
}
}   // namespace f4m_140bfbf50
