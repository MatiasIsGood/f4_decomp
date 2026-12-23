// src/f4staging/f4blk_142320000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142326220
namespace f4m_142326220 {
extern "C" void* DAT_146591a70;
extern "C" void FUN_142328b00(void* self);

struct FUN_142326220_Struct {
    void* vtable;
    void* unk08;
};

extern "C" FUN_142326220_Struct* FUN_142326220(FUN_142326220_Struct* self, void* arg)
{
    self->vtable = &DAT_146591a70;
    self->unk08 = arg;
    void** vtbl = reinterpret_cast<void**>(DAT_146591a70);
    typedef void (*VFunc)(void*, void*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[1]);
    func(&DAT_146591a70, arg, nullptr);
    FUN_142328b00(arg);
    return self;
}
}   // namespace f4m_142326220

// @f4 0x142326270
namespace f4m_142326270 {
struct Object;

struct Object
{
	char* p0;
};

extern char DAT_142eeaf68[];
void FUN_1421cb720(Object*, unsigned int);

Object* FUN_142326270(Object* apThis)
{
	FUN_1421cb720(apThis, 4);
	apThis->p0 = DAT_142eeaf68;
	return apThis;
}
}   // namespace f4m_142326270

// @f4 0x1423262a0
namespace f4m_1423262a0 {
struct Object;

struct Object
{
	char* p0;
};

extern char DAT_142eeaf80[];
void FUN_1421cb720(Object*, unsigned int);

Object* FUN_1423262a0(Object* apThis)
{
	FUN_1421cb720(apThis, 8);
	apThis->p0 = DAT_142eeaf80;
	return apThis;
}
}   // namespace f4m_1423262a0

// @f4 0x1423262d0
namespace f4m_1423262d0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1421cb720(ConstructedObject* object);

extern const char DAT_142eeaf50;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1423262d0(ConstructedObject* object)
{
    FUN_1421cb720(object);
    object->vtable = &DAT_142eeaf50;
    return object;
}
}   // namespace f4m_1423262d0

// @f4 0x142326300
namespace f4m_142326300 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142eeaf38[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142326300();
};
// Base class constructor.
void FUN_1421cb720(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142326300()
{
    FUN_1421cb720(this);
    vftable = DAT_142eeaf38;
    return this;
}
}   // namespace f4m_142326300

// @f4 0x142326330
namespace f4m_142326330 {
struct FUN_142326330_Struct {
    void* unk00;
    void* unk08;
};

extern "C" FUN_142326330_Struct* FUN_142326330(FUN_142326330_Struct* self, void* a2, void* a3)
{
    void* r10 = a3;
    void* r9 = a2;
    self->unk00 = a2;
    self->unk08 = a3;
    if (a2 != nullptr) {
        void** vtable = *reinterpret_cast<void***>(a2);
        typedef void (*VFunc)(void*, void*, void*);
        VFunc func = reinterpret_cast<VFunc>(vtable[1]);
        func(r9, r10, nullptr);
    }
    return self;
}
}   // namespace f4m_142326330

// @f4 0x1423263d0
namespace f4m_1423263d0 {
extern void* DAT_142ec9510[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1423263d0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ec9510;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423263d0

// @f4 0x142326400
namespace f4m_142326400 {
extern void* DAT_142ec9510[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142326400(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ec9510;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142326400

// @f4 0x142326430
namespace f4m_142326430 {
extern void* DAT_142ec9510[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142326430(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ec9510;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142326430

// @f4 0x142326460
namespace f4m_142326460 {
extern void* DAT_142ec9510[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142326460(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142ec9510;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142326460

// @f4 0x142326490
namespace f4m_142326490 {
void FUN_142326490(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(static_cast<uint32_t>(arg3) == 1)) {
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg2 + 0x8) + 1);
    }
}
}   // namespace f4m_142326490

// @f4 0x1423264a0
namespace f4m_1423264a0 {
void FUN_1423264a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(static_cast<uint32_t>(arg3) == 1)) {
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg2 + 0x8) + 1);
    }
}
}   // namespace f4m_1423264a0

// @f4 0x1423264b0
namespace f4m_1423264b0 {
extern void FUN_14210ebf0(void* value);

void FUN_1423264b0(void*, void* value)
{
    FUN_14210ebf0(value);
}
}   // namespace f4m_1423264b0

// @f4 0x1423264c0
namespace f4m_1423264c0 {
// Does nothing (an empty override or callback).
void FUN_1423264c0()
{
}
}   // namespace f4m_1423264c0

// @f4 0x1423264d0
namespace f4m_1423264d0 {
class PinnedArrayAllocator;
void FUN_142328b60(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1423264d0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1423264d0()
{
    FUN_142328b60(allocator);
}
}   // namespace f4m_1423264d0

// @f4 0x1423264e0
namespace f4m_1423264e0 {
uint32_t FUN_142328b70(void* object);

// Reasoned: FUN_142328b70 of the object at 0x08, widened.
struct FUN_1423264e0_Owner
{
    uint64_t FUN_1423264e0() const;

    uint64_t unk00;
    void*    object; // 0x08
};

uint64_t FUN_1423264e0_Owner::FUN_1423264e0() const
{
    return FUN_142328b70(object);
}
}   // namespace f4m_1423264e0

// @f4 0x142326500
namespace f4m_142326500 {
// Stand-in for the object whose pointer field at offset 8 this accessor returns.
struct Unk142326500 {
    void* unk00;
    void* unk08;
};

// Returns the pointer stored at offset 8 of the object.
void* FUN_142326500(Unk142326500* obj) {
    return obj->unk08;
}
}   // namespace f4m_142326500

// @f4 0x142326510
namespace f4m_142326510 {
// Does nothing (an empty override or callback).
void FUN_142326510()
{
}
}   // namespace f4m_142326510

// @f4 0x142326520
namespace f4m_142326520 {
// True for the values 2, 7, 13 and 14.  src: reasoned name
// What the values stand for is not known yet.
bool IsInValueSet2_7_13_14(unsigned int value)
{
    switch (value) {
    case 2:
    case 7:
    case 13:
    case 14:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_142326520

// @f4 0x142326540
namespace f4m_142326540 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t refCount;
};

void FUN_142141350(Object* object);

void FUN_142326540(void* owner, Object* object, uint32_t flag)
{
    if (flag != 1)
    {
        if (--object->refCount == 0)
            FUN_142141350(object);
    }
}
}   // namespace f4m_142326540

// @f4 0x142326560
namespace f4m_142326560 {
void FUN_142141350(void *object);

void FUN_142326560(void *, void *object, int flag) {
  if (flag == 1) {
    return;
  }
  uint64_t *count =
      reinterpret_cast<uint64_t *>(static_cast<char *>(object) + 8);
  --*count;
  if (*count == 0) {
    FUN_142141350(object);
  }
}
}   // namespace f4m_142326560

// @f4 0x142326580
namespace f4m_142326580 {
void FUN_14210ec90(void* object); // releases a reference

// Reasoned: releases the object unless the mode is 2 (the owner is not used).
struct FUN_142326580_Owner
{
    void FUN_142326580(void* object, int32_t mode);
};

void FUN_142326580_Owner::FUN_142326580(void* object, int32_t mode)
{
    if (mode != 2)
        FUN_14210ec90(object);
}
}   // namespace f4m_142326580

// @f4 0x142326590
namespace f4m_142326590 {
// Does nothing (an empty override or callback).
void FUN_142326590()
{
}
}   // namespace f4m_142326590

// @f4 0x1423265a0
namespace f4m_1423265a0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1423265a0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1423265a0

// @f4 0x1423265c0
namespace f4m_1423265c0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1423265c0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1423265c0

// @f4 0x1423265d0
namespace f4m_1423265d0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1423265d0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1423265d0

// @f4 0x1423265f0
namespace f4m_1423265f0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1423265f0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1423265f0

// @f4 0x142326610
namespace f4m_142326610 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_142326610(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_142326610

// @f4 0x142326630
namespace f4m_142326630 {
void* FUN_142326630(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_142326630

// @f4 0x142326640
namespace f4m_142326640 {
struct FUN_142326640_Object
{
    uint64_t unk00;
    uint16_t refCount; // 0x08
};

// Reasoned: a counted pointer (16-bit count); the copy constructor.
struct FUN_142326640_Ptr
{
    FUN_142326640_Ptr* FUN_142326640(const FUN_142326640_Ptr& other);
    FUN_142326640_Object* object;
};

FUN_142326640_Ptr* FUN_142326640_Ptr::FUN_142326640(const FUN_142326640_Ptr& other)
{
    if (other.object)
        ++other.object->refCount;
    object = other.object;
    return this;
}
}   // namespace f4m_142326640

// @f4 0x142326660
namespace f4m_142326660 {
struct Object
{
	unsigned __int64 u0;
	unsigned short u8;
	unsigned char ua;
};


Object* FUN_142326660(Object* apThis)
{
	apThis->u0 = 0;
	apThis->ua = 0;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace f4m_142326660

// @f4 0x142326680
namespace f4m_142326680 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28And30And38(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    fields[24] = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    return fields;
}
}   // namespace f4m_142326680

// @f4 0x1423266b0
namespace f4m_1423266b0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* FUN_1423266b0(TargetStruct* self, void* arg1, void* arg2, uint64_t arg3, void* arg4)
{
    self->unk00 = reinterpret_cast<uint64_t>(arg1);
    self->unk08 = reinterpret_cast<uint64_t>(arg2);
    self->unk10 = arg3;
    self->unk18 = reinterpret_cast<uint64_t>(arg4);

    return self;
}
}   // namespace f4m_1423266b0

// @f4 0x1423266d0
namespace f4m_1423266d0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* FUN_1423266d0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace f4m_1423266d0

// @f4 0x1423266f0
namespace f4m_1423266f0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_1423266f0(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_1423266f0

// @f4 0x142326700
namespace f4m_142326700 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_142326cd0(void* apA, void* apB);

void FUN_142326700(void** apThis)
{
	FUN_142326cd0(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142326700

// @f4 0x142326730
namespace f4m_142326730 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_142326cd0(void* apA, void* apB);

void FUN_142326730(void** apThis)
{
	FUN_142326cd0(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142326730

// @f4 0x142326760
namespace f4m_142326760 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_142326cd0(void* apA, void* apB);

void FUN_142326760(void** apThis)
{
	FUN_142326cd0(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142326760

// @f4 0x142326790
namespace f4m_142326790 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_142326cd0(void* apA, void* apB);

void FUN_142326790(void** apThis)
{
	FUN_142326cd0(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142326790

// @f4 0x1423267c0
namespace f4m_1423267c0 {
struct Allocator_142326900;

struct Node_1423267c0
{
    Node_1423267c0* unk00;                       
    uint8_t unk08[0x8];                          
    void* unk10;                                 
    uint8_t unk18[0x28];                         
    void (*unk40)(void* self, void* arg);        
    uint8_t unk48[0x18];                         
    Node_1423267c0* unk60;                       
    uint8_t unk68[0x20];                         
    void* unk88;                                 
};

struct Fence_1423267c0
{
    Node_1423267c0* unk00;                       
    uint16_t refCount;                           
    uint8_t flag;                                
};

struct FenceArray_1423267c0
{
    Fence_1423267c0** data;                      
    int64_t count;                               
    uint64_t capacity;                           
};

struct FenceFrame_1423267c0
{
    uint8_t unk00[0x10];                         
    Node_1423267c0* context;                     
    uint8_t unk18[0x8];                          
    FenceArray_1423267c0 fences;                 
    Fence_1423267c0* frameEndFence;              
};

struct Object_1423267c0
{
    FenceArray_1423267c0* array;                 
    int64_t index;                               
};

struct Recycler_1423267c0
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
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* data);
};

extern Allocator_142326900* DAT_146577eb0;

void FUN_142327430(void* self, void* source, uint64_t newSize);
void FUN_142326cd0(Fence_1423267c0** data, uint64_t count);

static inline Object_1423267c0 makeIterator_1423267c0(FenceArray_1423267c0* array)
{
    Object_1423267c0 result;
    result.index = 0;
    result.array = array;
    return result;
}

void FUN_1423267c0(FenceFrame_1423267c0* frame)
{
    FenceArray_1423267c0* fences = &frame->fences;
    Object_1423267c0 iter = makeIterator_1423267c0(fences);

    while (iter.array != fences || iter.index != fences->count)
    {
        if (iter.array->data[iter.index]->flag != 0)
        {
            iter.array->data[iter.index]->flag = 0;
            frame->context->unk00->unk40(frame->context,
                iter.array->data[iter.index]->unk00->unk10);
            Node_1423267c0* released = iter.array->data[iter.index]->unk00;
            Node_1423267c0* ctx2 = frame->context;
            released->unk00 = ctx2->unk60;
            ctx2->unk60 = released;
            iter.array->data[iter.index]->unk00 = frame->context;
        }
        if (iter.index >= iter.array->count)
            continue;
        ++iter.index;
    }

    FUN_142327430(fences, fences, 0);

    Fence_1423267c0* endFence = frame->frameEndFence;
    if (endFence != 0)
    {
        if (--endFence->refCount == 0)
        {
            if (endFence->flag != 0)
            {
                Node_1423267c0* manager = endFence->unk00->unk00;
                manager->unk40(endFence->unk00, endFence->unk00->unk10);
                Node_1423267c0* oldHead = (&manager->unk60)[0];
                Node_1423267c0* nodeAfter = (&endFence->unk00)[0];
                nodeAfter->unk00 = oldHead;
                manager->unk60 = nodeAfter;
                endFence->unk00 = (Node_1423267c0*)(&manager->unk88)[0];
                manager->unk88 = endFence;
            }
            else
            {
                Node_1423267c0* node = endFence->unk00;
                endFence->unk00 = (Node_1423267c0*)node->unk88;
                node->unk88 = endFence;
            }
        }
    }
    frame->frameEndFence = 0;

    FUN_142326cd0(fences->data, fences->count);
    Recycler_1423267c0* recycler = (*reinterpret_cast<Recycler_1423267c0**>(&DAT_146577eb0));
    return recycler->unk60(fences->data);
}
}   // namespace f4m_1423267c0

// @f4 0x142326900
namespace f4m_142326900 {
struct Allocator_142326900 {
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
    virtual void unk60(void* block);
};

struct NodeA_142326900 {
    uint8_t unk00[0x7f0];
    NodeA_142326900* next;
};

struct NodeB_142326900 {
    uint8_t unk00[0xfe0];
    NodeB_142326900* next;
};

struct NodeC_142326900 {
    uint8_t unk00[0x1fc0];
    NodeC_142326900* next;
};

struct Object_142326900 {
    const void* vtable;               // 0x00
    uint8_t unk08[0x18];
    NodeC_142326900* listC;           // 0x20
    uint8_t unk28[0x20];
    NodeB_142326900* listB;           // 0x48
    uint8_t unk50[0x20];
    NodeA_142326900* listA;           // 0x70
};

extern const void* DAT_142ebba00;
extern Allocator_142326900* DAT_146577eb0;
void FUN_142327250(Object_142326900* object);
void FUN_14210ead0(Object_142326900* object);

void FUN_142326900(Object_142326900* object)
{
    object->vtable = &DAT_142ebba00;
    FUN_142327250(object);
    NodeA_142326900* nodeA = object->listA;
    while (nodeA != 0) {
        NodeA_142326900* next = nodeA->next;
        DAT_146577eb0->unk60(nodeA);
        nodeA = next;
    }
    NodeB_142326900* nodeB = object->listB;
    while (nodeB != 0) {
        NodeB_142326900* next = nodeB->next;
        DAT_146577eb0->unk60(nodeB);
        nodeB = next;
    }
    NodeC_142326900* nodeC = object->listC;
    while (nodeC != 0) {
        NodeC_142326900* next = nodeC->next;
        DAT_146577eb0->unk60(nodeC);
        nodeC = next;
    }
    FUN_14210ead0(object);
}
}   // namespace f4m_142326900

// @f4 0x142326a20
namespace f4m_142326a20 {
// Reasoned: orders two entries by the 64-bit key at 0x18 (greater first).
struct FUN_142326a20_Entry
{
    bool FUN_142326a20(const FUN_142326a20_Entry* other) const;

    uint8_t  unk00[0x18];
    uint64_t key; // 0x18
};

bool FUN_142326a20_Entry::FUN_142326a20(const FUN_142326a20_Entry* other) const
{
    return key > other->key;
}
}   // namespace f4m_142326a20

// @f4 0x142326a30
namespace f4m_142326a30 {
extern "C" void FUN_1423271e0(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* FUN_142326a30(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        FUN_1423271e0(self->unk00);
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142326a30

// @f4 0x142326a70
namespace f4m_142326a70 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_1423267c0(void* apThis);

void* FUN_142326a70(void* apThis, unsigned int auiFlags)
{
	FUN_1423267c0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142326a70

// @f4 0x142326ab0
namespace f4m_142326ab0 {
uint64_t FUN_142327500();

void FUN_142326ab0()
{
    const uint64_t callResult1 = FUN_142327500();
    if (callResult1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(callResult1) = 0;
    *reinterpret_cast<uint8_t*>(callResult1 + 0xa) = 0;
    *reinterpret_cast<uint16_t*>(callResult1 + 0x8) = static_cast<uint16_t>(1);
    return;
}
}   // namespace f4m_142326ab0

// @f4 0x142326ae0
namespace f4m_142326ae0 {
extern "C" void* FUN_1423275a0();

extern "C" void* FUN_142326ae0()
{
    void* result = FUN_1423275a0();
    if (result != nullptr) {
        uint8_t* p = static_cast<uint8_t*>(result);
        *reinterpret_cast<uint64_t*>(p + 0x00) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x08) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x10) = 0;
        *reinterpret_cast<uint8_t*>(p + 0x18) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x20) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x28) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x30) = 0;
        *reinterpret_cast<uint64_t*>(p + 0x38) = 0;
    }
    return result;
}
}   // namespace f4m_142326ae0

// @f4 0x142326b40
namespace f4m_142326b40 {
// src: PC_PDB_2019 0x142326b40
// Scaleform::Render::RenderSync::BeginFrame

extern bool DAT_146591b20;

namespace Scaleform
{
    template <class T, int S>
    struct AllocatorLH;

    namespace Render
    {
        class RenderSync;
    }

    template <class T, int N, class A>
    class ListAllocBase
    {
    private:
        friend class Scaleform::Render::RenderSync;
        T* allocate();
        uint8_t m_Unk[0x80];
    };
}

namespace Scaleform
{
namespace Render
{
    class FenceFrame
    {
    public:
        FenceFrame* pNext;        // +0x00
        FenceFrame** pPrev;       // +0x08
        RenderSync* pOwner;       // +0x10
        bool bInUse;              // +0x18
        uint64_t uiFrameId;       // +0x20
        uint64_t uiFenceValue;    // +0x28
        uint64_t uiSyncValue;     // +0x30
        uint64_t uiMarker;        // +0x38
    };

    template <class T>
    class List
    {
    public:
        List() : pFirst(0) {}

        void Insert(T* p)
        {
            p->pNext = pFirst;
            p->pPrev = &pFirst;
            pFirst->pPrev = &p->pNext;
            pFirst = p;
        }

    private:
        T* pFirst;
    };

    class RenderSync
    {
    public:
        virtual void BeginFrame();

    private:
        void* m_pUnk08;                                                              // +0x08
        List<FenceFrame> m_FenceList;                                                // +0x10
        void* m_pUnk18;                                                              // +0x18
        ListAllocBase<FenceFrame, 127, AllocatorLH<FenceFrame, 2> > m_FenceAllocator; // +0x20
        uint32_t m_FenceCount;                                                       // +0xa0
        bool m_bInFrame;                                                             // +0xa4
    };

    void RenderSync::BeginFrame()
    {
        m_bInFrame = true;

        FenceFrame* pFrame = m_FenceAllocator.allocate();
        if (pFrame)
        {
            pFrame->pNext = 0;
            pFrame->pPrev = 0;
            pFrame->pOwner = 0;
            pFrame->bInUse = false;
            pFrame->uiFrameId = 0;
            pFrame->uiFenceValue = 0;
            pFrame->uiSyncValue = 0;
            pFrame->uiMarker = 0;
        }

        pFrame->pOwner = this;

        m_FenceList.Insert(pFrame);

        ++m_FenceCount;

        if (!DAT_146591b20)
            DAT_146591b20 = m_FenceCount >= 100;
    }
}
}
}   // namespace f4m_142326b40

// @f4 0x142326cd0
namespace f4m_142326cd0 {
namespace Scaleform
{

template <class T>
class Ptr
{
public:
    T* pObject;
};

namespace Render
{

class RenderSync;
class FenceImpl;

// Pool of recycled objects: the empty list is threaded through the first field
// of the freed objects themselves.
template <class T>
class ListAllocLH
{
public:
    T* pFirstEmpty; // 0x00

    void Free(T* pNode)
    {
        *reinterpret_cast<T**>(pNode) = pFirstEmpty;
        pFirstEmpty = pNode;
    }
};

// A fence handed to the GPU. It holds a reference count and, once the render
// context has recorded it, the implementation object that tracks its progress.
class Fence
{
public:
    FenceImpl* Data;         // 0x00
    unsigned short RefCount; // 0x08
    unsigned char HasData;   // 0x0A
};

class FenceImpl
{
public:
    RenderSync* RSContext;         // 0x00
    void* field08;                 // 0x08
    unsigned __int64 APIHandle;    // 0x10
    char pad18[0x70];              // 0x18
    ListAllocLH<Fence> FenceAlloc; // 0x88
};

// The render context's per-frame state; only the allocator pieces touched by
// the fence teardown are named.
class RenderSync
{
public:
    char pad00[0x40];                                     // 0x00
    void (*FreeFenceFrame)(FenceImpl*, unsigned __int64); // 0x40
    char pad48[0x18];                                     // 0x48
    ListAllocLH<FenceImpl> FenceImplAlloc;                // 0x60
    char pad68[0x20];                                     // 0x68
    ListAllocLH<Fence> FenceAlloc;                        // 0x88
};

}

template <class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, unsigned __int64 count);
};

}

// src: PC_PDB_2019 0x142326cd0
void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Fence> >::DestructArray(
    Scaleform::Ptr<Scaleform::Render::Fence>* p, unsigned __int64 count)
{
    using namespace Scaleform;
    using namespace Scaleform::Render;

    Ptr<Fence>* pCur = p + count - 1;
    while (count != 0)
    {
        Fence* pFence = pCur->pObject;
        if (pFence != 0 && --pFence->RefCount == 0)
        {
            FenceImpl* pImpl = pFence->Data;
            if (pFence->HasData != 0)
            {
                RenderSync* pContext = pImpl->RSContext;
                pContext->FreeFenceFrame(pImpl, pImpl->APIHandle);
                pContext->FenceImplAlloc.Free(pFence->Data);
                pContext->FenceAlloc.Free(pFence);
            }
            else
            {
                pImpl->FenceAlloc.Free(pFence);
            }
        }
        --pCur;
        --count;
    }
}
}   // namespace f4m_142326cd0

// @f4 0x142326d90
namespace f4m_142326d90 {
namespace Scaleform
{
namespace Render
{

class RenderSync;
struct FenceFrame;
struct FenceImpl;

enum FenceType
{
    FenceType_Vertex = 0,
    FenceType_Fragment = 1
};

// src: PDB 1.10.155
struct FenceImpl
{
    RenderSync* RSContext;      // 0x00
    FenceFrame* Parent;         // 0x08
    unsigned __int64 APIHandle; // 0x10
    unsigned __int64 FenceID;   // 0x18
};

// src: PDB 1.10.155
struct Fence
{
    union
    {
        FenceImpl* Data;
        RenderSync* RSContext;
    };
    unsigned short RefCount;    // 0x08
    unsigned char HasData;      // 0x0a
};

template <class T>
struct Ptr
{
    T* pObject;
};

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T>
struct List
{
    ListNode<T> Root;
};

template <class T>
struct ArrayLH
{
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

struct AllocNode
{
    AllocNode* pNext;
};

// src: PDB 1.10.155
template <class T, int N>
struct ListAllocLH
{
    void* FirstPage;                // 0x00
    void* LastPage;                 // 0x08
    unsigned int NumElementsInPage; // 0x10
    unsigned int Unused14;          // 0x14
    AllocNode* FirstEmptySlot;      // 0x18
    void* pHeapOrPtr;               // 0x20

    void Free(AllocNode* p)
    {
        p->pNext = FirstEmptySlot;
        FirstEmptySlot = p;
    }
};

// src: PDB 1.10.155
struct FenceFrame : ListNode<FenceFrame>
{
    RenderSync* RSContext;          // 0x10
    bool WrappedAround;             // 0x18
    ArrayLH<Ptr<Fence> > Fences;    // 0x20
    Ptr<Fence> FrameEndFence;       // 0x38
};

// src: PDB 1.10.155
class RenderSync
{
public:
    virtual void dtr_RefCountImplCore();
    virtual void BeginFrame();
    virtual bool EndFrame();
    virtual void KickOffFences(FenceType fenceType);
    virtual bool IsPending(FenceType fenceType, unsigned __int64 apiHandle, const FenceFrame* pFrame);
    virtual void WaitFence(FenceType fenceType, unsigned __int64 apiHandle, const FenceFrame* pFrame);
    virtual unsigned __int64 SetFence();
    virtual bool CheckWraparound(unsigned __int64 apiHandle);

    int RefCount;                              // 0x08
    List<FenceFrame> FenceFrames;              // 0x10
    ListAllocLH<FenceFrame, 127> FenceFrameAlloc;  // 0x20
    ListAllocLH<FenceImpl, 127> FenceImplAlloc;    // 0x48
    ListAllocLH<Fence, 127> FenceAlloc;            // 0x70
    unsigned __int64 NextFenceID;              // 0x98
    unsigned int OutstandingFrames;            // 0xa0
    bool WithinFrame;                          // 0xa4
};

} // namespace Render
} // namespace Scaleform

extern "C" Scaleform::Render::Fence* FUN_142326fd0(Scaleform::Render::RenderSync* pSync);
extern "C" void FUN_1423271e0(Scaleform::Render::Fence* pFence);
extern "C" void FUN_1423267c0(Scaleform::Render::FenceFrame* pFrame);

// src: PDB 1.10.155  Scaleform::Render::RenderSync::EndFrame
bool Scaleform::Render::RenderSync::EndFrame()
{
    using namespace Scaleform::Render;

    List<FenceFrame>* pFenceFrames = &this->FenceFrames;
    if (pFenceFrames->Root.pNext == (FenceFrame*)pFenceFrames)
        return false;

    FenceFrame* pPrev = pFenceFrames->Root.pPrev;
    Fence* inserted = FUN_142326fd0(this);
    if (inserted != nullptr)
        ++inserted->RefCount;
    if (pPrev->FrameEndFence.pObject != nullptr)
        FUN_1423271e0(pPrev->FrameEndFence.pObject);
    pPrev->FrameEndFence.pObject = inserted;

    Fence* pLastEnd = pFenceFrames->Root.pPrev->FrameEndFence.pObject;
    FenceImpl* pLastData = pLastEnd->HasData ? pLastEnd->Data : nullptr;
    bool wrapped = this->CheckWraparound(pLastData->APIHandle);

    FenceFrame* pNext = this->FenceFrames.Root.pNext;
    if (pNext != pFenceFrames->Root.pPrev)
    {
        do
        {
            Fence* pFence = pNext->FrameEndFence.pObject;
            if (pFence == nullptr)
                break;
            if (pFence->HasData)
            {
                FenceImpl* pImpl = pFence->Data;
                if (pImpl != nullptr && pImpl->Parent != nullptr
                    && pImpl->RSContext->IsPending(FenceType_Fragment, pImpl->APIHandle, pImpl->Parent))
                    break;
            }
            FenceFrame* pLoopNext = pNext->pNext;
            pNext->pPrev->pNext = pLoopNext;
            pNext->pNext->pPrev = pNext->pPrev;
            pNext->pPrev = (FenceFrame*)-1;
            pNext->pNext = (FenceFrame*)-1;
            FUN_1423267c0(pNext);
            this->FenceFrameAlloc.Free((Scaleform::Render::AllocNode*)pNext);
            --this->OutstandingFrames;
            pNext = pLoopNext;
        }
        while (pNext != pFenceFrames->Root.pPrev);
    }

    if (wrapped)
    {
        for (FenceFrame* pFrame = this->FenceFrames.Root.pNext; pFrame != (FenceFrame*)pFenceFrames; pFrame = pFrame->pNext)
            pFrame->WrappedAround = true;
    }
    this->WithinFrame = false;
    return true;
}
}   // namespace f4m_142326d90

// @f4 0x142326f00
namespace f4m_142326f00 {
uint64_t FUN_1423267c0(uint64_t);

uint64_t FUN_142326f00(uint64_t arg1, uint64_t arg2)
{
    FUN_1423267c0(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2) = value2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    return value2;
}
}   // namespace f4m_142326f00
