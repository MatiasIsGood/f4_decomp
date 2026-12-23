// src/f4staging/f4blk_142640000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <stdexcept>
#include <bitset>
#include <memory>

// @f4 0x14264b560
namespace f4m_14264b560 {
extern "C" int FUN_14264b790();
extern "C" int FUN_141b56d40(void* self, int mode);
extern "C" void FUN_1426426e0(const char* fmt, unsigned int code);
extern "C" const char DAT_143059050[];

struct Cls_14264b560 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x18];
    void* unk30;
};

struct Inner_14264b560 {
    uint8_t unk00[0x10];
    void* unk10;
    uint32_t unk18;
};

extern "C" int FUN_14264b560(Cls_14264b560* self, char flag, void* buf, uint32_t size)
{
    Inner_14264b560* inner = static_cast<Inner_14264b560*>(self->unk30);
    uint32_t esi = size;
    void* rbp = buf;
    if (flag) {
        *reinterpret_cast<void**>(inner) = *reinterpret_cast<void**>(self);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(inner) + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    int r = FUN_14264b790();
    if (r != 0) {
        return r;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = 0;
    inner->unk18 = esi;
    inner->unk10 = rbp;
    int e = FUN_141b56d40(inner, 2);
    if (static_cast<unsigned int>(e) > 1U && e != -5) {
        FUN_1426426e0(DAT_143059050, static_cast<unsigned int>(e));
        return 4;
    }
    esi -= inner->unk18;
    self->unk10 = rbp;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x20) = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = esi;
    return 0;
}
}   // namespace f4m_14264b560

// @f4 0x14264b600
namespace f4m_14264b600 {
struct ResourceState;

void FUN_141b657d0(ResourceState* resource);
void FUN_141b586a0(ResourceState* resource);

extern void (*DAT_1466a3998)(void* allocation);

struct ResourceBuffer
{
    void* storageOwner;
    size_t storageSize;
    void* buffer;
    size_t bufferSize;
    bool ownsBuffer;
    void* allocator;
    ResourceState* resource;
    bool releaseResource;
    bool releaseExtendedResource;

    void FUN_14264b600();
};

void ResourceBuffer::FUN_14264b600()
{
    ResourceState* current = resource;
    if (current)
    {
        if (releaseResource)
        {
            if (releaseExtendedResource)
                FUN_141b657d0(current);
            else
                FUN_141b586a0(current);
        }
        DAT_1466a3998(resource);
    }

    if (ownsBuffer)
    {
        void* allocation = buffer;
        if (allocation)
            DAT_1466a3998(allocation);
    }
}
}   // namespace f4m_14264b600

// @f4 0x14264b670
namespace f4m_14264b670 {
extern uint64_t (*DAT_1466a3990)(uint32_t);
extern uint64_t (*DAT_1466a3998)(uint64_t);

extern unsigned char DAT_14264b820[];
extern unsigned char DAT_14264b830[];

uint64_t FUN_14264b670(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x38) = 0;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value131 == 0)) {
        DAT_1466a3998(value131);
    }
    const uint8_t value281 = *reinterpret_cast<const uint8_t*>(arg1 + 0x20);
    if (!(value281 == 0)) {
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value341 == 0)) {
            DAT_1466a3998(value341);
        }
    }
    const uint64_t callResult541 = DAT_1466a3990(0x58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x24) = 0xffffffffffffffffULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult541;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult541 + 0x30) = reinterpret_cast<uintptr_t>(DAT_14264b820);
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value931 + 0x38) = reinterpret_cast<uintptr_t>(DAT_14264b830);
    const uint64_t value1081 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value1081 + 0x40) = static_cast<uint64_t>(0);
    const uint64_t value1161 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value1161) = static_cast<uint64_t>(0);
    const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint32_t*>(value1231 + 0x8) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x39) = static_cast<uint8_t>(0);
    return value1231;
}
}   // namespace f4m_14264b670

// @f4 0x14264b700
namespace f4m_14264b700 {
struct Object;

struct Object
{
    uint8_t pad0[0x24];
    int m24;
    int m28;
    uint8_t pad2c[0x4];
    void* m30;
    uint8_t m38;
    uint8_t m39;
};

void FUN_14264b670(Object*);
extern "C" int deflateInit2_(void*, int, int, int, int, int, const char*, int);

int FUN_14264b700(Object* self)
{
    if (self->m38 != 0 && self->m39 == 0)
    {
        FUN_14264b670(self);
    }
    if (self->m38 == 0)
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        int errorCode = 4;
        int status = deflateInit2_(self->m30, self->m24, 8, 15, self->m28, 0, "1.2.8", 0x58);
        switch (status)
        {
        case -4:
            errorCode = 3;
            break;
        case 0:
            self->m38 = 1;
            self->m39 = 1;
            goto tail_p2;
        }
        return errorCode;
    }
    tail_p2:
    return 0;
}
}   // namespace f4m_14264b700

// @f4 0x14264b790
namespace f4m_14264b790 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t m38;
    uint8_t m39;
};

void FUN_14264b670(Object*);
extern "C" int inflateInit2_(void*, int, const char*, int);

int FUN_14264b790(Object* apArg1)
{
    if (apArg1->m38 != 0 && apArg1->m39 != 0)
    {
        FUN_14264b670(apArg1);
    }
    if (apArg1->m38 == 0)
    {
        int errorCode = 4;
        int status = inflateInit2_(apArg1->m30, errorCode + 0xb, "1.2.8", errorCode + 0x54);
        switch (status)
        {
        case -4:
            errorCode = 3;
            break;
        case 0:
            apArg1->m38 = 1;
            apArg1->m39 = 0;
            break;
        }
        if (status != 0)
        {
            return errorCode;
        }
    }
    return 0;
}
}   // namespace f4m_14264b790

// @f4 0x14264b820
namespace f4m_14264b820 {
extern void* (*DAT_1466a3990)(size_t size);   // the library's allocation function

// Allocation callback of the zlib stream (its zalloc member): room for "items" elements of "size" bytes.
void* FUN_14264b820(void*, unsigned int items, unsigned int size)
{
    return DAT_1466a3990(items * size);
}
}   // namespace f4m_14264b820

// @f4 0x14264b830
namespace f4m_14264b830 {
// Same code as 0x1426dd480 (matched). Original name unknown.

extern void (*DAT_1466a3998)(void* argument);

void FUN_14264b830(void* context, void* argument)
{
    DAT_1466a3998(argument);
}
}   // namespace f4m_14264b830

// @f4 0x14264b840
namespace f4m_14264b840 {
struct HashDescriptor {
    const char* name;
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
};

extern HashDescriptor DAT_1466a3c30[32];

void FUN_1426b57b0(const char* expr, const char* file, int line);

// src: LibTomCrypt src/misc/crypt/crypt_register_hash.c
int crypt_register_hash(const HashDescriptor* hash) {
    if (hash == 0) {
        FUN_1426b57b0("hash != NULL", "src\\misc\\crypt\\crypt_register_hash.c", 0x1b);
    }
    for (int x = 0; x < 32; x++) {
        if (memcmp(&DAT_1466a3c30[x], hash, sizeof(HashDescriptor)) == 0) {
            return x;
        }
    }
    for (int x = 0; x < 32; x++) {
        if (DAT_1466a3c30[x].name == 0) {
            DAT_1466a3c30[x] = *hash;
            return x;
        }
    }
    return -1;
}
}   // namespace f4m_14264b840

// @f4 0x14264b970
namespace f4m_14264b970 {
extern unsigned char DAT_14304dad0[];
extern std::atomic<uint64_t> DAT_1466a4c30;

uint64_t FUN_14264b970(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14304dad0);
    const uint64_t atomicValue2 = static_cast<uint64_t>((&DAT_1466a4c30)->fetch_add(static_cast<uint64_t>(1)));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = atomicValue2;
    return arg1;
}
}   // namespace f4m_14264b970

// @f4 0x14264b990
namespace f4m_14264b990 {
// Reasoned: a 64-bit counter incremented atomically; returns the previous value.
struct FUN_14264b990_Counter
{
    int64_t FUN_14264b990();

    volatile int64_t value; // 0x00
};

int64_t FUN_14264b990_Counter::FUN_14264b990()
{
    return _InterlockedExchangeAdd64(&value, 1);
}
}   // namespace f4m_14264b990

// @f4 0x14264b9a0
namespace f4m_14264b9a0 {
extern volatile int64_t DAT_1466a4c30; // a global counter

// Reasoned: the next value of the global counter (returns the previous one).
int64_t FUN_14264b9a0()
{
    return _InterlockedExchangeAdd64(&DAT_1466a4c30, 1);
}
}   // namespace f4m_14264b9a0

// @f4 0x14264b9b0
namespace f4m_14264b9b0 {
extern int32_t DAT_140000000[];

// src: reasoned name (64-bit atomic fetch-add dispatched on memory order)
__int64 FUN_14264b9b0(__int64* target, __int64 value, int order)
{
    __int64 result;
    switch (order)
    {
    case 0:
        result = _InterlockedExchangeAdd64(target, value);
        break;
    case 1:
    case 2:
        result = _InterlockedExchangeAdd64(target, value);
        break;
    case 3:
        result = _InterlockedExchangeAdd64(target, value);
        break;
    case 4:
    case 5:
        result = _InterlockedExchangeAdd64(target, value);
        break;
    default:
        return 0;
    }
    return result;
}
}   // namespace f4m_14264b9b0

// @f4 0x14264ba00
namespace f4m_14264ba00 {
// Atomically adds to the value and returns its previous value.
int64_t FUN_14264ba00(volatile int64_t* value, int64_t amount)
{
    return _InterlockedExchangeAdd64(value, amount);
}
}   // namespace f4m_14264ba00

// @f4 0x14264ba10
namespace f4m_14264ba10 {
// Atomically adds to the value and returns its previous value.
int64_t FUN_14264ba10(volatile int64_t* value, int64_t amount)
{
    return _InterlockedExchangeAdd64(value, amount);
}
}   // namespace f4m_14264ba10

// @f4 0x14264ba20
namespace f4m_14264ba20 {
// Atomically adds to the value and returns its previous value.
int64_t FUN_14264ba20(volatile int64_t* value, int64_t amount)
{
    return _InterlockedExchangeAdd64(value, amount);
}
}   // namespace f4m_14264ba20

// @f4 0x14264ba30
namespace f4m_14264ba30 {
__int64 FUN_14264ba30(volatile __int64 *object, __int64 value) {
  return _InterlockedExchangeAdd64(object, value);
}
}   // namespace f4m_14264ba30

// @f4 0x14264ba40
namespace f4m_14264ba40 {
// Atomically adds to the value and returns its previous value.
int64_t FUN_14264ba40(volatile int64_t* value, int64_t amount)
{
    return _InterlockedExchangeAdd64(value, amount);
}
}   // namespace f4m_14264ba40

// @f4 0x14264ba50
namespace f4m_14264ba50 {
// src: Visual C++ 2012 runtime headers (<xatomic.h>, std::_Atomic_fetch_add_8): adds `value` to *target with the
// requested memory order and returns the previous value (an invalid order returns 0).

std::_Uint8_t FUN_14264ba50(volatile std::_Uint8_t* target, std::_Uint8_t value, std::memory_order order)
{
    return std::_Atomic_fetch_add_8(target, value, order);
}
}   // namespace f4m_14264ba50

// @f4 0x14264baa0
namespace f4m_14264baa0 {
extern unsigned __int64 DAT_1466a3978;

unsigned __int64 FUN_14264baa0()
{

	return DAT_1466a3978 + 0x1af70;
}
}   // namespace f4m_14264baa0

// @f4 0x14264bab0
namespace f4m_14264bab0 {
// rewrite: subeq (insights hand-0x140cc8440)

// src: PC_PDB_2019 0x14264bab0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1466a3978;

uint64_t FUN_14264bab0()
{
    if (*(uint64_t*)((uint8_t*)(uint8_t*)DAT_1466a3978 + 0x1b160) - *(uint64_t*)((uint8_t*)(uint8_t*)DAT_1466a3978 + 0x1b150) != 0) {
        return *(uint64_t*)((uint8_t*)(uint8_t*)DAT_1466a3978 + 0x1b150);
    } else {
        return (DAT_1466a3978 + (uint64_t)0x1b170);
    }
}
}   // namespace f4m_14264bab0

// @f4 0x14264bae0
namespace f4m_14264bae0 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x1b150];
    Item* first;
    char unknown1b158[0x8];
    Item* other;
    char unknown1b168[0x8];
    Item storage;

    Item* FUN_14264bae0();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_14264bae0()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_14264bae0

// @f4 0x14264bb00
namespace f4m_14264bb00 {
struct Obj { char m_pad[1]; };
Obj* FUN_14264bb00(Obj* self) { return (Obj*)((char*)self + 0x488); }
}   // namespace f4m_14264bb00

// @f4 0x14264bb10
namespace f4m_14264bb10 {
extern "C" {
    extern void* DAT_1466a3978;
}

extern "C" void* FUN_14264bb10()
{
    void* ptr = DAT_1466a3978;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 8);
    }

    return nullptr;
}
}   // namespace f4m_14264bb10

// @f4 0x14264bb30
namespace f4m_14264bb30 {
struct Type_1466a3978;

struct Type_1466a3978
{
	char pad00[0x1b124];
	unsigned int u1b124;
};

extern Type_1466a3978* DAT_1466a3978;

unsigned int FUN_14264bb30()
{

	return DAT_1466a3978->u1b124;
}
}   // namespace f4m_14264bb30

// @f4 0x14264bb40
namespace f4m_14264bb40 {
struct Obj {
    char m_pad_0x0[0x1b124];
    int m_value;
};

int FUN_14264bb40(Obj* self) { return self->m_value; }
}   // namespace f4m_14264bb40

// @f4 0x14264bb50
namespace f4m_14264bb50 {
struct FUN_14264bb50_Buffer
{
    const char* begin; // +0x00
    uint64_t    unk08;
    const char* end;   // +0x10
    uint64_t    unk18;
    char        empty[8]; // +0x20
};

struct FUN_14264bb50_Manager
{
    uint8_t         unk00[0x1b128];
    FUN_14264bb50_Buffer   buffer; // 0x1b128
};

extern FUN_14264bb50_Manager* DAT_1466a3978;

// Returns the buffer text, or the inline empty string when the buffer is empty.


const char* FUN_14264bb50()
{
    FUN_14264bb50_Buffer& b = DAT_1466a3978->buffer;
    return (b.end - b.begin) ? b.begin : b.empty;
}
}   // namespace f4m_14264bb50

// @f4 0x14264bb80
namespace f4m_14264bb80 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x1b128];
    Item* first;
    char unknown1b130[0x8];
    Item* other;
    char unknown1b140[0x8];
    Item storage;

    Item* FUN_14264bb80();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_14264bb80()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_14264bb80

// @f4 0x14264bba0
namespace f4m_14264bba0 {
extern unsigned __int64 DAT_1466a3978;
void FUN_142648db0(unsigned __int64);

void FUN_14264bba0()
{
	FUN_142648db0(DAT_1466a3978 + 0x1b1b8);
}
}   // namespace f4m_14264bba0

// @f4 0x14264bbc0
namespace f4m_14264bbc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1b1b8];
    unsigned char m1b1b8; // +0x1b1b8
};

void FUN_142648db0(void*);

void FUN_14264bbc0(Object* apArg1)
{
    FUN_142648db0(&apArg1->m1b1b8);
}
}   // namespace f4m_14264bbc0

// @f4 0x14264bbd0
namespace f4m_14264bbd0 {
struct Object {
    uint8_t pad0[0x1b120];
    long value;
};
extern Object* DAT_1466a3978;

long FUN_14264bbd0(void* p, void* q)
{
    return _InterlockedOr(&DAT_1466a3978->value, 0);
}
}   // namespace f4m_14264bbd0

// @f4 0x14264bc00
namespace f4m_14264bc00 {
class FUN_14264bc00_Part
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();    virtual void Run(); // 0x18
};

struct FUN_14264bc00_Global
{
    uint64_t           unk00;
    FUN_14264bc00_Part part; // 0x08
};

extern FUN_14264bc00_Global* DAT_1466a3978;

// Reasoned: runs the part at 0x08 of the global object.
void FUN_14264bc00()
{
    DAT_1466a3978->part.Run();
}
}   // namespace f4m_14264bc00

// @f4 0x14264bc20
namespace f4m_14264bc20 {
extern unsigned __int64 DAT_1466a3978;

unsigned __int64 FUN_14264bc20()
{

	return DAT_1466a3978 + 0x1c5ec;
}
}   // namespace f4m_14264bc20

// @f4 0x14264bc30
namespace f4m_14264bc30 {
struct Obj { char m_pad[1]; };
Obj* FUN_14264bc30(Obj* self) { return (Obj*)((char*)self + 0x1c5ec); }
}   // namespace f4m_14264bc30

// @f4 0x14264bc40
namespace f4m_14264bc40 {
extern unsigned __int64 DAT_1466a3978;

unsigned __int64 FUN_14264bc40()
{

	return DAT_1466a3978 + 0x1aae8;
}
}   // namespace f4m_14264bc40

// @f4 0x14264bc50
namespace f4m_14264bc50 {
extern char DAT_142c4bb83;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14264bc50() const;
};

const void* BGSProcedureRangeExecState::FUN_14264bc50() const
{
    return &DAT_142c4bb83;
}
}   // namespace f4m_14264bc50

// @f4 0x14264bc60
namespace f4m_14264bc60 {
struct Type_1466a3978;
struct Arg1;

struct Type_1466a3978
{
	char pad00[0x1c7b8];
	unsigned __int64 u1c7b8;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern Type_1466a3978* DAT_1466a3978;

Arg1* FUN_14264bc60(void*, Arg1* apArg1)
{
	apArg1->u0 = DAT_1466a3978->u1c7b8;
	return apArg1;
}
}   // namespace f4m_14264bc60

// @f4 0x14264bc80
namespace f4m_14264bc80 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x1c7b8];
	unsigned __int64 u1c7b8;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* FUN_14264bc80(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u1c7b8;
	return apArg1;
}
}   // namespace f4m_14264bc80

// @f4 0x14264bc90
namespace f4m_14264bc90 {
extern unsigned __int64 DAT_1466a3978;

unsigned __int64 FUN_14264bc90()
{

	return DAT_1466a3978 + 0x1a950;
}
}   // namespace f4m_14264bc90

// @f4 0x14264bca0
namespace f4m_14264bca0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14264bca0(Obj* self) { return (Obj*)((char*)self + 0x1a950); }
}   // namespace f4m_14264bca0

// @f4 0x14264bcb0
namespace f4m_14264bcb0 {
extern "C" {
    extern void* DAT_1466a3978;
}

struct DAT_1466a3978_Struct
{
    uint8_t unk00[0x1af68];
    uint64_t unk1af68;
};

extern "C" bool FUN_14264bcb0()
{
    DAT_1466a3978_Struct* obj = (DAT_1466a3978_Struct*)DAT_1466a3978;
    return (obj->unk1af68 > 0);
}
}   // namespace f4m_14264bcb0

// @f4 0x14264bcd0
namespace f4m_14264bcd0 {
struct GlobalData_14264bcd0
{
    uint8_t unk000000[0x1b150];
    uint64_t begin;              
    uint64_t end;                
    uint8_t unk1b168[8];
    uint8_t flag;                
};

extern GlobalData_14264bcd0* DAT_1466a3978;

bool FUN_14264bcd0()
{
    uint8_t* base = (uint8_t*)DAT_1466a3978;
    uint64_t begin = *(uint64_t*)(base + 0x1b150);
    uint64_t end = *(uint64_t*)(base + 0x1b160);
    uint8_t* ptr = (uint8_t*)begin;
    if (end - begin == 0)
        ptr = base + 0x1b170;
    return ptr != 0 && *ptr != 0;
}
}   // namespace f4m_14264bcd0

// @f4 0x14264bd10
namespace f4m_14264bd10 {
// FUN_14264bd10: whether the 64-bit count at +0x480 is above zero.
// src: reasoned (name unknown)
struct Object_14264bd10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t count;  // 480

    bool FUN_14264bd10();
};

bool Object_14264bd10::FUN_14264bd10()
{
    return count > 0;
}
}   // namespace f4m_14264bd10

// @f4 0x14264bd20
namespace f4m_14264bd20 {
extern "C" {
    extern void* DAT_1466a3978;
}

struct DAT_1466a3978_Struct
{
    uint8_t unk00[0x1b140];
    uint64_t unk1b140;
};

extern "C" bool FUN_14264bd20()
{
    DAT_1466a3978_Struct* obj = (DAT_1466a3978_Struct*)DAT_1466a3978;
    return (obj->unk1b140 > 0);
}
}   // namespace f4m_14264bd20

// @f4 0x14264bd40
namespace f4m_14264bd40 {
// src: REASONED compares the selected unsigned field with zero.
bool IsQwordAt1B140Positive(const uint64_t* fields) {
    return fields[13864] > 0;
}
}   // namespace f4m_14264bd40

// @f4 0x14264bd50
namespace f4m_14264bd50 {
struct Type_1466a3978;

struct Type_1466a3978
{
	char pad00[0x1a6d0];
	unsigned char u1a6d0;
};

extern Type_1466a3978* DAT_1466a3978;

unsigned int FUN_14264bd50()
{

	return DAT_1466a3978->u1a6d0;
}
}   // namespace f4m_14264bd50

// @f4 0x14264bd60
namespace f4m_14264bd60 {
uint32_t FUN_14264bd60(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x1a6d0);
}
}   // namespace f4m_14264bd60

// @f4 0x14264bd70
namespace f4m_14264bd70 {
// src: PC_PDB_2019 0x14264bd70

// One word of bit flags, held inside a larger game object.
struct SmallBitset_14264bd70
{
    uint32_t words[1];                 // 0x00
};

struct BitsetOwner_14264bd70
{
    unsigned char unk00[0x1a948];      // fields before the bit flags
    SmallBitset_14264bd70 bits;        // 0x1a948
};

extern BitsetOwner_14264bd70* DAT_1466a3978;

bool FUN_14264bd70(int, int position)
{
    size_t pos = (size_t)position;
    if (pos >= 20)
        std::_Xout_of_range("invalid bitset<N> position");
    return (DAT_1466a3978->bits.words[pos / 32] & (1u << (pos % 32))) != 0;
}
}   // namespace f4m_14264bd70

// @f4 0x14264bdb0
namespace f4m_14264bdb0 {
struct Object_14264bdb0
{
    bool FUN_14264bdb0(int position) const;

    uint8_t        unk00[0x1a948];
    std::bitset<20> flags; // 0x1a948
};

// Tests one of the object's 20 flags (throws out_of_range past the end).
bool Object_14264bdb0::FUN_14264bdb0(int position) const
{
    return flags.test(position);
}
}   // namespace f4m_14264bdb0

// @f4 0x14264be00
namespace f4m_14264be00 {
extern "C" {
    void FUN_14264be80(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* FUN_14264be00(TargetObject* self) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    FUN_14264be80(self);

    return self;
}
}   // namespace f4m_14264be00

// @f4 0x14264be20
namespace f4m_14264be20 {
struct RefCounted_14264be20 {
    void* vtable;
    uint8_t unk08[4];
    volatile long refCount;
};

struct Pair_14264be20 {
    void* ptr;
    RefCounted_14264be20* ref;
};

extern "C" Pair_14264be20* FUN_14264be20(Pair_14264be20* self, Pair_14264be20* src)
{
    self->ptr = nullptr;
    self->ref = nullptr;
    RefCounted_14264be20* ref = src->ref;
    void* ptr = src->ptr;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    RefCounted_14264be20* old = self->ref;
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(RefCounted_14264be20*)>(vt[1])(old);
        }
    }
    self->ptr = ptr;
    self->ref = ref;
    return self;
}
}   // namespace f4m_14264be20

// @f4 0x14264be80
namespace f4m_14264be80 {
struct Obj_1425ef420;

struct RefBase_1425ef420
{
    void* vtable;
    volatile long uses;         // 0x08
};

struct PtrBase_1425ef420
{
    void FUN_14264be80(const PtrBase_1425ef420& other, bool doThrow);
    void FUN_14264c0c0(Obj_1425ef420* ptr, RefBase_1425ef420* rep);

    Obj_1425ef420* ptr;
    RefBase_1425ef420* rep;
};

void PtrBase_1425ef420::FUN_14264be80(const PtrBase_1425ef420& other, bool doThrow)
{
    Obj_1425ef420* otherPtr = other.ptr;
    RefBase_1425ef420* otherRep = other.rep;
    if (otherRep)
    {
        long count = otherRep->uses;
        while (count != 0)
        {
            if (_InterlockedCompareExchange(&otherRep->uses, count + 1, count) == count)
            {
                FUN_14264c0c0(otherPtr, otherRep);
                return;
            }
            count = otherRep->uses;
        }
    }
    if (doThrow)
        throw std::bad_weak_ptr();
}
}   // namespace f4m_14264be80

// @f4 0x14264bf00
namespace f4m_14264bf00 {
// A reference-counted object: vtable first, count at 0x0c, release in the second virtual slot.  src: reasoned name
class RefObject {
public:
    virtual void unknown00();  // 0x00
    virtual void Release();    // 0x08
    char pad08[4];
    volatile long refCount;  // 0x0c
};

// A holder of a plain pointer and a reference-counted pointer.  src: reasoned name
struct RefHolder {
    void* field00;       // 0x00
    RefObject* field08;  // 0x08
};

// Copies both fields, keeping the reference count balanced.  src: reasoned name
void RefHolder_Assign(RefHolder* self, const RefHolder* other)
{
    RefObject* object = other->field08;
    void* value = other->field00;

    if (object != NULL)
        _InterlockedIncrement(&object->refCount);

    RefObject* old = self->field08;
    if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
        old->Release();

    self->field00 = value;
    self->field08 = object;
}
}   // namespace f4m_14264bf00

// @f4 0x14264bf50
namespace f4m_14264bf50 {
void FUN_14264c1c0(void*, void*);

void* FUN_14264bf50(void* object, void* object2)
{
    FUN_14264c1c0(object2, object);
    return object;
}
}   // namespace f4m_14264bf50

// @f4 0x14264bf70
namespace f4m_14264bf70 {
struct Object;
struct Localm18;
class Type2_8;
struct Result0;
struct Type4_8;
class Type5_8;

struct Object
{
	unsigned __int64 u0;
	Type2_8* p8;
};

struct Localm18
{
	char pad00[0x8];
	Type5_8* p8;
};

class Type2_8
{

public:
	virtual void V0();
	virtual void V1();
	char pad08[0x4];
	volatile long uc;
};

struct Result0
{
	unsigned __int64 u0;
	Type4_8* p8;
};

struct Type4_8
{
	char pad00[0xc];
	volatile long uc;
};

class Type5_8
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
	volatile long uc;
};

Result0* FUN_14264c220(unsigned __int64, void*);

Object* FUN_14264bf70(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	Result0* r0 = FUN_14264c220(auiArg1, &kLocalm18);
	apThis->u0 = 0;
	apThis->p8 = 0;
	Type4_8* v0 = (Type4_8*)r0->p8;
	unsigned __int64 v1 = r0->u0;
	if (v0)
	{
	_InterlockedIncrement(&v0->uc);
	}
	Type2_8* v2 = (Type2_8*)apThis->p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->uc))
	{
	v2->V1();
	}
	}
	apThis->p8 = (Type2_8*)v0;
	Type5_8* v3 = (Type5_8*)kLocalm18.p8;
	apThis->u0 = v1;
	if (v3)
	{
	if (!_InterlockedDecrement(&v3->u8))
	{
	v3->V0();
	if (!_InterlockedDecrement(&v3->uc))
	{
	v3->V1();
	}
	}
	}
	return apThis;
}
}   // namespace f4m_14264bf70
