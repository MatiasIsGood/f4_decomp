// src/f4staging/f4blk_141b90000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <DirectXMath.h>

// @f4 0x141b90070
namespace f4m_141b90070 {
// Helpers that read a rotation matrix and a translation vector from the source cursor.
void FUN_141b92b00(void* dest, void* owner);
void FUN_141b8f960(void* dest, void* owner);

// Read cursor stored by the source object. src: RTTI (virtual read at vtable slot 5)
struct LoadStream
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint64_t read(void* dst, uint32_t size) = 0;

    uint64_t bytesRead; // +0x08
};

// Source object that owns the read cursor. src: reasoned name
struct StreamOwner
{
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8;
    uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
    uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198;
    uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8;
    uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8;
    uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8;
    uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
    uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258;
    uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278;
    uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8;
    uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8;
    uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8;
    uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318;
    uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338;
    uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358;
    uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378;
    uint64_t unk380; uint64_t unk388; uint64_t unk390;

    LoadStream* stream; // +0x398
};

// Transform loaded from the cursor: rotation matrix, translation, uniform scale. src: reasoned name
struct Transform
{
    float m00, m01, m02, m10, m11, m12, m20, m21, m22; // +0x00
    float unk24, unk28, unk2C;                          // +0x24
    float posX, posY, posZ;                             // +0x30
    float scale;                                        // +0x3C
};

// Reads the matrix, translation and scale of a transform from the source cursor.
// src: reasoned name (helper calls and vtable slot at 0x141b90070)
void FUN_141b90070(Transform* self, StreamOwner* src)
{
    FUN_141b92b00(self, src);
    FUN_141b8f960(&self->posX, src);
    LoadStream* stream = src->stream;
    stream->bytesRead += stream->read(&self->scale, 4);
}
}   // namespace f4m_141b90070

// @f4 0x141b900c0
namespace f4m_141b900c0 {
extern "C" void FUN_141b92bf0(void* self);
extern "C" void FUN_141b8f9f0(void* self, void* param);

struct VTable_141b900c0 {
    void* entries[6];
    uint64_t (*func30)(void* self, void* dest, uint32_t size);
};

struct Object_141b900c0 {
    void* vtable;
    uint64_t unk08;
};

struct Stream_141b900c0 {
    VTable_141b900c0* vtable;
    uint64_t offset;
};

struct Arg_141b900c0 {
    uint8_t unk00[0x3a0];
    Stream_141b900c0* stream;
};

struct Target_141b900c0 {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint8_t unk34[8];
    uint32_t unk3c;
};

extern "C" void FUN_141b900c0(Target_141b900c0* self, Arg_141b900c0* arg)
{
    FUN_141b92bf0(self);
    FUN_141b8f9f0(&self->unk30, arg);
    Stream_141b900c0* stream = arg->stream;
    uint64_t written = stream->vtable->func30(stream, &self->unk3c, 4);
    stream->offset += written;
}
}   // namespace f4m_141b900c0

// @f4 0x141b90bc0
namespace f4m_141b90bc0 {
class NiPoint4
{
public:
    float x, y, z, w;
};
extern const float DAT_143848800;
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
    bool SlowToEulerAngleXYZ(NiPoint3& aOutAngle) const;
};




// src: PC_PDB_2019 0x141b90bc0
bool NiMatrix3::SlowToEulerAngleXYZ(NiPoint3& aOutAngle) const
{
    const float halfPi = DAT_143848800;
    float angle;
    if (m_pEntry[2].x > -1.0f)
    {
        if (!(m_pEntry[2].x >= 1.0f))
            angle = asinf(m_pEntry[2].x);
        else
            angle = halfPi;
    }
    else
        angle = -halfPi;
    aOutAngle.y = -angle;
    if (!(aOutAngle.y > halfPi))
    {
        if (aOutAngle.y >= -halfPi)
        {
            aOutAngle.x = -atan2f(-m_pEntry[2].y, m_pEntry[2].z);
            aOutAngle.z = -atan2f(-m_pEntry[1].x, m_pEntry[0].x);
            return true;
        }
        const float y = m_pEntry[1].y;
        const float x = m_pEntry[0].y;
        aOutAngle.z = 0.0f;
        aOutAngle.x = atan2f(x, y);
    }
    else
    {
        const float y = m_pEntry[1].y;
        const float x = m_pEntry[0].y;
        aOutAngle.z = 0.0f;
        aOutAngle.x = -atan2f(x, y);
    }
    return false;
}
}   // namespace f4m_141b90bc0

// @f4 0x141b90da0
namespace f4m_141b90da0 {
class NiMatrix3
{
public:
    void FromEulerAnglesXYZ(float x, float y, float z);

private:
    DirectX::XMVECTOR columns[3];
};

// src: PC_PDB_2019 0x141b90da0
void NiMatrix3::FromEulerAnglesXYZ(float x, float y, float z)
{
    using DirectX::XMMATRIX;
    using DirectX::XMVECTOR;

    const XMVECTOR basisX = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);
    const XMVECTOR basisY = _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f);
    const XMVECTOR basisZ = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    const XMVECTOR basisW = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);

    float sinX, cosX;
    DirectX::XMScalarSinCos(&sinX, &cosX, -x);
    const XMVECTOR xColY = _mm_shuffle_ps(_mm_set_ss(cosX), _mm_set_ss(sinX), _MM_SHUFFLE(3, 0, 0, 3));
    const XMVECTOR xColZ = _mm_mul_ps(_mm_shuffle_ps(xColY, xColY, _MM_SHUFFLE(3, 1, 2, 0)),
                                     _mm_setr_ps(1.0f, -1.0f, 1.0f, 1.0f));
    XMMATRIX rotationX;
    rotationX.r[0] = basisX;
    rotationX.r[1] = xColY;
    rotationX.r[2] = xColZ;
    rotationX.r[3] = basisW;

    float sinY, cosY;
    DirectX::XMScalarSinCos(&sinY, &cosY, -y);
    const XMVECTOR ySin = _mm_set_ss(sinY);
    const XMVECTOR yCos = _mm_set_ss(cosY);
    const XMVECTOR yColZ = _mm_shuffle_ps(ySin, yCos, _MM_SHUFFLE(3, 0, 3, 0));
    const XMVECTOR yColX = _mm_mul_ps(_mm_shuffle_ps(yColZ, yColZ, _MM_SHUFFLE(3, 0, 1, 2)),
                                     _mm_setr_ps(1.0f, 1.0f, -1.0f, 1.0f));
    XMMATRIX rotationY;
    rotationY.r[2] = yColZ;
    rotationY.r[1] = basisY;
    rotationY.r[0] = yColX;
    rotationY.r[3] = basisW;

    float sinZ, cosZ;
    DirectX::XMScalarSinCos(&sinZ, &cosZ, -z);
    const XMVECTOR zColX = _mm_unpacklo_ps(_mm_set_ss(cosZ), _mm_set_ss(sinZ));
    const XMVECTOR zColY = _mm_mul_ps(_mm_shuffle_ps(zColX, zColX, _MM_SHUFFLE(3, 2, 0, 1)),
                                     _mm_setr_ps(-1.0f, 1.0f, 1.0f, 1.0f));
    XMMATRIX rotationZ;
    rotationZ.r[0] = zColX;
    rotationZ.r[1] = zColY;
    rotationZ.r[2] = basisZ;
    rotationZ.r[3] = basisW;

    // DirectX uses row vectors; the three result rows become this matrix's columns.
    const XMMATRIX rotationYZ = DirectX::XMMatrixMultiply(rotationZ, rotationY);
    const XMMATRIX rotationXYZ = DirectX::XMMatrixMultiply(rotationYZ, rotationX);
    columns[0] = rotationXYZ.r[0];
    columns[1] = rotationXYZ.r[1];
    columns[2] = rotationXYZ.r[2];
}
}   // namespace f4m_141b90da0
