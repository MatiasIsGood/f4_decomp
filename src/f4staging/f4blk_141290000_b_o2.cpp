// src/f4staging/f4blk_141290000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x14129b220
namespace f4m_14129b220 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14129b220(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14129b220

// @f4 0x14129b270
namespace f4m_14129b270 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_14129b7c0(void* context, void* item);

void FUN_14129b270(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_14129b7c0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_14129b270

// @f4 0x14129b2e0
namespace f4m_14129b2e0 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_14129a8a0(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_14129ab00(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_14129b2e0(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_14129a8a0(list, context, 0, last);
            if (pivot != 0)
                FUN_14129ab00(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_14129ab00(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_14129b2e0

// @f4 0x14129b360
namespace f4m_14129b360 {
struct SortContext;

// Array sorted in place by index range.
struct SortArray
{
    uint8_t pad00[0x10];
    uint32_t size;  // 0x10
};

uint32_t FUN_14129a9d0(SortArray* array, SortContext* context, uint32_t low, uint32_t high);
void FUN_14129ab90(SortArray* array, SortContext* context, uint32_t low, uint32_t high);

// Sorts the whole array: one quick sort step, then the halves through the recursive routine.
void FUN_14129b360(SortArray* array, SortContext* context)
{
    uint32_t size = array->size;
    if (size > 1)
    {
        uint32_t low = 0;
        uint32_t high = size - 1;
        if (low < high)
        {
            uint32_t pivot = FUN_14129a9d0(array, context, low, high);
            if (pivot)
                FUN_14129ab90(array, context, low, pivot - 1);
            if (pivot < array->size - 1)
                FUN_14129ab90(array, context, pivot + 1, high);
        }
    }
}
}   // namespace f4m_14129b360

// @f4 0x14129b3e0
namespace f4m_14129b3e0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_14129b3e0(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_14129b3e0

// @f4 0x14129b480
namespace f4m_14129b480 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_14129b480(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_14129b480

// @f4 0x14129b520
namespace f4m_14129b520 {
struct Node_14129b520;
struct Leaf_14129b520;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14129b520 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14129b520* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14129b520* AsLeaf();
};

struct Node_14129b520 {
    uint8_t unk00[0x128];
    Object_14129b520** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_141299b30(void* visitor, Leaf_14129b520* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_14129b520(Object_14129b520* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14129b520* leaf = object->AsLeaf()) {
            result = FUN_141299b30(visitor, leaf);
        } else if (Node_14129b520* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14129b520* child = node->children[i];
                result = FUN_14129b520(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14129b520

// @f4 0x14129b5e0
namespace f4m_14129b5e0 {
struct InitializedOwner14129b5e0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner14129b5e0* FUN_14129b5e0(InitializedOwner14129b5e0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_14129b5e0

// @f4 0x14129b610
namespace f4m_14129b610 {
struct InitializedOwner14129b610 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner14129b610* FUN_14129b610(InitializedOwner14129b610* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_14129b610

// @f4 0x14129b640
namespace f4m_14129b640 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14129b640: construct the array allocator and base, then return it.
void* FUN_14129b640(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14129b640

// @f4 0x14129b660
namespace f4m_14129b660 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_14129bb90(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the LoadingMenu creator with the UI, creating the UI on first use.  src: STRING "LoadingMenu"
Registration* FUN_14129b660(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "LoadingMenu", FUN_14129bb90, argument);
    return registration;
}
}   // namespace f4m_14129b660

// @f4 0x14129b6e0
namespace f4m_14129b6e0 {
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

    void FUN_14129b6e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14129b6e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14129b6e0

// @f4 0x14129b710
namespace f4m_14129b710 {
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

    void FUN_14129b710();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14129b710()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14129b710

// @f4 0x14129b740
namespace f4m_14129b740 {
struct TESLoadScreen;  // TESLoadScreen
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14129b740();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESLoadScreenPtrArray::FUN_14129b740()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14129b740

// @f4 0x14129b7c0
namespace f4m_14129b7c0 {
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145aa4278[];
unsigned char FUN_1404dff40(__int64);
unsigned char FUN_1404dff60(__int64);
int FUN_141b10d80(__int64, __int64, int, int);

int FUN_14129b7c0(__int64 a0, __int64 a1)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned char v1009;
    __int64 v1010;
    __int64 v1023;
    unsigned char v1028;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;
    unsigned int v1044;
    unsigned int v1049;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    
    unsigned int v1065;
    __int64 v1066;
    unsigned int v1067;
    unsigned int v1072;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    unsigned int v1087;
    __int64 v1088;
    unsigned int v1089;
    unsigned int v1094;
    __int64 v1104;
    __int64 v1105;
    __int64 v1106;
    unsigned int v1107;
    __int64 t13;
    __int64 t22;
    __int64 t29;
    v1004 = (__int64)((__int64)(*(__int64*)DAT_145aa4278));
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    if ((unsigned char)*(unsigned char*)((char*)(v1004) + 37) != (unsigned char)0) {
        v1007 = (unsigned int)(*(int*)((char*)((__int64)(a1)) + 16));
        v1008 = (unsigned int)(v1007 >> (unsigned char)10);
        v1009 = (unsigned char)((unsigned char)(v1008) & (unsigned char)1);
    } else {
        v1010 = (__int64)((__int64)(a1));
        v1009 = (unsigned char)FUN_1404dff40((__int64)(v1010));
    }
    __int64 v1064;
    if (v1009 != (unsigned char)0) {
        v1023 = (__int64)(v1005);
        v1028 = (unsigned char)FUN_1404dff60((__int64)(v1023));
        if (v1028 == (unsigned char)0) {
            v1037 = (__int64)(*(__int64*)((char*)(v1006) + 8));
            *(int*)((char*)(v1037)) += (int)1;
            v1038 = (__int64)(*(__int64*)((char*)(v1005) + 40));
            if (v1038 == (__int64)0) goto L14129b8c1;
            if ((__int64)*(__int64*)((char*)(v1038)) == (__int64)0) goto L14129b8c1;
            v1039 = (__int64)(*(__int64*)((char*)(v1006) + 16));
            v1040 = (__int64)((__int64)DAT_142c49db8);
            v1041 = (__int64)((__int64)&lframe);
            v1042 = (unsigned int)(*(int*)((char*)(v1039) + 16));
            v1043 = (__int64)(v1039 + (__int64)24);
            v1044 = (unsigned int)((int)8);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1040);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1039);
            v1049 = (int)FUN_141b10d80((__int64)(v1043), (__int64)(v1041), (int)((int)(v1042)), (int)((int)(v1044)));
            if (v1049 != (unsigned int)(-1)) {
                v1058 = (unsigned int)(v1049);
                v1059 = (__int64)(*(__int64*)((char*)(v1039) + 8));
                t13 = (__int64)(v1058 << (int)3);
                v1060 = (__int64)(v1059 + t13);
                if (v1060 != (__int64)0) {
                    *(__int64*)((char*)(v1060)) = (__int64)(v1005);
                }
            }
            *(int*)((char*)(v1006) + 32) += (int)1;
            goto L14129b8c1;
        }
        v1061 = (__int64)(*(__int64*)((char*)(v1005) + 40));
        if (v1061 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1061)) != (__int64)0) {
                v1062 = (__int64)(*(__int64*)((char*)(v1006) + 16));
                v1063 = (__int64)((__int64)DAT_142c49db8);
                v1064 = (__int64)((__int64)&lframe);
                v1065 = (unsigned int)(*(int*)((char*)(v1062) + 16));
                v1066 = (__int64)(v1062 + (__int64)24);
                v1067 = (unsigned int)((int)8);
                *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1063);
                *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1062);
                v1072 = (int)FUN_141b10d80((__int64)(v1066), (__int64)(v1064), (int)((int)(v1065)), (int)((int)(v1067)));
                if (v1072 != (unsigned int)(-1)) {
                    v1081 = (unsigned int)(v1072);
                    v1082 = (__int64)(*(__int64*)((char*)(v1062) + 8));
                    t22 = (__int64)(v1081 << (int)3);
                    v1083 = (__int64)(v1082 + t22);
                    if (v1083 != (__int64)0) {
                        *(__int64*)((char*)(v1083)) = (__int64)(v1005);
                    }
                }
            }
        }
        L14129b8c1:;
        v1084 = (__int64)(*(__int64*)((char*)(v1006) + 24));
        v1085 = (__int64)((__int64)DAT_142c4a948);
        v1086 = (__int64)((__int64)&lframe);
        v1087 = (unsigned int)(*(int*)((char*)(v1084) + 8));
        v1088 = (__int64)(v1084 + (__int64)16);
        v1089 = (unsigned int)((int)8);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1085);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1084);
        v1094 = (int)FUN_141b10d80((__int64)(v1088), (__int64)(v1086), (int)((int)(v1087)), (int)((int)(v1089)));
        if (v1094 != (unsigned int)(-1)) {
            v1104 = (unsigned int)(v1094);
            v1105 = (__int64)(*(__int64*)((char*)(v1084)));
            t29 = (__int64)(v1104 << (int)3);
            v1106 = (__int64)(v1105 + t29);
            v1107 = (unsigned int)((int)1);
            if (v1106 == (__int64)0) {
              ;
      return (int)((int)(v1107));
            }
            *(__int64*)((char*)(v1106)) = (__int64)(v1005);
            return (int)((int)(v1107));
        }
    }
    v1107 = (unsigned int)((int)1);
    ;
    return (int)((int)(v1107));
}
}   // namespace f4m_14129b7c0

// @f4 0x14129b930
namespace f4m_14129b930 {
extern "C" bool FUN_1404dff60(void* self);

extern "C" int FUN_14129b930(void* self, void** a, void** b)
{
    if (FUN_1404dff60(*a)) {
        if (!FUN_1404dff60(*b)) {
            return 1;
        }
    }
    if (!FUN_1404dff60(*a)) {
        if (FUN_1404dff60(*b)) {
            return -1;
        }
    }
    return 0;
}
}   // namespace f4m_14129b930

// @f4 0x14129b9b0
namespace f4m_14129b9b0 {
extern "C" void FUN_141296d40(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_14129b9b0(unsigned int flag);
};

void *ObjectStub::FUN_14129b9b0(unsigned int flag)
{
    FUN_141296d40(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_14129b9b0

// @f4 0x14129b9f0
namespace f4m_14129b9f0 {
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
uint32_t FUN_14129b9f0(ScrapPointerArray* array, void* const& value)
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
}   // namespace f4m_14129b9f0

// @f4 0x14129ba50
namespace f4m_14129ba50 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14129ba50(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_14129ba50(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_14129ba50

// @f4 0x14129bab0
namespace f4m_14129bab0 {
struct TESLoadScreen;  // TESLoadScreen
class ScrapHeap;

// BSTArray<TESLoadScreen*, BSScrapArrayAllocator>
struct TESLoadScreenPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESLoadScreenPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESLoadScreen*));
}
}   // namespace f4m_14129bab0

// @f4 0x14129baf0
namespace f4m_14129baf0 {
struct TESLoadScreen;  // TESLoadScreen

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESLoadScreenPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESLoadScreen*));
}
}   // namespace f4m_14129baf0

// @f4 0x14129bb30
namespace f4m_14129bb30 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14129bb30(bool enable);
};

void NiCamera::FUN_14129bb30(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14129bb30

// @f4 0x14129bb60
namespace f4m_14129bb60 {
struct TESLoadScreen;  // TESLoadScreen

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESLoadScreenPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14129bb60

// @f4 0x14129bc90
namespace f4m_14129bc90 {
struct TESLoadScreen;  // TESLoadScreen

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESLoadScreenPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESLoadScreen*));
}
}   // namespace f4m_14129bc90

// @f4 0x14129bd70
namespace f4m_14129bd70 {
extern int DAT_145adbe98;
extern unsigned char DAT_145adbe90[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf33f0();

void* FUN_14129bd70()
{
    if ((DAT_145adbe98 & 1) == 0)
    {
        DAT_145adbe98 = DAT_145adbe98 | 1;
        FUN_141b41d40(DAT_145adbe90, "VATS");
        FUN_142936bcc(FUN_142bf33f0);
    }
    return DAT_145adbe90;
}
}   // namespace f4m_14129bd70

// @f4 0x14129bdd0
namespace f4m_14129bdd0 {
void FUN_14129bdd0(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14129bdd0

// @f4 0x14129bef0
namespace f4m_14129bef0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14129bef0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129bef0

// @f4 0x14129bf40
namespace f4m_14129bf40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14129bf40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14129bf40

// @f4 0x14129bfb0
namespace f4m_14129bfb0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14129bfb0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14129bfb0
