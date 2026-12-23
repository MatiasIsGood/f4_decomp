// src/f4staging/f4blk_141c70000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c76a30
namespace f4m_141c76a30 {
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

struct Owner_141c76a30 {
    char pad00[0x40];
    NiObject* field;   // +0x40
};

void FUN_141c76a30(Owner_141c76a30* self, NiCloningProcess* cloning)
{
    FUN_141c81110((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c76a30* dest = (Owner_141c76a30*)clone;
    if (self->field) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->field, fieldClone);
        dest->field = cloned ? fieldClone : self->field;
    }
}
}   // namespace f4m_141c76a30

// @f4 0x141c76b40
namespace f4m_141c76b40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c755e0();

void FUN_141c76b40(void)
{
    FUN_141c755e0();
    return;
}
}   // namespace f4m_141c76b40

// @f4 0x141c76b50
namespace f4m_141c76b50 {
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

extern "C" void FUN_141c76b50(NiRefObject_141c76b50* self)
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
}   // namespace f4m_141c76b50

// @f4 0x141c76b90
namespace f4m_141c76b90 {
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

extern "C" void FUN_141c76b90(NiRefObject_141c76b50* self)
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
}   // namespace f4m_141c76b90

// @f4 0x141c76bd0
namespace f4m_141c76bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141c76bd0(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141c76bd0

// @f4 0x141c76c20
namespace f4m_141c76c20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141c76c20(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141c76c20

// @f4 0x141c76c60
namespace f4m_141c76c60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    Object2* m38; // +0x38
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);

void* FUN_141c76c60(Object* apArg1, int apArg2)
{
    if (apArg1->m38 != 0)
    {
        Object2* value = apArg1->m38;
        if (_InterlockedDecrement((long*)&apArg1->m38->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_141c76c60

// @f4 0x141c76ce0
namespace f4m_141c76ce0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c250;

class NiPSysPlanarCollider {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysPlanarCollider::GetRTTI() const
{
    return &DAT_145c0c250;
}
}   // namespace f4m_141c76ce0

// @f4 0x141c76cf0
namespace f4m_141c76cf0 {
// Stand-in for the class this getter belongs to; only the layout up to the
// returned field is known. src: reasoned (reads the qword at this+0x20).
class Unk_141c76cf0 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;

    uint64_t FUN_141c76cf0();
};

// Returns the 64-bit field at offset 0x20.
uint64_t Unk_141c76cf0::FUN_141c76cf0()
{
    return unk20;
}

static_assert(offsetof(Unk_141c76cf0, unk20) == 0x20, "field at 0x20");
}   // namespace f4m_141c76cf0

// @f4 0x141c76d00
namespace f4m_141c76d00 {
// NiPSysPositionModifier::CreateClone (vtable slot 26): makes a new object on the game
// heap (memory context 0x3E) and copies the base members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c65180(void* self);
void FUN_141c64e00(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2bee8;  // NiPSysPositionModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c76d00
{
	explicit ContextSave_FUN_141c76d00(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysPositionModifier
{
	void* vtbl;
	char pad08[0x30 - 8];
};

NiObject* FUN_141c76d00(NiPSysPositionModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c76d00 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysPositionModifier), 0, false);
	NiPSysPositionModifier* clone;
	if (memory) {
		FUN_141c65180(memory);
		clone = (NiPSysPositionModifier*)memory;
		clone->vtbl = &DAT_142e2bee8;
	} else
		clone = 0;
	FUN_141c64e00(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c76d00

// @f4 0x141c76de0
namespace f4m_141c76de0 {
void FUN_141c64e40();

void FUN_141c76de0(void)
{
    FUN_141c64e40();
    return;
}
}   // namespace f4m_141c76de0

// @f4 0x141c76df0
namespace f4m_141c76df0 {
void FUN_141c64ee0();

void FUN_141c76df0(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_141c76df0

// @f4 0x141c76e00
namespace f4m_141c76e00 {
void FUN_141c64f10();

void FUN_141c76e00(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141c76e00

// @f4 0x141c76e10
namespace f4m_141c76e10 {
void FUN_141c64f60();

void FUN_141c76e10(void)
{
    FUN_141c64f60();
    return;
}
}   // namespace f4m_141c76e10

// @f4 0x141c76e20
namespace f4m_141c76e20 {
void FUN_141c64ff0();

void FUN_141c76e20(void)
{
    FUN_141c64ff0();
    return;
}
}   // namespace f4m_141c76e20

// @f4 0x141c76e30
namespace f4m_141c76e30 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e2bee8[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141c65180(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_141c76e30 {
    uint32_t prev;
    AutoTag_141c76e30(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141c76e30() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_141c76e30 {
    void* vtbl;
};

static inline void* GetMemMgr_141c76e30() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiPSysPositionModifier instance under TLS tag 0x3e.
// src: reasoned name
void* Create_NiPSysPositionModifier_141c76e30()
{
    AutoTag_141c76e30 guard(0x3e);
    CreatedObj_141c76e30* obj = (CreatedObj_141c76e30*)FUN_141b0efd0(GetMemMgr_141c76e30(), 0x30, 0, false);
    if (obj) {
        FUN_141c65180(obj);
        obj->vtbl = DAT_142e2bee8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c76e30

// @f4 0x141c76f30
namespace f4m_141c76f30 {
struct Vector3
{
    float x;
    float y;
    float z;

    Vector3 operator*(float scale) const
    {
        Vector3 result = { x * scale, y * scale, z * scale };
        return result;
    }

    Vector3 operator+(const Vector3& other) const
    {
        Vector3 result = { x + other.x, y + other.y, z + other.z };
        return result;
    }
};

struct MotionSample
{
    Vector3 velocity;
    float weight;
    uint32_t flags;
    float lastUpdate;
    uint64_t motionId;
};

struct MotionSource;
struct MotionSourceDispatch
{
    void (*inheritedMethods[45])();
    void (*refresh)(MotionSource* source);
};

struct MotionSource
{
    MotionSourceDispatch* dispatch;
    uint64_t ownerId;
    uint32_t flags;
    uint16_t count;
    uint8_t motionState[0x78];
    MotionSample* samples;
};

bool FUN_141c76f30(void*, float time, MotionSource* source, Vector3* positions)
{
    source->dispatch->refresh(source);
    MotionSample* samples = source->samples;
    for (uint16_t index = 0; index < source->count; ++index)
    {
        MotionSample& sample = samples[index];
        float elapsed = time - sample.lastUpdate;
        Vector3 velocity = sample.velocity;
        if (!(elapsed >= 0.0f))
            elapsed = 0.0f;
        Vector3& position = positions[index];
        velocity.x *= elapsed;
        velocity.y *= elapsed;
        velocity.z *= elapsed;
        position.x = velocity.x + position.x;
        position.y = velocity.y + position.y;
        position.z = velocity.z + position.z;
        sample.lastUpdate = time;
    }
    return true;
}
}   // namespace f4m_141c76f30
