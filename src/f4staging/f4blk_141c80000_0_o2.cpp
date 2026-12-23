// src/f4staging/f4blk_141c80000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c800f0
namespace f4m_141c800f0 {
// Gamebryo's run-time type information: a name and the base class's entry.
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkObjRTTI = GetRTTI();
        while (pkObjRTTI) {
            if (pkObjRTTI == pkRTTI)
                return true;
            pkObjRTTI = pkObjRTTI->GetBaseRTTI();
        }
        return false;
    }

    uint32_t m_uiRefCount;
};

class NiInterpolator : public NiObject {
public:
    float m_fLastTime;
};

// NiFloatInterpolator::ms_RTTI
extern const NiRTTI DAT_145c0a880;

class NiFloatInterpolator : public NiInterpolator {
public:
    void SetPoseValue(float fPoseValue);

    static NiFloatInterpolator* DynamicCast(NiObject* pkObject)
    {
        if (!pkObject)
            return 0;
        bool bKind = pkObject->IsKindOf(&DAT_145c0a880);
        return bKind ? (NiFloatInterpolator*)pkObject : 0;
    }
};

class NiPSysModifierCtlr {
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
    virtual void Slot57();
    virtual void Slot58();
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void GetTargetFloatValue(float& fValue);
};

// src: PC_PDB_2019 (96 bytes)
class NiPSysModifierFloatCtlr : public NiPSysModifierCtlr {
public:
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
};

// src: PC_PDB_2019 0x141c800f0
void NiPSysModifierFloatCtlr::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short)
{
    NiFloatInterpolator* pkFloatInterp = NiFloatInterpolator::DynamicCast(pkInterp);
    float fValue;
    GetTargetFloatValue(fValue);
    pkFloatInterp->SetPoseValue(fValue);
}
}   // namespace f4m_141c800f0

// @f4 0x141c80180
namespace f4m_141c80180 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);
void* FUN_141b0efd0(MemoryManager* pool, int size, int flags, int reserved);
void FUN_141c253a0(void* slot, uint8_t flag, float value, uint8_t extra);

void FUN_141c80180(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, 0);
    if (slot != NULL)
        FUN_141c253a0(slot, flag, value, extra);
}
}   // namespace f4m_141c80180

// @f4 0x141c801f0
namespace f4m_141c801f0 {
// addr: 0x141c801f0
// src: reasoned name (vtable ??_7NiPSysModifierFloatCtlr@@6B@, symbol map)

extern void* FUN_141b41d40(void* p, const char* s);
extern void FUN_141b41e60(void* p);
extern void FUN_141c64bb0(void* self, void* str);
extern void* DAT_142e2d288;

void* FUN_141c801f0(void* self, const char* name)
{
    void* str;
    FUN_141c64bb0(self, FUN_141b41d40(&str, name));
    FUN_141b41e60(&str);
    *(void**)self = &DAT_142e2d288;
    return self;
}
}   // namespace f4m_141c801f0

// @f4 0x141c80240
namespace f4m_141c80240 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141c64c10(ConstructedObject* object);

extern const char DAT_142e2d288;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141c80240(ConstructedObject* object)
{
    FUN_141c64c10(object);
    object->vtable = &DAT_142e2d288;
    return object;
}
}   // namespace f4m_141c80240

// @f4 0x141c80270
namespace f4m_141c80270 {
// FUN_141c80270: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c80270 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();  // 178
};

struct Object_141c80270 {
    uint64_t unk00;  // 00

    void FUN_141c80270(Inner_141c80270* a_object);
};

void Object_141c80270::FUN_141c80270(Inner_141c80270* a_object)
{
    a_object->Unk2F();
}
}   // namespace f4m_141c80270

// @f4 0x141c80280
namespace f4m_141c80280 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Particle-system modifier float controller (NiPSysModifierFloatCtlr).
struct ParticleModifierFloatController
{
    ParticleModifierFloatController* FUN_141c80280(uint32_t flags);
};

void FUN_141c64950(ParticleModifierFloatController* controller);

// Deleting destructor: runs the base destructor and frees the object when asked to.
ParticleModifierFloatController* ParticleModifierFloatController::FUN_141c80280(uint32_t flags)
{
    FUN_141c64950(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141c80280

// @f4 0x141c802e0
namespace f4m_141c802e0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c3a0;

class NiPSysModifierFloatCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierFloatCtlr::GetRTTI() const
{
    return &DAT_145c0c3a0;
}
}   // namespace f4m_141c802e0

// @f4 0x141c802f0
namespace f4m_141c802f0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned int u38;
	unsigned int u3c;
	unsigned char u40;
	char pad41[0x3];
	unsigned int u44;
	unsigned int u48;
};

struct Arg1
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned int u38;
	unsigned int u3c;
	unsigned char u40;
	char pad41[0x3];
	unsigned int u44;
	unsigned int u48;
};

void FUN_141c64e00();

void FUN_141c802f0(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	apArg1->u30 = apThis->u30;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = (unsigned char)apThis->u40;
	apArg1->u44 = apThis->u44;
	unsigned int v0 = apThis->u48;
	apArg1->u48 = v0;
}
}   // namespace f4m_141c802f0

// @f4 0x141c80340
namespace f4m_141c80340 {
// NiPSysFieldModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, the field object link, magnitude, attenuation and max distance, and
// keeps the squared max distance.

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
struct NiPSysFieldModifier
{
	char pad00[0x38];
	float magnitude;        // +0x38
	float attenuation;      // +0x3C
	bool useMaxDistance;    // +0x40
	char pad41[3];
	float maxDistance;      // +0x44
	float maxDistanceSqr;   // +0x48
};

void FUN_141c64e40(NiPSysFieldModifier* self, NiStream* stream);

void FUN_141c80340(NiPSysFieldModifier* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	FUN_141bb9fe0(stream);
	StreamRead(stream, &self->magnitude, 4);
	StreamRead(stream, &self->attenuation, 4);
	char value;
	StreamRead(stream, &value, 1);
	self->useMaxDistance = value != 0;
	StreamRead(stream, &self->maxDistance, 4);
	self->maxDistanceSqr = self->maxDistance * self->maxDistance;
}
}   // namespace f4m_141c80340

// @f4 0x141c80410
namespace f4m_141c80410 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
};

unsigned __int64 FUN_141c64ee0();
unsigned __int64 FUN_141bba1a0(unsigned __int64);

void FUN_141c80410(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_141c64ee0();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_141bba1a0(auiArg1);
	unsigned __int64 v1 = r1;
	apThis->u30 = v1;
}
}   // namespace f4m_141c80410

// @f4 0x141c80450
namespace f4m_141c80450 {
void FUN_141c64f10();

void FUN_141c80450(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141c80450

// @f4 0x141c80460
namespace f4m_141c80460 {
// src: modding community (NiBinaryStream: Write in slot 6, absolute position at 0x08)
class NiBinaryStream
{
public:
    virtual void     Unk00();
    virtual void     Unk01();
    virtual void     Unk02();
    virtual void     Unk03();
    virtual void     Unk04();
    virtual void     Unk05();
    virtual uint64_t Write(const void* buffer, uint32_t bytes); // slot 6

    uint64_t absolutePosition; // 0x08
};

// Writes one value and advances the stream's position.
template <class T>
inline void SaveBinary(NiBinaryStream* stream, const T& value)
{
    stream->absolutePosition += stream->Write(&value, sizeof(T));
}

// src: modding community (NiStream: SaveLinkID in slot 11, the output stream at 0x3A0)
class NiStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void SaveLinkID(void* object); // slot 11

    uint8_t         unk008[0x398];
    NiBinaryStream* output; // 0x3A0
};

// src: RTTI
class NiPSysFieldModifier
{
public:
    void SaveBinary_141c80460(NiStream* stream);

    uint8_t unk00[0x30];
    void*   fieldObject;  // 0x30
    float   magnitude;    // 0x38
    float   attenuation;  // 0x3C
    bool    useMaxDistance; // 0x40
    uint8_t unk41[3];
    float   maxDistance;  // 0x44
};

void FUN_141c64f60(NiPSysFieldModifier* modifier, NiStream* stream); // NiPSysModifier::SaveBinary

// Virtual slot 30 (SaveBinary): the base part, the field object link, then the field settings.
void NiPSysFieldModifier::SaveBinary_141c80460(NiStream* stream)
{
    FUN_141c64f60(this, stream);
    stream->SaveLinkID(fieldObject);
    SaveBinary(stream->output, magnitude);
    SaveBinary(stream->output, attenuation);
    uint8_t useMax = useMaxDistance;
    SaveBinary(stream->output, useMax);
    SaveBinary(stream->output, maxDistance);
}
}   // namespace f4m_141c80460

// @f4 0x141c805c0
namespace f4m_141c805c0 {
struct FixedString
{
    const char* text;
};

struct SceneObject;
class NiPSysFieldModifier;

FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41e60(FixedString* string);
void FUN_141c651d0(NiPSysFieldModifier* modifier, const FixedString* name, uint32_t order);

class NiPSysFieldModifier
{
public:
    virtual ~NiPSysFieldModifier();

    NiPSysFieldModifier(SceneObject* object, float strength, float falloff, bool limited, float radius)
        : fieldObject(object), magnitude(strength), attenuation(falloff),
          useMaxDistance(limited), maxDistance(radius), maxDistanceSquared(radius * radius)
    {
    }

    NiPSysFieldModifier* FUN_141c805c0(const char* name, SceneObject* object, float strength,
                                     float falloff, bool limited, float radius);

private:
    FixedString name;
    uint32_t order;
    void* particleSystem;
    bool active;
    void* modifierState;
    SceneObject* fieldObject;
    float magnitude;
    float attenuation;
    bool useMaxDistance;
    float maxDistance;
    float maxDistanceSquared;
};

NiPSysFieldModifier* NiPSysFieldModifier::FUN_141c805c0(
    const char* name, SceneObject* object, float strength, float falloff, bool limited, float radius)
{
    FixedString fieldName;
    FUN_141c651d0(this, FUN_141b41d40(&fieldName, name), 4000);
    FUN_141b41e60(&fieldName);
    this->NiPSysFieldModifier::NiPSysFieldModifier(object, strength, falloff, limited, radius);
    return this;
}
}   // namespace f4m_141c805c0

// @f4 0x141c80650
namespace f4m_141c80650 {
// NiPSysFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141c65080(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void FUN_141c80650(NiPSysFieldModifier* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysFieldModifier* dest = (NiPSysFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c80650

// @f4 0x141c80760
namespace f4m_141c80760 {
#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned char u40;
	char pad41[0x3];
	unsigned __int64 u44;
};
#pragma pack(pop)
void FUN_141c65180(Object* apThis);
extern void* DAT_142e2d4e8[];

Object* FUN_141c80760(Object* apThis)
{
	FUN_141c65180(apThis);
	apThis->pVtable = DAT_142e2d4e8;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u44 = 0;
	return apThis;
}
}   // namespace f4m_141c80760

// @f4 0x141c807a0
namespace f4m_141c807a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c807a0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c807a0

// @f4 0x141c80800
namespace f4m_141c80800 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c3b8;

class NiPSysFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldModifier::GetRTTI() const
{
    return &DAT_145c0c3b8;
}
}   // namespace f4m_141c80800

// @f4 0x141c80810
namespace f4m_141c80810 {
void FUN_141c647e0();

void FUN_141c80810(void)
{
    FUN_141c647e0();
    return;
}
}   // namespace f4m_141c80810

// @f4 0x141c80820
namespace f4m_141c80820 {
struct Stream
{
    uint8_t streamState[0x200];
    uint32_t version;
};

void FUN_141c64820(void* record, Stream* stream);
void FUN_141bb9fe0(Stream* stream);

void FUN_141c80820(void* record, Stream* stream)
{
    FUN_141c64820(record, stream);
    if (stream->version < 0x0a010068)
        return FUN_141bb9fe0(stream);
}
}   // namespace f4m_141c80820

// @f4 0x141c80860
namespace f4m_141c80860 {
// Reference: saved FNV nipsysmodifieractivectlr.cpp; sibling worker-1 task-0865 retained separately read-only as sibling-0865-reference.cpp. Target allocation/constructor independently checked.
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
struct Ref{virtual void v0();virtual void DeleteThis();long count;Ref* FUN_141c349e0(void*);};struct Stream{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;unsigned version;void* FUN_141bba1a0();};struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;Ref* reference;void FUN_141c64870(Stream*);void FUN_141c80860(Stream*);};void Object::FUN_141c80860(Stream* stream){FUN_141c64870(stream);if(stream->version>=0xa010068)return;void* source=stream->FUN_141bba1a0();if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);Ref* result=(Ref*)DAT_1438cc980.FUN_141b0efd0(0x38,0,false);if(result)result=result->FUN_141c349e0(source);Ref* old=reference;if(old!=result){if(result)_InterlockedIncrement(&result->count);reference=result;if(old && !_InterlockedDecrement(&old->count))old->DeleteThis();}}
}   // namespace f4m_141c80860

// @f4 0x141c80910
namespace f4m_141c80910 {
void FUN_141c64880();

void FUN_141c80910(void)
{
    FUN_141c64880();
    return;
}
}   // namespace f4m_141c80910

// @f4 0x141c80920
namespace f4m_141c80920 {
void FUN_141c64890();

void FUN_141c80920(void)
{
    FUN_141c64890();
    return;
}
}   // namespace f4m_141c80920

// @f4 0x141c80930
namespace f4m_141c80930 {
void FUN_141c648d0();

void FUN_141c80930(void)
{
    FUN_141c648d0();
    return;
}
}   // namespace f4m_141c80930

// @f4 0x141c80940
namespace f4m_141c80940 {
// src: RTTI (NiPSysModifierActiveCtlr, virtual function slot 42)
extern float DAT_142e1cc08;

struct NiPSysModifierActiveCtlr {
    void* vtable;          // 0x00
    uint32_t unk08;        // 0x08
    uint32_t unk0C;        // 0x0c
    uint16_t flags;        // 0x10
    uint8_t pad12[0x1e];   // 0x12..0x2f
    float value30;         // 0x30
    void* ptr38;           // 0x38
    uint8_t pad40[0x8];    // 0x40..0x47
    void* ptr48;           // 0x48
};

bool FUN_141c25c70(void* self, float value);

void FUN_141c80940(NiPSysModifierActiveCtlr* self, void* arg)
{
    unsigned char active = (self->flags >> 5) & 1;
    if (active) {
        self->value30 = DAT_142e1cc08;
    } else {
        if (FUN_141c25c70(self, *reinterpret_cast<float*>(arg))) {
            void* obj = self->ptr48;
            if (!obj) return;
            void** vt = *reinterpret_cast<void***>(obj);
            if (!reinterpret_cast<unsigned char(*)(void*)>(vt[0x1c8 / 8])(obj)) return;
        }
    }

    void* obj = self->ptr48;
    if (!obj) return;
    void** vt = *reinterpret_cast<void***>(obj);
    unsigned char local;
    if (reinterpret_cast<unsigned char(*)(void*, float, void*, void*)>(vt[0x168 / 8])(obj, self->value30, self->ptr38, &local)) {
        void** vt2 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, unsigned int)>(vt2[0x210 / 8])(self, local);
    }
}
}   // namespace f4m_141c80940

// @f4 0x141c809d0
namespace f4m_141c809d0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* FUN_141c341c0(void* self, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141c809d0 {
    void** vtable;
};

extern "C" void* FUN_141c809d0(Cls_141c809d0* self)
{
    uint8_t local;
    reinterpret_cast<void(*)(Cls_141c809d0*, uint8_t*)>(self->vtable[0x41])(self, &local);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false);
    if (mem != nullptr) {
        return FUN_141c341c0(mem, local);
    }
    return nullptr;
}
}   // namespace f4m_141c809d0

// @f4 0x141c80a40
namespace f4m_141c80a40 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t DAT_145c0b928[];
void FUN_141c342f0(uint64_t, uint64_t);

void FUN_141c80a40(int64_t *argument1,int64_t *argument2)

{
  bool value1;
  int64_t value2;
  int64_t *value3;
  uint8_t auStackX_8 [8];
  
  if (argument2 == (int64_t *)0x0) {
    value3 = (int64_t *)0x0;
  }
  else {
    for (value2 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2)); value2 != 0;
        value2 = *(int64_t *)(value2 + 8)) {
      if (value2 == reinterpret_cast<uintptr_t>(DAT_145c0b928)) {
        value1 = true;
        goto finish;
      }
    }
    value1 = false;
finish:
    value3 = (int64_t *)0x0;
    if (value1) {
      value3 = argument2;
    }
  }
  (*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x208)))((uint64_t)(argument1), (uint64_t)(auStackX_8));
  FUN_141c342f0((uint64_t)(value3),(uint64_t)(auStackX_8[0]));
  return;
}
}   // namespace f4m_141c80a40

// @f4 0x141c80ad0
namespace f4m_141c80ad0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);
void* FUN_141b0efd0(MemoryManager* pool, int size, int flags, int reserved);
void FUN_141c31560(void* slot, uint8_t flag, float value, uint8_t extra);

void FUN_141c80ad0(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, 0);
    if (slot != NULL)
        FUN_141c31560(slot, flag, value, extra);
}
}   // namespace f4m_141c80ad0

// @f4 0x141c80b40
namespace f4m_141c80b40 {
struct FixedString
{
    const char* text;
};

struct ParticleModifierController
{
    const void* dispatch;
};

extern const void* DAT_142e2d698[];

FixedString* FUN_141b41d40(FixedString* copy, const FixedString& name);
void FUN_141b41e60(FixedString* name);
void FUN_141c64bb0(ParticleModifierController* controller, FixedString* name);

ParticleModifierController* FUN_141c80b40(ParticleModifierController* controller, const FixedString& modifierName)
{
    FixedString name;
    FUN_141c64bb0(controller, FUN_141b41d40(&name, modifierName));
    FUN_141b41e60(&name);
    controller->dispatch = DAT_142e2d698;
    return controller;
}
}   // namespace f4m_141c80b40

// @f4 0x141c80b90
namespace f4m_141c80b90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2d698[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c80b90();
};
// Base class constructor.
void FUN_141c64c10(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c80b90()
{
    FUN_141c64c10(this);
    vftable = DAT_142e2d698;
    return this;
}
}   // namespace f4m_141c80b90

// @f4 0x141c80bc0
namespace f4m_141c80bc0 {
// FUN_141c80bc0: calls virtual function 46 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c80bc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();  // 170
};

struct Object_141c80bc0 {
    uint64_t unk00;  // 00

    void FUN_141c80bc0(Inner_141c80bc0* a_object);
};

void Object_141c80bc0::FUN_141c80bc0(Inner_141c80bc0* a_object)
{
    a_object->Unk2E();
}
}   // namespace f4m_141c80bc0

// @f4 0x141c80bd0
namespace f4m_141c80bd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c80bd0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c80bd0

// @f4 0x141c80c30
namespace f4m_141c80c30 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c3d0;

class NiPSysModifierBoolCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierBoolCtlr::GetRTTI() const
{
    return &DAT_145c0c3d0;
}
}   // namespace f4m_141c80c30

// @f4 0x141c80c40
namespace f4m_141c80c40 {
uint64_t FUN_141b949a0();
class DispatchInterface141c80c40_40 {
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
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c80c40_6a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_141c80c40(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141b949a0();
    const uint32_t value291 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    *reinterpret_cast<uint32_t*>(arg2 + 0x10) = value291;
    const uint8_t value351 = *reinterpret_cast<const uint8_t*>(arg1 + 0x14);
    *reinterpret_cast<uint8_t*>(arg2 + 0x14) = static_cast<uint8_t>(static_cast<uint32_t>(value351));
    const uint8_t value421 = *reinterpret_cast<const uint8_t*>(arg1 + 0x15);
    *reinterpret_cast<uint8_t*>(arg2 + 0x15) = static_cast<uint8_t>(static_cast<uint32_t>(value421));
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (!(value491 == 0)) {
        const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value491);
        const uint64_t callResult641 = reinterpret_cast<DispatchInterface141c80c40_40*>(value491)->Invoke(arg3);
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
        if (!(value701 == callResult641)) {
            if (!(callResult641 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult641)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x38) = callResult641;
            if (!(value701 == 0)) {
                const uint32_t atomicValue971 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value701)->value));
                if (!(atomicValue971 != 0)) {
                    const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(value701);
                    reinterpret_cast<DispatchInterface141c80c40_6a*>(value701)->Invoke();
                }
            }
        }
    }
}
}   // namespace f4m_141c80c40

// @f4 0x141c80cd0
namespace f4m_141c80cd0 {
// NiPSysCollider::LoadBinary (vtable slot 27): loads the base object data,
// the bounce factor, the spawn/die flags and three links.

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
struct NiPSysCollider
{
	char pad00[0x10];
	float bounce;         // +0x10
	bool spawnOnCollide;  // +0x14
	bool dieOnCollide;    // +0x15
};

void FUN_141b94a40(NiPSysCollider* self, NiStream* stream);

void FUN_141c80cd0(NiPSysCollider* self, NiStream* stream)
{
	FUN_141b94a40(self, stream);
	StreamRead(stream, &self->bounce, 4);
	char spawn;
	StreamRead(stream, &spawn, 1);
	self->spawnOnCollide = spawn != 0;
	char die;
	StreamRead(stream, &die, 1);
	self->dieOnCollide = die != 0;
	FUN_141bb9fe0(stream);
	FUN_141bb9fe0(stream);
	FUN_141bb9fe0(stream);
}
}   // namespace f4m_141c80cd0

// @f4 0x141c80d90
namespace f4m_141c80d90 {
uint64_t FUN_141b94a50();
uint64_t FUN_141bba1a0(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c80d90_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c80d90(uint64_t arg1, uint64_t arg2)
{
    FUN_141b94a50();
    const uint64_t callResult241 = FUN_141bba1a0(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult241;
    const uint64_t callResult361 = FUN_141bba1a0(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult361;
    const uint64_t callResult481 = FUN_141bba1a0(arg2);
    const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value531 == callResult481) {
        return callResult481;
    } else {
        if (!(callResult481 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult481)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = callResult481;
        if (value531 == 0) {
            return callResult481;
        } else {
            const uint32_t atomicValue801 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value531)->value));
            if (atomicValue801 != 0) {
                return callResult481;
            } else {
                const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value531);
                const uint64_t callResult891 = reinterpret_cast<DispatchInterface141c80d90_59*>(value531)->Invoke();
                return callResult891;
            }
        }
    }
}
}   // namespace f4m_141c80d90

// @f4 0x141c80e00
namespace f4m_141c80e00 {
extern "C" bool FUN_141b94a60(void* self, void* arg);

struct FUN_141c80e00_Sub {
    void* vtable;
};

struct FUN_141c80e00_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    FUN_141c80e00_Sub* unk38;
};

extern "C" bool FUN_141c80e00(FUN_141c80e00_Struct* self, void* arg)
{
    if (!FUN_141b94a60(self, arg)) {
        return false;
    }
    FUN_141c80e00_Sub* sub = self->unk38;
    if (sub != nullptr) {
        typedef void (*VFunc)(FUN_141c80e00_Sub*, void*);
        VFunc func = *reinterpret_cast<VFunc*>(reinterpret_cast<uint8_t*>(sub->vtable) + 0xE8);
        func(sub, arg);
    }
    return true;
}
}   // namespace f4m_141c80e00

// @f4 0x141c80e50
namespace f4m_141c80e50 {
// FUN_141c80e50: 189 bytes, NiPSysCollider, virtual function slot 30 (src: RTTI).

// The byte sink reached through the context object. src: virtual call at +0x30 on the
// object stored at context+0x3a0; its second member accumulates the returned byte count.
struct ColSink {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual size_t Write(const void* data, size_t size) = 0;

    size_t count; // +0x08
};

// The serialization context object (the second argument). src: virtual call at +0x58.
struct ColContext {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void WriteObject(void* object) = 0;

    char pad08[0x398];
    ColSink* sink; // +0x3a0
};

// NiPSysCollider stand-in, only the fields this routine touches.
struct Collider {
    char pad00[0x10];
    int f10;
    unsigned char b14;
    unsigned char b15;
    char pad16[2];
    void* p18;
    char pad20[0x10];
    void* p30;
    void* p38;
};

extern "C" void FUN_141b94a80(void* a, void* b);

inline void WriteByte(ColSink* sink, unsigned char value)
{
    sink->count += sink->Write(&value, 1);
}

void FUN_141c80e50(Collider* self, ColContext* ctx)
{
    ColSink* sink;

    FUN_141b94a80(self, ctx);

    sink = ctx->sink;
    sink->count += sink->Write(&self->f10, 4);

    WriteByte(ctx->sink, self->b14);
    WriteByte(ctx->sink, self->b15);

    ctx->WriteObject(self->p18);
    ctx->WriteObject(self->p30);
    ctx->WriteObject(self->p38);
}
}   // namespace f4m_141c80e50
