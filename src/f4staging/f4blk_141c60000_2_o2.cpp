// src/f4staging/f4blk_141c60000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141c62270
namespace f4m_141c62270 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x78];
	unsigned int u78;
	unsigned int u7c;
};

struct Arg1
{
	char pad00[0x78];
	unsigned int u78;
	unsigned int u7c;
};

void FUN_141c7f600();

void FUN_141c62270(Object* apThis, Arg1* apArg1)
{
	FUN_141c7f600();
	apArg1->u78 = apThis->u78;
	unsigned int v0 = apThis->u7c;
	apArg1->u7c = v0;
}
}   // namespace f4m_141c62270

// @f4 0x141c622b0
namespace f4m_141c622b0 {
// NiPSysCylinderEmitter::LoadBinary (vtable slot 27): loads the base volume
// emitter data, then the radius and height.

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
struct NiPSysCylinderEmitter
{
	char pad00[0x78];
	float radius;  // +0x78
	float height;  // +0x7C
};

void FUN_141c7f610(NiPSysCylinderEmitter* self, NiStream* stream);

void FUN_141c622b0(NiPSysCylinderEmitter* self, NiStream* stream)
{
	FUN_141c7f610(self, stream);
	StreamRead(stream, &self->radius, 4);
	StreamRead(stream, &self->height, 4);
}
}   // namespace f4m_141c622b0

// @f4 0x141c62320
namespace f4m_141c62320 {
void FUN_141c7f640();

void FUN_141c62320(void)
{
    FUN_141c7f640();
    return;
}
}   // namespace f4m_141c62320

// @f4 0x141c62330
namespace f4m_141c62330 {
void FUN_141c7f680();

void FUN_141c62330(void)
{
    FUN_141c7f680();
    return;
}
}   // namespace f4m_141c62330

// @f4 0x141c62340
namespace f4m_141c62340 {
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

// src: RTTI (.?AVNiPSysCylinderEmitter@@); the two fields this function streams
struct NiPSysCylinderEmitterView {
    void* vtable;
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
    uint32_t value78;  // 78
    uint32_t value7C;  // 7C
};

void FUN_141c7f690(NiPSysCylinderEmitterView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPSysCylinderEmitter) and RTTI. Streams the base part, then
// the fields at +0x78 and +0x7C.
void SaveBinary(NiPSysCylinderEmitterView* object, PairStream& stream)
{
    FUN_141c7f690(object, stream);
    PairSaveBinary(stream, object->value78);
    PairSaveBinary(stream, object->value7C);
}
}   // namespace f4m_141c62340

// @f4 0x141c624b0
namespace f4m_141c624b0 {
class NiAVObject;

struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

extern uint8_t DAT_142e26f38[];

void FUN_141c7f840(void* object, char const* pcName, NiAVObject* pkEmitterObj,
    float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
    float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
    float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);

class NiPSysCylinderEmitter
{
public:
    NiPSysCylinderEmitter(char const* pcName, NiAVObject* pkEmitterObj, float fEmitterRadius,
        float fEmitterHeight, float fSpeed, float fSpeedVar, float fDeclination,
        float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar,
        NiColorA kInitialColor, float fInitialRadius, float fLifeSpan,
        float fLifeSpanVar, float fRadiusVar);

    uint8_t base[0x78];
    float m_fEmitterRadius;
    float m_fEmitterHeight;
};

// src: PC_PDB_2019 0x141c624b0
NiPSysCylinderEmitter::NiPSysCylinderEmitter(char const* pcName, NiAVObject* pkEmitterObj,
    float fEmitterRadius, float fEmitterHeight, float fSpeed, float fSpeedVar,
    float fDeclination, float fDeclinationVar, float fPlanarAngle,
    float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius,
    float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
{
    FUN_141c7f840(this, pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination,
        fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor,
        fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar);
    *(void**)this = DAT_142e26f38;
    m_fEmitterRadius = fEmitterRadius;
    m_fEmitterHeight = fEmitterHeight;
}
}   // namespace f4m_141c624b0

// @f4 0x141c625b0
namespace f4m_141c625b0 {
void FUN_141c7f730();

void FUN_141c625b0(void)
{
    FUN_141c7f730();
    return;
}
}   // namespace f4m_141c625b0

// @f4 0x141c625c0
namespace f4m_141c625c0 {
// The base class constructor.  src: traced callee
extern "C" void FUN_141c7f930(void* self);

// The derived class vtable.  src: RTTI (??_7NiPSysCylinderEmitter@@6B@)
extern "C" char DAT_142e26f38[];

// The emitter's two radius/height values.  src: reasoned name
struct CylinderShape {
    float m_fRadius;   // +0x00
    float m_fHeight;   // +0x04
};

// A cylinder particle-system emitter.  src: RTTI (NiPSysCylinderEmitter)
struct NiPSysCylinderEmitter {
    void* m_pVtable;          // +0x00
    uint8_t m_pad08[0x70];
    CylinderShape m_kShape78; // +0x78
};

// Constructs the cylinder emitter.  src: RTTI (NiPSysCylinderEmitter)
NiPSysCylinderEmitter* FUN_141c625c0(NiPSysCylinderEmitter* self)
{
    FUN_141c7f930(self);

    self->m_pVtable = DAT_142e26f38;
    self->m_kShape78.m_fRadius = 0.0f;
    self->m_kShape78.m_fHeight = 0.0f;

    return self;
}
}   // namespace f4m_141c625c0

// @f4 0x141c627f0
namespace f4m_141c627f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c62400();

void FUN_141c627f0(void)
{
    FUN_141c62400();
    return;
}
}   // namespace f4m_141c627f0

// @f4 0x141c62820
namespace f4m_141c62820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c62820(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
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
}   // namespace f4m_141c62820

// @f4 0x141c62880
namespace f4m_141c62880 {
struct NiRTTI;
extern const NiRTTI DAT_145c0be30;

class NiPSysCylinderEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysCylinderEmitter::GetRTTI() const
{
    return &DAT_145c0be30;
}
}   // namespace f4m_141c62880

// @f4 0x141c62890
namespace f4m_141c62890 {
float FUN_141c62890()
{
    return 1.0f;
}
}   // namespace f4m_141c62890

// @f4 0x141c628a0
namespace f4m_141c628a0 {
float FUN_141c628a0()
{
    return 1.0f;
}
}   // namespace f4m_141c628a0

// @f4 0x141c628b0
namespace f4m_141c628b0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    void* unk70;
};

void FUN_141c628b0(C* self, void* value)
{
    self->unk70 = value;
}
}   // namespace f4m_141c628b0

// @f4 0x141c629b0
namespace f4m_141c629b0 {
void FUN_141c571a0();

void FUN_141c629b0(void)
{
    FUN_141c571a0();
    return;
}
}   // namespace f4m_141c629b0

// @f4 0x141c629c0
namespace f4m_141c629c0 {
void FUN_141c57220();

void FUN_141c629c0(void)
{
    FUN_141c57220();
    return;
}
}   // namespace f4m_141c629c0

// @f4 0x141c629d0
namespace f4m_141c629d0 {
void FUN_141c57430();

void FUN_141c629d0(void)
{
    FUN_141c57430();
    return;
}
}   // namespace f4m_141c629d0

// @f4 0x141c629e0
namespace f4m_141c629e0 {
void FUN_141c57490();

void FUN_141c629e0(void)
{
    FUN_141c57490();
    return;
}
}   // namespace f4m_141c629e0

// @f4 0x141c629f0
namespace f4m_141c629f0 {
void FUN_141c57540();

void FUN_141c629f0(void)
{
    FUN_141c57540();
    return;
}
}   // namespace f4m_141c629f0

// @f4 0x141c62ac0
namespace f4m_141c62ac0 {
extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern const unsigned char DAT_142e270f8[];
}

extern "C" void FUN_141b0f450(void* aBuffer, void* aState);
extern "C" void* FUN_141b0efd0(void* aBuffer, unsigned __int64 aSize, unsigned int aAlign, bool aClear);
extern "C" void* FUN_141c7d600(void* aData, unsigned short aMaxParticles, bool aHasColors,
                              unsigned short aMaxSegments, float aStartCapSize, float aEndCapSize,
                              bool aDoZPrePass);
extern "C" void FUN_141c577b0(void* aSystem, void* aData, bool aWorldSpace);

// BSStripParticleSystem::BSStripParticleSystem  // src: PDB 1.10.155
void* BSStripParticleSystem__BSStripParticleSystem(void* aThis, unsigned short aMaxParticles, bool aHasColors,
                    unsigned short aMaxSegments, float aStartCapSize, float aEndCapSize,
                    bool aDoZPrePass, bool aWorldSpace)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* data = FUN_141b0efd0(&DAT_1438cc980, 0xd0, 0, false);
    if (data != nullptr)
        data = FUN_141c7d600(data, aMaxParticles, aHasColors, aMaxSegments,
                             aStartCapSize, aEndCapSize, aDoZPrePass);

    FUN_141c577b0(aThis, data, aWorldSpace);
    *(void**)aThis = (void*)&DAT_142e270f8;
    return aThis;
}
}   // namespace f4m_141c62ac0

// @f4 0x141c62b90
namespace f4m_141c62b90 {
void FUN_141bb11e0();

void FUN_141c62b90(void)
{
    FUN_141bb11e0();
    return;
}
}   // namespace f4m_141c62b90

// @f4 0x141c62ba0
namespace f4m_141c62ba0 {
struct Object
{
	void** pVtable;
	char pad08[0x150];
	unsigned char uiValue;
};
extern void* DAT_142e270f8[];
void FUN_141c57f20(Object* apThis);

Object* FUN_141c62ba0(Object* apThis)
{
	FUN_141c57f20(apThis);
	apThis->pVtable = DAT_142e270f8;
	apThis->uiValue = 2;
	return apThis;
}
}   // namespace f4m_141c62ba0

// @f4 0x141c62bd0
namespace f4m_141c62bd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c62a00();

void FUN_141c62bd0(void)
{
    FUN_141c62a00();
    return;
}
}   // namespace f4m_141c62bd0

// @f4 0x141c62be0
namespace f4m_141c62be0 {
// FUN_141c62be0: runs FUN_141c58840 on its part at +0x170, then FUN_141bb6ff0 on itself.
// src: reasoned (name unknown)
struct Inner_141c62be0 {
    uint64_t unk00;  // 00

    void FUN_141c58840();
};

struct Object_141c62be0 {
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
    Inner_141c62be0 part;  // 170

    void FUN_141bb6ff0();
    void FUN_141c62be0();
};

void Object_141c62be0::FUN_141c62be0()
{
    part.FUN_141c58840();
    FUN_141bb6ff0();
}
}   // namespace f4m_141c62be0

// @f4 0x141c62c10
namespace f4m_141c62c10 {
struct Object;

struct Object
{
    uint8_t pad0[0x170];
    unsigned char m170; // +0x170
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141bb6ff0(void*);
void* FUN_141c58840(void*, int);

void* FUN_141c62c10(Object* apArg1, int apArg2)
{
    FUN_141c58840(&apArg1->m170, apArg2);
    FUN_141bb6ff0(apArg1);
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
}   // namespace f4m_141c62c10

// @f4 0x141c62c80
namespace f4m_141c62c80 {
struct NiRTTI;
extern const NiRTTI DAT_145c0be48;

class BSStripParticleSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSStripParticleSystem::GetRTTI() const
{
    return &DAT_145c0be48;
}
}   // namespace f4m_141c62c80

// @f4 0x141c62c90
namespace f4m_141c62c90 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x34];
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

struct Arg1
{
	char pad00[0x34];
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

void FUN_141c64e00();

void FUN_141c62c90(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	apArg1->u54 = apThis->u54;
	apArg1->u58 = apThis->u58;
	apArg1->u5c = apThis->u5c;
	apArg1->u64 = apThis->u64;
	apArg1->u68 = apThis->u68;
	unsigned int v0 = apThis->u60;
	apArg1->u60 = v0;
}
}   // namespace f4m_141c62c90

// @f4 0x141c62d10
namespace f4m_141c62d10 {
// NiPSysEmitter::LoadBinary (vtable slot 27): loads the base modifier data,
// the speed, declination, planar angle and color values, the radius and the
// life span values (radius variation from 10.3.0.2).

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
struct NiColorA
{
	float r, g, b, a;
};

struct NiPSysEmitter
{
	char pad00[0x34];
	float speed;                // +0x34
	float speedVar;             // +0x38
	float declination;          // +0x3C
	float declinationVar;       // +0x40
	float planarAngle;          // +0x44
	float planarAngleVar;       // +0x48
	NiColorA initialColor;      // +0x4C
	float initialRadius;        // +0x5C
	float radiusVar;            // +0x60
	float lifeSpan;             // +0x64
	float lifeSpanVar;          // +0x68
};

void FUN_141c64e40(NiPSysEmitter* self, NiStream* stream);
void FUN_141ba9bc0(NiColorA* color, NiStream* stream);

void FUN_141c62d10(NiPSysEmitter* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	StreamRead(stream, &self->speed, 4);
	StreamRead(stream, &self->speedVar, 4);
	StreamRead(stream, &self->declination, 4);
	StreamRead(stream, &self->declinationVar, 4);
	StreamRead(stream, &self->planarAngle, 4);
	StreamRead(stream, &self->planarAngleVar, 4);
	FUN_141ba9bc0(&self->initialColor, stream);
	StreamRead(stream, &self->initialRadius, 4);
	if (stream->fileVersion >= 0x0A030002)
		StreamRead(stream, &self->radiusVar, 4);
	StreamRead(stream, &self->lifeSpan, 4);
	StreamRead(stream, &self->lifeSpanVar, 4);
}
}   // namespace f4m_141c62d10

// @f4 0x141c62e90
namespace f4m_141c62e90 {
void FUN_141c64ee0();

void FUN_141c62e90(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_141c62e90

// @f4 0x141c62ea0
namespace f4m_141c62ea0 {
void FUN_141c64f10();

void FUN_141c62ea0(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141c62ea0

// @f4 0x141c62eb0
namespace f4m_141c62eb0 {
uint64_t FUN_141c64f60();
class DispatchInterface141c62eb0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_c7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t FUN_141ba9c70(uint64_t, uint64_t);
class DispatchInterface141c62eb0_f1 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_10f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_12d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c62eb0_14b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c62eb0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c64f60();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c62eb0_31*>(value2)->Invoke(arg1 + 0x34, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c62eb0_4f*>(value6)->Invoke(arg1 + 0x38, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c62eb0_6d*>(value10)->Invoke(arg1 + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c62eb0_8b*>(value14)->Invoke(arg1 + 0x40, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c62eb0_a9*>(value18)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141c62eb0_c7*>(value22)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value22 + 0x8) = (*reinterpret_cast<const uint64_t*>(value22 + 0x8) + callResult7);
    FUN_141ba9c70(arg1 + 0x4c, arg2);
    const uint64_t value27 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult9 = reinterpret_cast<DispatchInterface141c62eb0_f1*>(value27)->Invoke(arg1 + 0x5c, 4);
    *reinterpret_cast<uint64_t*>(value27 + 0x8) = (*reinterpret_cast<const uint64_t*>(value27 + 0x8) + callResult9);
    const uint64_t value31 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult10 = reinterpret_cast<DispatchInterface141c62eb0_10f*>(value31)->Invoke(arg1 + 0x60, 4);
    *reinterpret_cast<uint64_t*>(value31 + 0x8) = (*reinterpret_cast<const uint64_t*>(value31 + 0x8) + callResult10);
    const uint64_t value35 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult11 = reinterpret_cast<DispatchInterface141c62eb0_12d*>(value35)->Invoke(arg1 + 0x64, 4);
    *reinterpret_cast<uint64_t*>(value35 + 0x8) = (*reinterpret_cast<const uint64_t*>(value35 + 0x8) + callResult11);
    const uint64_t value39 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult12 = reinterpret_cast<DispatchInterface141c62eb0_14b*>(value39)->Invoke(arg1 + 0x68, 4);
    *reinterpret_cast<uint64_t*>(value39 + 0x8) = (*reinterpret_cast<const uint64_t*>(value39 + 0x8) + callResult12);
    return callResult12;
}
}   // namespace f4m_141c62eb0
