// src/f4staging/f4blk_141af0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141af5010
namespace f4m_141af5010 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141af5090(ConstructedObject* object);

extern const char DAT_142e09c30;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141af5010(ConstructedObject* object)
{
    FUN_141af5090(object);
    object->vtable = &DAT_142e09c30;
    return object;
}
}   // namespace f4m_141af5010

// @f4 0x141af5040
namespace f4m_141af5040 {
// src: REASONED copies the observed fields in order.
void CopyDword0To8And4ToCAnd8To10(uint32_t* dest, const uint32_t* src) {
    dest[2] = src[0];
    dest[3] = src[1];
    dest[4] = src[2];
}
}   // namespace f4m_141af5040

// @f4 0x141af5060
namespace f4m_141af5060 {
// A three-component audio vector, stored as 32-bit components.
struct AudioVec3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

// The state a null audio listener keeps for one emitter.
struct NullListenerState {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t posX;
    uint32_t posY;
    uint32_t posZ;
    uint32_t dirX;
    uint32_t dirY;
    uint32_t dirZ;
};

void FUN_141af5060(NullListenerState* self, const AudioVec3* position, const AudioVec3* direction)
{
    self->dirX = direction->x;
    self->dirY = direction->y;
    self->dirZ = direction->z;
    self->posX = position->x;
    self->posY = position->y;
    self->posZ = position->z;
}
}   // namespace f4m_141af5060

// @f4 0x141af5090
namespace f4m_141af5090 {
extern float DAT_1438487a0;
extern float DAT_1438487a4;
extern float DAT_1438487a8;
extern float DAT_1438487c0;
extern float DAT_1438487c4;
extern float DAT_1438487c8;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener();
    virtual ~BSAudioListener();

    Field<float> unk08;   // 08
    Field<float> unk0c;   // 0c
    Field<float> unk10;   // 10
    Field<float> unk14;   // 14
    Field<float> unk18;   // 18
    Field<float> unk1c;   // 1c
    Field<float> unk20;   // 20
    Field<float> unk24;   // 24
    Field<float> unk28;   // 28
    Field<float> unk2c;   // 2c
    Field<float> unk30;   // 30
    Field<float> unk34;   // 34
    Field<uint64_t> unk38;   // 38
    Field<uint32_t> unk40;   // 40
};

BSAudioListener::BSAudioListener() : unk08(DAT_145c08da0), unk0c(DAT_145c08da4), unk10(DAT_145c08da8), unk14(DAT_1438487a0), unk18(DAT_1438487a4), unk1c(DAT_1438487a8), unk20(DAT_1438487c0), unk24(DAT_1438487c4), unk28(DAT_1438487c8), unk2c(DAT_145c08da0), unk30(DAT_145c08da4), unk34(DAT_145c08da8), unk38(0), unk40(0)
{
}
}   // namespace f4m_141af5090

// @f4 0x141af5150
namespace f4m_141af5150 {
// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener() {}
    virtual ~BSAudioListener();

    void FUN_141af5150();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSAudioListener::FUN_141af5150()
{
    this->BSAudioListener::BSAudioListener();
}
}   // namespace f4m_141af5150

// @f4 0x141af5160
namespace f4m_141af5160 {
// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener() {}
    virtual ~BSAudioListener();

    void FUN_141af5160();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSAudioListener::FUN_141af5160()
{
    this->BSAudioListener::BSAudioListener();
}
}   // namespace f4m_141af5160

// @f4 0x141af5170
namespace f4m_141af5170 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (slot 0 of BSAudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioListener* object, unsigned int flags)
{
    object->BSAudioListener::~BSAudioListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af5170

// @f4 0x141af51c0
namespace f4m_141af51c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (.?AVBSNullImplAudioListener@@)
class BSNullImplAudioListener : public BSAudioListener {
public:
    virtual ~BSNullImplAudioListener() {}
};

// src: RTTI (slot 0 of BSNullImplAudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSNullImplAudioListener* object, unsigned int flags)
{
    object->BSNullImplAudioListener::~BSNullImplAudioListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af51c0

// @f4 0x141af5210
namespace f4m_141af5210 {
// BSGameSound::BSGameSound()
void FUN_141aef0a0(void* sound);

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& src) : x(src.x), y(src.y), z(src.z) {}

    float x;
    float y;
    float z;
};

// Origin point the null sound reports as its position.
extern const NiPoint3 DAT_145c08da0;

// The real constructor (called below) installs BSGameSound's own vtable.
class __declspec(novtable) BSGameSound
{
public:
    BSGameSound() { FUN_141aef0a0(this); }
    virtual ~BSGameSound();

    uint8_t unk08[0xC8 - 0x08];
};

// src: RTTI (BSNullImplGameSound vtable)
class BSNullImplGameSound : public BSGameSound
{
public:
    BSNullImplGameSound();
    virtual ~BSNullImplGameSound();

    NiPoint3 position;  // C8
};

BSNullImplGameSound::BSNullImplGameSound() :
    position(DAT_145c08da0)
{
}
}   // namespace f4m_141af5210

// @f4 0x141af5270
namespace f4m_141af5270 {
extern void FUN_141aeeaf0(void* context, bool flag);
void FUN_141af5270(void* context)
{
    FUN_141aeeaf0(context, true);
}
}   // namespace f4m_141af5270

// @f4 0x141af5280
namespace f4m_141af5280 {
extern void FUN_141aeeaf0(void* context, bool flag);
void FUN_141af5280(void* context)
{
    FUN_141aeeaf0(context, true);
}
}   // namespace f4m_141af5280

// @f4 0x141af5290
namespace f4m_141af5290 {
class BSNullImplGameSound;

bool FUN_141af5290(const BSNullImplGameSound*)
{
    return true;
}
}   // namespace f4m_141af5290

// @f4 0x141af52a0
namespace f4m_141af52a0 {
class BSNullImplGameSound;

bool FUN_141af52a0(const BSNullImplGameSound*)
{
    return true;
}
}   // namespace f4m_141af52a0

// @f4 0x141af52b0
namespace f4m_141af52b0 {
extern void FUN_141aeeaf0(void* context, bool flag);
void FUN_141af52b0(void* context)
{
    FUN_141aeeaf0(context, true);
}
}   // namespace f4m_141af52b0

// @f4 0x141af52c0
namespace f4m_141af52c0 {
struct Record_141af52c0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90;
    unsigned int flags;
};

// src: reasoned - sets flag bit four and reports success.
bool SetFourthFlagAndSucceed(Record_141af52c0* record)
{
    record->flags |= 0x10;
    return true;
}
}   // namespace f4m_141af52c0

// @f4 0x141af52d0
namespace f4m_141af52d0 {
class BSNullImplGameSound;

void FUN_141af52d0(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af52d0

// @f4 0x141af52e0
namespace f4m_141af52e0 {
uint64_t FUN_141aef570();

uint8_t FUN_141af52e0(uint64_t arg1)
{
    FUN_141aef570();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x94);
    if (!((value2 & (1u << 11)) != 0)) {
        if (!((value2 & (1u << 13)) != 0)) {
            if (!((value2 & (1u << 12)) != 0)) {
                *reinterpret_cast<uint32_t*>(arg1 + 0x98) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x98) & 0xffffff7fu);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_141af52e0

// @f4 0x141af5330
namespace f4m_141af5330 {
class BSNullImplGameSound;

void FUN_141af5330(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5330

// @f4 0x141af5340
namespace f4m_141af5340 {
class BSNullImplGameSound;

void FUN_141af5340(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5340

// @f4 0x141af5350
namespace f4m_141af5350 {
class BSNullImplGameSound;

void FUN_141af5350(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5350

// @f4 0x141af5360
namespace f4m_141af5360 {
class BSNullImplGameSound;

bool FUN_141af5360(const BSNullImplGameSound*)
{
    return false;
}
}   // namespace f4m_141af5360

// @f4 0x141af5370
namespace f4m_141af5370 {
class BSNullImplGameSound;

int FUN_141af5370(const BSNullImplGameSound*)
{
    return 0;
}
}   // namespace f4m_141af5370

// @f4 0x141af5380
namespace f4m_141af5380 {
struct Cls_141af5380 {
    uint8_t unk00[0x98];
    uint32_t flags;
};

extern "C" void FUN_141af5380(Cls_141af5380* self)
{
    uint32_t v = self->flags;
    v = v | 0x80U;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v = v & ~0x200U;
    self->flags = v;
}
}   // namespace f4m_141af5380

// @f4 0x141af53a0
namespace f4m_141af53a0 {
struct StateBits_141af53a0
{
    char reserved[0x98];
    unsigned int bits0to6 : 7;
    unsigned int bit7 : 1;
    unsigned int bit8 : 1;
    unsigned int bit9 : 1;
};

// src: reasoned name (bit 7 = 0, bit 9 = 1 in the flags dword at +0x98)
void ClearFlag7SetFlag9_141af53a0(StateBits_141af53a0* state)
{
    state->bit9 = 1;
    state->bit7 = 0;
}
}   // namespace f4m_141af53a0

// @f4 0x141af53c0
namespace f4m_141af53c0 {
// An object whose 32-bit flag word sits at +0x98 (the fields before it are not known here).
struct FlagHolder_141af53c0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	unsigned int m_flags;  // 98

	void FUN_141af53c0();
};

// Clears flag bits 7 and 9.
void FlagHolder_141af53c0::FUN_141af53c0()
{
	m_flags &= ~0x280u;
}
}   // namespace f4m_141af53c0

// @f4 0x141af53e0
namespace f4m_141af53e0 {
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
};


void FUN_141af53e0(Object* apArg1)
{
    apArg1->vf18();
}
}   // namespace f4m_141af53e0

// @f4 0x141af53f0
namespace f4m_141af53f0 {
class Voice_141af53f0 {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20(bool flag);
};

// src: reasoned; vtable slot 20 with true. Name unknown.
void FUN_141af53f0(Voice_141af53f0* voice)
{
    voice->Slot20(true);
}
}   // namespace f4m_141af53f0

// @f4 0x141af5410
namespace f4m_141af5410 {
class BSNullImplGameSound;

void FUN_141af5410(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5410

// @f4 0x141af5420
namespace f4m_141af5420 {
class BSNullImplGameSound;

void FUN_141af5420(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5420

// @f4 0x141af5430
namespace f4m_141af5430 {
class BSNullImplGameSound;

void FUN_141af5430(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5430

// @f4 0x141af5440
namespace f4m_141af5440 {
class BSNullImplGameSound;

void FUN_141af5440(BSNullImplGameSound*)
{
}
}   // namespace f4m_141af5440

// @f4 0x141af5450
namespace f4m_141af5450 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToC8And4ToCCAnd8ToD0(uint32_t* dest, const uint32_t* src) {
    dest[50] = src[0];
    dest[51] = src[1];
    dest[52] = src[2];
}
}   // namespace f4m_141af5450

// @f4 0x141af5480
namespace f4m_141af5480 {
// src: REASONED copies the observed fields in order.
void CopyDwordC8To0AndCCTo4AndD0To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[50];
    dest[1] = src[51];
    dest[2] = src[52];
}
}   // namespace f4m_141af5480

// @f4 0x141af54a0
namespace f4m_141af54a0 {
void FUN_141aef1a0();

void FUN_141af54a0(void)
{
    FUN_141aef1a0();
    return;
}
}   // namespace f4m_141af54a0

// @f4 0x141af54b0
namespace f4m_141af54b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141aef1a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141af54b0(void* apArg1, int apArg2)
{
    FUN_141aef1a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141af54b0

// @f4 0x141af5580
namespace f4m_141af5580 {
extern "C" void FUN_141af5090(void* self);
extern "C" void* DAT_142e09d60;

struct BSXAudio2AudioListener_141af5580 {
    void* vtable;
    uint64_t unk08[8];
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
};

extern "C" BSXAudio2AudioListener_141af5580* FUN_141af5580(BSXAudio2AudioListener_141af5580* self)
{
    FUN_141af5090(self);
    self->vtable = &DAT_142e09d60;
    self->unk48 = 0x3F800000ULL;
    self->unk78 = 0;
    self->unk60 = 0;
    self->unk68 = 0;
    self->unk50 = 0;
    self->unk58 = 0x3F800000ULL;
    return self;
}
}   // namespace f4m_141af5580

// @f4 0x141af56e0
namespace f4m_141af56e0 {
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	char pad2c[0x1c];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



void FUN_141af56e0(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apThis->u14 = apArg1->u0;
	apThis->u18 = apArg1->u4;
	apThis->u1c = apArg1->u8;
	apThis->u20 = apArg2->u0;
	apThis->u24 = apArg2->u4;
	apThis->u28 = apArg2->u8;
	apThis->u48 = apArg1->u0;
	apThis->u4c = apArg1->u8;
	apThis->u50 = apArg1->u4;
	apThis->u54 = apArg2->u0;
	apThis->u58 = apArg2->u8;
	unsigned int v0 = apArg2->u4;
	apThis->u5c = v0;
}
}   // namespace f4m_141af56e0

// @f4 0x141af5730
namespace f4m_141af5730 {
// src: reasoned; three floats
struct Point_141af5730 {
    float x;
    float y;
    float z;
};

// src: reasoned; sets the three coordinates and returns the point. Name unknown.
Point_141af5730* FUN_141af5730(Point_141af5730* point, float x, float y, float z)
{
    point->x = x;
    point->y = y;
    point->z = z;
    return point;
}
}   // namespace f4m_141af5730

// @f4 0x141af5750
namespace f4m_141af5750 {
struct Vector3 { float x,y,z; Vector3& FUN_141af5750(const Vector3& other); };
Vector3& Vector3::FUN_141af5750(const Vector3& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
}   // namespace f4m_141af5750

// @f4 0x141af5780
namespace f4m_141af5780 {
struct Point3 { float x,y,z; Point3& FUN_141af5780(float divisor); };
// Scales each component by the reciprocal divisor.
Point3& Point3::FUN_141af5780(float divisor) { float reciprocal=1.0f/divisor; x*=reciprocal; y*=reciprocal; z*=reciprocal; return *this; }
}   // namespace f4m_141af5780

// @f4 0x141af57c0
namespace f4m_141af57c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (.?AVBSXAudio2AudioListener@@)
class BSXAudio2AudioListener : public BSAudioListener {
public:
    virtual ~BSXAudio2AudioListener() {}
};

// src: RTTI (slot 0 of BSXAudio2AudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSXAudio2AudioListener* object, unsigned int flags)
{
    object->BSXAudio2AudioListener::~BSXAudio2AudioListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af57c0

// @f4 0x141af5ab0
namespace f4m_141af5ab0 {
extern long DAT_145b0d6d8;
extern long DAT_145b0d6dc;
extern uint8_t DAT_143842d88[];

void FUN_1400244d0(long*, int);
void FUN_141af8250(uint8_t*, uint8_t*, bool);

void FUN_141af5ab0()
{
    FUN_1400244d0(&DAT_145b0d6d8, 0);
    uint8_t storage[8];
    FUN_141af8250(DAT_143842d88, storage, true);
    long count = DAT_145b0d6dc;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145b0d6d8 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145b0d6dc, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_145b0d6dc);
    }
}
}   // namespace f4m_141af5ab0

// @f4 0x141af5da0
namespace f4m_141af5da0 {
struct Obj {
    char m_pad[0xc8];
    int m_value;
};

int FUN_141af5da0(Obj* self) { return self->m_value; }
}   // namespace f4m_141af5da0

// @f4 0x141af5db0
namespace f4m_141af5db0 {
// src: Windows SDK (WAVEFORMATEX followed by the XMA2 fields of XMA2WAVEFORMATEX), reproduced for this file
struct AudioFormat {
    uint16_t formatTag;           // 00
    uint16_t channels;            // 02
    uint32_t samplesPerSec;       // 04
    uint32_t avgBytesPerSec;      // 08
    uint16_t blockAlign;          // 0C
    uint16_t bitsPerSample;       // 0E
    uint16_t extraSize;           // 10
    uint16_t streamCount;         // 12
    uint32_t channelMask;         // 14
    uint32_t samplesEncoded;      // 18
};

// src: RTTI (.?AVBSXAudio2DataSrc@@); fields from this function
class BSXAudio2DataSrc {
public:
    virtual ~BSXAudio2DataSrc();

    void* unk08;
    void* unk10;
    void* unk18;
    AudioFormat format;           // 20
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5C;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6C;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t dataSize;            // 7C
    uint32_t unk80;
    uint32_t packetCount;         // 84
    uint32_t unk88;
    uint32_t unk8C;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9C;
    uint32_t unkA0;
    uint32_t unkA4;
    uint32_t unkA8;
    uint32_t unkAC;
    uint32_t unkB0;
    uint32_t unkB4;
    uint32_t unkB8;
    uint32_t unkBC;
    uint32_t* packetCumulativeBytes;  // C0
};

// src: RTTI (slot 2 of BSXAudio2DataSrc's vtable) and a reasoned name. The sound's length in milliseconds: its sample
// count (from the PCM data size, the last xWMA packet's cumulative byte count, or the XMA2 header) over the sample rate.
uint32_t GetDurationMS(BSXAudio2DataSrc* source)
{
    uint32_t samples = 0;
    switch (source->format.formatTag) {
    case 0x0001:  // WAVE_FORMAT_PCM
        samples = source->dataSize / source->format.blockAlign;
        break;
    case 0x0161:  // WAVE_FORMAT_WMAUDIO2
        samples = (source->packetCumulativeBytes[source->packetCount - 1] * 8) /
                  (source->format.bitsPerSample * source->format.channels);
        break;
    case 0x0166:  // WAVE_FORMAT_XMA2
        samples = source->format.samplesEncoded;
        break;
    }
    return (uint32_t)(1000.0f / (float)source->format.samplesPerSec * (float)samples);
}
}   // namespace f4m_141af5db0

// @f4 0x141af5e40
namespace f4m_141af5e40 {
extern "C" unsigned int FUN_141af6d40(void*);
extern const float DAT_142c54438;

struct BSXAudio2DataSrc
{
    char pad00[0x20];
    unsigned short type;
    unsigned short f22;
    int f24;
    char pad28[4];
    unsigned short f2c;
    unsigned short f2e;
    char pad30[8];
    int f38;
    char pad3c[0x0c];
    int f48;
    int f4c;
    char pad50[0x2c];
    int f7c;
    char pad80[4];
    int f84;
    char pad88[4];
    int f8c;
    int flags;
    char pad94[0x2c];
    int* table;
};

extern "C" unsigned int FUN_141af5e40(BSXAudio2DataSrc* self)
{
    unsigned short t = self->type;
    int total = 0;
    switch (t)
    {
    case 1:
    {
        unsigned char low = (unsigned char)((unsigned int)self->flags >> 3);
        if ((low & 1) != 0)
            total = self->f8c;
        else
            total = (int)FUN_141af6d40(self);
        break;
    }
    case 0x166:
        total = self->f4c + self->f48;
        break;
    }
    unsigned int result = 0;
    if (total)
    {
        switch (t)
        {
        case 1:
            result = (unsigned int)self->f7c / self->f2c;
            break;
        case 0x161:
        {
            unsigned int idx = (unsigned int)self->f84 - 1;
            unsigned int* arr = (unsigned int*)self->table;
            unsigned int r8 = self->f2e;
            unsigned int v = arr[idx] << 3;
            unsigned int c = self->f22;
            result = v / (r8 * c);
            break;
        }
        case 0x166:
            result = (unsigned int)self->f38;
            break;
        }
        if ((unsigned int)total != result)
        {
            float f = (float)(unsigned __int64)(unsigned int)self->f24;
            float t = (float)(unsigned __int64)(unsigned int)total;
            float k = DAT_142c54438 / f;
            result = (unsigned int)(k * t) + 1;
        }
        else
            result = 0;
    }
    return result;
}
}   // namespace f4m_141af5e40
