// src/f4staging/f4blk_142300000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142301120
namespace f4m_142301120 {
// src: PC_PDB_2019 0x142301120 (declaration types; members are read and written at byte offsets)

extern float DAT_142c48d60;
extern uint8_t DAT_142ee00a8[];
uint64_t FUN_142328b70(uint8_t*);
uint8_t* FUN_142328b60(uint8_t*, uint64_t);
void FUN_14210eae0(uint8_t*);
void FUN_1423e59f0(uint8_t*, uint8_t*);
void FUN_1423e5af0(uint8_t*);

void FUN_142301120(uint8_t* self, uint8_t* a1)
{
    uint8_t l68[80];
    uint32_t v0;
    uint32_t v1;
    uint64_t v2;
    float t0;
    uint64_t r1;
    uint8_t* r2;
    uint64_t r3;
    if (((uint64_t)a1 != (uint64_t)0)) {
        t0 = DAT_142c48d60;
        *(uint32_t*)((uint8_t*)l68 + 0x8) = 1;
        *(uint64_t*)((uint8_t*)l68) = (uint64_t)DAT_142ee00a8;
        *(uint32_t*)((uint8_t*)l68 + 0x20) = 1;
        *(uint32_t*)((uint8_t*)l68 + 0x24) = 0x42c80000;
        *(uint32_t*)((uint8_t*)l68 + 0x1c) = 0;
        *(uint64_t*)((uint8_t*)l68 + 0x28) = (uint64_t)0x42c80000;
        *(float*)((uint8_t*)l68 + 0x34) = t0;
        *(uint32_t*)((uint8_t*)l68 + 0x30) = 0;
        *(uint32_t*)((uint8_t*)l68 + 0x39) = 0xff0000;
        *(uint8_t*)((uint8_t*)l68 + 0x38) = (uint8_t)0x0;
        *(uint16_t*)((uint8_t*)l68 + 0x3d) = (uint16_t)0x0;
        *(uint8_t*)((uint8_t*)l68 + 0x3f) = (uint8_t)0x0;
        FUN_1423e5af0(((uint8_t*)l68));
        r1 = FUN_142328b70(a1);
        if (((uint32_t)r1 != 0)) {
            v0 = 0;
            do {
                r2 = FUN_142328b60(a1, (uint64_t)v0);
                FUN_1423e59f0(((uint8_t*)l68), r2);
                r3 = FUN_142328b70(a1);
                v0 = (v0 + 1);
            } while ((v0 < (uint32_t)r3));
            v1 = v0;
            v2 = r3;
        } else {
            v1 = 0;
            v2 = (uint64_t)0;
        }
        ((void (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x2a8))(self, ((uint8_t*)l68));
        FUN_14210eae0(((uint8_t*)l68));
    }
}
}   // namespace f4m_142301120

// @f4 0x142301240
namespace f4m_142301240 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp, StaticTextCharacter::SetMatrix
// src: PC_PDB_2019 0x142301240

namespace Scaleform {

template<class C> class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
};

namespace Render {

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    const Matrix2x4& operator = (const Matrix2x4& m) { SetMatrix(m); return *this; }

    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }
};
typedef Matrix2x4<float> Matrix2F;

}

namespace GFx {

typedef Render::Matrix2F Matrix;

class StaticTextDef
{
public:
    char    pad[0x30];
    Matrix  MatrixPriv;
};

class DisplayObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void SetMatrix(const Matrix& m);
    char    pad[0x90 - 8];
};

class StaticTextCharacter : public DisplayObject
{
public:
    Ptr<StaticTextDef>  pDef;
    Matrix              OrigMatrix;

    virtual void SetMatrix(const Matrix& m);
};

void StaticTextCharacter::SetMatrix(const Matrix& m)
{
    OrigMatrix = m;
    Matrix mtx(m);
    mtx.Prepend(pDef->MatrixPriv);
    DisplayObject::SetMatrix(mtx);
}

}}
}   // namespace f4m_142301240
