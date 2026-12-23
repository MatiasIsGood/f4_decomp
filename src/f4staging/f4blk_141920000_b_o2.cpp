// src/f4staging/f4blk_141920000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14192b060
namespace f4m_14192b060 {
// src: PC_PDB_2019 0x14192b060
//
// hkUFloat8::hkUFloat8: the value is stored through the assignment operator, so
// the constructor only has to hand it the float.

class hkUFloat8
{
public:
	hkUFloat8(float f);
	hkUFloat8& operator=(const float& f);

	unsigned char m_value;   // +0
};

hkUFloat8::hkUFloat8(float f)
{
	*this = f;
}
}   // namespace f4m_14192b060

// @f4 0x14192b150
namespace f4m_14192b150 {
extern float DAT_142c48d60;

struct Object_14192b150 {
    uint32_t flags;             
    uint8_t unk04;              
    uint8_t initialized;        
    uint16_t unk06;             
    uint64_t limit;             
};

void FUN_1416a50f0(void* context, float* value);

Object_14192b150* FUN_14192b150(Object_14192b150* config)
{
    float initial = DAT_142c48d60;
    config->flags = 0x10005;
    FUN_1416a50f0((uint8_t*)config + 4, &initial);
    config->initialized = 0;
    config->limit = 0x7f7fffee;
    return config;
}
}   // namespace f4m_14192b150

// @f4 0x14192b230
namespace f4m_14192b230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkpConstraintData : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x14192b230 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkpConstraintData::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace f4m_14192b230

// @f4 0x14192b280
namespace f4m_14192b280 {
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

void FUN_14192b280(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192b280

// @f4 0x14192b2f0
namespace f4m_14192b2f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_14192b2f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192b2f0

// @f4 0x14192b350
namespace f4m_14192b350 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14192a800(void* self);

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

hkObj* target_14192b350(hkObj* self, uint32_t flags) {
    FUN_14192a800(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x130 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192b350

// @f4 0x14192b6f0
namespace f4m_14192b6f0 {
struct Obj_14192b6f0
{
    int FUN_14192b6f0();
};

int Obj_14192b6f0::FUN_14192b6f0()
{
    return 0x17;
}
}   // namespace f4m_14192b6f0

// @f4 0x14192b700
namespace f4m_14192b700 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xb2];
    unsigned char mb2; // +0xb2
    uint8_t padb3[0xf];
    unsigned char mc2; // +0xc2
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_14192b700(Object* apArg1, Object2* apArg2)
{
    if (apArg1->mc2 == 0)
    {
        if (apArg1->mb2 == 0)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_14192b700

// @f4 0x14192b730
namespace f4m_14192b730 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_14192b730(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0xc0, apArg2);
}
}   // namespace f4m_14192b730

// @f4 0x14192b770
namespace f4m_14192b770 {
class hkpFixedConstraintData
{
public:
    void FUN_14192b770(float maxImpulse);

    char m_constraintData[184];
    float m_maxAngularImpulse; // in m_atoms (angular motor/friction atom)
};

// Stores the most angular impulse the fixed constraint may apply.
// (The 2019 symbols put getMaximumAngularImpulse here, but this code is a setter.)
void hkpFixedConstraintData::FUN_14192b770(float maxImpulse)
{
    m_maxAngularImpulse = maxImpulse;
}
}   // namespace f4m_14192b770

// @f4 0x14192b780
namespace f4m_14192b780 {
struct Object;

struct Object
{
    uint8_t pad0[0xb4];
    float mb4; // +0xb4
};


float FUN_14192b780(Object* apArg1)
{
    return apArg1->mb4;
}
}   // namespace f4m_14192b780

// @f4 0x14192b790
namespace f4m_14192b790 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    float mb8; // +0xb8
};


float FUN_14192b790(Object* apArg1)
{
    return apArg1->mb8;
}
}   // namespace f4m_14192b790

// @f4 0x14192b7a0
namespace f4m_14192b7a0 {
// src: PC_PDB_2019 0x14192b7a0
// hkpFixedConstraintData::setBodyToNotify

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();

private:
    unsigned char m_state[0x18];    // 0x08, state of the base constraint data
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        unsigned char m_state[0xA3];        // 0x00
        unsigned char m_bodyToNotify;       // 0xA3
    };

    virtual void reservedSlot();
    virtual void setBodyToNotify(int bodyIdx);

private:
    Atoms m_atoms;                      // 0x20
};

void hkpFixedConstraintData::setBodyToNotify(int bodyIdx)
{
    m_atoms.m_bodyToNotify = 1 << bodyIdx;
}
}   // namespace f4m_14192b7a0

// @f4 0x14192b7c0
namespace f4m_14192b7c0 {
struct Object_14192b7c0
{
    uint8_t unk00[0xc3];   
    uint8_t flags;         
};

uint32_t FUN_14192b7c0(Object_14192b7c0* obj)
{
    return obj->flags >> 1;
}
}   // namespace f4m_14192b7c0

// @f4 0x14192b7d0
namespace f4m_14192b7d0 {
struct StateObject_14192b7d0
{
    char pad00[0xb2];
    uint8_t unkB2;
    char padB3[0xc2 - 0xb3];
    uint8_t unkC2;
};

void FUN_14192b7d0(StateObject_14192b7d0* object, int mode)
{
    if (mode != 0)
    {
        if (--mode != 0)
            return;
        object->unkB2 = (uint8_t)mode;
        object->unkC2 = 1;
    }
    else
    {
        object->unkB2 = 1;
        object->unkC2 = 0;
    }
}
}   // namespace f4m_14192b7d0

// @f4 0x14192b800
namespace f4m_14192b800 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xcc];
    int mcc; // +0xcc
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


Object2* FUN_14192b800(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    int value = apArg1->mcc;
    apArg2->m0 = 0;
    apArg3->m0 = value;
    return apArg2;
}
}   // namespace f4m_14192b800

// @f4 0x14192b820
namespace f4m_14192b820 {
// The clamp bound is the shared one-float constant at this address.
extern float DAT_142c48d60;

// A local pointer to a volatile float keeps the parameter's spill/reload visible.
// The volatile qualification lives in this typedef, outside the function body.
typedef float volatile volatile_float;

// Minimal stand-in for hkpFixedConstraintData (Q5 debt): only the field the
// function touches is given a meaningful name.
struct hkpFixedConstraintData
{
    __int64 m_q00;
    __int64 m_q08;
    __int64 m_q10;
    __int64 m_q18;
    __int64 m_q20;
    __int64 m_q28;
    __int64 m_q30;
    __int64 m_q38;
    __int64 m_q40;
    __int64 m_q48;
    __int64 m_q50;
    __int64 m_q58;
    __int64 m_q60;
    __int64 m_q68;
    __int64 m_q70;
    __int64 m_q78;
    __int64 m_q80;
    __int64 m_q88;
    __int64 m_q90;
    __int64 m_q98;
    __int64 m_qa0;
    __int64 m_qa8;
    __int64 m_qb0;
    __int64 m_qb8;
    __int64 m_qc0;
    float m_qc8;
    float m_inertiaStabilizationFactor;
};

// src: PC_PDB_2019 0x14192b820
int* FUN_14192b820(hkpFixedConstraintData* object, int* result, float value)
{
    float one = DAT_142c48d60;
    float zero = 0.0f;
    float tmp = value;
    volatile_float* source = &tmp;
    __m128 v = _mm_set_ss(*source);

    *result = 0;
    __m128 larger = _mm_max_ss(v, _mm_load_ss(&zero));
    __m128 clamped = _mm_min_ss(larger, _mm_load_ss(&one));
    _mm_store_ss(&object->m_inertiaStabilizationFactor, clamped);
    return result;
}
}   // namespace f4m_14192b820

// @f4 0x14192b8a0
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_REAL_HIGH")
#pragma push_macro("HK_REAL_MAX")
namespace f4m_14192b8a0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    long m_memSizeAndRefCount;
};

// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    HK_FORCE_INLINE void setZero() { m_quad = _mm_setzero_ps(); }
    __m128 m_quad;
};
// A 3x3 matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkMatrix3f {
    HK_FORCE_INLINE void setIdentity()
    {
        m_col0.m_quad = DAT_143828620;
        m_col1.m_quad = DAT_143828630;
        m_col2.m_quad = DAT_143828640;
    }
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation matrix.  src: modding community (Buffout 4 PDB)
struct hkRotationf : public hkMatrix3f {
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    HK_FORCE_INLINE void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    char m_bool;
};
class hkpConstraintMotor;

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
// An unsigned float packed into one byte.  src: modding community (Buffout 4 PDB)
class hkUFloat8 {
public:
    // src: PC_PDB_2019 (bound name)
    hkUFloat8& operator=(const float& fv);
    unsigned char m_value;
};

// The largest float value Havok uses as "no limit", and the square root of it.  src: modding community (Havok
// headers)
#define HK_REAL_MAX 3.40282e+38f
#define HK_REAL_HIGH 1.8446726e+19f

// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    HK_FORCE_INLINE hkEnum& operator=(ENUM e) { m_storage = static_cast<STORAGE>(e); return *this; }
    STORAGE m_storage;
};

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_SET_LOCAL_TRANSLATIONS = 3,
        TYPE_BALL_SOCKET = 5,
        TYPE_2D_ANG = 12,
        TYPE_SETUP_STABILIZATION = 23,
        TYPE_3D_ANG = 24
    };
    // src: modding community (Havok headers)
    enum SolvingMethod {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetupStabilizationAtom() : hkpConstraintAtom(TYPE_SETUP_STABILIZATION)
    {
        m_enabled = false;
        m_maxLinImpulse = HK_REAL_MAX;
        m_maxAngImpulse = HK_REAL_MAX;
        m_maxAngle = HK_REAL_HIGH;
    }
    hkBool m_enabled;                // +02
    float m_maxLinImpulse;           // +04
    float m_maxAngImpulse;           // +08
    float m_maxAngle;                // +0C
};
struct hkp3dAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkp3dAngConstraintAtom() : hkpConstraintAtom(TYPE_3D_ANG) {}
    unsigned char m_padding[14];
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpBallSocketConstraintAtom() : hkpConstraintAtom(TYPE_BALL_SOCKET)
    {
        m_solvingMethod = METHOD_OLD;
        m_bodiesToNotify = 0;
        m_velocityStabilizationFactor = 1.0f;
        m_enableLinearImpulseLimit = false;
        m_breachImpulse = HK_REAL_MAX;
        m_inertiaStabilizationFactor = 0.0f;
    }
    hkEnum<SolvingMethod, unsigned char> m_solvingMethod;   // +02
    unsigned char m_bodiesToNotify;                         // +03
    hkUFloat8 m_velocityStabilizationFactor;                // +04
    hkBool m_enableLinearImpulseLimit;                      // +05
    float m_breachImpulse;                                  // +08
    float m_inertiaStabilizationFactor;                     // +0C
};

// A joint that holds two bodies fixed to each other.  src: PC_PDB_2019 (class name)
class hkpFixedConstraintData {
public:
    // The atoms, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        Atoms();
        hkpSetLocalTransformsConstraintAtom m_transforms;     // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +90
        hkpBallSocketConstraintAtom m_ballSocket;             // +A0
        hkp3dAngConstraintAtom m_ang;                         // +B0
    };
};

// Each atom sets its own defaults.  src: PC_PDB_2019 0x14192b8a0
hkpFixedConstraintData::Atoms::Atoms()
{
}
}   // namespace f4m_14192b8a0
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_REAL_HIGH")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x14192b960
namespace f4m_14192b960 {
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

void FUN_14192b960(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192b960

// @f4 0x14192b9b0
namespace f4m_14192b9b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_14192b9b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192b9b0

// @f4 0x14192baa0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14192baa0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class RefCountBase_b2de {
public:
    virtual ~RefCountBase_b2de();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE RefCountBase_b2de() : m_memSizeAndRefCount(0xffff0001) {}
    long m_memSizeAndRefCount;
};

// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;
// Entries of Havok's vector constant table: the identity quaternion and four copies of the largest real.
// src: reasoned (values read from the game's data; the symbol map has no names for them)
extern const __m128 DAT_143828650;
extern const __m128 DAT_143828660;

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct SimdFloat_b2de {
    __m128 m_real;
};
struct Vec4_b2de {
    HK_FORCE_INLINE void setZero() { m_quad = _mm_setzero_ps(); }
    HK_FORCE_INLINE void operator=(const Vec4_b2de& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE SimdFloat_b2de getW() const { SimdFloat_b2de r; r.m_real = _mm_shuffle_ps(m_quad, m_quad, 0xff); return r; }
    HK_FORCE_INLINE void setW(const SimdFloat_b2de& w)
    {
        m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w.m_real), _MM_SHUFFLE(3, 0, 1, 0));
    }
    __m128 m_quad;
};
// A 3x3 matrix as three columns.  src: modding community (Buffout 4 PDB)
struct Mat3_b2de {
    HK_FORCE_INLINE void setIdentity()
    {
        Mat3_b2de* __restrict d = this;
        d->m_col0.m_quad = DAT_143828620;
        d->m_col1.m_quad = DAT_143828630;
        d->m_col2.m_quad = DAT_143828640;
    }
    Vec4_b2de m_col0;
    Vec4_b2de m_col1;
    Vec4_b2de m_col2;
};
// A quaternion as one vector.  src: modding community (Buffout 4 PDB)
struct Quat_b2de {
    HK_FORCE_INLINE void setIdentity() { m_vec.m_quad = DAT_143828650; }
    Vec4_b2de m_vec;
};
// A symmetric 3x3 matrix: its diagonal and its three off-diagonal values.  src: modding community (Buffout 4 PDB)
struct SymMat3_b2de {
    Vec4_b2de m_diag;
    Vec4_b2de m_offDiag;
};
// A rotation matrix.  src: modding community (Buffout 4 PDB)
struct Rot3_b2de : public Mat3_b2de {
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct Transform_b2de {
    HK_FORCE_INLINE void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
    Rot3_b2de m_rotation;
    Vec4_b2de m_translation;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class SmallBool_b2de {
public:
    HK_FORCE_INLINE SmallBool_b2de() {}
    HK_FORCE_INLINE SmallBool_b2de(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE SmallBool_b2de& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class SmallEnum_b2de {
public:
    HK_FORCE_INLINE SmallEnum_b2de(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct AtomBase_b2de {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_DEFORMABLE_3D_LIN = 25,
        TYPE_DEFORMABLE_3D_ANG = 26
    };
    HK_FORCE_INLINE AtomBase_b2de(AtomType type) : m_type(type) {}
    SmallEnum_b2de<AtomType, unsigned short> m_type;
};
struct __declspec(align(16)) SetLocalTransformsAtom_b2de : public AtomBase_b2de {
    HK_FORCE_INLINE SetLocalTransformsAtom_b2de() : AtomBase_b2de(TYPE_SET_LOCAL_TRANSFORMS) {}
    Transform_b2de m_transformA;       // +10
    Transform_b2de m_transformB;       // +50
};
struct __declspec(align(16)) DeformableLinAtom_b2de : public AtomBase_b2de {
    HK_FORCE_INLINE DeformableLinAtom_b2de() : AtomBase_b2de(TYPE_DEFORMABLE_3D_LIN) { m_offset.setZero(); }
    Vec4_b2de m_offset;                       // +10
    SymMat3_b2de m_yieldStrength;       // +20
    SymMat3_b2de m_ultimateStrength;    // +40
};
struct __declspec(align(16)) DeformableAngAtom_b2de : public AtomBase_b2de {
    HK_FORCE_INLINE DeformableAngAtom_b2de() : AtomBase_b2de(TYPE_DEFORMABLE_3D_ANG) { m_offset.setIdentity(); }
    Quat_b2de m_offset;                    // +10
    SymMat3_b2de m_yieldStrength;       // +20
    SymMat3_b2de m_ultimateStrength;    // +40
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class ConstraintDataBase_b2de : public RefCountBase_b2de {
public:
    HK_FORCE_INLINE ConstraintDataBase_b2de() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};

// A fixed constraint that bends and breaks under load.  src: PC_PDB_2019 (class name)
class hkpDeformableFixedConstraintData : public ConstraintDataBase_b2de {
public:
    // The atoms, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        SetLocalTransformsAtom_b2de m_transforms;   // +00
        DeformableLinAtom_b2de m_lin;               // +90
        DeformableAngAtom_b2de m_ang;               // +F0
    };

    hkpDeformableFixedConstraintData();

    Atoms m_atoms;    // +20
};

// Sets identity frames, no offsets and strengths too large to ever yield.
// src: PC_PDB_2019 0x14192baa0
hkpDeformableFixedConstraintData::hkpDeformableFixedConstraintData()
{
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();

    SymMat3_b2de maxStrength;
    maxStrength.m_diag.m_quad = DAT_143828660;
    maxStrength.m_offDiag.setZero();
    m_atoms.m_lin.m_yieldStrength = maxStrength;
    m_atoms.m_lin.m_ultimateStrength = maxStrength;
    Vec4_b2de& angDiag = m_atoms.m_ang.m_yieldStrength.m_diag;
    const SimdFloat_b2de angW = angDiag.getW();
    m_atoms.m_ang.m_yieldStrength = maxStrength;
    angDiag.setW(angW);
    m_atoms.m_ang.m_ultimateStrength = maxStrength;
}
}   // namespace f4m_14192baa0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14192bbb0
namespace f4m_14192bbb0 {
struct Matrix_14192bbb0
{
    __m128 unk00; 
    __m128 unk10; 
    __m128 unk20; 
    __m128 unk30; 
};

struct Transform_14192bbb0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    Matrix_14192bbb0 unk30; 
    Matrix_14192bbb0 unk70; 
};

void FUN_14192bbb0(Transform_14192bbb0* transform, const Matrix_14192bbb0* first, const Matrix_14192bbb0* second)
{
    transform->unk30 = *first;
    transform->unk70 = *second;
}
}   // namespace f4m_14192bbb0

// @f4 0x14192bc10
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192bc10 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
// src: PC_PDB_2019 0x14192bc10

class hkpDeformableFixedConstraintData
{
public:
    void setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform, const hkTransformf& pivotA, const hkTransformf& pivotB);

    char m_pad0[0x30];
    hkTransformf m_transformA;     // 0x30
    hkTransformf m_transformB;     // 0x70
    char m_pad1[0x10];
    hkVector4f m_linOffset;       // 0xc0
    char m_pad2[0x50];
    hkQuaternionf m_angOffset;     // 0x120
};

__forceinline void SetMulInverseMul_14192bc10(hkTransformf& t, const hkTransformf& a, const hkTransformf& b) { t._setMulInverseMul(a, b); }
void hkpDeformableFixedConstraintData::setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform, const hkTransformf& pivotA, const hkTransformf& pivotB)
{
    const hkTransformf& pA = pivotA;
    SetMulInverseMul_14192bc10(m_transformA, bodyATransform, pA);
    hkTransformf& tB = m_transformB; tB._setMulInverseMul(bodyBTransform, pivotB);
    hkVector4f d = pivotB.getTranslation(); d.sub(pivotA.getTranslation());
    hkVector4f l; l._setRotatedInverseDir(bodyATransform.getRotation(), d);
    hkRotationf relRotAB;
    relRotAB.setMulInverseMul(pivotA.getRotation(), pivotB.getRotation());
    hkQuaternionf q; q.setAndNormalize(relRotAB);
    m_linOffset.setXYZ_W(l, m_linOffset.getComponent<3>());
    m_angOffset = q;
}
}   // namespace f4m_14192bc10
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
