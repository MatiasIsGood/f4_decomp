#define NDEBUG
#include <DirectXMath.h>
using namespace DirectX;

// DirectXMath constants not in the shared symbol map, bound by address
extern const XMVECTORF32 DAT_142c5aeb0;   // g_XMIdentityR0
extern const XMVECTORF32 DAT_142c5aec0;   // g_XMIdentityR1
extern const XMVECTORF32 DAT_142c5aed0;   // g_XMIdentityR2
extern const XMVECTORF32 DAT_142c5af30;   // g_XMNegateX
extern const XMVECTORI32 DAT_142c5af40;   // g_XMSelect1110

// XMMatrixTranslationFromVector, XMMatrixRotationZ and XMMatrixAffineTransformation2D (the game calls its own copy, 0x140733ff0) (DirectXMath 3.03, SSE path)
// with those constants bound by address
inline XMMATRIX MatrixTranslationFromVector(FXMVECTOR Offset)
{
    XMMATRIX M;
    M.r[0] = DAT_142c5aeb0.v;
    M.r[1] = DAT_142c5aec0.v;
    M.r[2] = DAT_142c5aed0.v;
    M.r[3] = XMVectorSelect( g_XMIdentityR3.v, Offset, DAT_142c5af40.v );
    return M;
}
inline XMMATRIX MatrixRotationZ(float Angle)
{
    float    SinAngle;
    float    CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos,vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = XM_PERMUTE_PS(vCos,_MM_SHUFFLE(3,2,0,1));
    vCos = _mm_mul_ps(vCos,DAT_142c5af30);
    M.r[1] = vCos;
    M.r[2] = DAT_142c5aed0;
    M.r[3] = g_XMIdentityR3;
    return M;
}
inline XMMATRIX FUN_140733ff0(FXMVECTOR Scaling, FXMVECTOR RotationOrigin, float Rotation, FXMVECTOR Translation)
{
    XMVECTOR VScaling        = XMVectorSelect(g_XMOne.v, Scaling, g_XMSelect1100.v);
    XMMATRIX MScaling        = XMMatrixScalingFromVector(VScaling);
    XMVECTOR VRotationOrigin = XMVectorSelect(g_XMSelect1100.v, RotationOrigin, g_XMSelect1100.v);
    XMMATRIX MRotation       = MatrixRotationZ(Rotation);
    XMVECTOR VTranslation    = XMVectorSelect(g_XMSelect1100.v, Translation,g_XMSelect1100.v);

    XMMATRIX M;
    M      = MScaling;
    M.r[3] = XMVectorSubtract(M.r[3], VRotationOrigin);
    M      = XMMatrixMultiply(M, MRotation);
    M.r[3] = XMVectorAdd(M.r[3], VRotationOrigin);
    M.r[3] = XMVectorAdd(M.r[3], VTranslation);
    return M;
}

struct ProjectionBasis {
    XMVECTOR axes[3];
    XMMATRIX matrix() const {
        return XMMATRIX(axes[0], axes[1], axes[2], g_XMIdentityR3);
    }
};
struct ProjectionNode {
    char sceneObject[0x70];
    ProjectionBasis world;
};
class BSTempEffectGeometryDecal {
public:
    void GetXMProjection(XMMATRIX& output, XMVECTOR& direction, XMVECTOR& opposite);

    char object[0x48];
    ProjectionNode* node;
    char transformData[0x20];
    ProjectionBasis basis;
    XMFLOAT3 origin, direction;
    float width, height, depth, angle;
};
// src: PC_PDB_2019 0x1407322e0
void BSTempEffectGeometryDecal::GetXMProjection(XMMATRIX& output, XMVECTOR& direction, XMVECTOR& opposite) {
    const BSTempEffectGeometryDecal& projection = *this;
    XMMATRIX world = projection.node->world.matrix();
    XMVECTOR axis = XMVector3Transform(XMLoadFloat3(&projection.direction), world);
    direction = axis;
    opposite = XMVectorNegate(axis);
    XMMATRIX local = projection.basis.matrix();
    XMMATRIX combined = XMMatrixMultiply(world, local);
    XMMATRIX spin = MatrixRotationZ(projection.angle);
    combined = XMMatrixMultiply(combined, spin);
    XMMATRIX offset = MatrixTranslationFromVector(
        XMVector3Transform(XMLoadFloat3(&projection.origin), world));
    combined = XMMatrixMultiply(offset, combined);
    XMMATRIX texture = FUN_140733ff0(
        XMVectorReplicate(1.0f / (projection.width * 0.5f)), XMVectorZero(), 0.0f, XMVectorReplicate(0.5f));
    output = XMMatrixMultiply(combined, texture);
}
