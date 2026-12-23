// src/f4staging/f4blk_141c70000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141c780d0
namespace f4m_141c780d0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned char u4c;
	unsigned char u4d;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned char u4c;
	unsigned char u4d;
};

void FUN_141c64e00();

void FUN_141c780d0(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u4d = (unsigned char)apThis->u4d;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u4c = (unsigned char)apThis->u4c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	unsigned int v0 = apThis->u48;
	apArg1->u48 = v0;
}
}   // namespace f4m_141c780d0

// @f4 0x141c78130
namespace f4m_141c78130 {
struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual size_t Read(void* buffer, size_t byteCount);

    size_t bytesRead;
};

struct NiStream {
    uint8_t padding_0[0x200];
    uint32_t nifVersion;
    uint8_t padding_204[0x194];
    NiBinaryStream* binaryStream;

    void ReadBytes(void* buffer, size_t byteCount) {
        NiBinaryStream* source = binaryStream;
        source->bytesRead += source->Read(buffer, byteCount);
    }
};

struct NiPSysRotationModifier;

void FUN_141c64e40(NiPSysRotationModifier* modifier, NiStream* stream);
void FUN_141b8f960(void* axis, NiStream* stream);

struct NiPSysRotationModifier {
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
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void LoadBinary(NiStream* stream);

    uint8_t base_8[0x28];
    float initialRotSpeed;
    float initialRotSpeedVar;
    float initialRotAngle;
    float initialRotAngleVar;
    float initialAxis[3];
    bool randomRotSpeedSign;
    bool randomInitialAxis;
};

// src: RTTI (NiPSysRotationModifier, virtual function slot 27); field names from the New Vegas twin; the method name is reasoned from what the slot does (it reads the object from a stream)
void NiPSysRotationModifier::LoadBinary(NiStream* stream)
{
    FUN_141c64e40(this, stream);
    stream->ReadBytes(&initialRotSpeed, 4);
    if (stream->nifVersion >= 0x14000002) {
        stream->ReadBytes(&initialRotSpeedVar, 4);
        stream->ReadBytes(&initialRotAngle, 4);
        stream->ReadBytes(&initialRotAngleVar, 4);
        uint8_t flag;
        stream->ReadBytes(&flag, 1);
        randomInitialAxis = flag != 0;
    }
    uint8_t signFlag;
    stream->ReadBytes(&signFlag, 1);
    randomRotSpeedSign = signFlag != 0;
    FUN_141b8f960(initialAxis, stream);
}
}   // namespace f4m_141c78130

// @f4 0x141c78250
namespace f4m_141c78250 {
void FUN_141c64ee0();

void FUN_141c78250(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_141c78250

// @f4 0x141c78260
namespace f4m_141c78260 {
void FUN_141c64f10();

void FUN_141c78260(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141c78260

// @f4 0x141c78270
namespace f4m_141c78270 {
class Stream_141c7fd90;

// Byte sink the stream writes to: slot 6 writes a block, position at 0x08.
class StreamWriter_141c78270 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t unk30(const void* buffer, uint32_t size);

    uint64_t field08;
};

class Stream_141c78270 {
public:
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398;
    StreamWriter_141c78270* writer;
};

static inline void WriteBytes_141c78270(Stream_141c78270* stream, const void* buffer, uint32_t size)
{
    StreamWriter_141c78270* writer = stream->writer;
    writer->field08 += writer->unk30(buffer, size);
}

static inline void WriteByte_141c78270(Stream_141c78270* stream, uint8_t value)
{
    WriteBytes_141c78270(stream, &value, 1);
}

struct Record_141c7fd90;

struct Object_141c78270 {
    uint8_t field00[0x30];
    uint32_t field30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint64_t unk40;
    uint8_t unk48[4];
    uint8_t unk4c;
    uint8_t unk4d;
};

void FUN_141c64f60(Object_141c78270* self, Stream_141c78270* stream);
void FUN_141b8f9f0(Record_141c7fd90*,Stream_141c7fd90*);

void FUN_141c78270(Object_141c78270* self, Stream_141c78270* stream)
{
    FUN_141c64f60(self, stream);
    WriteBytes_141c78270(stream, &self->field30, 4);
    WriteBytes_141c78270(stream, &self->unk34, 4);
    WriteBytes_141c78270(stream, &self->unk38, 4);
    WriteBytes_141c78270(stream, &self->unk3c, 4);
    WriteByte_141c78270(stream, self->unk4d);
    WriteByte_141c78270(stream, self->unk4c);
    FUN_141b8f9f0((Record_141c7fd90*)&self->unk40, (Stream_141c7fd90*)stream);
}
}   // namespace f4m_141c78270

// @f4 0x141c78b60
namespace f4m_141c78b60 {
// src: modding community (Gamebryo NiPSysData: the active particle count and the per-particle rotation speeds)
struct NiPSysData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;     // 14
    uint16_t unk16;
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
    float* rotationSpeeds;    // 98
};

// src: modding community (NiParticleSystem: its particle data at +0x160)
struct NiParticleSystem {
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
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    NiPSysData* data;         // 160
};

// src: modding community (NiStream: the version of the file being read at +0x200)
struct NiStream {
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
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    uint32_t fileVersion;     // 200
};

// src: RTTI (.?AVNiPSysRotationModifier@@); fields from this function, names from the modding community (Gamebryo)
class NiPSysRotationModifier {
public:
    virtual ~NiPSysRotationModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    NiParticleSystem* target;      // 20
    void* unk28;
    float initialRotationSpeed;    // 30
};

void FUN_141b94e70(NiPSysRotationModifier* modifier, NiStream& stream);  // the base PostLinkObject

// src: modding community (NiObject::PostLinkObject, slot 33, overridden by NiPSysRotationModifier) and RTTI. Files
// older than 20.0.0.2 have no per-particle rotation speeds, so every particle gets the initial speed.
void PostLinkObject(NiPSysRotationModifier* modifier, NiStream& stream)
{
    FUN_141b94e70(modifier, stream);
    if (stream.fileVersion < 0x14000002) {
        float* speeds = modifier->target->data->rotationSpeeds;
        if (speeds) {
            for (uint16_t i = 0; i < modifier->target->data->activeCount; ++i) {
                speeds[i] = modifier->initialRotationSpeed;
            }
        }
    }
}
}   // namespace f4m_141c78b60

// @f4 0x141c78bd0
namespace f4m_141c78bd0 {
// src: PC_PDB_2019 0x141c78bd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiPSysModifier
{
protected:
    NiPSysModifier();
    virtual ~NiPSysModifier();
    uint8_t pad08[0x28];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 DAT_1438487a0;

class NiPSysRotationModifier : public NiPSysModifier
{
public:
protected:
    NiPSysRotationModifier();

public:
    float m_fInitialRotSpeed;   // 30
    float m_fInitialRotSpeedVar;   // 34
    float m_fInitialRotAngle;   // 38
    float m_fInitialRotAngleVar;   // 3C
    NiPoint3 m_kInitialAxis;   // 40 NiPoint3
    bool m_bRandomInitialAxis;   // 4C
    bool m_bRandomRotSpeedSign;   // 4D
};

NiPSysRotationModifier::NiPSysRotationModifier()
    : NiPSysModifier(), m_fInitialRotSpeed(0.0f), m_fInitialRotSpeedVar(0.0f), m_fInitialRotAngle(0.0f), m_fInitialRotAngleVar(0.0f), m_kInitialAxis(DAT_1438487a0), m_bRandomInitialAxis(true), m_bRandomRotSpeedSign(false)
{
}
}   // namespace f4m_141c78bd0

// @f4 0x141c78c30
namespace f4m_141c78c30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c78420();

void FUN_141c78c30(void)
{
    FUN_141c78420();
    return;
}
}   // namespace f4m_141c78c30

// @f4 0x141c78c50
namespace f4m_141c78c50 {
extern "C" void FUN_141c65250(void *obj);
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct ObjStub
{
    // src: reasoned name - runs the base teardown, then returns the block to the pool when the flag asks for it.
    void *DestroyAndRelease(unsigned int mode);
};

void *ObjStub::DestroyAndRelease(unsigned int mode)
{
    FUN_141c65250(this);

    if (mode & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_141c78c50

// @f4 0x141c78cc0
namespace f4m_141c78cc0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c2b8;

class NiPSysRotationModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysRotationModifier::GetRTTI() const
{
    return &DAT_145c0c2b8;
}
}   // namespace f4m_141c78cc0

// @f4 0x141c78df0
namespace f4m_141c78df0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned short u30;
	char pad32[0x2];
	unsigned int u34;
	unsigned short u38;
	unsigned short u3a;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct Arg1
{
	char pad00[0x30];
	unsigned short u30;
	char pad32[0x2];
	unsigned int u34;
	unsigned short u38;
	unsigned short u3a;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

void FUN_141c64e00();

void FUN_141c78df0(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	apArg1->u30 = (unsigned short)apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = (unsigned short)apThis->u38;
	apArg1->u3a = (unsigned short)apThis->u3a;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	unsigned int v0 = apThis->u48;
	apArg1->u48 = v0;
}
}   // namespace f4m_141c78df0

// @f4 0x141c78e50
namespace f4m_141c78e50 {
// NiPSysSpawnModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, then the spawn generations, percentage, counts, speed and life values.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct NiPSysSpawnModifier
{
	char pad00[0x30];
	uint16_t numSpawnGenerations;  // +0x30
	char pad32[2];
	float percentageSpawned;       // +0x34
	uint16_t minNumToSpawn;        // +0x38
	uint16_t maxNumToSpawn;        // +0x3A
	float spawnSpeedChaos;         // +0x3C
	float spawnDirChaos;           // +0x40
	float lifeSpan;                // +0x44
	float lifeSpanVar;             // +0x48
};

void FUN_141c64e40(NiPSysSpawnModifier* self, NiStream* stream);

void FUN_141c78e50(NiPSysSpawnModifier* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	StreamRead(stream, &self->numSpawnGenerations, 2);
	StreamRead(stream, &self->percentageSpawned, 4);
	StreamRead(stream, &self->minNumToSpawn, 2);
	StreamRead(stream, &self->maxNumToSpawn, 2);
	StreamRead(stream, &self->spawnSpeedChaos, 4);
	StreamRead(stream, &self->spawnDirChaos, 4);
	StreamRead(stream, &self->lifeSpan, 4);
	StreamRead(stream, &self->lifeSpanVar, 4);
}
}   // namespace f4m_141c78e50

// @f4 0x141c78f70
namespace f4m_141c78f70 {
void FUN_141c64ee0();

void FUN_141c78f70(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_141c78f70

// @f4 0x141c78f80
namespace f4m_141c78f80 {
void FUN_141c64f10();

void FUN_141c78f80(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141c78f80

// @f4 0x141c78f90
namespace f4m_141c78f90 {
uint64_t FUN_141c64f60();
class DispatchInterface141c78f90_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_c7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_e5 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_103 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c78f90(uint64_t arg1, uint64_t arg2)
{
    FUN_141c64f60();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c78f90_31*>(value2)->Invoke(arg1 + 0x30, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c78f90_4f*>(value6)->Invoke(arg1 + 0x34, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c78f90_6d*>(value10)->Invoke(arg1 + 0x38, 2);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c78f90_8b*>(value14)->Invoke(arg1 + 0x3a, 2);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c78f90_a9*>(value18)->Invoke(arg1 + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141c78f90_c7*>(value22)->Invoke(arg1 + 0x40, 4);
    *reinterpret_cast<uint64_t*>(value22 + 0x8) = (*reinterpret_cast<const uint64_t*>(value22 + 0x8) + callResult7);
    const uint64_t value26 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface141c78f90_e5*>(value26)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value26 + 0x8) = (*reinterpret_cast<const uint64_t*>(value26 + 0x8) + callResult8);
    const uint64_t value30 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult9 = reinterpret_cast<DispatchInterface141c78f90_103*>(value30)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value30 + 0x8) = (*reinterpret_cast<const uint64_t*>(value30 + 0x8) + callResult9);
    return callResult9;
}
}   // namespace f4m_141c78f90
