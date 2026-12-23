// src/f4staging/f4blk_140650000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140658130
namespace f4m_140658130 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140658130(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140658130

// @f4 0x140658140
namespace f4m_140658140 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* FUN_140658140(Obj* self) { return self->m_value; }
}   // namespace f4m_140658140

// @f4 0x140658150
namespace f4m_140658150 {
struct Object_140658150
{
    void* FUN_140658150(int32_t index) const;

    uint8_t unk00[0x10];
    void* items[1]; // 0x10
};

// Returns the item at the index.
void* Object_140658150::FUN_140658150(int32_t index) const
{
    return items[index];
}
}   // namespace f4m_140658150

// @f4 0x140658160
namespace f4m_140658160 {
// Reasoned: a table of 32-bit values with 8 columns at 0xac8.
struct FUN_140658160_Object
{
    int32_t FUN_140658160(int32_t row, int32_t column) const;

    uint8_t unk000[0xac8];
    int32_t values[1][8]; // 0xac8
};

int32_t FUN_140658160_Object::FUN_140658160(int32_t row, int32_t column) const
{
    return values[row][column];
}
}   // namespace f4m_140658160

// @f4 0x140658180
namespace f4m_140658180 {
struct HandleRefObject_140658180
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08 in this base: low 10 bits are the count

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference_140658180
{
    char pad000[0x20];
    HandleRefObject_140658180 handleRef;   // 0x20
    char pad030[0x100 - 0x30];
    void* parent;                          // 0x100
};

struct RefGuard_140658180
{
    Reference_140658180* ptr;
    explicit RefGuard_140658180(Reference_140658180* p) : ptr(p) {}
    ~RefGuard_140658180() throw()
    {
        if (ptr)
            ptr->handleRef.DecRef();
    }
};

struct Owner_140658180
{
    char pad00[0x30];
    uint32_t handle;                       // 0x30
};

void FUN_14000ac90(uint32_t* handle, Reference_140658180** reference) throw();
void* FUN_140091a90(void* parent) throw();

void* FUN_140658180(Owner_140658180* owner)
{
    Reference_140658180* found = 0;
    FUN_14000ac90(&owner->handle, &found);
    RefGuard_140658180 reference(found);
    if (reference.ptr)
        return FUN_140091a90(reference.ptr->parent);
    return 0;
}
}   // namespace f4m_140658180

// @f4 0x140658210
namespace f4m_140658210 {
struct Object_140658210
{
    uint8_t unk00[0x40];             
    uint8_t* unk40;                  
    uint8_t unk48[0x394 - 0x48];     
    uint32_t flags;                  
};

extern float DAT_142c5b74c;
extern float DAT_143718c00;
extern float DAT_142cc0210;
extern float DAT_1459db914;
extern float DAT_1459dba14;

float FUN_140658210(Object_140658210* state)
{
    uint32_t flags = state->flags;
    if ((flags & 0x4000) == 0)
        return DAT_1459dba14;

    if ((flags & 0x1000) != 0 && state->unk40 != 0)
    {
        uint8_t value = state->unk40[0x83];
        DAT_1459db914 = (float)(int)value * DAT_142c5b74c;
        state->flags &= 0xffffefff;
    }

    float total = DAT_143718c00 + DAT_1459db914;
    if (total > DAT_142cc0210)
    {
        *(uint32_t*)&DAT_1459dba14 = 0x41bfeb85u;
        state->flags &= 0xffffbfff;
        return DAT_1459dba14;
    }

    DAT_1459dba14 = total;
    state->flags &= 0xffffbfff;
    return DAT_1459dba14;
}
}   // namespace f4m_140658210

// @f4 0x1406582b0
namespace f4m_1406582b0 {
class TESWeather {
public:
    enum ColorType { FogNear = 1, FogFar = 12, FogHighNear = 17, FogHighFar = 18 };
    enum ColorTime : int;
    float GetFogColorScale(ColorType aeColorType, ColorTime aeColorTime);
private:
    enum { FogScaleRowCount = 4 };
    unsigned char precedingWeatherData[0xd28];
    float FogColorScales[FogScaleRowCount][8];
};

// src: PC_PDB_2019 0x1406582b0
float TESWeather::GetFogColorScale(ColorType aeColorType, ColorTime aeColorTime)
{
    unsigned int row = 0;
    switch (aeColorType) {
    case FogNear: break;
    case FogFar: row = 1; break;
    case FogHighNear: row = 2; break;
    case FogHighFar: row = 3; break;
    default: row = FogScaleRowCount; break;
    }

    return row < FogScaleRowCount ? FogColorScales[row][aeColorTime] : 1.0f;
}
}   // namespace f4m_1406582b0

// @f4 0x140658300
namespace f4m_140658300 {
// Reasoned: value i of the float array at 0xa80.
struct FUN_140658300_Object
{
    float FUN_140658300(int32_t index) const;

    uint8_t unk000[0xa80];
    float   values[1]; // 0xa80
};

float FUN_140658300_Object::FUN_140658300(int32_t index) const
{
    return values[index];
}
}   // namespace f4m_140658300

// @f4 0x140658310
namespace f4m_140658310 {
struct TargetStruct
{
    uint8_t unk00[0xe38];
    uint64_t data[8];
};

extern "C" uint64_t FUN_140658310(TargetStruct* self, uint32_t index)
{
    if (index < 8)
    {
        return self->data[index];
    }

    return 0;
}
}   // namespace f4m_140658310

// @f4 0x140658330
namespace f4m_140658330 {
// An object with packed flags at +0x394.  src: reasoned name
struct Flags {
    char unknown000[0x394];
    uint32_t bits;

    uint32_t FUN_140658330() const;
};

// The 1-bit field at bit 7.
uint32_t Flags::FUN_140658330() const
{
    return (bits >> 7) & 1;
}
}   // namespace f4m_140658330

// @f4 0x140658340
namespace f4m_140658340 {
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d1318[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_140658340(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8) + 0xdf8);
    if (value1 != 0) {
        return value1;
    }
    const uint64_t callResult1 = FUN_140152c90(0x167);
    const uint64_t callResult2 = FUN_142936c62(callResult1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d1318), 0);
    return callResult2;
}
}   // namespace f4m_140658340

// @f4 0x140658540
namespace f4m_140658540 {
unsigned char FUN_140658540(void* self)
{
    return 0xFF;
}
}   // namespace f4m_140658540

// @f4 0x140658550
namespace f4m_140658550 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x84.
uint8_t FUN_140658550(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x84);
}
}   // namespace f4m_140658550

// @f4 0x140658560
namespace f4m_140658560 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_14048f730(void*);

void FUN_140658560(Object* apArg1)
{
    FUN_14048f730(&apArg1->m50);
}
}   // namespace f4m_140658560

// @f4 0x140658570
namespace f4m_140658570 {
extern "C" uint64_t FUN_140658570(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140658570

// @f4 0x140658590
namespace f4m_140658590 {
// Reasoned: the top bit of the word at 0x1c.
struct FUN_140658590_Object
{
    bool FUN_140658590() const;

    uint8_t  unk00[0x1c];
    uint32_t flags; // 0x1c
};

bool FUN_140658590_Object::FUN_140658590() const
{
    return (flags & 0x80000000) > 0;
}
}   // namespace f4m_140658590

// @f4 0x1406585a0
namespace f4m_1406585a0 {
struct Object_1406585a0
{
    bool FUN_1406585a0() const;

    uint8_t unk00[0x4];
    uint8_t flags; // 0x04
};

// Whether flag bit 0 is set.
bool Object_1406585a0::FUN_1406585a0() const
{
    return (flags & 1) != 0;
}
}   // namespace f4m_1406585a0

// @f4 0x1406585b0
namespace f4m_1406585b0 {
struct Object_1406585b0
{
    uint32_t FUN_1406585b0() const;

    uint8_t unk00[0x4];
    uint8_t unkBits : 1; // 0x04
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_1406585b0::FUN_1406585b0() const
{
    return flag;
}
}   // namespace f4m_1406585b0

// @f4 0x1406585c0
namespace f4m_1406585c0 {
struct Sky_SkyStaticRefData;  // Sky::SkyStaticRefData

// BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>
struct Sky_SkyStaticRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Sky_SkyStaticRefDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(Sky::SkyStaticRefData) */);
}
}   // namespace f4m_1406585c0

// @f4 0x140658600
namespace f4m_140658600 {
extern "C" {
    int32_t FUN_141b42170(void* param_rcx);
}

extern "C" bool FUN_140658600(void* param_rcx)
{
    void* target = (void*)((uintptr_t)param_rcx + 0xF80);
    int32_t result = FUN_141b42170(target);

    return (result != 0);
}
}   // namespace f4m_140658600

// @f4 0x140658790
namespace f4m_140658790 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140658790(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_140658790(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140658790

// @f4 0x140658860
namespace f4m_140658860 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* FUN_1406572b0(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void FUN_140658860(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            FUN_1406572b0(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_140658860

// @f4 0x1406588f0
namespace f4m_1406588f0 {
void FUN_1406588f0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1406588f0

// @f4 0x140658980
namespace f4m_140658980 {
extern "C" void FUN_141b14580(void* allocator, void* data);
extern "C" void FUN_140657660(void* self, uint32_t count);

struct Container_140658980 {
    void* data;
    void* allocator;
    uint32_t capacity;
};

extern "C" void FUN_140658980(Container_140658980* self, uint32_t count)
{
    if (self->capacity < count) {
        void* data = self->data;
        if (data != nullptr) {
            FUN_141b14580(self->allocator, data);
            self->data = nullptr;
            self->allocator = nullptr;
            self->capacity = 0;
        }
        FUN_140657660(self, count);
    }
}
}   // namespace f4m_140658980

// @f4 0x140658b80
namespace f4m_140658b80 {
struct Object
{
	void** pVtable;
	volatile unsigned __int64 u8;
};
extern void* DAT_142cc0228[];

Object* FUN_140658b80(Object* apThis)
{
	apThis->pVtable = DAT_142cc0228;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_140658b80

// @f4 0x140658ba0
namespace f4m_140658ba0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140658ba0_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140658ba0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142cc0228[];

void FUN_140658ba0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cc0228);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface140658ba0_31*>(value231)->Invoke();
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value521 == 0)) {
        const uint32_t atomicValue611 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue611 != 0)) {
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface140658ba0_46*>(value521)->Invoke();
        }
    }
}
}   // namespace f4m_140658ba0

// @f4 0x140658c00
namespace f4m_140658c00 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140658c00(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140658c00

// @f4 0x140658c10
namespace f4m_140658c10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
    uint8_t padc[0xfc];
    __int64 m108; // +0x108
};

struct Object4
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
    virtual void* vf58(void*, unsigned char);
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0efd0(void*, int, int, unsigned char);
void* FUN_141b0f450(void*, void*);
Object2* FUN_141b98920(void*, int);

void FUN_140658c10(Object* apArg1, Object4* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = FUN_141b0efd0(DAT_1438cc980, 0x140, 0x10, 1);
    Object2* value4 = (Object2*)result2;
    if (result2 != 0)
    {
        Object2* result3 = (Object2*)(FUN_141b98920(result2, 0));
        value4 = result3;
    }
    if ((void*)apArg1->m8 != (void*)value4)
    {
        Object3* value6 = apArg1->m8;
        if (value4 != 0)
        {
            void* value5 = apArg1->m8;
            _InterlockedIncrement((long*)&value4->m8);
            value6 = (Object3*)value5;
        }
        apArg1->m8 = (Object3*)value4;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m8);
            if (count0 == 0)
            {
                value6->vf1();
            }
        }
    }
    apArg1->m8->m108 |= 2;
    apArg1->m8->m108 |= 0x20;
    if (apArg2 != 0)
    {
        apArg2->vf58(apArg1->m8, 1);
    }
}
}   // namespace f4m_140658c10

// @f4 0x140658cd0
namespace f4m_140658cd0 {
// src: RTTI .?AVSkyObject@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class SkyObject {
public:
    virtual void FUN_140658cd0();  // vtable slot 2
};

// Does nothing in this class.
void SkyObject::FUN_140658cd0()
{
}
}   // namespace f4m_140658cd0

// @f4 0x140658ce0
namespace f4m_140658ce0 {
extern "C" void FUN_140658ce0(void* rcx, uint8_t r8)
{
    struct InnerStruct {
        uint8_t unk00[0x108];
        uint64_t value;
    };

    struct OuterStruct {
        uint8_t unk00[0x8];
        InnerStruct* inner;
    };

    OuterStruct* outer = (OuterStruct*)rcx;
    InnerStruct* inner = outer->inner;

    if (r8 != 0)
    {
        inner->value |= 0x20;
    }
    else
    {
        inner->value &= 0xffffffffffffffdf;
    }
}
}   // namespace f4m_140658ce0

// @f4 0x140658d00
namespace f4m_140658d00 {
extern "C" const void* const DAT_142cc0228[];

extern "C" int DAT_1438cce00;
extern "C" uint64_t DAT_1438cc980;

struct RefCountedHandle_140658d00
{
    virtual void unk00();
    virtual void unk08();

    long refCount;              
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* object, int mode);

// src: RTTI
class SkyObject
{
public:
    const void* const* vtable;  
    RefCountedHandle_140658d00* unk08;    

    void* FUN_140658d00(uint32_t flags);
};

void* SkyObject::FUN_140658d00(uint32_t flags)
{
    vtable = DAT_142cc0228;

    RefCountedHandle_140658d00* old = unk08;
    if (old) {
        unk08 = 0;
        long count0 = _InterlockedDecrement(&old->refCount);
        if (count0 == 0)
            old->unk08();
    }

    RefCountedHandle_140658d00* current = unk08;
    if (current) {
        if (_InterlockedDecrement(&current->refCount) == 0)
            current->unk08();
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140658d00

// @f4 0x140658e20
namespace f4m_140658e20 {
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

int FUN_140658e20(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_140658e20

// @f4 0x140658e80
namespace f4m_140658e80 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140658e80(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140658e80

// @f4 0x140658ec0
namespace f4m_140658ec0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned int u18;
};
extern void* DAT_142cc0260[];
void FUN_140658b80(Object* apThis);

Object* FUN_140658ec0(Object* apThis)
{
	FUN_140658b80(apThis);
	apThis->pVtable = DAT_142cc0260;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140658ec0

// @f4 0x140658fc0
namespace f4m_140658fc0 {
void FUN_140658c10();

void FUN_140658fc0(void)
{
    FUN_140658c10();
    return;
}
}   // namespace f4m_140658fc0
