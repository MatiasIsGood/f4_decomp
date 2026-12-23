// src/f4staging/f4blk_141c70000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <float.h>

// @f4 0x141c7ab10
namespace f4m_141c7ab10 {
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141c81110(NiObject* self, void* cloning);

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

struct Owner_141c7ab10 {
    char pad00[0x40];
    NiObject* field;   // +0x40
};

void FUN_141c7ab10(Owner_141c7ab10* self, NiCloningProcess* cloning)
{
    FUN_141c81110((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c7ab10* dest = (Owner_141c7ab10*)clone;
    if (self->field) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->field, fieldClone);
        dest->field = cloned ? fieldClone : self->field;
    }
}
}   // namespace f4m_141c7ab10

// @f4 0x141c7ac20
namespace f4m_141c7ac20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c79d80();

void FUN_141c7ac20(void)
{
    FUN_141c79d80();
    return;
}
}   // namespace f4m_141c7ac20

// @f4 0x141c7ac30
namespace f4m_141c7ac30 {
extern "C" void* DAT_142c4cc38;
extern "C" volatile long DAT_145c08e70;

struct NiRefObject_141c76b50 {
    void* vtable;
    uint32_t refCount;
    uint32_t pad0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

struct RefCounted_141c76b50 {
    void* vtable;
    volatile long refCount;
};

extern "C" void FUN_141c7ac30(NiRefObject_141c76b50* self)
{
    RefCounted_141c76b50* obj = static_cast<RefCounted_141c76b50*>(self->unk38);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
        }
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141c7ac30

// @f4 0x141c7ac70
namespace f4m_141c7ac70 {
// Base of the reference-counted Gamebryo objects: slot 0 destructor, slot 1 DeleteThis.
struct NiRefCountedTarget
{
    virtual ~NiRefCountedTarget();
    virtual void DeleteThis();
    long refCount;
};

class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

extern const void* DAT_142c4cc38[];
extern long DAT_145c08e70;

// NiPSysSphericalCollider  // src: RTTI
struct NiPSysSphericalCollider
{
    const void* const* vtable;
    long refCount;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiRefCountedTarget* unk38;

    NiPSysSphericalCollider* FUN_141c7ac70(uint32_t flags);
};

// Deleting destructor: drops the held object, falls back to the NiRefObject state, then frees the block when asked.
NiPSysSphericalCollider* NiPSysSphericalCollider::FUN_141c7ac70(uint32_t flags)
{
    NiRefCountedTarget* held = unk38;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->DeleteThis();
    vtable = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141c7ac70

// @f4 0x141c7acf0
namespace f4m_141c7acf0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c308;

class NiPSysSphericalCollider {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysSphericalCollider::GetRTTI() const
{
    return &DAT_145c0c308;
}
}   // namespace f4m_141c7acf0

// @f4 0x141c7ad00
namespace f4m_141c7ad00 {
struct Object_141c7ad00 {
    char unk00[0x48];
    float value;  // 48
};

// src: reasoned; stores the value unless it is negative. Name unknown.
void FUN_141c7ad00(Object_141c7ad00* object, float value)
{
    if (value >= 0.0f) {
        object->value = value;
    }
}
}   // namespace f4m_141c7ad00

// @f4 0x141c7ad10
namespace f4m_141c7ad10 {
// NiPSysTurbulenceFieldModifier::CreateClone (vtable slot 26): makes a new
// modifier on the game heap (memory context 0x3E), copies the base members,
// then copies the frequency and works out the frequency timer from it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80760(void* self) throw();
void FUN_141c802f0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern void* DAT_142e2ca58;  // NiPSysTurbulenceFieldModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c7ad10
{
	explicit ContextSave_FUN_141c7ad10(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysTurbulenceFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	float frequency;       // +0x50
	float frequencyTimer;  // +0x54
	float lastUpdateTime;  // +0x58
	uint32_t pad5C;
};

NiObject* FUN_141c7ad10(NiPSysTurbulenceFieldModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c7ad10 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysTurbulenceFieldModifier), 0, false);
	NiPSysTurbulenceFieldModifier* clone;
	if (memory) {
		FUN_141c80760(memory);
		clone = (NiPSysTurbulenceFieldModifier*)memory;
		clone->frequency = 0.0f;
		clone->vtbl = &DAT_142e2ca58;
		clone->lastUpdateTime = -3.402823466e+38f;
		clone->frequencyTimer = 10000.0f;
	} else
		clone = 0;
	FUN_141c802f0(self, clone, cloning);
	float frequency = self->frequency;
	if (!(frequency >= DAT_142c4caf0)) {
		clone->frequency = frequency;
		clone->frequencyTimer = 10000.0f;
	} else {
		clone->frequency = frequency;
		clone->frequencyTimer = DAT_142c48d60 / frequency;
	}
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c7ad10

// @f4 0x141c7ae80
namespace f4m_141c7ae80 {
// NiPSysTurbulenceFieldModifier::LoadBinary (vtable slot 27): reads the base
// field-modifier data, then the frequency, and works out the frequency timer.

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
    char pad000[0x398];
    NiBinaryStream* istr;
};

struct NiPSysTurbulenceFieldModifier
{
    char pad00[0x50];
    float frequency;       // +0x50
    float frequencyTimer;  // +0x54
};

void FUN_141c80340(NiPSysTurbulenceFieldModifier* self, NiStream* stream);

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;

inline void StreamRead(NiStream* stream, float* value)
{
    NiBinaryStream* s = stream->istr;
    s->absolutePos += s->DoRead(value, 4);
}

void FUN_141c7ae80(NiPSysTurbulenceFieldModifier* self, NiStream* stream)
{
    FUN_141c80340(self, stream);
    StreamRead(stream, &self->frequency);
    float frequency = self->frequency;
    if (!(frequency >= DAT_142c4caf0))
        self->frequencyTimer = 10000.0f;
    else
        self->frequencyTimer = DAT_142c48d60 / frequency;
}
}   // namespace f4m_141c7ae80

// @f4 0x141c7af10
namespace f4m_141c7af10 {
void FUN_141c80410();

void FUN_141c7af10(void)
{
    FUN_141c80410();
    return;
}
}   // namespace f4m_141c7af10

// @f4 0x141c7af20
namespace f4m_141c7af20 {
void FUN_141c80450();

void FUN_141c7af20(void)
{
    FUN_141c80450();
    return;
}
}   // namespace f4m_141c7af20

// @f4 0x141c7af30
namespace f4m_141c7af30 {
struct BinaryStream
{
    virtual void Destroy();
    virtual bool IsValid() const;
    virtual void Seek(int32_t distance);
    virtual size_t Position() const;
    virtual void SetEndianSwap(bool enabled);
    virtual size_t Read(void* data, size_t size);
    virtual size_t Write(const void* data, size_t size);

    size_t bytesTransferred;
};

struct NiStream
{
    BinaryStream* Output() const
    {
        const size_t outputOffset = 0x3a0;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<BinaryStream* const*>(storage + outputOffset);
    }
};

struct NiPSysTurbulenceFieldModifier
{
    const float& Frequency() const
    {
        const size_t frequencyOffset = 0x50;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const float*>(storage + frequencyOffset);
    }

    void FUN_141c7af30(NiStream* stream);
};

void FUN_141c80460(NiPSysTurbulenceFieldModifier* modifier, NiStream* stream);

void NiPSysTurbulenceFieldModifier::FUN_141c7af30(NiStream* stream)
{
    FUN_141c80460(this, stream);
    BinaryStream* output = stream->Output();
    output->bytesTransferred += output->Write(&Frequency(), sizeof(float));
}
}   // namespace f4m_141c7af30

// @f4 0x141c7afd0
namespace f4m_141c7afd0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

extern const void* DAT_142e2ca58[];

struct SavedContext
{
    uint32_t value;
};

// Particle-system turbulence field modifier (RTTI NiPSysTurbulenceFieldModifier).
struct NiPSysTurbulenceFieldModifier
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    float unk54;
    float unk58;
    uint32_t unk5C;

    NiPSysTurbulenceFieldModifier* FUN_141c80760();
};

// Creates a turbulence field modifier in the particle-system memory context.
NiPSysTurbulenceFieldModifier* FUN_141c7afd0()
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x3e;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x60, 0, false);
    NiPSysTurbulenceFieldModifier* object = static_cast<NiPSysTurbulenceFieldModifier*>(memory);
    if (object)
    {
        object->FUN_141c80760();
        object->unk50 = 0;
        object->vtable = DAT_142e2ca58;
        object->unk58 = -FLT_MAX;
        object->unk54 = 10000.0f;
    }
    DAT_146a8c9c0 = saved.value;
    return object;
}
}   // namespace f4m_141c7afd0
