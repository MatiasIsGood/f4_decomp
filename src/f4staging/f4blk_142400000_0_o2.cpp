// src/f4staging/f4blk_142400000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142400020
namespace f4m_142400020 {
// Reading decompressed data: serve the part still available in the backtrack
// buffer first, then pull the rest from the zlib stream and update the circular
// backtrack window with what was just produced.

namespace Scaleform {
namespace GFx {

typedef unsigned char UByte;

class ZLibFileImpl
{
public:
    enum ZLibConstants
    {
        ZLib_BuffSize      = 4096,
        ZLib_BacktrackSize = 4096
    };

    int Inflate(void* dst, int bytes);
    int InflateFromStream(void* dst, int bytes);

private:
    void* pIn;
    unsigned char ZStream[0x58];
    int   InitialStreamPos;
    int   LogicalStreamPos;
    bool  AtEofFlag;
    int   ErrorCode;
    int   UserPos;
    int   BacktrackTail;
    int   BacktrackSize;
    UByte BacktrackBuffer[ZLib_BacktrackSize];
    UByte DataBuffer[ZLib_BuffSize];
};

// src: PC_PDB_2019 0x142400020
int ZLibFileImpl::Inflate(void* dst, int bytes)
{
    int bytesOutput = 0;

    // Check the backtrack part of the stream and read/copy it.
    if (UserPos < LogicalStreamPos)
    {
        int backtrackDataPos = LogicalStreamPos - UserPos;
        int backtrackData    = (backtrackDataPos > bytes) ? bytes : backtrackDataPos;
        int backtrackDataSave= backtrackData;

        if (backtrackDataPos > BacktrackTail)
        {
            // Wrap-around can only happen once we have full buffer.
            int copyOffset = BacktrackSize - (backtrackDataPos - BacktrackTail);
            int copySize   = BacktrackSize - copyOffset;
            if (copySize > backtrackData)
                copySize = backtrackData;

            memcpy(dst, BacktrackBuffer + copyOffset, copySize);
            backtrackData -= copySize;
            backtrackDataPos -= copySize;
            dst = ((UByte*)dst) + copySize;
        }

        // The rest of the data comes from the first part before the start.
        if (backtrackData > 0)
        {
            memcpy(dst, BacktrackBuffer + (BacktrackTail - backtrackDataPos), backtrackData);
            dst = ((UByte*)dst) + backtrackData;
        }

        bytes       -= backtrackDataSave;
        bytesOutput += backtrackDataSave;
        UserPos     += backtrackDataSave;
    }

    // Read the data from ZLib.
    if (bytes > 0)
    {
        int bytesRead = InflateFromStream(dst, bytes);

        // If the request would not fit in its entirety in backtrack
        // buffer, remember its last chunk.
        if (bytesRead >= ZLib_BacktrackSize)
        {
            BacktrackTail = ZLib_BacktrackSize;
            BacktrackSize = ZLib_BacktrackSize;
            memcpy(BacktrackBuffer, ((UByte*)dst) + (bytesRead - BacktrackSize), BacktrackSize);
        }
        else if (bytesRead > 0)
        {
            UByte* psrc = (UByte*)dst;

            // Read the piece into the tail of the buffer.
            int tailSpace = ZLib_BacktrackSize - BacktrackTail;
            int copySize  = (tailSpace < bytesRead) ? tailSpace : bytesRead;

            if (copySize > 0)
            {
                memcpy(BacktrackBuffer + BacktrackTail, psrc, copySize);
                psrc += copySize;
                BacktrackTail += copySize;
            }

            // If there is more data, do wrap-around to the beginning of the buffer.
            if (bytesRead > copySize)
            {
                BacktrackTail = bytesRead - copySize;
                memcpy(BacktrackBuffer, psrc, BacktrackTail);
            }

            // Once maximum backtrack size is reached, it doesn't change.
            if (BacktrackSize < ZLib_BacktrackSize)
            {
                BacktrackSize += bytesRead;
                if (BacktrackSize > ZLib_BacktrackSize)
                    BacktrackSize = ZLib_BacktrackSize;
            }
        }

        UserPos = LogicalStreamPos;
        bytesOutput += bytesRead;
    }

    return bytesOutput;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142400020

// @f4 0x142400230
namespace f4m_142400230 {
// src: reasoned name unknown; kept as the placeholder.
// Reads up to `size` decompressed bytes from a zlib-compressed stream, refilling the input buffer as needed.

struct ZStream142400230
{
    const uint8_t* next_in;
    uint32_t avail_in;
    uint32_t total_in;
    uint8_t* next_out;
    uint32_t avail_out;
};

int FUN_141b56d40(ZStream142400230* stream, int flush);

class Source142400230
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual int Read(uint8_t* buffer, uint32_t size);
};

struct Reader142400230
{
    Source142400230* source;
    ZStream142400230 stream;
    uint8_t unk28[0x64 - 0x28];
    uint32_t totalOut;
    uint8_t atEnd;
    uint8_t unk69[3];
    uint32_t failed;
    uint8_t unk70[0x107c - 0x70];
    uint8_t input[0x1000];

    uint32_t FUN_142400230(uint8_t* buffer, uint32_t size);
};

uint32_t Reader142400230::FUN_142400230(uint8_t* buffer, uint32_t size)
{
    if (failed)
        return 0;
    stream.next_out = buffer;
    stream.avail_out = size;
    do
    {
        if (stream.avail_in == 0)
        {
            int read = source->Read(input, 0x1000);
            if (read == 0)
                break;
            stream.next_in = input;
            stream.avail_in = read;
        }
        int result = FUN_141b56d40(&stream, 2);
        if (result == 1)
        {
            atEnd = 1;
            break;
        }
        if (result != 0)
        {
            failed = 1;
            break;
        }
    } while (stream.avail_out != 0);
    size -= stream.avail_out;
    totalOut += size;
    return size;
}
}   // namespace f4m_142400230

// @f4 0x1424002d0
namespace f4m_1424002d0 {
struct Object_1424002d0
{
    bool FUN_1424002d0() const;

    uint8_t unk00[0x10];
    void* value; // 0x10
};

// Compares the field with zero.
bool Object_1424002d0::FUN_1424002d0() const
{
    return value != NULL;
}
}   // namespace f4m_1424002d0

// @f4 0x1424002e0
namespace f4m_1424002e0 {
// Always false (a trivial override).
bool FUN_1424002e0()
{
    return false;
}
}   // namespace f4m_1424002e0

// @f4 0x1424002f0
namespace f4m_1424002f0 {
// FUN_1424002f0: returns the object's 32-bit value from virtual slot 6, widened to 64 bits.
// src: reasoned (name unknown)

class Object_1424002f0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual int32_t Unk06();  // 30

    int64_t FUN_1424002f0();
};

int64_t Object_1424002f0::FUN_1424002f0()
{
    return Unk06();
}
}   // namespace f4m_1424002f0

// @f4 0x142400310
namespace f4m_142400310 {
// Reasoned: virtual 0x70 widened to 64 bits.
class FUN_142400310_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();    virtual int32_t GetValue();

    int64_t FUN_142400310();
};

int64_t FUN_142400310_Object::FUN_142400310()
{
    return GetValue();
}
}   // namespace f4m_142400310

// @f4 0x142400330
namespace f4m_142400330 {
// Reasoned: virtual 0x20 widened to 64 bits.
class FUN_142400330_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual int32_t GetValue();

    int64_t FUN_142400330();
};

int64_t FUN_142400330_Object::FUN_142400330()
{
    return GetValue();
}
}   // namespace f4m_142400330

// @f4 0x142400350
namespace f4m_142400350 {
struct FUN_142400350_Object;
int32_t FUN_142400020(FUN_142400350_Object* object);

// Reasoned: FUN_142400020 of the object at 0x10, or -1.
struct FUN_142400350_Owner
{
    int32_t FUN_142400350() const;

    uint8_t               unk00[0x10];
    FUN_142400350_Object* object; // 0x10
};

int32_t FUN_142400350_Owner::FUN_142400350() const
{
    if (!object)
        return -1;
    return FUN_142400020(object);
}
}   // namespace f4m_142400350

// @f4 0x142400370
namespace f4m_142400370 {
uint64_t FUN_141b588f0(uint64_t);
class DispatchInterface142400370_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint32_t, uint32_t) = 0;
};

uint64_t FUN_142400370(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>((arg1 + 8) + 0x64) = 0;
    *reinterpret_cast<uint8_t*>((arg1 + 8) + 0x60) = static_cast<uint8_t>(0);
    const uint64_t callResult1 = FUN_141b588f0((arg1 + 8));
    if (!(static_cast<uint32_t>(callResult1) == 0)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x6c) = 1;
        return callResult1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x60);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface142400370_59*>(value4)->Invoke(value5, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x64) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x74) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = 0;
    return callResult2;
}
}   // namespace f4m_142400370

// @f4 0x1424003f0
namespace f4m_1424003f0 {
struct FUN_1424003f0_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void FUN_1424003f0(FUN_1424003f0_Struct* self)
{
    if (self->unk10 > 0) {
        void* obj = self->unk00;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef uint32_t (*Func20)(void*);
        uint32_t result = reinterpret_cast<Func20>(vtable[4])(obj);
        void* obj2 = self->unk00;
        void** vtable2 = *reinterpret_cast<void***>(obj2);
        uint32_t arg = result - self->unk10;
        typedef void (*Func70)(void*, uint32_t, uint32_t);
        reinterpret_cast<Func70>(vtable2[14])(obj2, arg, 0);
    }
}
}   // namespace f4m_1424003f0

// @f4 0x142400430
namespace f4m_142400430 {
struct Inner_142400430 {
    uint8_t unk00[0x6c];        
    int32_t flag6c;             
    int32_t value70;            
};

struct Object_142400430 {
    void* unk00;                
    void* unk08;                
    Inner_142400430* inner;     
};

extern "C" void FUN_1424004c0(Inner_142400430* inner, int32_t value);

int32_t FUN_142400430(Object_142400430* object, int32_t value, uint32_t mode)
{
    Inner_142400430* inner = object->inner;
    if (inner == 0)
        return -1;
    if (inner->flag6c != 0)
        return inner->value70;

    switch (mode) {
    case 2:
        FUN_1424004c0(inner, 0x7fffffff);
        if (value == 0)
            break;
        inner = object->inner;
    case 1:
        value += inner->value70;
    case 0:
        FUN_1424004c0(inner, value);
        break;
    }
    return object->inner->value70;
}
}   // namespace f4m_142400430

// @f4 0x142400560
namespace f4m_142400560 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int);
};



void FUN_142400560(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V14(auiArg1, 1);
}
}   // namespace f4m_142400560

// @f4 0x142400570
namespace f4m_142400570 {
struct Target_142400570
{
    char pad00[0x70];
    int value;                  // 0x70
};

struct Holder_142400570
{
    char pad00[0x10];
    Target_142400570* target;   // 0x10

    int FUN_142400570();
};

int Holder_142400570::FUN_142400570()
{
    if (!target)
        return -1;
    return target->value;
}
}   // namespace f4m_142400570

// @f4 0x142400590
namespace f4m_142400590 {
// Returns zero.
int FUN_142400590() { return 0; }
}   // namespace f4m_142400590

// @f4 0x1424005a0
namespace f4m_1424005a0 {
struct Dispatcher {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void dispatch(void* target, int factor, int count) {}
};

extern Dispatcher* DAT_146577eb0;

void FUN_1424005a0(void* target, int factor, int count)
{
    DAT_146577eb0->dispatch(target, count * factor, 0);
}
}   // namespace f4m_1424005a0

// @f4 0x1424005c0
namespace f4m_1424005c0 {
class Type_146577eb0;

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
};

extern Type_146577eb0* DAT_146577eb0;

void FUN_1424005c0()
{
	DAT_146577eb0->V12();
}
}   // namespace f4m_1424005c0

// @f4 0x1424005d0
namespace f4m_1424005d0 {
extern "C" void FUN_1424005a0();
extern "C" void FUN_1424005c0();
extern "C" void FUN_141b58820(void* self, const char* version, uint32_t size);

struct FUN_1424005d0_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    uint32_t unk54;
};

extern "C" void FUN_1424005d0(FUN_1424005d0_Struct* self, uint64_t a2, uint64_t a3, uint32_t a4)
{
    self->unk40 = a2;
    self->unk10 = a3;
    self->unk30 = reinterpret_cast<uint64_t>(&FUN_1424005a0);
    self->unk38 = reinterpret_cast<uint64_t>(&FUN_1424005c0);
    self->unk18 = a4;
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk48 = 0;
    self->unk50 = 0;
    FUN_141b58820(self, "1.2.7", 0x58);
}
}   // namespace f4m_1424005d0

// @f4 0x142400620
namespace f4m_142400620 {
struct SubObject {
    void* vtable;
};

struct ObjectAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual SubObject* Allocate(uint32_t size, uint32_t alignment);
};

struct ConstructionParams {
    uint8_t unknown_00[0x30];
    ObjectAllocator* allocator;
};

// Owning pointer to the object this function builds; returned by value.
struct ObjectHolder {
    explicit ObjectHolder(SubObject* object) : primary(object) {}

    SubObject* primary;
};

extern char DAT_142f0fba0;
extern char DAT_142f10200;
extern char DAT_142f10180;
extern char DAT_142f10260;

void FUN_142216d90(SubObject* object, ConstructionParams* params, void* baseTable);
void FUN_142216df0(SubObject* object, ConstructionParams* params, void* baseTable);
void FUN_1420cfe40(SubObject* primary, SubObject* secondary);
void FUN_14205f840(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder FUN_142400620(ConstructionParams* params)
{
    ObjectAllocator* allocator = params->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        FUN_142216d90(primary, params, &DAT_142f0fba0);
        primary->vtable = &DAT_142f10200;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        FUN_142216df0(secondary, params, &DAT_142f0fba0);
        secondary->vtable = &DAT_142f10180;
    }
    else
        secondary = 0;
    FUN_1420cfe40(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        FUN_14205f840(detail, holder.primary);
        detail->vtable = &DAT_142f10260;
    }
    return holder;
}
}   // namespace f4m_142400620

// @f4 0x142400710
namespace f4m_142400710 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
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
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn DAT_1465934c0;
extern int32_t DAT_1465934c8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_142400710(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    DAT_1465934c0(holder->unk10 + DAT_1465934c8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        FUN_142081560(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_142400710

// @f4 0x142400900
namespace f4m_142400900 {
extern "C" int32_t DAT_1465934e8;
extern "C" void (*DAT_1465934e0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142400900(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_1465934e0(DAT_1465934e8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142400900

// @f4 0x142400920
namespace f4m_142400920 {
extern int DAT_1465934f8;
extern void (*DAT_1465934f0)(void*, void*);

void FUN_142400920(void* apA, void* apB, char* apC, void* apD)
{
	DAT_1465934f0(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465934f8, apD);
}
}   // namespace f4m_142400920

// @f4 0x142400bb0
namespace f4m_142400bb0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f0fd20;
extern const void* const DAT_142f0ff10[];
extern const void* const DAT_142f0ff70[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_external {
class ExternalInterface
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ExternalInterface(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0ff10;
    }
    static Pickable<ExternalInterface> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_external {
class ExternalInterface;
}}

namespace Classes { namespace fl_external {
class ExternalInterface
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ExternalInterface(ClassTraits::fl_external::ExternalInterface& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f0ff70;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0fd20 (TypeInfo "ExternalInterface", package "flash.external"; its factory slot is this function)
Pickable<ClassTraits::fl_external::ExternalInterface> ClassTraits::fl_external::ExternalInterface::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ExternalInterface> ctr(new (mh) ExternalInterface(vm, DAT_142f0fd20));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_external::ExternalInterface> itr(static_cast<InstanceTraits::fl_external::ExternalInterface*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f0fd20) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_external::ExternalInterface> cl(new (mh) Classes::fl_external::ExternalInterface(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142400bb0

// @f4 0x142400ca0
namespace f4m_142400ca0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142400ca0
{
    virtual ~NativeBaseA_142400ca0();
};

struct NativeBaseB_142400ca0
{
    virtual ~NativeBaseB_142400ca0();
};

struct NativeTarget_142400ca0 : NativeBaseA_142400ca0, NativeBaseB_142400ca0
{
};

extern void (NativeTarget_142400ca0::*DAT_146593460)(bool& result);

struct CallState_142400ca0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_142400ca0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142400ca0* target;  // 0x10
};

struct ResultValue_142400ca0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142400ca0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142400ca0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142400ca0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142400ca0* state;
    ResultSlot_142400ca0* out;
    bool result;
};

void FUN_142400ca0(void* self, CallState_142400ca0* state, CallArgs_142400ca0* args, ResultSlot_142400ca0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593460)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142400ca0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142400ca0(flag);
    }
}
}   // namespace f4m_142400ca0

// @f4 0x142400d10
namespace f4m_142400d10 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,1,bool>::Func
// Unboxes no arguments, calls the native method at its thunk offset and
// stores the returned bool into the result value. // src: PDB 1.10.155

// src: PDB 1.10.155
union VU1
{
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

// src: PDB 1.10.155
struct VSUnion
{
    VU1 _1;
    void* _2;
};

// src: PDB 1.10.155
union VU
{
    VSUnion VS;
};

// ActionScript value: type flags followed by a 16-byte union. // src: PDB 1.10.155
struct Value
{
    unsigned int Flags;   // +0x00
    unsigned int m_pad04; // +0x04
    void* m_pad08;        // +0x08
    VU value;             // +0x10
};

// src: PDB 1.10.155
struct VM
{
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Argument collector of the thunk: the VM and result so the callee can be
// checked for a thrown exception, plus the native result storage. // src: PDB 1.10.155
template <class R>
struct UnboxArgV0
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    R r;           // +0x10
};

extern void (*DAT_146593470)(char* instance, bool* result);
extern int DAT_146593478;

void FUN_142400d10(const void* formal, VM* vm, const Value* obj, Value* result)
{
    UnboxArgV0<bool> args;

    args.Vm = vm;
    char* instance = (char*)obj->value.VS._1.VStr + DAT_146593478;
    args.Result = result;
    args.r = false;
    DAT_146593470(instance, &args.r);
    if (!args.Vm->HandleException)
    {
        bool bValue = args.r;
        VU returned;
        Value* pResult = args.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE0 | 1;
        returned.VS._1.VBool = bValue;
        pResult->value = returned;
    }
}
}   // namespace f4m_142400d10

// @f4 0x142400d80
namespace f4m_142400d80 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool FUN_142086f10(Unknown* arg);
extern int DAT_146593488;
extern void (*DAT_146593480)(char* destination, char* text, bool flag);

void FUN_142400d80(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_146593480(data + DAT_146593488, text, flag);
}
}   // namespace f4m_142400d80

// @f4 0x142400de0
namespace f4m_142400de0 {
extern void (*DAT_146593490)(void* target, void* slot);
extern int32_t DAT_146593498;

void FUN_142081480(void* target, void* slot);
void FUN_1421aca00(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            FUN_1421aca00(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void FUN_142400de0(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146593490(anchor + DAT_146593498, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_142400de0
