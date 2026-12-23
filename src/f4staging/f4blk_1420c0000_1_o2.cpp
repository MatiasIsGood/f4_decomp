// src/f4staging/f4blk_1420c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420c10d0
namespace f4m_1420c10d0 {
struct RefCounted_1420c65f0;

struct Object_1420c10d0;

struct Source_1420c10d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual Object_1420c10d0* unkb0(Object_1420c10d0** out);
};

struct RefCounted_1420c10d0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t refCount;
};

struct Holder_1420c10d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

void FUN_1420d1b30(void* target, uint64_t value);
void FUN_142220b70(uint64_t value, Object_1420c10d0* object, uint64_t extra);
void FUN_1420c6790(RefCounted_1420c65f0*);

void FUN_1420c10d0(Holder_1420c10d0* holder, Source_1420c10d0* source)
{
    Object_1420c10d0* object;
    source->unkb0(&object);

    uint64_t count = holder->unk10;
    if (count == 0)
        count = holder->unk08;
    if (count & 1)
        --count;

    if (count != 0)
    {
        FUN_1420d1b30((uint8_t*)object + 0x50, count);
        FUN_142220b70(count, object, holder->unk18);
    }

    if (object != 0 && !((uintptr_t)object & 1))
    {
        RefCounted_1420c10d0* refCounted = (RefCounted_1420c10d0*)object;
        uint32_t refs = refCounted->refCount;
        if (refs & 0x3fffff)
        {
            refCounted->refCount = refs - 1;
            FUN_1420c6790((RefCounted_1420c65f0*)refCounted);
        }
    }
}
}   // namespace f4m_1420c10d0

// @f4 0x1420c1270
namespace f4m_1420c1270 {
struct Object;

struct Object
{
    uint8_t pad0[0xbe];
    unsigned short mbe; // +0xbe
};


void FUN_1420c1270(Object* apArg1, unsigned short apArg2)
{
    apArg1->mbe = apArg2;
}
}   // namespace f4m_1420c1270

// @f4 0x1420c1280
namespace f4m_1420c1280 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
};


void FUN_1420c1280(Object* apArg1)
{
    apArg1->vf96();
}
}   // namespace f4m_1420c1280

// @f4 0x1420c1290
namespace f4m_1420c1290 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
};


void FUN_1420c1290(Object* apArg1)
{
    apArg1->vf72();
}
}   // namespace f4m_1420c1290

// @f4 0x1420c12a0
namespace f4m_1420c12a0 {
struct Inner_1420c12a0
{
    uint8_t unk00[0x2220];
    uint32_t count;
};

struct Middle_1420c12a0
{
    uint8_t unk00[0x10];
    Inner_1420c12a0* inner;
};

struct Outer_1420c12a0
{
    uint8_t unk00[0x20];
    Middle_1420c12a0* middle;
};

struct Msg_1420c12a0
{
    int type;
    uint8_t unk04[0x0d];
    int8_t value;
};

void FUN_142204300(Outer_1420c12a0* outer, int value);
void FUN_14210ecb0(Outer_1420c12a0* outer);

void FUN_1420c12a0(Outer_1420c12a0* outer, Msg_1420c12a0* msg)
{
    if (outer != 0)
        ++*(uint32_t*)((uint8_t*)outer + 8);

    if (msg->type == 8)
    {
        Inner_1420c12a0* inner = outer->middle->inner;
        if (inner->count > 0)
            FUN_142204300(outer, msg->value);
    }

    if (outer != 0)
        FUN_14210ecb0(outer);
}
}   // namespace f4m_1420c12a0

// @f4 0x1420c12f0
namespace f4m_1420c12f0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420c12f0() {
}
}   // namespace f4m_1420c12f0

// @f4 0x1420c1300
namespace f4m_1420c1300 {
namespace Scaleform { namespace GFx {

class InteractiveObject
{
public:
    virtual void PropagateNoAdvanceLocalFlag();
};

// Propagating the flag down the display tree has no local work to do.
void InteractiveObject::PropagateNoAdvanceLocalFlag()
{
}

}} // namespace Scaleform::GFx
}   // namespace f4m_1420c1300

// @f4 0x1420c1310
namespace f4m_1420c1310 {
// Empty stub: returns immediately without touching any state.
void FUN_1420c1310() {
}
}   // namespace f4m_1420c1310

// @f4 0x1420c1320
namespace f4m_1420c1320 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420c1320()
{
    return false;
}
}   // namespace f4m_1420c1320

// @f4 0x1420c1330
namespace f4m_1420c1330 {
void FUN_1420c1c20();

void FUN_1420c1330(void)
{
    FUN_1420c1c20();
    return;
}
}   // namespace f4m_1420c1330

// @f4 0x1420c1340
namespace f4m_1420c1340 {
void FUN_1420c1c90();

void FUN_1420c1340(void)
{
    FUN_1420c1c90();
    return;
}
}   // namespace f4m_1420c1340

// @f4 0x1420c1350
namespace f4m_1420c1350 {
void FUN_1420c1d10();

void FUN_1420c1350(void)
{
    FUN_1420c1d10();
    return;
}
}   // namespace f4m_1420c1350

// @f4 0x1420c1360
namespace f4m_1420c1360 {
// src: PC_PDB_2019 0x1420c1360
namespace Scaleform {
namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors {
class Geolocation;
}}}}

template <class T, int StatId>
struct AllocatorLH;
struct ArrayDefaultPolicy;

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    typedef T ValueType;
    void PushBack(const T& val);
};

template <class DataType>
class ArrayBase
{
public:
    typedef typename DataType::ValueType ValueType;

    void PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }

private:
    DataType Data;
};

typedef GFx::AS3::Instances::fl_sensors::Geolocation* GeolocationPtr;
template class ArrayBase<ArrayData<GeolocationPtr, AllocatorLH<GeolocationPtr, 2>, ArrayDefaultPolicy> >;
}
}   // namespace f4m_1420c1360

// @f4 0x1420c1370
namespace f4m_1420c1370 {
void FUN_1420c1e10();

void FUN_1420c1370(void)
{
    FUN_1420c1e10();
    return;
}
}   // namespace f4m_1420c1370

// @f4 0x1420c1380
namespace f4m_1420c1380 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VMAbcFile;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c1380
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::VMAbcFile*, AllocatorLH_POD<Scaleform::GFx::AS3::VMAbcFile*, 329>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::VMAbcFile* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1420c1380

// @f4 0x1420c13f0
namespace f4m_1420c13f0 {
extern void FUN_1420cad90(uint64_t, uint64_t, uint64_t);

void FUN_1420c13f0(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_1420cad90((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + -0x10 + argument1[1] * 0x10);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 8);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
    value2[1] = argument2[1];
  }
  return;
}
}   // namespace f4m_1420c13f0

// @f4 0x1420c1450
namespace f4m_1420c1450 {
struct RefObj_1420c1450;

struct Item_1420c1450
{
    uint32_t value;                 
    uint32_t unk04;                 
    RefObj_1420c1450* ptr;          
};

struct Object_1420c1450
{
    Item_1420c1450* data;           
    uint64_t count;                 
};

void FUN_1420cae50(Object_1420c1450* array, Object_1420c1450* allocator, uint64_t newCount);
void FUN_14210ebf0(RefObj_1420c1450* object);

void FUN_1420c1450(Object_1420c1450* array, Item_1420c1450* source)
{
    uint64_t count = array->count;
    FUN_1420cae50(array, array, count + 1);
    Item_1420c1450* dest = (array->data - 1) + array->count;
    if (dest != 0)
    {
        dest->value = source->value;
        if (source->ptr != 0)
            FUN_14210ebf0(source->ptr);
        dest->ptr = source->ptr;
    }
}
}   // namespace f4m_1420c1450

// @f4 0x1420c14b0
namespace f4m_1420c14b0 {
extern void FUN_142063420(uint64_t, uint64_t);
extern void FUN_1420cb0a0(uint64_t, uint64_t, uint64_t);

void FUN_1420c14b0(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_1420cb0a0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + -0x38 + argument1[1] * 0x38);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
    value2[1] = argument2[1];
    FUN_142063420((uint64_t)(value2 + 2), (uint64_t)(argument2 + 2));
  }
  return;
}
}   // namespace f4m_1420c14b0

// @f4 0x1420c1520
namespace f4m_1420c1520 {
extern void FUN_142063420(uint64_t, uint64_t);
extern void FUN_1420cb170(uint64_t, uint64_t, uint64_t);

void FUN_1420c1520(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_1420cb170((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + -0x38 + argument1[1] * 0x38);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
    value2[1] = argument2[1];
    FUN_142063420((uint64_t)(value2 + 2), (uint64_t)(argument2 + 2));
  }
  return;
}
}   // namespace f4m_1420c1520

// @f4 0x1420c1590
namespace f4m_1420c1590 {
extern void FUN_1420cb4b0(uint64_t, uint64_t, uint64_t);

void FUN_1420c1590(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb4b0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c1590

// @f4 0x1420c15f0
namespace f4m_1420c15f0 {
extern void FUN_1420cb580(uint64_t, uint64_t, uint64_t);

void FUN_1420c15f0(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb580((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(int *)(value2 + 0x18) = *(int *)(value2 + 0x18) + 1;
    }
  }
  return;
}
}   // namespace f4m_1420c15f0

// @f4 0x1420c1640
namespace f4m_1420c1640 {
extern void FUN_1420cb640(uint64_t, uint64_t, uint64_t);

void FUN_1420c1640(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb640((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c1640

// @f4 0x1420c16a0
namespace f4m_1420c16a0 {
extern void FUN_1420cb7e0(uint64_t, uint64_t, uint64_t);

void FUN_1420c16a0(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb7e0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c16a0

// @f4 0x1420c1700
namespace f4m_1420c1700 {
extern void FUN_1420cb8b0(uint64_t, uint64_t, uint64_t);

void FUN_1420c1700(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb8b0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c1700

// @f4 0x1420c1760
namespace f4m_1420c1760 {
extern void FUN_1420cb980(uint64_t, uint64_t, uint64_t);

void FUN_1420c1760(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cb980((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c1760

// @f4 0x1420c17c0
namespace f4m_1420c17c0 {
extern void FUN_1420cba50(uint64_t, uint64_t, uint64_t);

void FUN_1420c17c0(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cba50((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c17c0

// @f4 0x1420c1820
namespace f4m_1420c1820 {
extern void FUN_1420cbb20(uint64_t, uint64_t, uint64_t);

void FUN_1420c1820(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cbb20((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c1820

// @f4 0x1420c1880
namespace f4m_1420c1880 {
extern void FUN_1420cbbf0(uint64_t, uint64_t, uint64_t);

void FUN_1420c1880(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  FUN_1420cbbf0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace f4m_1420c1880

// @f4 0x1420c18e0
namespace f4m_1420c18e0 {
extern void FUN_1420cbcc0(uint64_t, uint64_t, uint64_t);

void FUN_1420c18e0(int64_t *argument1,uint64_t *argument2)
{
  uint64_t *value1;
  int *value2;

  FUN_1420cbcc0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (uint64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    value2 = (int *)*argument2;
    if (value2 != (int *)0x0) {
      *value2 = *value2 + 1;
    }
    *value1 = *argument2;
  }
  return;
}
}   // namespace f4m_1420c18e0

// @f4 0x1420c1940
namespace f4m_1420c1940 {
extern void FUN_1420615e0(uint64_t, uint64_t);
extern void FUN_1420cbe90(uint64_t, uint64_t, uint64_t);

void FUN_1420c1940(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_1420cbe90((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x30 + argument1[1] * 0x30;
  if (value1 != 0) {
    FUN_1420615e0((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1420c1940

// @f4 0x1420c1990
namespace f4m_1420c1990 {
extern void FUN_142086300(uint64_t, uint64_t);
extern void FUN_1420cbff0(uint64_t, uint64_t, uint64_t);

void FUN_1420c1990(int64_t *argument1,uint64_t argument2)
{
  FUN_1420cbff0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  FUN_142086300((uint64_t)(*argument1 + -0x20 + argument1[1] * 0x20), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1420c1990

// @f4 0x1420c19e0
namespace f4m_1420c19e0 {
extern void FUN_142086300(uint64_t, uint64_t);
extern void FUN_1420cc090(uint64_t, uint64_t, uint64_t);

void FUN_1420c19e0(int64_t *argument1,uint64_t argument2)
{
  FUN_1420cc090((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  FUN_142086300((uint64_t)(*argument1 + -0x20 + argument1[1] * 0x20), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1420c19e0

// @f4 0x1420c1a30
namespace f4m_1420c1a30 {
extern void FUN_140a220e0(uint64_t, uint64_t);
extern void FUN_1420cc1d0(uint64_t, uint64_t, uint64_t);

void FUN_1420c1a30(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_1420cc1d0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x20 + argument1[1] * 0x20;
  if (value1 != 0) {
    FUN_140a220e0((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1420c1a30

// @f4 0x1420c1b10
namespace f4m_1420c1b10 {
extern void FUN_1420cb350(uint64_t, uint64_t, uint64_t);

void FUN_1420c1b10(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_1420cb350((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 8);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace f4m_1420c1b10

// @f4 0x1420c1b60
namespace f4m_1420c1b60 {
extern void FUN_142086300(uint64_t, uint64_t);
extern void FUN_1420cbf50(uint64_t, uint64_t, uint64_t);

void FUN_1420c1b60(int64_t *argument1,uint64_t argument2)
{
  FUN_1420cbf50((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  FUN_142086300((uint64_t)(*argument1 + -0x20 + argument1[1] * 0x20), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1420c1b60

// @f4 0x1420c1bb0
namespace f4m_1420c1bb0 {
struct GrowableArray_1420c1bb0
{
    uint64_t* data;                       
    uint64_t count;                       
    uint64_t capacity;                    
    void* allocator;                      
};

void FUN_1420c9540(GrowableArray_1420c1bb0* array, void* allocator, uint64_t newCapacity);

void FUN_1420c1bb0(GrowableArray_1420c1bb0* array, uint64_t* value)
{
    uint64_t count = array->count;
    uint64_t newCount = count + 1;
    void* allocator = array->allocator;

    if (newCount < count)
    {
        uint64_t halfCapacity = array->capacity >> 1;
        if (newCount < halfCapacity)
            FUN_1420c9540(array, allocator, newCount);
    }
    else
    {
        if (newCount > array->capacity)
        {
            uint64_t newCapacity = newCount + (newCount >> 2);
            FUN_1420c9540(array, allocator, newCapacity);
        }
    }

    array->count = newCount;
    array->data[newCount - 1] = *value;
}
}   // namespace f4m_1420c1bb0

// @f4 0x1420c1c20
namespace f4m_1420c1c20 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420c1c20
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned char, AllocatorGH<unsigned char, 2>, ArrayDefaultPolicy>::PushBack(unsigned char const& val);
}
}   // namespace f4m_1420c1c20

// @f4 0x1420c1c90
namespace f4m_1420c1c90 {
namespace Scaleform {

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, int SID>
struct AllocatorLH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, size_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < Policy.Capacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val);
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_sensors {
class Accelerometer;
} // namespace fl_sensors
} // namespace Instances
} // namespace AS3
} // namespace GFx

// src: PC_PDB_2019 0x1420c1c90
template <>
void ArrayData<GFx::AS3::Instances::fl_sensors::Accelerometer*,
               AllocatorLH<GFx::AS3::Instances::fl_sensors::Accelerometer*, 2>,
               ArrayDefaultPolicy>::PushBack(GFx::AS3::Instances::fl_sensors::Accelerometer* const& val) {
    ResizeNoConstruct(this, Size + 1);
    ::new (static_cast<void*>(Data + Size - 1)) GFx::AS3::Instances::fl_sensors::Accelerometer*(val);
}

} // namespace Scaleform
}   // namespace f4m_1420c1c90

// @f4 0x1420c1d10
namespace f4m_1420c1d10 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_external
    {
        class ExtensionContext;
    } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        T*         Data;
        UPInt      Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420c1d10
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl_external::ExtensionContext*,
                            AllocatorLH<GFx::AS3::Instances::fl_external::ExtensionContext*, 2>,
                            ArrayDefaultPolicy>::PushBack(GFx::AS3::Instances::fl_external::ExtensionContext* const& val);
}
}   // namespace f4m_1420c1d10

// @f4 0x1420c1d90
namespace f4m_1420c1d90 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors { class Geolocation; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420c1d90
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl_sensors::Geolocation*, AllocatorLH<GFx::AS3::Instances::fl_sensors::Geolocation*, 2>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Instances::fl_sensors::Geolocation* const& val);
}
}   // namespace f4m_1420c1d90

// @f4 0x1420c1e10
namespace f4m_1420c1e10 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl { class GlobalObject; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420c1e10
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl::GlobalObject*, AllocatorLH<GFx::AS3::Instances::fl::GlobalObject*, 2>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Instances::fl::GlobalObject* const& val);
}
}   // namespace f4m_1420c1e10

// @f4 0x1420c1e90
namespace f4m_1420c1e90 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { class VMAbcFile; } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420c1e90
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::VMAbcFile*, AllocatorLH_POD<GFx::AS3::VMAbcFile*, 329>, ArrayDefaultPolicy>::PushBack(GFx::AS3::VMAbcFile* const& val);
}
}   // namespace f4m_1420c1e90

// @f4 0x1420c1f00
namespace f4m_1420c1f00 {
extern void FUN_1420cad90(uint64_t, uint64_t, uint64_t);

void FUN_1420c1f00(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_1420cad90((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + -0x10 + argument1[1] * 0x10);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 8);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
    value2[1] = argument2[1];
  }
  return;
}
}   // namespace f4m_1420c1f00

// @f4 0x1420c1fc0
namespace f4m_1420c1fc0 {
extern void FUN_142063420(uint64_t, uint64_t);
extern void FUN_1420cb0a0(uint64_t, uint64_t, uint64_t);

void FUN_1420c1fc0(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_1420cb0a0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + -0x38 + argument1[1] * 0x38);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
    value2[1] = argument2[1];
    FUN_142063420((uint64_t)(value2 + 2), (uint64_t)(argument2 + 2));
  }
  return;
}
}   // namespace f4m_1420c1fc0
