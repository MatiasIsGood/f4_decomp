// src/f4staging/f4blk_141f80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141f8c160
namespace f4m_141f8c160 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f8c160)

struct hkMemoryAllocator_141f8c160 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f8c160 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f8c160 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f8c160*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f8c160<Elem_141f8c160>;
}   // namespace f4m_141f8c160

// @f4 0x141f8c1d0
namespace f4m_141f8c1d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141f8c1d0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f8c1d0

// @f4 0x141f8c220
namespace f4m_141f8c220 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f8bb10(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f8c220(hkObj* self, uint32_t flags) {
    FUN_141f8bb10(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f8c220

// @f4 0x141f8c280
namespace f4m_141f8c280 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141f8c280(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f8c280

// @f4 0x141f8c2f0
namespace f4m_141f8c2f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f8c2f0)

struct hkMemoryAllocator_141f8c2f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f8c2f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f8c2f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f8c2f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f8c2f0<Elem_141f8c2f0>;
}   // namespace f4m_141f8c2f0

// @f4 0x141f8c350
namespace f4m_141f8c350 {
// Empty stub: returns immediately without touching any state.
void FUN_141f8c350() {
}
}   // namespace f4m_141f8c350

// @f4 0x141f8c360
namespace f4m_141f8c360 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int FUN_141f8c360(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141f8c360

// @f4 0x141f8c370
namespace f4m_141f8c370 {
// Empty stub: returns immediately without touching any state.
void FUN_141f8c370() {
}
}   // namespace f4m_141f8c370

// @f4 0x141f8c380
namespace f4m_141f8c380 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141f8c380(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141f8c380

// @f4 0x141f8c3b0
namespace f4m_141f8c3b0 {
// The class vtable.  src: RTTI (??_7hclStretchLinkConstraintSet@@6B@)
extern "C" void* DAT_142e8df58[];

// The base constraint-set constructor.  src: traced callee
extern "C" void FUN_141f78270(void* self, uint32_t uSize);

// The stretch link constraint set.  src: RTTI (hclStretchLinkConstraintSet)
struct hclStretchLinkConstraintSet {
    void* m_pVTable;              // +0x00
    uint8_t m_pad08[0x18];
    void* m_pField20;             // +0x20
    uint32_t m_uField28;          // +0x28
    volatile uint32_t m_uField2c; // +0x2c
};

// Initialises the constraint set.  src: RTTI (hclStretchLinkConstraintSet)
hclStretchLinkConstraintSet* FUN_141f8c3b0(hclStretchLinkConstraintSet* self)
{
    FUN_141f78270(self, 2);
    self->m_pVTable = DAT_142e8df58;
    self->m_uField2c = 0x80000000;
    self->m_pField20 = 0;
    self->m_uField28 = 0;
    return self;
}
}   // namespace f4m_141f8c3b0

// @f4 0x141f8c3f0
namespace f4m_141f8c3f0 {
unsigned char* FUN_141f8c3f0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f8c3f0

// @f4 0x141f8c400
namespace f4m_141f8c400 {
class hclStretchLinkConstraintSet;

unsigned int FUN_141f8c400(const hclStretchLinkConstraintSet*)
{
    return 0x1u;
}
}   // namespace f4m_141f8c400

// @f4 0x141f8c500
namespace f4m_141f8c500 {
namespace hclSimClothData {
struct ParticleData {
	float m_mass;
	float m_invMass;
	float m_radius;
	float m_friction;
};
}

struct StretchLink {
	unsigned short particleA;
	unsigned short particleB;
	float restLength;
	float stiffness;
};

// src: PC_PDB_2019 0x141f8c500
void solveStretchLinkBatch(int batchSize, hkVector4f* positions, hclSimClothData::ParticleData const* datas, void const* linkData, hkSimdFloat32 const& constraintStiffness)
{
	const StretchLink* links = (const StretchLink*)linkData;
	for (int i = 0; i < batchSize; i++) {
		const StretchLink* link = &links[i];
		hkSimdFloat32 restLength;
		restLength.setFromFloat(link->restLength);
		hkSimdFloat32 stiffness;
		stiffness.setFromFloat(link->stiffness);
		hkVector4f& posA = positions[link->particleA];
		hkVector4f& posB = positions[link->particleB];
		hkVector4f delta;
		delta.setSub(posB, posA);
		hkSimdFloat32 lenSq = delta.lengthSquared<3>();
		hkSimdFloat32 invLen;
		invLen.m_real = _mm_andnot_ps(_mm_cmple_ps(lenSq.m_real, _mm_setzero_ps()), _mm_rsqrt_ps(lenSq.m_real));
		hkVector4f dir;
		dir.setMul(delta, invLen);
		hkSimdFloat32 diff = restLength - lenSq * invLen;
		hkSimdFloat32 zero;
		zero.m_real = _mm_set1_ps(0.0f);
		diff.setMin(diff, zero);
		hkSimdFloat32 scale = diff * stiffness * constraintStiffness;
		posB.addMul(scale, dir);
	}
}
}   // namespace f4m_141f8c500

// @f4 0x141f8c690
namespace f4m_141f8c690 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c4a7c0[];
}

void FUN_141f8c690(void* self)
{
    *(void**)self = DAT_142c4a7c0;
}
}   // namespace f4m_141f8c690

// @f4 0x141f8c6b0
namespace f4m_141f8c6b0 {
struct Operator_141f8c6b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Activate();
};

// Activates the operator once: calls its fifth virtual function unless bit 0 of +0x10 is set, then sets the bit.
void FUN_141f8c6b0(Operator_141f8c6b0* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (!(bytes[0x10] & 1)) {
        object->Activate();
        bytes[0x10] |= 1;
    }
}
}   // namespace f4m_141f8c6b0

// @f4 0x141f8c6e0
namespace f4m_141f8c6e0 {
void FUN_1414b5ca0(void* context, uint32_t id, uint32_t mask, uint32_t extra);
void FUN_1414b5d60(void* context, uint32_t id, uint32_t mask, uint32_t extra);

struct Object_141f8c6e0
{
    bool IsEnabled() const { return (flags >> 2) & 1; }

    void FUN_141f8c6e0(void* context, bool enable);

    char pad00[0x10];
    uint8_t flags;      // 0x10
    char pad11[3];
    uint32_t id;        // 0x14
};

void Object_141f8c6e0::FUN_141f8c6e0(void* context, bool enable)
{
    if (enable != IsEnabled())
    {
        if (enable)
        {
            FUN_1414b5ca0(context, id, 0x80, 0);
            flags |= 4;
        }
        else
        {
            FUN_1414b5d60(context, id, 0x80, 0);
            flags &= ~4;
        }
    }
}
}   // namespace f4m_141f8c6e0

// @f4 0x141f8c740
namespace f4m_141f8c740 {
void* FUN_1414b5ca0(void* block, uint32_t size, uint32_t alignment, uint32_t flags);

// When bit 2 of the flags at +0x10 is set, runs FUN_1414b5ca0 on the block (the object's size at +0x14, alignment
// 0x80) and returns its result; otherwise returns the block.
void* FUN_141f8c740(const char* object, void* block)
{
    if (object[0x10] & 4) {
        return FUN_1414b5ca0(block, *reinterpret_cast<const uint32_t*>(object + 0x14), 0x80, 0);
    }
    return block;
}
}   // namespace f4m_141f8c740

// @f4 0x141f8c770
namespace f4m_141f8c770 {
void FUN_1414be4e0(void* registry, uint32_t* handle, int first, int second);

// Releases the operator's handle (+0x14) in the registry with FUN_1414be4e0 when it is set, and marks it unset.
void FUN_141f8c770(char* object, void* registry)
{
    uint32_t* handle = reinterpret_cast<uint32_t*>(object + 0x14);
    if (*handle != 0x7FFFFFFF) {
        FUN_1414be4e0(registry, handle, 1, 1);
        *handle = 0x7FFFFFFF;
    }
}
}   // namespace f4m_141f8c770

// @f4 0x141f8c7b0
namespace f4m_141f8c7b0 {
struct Operator_141f8c7b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Step(void* first, float delta);
};

// Unless the operator is disabled (bit 0 of +0x10), advances its time (+0x18) by the step and runs its seventh
// virtual function with the same arguments.
void FUN_141f8c7b0(Operator_141f8c7b0* object, void* first, float delta)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (!(bytes[0x10] & 1)) {
        *reinterpret_cast<float*>(bytes + 0x18) = delta + *reinterpret_cast<float*>(bytes + 0x18);
        object->Step(first, delta);
    }
}
}   // namespace f4m_141f8c7b0

// @f4 0x141f8c7e0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f8c7e0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
struct hknpBodyId {
  unsigned m_value;
};
struct hknpActivationBehavior {
  enum Enum { ACTIVATE, DO_NOT_ACTIVATE };
};
struct hknpThreadSafetyCheck {
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpBody {
  hkTransformf m_transform;
  char collisionAndMotion[80];
};
class hknpWorld {
  char managerHeader[32];
  hkArray<hknpBody> m_bodies;
  char managersAndSignals[1632];
  hknpThreadSafetyCheck m_threadSafetyCheck;

public:
  const hkTransformf &getBodyTransform(hknpBodyId id) {
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.acquireReadAccess();
    const hknpBody &body = m_bodies[id.m_value];
    m_threadSafetyCheck.releaseReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    return body.m_transform;
  }
  const hkVector4f &getBodyLinearVelocity(hknpBodyId) const;
  void setBodyTransform(hknpBodyId, const hkTransformf &,
                        hknpActivationBehavior::Enum);
};
extern void FUN_1416a38f0(hkRotationf *, const hkVector4f &, float);
class hknpGunProjectile {
public:
  static void flyTrue(hknpWorld *, hknpBodyId, float, float);
};
// src: PC_PDB_2019 0x141f8c7e0
void hknpGunProjectile::flyTrue(hknpWorld *npWorld, hknpBodyId bodyId,
                                float minVelocity, float timeStep) {
  hkTransformf trans;
  trans = npWorld->getBodyTransform(bodyId);
  const hkVector4f &velocity = npWorld->getBodyLinearVelocity(bodyId);
  if (velocity.lengthSquared<3>().isGreater(
          hkSimdFloat32::fromFloat(minVelocity * minVelocity))) {
    hkVector4f direction;
    direction.load<4, HK_IO_SIMD_ALIGNED>(&velocity(0));
    direction.normalize<3>();
    hkVector4f cross;
    cross.setCross(direction, trans.getColumn(0));
    hkSimdFloat32 length = cross.length<3>();
    if (length.isGreater(hkSimdFloat32::fromFloat(0.00001f))) {
      cross.normalize<3>();
      hkRotationf rot, finalRot;
      FUN_1416a38f0(&rot, cross, length.getReal() * timeStep * -5.0f);
      finalRot.setMul(rot, trans.getRotation());
      trans.setRotation(finalRot);
      npWorld->setBodyTransform(bodyId, trans,
                                hknpActivationBehavior::DO_NOT_ACTIVATE);
    }
  }
}
}   // namespace f4m_141f8c7e0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f8ca90
namespace f4m_141f8ca90 {
class hknpWorld;

// src: PC_PDB_2019 0x141f8ca90
class hknpGunProjectile
{
public:
    virtual void onDestroy(hknpWorld* npWorld);

private:
    void _destroyBody(hknpWorld* npWorld);
};

// src: PC_PDB_2019 0x141f8ca90
void hknpGunProjectile::onDestroy(hknpWorld* npWorld)
{
    _destroyBody(npWorld);
}
}   // namespace f4m_141f8ca90

// @f4 0x141f8caa0
namespace f4m_141f8caa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

void FUN_141f8c770(Object*);

void FUN_141f8caa0(Object* apArg1)
{
    if (apArg1->m14 != 0x7fffffff)
    {
        FUN_141f8c770(apArg1);
        apArg1->m14 = 0x7fffffff;
    }
}
}   // namespace f4m_141f8caa0

// @f4 0x141f8cad0
namespace f4m_141f8cad0 {
extern const void* const DAT_142ea8e88[];
extern const char DAT_142ea8ef0[];

void FUN_141f8ba60(void* object);
void* FUN_1414c1b50(void* context, uint32_t index);
void FUN_141f8d120(void* signal, void* object, void* callback, const char* name);
void FUN_141f8ccd0();

struct hknpFirstPersonGun
{
    const void* vtable;
    uint8_t pad08[0x38];
};

struct hknpWorld;

struct ProjectileArray
{
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct hknpProjectileGun : hknpFirstPersonGun
{
    int m_maxProjectiles;
    float m_reloadTime;
    float m_reload;
    uint8_t pad4c[4];
    ProjectileArray m_projectiles;
    hknpWorld* m_npWorld;

    hknpProjectileGun(hknpWorld* npWorld);
};

// src: PC_PDB_2019 0x141f8cad0
hknpProjectileGun::hknpProjectileGun(hknpWorld* npWorld)
{
    FUN_141f8ba60(this);
    m_maxProjectiles = 5;
    m_reloadTime = 0.3f;
    vtable = DAT_142ea8e88;
    m_reload = 0.0f;
    (&m_projectiles.capacity)[0] = 0x80000000u;
    m_projectiles.data = nullptr;
    (&m_projectiles.size)[0] = 0;
    m_npWorld = npWorld;
    void* signal = FUN_1414c1b50(npWorld, 3);
    FUN_141f8d120(signal, this, FUN_141f8ccd0, DAT_142ea8ef0);
}
}   // namespace f4m_141f8cad0

// @f4 0x141f8cb50
namespace f4m_141f8cb50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
};

extern unsigned char DAT_142ea8e88[];
void FUN_141f8bac0(void*);

void* FUN_141f8cb50(Object* apArg1)
{
    FUN_141f8bac0(apArg1);
    apArg1->m0 = DAT_142ea8e88;
    apArg1->m5c = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace f4m_141f8cb50

// @f4 0x141f8cb90
namespace f4m_141f8cb90 {
class Allocator_141f8cb90 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141f8cb90 DAT_14382a4d0;
extern void* DAT_142ea8e88;

void FUN_141f8cd60(void* self);
void* FUN_1414c1b50(void* handle, int type);
void FUN_1416a5250(void* target, void* value);
void FUN_141f8bb10(void* self);

struct ProjectileGun_141f8cb90 {
    void* vtable;                 
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* data;                   
    uint32_t unk58;
    int32_t count;                
    uint64_t unk60;
};

void FUN_141f8cb90(ProjectileGun_141f8cb90* self)
{
    self->vtable = &DAT_142ea8e88;
    FUN_141f8cd60(self);

    void* handle = reinterpret_cast<void*>(self->unk60);
    void* result = FUN_1414c1b50(handle, 3);
    FUN_1416a5250(result, self);

    int32_t count = self->count;
    self->unk58 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_141f8cb90* allocator = &DAT_14382a4d0;
        allocator->unk20(self->data, bytes);
    }
    self->data = 0;
    self->count = static_cast<int32_t>(0x80000000u);

    FUN_141f8bb10(self);
}
}   // namespace f4m_141f8cb90

// @f4 0x141f8cc20
namespace f4m_141f8cc20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hknpWorld;
class hkTransformf;

struct hknpBodyId
{
    uint32_t value;
};

class hknpProjectileGun
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058(float, hknpWorld*, hknpBodyId, const hkTransformf&, bool, bool);

    struct Data
    {
        uint8_t unknown008[0x40];
        float timeRemaining;
    };
    Data data;
};

void FUN_141f8cc20(hknpProjectileGun* object, float delta, hknpWorld* world, hknpBodyId body, const hkTransformf& transform, bool first, bool second)
{
    if (object->data.timeRemaining > 0.0f)
        object->data.timeRemaining -= delta;
    object->unknown058(delta, world, body, transform, first, second);
}
}   // namespace f4m_141f8cc20

// @f4 0x141f8cc70
namespace f4m_141f8cc70 {
typedef void (*Callback0V)(void);

void FUN_141f8cc70(int64_t *argument1)
{
  if (*(float *)(argument1 + 9) <= 0.0) {
    *(uint32_t *)(argument1 + 9) = *(uint32_t *)((int64_t)argument1 + 0x44);
                     ((Callback0V)(*(uint64_t *)(*argument1 + 0x50)))();
    return;
  }
  return;
}
}   // namespace f4m_141f8cc70

// @f4 0x141f8cc90
namespace f4m_141f8cc90 {
void FUN_141f8cd60();

void FUN_141f8cc90(void)
{
    FUN_141f8cd60();
    return;
}
}   // namespace f4m_141f8cc90

// @f4 0x141f8cca0
namespace f4m_141f8cca0 {
// src: PC_PDB_2019 0x141f8cca0
// hknpProjectileGun::onUpdate - Havok FirstPerson example gun update hook.
// The projectile gun is a subclass of hknpFirstPersonGun; only the three
// per-frame projectile passes are performed here.

class hknpWorld {
    unsigned __int64 m_unk00;
};

struct hknpBodyId {
    unsigned int m_index;
};

class hkTransformf {
    // hkRotationf m_rotation; hkVector4f m_translation;
};

class hknpProjectileGun {
protected:
    void updateProjectiles(float timeStep);
    void clearHitProjectiles();
    void removeDestroyedProjectiles();

public:
    virtual void onUpdate(float timeStep, hknpWorld* world, hknpBodyId characterBody,
                          const hkTransformf& viewTransform, bool fire, bool fireRmb);
};

void hknpProjectileGun::onUpdate(float timeStep, hknpWorld*, hknpBodyId,
                                 const hkTransformf&, bool, bool)
{
    updateProjectiles(timeStep);
    clearHitProjectiles();
    removeDestroyedProjectiles();
}
}   // namespace f4m_141f8cca0

// @f4 0x141f8ccd0
namespace f4m_141f8ccd0 {
struct hknpEventHandlerInput;
struct hknpBodyId { unsigned int m_serialAndIndex; };

struct hknpEvent
{
	uint8_t unk00[8];
	hknpBodyId m_bodyIds[2];  // 08
};

class hknpWorld;

template <class T> struct hkArray { T* m_data; int m_size; int m_capacityAndFlags; };

class hknpProjectile
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void onHit(hknpWorld* world, const hknpEvent& event);  // 28
	uint8_t unk08[8];
	unsigned char m_flags;   // 10
	uint8_t pad11[3];
	hknpBodyId m_bodyId;     // 14
};

class hknpProjectileGun
{
public:
	void onContactImpulseEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
	uint8_t unk00[0x50];
	hkArray<hknpProjectile*> m_projectiles;  // 50
	hknpWorld* m_world;                      // 60
};

// src: PC_PDB_2019 0x141f8ccd0
void hknpProjectileGun::onContactImpulseEvent(const hknpEventHandlerInput&, const hknpEvent& event)
{
	const hknpBodyId bodyIdA = event.m_bodyIds[0];
	const hknpBodyId bodyIdB = event.m_bodyIds[1];
	for (int i = m_projectiles.m_size - 1; i >= 0; i--) {
		hknpProjectile* projectile = m_projectiles.m_data[i];
		const unsigned int id = projectile->m_bodyId.m_serialAndIndex;
		if (!(projectile->m_flags & 1) && (id == bodyIdA.m_serialAndIndex || id == bodyIdB.m_serialAndIndex))
			projectile->onHit(m_world, event);
	}
}
}   // namespace f4m_141f8ccd0

// @f4 0x141f8cd60
namespace f4m_141f8cd60 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hknpWorld;

class hknpGunProjectile : public hkReferencedObject
{
public:
    void destroy(hknpWorld* world);
};

class hknpFirstPersonGun
{
public:
    virtual ~hknpFirstPersonGun();
    char pad[0x38];
};

class hknpProjectileGun : public hknpFirstPersonGun
{
public:
    void clearProjectiles();

    int m_maxProjectiles;
    float m_reloadTime;
    float m_reload;
    int pad4c;
    hknpGunProjectile** m_projectilesData;
    int m_projectilesSize;
    int m_projectilesCap;
    hknpWorld* m_npWorld;
};

// src: PC_PDB_2019 0x141f8cd60
void hknpProjectileGun::clearProjectiles()
{
    int n = m_projectilesSize;
    for (int i = 0; i < n; i++)
    {
        hknpGunProjectile* p = m_projectilesData[i];
        p->destroy(m_npWorld);
        p->removeReference();
    }
    m_projectilesSize = 0;
}
}   // namespace f4m_141f8cd60

// @f4 0x141f8ce10
namespace f4m_141f8ce10 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hknpWorld;
class hknpGunProjectile {
public:
    void destroy(hknpWorld* world);
    uint8_t m_pad[0x18];
    float m_destroyTime;   // 18
};
class hknpProjectileGun {
public:
    virtual ~hknpProjectileGun();
protected:
    virtual void destroyAgedProjectiles(float time);
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    hkArray<hknpGunProjectile*, hkContainerHeapAllocator> m_projectiles;   // 50
    hknpWorld* m_world;                                                     // 60
};

// src: PC_PDB_2019 0x141f8ce10
void hknpProjectileGun::destroyAgedProjectiles(float time) {
    int n = m_projectiles.getSize();
    for (int i = 0; i < n; i++) {
        hknpGunProjectile* p = m_projectiles[i];
        if (!(time >= p->m_destroyTime))
            p->destroy(m_world);
    }
}
}   // namespace f4m_141f8ce10

// @f4 0x141f8ce80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f8ce80 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeDestroyedProjectiles@hknpProjectileGun@@IEAAXXZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/CharacterControl/Examples/FirstPerson/Guns/hknpProjectileGun.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactImpulseEvent;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
class hknpFirstPersonGun;
class hknpFirstPersonGunBulletListener;
class hknpGunProjectile;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpProjectileGun;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpFirstPersonGun : public hkReferencedObject
{
public:
	enum KeyboardKey {};
	enum Type {};
	hkEnum<hknpFirstPersonGun::Type,unsigned char> m_type;
	hkStringPtr m_name;
	hkEnum<hknpFirstPersonGun::KeyboardKey,unsigned char> m_keyboardKey;
	hkArray<hknpFirstPersonGunBulletListener *,hkContainerHeapAllocator> m_listeners;
	unsigned int m_collisionFilterInfo;
};
class hknpProjectileGun : public hknpFirstPersonGun
{
public:
protected:
	void removeDestroyedProjectiles();
public:
	int m_maxProjectiles;
	float m_reloadTime;
	float m_reload;
	hkArray<hknpGunProjectile *,hkContainerHeapAllocator> m_projectiles;
	hknpWorld* m_npWorld;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpGunProjectile : public hkReferencedObject
{
public:
	enum Flags {};
	hkFlags<hknpGunProjectile::Flags,unsigned char> m_flags;
	hknpBodyId m_bodyId;
	float m_existenceTime;
	hknpProjectileGun* m_gun;
};
struct hknpBodyIdBaseDiscriminant
{
};
// src: PC_PDB_2019 0x141f8ce80
void hknpProjectileGun::removeDestroyedProjectiles()
{
    int numProjectiles = m_projectiles.getSize();
    for (int i = 0; i < numProjectiles; i++)
    {
        hknpGunProjectile* projectile = m_projectiles[i];
        if (projectile->m_flags.get() & 1)
        {
            projectile->removeReference();
            m_projectiles.removeAt(i);
            numProjectiles--;
            i--;
        }
    }
}
}   // namespace f4m_141f8ce80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f8cf30
namespace f4m_141f8cf30 {
struct StepItem;
struct StepContext;

void FUN_141f8c7b0(StepItem* item, StepContext* context, float deltaTime);

// Owner of a list of items stepped together with a shared context.
struct StepGroup
{
    uint8_t header[0x50];
    StepItem** items;      // 0x50
    int itemCount;         // 0x58
    int itemCapacity;      // 0x5c
    StepContext* context;  // 0x60

    void FUN_141f8cf30(float deltaTime);
};

// Steps every item by the elapsed time.
void StepGroup::FUN_141f8cf30(float deltaTime)
{
    int count = itemCount;
    for (int i = 0; i < count; ++i)
        FUN_141f8c7b0(items[i], context, deltaTime);
}
}   // namespace f4m_141f8cf30

// @f4 0x141f8cfa0
namespace f4m_141f8cfa0 {
// Clears bit 1 of the flags (+0x10) of every operator in the object's list (+0x50, count at +0x58).
void FUN_141f8cfa0(const char* object)
{
    int64_t count = *reinterpret_cast<const int*>(object + 0x58);
    for (int64_t i = 0; i < count; ++i) {
        char* item = (*reinterpret_cast<char* const* const*>(object + 0x50))[i];
        item[0x10] &= ~2;
    }
}
}   // namespace f4m_141f8cfa0

// @f4 0x141f8cfd0
namespace f4m_141f8cfd0 {
// Returns the first operator in the object's list (+0x50, count at +0x58) that is not disabled (bit 0 of +0x10), or null.
char* FUN_141f8cfd0(const char* object)
{
    int64_t count = *reinterpret_cast<const int*>(object + 0x58);
    for (int64_t i = 0; i < count; ++i) {
        char* item = (*reinterpret_cast<char* const* const*>(object + 0x50))[i];
        if (!(item[0x10] & 1)) {
            return item;
        }
    }
    return 0;
}
}   // namespace f4m_141f8cfd0
