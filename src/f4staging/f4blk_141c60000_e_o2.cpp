// src/f4staging/f4blk_141c60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141c6e020
namespace f4m_141c6e020 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c048;

class NiPSysColorModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysColorModifier::GetRTTI() const
{
    return &DAT_145c0c048;
}
}   // namespace f4m_141c6e020

// @f4 0x141c6e030
namespace f4m_141c6e030 {
struct FUN_141c6e030_RefObj
{
	virtual void VFunc00();
	virtual void VFunc01();
	volatile long refCount;	// 0x08
	uint32_t unk0C;			// 0x0C
	uint32_t count;			// 0x10
	uint32_t unk14;			// 0x14
	uint8_t *data;			// 0x18
	uint32_t unk20;			// 0x20
	uint8_t elementSize;	// 0x24
	uint8_t unk25;			// 0x25
	uint8_t unk26;			// 0x26
	uint8_t unk27;			// 0x27
};

struct FUN_141c6e030_Object
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	FUN_141c6e030_RefObj *refObj;	// 0x30
	uint32_t firstValue;			// 0x38
	uint32_t lastValue;				// 0x3C
};

void FUN_141c6e030(FUN_141c6e030_Object *self, FUN_141c6e030_RefObj *newRef)
{
	FUN_141c6e030_RefObj *oldRef = self->refObj;
	if (oldRef != newRef) {
		if (newRef) {
			_InterlockedIncrement(&newRef->refCount);
		}
		self->refObj = newRef;
		if (oldRef) {
			if (_InterlockedDecrement(&oldRef->refCount) == 0) {
				oldRef->VFunc01();
			}
		}
	}

	self->firstValue = 0;
	self->lastValue = 0;

	FUN_141c6e030_RefObj *cur = self->refObj;
	if (cur) {
		uint32_t count = cur->count;
		uint8_t stride = cur->elementSize;
		uint8_t *data = cur->data;
		if (count) {
			self->firstValue = *(uint32_t *)data;
			uint32_t lastIndex = count - 1;
			self->lastValue = *(uint32_t *)(data + lastIndex * stride);
		}
	}
}
}   // namespace f4m_141c6e030

// @f4 0x141c6e0a0
namespace f4m_141c6e0a0 {
// NiPSysDragFieldModifier::CreateClone (vtable slot 26): makes a new
// modifier on the game heap (memory context 0x3E), copies the base members,
// then copies the use-direction flag and the direction.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80760(void* self);
void FUN_141c802f0(void* self, void* clone, void* cloning);

struct Point3_FUN_141c6e0a0
{
	float x;
	float y;
	float z;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern const Point3_FUN_141c6e0a0 DAT_145c08da0;  // default direction
extern void* DAT_142e291a8;  // NiPSysDragFieldModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c6e0a0
{
	explicit ContextSave_FUN_141c6e0a0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysDragFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	bool useDirection;                // +0x50
	Point3_FUN_141c6e0a0 direction;   // +0x54
};

NiObject* FUN_141c6e0a0(NiPSysDragFieldModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c6e0a0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysDragFieldModifier), 0, false);
	NiPSysDragFieldModifier* clone;
	if (memory) {
		FUN_141c80760(memory);
		clone = (NiPSysDragFieldModifier*)memory;
		clone->useDirection = false;
		clone->vtbl = &DAT_142e291a8;
		clone->direction.x = DAT_145c08da0.x;
		clone->direction.y = DAT_145c08da0.y;
		clone->direction.z = DAT_145c08da0.z;
	} else
		clone = 0;
	FUN_141c802f0(self, clone, cloning);
	clone->useDirection = self->useDirection;
	clone->direction = self->direction;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c6e0a0

// @f4 0x141c6e1b0
namespace f4m_141c6e1b0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x3];
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x3];
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

void FUN_141c802f0();

void FUN_141c6e1b0(Object* apThis, Arg1* apArg1)
{
	FUN_141c802f0();
	apArg1->u50 = (unsigned char)apThis->u50;
	apArg1->u54 = apThis->u54;
	apArg1->u58 = apThis->u58;
	unsigned int v0 = apThis->u5c;
	apArg1->u5c = v0;
}
}   // namespace f4m_141c6e1b0

// @f4 0x141c6e1f0
namespace f4m_141c6e1f0 {
// NiPSysDragFieldModifier::LoadBinary (vtable slot 27): loads the base
// field-modifier data, the use-direction flag and the direction.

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
struct NiPSysDragFieldModifier
{
	char pad00[0x50];
	bool useDirection;   // +0x50
	char pad51[3];
	NiPoint3 direction;  // +0x54
};

void FUN_141c80340(NiPSysDragFieldModifier* self, NiStream* stream);

void FUN_141c6e1f0(NiPSysDragFieldModifier* self, NiStream* stream)
{
	FUN_141c80340(self, stream);
	char value;
	StreamRead(stream, &value, 1);
	self->useDirection = value != 0;
	FUN_141b8f960(&self->direction, stream);
}
}   // namespace f4m_141c6e1f0

// @f4 0x141c6e260
namespace f4m_141c6e260 {
// src: PC_PDB_2019 0x141c6e260
class NiStream;

class NiPSysDragFieldModifier
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

// The destination is labeled NiPSysFieldModifier::LinkObject, whose declared
// return type conflicts with the registration override.
extern "C" bool FUN_141c80410(NiPSysDragFieldModifier* modifier, NiStream& kStream);

// src: PC_PDB_2019 0x141c6e260
bool NiPSysDragFieldModifier::RegisterStreamables(NiStream& kStream)
{
    return FUN_141c80410(this, kStream);
}
}   // namespace f4m_141c6e260

// @f4 0x141c6e270
namespace f4m_141c6e270 {
void FUN_141c80450();

void FUN_141c6e270(void)
{
    FUN_141c80450();
    return;
}
}   // namespace f4m_141c6e270

// @f4 0x141c6e280
namespace f4m_141c6e280 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
void FUN_141c80460();
void FUN_141b8f9f0(uint64_t, uint64_t);

void FUN_141c6e280(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  uint8_t auStackX_8 [8];

  

  FUN_141c80460();

  auStackX_8[0] = *(uint8_t *)(argument1 + 0x50);

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  FUN_141b8f9f0((uint64_t)(argument1 + 0x54),(uint64_t)(argument2));

  return;

}
}   // namespace f4m_141c6e280

// @f4 0x141c6e360
namespace f4m_141c6e360 {
struct SavedState_141c6e360
{
    unsigned int value;
};

struct Object_141c6e360
{
    const void* vtable;      // 0x00
    uint8_t unk08[0x48];
    uint8_t unk50;
    uint8_t unk51[3];
    float unk54;
    float unk58;
    float unk5c;
};

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern const char DAT_142e291a8;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
void FUN_141c80760(Object_141c6e360* object);

Object_141c6e360* FUN_141c6e360()
{
    SavedState_141c6e360 saved;
    saved.value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x3e;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Object_141c6e360* object = (Object_141c6e360*)FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false);
    if (object)
    {
        FUN_141c80760(object);
        object->unk50 = 0;
        object->vtable = &DAT_142e291a8;
        object->unk54 = DAT_145c08da0;
        object->unk58 = DAT_145c08da4;
        object->unk5c = DAT_145c08da8;
    }
    DAT_146a8c9c0 = saved.value;
    return object;
}
}   // namespace f4m_141c6e360

// @f4 0x141c6e430
namespace f4m_141c6e430 {
uint64_t FUN_141c805c0(float, uint64_t, uint64_t, uint64_t, float, uint8_t, float);

extern unsigned char DAT_142e291a8[];

uint64_t FUN_141c6e430(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5, uint64_t arg6, float arg7, uint64_t arg8, uint64_t arg9)
{
    FUN_141c805c0(arg5, arg2, arg3, arg4, arg5, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg6))), arg7);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e291a8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x50) = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg8)));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg9);
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg9 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg9 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x5c) = value8;
    return arg1;
}
}   // namespace f4m_141c6e430

// @f4 0x141c6e960
namespace f4m_141c6e960 {
// NiPSysDragFieldModifier::ProcessClone (vtable slot 32): the clone takes the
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

struct NiPSysDragFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void FUN_141c6e960(NiPSysDragFieldModifier* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysDragFieldModifier* dest = (NiPSysDragFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c6e960

// @f4 0x141c6ea70
namespace f4m_141c6ea70 {
extern const void* const DAT_142e291a8[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct FieldModifier
{
    const void* dispatch;
    uint8_t modifierState[0x28];
    void* fieldName;
    void* fieldObject;
    bool useMaximumDistance;
    float magnitude;
    float attenuation;
    float maximumDistance;
};

void FUN_141c80760(FieldModifier* modifier);

struct DragFieldModifier : FieldModifier
{
    bool useDirection;
    float directionX;
    float directionY;
    float directionZ;

    DragFieldModifier* FUN_141c6ea70();
};

DragFieldModifier* DragFieldModifier::FUN_141c6ea70()
{
    FUN_141c80760(this);
    useDirection = false;
    dispatch = DAT_142e291a8;
    directionX = DAT_145c08da0;
    directionY = DAT_145c08da4;
    directionZ = DAT_145c08da8;
    return this;
}
}   // namespace f4m_141c6ea70

// @f4 0x141c6ead0
namespace f4m_141c6ead0 {
// The unit scalar used by the clamp.  src: reasoned name
extern "C" const float DAT_142c48d60;

// The fill vector used when the weight reaches one.  src: reasoned name
extern "C" const float DAT_145c08da0;
extern "C" const float DAT_145c08da4;
extern "C" const float DAT_145c08da8;

// A three-component vector.  src: reasoned name
struct Vec3 {
    float x;
    float y;
    float z;
};

// Scales the vector.  src: reasoned name
inline Vec3 operator*(const Vec3& value, float scale)
{
    Vec3 result;
    result.x = value.x * scale;
    result.y = value.y * scale;
    result.z = value.z * scale;
    return result;
}

// One particle: its position at 0, and the time offset at 0x14.
// src: reasoned name
struct Particle {
    Vec3 position;  // 0x00
    float pad0c;    // 0x0c
    float pad10;    // 0x10
    float offset;   // 0x14
    float pad18;    // 0x18
    float pad1c;    // 0x1c
};

// The particle array: a 16-bit count at 0x14 and the data pointer at 0x90.
// src: reasoned name
struct ParticleArray {
    uint8_t pad00[0x14];
    uint16_t count;        // 0x14
    uint8_t pad16[0x90 - 0x16];
    Particle* particles;   // 0x90
};

// The effect that scales the particle positions.  src: reasoned name
struct Effect {
    uint8_t pad00[0x38];
    float scale;   // 0x38
};

// Fades the particle positions towards the array origin.
// src: reasoned name
void Effect_FadeParticles(Effect* self, float value, ParticleArray* array)
{
    uint16_t i = 0;
    if (i >= array->count)
        return;

    const float limit = DAT_142c48d60;

    do {
        Particle* particle = &array->particles[i];

        float weight = value - particle->offset;
        if (!(weight >= 0.0f))
            weight = 0.0f;
        weight = weight * self->scale;

        if (!(weight >= limit)) {
            float scale = limit - weight;
            particle->position = particle->position * scale;
        } else {
            particle->position.x = DAT_145c08da0;
            particle->position.y = DAT_145c08da4;
            particle->position.z = DAT_145c08da8;
        }

        ++i;
    } while (i < array->count);
}
}   // namespace f4m_141c6ead0

// @f4 0x141c6eec0
namespace f4m_141c6eec0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c6e360();

void FUN_141c6eec0(void)
{
    FUN_141c6e360();
    return;
}
}   // namespace f4m_141c6eec0

// @f4 0x141c6eee0
namespace f4m_141c6eee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c6eee0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c6eee0

// @f4 0x141c6ef40
namespace f4m_141c6ef40 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c060;

class NiPSysDragFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysDragFieldModifier::GetRTTI() const
{
    return &DAT_145c0c060;
}
}   // namespace f4m_141c6ef40

// @f4 0x141c6ef50
namespace f4m_141c6ef50 {
// NiPSysDragModifier::CreateClone (vtable slot 26): makes a new modifier on
// the game heap (memory context 0x3E), copies the base modifier members, then
// copies the drag direction, percentage, range and range falloff.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Point3_FUN_141c6ef50
{
	float x;
	float y;
	float z;
};

struct NiObject;
struct NiCloningProcess;

struct NiPSysDragModifier
{
	void* vtbl;
	char pad08[0x30];
	Point3_FUN_141c6ef50 dragAxis;  // +0x38
	float percentage;               // +0x44
	float range;                    // +0x48
	float rangeFalloff;             // +0x4C
};

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysDragModifier* FUN_141c6f9c0(void* memory);
void FUN_141c64e00(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c6ef50
{
	explicit ContextSave_FUN_141c6ef50(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

NiObject* FUN_141c6ef50(NiPSysDragModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c6ef50 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysDragModifier), 0, false);
	NiPSysDragModifier* clone;
	if (memory)
		clone = FUN_141c6f9c0(memory);
	else
		clone = 0;
	FUN_141c64e00(self, clone, cloning);
	clone->dragAxis = self->dragAxis;
	clone->percentage = self->percentage;
	clone->range = self->range;
	clone->rangeFalloff = self->rangeFalloff;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c6ef50
