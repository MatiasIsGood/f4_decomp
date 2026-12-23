// src/f4staging/f4blk_141920000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x14192d030
namespace f4m_14192d030 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_14192d030(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0x90, apArg2);
}
}   // namespace f4m_14192d030

// @f4 0x14192d050
namespace f4m_14192d050 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void FUN_14192d050(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 3;
    apArg3->m0 = 0x1c;
}
}   // namespace f4m_14192d050

// @f4 0x14192d060
namespace f4m_14192d060 {
uint16_t * FUN_14192d060(uint16_t *argument1)
{
  *argument1 = 4;
  argument1[0x38] = 0xe;
  *(uint8_t *)(argument1 + 0x39) = 1;
  argument1[0x40] = 0xc;
  return argument1;
}
}   // namespace f4m_14192d060

// @f4 0x14192d090
namespace f4m_14192d090 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_14192d090(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14192d090

// @f4 0x14192d0a0
namespace f4m_14192d0a0 {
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

void FUN_14192d0a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192d0a0

// @f4 0x14192d0f0
namespace f4m_14192d0f0 {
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

hkObj* target_14192d0f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192d0f0

// @f4 0x14192d150
namespace f4m_14192d150 {
// addr: 0x14192d150
// src: RTTI hkpStiffSpringConstraintData, constructor; atom layout reasoned from the stored atom type ids

extern void* DAT_142dd5f98[];

struct hkBool_14192d150
{
    hkBool_14192d150(bool b) { m_bool = b; }
    hkBool_14192d150& operator=(bool e) { m_bool = e; return *this; }

    char m_bool;
};

struct hkEnum_14192d150
{
    hkEnum_14192d150(int e) : m_storage((uint16_t)e) {}

    uint16_t m_storage;
};

struct hkVector4_14192d150
{
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

struct hkpConstraintAtom_14192d150
{
    hkpConstraintAtom_14192d150(int type) : m_type(type) {}

    hkEnum_14192d150 m_type;   // 00
};

struct hkpSetLocalTranslationsConstraintAtom_14192d150 : public hkpConstraintAtom_14192d150
{
    hkpSetLocalTranslationsConstraintAtom_14192d150() : hkpConstraintAtom_14192d150(3) {}

    uint8_t pad02[0xe];
    hkVector4_14192d150 m_translationA;     // 10
    hkVector4_14192d150 m_translationB;     // 20
};

struct hkpSetupStabilizationAtom_14192d150 : public hkpConstraintAtom_14192d150
{
    hkpSetupStabilizationAtom_14192d150() : hkpConstraintAtom_14192d150(0x17), m_enabled(false), m_maxLinImpulse(3.40282e38f), m_maxAngImpulse(3.40282e38f), m_maxAngle(1.8446726e19f) {}

    hkBool_14192d150 m_enabled;  // 02
    uint8_t pad03[0x1];
    float m_maxLinImpulse;     // 04
    float m_maxAngImpulse;     // 08
    float m_maxAngle;          // 0C
};

struct hkpStiffSpringConstraintAtom_14192d150 : public hkpConstraintAtom_14192d150
{
    hkpStiffSpringConstraintAtom_14192d150() : hkpConstraintAtom_14192d150(6) {}

    uint8_t pad02[0x2];
    float m_length;            // 04
    float m_maxLength;         // 08
};

struct Atoms_14192d150
{
    hkpSetLocalTranslationsConstraintAtom_14192d150 m_pivots;      // 00
    hkpSetupStabilizationAtom_14192d150 m_setupStabilization;      // 30
    hkpStiffSpringConstraintAtom_14192d150 m_spring;               // 40
    uint8_t pad4C[0x4];
};

struct hkpConstraintData_14192d150
{
    hkpConstraintData_14192d150() : m_memSizeAndRefCount(0xffff0001), m_userData(0) {}

    void* vftable;                 // 00
    uint32_t m_memSizeAndRefCount; // 08
    uint8_t pad0C[0x4];
    uint64_t m_userData;           // 10
    uint8_t pad18[0x8];
};

struct hkpStiffSpringConstraintBase_14192d150 : public hkpConstraintData_14192d150
{
    hkpStiffSpringConstraintBase_14192d150() { vftable = DAT_142dd5f98; }
};

struct hkpStiffSpringConstraintData_14192d150 : public hkpStiffSpringConstraintBase_14192d150
{
    hkpStiffSpringConstraintData_14192d150()
    {
        m_atoms.m_pivots.m_translationA.setZero();
        m_atoms.m_pivots.m_translationB.setZero();
        m_atoms.m_setupStabilization.m_enabled = true;
        m_atoms.m_spring.m_length = 0.0f;
        m_atoms.m_spring.m_maxLength = 0.0f;
    }

    hkpStiffSpringConstraintData_14192d150* FUN_14192d150();

    Atoms_14192d150 m_atoms;       // 20
};

hkpStiffSpringConstraintData_14192d150* hkpStiffSpringConstraintData_14192d150::FUN_14192d150()
{
    this->hkpStiffSpringConstraintData_14192d150::hkpStiffSpringConstraintData_14192d150();
    return this;
}
}   // namespace f4m_14192d150

// @f4 0x14192d1f0
namespace f4m_14192d1f0 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int FUN_14192d1f0()
{
    return 8;
}
}   // namespace f4m_14192d1f0

// @f4 0x14192d200
namespace f4m_14192d200 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_14192d200(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0x4c, apArg2);
}
}   // namespace f4m_14192d200

// @f4 0x14192d220
namespace f4m_14192d220 {
struct hkBool
{
    char m_bool;
};

struct RuntimeInfo
{
    int m_sizeOfExternalRuntime;
    int m_numSolverResults;
};

class hkpStiffSpringConstraintData
{
public:
    void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;
};

// src: PC_PDB_2019 0x14192d220
void hkpStiffSpringConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const
{
    if (wantRuntime.m_bool)
    {
        infoOut.m_numSolverResults = 1;
        infoOut.m_sizeOfExternalRuntime = 8;
    }
    else
    {
        infoOut.m_sizeOfExternalRuntime = 0;
        infoOut.m_numSolverResults = 0;
    }
}
}   // namespace f4m_14192d220

// @f4 0x14192d240
namespace f4m_14192d240 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x2e];
    unsigned short m30; // +0x30
    unsigned char m32; // +0x32
    uint8_t pad33[0x1];
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned short m40; // +0x40
};


Object* FUN_14192d240(Object* apArg1)
{
    apArg1->m0 = 3;
    apArg1->m30 = 0x17;
    (&apArg1->m32)[0] = 0;
    apArg1->m34 = 0x7f7fffee;
    apArg1->m38 = 0x7f7fffee;
    apArg1->m3c = 0x5f7ffff0;
    (&apArg1->m40)[0] = 6;
    return apArg1;
}
}   // namespace f4m_14192d240

// @f4 0x14192d280
namespace f4m_14192d280 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* FUN_14192d280(Object* apArg1)
{
    apArg1->m0 = 3;
    return apArg1;
}
}   // namespace f4m_14192d280

// @f4 0x14192d290
namespace f4m_14192d290 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* FUN_14192d290(Object* apArg1)
{
    apArg1->m0 = 6;
    return apArg1;
}
}   // namespace f4m_14192d290

// @f4 0x14192d2a0
namespace f4m_14192d2a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_14192d2a0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14192d2a0

// @f4 0x14192d2b0
namespace f4m_14192d2b0 {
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

void FUN_14192d2b0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192d2b0

// @f4 0x14192d300
namespace f4m_14192d300 {
// hkpStiffSpringConstraintData::`scalar deleting destructor'  // src: PC_PDB_2019 0x14192d300

extern const unsigned char DAT_142c4a7c0[];  // hkBaseObject::`vftable'
extern unsigned DAT_145b02960;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Allocator vtable (Havok memory allocator interface)
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};

// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

// hkpStiffSpringConstraintData base layout  // src: PDB 1.10.155
struct hkpStiffSpringConstraintData
{
    const unsigned char* vftable;           // +0x00
    char pad[2];                            // +0x08
    unsigned short m_memSizeAndFlags;       // +0x0a (high word of the dword at 0x8)
};

// Restores the base vtable, then frees the object's storage when the flags ask for it.
hkpStiffSpringConstraintData* FUN_14192d300(hkpStiffSpringConstraintData* self, char flags)
{
    self->vftable = DAT_142c4a7c0;
    if ((flags & 1) != 0)
    {
        unsigned int size = 0x70;
        if (self->m_memSizeAndFlags != (unsigned short)0xffff)
            size = self->m_memSizeAndFlags;

        Allocator** router = (Allocator**)TlsGetValue(DAT_145b02960);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace f4m_14192d300

// @f4 0x14192d3b0
namespace f4m_14192d3b0 {
struct Transform_14192d3b0
{
    uint8_t unk00[0x30];   
    __m128 field30;        
    __m128 field40;        
};

void FUN_14192d3b0(Transform_14192d3b0* self, const __m128* a, const __m128* b)
{
    self->field30 = *a;
    self->field40 = *b;
}
}   // namespace f4m_14192d3b0

// @f4 0x14192d3d0
namespace f4m_14192d3d0 {
struct hkpConstraintAtom
{
	unsigned short m_type;
};

struct hkpSetLocalTranslationsConstraintAtom : hkpConstraintAtom
{
	hkVector4f m_translationA;
	hkVector4f m_translationB;
};

class hkpConstraintData
{
public:
	virtual ~hkpConstraintData();
	unsigned char m_padding[24];
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTranslationsConstraintAtom m_pivots;
		unsigned char m_padding[32];
	};

	Atoms m_atoms;

	void setInWorldSpace(hkTransformf const& bodyATransform, hkTransformf const& bodyBTransform, hkVector4f const& pivot);
};

// src: PC_PDB_2019 0x14192d3d0
void hkpBallAndSocketConstraintData::setInWorldSpace(hkTransformf const& bodyATransform, hkTransformf const& bodyBTransform, hkVector4f const& pivot)
{
	m_atoms.m_pivots.m_translationA._setTransformedInversePos(bodyATransform, pivot);
	m_atoms.m_pivots.m_translationB._setTransformedInversePos(bodyBTransform, pivot);
}
}   // namespace f4m_14192d3d0

// @f4 0x14192d490
namespace f4m_14192d490 {
// src: PC_PDB_2019 (hkpBallAndSocketConstraintData), 112 bytes
class hkpBallAndSocketConstraintData {
public:
    virtual int getType() const;
};

// The base constraint data reports type 0.
// src: PC_PDB_2019 0x14192d490
int hkpBallAndSocketConstraintData::getType() const
{
    return 0;
}
}   // namespace f4m_14192d490

// @f4 0x14192d4a0
namespace f4m_14192d4a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x52];
    unsigned char m52; // +0x52
    uint8_t pad53[0xf];
    unsigned char m62; // +0x62
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_14192d4a0(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m62 == 0)
    {
        if (apArg1->m52 == 0)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_14192d4a0

// @f4 0x14192d4c0
namespace f4m_14192d4c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_14192d4c0(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0x50, apArg2);
}
}   // namespace f4m_14192d4c0

// @f4 0x14192d4e0
namespace f4m_14192d4e0 {
struct Obj_14192d4e0
{
    char pad[104];
    float f;
    void FUN_14192d4e0(float v);
};

void Obj_14192d4e0::FUN_14192d4e0(float v)
{
    f = v;
}
}   // namespace f4m_14192d4e0

// @f4 0x14192d4f0
namespace f4m_14192d4f0 {
struct Obj_14192d4f0
{
    char pad[104];
    float f;
    float FUN_14192d4f0();
};

float Obj_14192d4f0::FUN_14192d4f0()
{
    return f;
}
}   // namespace f4m_14192d4f0

// @f4 0x14192d520
namespace f4m_14192d520 {
struct Obj_14192d520
{
    char pad[84];
    float f;
    float FUN_14192d520();
};

float Obj_14192d520::FUN_14192d520()
{
    return f;
}
}   // namespace f4m_14192d520

// @f4 0x14192d530
namespace f4m_14192d530 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkpConstraintData
{
public:
    uint8_t unknown000[0x20];
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    uint8_t unknown020[0x43];
    uint8_t notifiedBodyIndex;
};

void FUN_14192d530(hkpBallAndSocketConstraintData *object, int bodyIdx)
{
    uint8_t mask = 1;
    object->notifiedBodyIndex = mask << bodyIdx;
}
}   // namespace f4m_14192d530

// @f4 0x14192d550
namespace f4m_14192d550 {
// src: PC_PDB_2019 0x14192d550
// hkpBallAndSocketConstraintData::getNotifiedBodyIndex() const
// The notified body index is stored as a one-bit field inside the constraint
// data; extracting it amounts to reading the packed byte and shifting it down.
class hkpBallAndSocketConstraintData {
    // The vtable pointer occupies the first eight bytes; the packed byte
    // holding the bit fields sits at offset 0x63.
    char m_pad[0x63 - 8];
    unsigned char m_packedBodyIndices;

public:
    virtual unsigned char getNotifiedBodyIndex() const;
};

unsigned char hkpBallAndSocketConstraintData::getNotifiedBodyIndex() const {
    return m_packedBodyIndices >> 1;
}
}   // namespace f4m_14192d550

// @f4 0x14192d560
namespace f4m_14192d560 {
// src: PC_PDB_2019 0x14192d560
void FUN_14192d560(void* self, unsigned int n) {
    switch (n) { case 0: *(unsigned char*)((char*)self + 0x52) = 1; *(unsigned char*)((char*)self + 0x62) = 0; break; case 1: *(unsigned char*)((char*)self + 0x52) = 0; *(unsigned char*)((char*)self + 0x62) = 1; break; }
}
}   // namespace f4m_14192d560

// @f4 0x14192d580
namespace f4m_14192d580 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x6c];
    int m6c; // +0x6c
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


Object2* FUN_14192d580(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    int value = apArg1->m6c;
    apArg2->m0 = 0;
    apArg3->m0 = value;
    return apArg2;
}
}   // namespace f4m_14192d580

// @f4 0x14192d5a0
namespace f4m_14192d5a0 {
extern float DAT_142c48d60;

struct Out { int value; };
struct Target { char pad[0x6c]; float value; };

inline float clampval14192d5a0(Out* out, float value, float low, float high)
{
    out->value = 0;
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&value), _mm_load_ss(&low)), _mm_load_ss(&high)));
}

Out* FUN_14192d5a0(Target* self, Out* out, float val)
{
    self->value = clampval14192d5a0(out, val, 0.0f, DAT_142c48d60);
    return out;
}
}   // namespace f4m_14192d5a0

// @f4 0x14192d620
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_REAL_HIGH")
#pragma push_macro("HK_REAL_MAX")
namespace f4m_14192d620 {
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
struct __declspec(align(16)) hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTranslationsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSLATIONS) {}
    hkVector4f m_translationA;       // +10
    hkVector4f m_translationB;       // +20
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

// A ball socket: two pivots held together, free rotation.  src: PC_PDB_2019 (class name)
class hkpBallAndSocketConstraintData {
public:
    // The atoms, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        Atoms();
        hkpSetLocalTranslationsConstraintAtom m_pivots;       // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +30
        hkpBallSocketConstraintAtom m_ballSocket;             // +40
    };
};

// Each atom sets its own defaults.  src: PC_PDB_2019 0x14192d620
hkpBallAndSocketConstraintData::Atoms::Atoms()
{
}
}   // namespace f4m_14192d620
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_REAL_HIGH")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x14192d6a0
namespace f4m_14192d6a0 {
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

void FUN_14192d6a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192d6a0

// @f4 0x14192d6f0
namespace f4m_14192d6f0 {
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

hkObj* target_14192d6f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192d6f0

// @f4 0x14192d7a0
namespace f4m_14192d7a0 {
// src: PC_PDB_2019 0x14192d7a0
// Source: the shared hkPlanarPrelude.h in the f4check kit defines hkMath::quadSin; this is
// that body with its hkSse_* tables replaced by the game's own data symbols.

extern "C" {
extern const __m128 DAT_142db9da0;   // hkSse_sinCoeff0
extern const __m128 DAT_142db9db0;   // hkSse_sinCoeff1
extern const __m128 DAT_142db9dc0;   // hkSse_sinCoeff2
extern const __m128 DAT_142db9dd0;   // hkSse_cosCoeff0
extern const __m128 DAT_142db9de0;   // hkSse_cosCoeff1
extern const __m128 DAT_142db9df0;   // hkSse_cosCoeff2
extern const __m128 DAT_142db9e00;   // hkSse_signMask
extern const __m128 DAT_142db9e40;   // hkSse_fourOverPi
extern const __m128 DAT_142db9e50;   // hkSse_DP1
extern const __m128 DAT_142db9e60;   // hkSse_DP2
extern const __m128 DAT_142db9e70;   // hkSse_DP3
extern const __m128 DAT_142db9e80;   // hkSse_floatOne
extern const __m128 DAT_142db9eb0;   // hkSse_floatHalf
extern const __m128i DAT_142db9ec0;  // hkSse_intOne
}

namespace hkMath {

__m128 quadSin(const __m128& inX)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
    __m128 sign_bit = _mm_and_ps(DAT_142db9e00, inX);

    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);

    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);
    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    sign_bit = _mm_xor_ps(sign_bit, swap_sign_bit);

    __m128 xmm1 = DAT_142db9e50;
    __m128 xmm2 = DAT_142db9e60;
    __m128 xmm3 = DAT_142db9e70;
    xmm1 = _mm_mul_ps(y, xmm1);
    xmm2 = _mm_mul_ps(y, xmm2);
    xmm3 = _mm_mul_ps(y, xmm3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    y = DAT_142db9dd0;
    __m128 z = _mm_mul_ps(x, x);

    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, DAT_142db9de0);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, DAT_142db9df0);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 tmp = _mm_mul_ps(z, DAT_142db9eb0);
    y = _mm_sub_ps(y, tmp);
    y = _mm_add_ps(y, DAT_142db9e80);

    __m128 y2 = DAT_142db9da0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    y2 = _mm_and_ps(poly_mask, y2);
    y = _mm_andnot_ps(poly_mask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, DAT_142db9e80);

    y = _mm_xor_ps(y, sign_bit);

    return y;
}
}  // namespace hkMath
}   // namespace f4m_14192d7a0

// @f4 0x14192d8f0
namespace f4m_14192d8f0 {
extern "C" const __m128 DAT_142db9da0;
extern "C" const __m128 DAT_142db9db0;
extern "C" const __m128 DAT_142db9dc0;
extern "C" const __m128 DAT_142db9dd0;
extern "C" const __m128 DAT_142db9de0;
extern "C" const __m128 DAT_142db9df0;
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e40;
extern "C" const __m128 DAT_142db9e50;
extern "C" const __m128 DAT_142db9e60;
extern "C" const __m128 DAT_142db9e70;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128i DAT_142db9ec0;

namespace hkMath {

__forceinline __m128 quadSinInl_14192d8f0(const __m128& inX) {
    __m128 sign_bit = _mm_and_ps(DAT_142db9e00, inX);
    __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    sign_bit = _mm_xor_ps(swap_sign_bit, sign_bit);

    __m128 xmm1 = _mm_mul_ps(y, DAT_142db9e50);
    __m128 xmm2 = _mm_mul_ps(y, DAT_142db9e60);
    __m128 xmm3 = _mm_mul_ps(y, DAT_142db9e70);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = DAT_142db9dd0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9de0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9df0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, DAT_142db9eb0);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, DAT_142db9e80);

    __m128 y2 = DAT_142db9da0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, DAT_142db9e80);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

// src: PC_PDB_2019 0x14192d8f0
float sin_14192d8f0(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl_14192d8f0(rr));
}

}  // namespace hkMath
}   // namespace f4m_14192d8f0

// @f4 0x14192da40
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14192da40 {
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
    char m_bool;
};
class hkpConstraintMotor;

// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};
// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct __declspec(align(16)) hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_SET_LOCAL_ROTATIONS = 4,
        TYPE_LIN = 7,
        TYPE_LIN_SOFT = 8,
        TYPE_LIN_LIMIT = 9,
        TYPE_2D_ANG = 12
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalRotationsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_ROTATIONS) {}
    hkRotationf m_rotationA;         // +10
    hkRotationf m_rotationB;         // +40
};
struct hkpLinConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinConstraintAtom() : hkpConstraintAtom(TYPE_LIN) {}
    unsigned char m_axisIndex;       // +02
};
struct hkpLinSoftConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinSoftConstraintAtom() : hkpConstraintAtom(TYPE_LIN_SOFT) {}
    unsigned char m_axisIndex;       // +02
    float m_tau;                     // +04
    float m_damping;                 // +08
};
struct hkpLinLimitConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinLimitConstraintAtom() : hkpConstraintAtom(TYPE_LIN_LIMIT) {}
    unsigned char m_axisIndex;       // +02
    float m_min;                     // +04
    float m_max;                     // +08
};
struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkp2dAngConstraintAtom() : hkpConstraintAtom(TYPE_2D_ANG) {}
    unsigned char m_freeRotationAxis;  // +02
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};

// A wheel: a soft limited suspension along one axis and free spin about another.  src: PC_PDB_2019 (class name)
class hkpWheelConstraintData : public hkpConstraintData {
public:
    // The atoms of the wheel, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        hkpSetLocalTransformsConstraintAtom m_suspensionBase;   // +00
        hkpLinLimitConstraintAtom m_lin0Limit;                  // +90
        hkpLinSoftConstraintAtom m_lin0Soft;                    // +A0
        hkpLinConstraintAtom m_lin1;                            // +B0
        hkpLinConstraintAtom m_lin2;                            // +C0
        hkpSetLocalRotationsConstraintAtom m_steeringBase;      // +D0
        hkp2dAngConstraintAtom m_2dAng;                         // +140
    };

    hkpWheelConstraintData();

    Atoms m_atoms;                        // +20
    hkVector4f m_initialAxleInB;          // +170
    hkVector4f m_initialSteeringAxisInB;  // +180
};

// Sets the default wheel: suspension travel of half a unit each way, no softness, identity frames.
// src: PC_PDB_2019 0x14192da40
hkpWheelConstraintData::hkpWheelConstraintData()
{
    m_atoms.m_lin0Limit.m_axisIndex = 0;
    m_atoms.m_lin0Soft.m_axisIndex = 0;
    m_atoms.m_lin1.m_axisIndex = 1;
    m_atoms.m_lin2.m_axisIndex = 2;
    m_atoms.m_lin0Limit.m_min = -0.5f;
    m_atoms.m_lin0Limit.m_max = 0.5f;
    m_atoms.m_lin0Soft.m_tau = 0.0f;
    m_atoms.m_lin0Soft.m_damping = 0.0f;
    m_atoms.m_steeringBase.m_rotationA.setIdentity();
    m_atoms.m_steeringBase.m_rotationB.setIdentity();
    m_atoms.m_suspensionBase.m_transformA.setIdentity();
    m_atoms.m_suspensionBase.m_transformB.setIdentity();
    m_atoms.m_2dAng.m_freeRotationAxis = 0;
}
}   // namespace f4m_14192da40
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14192dba0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192dba0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};
class hkpWheelConstraintData : public hkpConstraintData {
    struct Atoms {
        struct SuspensionBase {
            unsigned short m_type;
            hkTransformf m_transformA, m_transformB;
        } m_suspensionBase;
        char m_lin0Limit[16], m_lin0Soft[16], m_lin1[16], m_lin2[16];
        struct SteeringBase {
            unsigned short m_type;
            hkRotationf m_rotationA, m_rotationB;
        } m_steeringBase;
        char m_2dAng[16];
    } m_atoms;
    hkVector4f m_initialAxleInB, m_initialSteeringAxisInB;
public:
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&,
                         const hkVector4f&, const hkVector4f&, const hkVector4f&);
};

// src: PC_PDB_2019 0x14192dba0
void hkpWheelConstraintData::setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform,
    const hkVector4f& pivot, const hkVector4f& axleTmp, const hkVector4f& suspensionAxis, const hkVector4f& steeringAxisTmp)
{
    hkVector4f axle = axleTmp;
    axle.normalize<3>();
    hkVector4f steeringAxis = steeringAxisTmp;
    steeringAxis.normalize<3>();
    hkVector4f pivotAinW;
    pivotAinW.setSub(pivot, bodyATransform.getTranslation());
    m_atoms.m_suspensionBase.m_transformA.getTranslation().setRotatedInverseDir(bodyATransform.getRotation(), pivotAinW);
    hkVector4f pivotBinW;
    pivotBinW.setSub(pivot, bodyBTransform.getTranslation());
    m_atoms.m_suspensionBase.m_transformB.getTranslation().setRotatedInverseDir(bodyBTransform.getRotation(), pivotBinW);
    m_atoms.m_suspensionBase.m_transformA.getRotation().setIdentity();
    m_atoms.m_suspensionBase.m_transformB.getColumn(0).setRotatedInverseDir(bodyBTransform.getRotation(), suspensionAxis);
    hkVector4Util::calculatePerpendicularVector(m_atoms.m_suspensionBase.m_transformB.getColumn(0), m_atoms.m_suspensionBase.m_transformB.getColumn(1));
    m_atoms.m_suspensionBase.m_transformB.getColumn(1).normalize<3>();
    m_atoms.m_suspensionBase.m_transformB.getColumn(2).setCross(m_atoms.m_suspensionBase.m_transformB.getColumn(0), m_atoms.m_suspensionBase.m_transformB.getColumn(1));

    hkRotationf& rotationA = m_atoms.m_steeringBase.m_rotationA;
    hkRotationf& rotationB = m_atoms.m_steeringBase.m_rotationB;
    rotationA.getColumn<0>().setRotatedInverseDir(bodyATransform.getRotation(), axle);
    rotationB.getColumn<0>().setRotatedInverseDir(bodyBTransform.getRotation(), axle);
    m_initialAxleInB = rotationB.getColumn<0>();
    rotationA.getColumn<1>().setRotatedInverseDir(bodyATransform.getRotation(), steeringAxis);
    rotationB.getColumn<1>().setRotatedInverseDir(bodyBTransform.getRotation(), steeringAxis);
    m_initialSteeringAxisInB = rotationB.getColumn<1>();
    rotationA.getColumn<2>().setCross(rotationA.getColumn<0>(), rotationA.getColumn<1>());
    rotationB.getColumn<2>().setCross(rotationB.getColumn<0>(), rotationB.getColumn<1>());
}
}   // namespace f4m_14192dba0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192dee0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace f4m_14192dee0 {
#define hkSse_floatOne DAT_142db9e80
#define hkSse_signMask DAT_142db9e00
#define hkSse_pi DAT_142db9e10
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

// src: PC_PDB_2019 0x14192dee0
// Havok/Physics/Constraint/Data/Wheel/hkpWheelConstraintData.cpp

extern const __m128 DAT_142db9ea0;   // hkMath::hkSse_floatThree
extern const __m128 DAT_142db9eb0;   // hkMath::hkSse_floatHalf

class hkpWheelConstraintData
{
public:
	struct Atoms
	{
		unsigned short m_transformsAtomType;      // +0x00 (0x20)
		unsigned short m_transformsAtomPad;       // +0x02
		unsigned int m_transformsAtomFlags[3];    // +0x04

		hkTransformf m_transformA;                // +0x10 (0x30)
		hkTransformf m_transformB;                // +0x50 (0x70)

		unsigned char m_opaqueAtoms[0x50];        // +0x90 (0xb0)

		hkRotationf m_axleFrameA;                 // +0xe0 (0x100)
		hkRotationf m_axleFrameB;                 // +0x110 (0x130)
		unsigned char m_tail[0x10];               // +0x140 (0x160)
	};

	void setInBodySpace(hkVector4f const& pivotA, hkVector4f const& pivotB, hkVector4f const& axleA,
	                    hkVector4f const& axleB, hkVector4f const& suspensionAxisB,
	                    hkVector4f const& steeringAxisB);

	void* m_vtable;                               // +0x00
	int m_userData;                               // +0x08
	int m_unk0c;                                  // +0x0c
	int m_unk10;                                  // +0x10
	int m_unk14;                                  // +0x14
	int m_unk18;                                  // +0x18
	int m_unk1c;                                  // +0x1c
	Atoms m_atoms;                                // +0x20

	hkVector4f m_initialAxleInB;                  // +0x170
	hkVector4f m_initialSteeringAxisInB;          // +0x180
};

static __forceinline __m128 hkNormalize3f(hkVector4fParameter v, __m128 vZero)
{
	__m128 sq = _mm_mul_ps(v.m_quad, v.m_quad);
	__m128 sum = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0x00));
	sum = _mm_add_ps(sum, _mm_shuffle_ps(sq, sq, 0xaa));

	__m128 inv = _mm_rsqrt_ps(sum);
	__m128 mask = _mm_cmple_ps(sum, vZero);
	__m128 t = _mm_mul_ps(_mm_mul_ps(inv, sum), inv);
	__m128 half = _mm_mul_ps(inv, DAT_142db9eb0);
	__m128 n = _mm_mul_ps(_mm_sub_ps(DAT_142db9ea0, t), half);
	n = _mm_andnot_ps(mask, n);
	return _mm_mul_ps(n, v.m_quad);
}

void hkpWheelConstraintData::setInBodySpace(hkVector4f const& pivotA, hkVector4f const& pivotB,
                                            hkVector4f const& axleA, hkVector4f const& axleB,
                                            hkVector4f const& suspensionAxisB,
                                            hkVector4f const& steeringAxisB)
{
	const __m128 vZero = _mm_setzero_ps();

	m_atoms.m_transformA.getTranslation() = pivotA;
	m_atoms.m_transformB.getTranslation() = pivotB;

	m_atoms.m_transformA.getRotation().setIdentity();

	m_atoms.m_transformB.getColumn(0) = suspensionAxisB;
	hkVector4Util::calculatePerpendicularVector(m_atoms.m_transformB.getColumn(0),
	                                           m_atoms.m_transformB.getColumn(1));
	m_atoms.m_transformB.getColumn(1).normalize3();
	m_atoms.m_transformB.getColumn(2).setCross(m_atoms.m_transformB.getColumn(0),
	                                           m_atoms.m_transformB.getColumn(1));

	hkRotationf& axleFrameA = m_atoms.m_axleFrameA;
	axleFrameA.getColumn(0) = axleA;
	axleFrameA.getColumn(0).normalize3();

	hkRotationf& axleFrameB = m_atoms.m_axleFrameB;
	axleFrameB.getColumn(0) = axleB;
	axleFrameB.getColumn(0).normalize3();
	m_initialAxleInB = axleFrameB.getColumn(0);

	hkVector4Util::calculatePerpendicularVector(axleFrameA.getColumn(0), axleFrameA.getColumn(1));
	axleFrameA.getColumn(1).normalize3();

	axleFrameB.getColumn(1) = steeringAxisB;
	axleFrameB.getColumn(1).normalize3();
	m_initialSteeringAxisInB = axleFrameB.getColumn(1);

	axleFrameA.getColumn(2).setCross(axleFrameA.getColumn(0), axleFrameA.getColumn(1));
	axleFrameB.getColumn(2).setCross(axleFrameB.getColumn(0), axleFrameB.getColumn(1));
}
}   // namespace f4m_14192dee0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")
