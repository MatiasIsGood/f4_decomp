// src/f4staging/f4blk_141c70000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141c75010
namespace f4m_141c75010 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2bb08[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c75010();
};
// Base class constructor.
void FUN_141c80b90(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c75010()
{
    FUN_141c80b90(this);
    vftable = DAT_142e2bb08;
    return this;
}
}   // namespace f4m_141c75010

// @f4 0x141c75040
namespace f4m_141c75040 {
class BSFixedString;

// src: reasoned layout. A particle-system modifier: its name.
struct NiPSysModifier {
    void* unk00;
    void* unk08;
    const char* name;  // 10
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct ModifierListNode {
    ModifierListNode* next;     // 00
    ModifierListNode* previous; // 08
    NiPSysModifier* element;    // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline NiPSysModifier* const& GetNext(ModifierListNode*& position)
{
    NiPSysModifier* const& element = position->element;
    position = position->next;
    return element;
}

// src: modding community (NiParticleSystem: its modifier list at +0x170)
struct NiParticleSystem {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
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
    ModifierListNode* modifiers;  // 170
};

// src: RTTI (.?AVNiPSysModifierActiveCtlr@@); fields from this function
class NiPSysModifierActiveCtlr {
public:
    virtual ~NiPSysModifierActiveCtlr();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    const char* modifierName;  // 50
};

bool FUN_141c64c50(NiPSysModifierActiveCtlr* controller, NiParticleSystem* target);  // the base type check

// src: modding community (NiTimeController::TargetIsRequiredType, slot 63, here NiPSysModifierCtlr's) and RTTI. The
// target must pass the base check and hold a modifier with the controller's modifier name.
bool TargetIsRequiredType(NiPSysModifierActiveCtlr* controller, NiParticleSystem* target)
{
    if (!FUN_141c64c50(controller, target)) {
        return false;
    }
    ModifierListNode* node = target->modifiers;
    while (node) {
        NiPSysModifier* modifier = GetNext(node);
        if (modifier && modifier->name == controller->modifierName) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141c75040

// @f4 0x141c750b0
namespace f4m_141c750b0 {
// Whether the controlled modifier is active.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiPSysModifier); the field as the NIF format names it (src: nif.xml (NifTools), Active).
class NiPSysModifier : public NiObject
{
public:
    unsigned char unknown010[0x18];
    bool active;   // 028
};

// src: RTTI (NiPSysModifierCtlr; bases NiSingleInterpController, NiInterpController, NiTimeController); the modifier
// it controls (found by the modifier name the NIF format stores) is named in our own words.
class NiPSysModifierCtlr : public NiObject
{
public:
    unsigned char unknown010[0x48];
    NiPSysModifier* modifier;   // 058
};

// src: RTTI (NiPSysModifierActiveCtlr; base NiPSysModifierBoolCtlr)
class NiPSysModifierActiveCtlr : public NiPSysModifierCtlr
{
public:
    void FUN_141c750b0(bool& value) const;
};

void NiPSysModifierActiveCtlr::FUN_141c750b0(bool& value) const
{
    value = static_cast<NiPSysModifier*>(modifier)->active;
}
}   // namespace f4m_141c750b0

// @f4 0x141c750d0
namespace f4m_141c750d0 {
// FUN_141c750d0: NiPSysModifierActiveCtlr, virtual function slot 66.
class Modifier_141c750d0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void SetActive(uint8_t active);

    char pad08[0x20];
    uint8_t active;     // 0x28
};

class NiPSysModifierActiveCtlr {
public:
    void FUN_141c750d0(uint8_t value);

    char pad[0x58];
    Modifier_141c750d0* target;     // 0x58
};

void NiPSysModifierActiveCtlr::FUN_141c750d0(uint8_t value)
{
    Modifier_141c750d0* t = target;
    if (t->active != value) {
        t->SetActive(value);
    }
}
}   // namespace f4m_141c750d0

// @f4 0x141c750f0
namespace f4m_141c750f0 {
void FUN_141c74f30();

void FUN_141c750f0(void)
{
    FUN_141c74f30();
    return;
}
}   // namespace f4m_141c750f0

// @f4 0x141c75100
namespace f4m_141c75100 {
void FUN_141c64950();

void FUN_141c75100(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c75100

// @f4 0x141c75110
namespace f4m_141c75110 {
void FUN_141c64950();

void FUN_141c75110(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c75110

// @f4 0x141c75120
namespace f4m_141c75120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c75120(void* apArg1, int apArg2)
{
    FUN_141c64950(apArg1, apArg2);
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
}   // namespace f4m_141c75120

// @f4 0x141c75190
namespace f4m_141c75190 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c238;

class NiPSysModifierActiveCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierActiveCtlr::GetRTTI() const
{
    return &DAT_145c0c238;
}
}   // namespace f4m_141c75190

// @f4 0x141c75330
namespace f4m_141c75330 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
};

void FUN_141c80c40();

void FUN_141c75330(Object* apThis, Arg1* apArg1)
{
	FUN_141c80c40();
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	apArg1->u54 = apThis->u54;
	apArg1->u58 = apThis->u58;
	apArg1->u5c = apThis->u5c;
	apArg1->u60 = apThis->u60;
	unsigned int v0 = apThis->u64;
	apArg1->u64 = v0;
}
}   // namespace f4m_141c75330

// @f4 0x141c75390
namespace f4m_141c75390 {
// NiPSysPlanarCollider::LoadBinary (vtable slot 27): loads the base
// collider data and the collider object link, then the width, height and axes.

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
struct NiPSysPlanarCollider
{
	char pad00[0x48];
	float width;     // +0x48
	float height;    // +0x4C
	NiPoint3 xAxis;  // +0x50
	NiPoint3 yAxis;  // +0x5C
};

void FUN_141c80cd0(NiPSysPlanarCollider* self, NiStream* stream);

void FUN_141c75390(NiPSysPlanarCollider* self, NiStream* stream)
{
	FUN_141c80cd0(self, stream);
	FUN_141bb9fe0(stream);
	StreamRead(stream, &self->width, 4);
	StreamRead(stream, &self->height, 4);
	FUN_141b8f960(&self->xAxis, stream);
	FUN_141b8f960(&self->yAxis, stream);
}
}   // namespace f4m_141c75390

// @f4 0x141c75420
namespace f4m_141c75420 {
struct Stream{void* FUN_141bba1a0();};struct Controller{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* target;void FUN_141c80d90(Stream*);void FUN_141c75420(Stream*);};void Controller::FUN_141c75420(Stream* stream){FUN_141c80d90(stream);target=stream->FUN_141bba1a0();}
}   // namespace f4m_141c75420

// @f4 0x141c75460
namespace f4m_141c75460 {
void FUN_141c80e00();

void FUN_141c75460(void)
{
    FUN_141c80e00();
    return;
}
}   // namespace f4m_141c75460

// @f4 0x141c75470
namespace f4m_141c75470 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class ColliderBinaryStream {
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

// src: Gamebryo (NiStream: slot 11 saves an object's link ID; its input stream at +0x398, output stream at +0x3A0)
class ColliderStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void SaveLinkID(const void* object);   // slot 11

    uint8_t unk008[0x390];
    ColliderBinaryStream* input;    // 398
    ColliderBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void ColliderSaveBinary(ColliderStream& stream, const T& value)
{
    ColliderBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiPSysPlanarCollider@@, an NiPSysCollider); the fields this function streams
struct NiPSysPlanarColliderStreamView {
    uint8_t unk00[0x40];
    void* colliderObject;   // 40
    float width;            // 48
    float height;           // 4C
    float xAxis[3];         // 50 (an NiPoint3)
    float yAxis[3];         // 5C (an NiPoint3)
};

void FUN_141c80e50(NiPSysPlanarColliderStreamView* collider, ColliderStream& stream);   // NiPSysCollider::SaveBinary
void FUN_141b8f9f0(const float* point, ColliderStream& stream);                         // NiPoint3::SaveBinary

// src: RTTI (slot 30 of NiPSysPlanarCollider's vtable) and Gamebryo (NiPSysPlanarCollider::SaveBinary): the base
// collider, the link to the collider object, the width and height, then the two axes.
void SaveBinary(NiPSysPlanarColliderStreamView* collider, ColliderStream& stream)
{
    FUN_141c80e50(collider, stream);
    stream.SaveLinkID(collider->colliderObject);
    ColliderSaveBinary(stream, collider->width);
    ColliderSaveBinary(stream, collider->height);
    FUN_141b8f9f0(collider->xAxis, stream);
    FUN_141b8f9f0(collider->yAxis, stream);
}
}   // namespace f4m_141c75470

// @f4 0x141c75710
namespace f4m_141c75710 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    float m48; // +0x48
    float m4c; // +0x4c
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    unsigned char m70; // +0x70
    uint8_t pad71[0xf];
    float m80; // +0x80
    float m84; // +0x84
    float m88; // +0x88
    uint8_t pad8c[0x4];
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x3b];
    int mfc; // +0xfc
    unsigned char m100; // +0x100
    uint8_t pad101[0x3b];
    int m13c; // +0x13c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};


extern __m128 DAT_143848810;
extern __m128 DAT_143848820;
extern __m128 DAT_143848830;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_142e2bd58[];
void FUN_141b8fdd0(void*);
void FUN_141baaca0(void*, void*, float);
void FUN_141c812b0(void*, void*, void*, void*, void*);

void* FUN_141c75710(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, float apArg7, float apArg8, Object2* apArg9, Object3* apArg10)
{
    FUN_141c812b0(apArg1, apArg2, apArg3, apArg4, apArg5);
    apArg1->m48 = apArg7;
    apArg1->m4c = apArg8;
    apArg1->m0 = DAT_142e2bd58;
    apArg1->m40 = apArg6;
    apArg1->m50 = apArg9->m0;
    apArg1->m54 = apArg9->m4;
    apArg1->m58 = apArg9->m8;
    apArg1->m5c = apArg10->m0;
    apArg1->m60 = apArg10->m4;
    (&apArg1->m64)[0] = apArg10->m8;
    apArg1->m68 = 0x3f000000;
    apArg1->m6c = 0x3f000000;
    FUN_141baaca0(&apArg1->m70, &DAT_145c08da0, 0.0f);
    apArg1->m80 = DAT_145c08da0;
    apArg1->m84 = DAT_145c08da4;
    apArg1->m88 = DAT_145c08da8;
    apArg1->m90 = DAT_143848810;
    apArg1->ma0 = DAT_143848820;
    (&apArg1->mb0)[0] = DAT_143848830;
    apArg1->mfc = 0x3f800000;
    apArg1->m13c = 0x3f800000;
    FUN_141b8fdd0(&apArg1->mc0);
    FUN_141b8fdd0(&apArg1->m100);
    return apArg1;
}
}   // namespace f4m_141c75710
