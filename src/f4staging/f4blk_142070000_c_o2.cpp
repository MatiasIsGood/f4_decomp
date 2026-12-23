// src/f4staging/f4blk_142070000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14207c110
namespace f4m_14207c110 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14207c110();
};

int BGSActionData::FUN_14207c110() {
    return 0;
}
}   // namespace f4m_14207c110

// @f4 0x14207c230
namespace f4m_14207c230 {
extern "C" void FUN_14210ebf0(void* obj);

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array
{
public:
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};

template <class T, int SID = 2>
struct AllocatorLH
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    size_t Size;
    size_t PolicyCapacity;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        T* dst = Data + Size - 1;
        if (dst)
        {
            new (dst) T(val);
        }
    }
};

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr(const Ptr& src)
    {
        if (src.pObject)
            FUN_14210ebf0(src.pObject);
        pObject = src.pObject;
    }
};

namespace Render
{

struct ComplexFill;

struct FillStyleType
{
    unsigned long Color;
    Ptr<ComplexFill> pFill;
};

struct ShapeDataInterface
{
    void* vftable;
    uint64_t refCount;
};

template <class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
    uint64_t Status;
    ArrayDataBase<FillStyleType, AllocatorLH<FillStyleType, 2>, ArrayDefaultPolicy> Fills;

    unsigned int AddFillStyle(const FillStyleType& fill);
};

// src: PC_PDB_2019 0x14207c230
template <>
unsigned int ShapeDataFloatTempl<Array<unsigned char, 2, ArrayDefaultPolicy> >::AddFillStyle(const FillStyleType& fill)
{
    Fills.PushBack(fill);
    return static_cast<unsigned int>(Fills.Size);
}

}
}
}   // namespace f4m_14207c230

// @f4 0x14207c540
namespace f4m_14207c540 {
struct Item_14207c540 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Result_14207c540 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    void* value;
};

struct Manager_14207c540 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    void* defaultTag;
};

struct Arg_14207c540 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* tag;
};

struct Counter_14207c540 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct ErrorInfo_14207c540 {
    void* unk00;
    Counter_14207c540* counter;
};

struct State_14207c540 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Manager_14207c540* manager;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    Item_14207c540* items;
    uint64_t count;
};

extern "C" uint8_t DAT_142ebe2d0;

Result_14207c540* FUN_1420cc820(Manager_14207c540* manager, Item_14207c540* item, void* tag);
void FUN_14207c650(void* context, Arg_14207c540* arg, void* value);
void* FUN_14205fb80(ErrorInfo_14207c540* info, int code, Manager_14207c540* manager);
void FUN_1420d8400(Manager_14207c540* manager, void* message, const uint8_t* data);
void FUN_1421aca00(void*);

void FUN_14207c540(State_14207c540* state, Arg_14207c540* arg, void* context)
{
    Manager_14207c540* manager = state->manager;
    uint64_t count = state->count;
    Arg_14207c540* a = arg;
    State_14207c540* s = state;
    void* tag = arg != 0 ? arg->tag : manager->defaultTag;

    for (uint64_t index = 0; index < count; ++index) {
        Result_14207c540* result = FUN_1420cc820(manager, &s->items[index], tag);
        if (result != 0 && result->value != 0) {
            FUN_14207c650(context, a, result->value);
        } else {
            ErrorInfo_14207c540 info;
            Manager_14207c540* failedManager = s->manager;
            void* message = FUN_14205fb80(&info, 0x3f6, failedManager);
            FUN_1420d8400(failedManager, message, &DAT_142ebe2d0);
            Counter_14207c540* counter = info.counter;
            if (--counter->refCount == 0)
                FUN_1421aca00((void*)counter);
            break;
        }
    }
}
}   // namespace f4m_14207c540

// @f4 0x14207c640
namespace f4m_14207c640 {
// Empty stub: returns immediately without touching any state.
void FUN_14207c640() {
}
}   // namespace f4m_14207c640

// @f4 0x14207cec0
namespace f4m_14207cec0 {
struct Manager_14207ff40;

struct Allocator_14207cec0
{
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
    virtual void* Allocate(uint32_t size, uint32_t align);
};

struct Holder_14207cec0
{
    uint8_t unk00[0x80];
    void** slot80;
};

extern Manager_14207ff40* DAT_146577eb0;

void FUN_1420cdae0(void* slot, void* arg1, void* arg2);

void FUN_14207cec0(Holder_14207cec0* holder, void* arg1, void* arg2)
{
    if (holder->slot80 == 0)
    {
        void** block = (void**)(*reinterpret_cast<Allocator_14207cec0**>(&DAT_146577eb0))->Allocate(8, 0);
        if (block != 0)
            *block = 0;
        holder->slot80 = block;
    }

    FUN_1420cdae0(holder->slot80, arg1, arg2);
}
}   // namespace f4m_14207cec0
