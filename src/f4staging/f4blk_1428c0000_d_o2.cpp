// src/f4staging/f4blk_1428c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1428cd090
namespace f4m_1428cd090 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428cd090(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428cd090

// @f4 0x1428cd120
namespace f4m_1428cd120 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428cd120(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428cd120

// @f4 0x1428cd140
namespace f4m_1428cd140 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428cd140(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428cd140

// @f4 0x1428cd190
namespace f4m_1428cd190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1428cd190(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1428cd190

// @f4 0x1428cd1d0
namespace f4m_1428cd1d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_1428ca600(void*, int);

void* FUN_1428cd1d0(void* apArg1, int apArg2)
{
    FUN_1428ca600(apArg1, apArg2);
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
}   // namespace f4m_1428cd1d0

// @f4 0x1428cd230
namespace f4m_1428cd230 {
class BSShadowDirectionalLight;

bool FUN_1428cd230(const BSShadowDirectionalLight*)
{
    return true;
}
}   // namespace f4m_1428cd230

// @f4 0x1428cd240
namespace f4m_1428cd240 {
class BSShadowDirectionalLight;

bool FUN_1428cd240(const BSShadowDirectionalLight*)
{
    return true;
}
}   // namespace f4m_1428cd240

// @f4 0x1428cd250
namespace f4m_1428cd250 {
struct Obj {
    char m_pad_0x0[0x580];
    int m_value;
};

void FUN_1428cd250(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1428cd250

// @f4 0x1428cd260
namespace f4m_1428cd260 {
struct Obj {
    char m_pad_0x0[0x11e];
    unsigned char m_value;
};

void FUN_1428cd260(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1428cd260

// @f4 0x1428cd270
namespace f4m_1428cd270 {
struct Obj {
    char m_pad_0x0[0x198];
    unsigned char m_value;
};

void FUN_1428cd270(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1428cd270

// @f4 0x1428cd280
namespace f4m_1428cd280 {
struct XMVECTORF32 {
  union {
    float f[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
struct XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
namespace DirectX {
extern const XMVECTORF32 DAT_142c5aeb0, DAT_142c5aec0, DAT_142c5aed0,
    DAT_142c48f50, DAT_142c5af70;
extern const XMVECTORI32 DAT_142c49380, DAT_142c5af40, DAT_142c5aee0,
    DAT_142c5aef0, DAT_142c5af00;

typedef __m128 XMVECTOR;
typedef const XMVECTOR &FXMVECTOR;

struct XMMATRIX {
  XMVECTOR r[4];
  XMMATRIX() {}
  XMMATRIX(FXMVECTOR r0, FXMVECTOR r1, FXMVECTOR r2, FXMVECTOR r3) {
    r[0] = r0;
    r[1] = r1;
    r[2] = r2;
    r[3] = r3;
  }
  XMMATRIX &operator=(const XMMATRIX &M) {
    r[0] = M.r[0];
    r[1] = M.r[1];
    r[2] = M.r[2];
    r[3] = M.r[3];
    return *this;
  }
};

inline XMVECTOR XMVectorAdd(FXMVECTOR a, FXMVECTOR b) {
  return _mm_add_ps(a, b);
}
inline XMVECTOR XMVectorSubtract(FXMVECTOR a, FXMVECTOR b) {
  return _mm_sub_ps(a, b);
}
inline XMVECTOR XMVectorSelect(FXMVECTOR v1, FXMVECTOR v2, FXMVECTOR control) {
  XMVECTOR t1 = _mm_andnot_ps(control, v1);
  XMVECTOR t2 = _mm_and_ps(v2, control);
  return _mm_or_ps(t1, t2);
}
inline XMVECTOR XMVectorNegate(FXMVECTOR v) {
  XMVECTOR zero;
  zero = _mm_setzero_ps();
  return _mm_sub_ps(zero, v);
}
inline XMMATRIX XMMatrixTranslationFromVector(FXMVECTOR offset) {
  XMMATRIX m;
  m.r[0] = DAT_142c5aeb0.v;
  m.r[1] = DAT_142c5aec0.v;
  m.r[2] = DAT_142c5aed0.v;
  m.r[3] = XMVectorSelect(DAT_142c48f50.v, offset, DAT_142c5af40.v);
  return m;
}
inline XMMATRIX XMMatrixScalingFromVector(FXMVECTOR scale) {
  XMMATRIX m;
  m.r[0] = _mm_and_ps(scale, DAT_142c5aee0);
  m.r[1] = _mm_and_ps(scale, DAT_142c5aef0);
  m.r[2] = _mm_and_ps(scale, DAT_142c5af00);
  m.r[3] = DAT_142c48f50.v;
  return m;
}
inline XMMATRIX XMMatrixRotationQuaternion(FXMVECTOR quaternion) {
  XMVECTOR q0 = _mm_add_ps(quaternion, quaternion);
  XMVECTOR q1 = _mm_mul_ps(quaternion, q0);

  XMVECTOR v0 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(3, 0, 0, 1));
  v0 = _mm_and_ps(v0, DAT_142c49380);
  XMVECTOR v1 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(3, 1, 2, 2));
  v1 = _mm_and_ps(v1, DAT_142c49380);
  XMVECTOR r0 = _mm_sub_ps(DAT_142c5af70, v0);
  r0 = _mm_sub_ps(r0, v1);

  v0 = _mm_shuffle_ps(quaternion, quaternion, _MM_SHUFFLE(3, 1, 0, 0));
  v1 = _mm_shuffle_ps(q0, q0, _MM_SHUFFLE(3, 2, 1, 2));
  v0 = _mm_mul_ps(v0, v1);

  v1 = _mm_shuffle_ps(quaternion, quaternion, _MM_SHUFFLE(3, 3, 3, 3));
  XMVECTOR v2 = _mm_shuffle_ps(q0, q0, _MM_SHUFFLE(3, 0, 2, 1));
  v1 = _mm_mul_ps(v1, v2);

  XMVECTOR r1 = _mm_add_ps(v0, v1);
  XMVECTOR r2 = _mm_sub_ps(v0, v1);

  v0 = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(1, 0, 2, 1));
  v0 = _mm_shuffle_ps(v0, v0, _MM_SHUFFLE(1, 3, 2, 0));
  v1 = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(2, 2, 0, 0));
  v1 = _mm_shuffle_ps(v1, v1, _MM_SHUFFLE(2, 0, 2, 0));

  q1 = _mm_shuffle_ps(r0, v0, _MM_SHUFFLE(1, 0, 3, 0));
  q1 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(1, 3, 2, 0));

  XMMATRIX m;
  m.r[0] = q1;

  q1 = _mm_shuffle_ps(r0, v0, _MM_SHUFFLE(3, 2, 3, 1));
  q1 = _mm_shuffle_ps(q1, q1, _MM_SHUFFLE(1, 3, 0, 2));
  m.r[1] = q1;

  q1 = _mm_shuffle_ps(v1, r0, _MM_SHUFFLE(3, 2, 1, 0));
  m.r[2] = q1;
  m.r[3] = DAT_142c48f50;
  return m;
}
inline XMMATRIX XMMatrixTranspose(const XMMATRIX &m) {
  XMVECTOR temp1 = _mm_shuffle_ps(m.r[0], m.r[1], _MM_SHUFFLE(1, 0, 1, 0));
  XMVECTOR temp3 = _mm_shuffle_ps(m.r[0], m.r[1], _MM_SHUFFLE(3, 2, 3, 2));
  XMVECTOR temp2 = _mm_shuffle_ps(m.r[2], m.r[3], _MM_SHUFFLE(1, 0, 1, 0));
  XMVECTOR temp4 = _mm_shuffle_ps(m.r[2], m.r[3], _MM_SHUFFLE(3, 2, 3, 2));
  XMMATRIX result;
  result.r[0] = _mm_shuffle_ps(temp1, temp2, _MM_SHUFFLE(2, 0, 2, 0));
  result.r[1] = _mm_shuffle_ps(temp1, temp2, _MM_SHUFFLE(3, 1, 3, 1));
  result.r[2] = _mm_shuffle_ps(temp3, temp4, _MM_SHUFFLE(2, 0, 2, 0));
  result.r[3] = _mm_shuffle_ps(temp3, temp4, _MM_SHUFFLE(3, 1, 3, 1));
  return result;
}
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &M1, const XMMATRIX &M2) {
  XMMATRIX mResult;
  XMVECTOR vW = M1.r[0];
  XMVECTOR vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  XMVECTOR vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  XMVECTOR vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[0] = vX;
  vW = M1.r[1];
  vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[1] = vX;
  vW = M1.r[2];
  vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[2] = vX;
  vW = M1.r[3];
  vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
  vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
  vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
  vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[3] = vX;
  return mResult;
}

// src: PC_PDB_2019 0x1428cd280
XMMATRIX XMMatrixTransformation(FXMVECTOR ScalingOrigin,
                                FXMVECTOR ScalingOrientationQuaternion,
                                FXMVECTOR Scaling, FXMVECTOR RotationOrigin,
                                FXMVECTOR RotationQuaternion,
                                FXMVECTOR Translation) {
  XMVECTOR VScalingOrigin =
      XMVectorSelect(DAT_142c5af40.v, ScalingOrigin, DAT_142c5af40.v);
  XMVECTOR NegScalingOrigin = XMVectorNegate(ScalingOrigin);
  XMMATRIX MScalingOriginI = XMMatrixTranslationFromVector(NegScalingOrigin);
  XMMATRIX MScalingOrientation =
      XMMatrixRotationQuaternion(ScalingOrientationQuaternion);
  XMMATRIX MScalingOrientationT = XMMatrixTranspose(MScalingOrientation);
  XMMATRIX MScaling = XMMatrixScalingFromVector(Scaling);
  XMVECTOR VRotationOrigin =
      XMVectorSelect(DAT_142c5af40.v, RotationOrigin, DAT_142c5af40.v);
  XMMATRIX MRotation = XMMatrixRotationQuaternion(RotationQuaternion);
  XMVECTOR VTranslation =
      XMVectorSelect(DAT_142c5af40.v, Translation, DAT_142c5af40.v);

  XMMATRIX M;
  M = XMMatrixMultiply(MScalingOriginI, MScalingOrientationT);
  M = XMMatrixMultiply(M, MScaling);
  M = XMMatrixMultiply(M, MScalingOrientation);
  M.r[3] = XMVectorAdd(M.r[3], VScalingOrigin);
  M.r[3] = XMVectorSubtract(M.r[3], VRotationOrigin);
  M = XMMatrixMultiply(M, MRotation);
  M.r[3] = XMVectorAdd(M.r[3], VRotationOrigin);
  M.r[3] = XMVectorAdd(M.r[3], VTranslation);
  return M;
}

} // namespace DirectX
}   // namespace f4m_1428cd280

// @f4 0x1428cd910
namespace f4m_1428cd910 {
void FUN_1428cd910(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_1428cd910

// @f4 0x1428cd920
namespace f4m_1428cd920 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
};
#pragma pack(pop)



void FUN_1428cd920(Object* apThis, unsigned int auiArg1)
{
	apThis->u10 = (unsigned int)auiArg1;
	apThis->u8 = 0;
	apThis->u14 = 0xffffffffffffffff;
}
}   // namespace f4m_1428cd920

// @f4 0x1428cd940
namespace f4m_1428cd940 {
struct Object_1428cd940 {
    char pad00[8];
    void* data;      // 08
    int32_t first;   // 10
    uint32_t kind;   // 14
    int32_t second;  // 18
};

// Initializes to the kind with no data and two invalid indices.
void FUN_1428cd940(Object_1428cd940* object, uint32_t kind)
{
    object->first = -1;
    object->second = -1;
    object->data = 0;
    object->kind = kind;
}
}   // namespace f4m_1428cd940

// @f4 0x1428cd960
namespace f4m_1428cd960 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};



void FUN_1428cd960(Object* apThis, unsigned int auiArg1)
{
	apThis->u10 = 0xffffffffffffffff;
	apThis->u8 = 0;
	apThis->u18 = (unsigned int)auiArg1;
}
}   // namespace f4m_1428cd960

// @f4 0x1428cd980
namespace f4m_1428cd980 {
struct Object_1428cd980 {
    char pad00[8];
    void* data;      // 08
    int64_t handle;  // 10
    int32_t index;   // 18
};

// Initializes with the data, an invalid handle and an invalid index.
void FUN_1428cd980(Object_1428cd980* object, void* data)
{
    object->data = data;
    object->handle = -1;
    object->index = -1;
}
}   // namespace f4m_1428cd980

// @f4 0x1428cd9a0
namespace f4m_1428cd9a0 {
extern int32_t DAT_14384fd30[];

struct IndexedPairTable_1428cd9a0 {
    uint64_t unk00;
    uint64_t unk08;
    int32_t indexA;
    int32_t indexB;
    int32_t indexC;
};

void FUN_1428cd9a0(IndexedPairTable_1428cd9a0* table, int32_t* outFirst, int32_t* outSecond)
{
    if (table->unk08 != 0)
        return;

    if (table->indexA >= 0)
    {
        int64_t index = (int64_t)table->indexA;
        *outFirst = DAT_14384fd30[index * 8];
        index = (int64_t)table->indexA;
        *outSecond = DAT_14384fd30[index * 8 + 1];
        return;
    }

    if (table->indexB >= 0)
    {
        int64_t index = (int64_t)table->indexB;
        *outFirst = DAT_14384fd30[index * 6 + 800];
        index = (int64_t)table->indexB;
        *outSecond = DAT_14384fd30[index * 6 + 801];
        return;
    }

    if (table->indexC >= 0)
    {
        int64_t index = (int64_t)table->indexC;
        *outFirst = DAT_14384fd30[index * 6 + 800];
        index = (int64_t)table->indexC;
        *outSecond = DAT_14384fd30[index * 6 + 801];
    }
}
}   // namespace f4m_1428cd9a0

// @f4 0x1428cda50
namespace f4m_1428cda50 {
// Answers the block's secondary link.
void* FUN_1428cda50(void** block)
{
    return block[1];
}
}   // namespace f4m_1428cda50

// @f4 0x1428cda60
namespace f4m_1428cda60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    int unk10;
};

int FUN_1428cda60(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1428cda60

// @f4 0x1428cda70
namespace f4m_1428cda70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int unk14;
};

int FUN_1428cda70(UnkObject* self) {
    return self->unk14;
}
}   // namespace f4m_1428cda70

// @f4 0x1428cda80
namespace f4m_1428cda80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int unk18;
};

int FUN_1428cda80(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1428cda80

// @f4 0x1428cda90
namespace f4m_1428cda90 {
#pragma pack(push, 4)
struct Object_1428cda90 {
    char pad00[8];
    void* data;      // 08
    int64_t handle;  // 10
    int32_t index;   // 18
    void* extra;     // 1C
};
#pragma pack(pop)

// Initializes with no data, an invalid handle and index, and no extra data.
void FUN_1428cda90(Object_1428cda90* object)
{
    object->handle = -1;
    object->index = -1;
    object->data = 0;
    object->extra = 0;
}
}   // namespace f4m_1428cda90

// @f4 0x1428cdab0
namespace f4m_1428cdab0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int unk1C;
};

void FUN_1428cdab0(UnkObject* self, int value) {
    self->unk1C = value;
}
}   // namespace f4m_1428cdab0

// @f4 0x1428cdac0
namespace f4m_1428cdac0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int unk20;
};

void FUN_1428cdac0(UnkObject* self, int value) {
    self->unk20 = value;
}
}   // namespace f4m_1428cdac0

// @f4 0x1428cdad0
namespace f4m_1428cdad0 {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum TextureFilterMode
    {
        TEXTURE_FILTER_MODE_NEAREST,
        TEXTURE_FILTER_MODE_BILERP,
        TEXTURE_FILTER_MODE_TRILERP,
        TEXTURE_FILTER_MODE_ANISO,
        TEXTURE_FILTER_MODE_COMP_BILERP
    };

    class Texture;

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;          // 000
    uint32_t vsResourceModifiedBits;    // 004
    uint32_t vsSamplerModifiedBits;     // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;    // 014
    uint32_t psSamplerModifiedBits;     // 018
    uint32_t unk01C;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07C;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08C;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unk0C0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t vsTextureAddressMode[16];  // 0DC
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13C;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14C;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15C;
    void* vsTexture[16];                // 160
    uint32_t vsTextureMinLodMode[16];   // 1E0
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22C;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23C;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24C;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25C;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26C;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27C;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28C;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t unk298;
    uint32_t unk29C;
    uint32_t unk2A0;
    uint32_t unk2A4;
    uint32_t unk2A8;
    uint32_t unk2AC;
    uint32_t unk2B0;
    uint32_t unk2B4;
    uint32_t unk2B8;
    uint32_t unk2BC;
    uint32_t unk2C0;
    uint32_t unk2C4;
    uint32_t unk2C8;
    uint32_t unk2CC;
    uint32_t unk2D0;
    uint32_t unk2D4;
    uint32_t unk2D8;
    uint32_t unk2DC;
    uint32_t unk2E0;
    uint32_t unk2E4;
    uint32_t unk2E8;
    uint32_t unk2EC;
    uint32_t unk2F0;
    uint32_t unk2F4;
    uint32_t unk2F8;
    uint32_t unk2FC;
    uint32_t unk300;
    uint32_t unk304;
    uint32_t unk308;
    uint32_t unk30C;
    uint32_t unk310;
    uint32_t unk314;
    uint32_t unk318;
    uint32_t unk31C;
    uint32_t unk320;
    uint32_t unk324;
    uint32_t unk328;
    uint32_t unk32C;
    uint32_t unk330;
    uint32_t unk334;
    uint32_t unk338;
    uint32_t unk33C;
    uint32_t unk340;
    uint32_t unk344;
    uint32_t unk348;
    uint32_t unk34C;
    uint32_t unk350;
    uint32_t unk354;
    uint32_t unk358;
    uint32_t unk35C;
    uint32_t psTextureAddressMode[16];  // 360
    uint32_t psTextureFilterMode[16];   // 3A0
    void* psTexture[16];                // 3E0
    uint32_t psTextureMinLodMode[16];   // 460
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t unkF50;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t unkFA8;
    uint64_t unkFB0;
    uint64_t unkFB8;
    uint64_t unkFC0;
    uint64_t unkFC8;
    uint64_t unkFD0;
    uint64_t unkFD8;
    uint64_t unkFE0;
    uint64_t unkFE8;
    uint64_t unkFF0;
    uint64_t unkFF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* DAT_146a8cb20;
extern RenderThreadContext* DAT_1461ddc68;

namespace BSGraphics
{
class Renderer
{
public:
    // src: PC_PDB_2019 0x140aec4b0
    void SetTexture(uint32_t slot, Texture* texture);

    // src: reasoned name
    void SetTextureMode(uint32_t slot, TextureAddressMode addressMode, TextureFilterMode filterMode)
    {
        RenderThreadContext* context = DAT_146a8cb20;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &DAT_1461ddc68->shadowState;
        }
        if (state->psTextureAddressMode[slot] != addressMode) {
            state->psTextureAddressMode[slot] = addressMode;
            state->psSamplerModifiedBits |= 1 << slot;
        }
        if (state->psTextureFilterMode[slot] != filterMode) {
            state->psTextureFilterMode[slot] = filterMode;
            state->psSamplerModifiedBits |= 1 << slot;
        }
    }
};

class RenderTargetManager
{
public:
    // src: PC_PDB_2019 0x141d31e50
    void SetTextureRenderTarget(uint32_t slot, int target, bool copy);
    // src: PC_PDB_2019 0x141d31ff0
    void SetTextureDepth(uint32_t slot, int target);
    // src: PC_PDB_2019 0x141d32170
    void SetTextureStencil(uint32_t slot, int target);
};
}

extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::RenderTargetManager DAT_14384fd30;

class NiTexture
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    BSGraphics::Texture* rendererTexture;  // 38
};

// A texture bound for an image-space shader: a render target, a depth or stencil buffer, or a plain texture.
class ImageSpaceTexture
{
public:
    bool isRenderTarget;                        // 00
    NiTexture* texture;                         // 08
    int renderTarget;                           // 10
    int depthBuffer;                            // 14
    int stencilBuffer;                          // 18
    BSGraphics::TextureFilterMode filterMode;   // 1C
    BSGraphics::TextureAddressMode addressMode; // 20

    void SetToDevice(uint32_t slot);
};

// src: PC_PDB_2019 0x1428cdad0
void ImageSpaceTexture::SetToDevice(uint32_t slot)
{
    DAT_1461e0900.SetTextureMode(slot, addressMode, filterMode);
    if (renderTarget >= 0) {
        DAT_14384fd30.SetTextureRenderTarget(slot, renderTarget, false);
    } else if (depthBuffer >= 0) {
        DAT_14384fd30.SetTextureDepth(slot, depthBuffer);
    } else if (stencilBuffer >= 0) {
        DAT_14384fd30.SetTextureStencil(slot, stencilBuffer);
    } else {
        DAT_1461e0900.SetTexture(slot, texture->rendererTexture);
    }
}
}   // namespace f4m_1428cdad0

// @f4 0x1428cdbd0
namespace f4m_1428cdbd0 {
// ImageSpaceTexture::SetCSTextureToDevice  // src: PDB 1.10.155

extern unsigned DAT_1467347b4;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) void* DAT_146a8cb20;  // BSGraphics::pCurrentContext  // src: PDB 1.10.155
extern void* DAT_1461ddc68;                     // BSGraphics::pDefaultContext  // src: CommonLibF4
extern unsigned char DAT_14384fd30[];           // BSGraphics::gRenderTargetManager  // src: PDB 1.10.155
extern unsigned char DAT_1461e0900[];           // BSGraphics::gRenderer  // src: PDB 1.10.155

// BSGraphics::RenderTargetManager::SetCSTextureRenderTarget  // src: PDB 1.10.155
extern void FUN_141d326a0(void* aManager, unsigned int aStage, int aRenderTarget, bool aUnknown);

// BSGraphics::RenderTargetManager::SetCSTextureDepthStencil  // src: PDB 1.10.155
extern void FUN_141d32750(void* aManager, unsigned int aStage, int aDepthBuffer);

// BSGraphics::Renderer::SetCSTexture  // src: PDB 1.10.155
extern void FUN_142859ae0(void* aRenderer, unsigned int aStage, void* aRendererTexture);

struct NiTexture
{
    char pad_0000[0x38];
    void* pRendererTexture; // 0x38  // src: PDB 1.10.155
};

struct ImageSpaceTexture
{
    bool bForceAniso;               // 0x00  // src: PDB 1.10.155
    char pad_0001[7];
    NiTexture* pTexture;            // 0x08  // src: PDB 1.10.155
    int iRenderTarget;              // 0x10  // src: PDB 1.10.155
    int iDepthBuffer;               // 0x14  // src: PDB 1.10.155
    int iStencilBuffer;             // 0x18  // src: PDB 1.10.155
    int iFilterMode;                // 0x1C  // src: PDB 1.10.155
    int iClampMode;                 // 0x20  // src: PDB 1.10.155
    bool AcquiredTarget;            // 0x24  // src: PDB 1.10.155
};

struct BSGraphicsRendererShadowState
{
    char pad_0000[0x20];
    int uiCSTextureStateDirty;      // 0x0020  // src: PDB 1.10.155
    char pad_0024[0x47C];
    int eCSTextureAddressMode[16];  // 0x04A0  // src: PDB 1.10.155
    int eCSTextureFilterMode[16];   // 0x04E0  // src: PDB 1.10.155
};

struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState; // 0x1B70  // src: PDB 1.10.155
};

void FUN_1428cdbd0(ImageSpaceTexture* thisPtr, unsigned int auiStage)
{
    int iFilterMode = thisPtr->iFilterMode;
    int iClampMode = thisPtr->iClampMode;
    BSGraphicsRendererShadowState* shadowState;
    if (DAT_146a8cb20 != nullptr)
        shadowState = &((BSGraphicsRenderer*)DAT_146a8cb20)->shadowState;
    else
        shadowState = &((BSGraphicsRenderer*)DAT_1461ddc68)->shadowState;

    if (shadowState->eCSTextureAddressMode[auiStage] != iClampMode)
    {
        shadowState->eCSTextureAddressMode[auiStage] = iClampMode;
        shadowState->uiCSTextureStateDirty |= 1 << auiStage;
    }
    if (shadowState->eCSTextureFilterMode[auiStage] != iFilterMode)
    {
        shadowState->eCSTextureFilterMode[auiStage] = iFilterMode;
        shadowState->uiCSTextureStateDirty |= 1 << auiStage;
    }

    int iRenderTarget = thisPtr->iRenderTarget;
    if (iRenderTarget >= 0)
    {
        FUN_141d326a0(DAT_14384fd30, auiStage, iRenderTarget, false);
    }
    else
    {
        int iDepthBuffer = thisPtr->iDepthBuffer;
        if (iDepthBuffer >= 0)
        {
            FUN_141d32750(DAT_14384fd30, auiStage, iDepthBuffer);
        }
        else
        {
            FUN_142859ae0(DAT_1461e0900, auiStage, thisPtr->pTexture->pRendererTexture);
        }
    }
}
}   // namespace f4m_1428cdbd0

// @f4 0x1428cdcb0
namespace f4m_1428cdcb0 {
struct ThreadState {
    uint8_t pad0[0x8];
    uint32_t flags;
    uint8_t padc[0xd0];
    uint32_t values1[16];
    uint32_t values2[16];
};

struct RawState {
    uint8_t pad00[0x1b70];
    ThreadState data;
};

extern __declspec(thread) RawState* DAT_146a8cb20;
extern RawState* DAT_1461ddc68;
extern unsigned char DAT_14384fd30[];
extern unsigned char DAT_1461e0900[];

struct NiTexture {
    uint8_t pad0[0x38];
    void* ptr38;
};

struct ImageSpaceTexture {
    bool bForceAniso;
    uint8_t pad1[0x7];
    NiTexture* pTexture;
    int32_t iRenderTarget;
    int32_t iDepthBuffer;
    int32_t iStencilBuffer;
    uint32_t iFilterMode;
    uint32_t iClampMode;
    bool AcquiredTarget;

    void FUN_1428cdcb0(uint32_t auiStage);
};

void FUN_141d32550(void* target, uint32_t stage, int32_t renderTarget, bool flag);
void FUN_141d32600(void* target, uint32_t stage, int32_t depthBuffer);
void FUN_1428cdfb0(void* target, uint32_t stage, void* texture);

void ImageSpaceTexture::FUN_1428cdcb0(uint32_t auiStage)
{
    uint32_t filterMode = (&iFilterMode)[0];
    uint32_t clampMode = (&iClampMode)[0];
    RawState* statePtr = DAT_146a8cb20;
    ThreadState* state = statePtr ? &statePtr->data : &DAT_1461ddc68->data;
    if (state->values1[auiStage] != clampMode) {
        state->values1[auiStage] = clampMode;
        state->flags |= 1 << auiStage;
    }
    if (state->values2[auiStage] != filterMode) {
        state->values2[auiStage] = filterMode;
        state->flags |= 1 << auiStage;
    }
    if (iRenderTarget >= 0) {
        FUN_141d32550(DAT_14384fd30, auiStage, iRenderTarget, false);
        return;
    }
    if (iDepthBuffer >= 0) {
        FUN_141d32600(DAT_14384fd30, auiStage, iDepthBuffer);
        return;
    }
    FUN_1428cdfb0(DAT_1461e0900, auiStage, pTexture->ptr38);
}
}   // namespace f4m_1428cdcb0

// @f4 0x1428cdd90
namespace f4m_1428cdd90 {
// src: PC_PDB_2019 0x1428cdd90

extern "C" __declspec(thread) char* DAT_146a8cb20;
extern "C" char* DAT_1461ddc68;

namespace BSGraphics {

enum TextureFilterMode : int {};
enum TextureAddressMode : int {};

} // namespace BSGraphics

class ImageSpaceTexture
{
public:
    void ClearFromDevice(unsigned int auiStage);
private:
    bool bForceAniso;                          // +0x00
    char pad01[0x07];
    void* pTexture;                            // +0x08
    int iRenderTarget;                         // +0x10
    int iDepthBuffer;                          // +0x14
    int iStencilBuffer;                        // +0x18
    BSGraphics::TextureFilterMode iFilterMode; // +0x1c
    BSGraphics::TextureAddressMode iClampMode; // +0x20
    bool AcquiredTarget;                       // +0x24
};

typedef struct
{
    uint32_t m_flags0;                // +0x00
    char pad04[0x10];
    uint32_t m_flagsStage;            // +0x14
    char pad18[0x10];
    uint8_t m_byte28;                 // +0x28
    uint8_t m_byte29;                 // +0x29
    char pad2a[0x3b6];
    void* m_stage[16];                // +0x3e0
} RenderState_1428cdd90;

void ImageSpaceTexture::ClearFromDevice(unsigned int auiStage)
{
    uint32_t idx = auiStage;

    if (iDepthBuffer >= 0)
    {
        char* pRaw = DAT_146a8cb20;
        RenderState_1428cdd90* pState = pRaw ? (RenderState_1428cdd90*)(pRaw + 0x1b70)
                                             : (RenderState_1428cdd90*)(DAT_1461ddc68 + 0x1b70);

        if (pState->m_stage[idx] != 0)
        {
            pState->m_stage[idx] = 0;
            pState->m_byte28 = 0;
            pState->m_flagsStage |= 1u << idx;
            pState->m_flags0 |= 1;
        }
    }

    if (iStencilBuffer >= 0)
    {
        char* pRaw = DAT_146a8cb20;
        RenderState_1428cdd90* pState = pRaw ? (RenderState_1428cdd90*)(pRaw + 0x1b70)
                                             : (RenderState_1428cdd90*)(DAT_1461ddc68 + 0x1b70);

        if (pState->m_stage[idx] != 0)
        {
            pState->m_stage[idx] = 0;
            pState->m_byte29 = 0;
            pState->m_flagsStage |= 1u << idx;
            pState->m_flags0 |= 1;
        }
    }
    else
    {
        char* pRaw = DAT_146a8cb20;
        RenderState_1428cdd90* pState = pRaw ? (RenderState_1428cdd90*)(pRaw + 0x1b70)
                                             : (RenderState_1428cdd90*)(DAT_1461ddc68 + 0x1b70);

        if (pState->m_stage[idx] != 0)
        {
            pState->m_stage[idx] = 0;
            pState->m_flagsStage |= 1u << idx;
        }
    }
}
}   // namespace f4m_1428cdd90

// @f4 0x1428cded0
namespace f4m_1428cded0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
	char pad01[0x7];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Object
{
	unsigned char u0;
	char pad01[0x7];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};



Object* FUN_1428cded0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u8 = apArg1->u8;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	return apThis;
}
}   // namespace f4m_1428cded0

// @f4 0x1428cdf00
namespace f4m_1428cdf00 {
// An object with signed 32-bit values at +0x14 and +0x18 (the fields before them are not known here).
struct Signed_1428cdf00
{
	void* unk00;
	void* unk08;
	int unk10;
	int m_first;   // 14
	int m_second;  // 18

	int FUN_1428cdf00();
	int FUN_1428cdf10();
};

// Is the value at +0x14 zero or more?
int Signed_1428cdf00::FUN_1428cdf00()
{
	return m_first >= 0;
}
}   // namespace f4m_1428cdf00

// @f4 0x1428cdf10
namespace f4m_1428cdf10 {
// An object with signed 32-bit values at +0x14 and +0x18 (the fields before them are not known here).
struct Signed_1428cdf00
{
	void* unk00;
	void* unk08;
	int unk10;
	int m_first;   // 14
	int m_second;  // 18

	int FUN_1428cdf00();
	int FUN_1428cdf10();
};

// Is the value at +0x18 zero or more?
int Signed_1428cdf00::FUN_1428cdf10()
{
	return m_second >= 0;
}
}   // namespace f4m_1428cdf10

// @f4 0x1428cdf20
namespace f4m_1428cdf20 {
struct Object_1428cdf20
{
    bool FUN_1428cdf20() const;

    uint8_t unk00[0x8];
    void* value; // 0x08
};

// Compares the field with zero.
bool Object_1428cdf20::FUN_1428cdf20() const
{
    return value != NULL;
}
}   // namespace f4m_1428cdf20

// @f4 0x1428cdf30
namespace f4m_1428cdf30 {
struct TextureStageState {
    uint8_t pipelineState[0x20];
    uint32_t dirtySlots;
    uint8_t bindings[0x47c];
    uint32_t colorModes[16];
    uint32_t alphaModes[16];

    void SetModes(uint32_t slot, uint32_t colorMode, uint32_t alphaMode)
    {
        if (colorModes[slot] != colorMode) {
            colorModes[slot] = colorMode;
            dirtySlots |= 1u << slot;
        }
        if (alphaModes[slot] != alphaMode) {
            alphaModes[slot] = alphaMode;
            dirtySlots |= 1u << slot;
        }
    }
};
struct RenderContext {
    uint8_t contextState[0x1b70];
    TextureStageState textureStage;
};
extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

inline TextureStageState& GetTextureStage()
{
    RenderContext* context = DAT_146a8cb20;
    if (context)
        return context->textureStage;
    return DAT_1461ddc68->textureStage;
}

struct Renderer;
void FUN_1428cdf30(Renderer*, uint32_t slot, uint32_t colorMode, uint32_t alphaMode)
{
    GetTextureStage().SetModes(slot, colorMode, alphaMode);
}
}   // namespace f4m_1428cdf30

// @f4 0x1428cdfb0
namespace f4m_1428cdfb0 {
// A texture: the GPU resource first, its address mode byte at +0x3c.  src: reasoned name
struct Texture {
    void* resource;
    char unknown008[0x34];
    uint8_t addressMode;
};

// The renderer's cached pipeline state (the part for one shader stage).  src: reasoned name
struct RendererState {
    char unknown000[0x4];
    uint32_t dirtyTextures;
    uint32_t dirtyAddressModes;
    char unknown00c[0x154];
    void* textures[16];
    uint32_t addressModes[16];
};

// src: reasoned name
struct RendererContext {
    char unknown000[0x1b70];
    RendererState state;
};

// The thread's renderer context, else the shared one.  src: reasoned name
extern __declspec(thread) RendererContext* DAT_146a8cb20;
extern RendererContext* DAT_1461ddc68;

// src: reasoned name
struct Renderer1428cdfb0 {
    void FUN_1428cdfb0(uint32_t slot, Texture* texture);
};

// Binds a texture to a slot, marking the slot dirty when the resource or address mode changes.
void Renderer1428cdfb0::FUN_1428cdfb0(uint32_t slot, Texture* texture)
{
    void* resource = texture ? texture->resource : nullptr;
    RendererContext* context = DAT_146a8cb20;
    RendererState* state = context ? &context->state : &DAT_1461ddc68->state;
    if (state->textures[slot] != resource) {
        state->textures[slot] = resource;
        uint32_t bit = 1 << slot;
        state->dirtyTextures |= bit;
        if (texture) {
            uint32_t mode = texture->addressMode;
            if (state->addressModes[slot] != mode) {
                state->addressModes[slot] = mode;
                state->dirtyAddressModes |= bit;
            }
        }
    }
}
}   // namespace f4m_1428cdfb0
