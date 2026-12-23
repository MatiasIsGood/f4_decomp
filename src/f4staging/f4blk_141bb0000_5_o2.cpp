// src/f4staging/f4blk_141bb0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <stddef.h>
#include <new>

// @f4 0x141bb50c0
namespace f4m_141bb50c0 {
uint64_t FUN_141b115a0(uint64_t, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

uint64_t FUN_141bb50c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const uint64_t callResult1 = FUN_141b115a0(arg1, 16, static_cast<uint32_t>(arg2), static_cast<uint32_t>(arg3), static_cast<uint32_t>(arg4), static_cast<uint32_t>(arg5), static_cast<uint32_t>(arg6));
    return callResult1;
}
}   // namespace f4m_141bb50c0

// @f4 0x141bb5110
namespace f4m_141bb5110 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_141bb5110 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_141bb5110(PointerArray_141bb5110* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_141bb5110

// @f4 0x141bb51a0
namespace f4m_141bb51a0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_141bb51a0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_141bb51a0(PointerArray_141bb51a0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_141bb51a0

// @f4 0x141bb5230
namespace f4m_141bb5230 {
namespace bst_ss_141bb5230 {

struct AlignedAlloc {
    void* data;
    uint32_t capacity;
};

struct Arr {
    AlignedAlloc alloc;
    BSTArrayBase base;
};

} // namespace bst_ss_141bb5230

extern "C" bool FUN_141b11510(bst_ss_141bb5230::AlignedAlloc* alloc, uint8_t align, uint32_t count, uint32_t itemSize);
extern "C" bool FUN_141b115a0(bst_ss_141bb5230::AlignedAlloc* alloc, uint8_t align, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void FUN_141bb4f00(bst_ss_141bb5230::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool FUN_141bb5230(bst_ss_141bb5230::Arr* self, uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (self->alloc.data) {
            self->base.size = 0;
        }
    } else if (newSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        if (newSize > self->alloc.capacity) {
            if (self->alloc.capacity == 0) {
                ok = FUN_141b11510(&self->alloc, 0x10, newSize, 0x50);
            } else {
                ok = FUN_141b115a0(&self->alloc, 0x10, newSize, oldSize, 0, 0, 0x50);
            }
            if (ok) {
                FUN_141bb4f00(self, self->base.size, newSize - self->base.size);
            }
        } else if (newSize >= oldSize) {
            FUN_141bb4f00(self, oldSize, newSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = newSize;
    }
    return ok;
}
}   // namespace f4m_141bb5230

// @f4 0x141bb5460
namespace f4m_141bb5460 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141bb5460
{
    explicit ScopedMemoryContext_141bb5460(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141bb5460() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiCloningProcess;

// base class NiExtraData (ctor at 0x141b965e0)
class NiExtraData_FUN_141b965e0
{
public:
    NiExtraData_FUN_141b965e0() throw();
    virtual ~NiExtraData_FUN_141b965e0() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    void FUN_141b963c0(NiExtraData_FUN_141b965e0* clone, NiCloningProcess& cloning) throw();   // CopyMembers

    char data08[0x18 - 0x8];
};

// src: RTTI
class NiIntegerExtraData : public NiExtraData_FUN_141b965e0
{
public:
    NiIntegerExtraData() throw() : value(0) {}
    virtual ~NiIntegerExtraData() throw();

    NiIntegerExtraData* FUN_141bb5460(NiCloningProcess& cloning);   // CreateClone

    int value;      // 0x18
};

NiIntegerExtraData* NiIntegerExtraData::FUN_141bb5460(NiCloningProcess& cloning)
{
    ScopedMemoryContext_141bb5460 context(0x3c);
    NiIntegerExtraData* clone = new NiIntegerExtraData;
    FUN_141b963c0(clone, cloning);
    clone->value = value;
    return clone;
}
}   // namespace f4m_141bb5460

// @f4 0x141bb5540
namespace f4m_141bb5540 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
};

void FUN_141b963c0();

void FUN_141bb5540(Object* apThis, Arg1* apArg1)
{
	FUN_141b963c0();
	unsigned int v0 = apThis->u18;
	apArg1->u18 = v0;
}
}   // namespace f4m_141bb5540

// @f4 0x141bb5570
namespace f4m_141bb5570 {
// The reader a stream pulls its bytes from; the sixth virtual function reads into a buffer.
class NiBinaryStream {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual size_t Read(void* buffer, size_t size) throw();

    uint64_t bytesRead;
};

class NiStream {
public:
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
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    NiBinaryStream* binary;
};

class NiExtraData {
public:
    void LoadBinary(NiStream& stream) throw();

    uint64_t storage[3];
};

class NiIntegerExtraData : public NiExtraData {
public:
    void FUN_141bb5570(NiStream& stream) throw();

    int32_t value;
};

// Loads the base data and then the integer from the stream.
void NiIntegerExtraData::FUN_141bb5570(NiStream& stream) throw()
{
    NiExtraData::LoadBinary(stream);
    NiBinaryStream* reader = stream.binary;
    reader->bytesRead += reader->Read(&value, 4);
}
}   // namespace f4m_141bb5570

// @f4 0x141bb55c0
namespace f4m_141bb55c0 {
void FUN_141b96440();

void FUN_141bb55c0(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141bb55c0

// @f4 0x141bb55d0
namespace f4m_141bb55d0 {
void FUN_141b96450();

void FUN_141bb55d0(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141bb55d0

// @f4 0x141bb55e0
namespace f4m_141bb55e0 {
uint64_t FUN_141b964a0();
class DispatchInterface141bb55e0_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141bb55e0(uint64_t arg1, uint64_t arg2)
{
    FUN_141b964a0();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bb55e0_2c*>(value2)->Invoke(arg1 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141bb55e0

// @f4 0x141bb5630
namespace f4m_141bb5630 {
// Whether another object holds the same value (no object: no).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h
class NiExtraData : public NiObject
{
public:
    BSFixedString name;   // 010
};

// src: RTTI (NiIntegerExtraData); the field as the NIF format names it (src: nif.xml (NifTools), Integer Data).
class NiIntegerExtraData : public NiExtraData
{
public:
    bool FUN_141bb5630(NiObject* object);

    uint32_t integerData;   // 018
};

bool NiIntegerExtraData::FUN_141bb5630(NiObject* object)
{
    if (!object)
        return false;
    if (integerData != static_cast<NiIntegerExtraData*>(object)->integerData)
        return false;
    return true;
}
}   // namespace f4m_141bb5630

// @f4 0x141bb5650
namespace f4m_141bb5650 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase {
    void** vtable;
    char unknown008[0x10];
};

void FUN_141b965e0(ObjectBase* base) throw();

// src: RTTI NiIntegerExtraData
extern void* DAT_142e16748[];

// src: RTTI NiIntegerExtraData
struct NiIntegerExtraData : ObjectBase {
    NiIntegerExtraData()
    {
        FUN_141b965e0(this);
        vtable = DAT_142e16748;
        value = 0;
    }

    uint32_t value;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
};

// Creates a NiIntegerExtraData with the thread context set to 0x3c.
NiIntegerExtraData* FUN_141bb5650()
{
    ContextScope scope(0x3c);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiIntegerExtraData), 0, false);
    if (memory)
        return new (memory) NiIntegerExtraData();
    return nullptr;
}
}   // namespace f4m_141bb5650

// @f4 0x141bb5720
namespace f4m_141bb5720 {
// The constructor of NiIntegerExtraData: builds the base part, sets its own vtable and clears the 32-bit value at +0x18.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141b965e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_141bb5720 {
public:
    Base_141bb5720() { FUN_141b965e0(); }
    virtual ~Base_141bb5720();

    void FUN_141b965e0();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// src: RTTI
class NiIntegerExtraData : public Base_141bb5720 {
public:
    NiIntegerExtraData();
    virtual ~NiIntegerExtraData();

    uint32_t value;  // 18
};

NiIntegerExtraData::NiIntegerExtraData() : value(0)
{
}
}   // namespace f4m_141bb5720

// @f4 0x141bb5760
namespace f4m_141bb5760 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b96670(void* object);

// src: RTTI (NiIntegerExtraData, vtable slot 0 is its scalar deleting destructor)
class NiIntegerExtraData
{
public:
	virtual ~NiIntegerExtraData() { FUN_141b96670(this); }

	void* FUN_141bb5760(unsigned int flags);
};

void* NiIntegerExtraData::FUN_141bb5760(unsigned int flags)
{
	this->NiIntegerExtraData::~NiIntegerExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bb5760

// @f4 0x141bb57c0
namespace f4m_141bb57c0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a130;

class NiIntegerExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiIntegerExtraData::GetRTTI() const
{
    return &DAT_145c0a130;
}
}   // namespace f4m_141bb57c0

// @f4 0x141bb57d0
namespace f4m_141bb57d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x120];
    int m120;
    int m124;
    int m128;
    int m12c;
    int m130;
    int m134;
    int m138;
    int m13c;
    int m140;
    int m144;
    uint8_t pad148[0x8];
    int m150;
    int m154;
    int m158;
    float m15c;
};

struct Object2
{
    uint8_t pad0[0x120];
    int m120;
    int m124;
    int m128;
    int m12c;
    int m130;
    int m134;
    int m138;
    int m13c;
    int m140;
    int m144;
    uint8_t pad148[0x8];
    int m150;
    int m154;
    int m158;
    float m15c;
};

void FUN_141ba3730(void*, void*);

void FUN_141bb57d0(Object* apArg1, Object2* apArg2)
{
    FUN_141ba3730(apArg1, apArg2);
    apArg2->m144 = apArg1->m144;
    apArg2->m120 = apArg1->m120;
    apArg2->m124 = apArg1->m124;
    apArg2->m128 = apArg1->m128;
    apArg2->m12c = apArg1->m12c;
    apArg2->m130 = apArg1->m130;
    apArg2->m134 = apArg1->m134;
    apArg2->m138 = apArg1->m138;
    apArg2->m13c = apArg1->m13c;
    apArg2->m140 = apArg1->m140;
    float value = apArg1->m15c;
    apArg2->m150 = apArg1->m150;
    apArg2->m154 = apArg1->m154;
    apArg2->m158 = apArg1->m158;
    (&apArg2->m15c)[0] = value;
}
}   // namespace f4m_141bb57d0

// @f4 0x141bb58b0
namespace f4m_141bb58b0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: modding community (NiColor: three floats, streamed by its own LoadBinary)
struct NiLightColor {
    float r;
    float g;
    float b;
};

// src: RTTI (.?AVNiLight@@, an NiAVObject); the fields this function streams
struct NiLightStreamView {
    uint8_t unk000[0x120];
    NiLightColor ambient;    // 120
    NiLightColor diffuse;    // 12C
    NiLightColor specular;   // 138
    float dimmer;            // 144
};

void FUN_141ba3860(NiLightStreamView* light, PairStream& stream);   // NiAVObject::LoadBinary
void FUN_141ba9980(NiLightColor* color, PairStream& stream);      // NiColor::LoadBinary

// src: RTTI (slot 27 of NiLight's vtable) and Gamebryo (NiLight::LoadBinary); the base object, the dimmer, then the
// ambient, diffuse and specular colors.
void LoadBinary(NiLightStreamView* light, PairStream& stream)
{
    FUN_141ba3860(light, stream);
    PairLoadBinary(stream, light->dimmer);
    FUN_141ba9980(&light->ambient, stream);
    FUN_141ba9980(&light->diffuse, stream);
    FUN_141ba9980(&light->specular, stream);
}
}   // namespace f4m_141bb58b0

// @f4 0x141bb5930
namespace f4m_141bb5930 {
void FUN_141ba3950();

void FUN_141bb5930(void)
{
    FUN_141ba3950();
    return;
}
}   // namespace f4m_141bb5930

// @f4 0x141bb5940
namespace f4m_141bb5940 {
void FUN_141ba39d0();

void FUN_141bb5940(void)
{
    FUN_141ba39d0();
    return;
}
}   // namespace f4m_141bb5940

// @f4 0x141bb5950
namespace f4m_141bb5950 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: modding community (NiColor: three floats, streamed by its own SaveBinary)
struct NiLightColor {
    float r;
    float g;
    float b;
};

// src: RTTI (.?AVNiLight@@, an NiAVObject); the fields this function streams
struct NiLightStreamView {
    uint8_t unk000[0x120];
    NiLightColor ambient;    // 120
    NiLightColor diffuse;    // 12C
    NiLightColor specular;   // 138
    float dimmer;            // 144
};

void FUN_141ba3a20(NiLightStreamView* light, PairStream& stream);   // NiAVObject::SaveBinary
void FUN_141ba9a10(const NiLightColor* color, PairStream& stream);      // NiColor::SaveBinary

// src: RTTI (slot 30 of NiLight's vtable) and Gamebryo (NiLight::SaveBinary); the base object, the dimmer, then the
// ambient, diffuse and specular colors.
void SaveBinary(NiLightStreamView* light, PairStream& stream)
{
    FUN_141ba3a20(light, stream);
    PairSaveBinary(stream, light->dimmer);
    FUN_141ba9a10(&light->ambient, stream);
    FUN_141ba9a10(&light->diffuse, stream);
    FUN_141ba9a10(&light->specular, stream);
}
}   // namespace f4m_141bb5950

// @f4 0x141bb5ae0
namespace f4m_141bb5ae0 {
class NiAVObject {
protected:
    NiAVObject();
    virtual ~NiAVObject();
    char avData[0x118];
};

struct NiColor {
    float r, g, b;
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern const NiPoint3 DAT_145c08da0;

struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(DAT_145c08da0), radius(0.0f) {}
};

class NiLight : public NiAVObject {
public:
    NiLight();
    NiColor m_kAmb, m_kDiff, m_kSpec;
    float m_fDimmer;
    __declspec(align(16)) NiBound ModelBound;
    void* m_pvRendererData;
};

// src: PC_PDB_2019 0x141bb5ae0
NiLight::NiLight()
{
    m_pvRendererData = 0;
    m_fDimmer = 1.0f;
    m_kAmb.r = 1.0f;
    m_kAmb.g = 1.0f;
    m_kAmb.b = 1.0f;
    m_kDiff.r = 1.0f;
    m_kDiff.g = 1.0f;
    m_kDiff.b = 1.0f;
    m_kSpec.r = 1.0f;
    m_kSpec.g = 1.0f;
    m_kSpec.b = 1.0f;
    ModelBound.center = DAT_145c08da0;
    ModelBound.radius = -1.0f;
}
}   // namespace f4m_141bb5ae0

// @f4 0x141bb5c10
namespace f4m_141bb5c10 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142e168e8;
extern "C" void FUN_141ba3b50(Obj*);
void FUN_141bb5c10(Obj* self) { self->m_value = &DAT_142e168e8; FUN_141ba3b50(self); }
}   // namespace f4m_141bb5c10

// @f4 0x141bb5e30
namespace f4m_141bb5e30 {
class NiPointLight;

NiPointLight* FUN_141bb5e30(NiPointLight* self)
{
    return self;
}
}   // namespace f4m_141bb5e30

// @f4 0x141bb5e40
namespace f4m_141bb5e40 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141bb5e40(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141bb5e40

// @f4 0x141bb5e50
namespace f4m_141bb5e50 {
extern void* DAT_1458d0800;

void FUN_14010d0b0(void* self, void* target, uint32_t key);

// Forwards the key and the target pointer to FUN_14010d0b0 when the target is set.
bool FUN_141bb5e50(uint32_t* key, void** target) {
    if (*target) {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, *target, *key);
    }
    return false;
}
}   // namespace f4m_141bb5e50

// @f4 0x141bb5ee0
namespace f4m_141bb5ee0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141bb5ee0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141bb5ee0

// @f4 0x141bb5f00
namespace f4m_141bb5f00 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141bb5f00(void* item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141bb5f00

// @f4 0x141bb5f30
namespace f4m_141bb5f30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e168e8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141ba3b50(Object*, int);

void* FUN_141bb5f30(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e168e8;
    FUN_141ba3b50(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bb5f30

// @f4 0x141bb5f90
namespace f4m_141bb5f90 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a148;

class NiLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLight::GetRTTI() const
{
    return &DAT_145c0a148;
}
}   // namespace f4m_141bb5f90
