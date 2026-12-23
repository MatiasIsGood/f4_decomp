// src/f4staging/f4blk_140aa0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140aab3d0
namespace f4m_140aab3d0 {
extern void* DAT_1459d9dd0;
extern void* DAT_145aa4388;

extern bool FUN_140c1ffd0(void* pointer);
extern bool FUN_1409cc980(void* pointer);

bool FUN_140aab3d0()
{
    if (FUN_140c1ffd0(DAT_1459d9dd0))
    {
        if (!FUN_1409cc980(DAT_145aa4388))
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140aab3d0

// @f4 0x140aab410
namespace f4m_140aab410 {
// src: reasoned name. The first system the check asks: whether it is in the needed state.
class CheckedSystem {
public:
    bool FUN_140c1ffd0();
};

// src: reasoned name. The second system: whether it blocks the action.
class BlockingSystem {
public:
    bool FUN_1409cc980();
};

extern CheckedSystem* DAT_1459d9dd0;
extern BlockingSystem* DAT_145aa4388;

// src: reasoned name. True when the first system is ready and the second does not block.
bool FUN_140aab410()
{
    return DAT_1459d9dd0->FUN_140c1ffd0() && !DAT_145aa4388->FUN_1409cc980();
}
}   // namespace f4m_140aab410

// @f4 0x140aab4b0
namespace f4m_140aab4b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x180];
    int m180; // +0x180
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

extern void* DAT_1459d9dd0;
extern void* DAT_145aa4388;
unsigned char FUN_1409cc980(void*);
unsigned char FUN_140c1ffd0(void*, void*);

bool FUN_140aab4b0(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        apArg1->m0->m0 = (apArg1->m0->m8->m180 != 0);
        value->m1 = 1;
        value3 = value;
    }
    if (value3->m0 != 0)
    {
        Object4* value6 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4* value4 = apArg1->m8;
            unsigned char value5;
            if ((FUN_140c1ffd0(DAT_1459d9dd0, value3)) != 0 && FUN_1409cc980(DAT_145aa4388) == 0)
            {
                value5 = 1;
            }
            else
            {
                value5 = 0;
            }
            value4->m0 = value5;
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value6 = value4;
        }
        if (value6->m0 == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140aab4b0

// @f4 0x140aab560
namespace f4m_140aab560 {
extern "C" bool FUN_140aab4b0(void* self);

struct Cls_140aab560 {
    uint8_t unk00;
    uint8_t flag1;
    uint8_t unk02[6];
    uint8_t unk08[0x178];
    uint32_t field180;
};

extern "C" uint32_t FUN_140aab560(void* self)
{
    Cls_140aab560* obj = *reinterpret_cast<Cls_140aab560**>(self);
    if (obj->flag1 == 0) {
        obj->unk00 = FUN_140aab4b0(&obj->unk08);
        if (obj->flag1 == 0) {
            obj->flag1 = 1;
        }
    }
    if (obj->unk00 != 0) {
        Cls_140aab560* other = *reinterpret_cast<Cls_140aab560**>(reinterpret_cast<uint8_t*>(self) + 8);
        return other->field180;
    }
    return 0;
}
}   // namespace f4m_140aab560

// @f4 0x140aab600
namespace f4m_140aab600 {
struct Object_140aab600;
struct Object2_140aab600;
struct Object3_140aab600;
struct Object4_140aab600;

struct Object_140aab600
{
    Object2_140aab600* m0; // +0x0
    Object4_140aab600* m8; // +0x8
};

struct Object2_140aab600
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object3_140aab600* m8; // +0x8
};

struct Object3_140aab600
{
    uint8_t pad0[0x210];
    int m210; // +0x210
};

struct Object4_140aab600
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char FUN_140aab4b0(void*, void*);

bool FUN_140aab600(Object_140aab600* apArg1)
{
    Object2_140aab600* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2_140aab600* value = apArg1->m0;
        apArg1->m0->m0 = (apArg1->m0->m8->m210 != 0);
        value->m1 = 1;
        value3 = value;
    }
    if (value3->m0 == 0)
    {
        Object4_140aab600* value5 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4_140aab600* value4 = apArg1->m8;
            value4->m0 = FUN_140aab4b0(&apArg1->m8->m8, value3);
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value5 = value4;
        }
        if (value5->m0 == 0)
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140aab600

// @f4 0x140aab690
namespace f4m_140aab690 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0;
    Object4* m8;
    Object5* m10;
    Object6* m18;
};

struct Object2
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object3* m8;
};

struct Object3
{
    uint8_t pad0[0x210];
    int m210;
};

struct Object4
{
    float m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object5
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    unsigned char m8;
};

struct Object6
{
    float m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

float FUN_140aaaf90(void*, void*);
float FUN_140aab080(void*);
unsigned char FUN_140aab4b0(void*);

float FUN_140aab690(Object* apArg1)
{
    float value6 = 0.0f;
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        apArg1->m0->m0 = (apArg1->m0->m8->m210 != 0);
        value->m1 = 1;
        value3 = value;
    }
    if (value3->m0 != 0)
    {
        Object4* value5 = apArg1->m8;
        if (apArg1->m8->m4 == 0)
        {
            Object4* value4 = apArg1->m8;
            value4->m0 = FUN_140aaaf90(apArg1->m8->m8, value3);
            if (value4->m4 == 0)
            {
                value4->m4 = 1;
            }
            value5 = value4;
        }
        value6 = value5->m0;
    }
    Object5* value8 = apArg1->m10;
    if (apArg1->m10->m1 == 0)
    {
        Object5* value7 = apArg1->m10;
        value7->m0 = FUN_140aab4b0(&apArg1->m10->m8);
        if (value7->m1 == 0)
        {
            value7->m1 = 1;
        }
        value8 = value7;
    }
    float value11 = value6;
    void* value12 = value8;
    if (value8->m0 != 0)
    {
        Object6* value10 = apArg1->m18;
        if (apArg1->m18->m4 == 0)
        {
            Object6* value9 = apArg1->m18;
            value9->m0 = FUN_140aab080(apArg1->m18->m8);
            if (value9->m4 == 0)
            {
                value9->m4 = 1;
            }
            value10 = value9;
        }
        value11 = value6 + value10->m0;
        value12 = value10;
    }
    return value11;
}
}   // namespace f4m_140aab690

// @f4 0x140aab7c0
namespace f4m_140aab7c0 {
extern "C" float FUN_140aaa050(void* self);

struct Cls_140aab7c0 {
    void* unk00;
};

struct Cls_140aab7c0_arg2 {
    void* vtable;
};

struct Cls_140aab7c0_arg2_inner {
    uint8_t unk00[0x84];
    uint32_t flags;
};

extern "C" int FUN_140aab7c0(Cls_140aab7c0* self, Cls_140aab7c0_arg2* arg2, uint8_t* out)
{
    float xmm0 = FUN_140aaa050(arg2);
    Cls_140aab7c0_arg2_inner* inner = static_cast<Cls_140aab7c0_arg2_inner*>(arg2->vtable);
    uint32_t edx = inner->flags;
    edx >>= 0xf;
    uint8_t dl = static_cast<uint8_t>(~edx);
    int eax;
    if ((dl & 1) != 0 && xmm0 > 0.0f) {
        eax = 0;
    } else {
        eax = 1;
    }
    *out = static_cast<uint8_t>(eax);
    if (static_cast<uint8_t>(eax) == 0) {
        float* rcx = static_cast<float*>(self->unk00);
        *rcx = *rcx + xmm0;
    }
    return 1;
}
}   // namespace f4m_140aab7c0

// @f4 0x140aab840
namespace f4m_140aab840 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140aab840(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aab840

// @f4 0x140aab8c0
namespace f4m_140aab8c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140aab8c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aab8c0

// @f4 0x140aab940
namespace f4m_140aab940 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140aab940(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aab940

// @f4 0x140aab9c0
namespace f4m_140aab9c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void FUN_14010d0b0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140aab9c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010d0b0(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aab9c0

// @f4 0x140aaba40
namespace f4m_140aaba40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void FUN_14010ced0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140aaba40(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010ced0(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aaba40

// @f4 0x140aabad0
namespace f4m_140aabad0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140aabad0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140aabad0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140aabad0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140aabad0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140aabad0(void* context, Entry140aabad0** item)
{
    EntryManager140aabad0* manager = DAT_1438ccfd0;
    Entry140aabad0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140aabad0

// @f4 0x140aabb20
namespace f4m_140aabb20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140aabb20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140aabb20

// @f4 0x140aabba0
namespace f4m_140aabba0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140aabba0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140aabba0

// @f4 0x140aabbc0
namespace f4m_140aabbc0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140aabbc0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140aabbc0

// @f4 0x140aabbf0
namespace f4m_140aabbf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140aabbf0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140aabbf0

// @f4 0x140aabc40
namespace f4m_140aabc40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140aabc40(ManagedObject* const& object)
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
}   // namespace f4m_140aabc40

// @f4 0x140aabca0
namespace f4m_140aabca0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140aabca0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140aabca0

// @f4 0x140aabcc0
namespace f4m_140aabcc0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140aabcc0(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140aabcc0

// @f4 0x140aabcf0
namespace f4m_140aabcf0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140aabcf0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140aabcf0

// @f4 0x140aabd10
namespace f4m_140aabd10 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140aabd10(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140aabd10

// @f4 0x140aabd60
namespace f4m_140aabd60 {
// src: PC_PDB_2019 0x140aabd60

// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key and size from BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
	uint32_t capacity : 31;
	uint32_t local : 1;
	union {
		void* heap;
		char inlineData[N];
	} data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex)
	{
		T* pData = Allocator::local ? reinterpret_cast<T*>(Allocator::data.inlineData) : static_cast<T*>(Allocator::data.heap);
		return pData[aiIndex];
	}
};

template <class T>
struct ArrayQuickSortFunctor {
	int operator()(const T& arLeft, const T& arRight) const
	{
		if (arRight >= arLeft)
			return 0;
		return 1;
	}
};

namespace BSTArrayInternal {
	inline void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize)
	{
		memcpy(apTemp, apFirst, aiSize);
		memcpy(apFirst, apSecond, aiSize);
		memcpy(apSecond, apTemp, aiSize);
	}
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
		}
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104> >(BSTArray<float, BSTSmallArrayHeapAllocator<104> >&, const ArrayQuickSortFunctor<float>&, unsigned int, unsigned int);
}   // namespace f4m_140aabd60

// @f4 0x140aabf00
namespace f4m_140aabf00 {
class SortCompareA;

// src: reasoned name. A sorted array whose 32-bit count is at +0x70.
struct SortedArray70 {
    char unk00[0x70];
    uint32_t count;  // 70
};

uint32_t FUN_140aabd60(SortedArray70* array, SortCompareA* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void FUN_140aabf00(SortedArray70* array, SortCompareA* compare, uint32_t low, uint32_t high)
{
    while (low < high) {
        uint32_t pivot = FUN_140aabd60(array, compare, low, high);
        if (pivot > 0) {
            FUN_140aabf00(array, compare, low, pivot - 1);
        }
        if (pivot >= array->count - 1) {
            break;
        }
        low = pivot + 1;
    }
}
}   // namespace f4m_140aabf00

// @f4 0x140aabf90
namespace f4m_140aabf90 {
struct RefCountedOwner {
    char pad0[0xc];
    bool flag;              // 0xc
    BSSpinLock lock;        // 0x10
};

extern "C" {
    void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
    void FUN_140aaed30(RefCountedOwner* owner);
}

// FUN_140aabf90: real name unknown.
bool FUN_140aabf90(RefCountedOwner* owner, uint32_t condition)
{
    bool release;
    if (!condition) {
        release = true;
    } else {
        BSSpinLock* lock = &owner->lock;
        FUN_1400244d0(lock, 0);
        release = owner->flag;
        if (lock) {
            lock->Unlock();
        }
    }
    if (release) {
        FUN_140aaed30(owner);
        return true;
    }
    return false;
}
}   // namespace f4m_140aabf90
