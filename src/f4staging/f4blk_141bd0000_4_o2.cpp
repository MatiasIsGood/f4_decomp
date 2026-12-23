// src/f4staging/f4blk_141bd0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <new>
#include <string.h>

// @f4 0x141bd40a0
namespace f4m_141bd40a0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a528;

class NiParticleMeshesData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticleMeshesData::GetRTTI() const
{
    return &DAT_145c0a528;
}
}   // namespace f4m_141bd40a0

// @f4 0x141bd40b0
namespace f4m_141bd40b0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int { kCamera = 0x3b };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }
    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }
};

class NiCloningProcess;

class NiParticles : public NiObject
{
protected:
    __declspec(nothrow) NiParticles();

public:
    void CopyMembers(NiParticles* clone, NiCloningProcess& kCloning);

protected:
    char particlesData[352];
};

struct TimeBase
{
    float m_fTime;
};

class NiParticleMeshes : public NiParticles, public TimeBase
{
public:
    NiParticleMeshes() : m_bUpdateControllers(true) { m_fTime = 0.0f; }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    bool m_bUpdateControllers;
    char tailPad[8];
};

// src: PC_PDB_2019 0x141bd40b0
NiObject* NiParticleMeshes::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    NiParticleMeshes* clone = new NiParticleMeshes;
    CopyMembers(clone, kCloning);
    DAT_146a8c9c0 = context.previousContext;
    return clone;
}
}   // namespace f4m_141bd40b0

// @f4 0x141bd41a0
namespace f4m_141bd41a0 {
void FUN_141bb6ac0();

void FUN_141bd41a0(void)
{
    FUN_141bb6ac0();
    return;
}
}   // namespace f4m_141bd41a0

// @f4 0x141bd41b0
namespace f4m_141bd41b0 {
void FUN_141bb6c50();

void FUN_141bd41b0(void)
{
    FUN_141bb6c50();
    return;
}
}   // namespace f4m_141bd41b0

// @f4 0x141bd41c0
namespace f4m_141bd41c0 {
void FUN_141bb6d40();

void FUN_141bd41c0(void)
{
    FUN_141bb6d40();
    return;
}
}   // namespace f4m_141bd41c0

// @f4 0x141bd41d0
namespace f4m_141bd41d0 {
void FUN_141bb6d80();

void FUN_141bd41d0(void)
{
    FUN_141bb6d80();
    return;
}
}   // namespace f4m_141bd41d0

// @f4 0x141bd41e0
namespace f4m_141bd41e0 {
void FUN_141bb6e50();

void FUN_141bd41e0(void)
{
    FUN_141bb6e50();
    return;
}
}   // namespace f4m_141bd41e0

// @f4 0x141bd42b0
namespace f4m_141bd42b0 {
extern "C" void FUN_141bb6f50(void* self);
extern "C" void* DAT_142e1a618;

struct NiParticleMeshes_141bd42b0 {
    void* vtable;
    uint8_t unk08[0x168];
    uint32_t unk170;
    uint8_t unk174;
};

extern "C" NiParticleMeshes_141bd42b0* FUN_141bd42b0(NiParticleMeshes_141bd42b0* self)
{
    FUN_141bb6f50(self);
    self->vtable = &DAT_142e1a618;
    self->unk174 = 1;
    self->unk170 = 0;
    return self;
}
}   // namespace f4m_141bd42b0

// @f4 0x141bd42f0
namespace f4m_141bd42f0 {
extern "C" void FUN_141bb0d80(void* rcx, void* rdx);

struct TargetData {
    uint8_t unk00[0x10];
    uint8_t flag;
};

void FUN_141bd42f0(void* rcx, void* rdx) {
    uint32_t* field_170 = (uint32_t*)((uint8_t*)rcx + 0x170);
    uint32_t val_rdx = *(uint32_t*)rdx;
    *field_170 = val_rdx;

    uint8_t* field_174 = (uint8_t*)((uint8_t*)rcx + 0x174);
    TargetData* data_rdx = (TargetData*)rdx;
    *field_174 = data_rdx->flag & 1;

    FUN_141bb0d80(rcx, rdx);
}
}   // namespace f4m_141bd42f0

// @f4 0x141bd4310
namespace f4m_141bd4310 {
void FUN_141bb0df0();

struct Mesh
{
    uint8_t unknown000[0x170];
    uint32_t flags;
};

void FUN_141bd4310(Mesh* object, const uint32_t& flags)
{
    object->flags = flags;
    FUN_141bb0df0();
}
}   // namespace f4m_141bd4310

// @f4 0x141bd4330
namespace f4m_141bd4330 {
void FUN_141bb0e60(void *object);

void FUN_141bd4330(void *object, const uint32_t *source) {
  uint32_t value = *source;
  *reinterpret_cast<uint32_t *>(static_cast<char *>(object) + 0x170) = value;
  FUN_141bb0e60(object);
}
}   // namespace f4m_141bd4330

// @f4 0x141bd4350
namespace f4m_141bd4350 {
// src: PC_PDB_2019 0x141bd4350
// NiParticleMeshes::UpdateWorldData(NiUpdateData* apData)

class NiUpdateData;

// BSGeometry's update is the base call this override forwards to.
class BSGeometry
{
public:
    virtual void UpdateWorldData(NiUpdateData* apData);
};

class NiParticleMeshesData;

// The object each particle mesh keeps at +0x90 holds a per-frame state block and
// refreshes it through a virtual at vtable slot 48.
class NiParticleMeshesRendererData
{
public:
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual void vtbl5() = 0;
    virtual void vtbl6() = 0;
    virtual void vtbl7() = 0;
    virtual void vtbl8() = 0;
    virtual void vtbl9() = 0;
    virtual void vtbl10() = 0;
    virtual void vtbl11() = 0;
    virtual void vtbl12() = 0;
    virtual void vtbl13() = 0;
    virtual void vtbl14() = 0;
    virtual void vtbl15() = 0;
    virtual void vtbl16() = 0;
    virtual void vtbl17() = 0;
    virtual void vtbl18() = 0;
    virtual void vtbl19() = 0;
    virtual void vtbl20() = 0;
    virtual void vtbl21() = 0;
    virtual void vtbl22() = 0;
    virtual void vtbl23() = 0;
    virtual void vtbl24() = 0;
    virtual void vtbl25() = 0;
    virtual void vtbl26() = 0;
    virtual void vtbl27() = 0;
    virtual void vtbl28() = 0;
    virtual void vtbl29() = 0;
    virtual void vtbl30() = 0;
    virtual void vtbl31() = 0;
    virtual void vtbl32() = 0;
    virtual void vtbl33() = 0;
    virtual void vtbl34() = 0;
    virtual void vtbl35() = 0;
    virtual void vtbl36() = 0;
    virtual void vtbl37() = 0;
    virtual void vtbl38() = 0;
    virtual void vtbl39() = 0;
    virtual void vtbl40() = 0;
    virtual void vtbl41() = 0;
    virtual void vtbl42() = 0;
    virtual void vtbl43() = 0;
    virtual void vtbl44() = 0;
    virtual void vtbl45() = 0;
    virtual void vtbl46() = 0;
    virtual void vtbl47() = 0;

    virtual void UpdateData(NiUpdateData* apData, unsigned int uiFlags);  // 48

    void* pad8[5];      // 0x08
    int   iState0;      // 0x30
    float fState0x;     // 0x34
    float fState0y;     // 0x38
    float fState0z;     // 0x3c
    int   iState1;      // 0x40
    float fState1x;     // 0x44
    float fState1y;     // 0x48
    float fState1z;     // 0x4c
    int   iState2;      // 0x50
    float fState2x;     // 0x54
    float fState2y;     // 0x58
    float fState2z;     // 0x5c
    int   iState3;      // 0x60
    int   iState4;      // 0x64
    int   iState5;      // 0x68
    float fMagnitude;   // 0x6c
};

class NiParticleMeshesData
{
public:
    void UpdateParticles();

    void*  pad0[0x12];
    NiParticleMeshesRendererData* m_pRendererData;  // 0x90
};

class NiParticleMeshes
{
public:
    virtual void UpdateWorldData(NiUpdateData* apData);

    void* padBase[0x0d];      // 0x08
    int   iAccum0;            // 0x70
    float fAccum0x;           // 0x74
    float fAccum0y;           // 0x78
    float fAccum0z;           // 0x7c
    int   iAccum1;            // 0x80
    float fAccum1x;           // 0x84
    float fAccum1y;           // 0x88
    float fAccum1z;           // 0x8c
    int   iAccum2;            // 0x90
    float fAccum2x;           // 0x94
    float fAccum2y;           // 0x98
    float fAccum2z;           // 0x9c
    int   iAccum3;            // 0xa0
    int   iAccum4;            // 0xa4
    int   iAccum5;            // 0xa8
    float fAccumMagnitude;    // 0xac
    void* padTail[0x16];      // 0xb0
    NiParticleMeshesData* m_spData;  // 0x160
};

void NiParticleMeshes::UpdateWorldData(NiUpdateData* apData)
{
    ((BSGeometry*)this)->BSGeometry::UpdateWorldData(apData);

    if (!apData)
        return;

    NiParticleMeshesData* pData = m_spData;
    pData->UpdateParticles();
    NiParticleMeshesRendererData* pRenderer = pData->m_pRendererData;

    float f0z = fAccum0z, f0y = fAccum0y, f0x = fAccum0x;
    pRenderer->iState0 = iAccum0;
    pRenderer->fState0x = f0x;
    pRenderer->fState0y = f0y;
    pRenderer->fState0z = f0z;

    float f1x = fAccum1x, f1y = fAccum1y, f1z = fAccum1z;
    pRenderer->iState1 = iAccum1;
    pRenderer->fState1x = f1x;
    pRenderer->fState1y = f1y;
    pRenderer->fState1z = f1z;

    float f2x = fAccum2x, f2y = fAccum2y, f2z = fAccum2z;
    pRenderer->iState2 = iAccum2;
    pRenderer->fState2x = f2x;
    pRenderer->fState2y = f2y;
    pRenderer->fState2z = f2z;

    pRenderer->iState3 = iAccum3;
    pRenderer->iState4 = iAccum4;
    pRenderer->iState5 = iAccum5;

    float fMag = _mm_cvtss_f32(
        _mm_and_ps(_mm_load_ss(&fAccumMagnitude),
                   _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));
    pRenderer->fMagnitude = fMag;
    pRenderer->UpdateData(apData, 0);
}
}   // namespace f4m_141bd4350

// @f4 0x141bd4470
namespace f4m_141bd4470 {
class Target_141bd4470 {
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
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void* Slot57(void* a, void* b);
};

struct Inner_141bd4470 {
    char unk00[0x90];
    Target_141bd4470* target;  // 90
};

struct Object_141bd4470 {
    char unk000[0x160];
    Inner_141bd4470* inner;  // 160
};

// src: reasoned; forwards both arguments to slot 57 of the inner target. Name unknown.
void* FUN_141bd4470(const Object_141bd4470* object, void* a, void* b)
{
    return object->inner->target->Slot57(a, b);
}
}   // namespace f4m_141bd4470

// @f4 0x141bd4490
namespace f4m_141bd4490 {
struct Object;
struct Type1_160;
class Type2_90;
struct Arg3;

struct Object
{
	char pad00[0x160];
	Type1_160* p160;
};

struct Type1_160
{
	char pad00[0x90];
	Type2_90* p90;
};

class Type2_90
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
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual unsigned __int64 V47(unsigned __int64, unsigned char, Arg3*);
	char pad08[0x100];
	unsigned __int64 u108;
};

struct Arg3
{
	unsigned char u0;
};

void FUN_141bb0d20(Object*, unsigned __int64, unsigned char);

void FUN_141bd4490(Object* apThis, unsigned __int64 auiArg1, void*, Arg3* apArg3)
{
	FUN_141bb0d20(apThis, auiArg1, 1);
	Type2_90* v0 = apThis->p160->p90;
	unsigned __int64 r1 = v0->V47(auiArg1, 1, apArg3);
	unsigned __int64 v1 = r1;
	apArg3->u0 = 0;
	v0->u108 = v0->u108 & 0xffffffffffffffef;
}
}   // namespace f4m_141bd4490

// @f4 0x141bd4500
namespace f4m_141bd4500 {
extern "C" void FUN_141bb7200(void* self);
extern "C" void* DAT_142e1a618;

struct NiParticleMeshes_141bd42b0 {
    void* vtable;
    uint8_t unk08[0x168];
    uint32_t unk170;
    uint8_t unk174;
};

extern "C" NiParticleMeshes_141bd42b0* FUN_141bd4500(NiParticleMeshes_141bd42b0* self)
{
    FUN_141bb7200(self);
    self->vtable = &DAT_142e1a618;
    self->unk174 = 1;
    self->unk170 = 0;
    return self;
}
}   // namespace f4m_141bd4500

// @f4 0x141bd4560
namespace f4m_141bd4560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bb6ff0(void*, int);

void* FUN_141bd4560(void* apArg1, int apArg2)
{
    FUN_141bb6ff0(apArg1, apArg2);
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
}   // namespace f4m_141bd4560

// @f4 0x141bd45d0
namespace f4m_141bd45d0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a540;

class NiParticleMeshes {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticleMeshes::GetRTTI() const
{
    return &DAT_145c0a540;
}
}   // namespace f4m_141bd45d0

// @f4 0x141bd45e0
namespace f4m_141bd45e0 {
__int64 FUN_141bd45e0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bd45e0

// @f4 0x141bd4700
namespace f4m_141bd4700 {
// The two objects carry these six counters after the shared 0x190-byte prefix.
struct CopyTail {
    char prefix[0x190];
    uint32_t counter0;  // 0x190
    uint32_t counter1;  // 0x194
    uint32_t counter2;  // 0x198
    uint32_t counter3;  // 0x19c
    uint32_t counter4;  // 0x1a0
    uint32_t counter5;  // 0x1a4
};

void FUN_141ba84d0(CopyTail* src, CopyTail* dst);

void FUN_141bd4700(CopyTail* src, CopyTail* dst)
{
    FUN_141ba84d0(src, dst);
    dst->counter0 = src->counter0;
    dst->counter1 = src->counter1;
    dst->counter2 = src->counter2;
    dst->counter3 = src->counter3;
    dst->counter4 = src->counter4;
    dst->counter5 = src->counter5;
}
}   // namespace f4m_141bd4700

// @f4 0x141bd4770
namespace f4m_141bd4770 {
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

// src: RTTI (.?AVNiSpotLight@@); the fields this function streams
struct NiSpotLightStreamView {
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
    uint32_t unk198;
    uint32_t value19C;  // 19C
    uint32_t value1A0;  // 1A0
    uint32_t value1A4;  // 1A4
};

void FUN_141ba8520(NiSpotLightStreamView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiSpotLight) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void LoadBinary(NiSpotLightStreamView* object, PairStream& stream)
{
    FUN_141ba8520(object, stream);
    PairLoadBinary(stream, object->value19C);
    PairLoadBinary(stream, object->value1A0);
    PairLoadBinary(stream, object->value1A4);
}
}   // namespace f4m_141bd4770

// @f4 0x141bd4810
namespace f4m_141bd4810 {
void FUN_141ba85c0();

void FUN_141bd4810(void)
{
    FUN_141ba85c0();
    return;
}
}   // namespace f4m_141bd4810

// @f4 0x141bd4820
namespace f4m_141bd4820 {
void FUN_141ba85d0();

void FUN_141bd4820(void)
{
    FUN_141ba85d0();
    return;
}
}   // namespace f4m_141bd4820

// @f4 0x141bd4830
namespace f4m_141bd4830 {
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

// src: RTTI (.?AVNiSpotLight@@); the fields this function streams
struct NiSpotLightStreamView {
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
    uint32_t unk198;
    uint32_t value19C;  // 19C
    uint32_t value1A0;  // 1A0
    uint32_t value1A4;  // 1A4
};

void FUN_141ba85e0(NiSpotLightStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiSpotLight) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void SaveBinary(NiSpotLightStreamView* object, PairStream& stream)
{
    FUN_141ba85e0(object, stream);
    PairSaveBinary(stream, object->value19C);
    PairSaveBinary(stream, object->value1A0);
    PairSaveBinary(stream, object->value1A4);
}
}   // namespace f4m_141bd4830

// @f4 0x141bd4940
namespace f4m_141bd4940 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_141bd4940
{
    explicit ScopedMemoryContext_141bd4940(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141bd4940() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class Object_FUN_141bd49d0
{
public:
    Object_FUN_141bd49d0() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0x10, true);
    }

    char data[0x1b0];
};

Object_FUN_141bd49d0* FUN_141bd4940()
{
    ScopedMemoryContext_141bd4940 context(0x3b);
    return new Object_FUN_141bd49d0;
}
}   // namespace f4m_141bd4940

// @f4 0x141bd49d0
namespace f4m_141bd49d0 {
extern float DAT_1438487a0;
extern float DAT_1438487a4;
extern float DAT_1438487a8;

struct Vec3_141bd49d0
{
    float x, y, z;
    Vec3_141bd49d0() throw() : x(DAT_1438487a0), y(DAT_1438487a4), z(DAT_1438487a8) {}
};

class PointLightBase_FUN_141ba87c0
{
public:
    PointLightBase_FUN_141ba87c0() throw();
    virtual ~PointLightBase_FUN_141ba87c0();

    uint8_t pad08[0x188];
};

// src: RTTI (??_7NiSpotLight@@6B@)
class NiSpotLight : public PointLightBase_FUN_141ba87c0
{
public:
    NiSpotLight() throw();
    virtual ~NiSpotLight();

    Vec3_141bd49d0 vec190;  // 0x190
    uint32_t field19c;  // 0x19c
    uint32_t field1a0;  // 0x1a0
    float field1a4;     // 0x1a4
};

NiSpotLight::NiSpotLight() throw()
{
    field19c = 0;
    field1a0 = 0;
    field1a4 = 1.0f;
}
}   // namespace f4m_141bd49d0

// @f4 0x141bd4a40
namespace f4m_141bd4a40 {
struct Object;

struct Object
{
	char pad00[0x70];
	unsigned int u70;
	unsigned int u74;
	unsigned int u78;
	char pad7c[0x114];
	unsigned int u190;
	unsigned int u194;
	unsigned int u198;
};

void FUN_141ba40f0();

void FUN_141bd4a40(Object* apThis)
{
	FUN_141ba40f0();
	apThis->u190 = apThis->u70;
	apThis->u194 = apThis->u74;
	unsigned int v0 = apThis->u78;
	apThis->u198 = v0;
}
}   // namespace f4m_141bd4a40

// @f4 0x141bd4aa0
namespace f4m_141bd4aa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bb5c10(void*, int);

void* FUN_141bd4aa0(void* apArg1, int apArg2)
{
    FUN_141bb5c10(apArg1, apArg2);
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
}   // namespace f4m_141bd4aa0

// @f4 0x141bd4b00
namespace f4m_141bd4b00 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a558;

class NiSpotLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSpotLight::GetRTTI() const
{
    return &DAT_145c0a558;
}
}   // namespace f4m_141bd4b00

// @f4 0x141bd4bf0
namespace f4m_141bd4bf0 {
// Reference: FNV nistringsextradata.cpp; target preserves null entries.

void* FUN_141b3d6c0(unsigned __int64 bytes);
struct StringData
{
    virtual void slot0();
    void* field08;
    void* field10;
    unsigned int count;
    char** strings;
    void FUN_141b963c0(StringData* destination,void* cloning);
    void FUN_141bd4bf0(StringData* destination,void* cloning);
};
void StringData::FUN_141bd4bf0(StringData* destination,void* cloning)
{
    unsigned int i;
    size_t length;
    FUN_141b963c0(destination,cloning);
    if(strings && count>0)
    {
        destination->count=count;
        destination->strings=static_cast<char**>(FUN_141b3d6c0(count*sizeof(char*)));
        for(i=0;i<count;++i)
        {
            if(strings[i])
            {
                length=strlen(strings[i])+1;
                destination->strings[i]=static_cast<char*>(FUN_141b3d6c0(length));
                strcpy_s(destination->strings[i],length,strings[i]);
            }
            else destination->strings[i]=0;
        }
    }
    else
    {
        destination->strings=0;
        destination->count=0;
    }
}
}   // namespace f4m_141bd4bf0

// @f4 0x141bd4cf0
namespace f4m_141bd4cf0 {
// Reference: saved FNV nistringsextradata.cpp nullable string-array load; stream ABI helper from task-0930; target uses x64 virtual stream Read and position accounting.
struct BinaryStream {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual unsigned __int64 Read(void*,unsigned __int64);unsigned __int64 position;unsigned __int64 BinaryRead(void* p,unsigned __int64 bytes){unsigned __int64 read=Read(p,bytes);position+=read;return read;}};
template<class T>inline void Load(BinaryStream* stream,T* value,unsigned int n){stream->BinaryRead(value,n*sizeof(T));}
struct Stream {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
void* field300;
void* field308;
void* field310;
void* field318;
void* field320;
void* field328;
void* field330;
void* field338;
void* field340;
void* field348;
void* field350;
void* field358;
void* field360;
void* field368;
void* field370;
void* field378;
void* field380;
void* field388;
void* field390;
BinaryStream* underlying;void FUN_141bb9920(void**);};
extern void* FUN_141b3d6c0(unsigned __int64);
struct Data {void* field0;void* field8;void* field10;unsigned int count;void** objects;void FUN_141b96400(Stream&);void FUN_141bd4cf0(Stream&);};
void Data::FUN_141bd4cf0(Stream& stream){FUN_141b96400(stream);Load(stream.underlying,&count,1);if(count>0){objects=(void**)FUN_141b3d6c0(count*sizeof(void*));for(unsigned int i=0;i<count;++i){objects[i]=0;stream.FUN_141bb9920(&objects[i]);}}else objects=0;}
}   // namespace f4m_141bd4cf0

// @f4 0x141bd4db0
namespace f4m_141bd4db0 {
void FUN_141b96440();

void FUN_141bd4db0(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141bd4db0

// @f4 0x141bd4dc0
namespace f4m_141bd4dc0 {
void FUN_141b96450();

void FUN_141bd4dc0(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141bd4dc0

// @f4 0x141bd4dd0
namespace f4m_141bd4dd0 {
struct SaveStream141bd4dd0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual int64_t Write(const void* data, uint32_t length);

    int64_t bytesWritten;
};

struct SaveContext141bd4dd0 {
    char unk00[0x3a0];
    SaveStream141bd4dd0* stream;
};

struct ObjectList141bd4dd0;
void FUN_141b964a0(ObjectList141bd4dd0* list, SaveContext141bd4dd0* context);
void FUN_141bb99c0(SaveContext141bd4dd0* context, void* object);

struct ObjectList141bd4dd0 {
    char unk00[0x18];
    uint32_t count;
    void** objects;

    void Save(SaveContext141bd4dd0* context);
};

// src: reasoned name (writes the base data, the object count, then each object)
void ObjectList141bd4dd0::Save(SaveContext141bd4dd0* context)
{
    FUN_141b964a0(this, context);
    SaveStream141bd4dd0* stream = context->stream;
    stream->bytesWritten += stream->Write(&count, 4);
    for (uint32_t i = 0; i < count; ++i)
        FUN_141bb99c0(context, objects[i]);
}
}   // namespace f4m_141bd4dd0

// @f4 0x141bd4e60
namespace f4m_141bd4e60 {
struct Data { unsigned long long unk00,unk08,unk10;unsigned m_uiSize;unsigned unk1c;char** m_ppcValue;bool FUN_141bd4e60(Data*);};
bool Data::FUN_141bd4e60(Data* pkObject)

{

    if (!pkObject)

        return false;



    Data* pkExtra = pkObject;



    if (m_uiSize != pkExtra->m_uiSize)

        return false;



    if ((m_ppcValue && !pkExtra->m_ppcValue) || (!m_ppcValue && pkExtra->m_ppcValue))

        return false;



    if (m_ppcValue)

    {

        for (unsigned int i = 0; i < m_uiSize; i++)

        {

            if ((m_ppcValue[i] && !pkExtra->m_ppcValue[i]) || (!m_ppcValue[i] && pkExtra->m_ppcValue[i]))

            {

                return false;

            }



            if (m_ppcValue[i] && strcmp(m_ppcValue[i], pkExtra->m_ppcValue[i]) != 0)

                return false;

        }

    }



    return true;

}
}   // namespace f4m_141bd4e60

// @f4 0x141bd4f40
namespace f4m_141bd4f40 {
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

// The extra-data base part; its constructor is the shared one.  src: RTTI NiExtraData
struct ExtraDataBase {
    void** vtable;
    char unknown008[0x10];
};

void FUN_141b965e0(ExtraDataBase* base) throw();

// src: RTTI NiStringsExtraData
extern void* DAT_142e1aa38[];

// A count and an array of values.  src: RTTI NiStringsExtraData
struct NiStringsExtraData : ExtraDataBase {
    NiStringsExtraData()
    {
        FUN_141b965e0(this);
        vtable = DAT_142e1aa38;
        values = 0;
        count = 0;
    }

    uint32_t count;
    void* values;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
};

// Creates a NiStringsExtraData with the thread context set to 0x3c.
NiStringsExtraData* FUN_141bd4f40()
{
    ContextScope scope(0x3c);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiStringsExtraData), 0, false);
    if (memory)
        return new (memory) NiStringsExtraData();
    return nullptr;
}
}   // namespace f4m_141bd4f40
