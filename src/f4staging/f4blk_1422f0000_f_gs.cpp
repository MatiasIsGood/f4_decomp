// src/f4staging/f4blk_1422f0000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422ff830
namespace f4m_1422ff830 {
// src: PC_PDB_2019 0x1422ff830
// Scaleform::GFx::StaticTextCharacter::GetBounds

namespace Scaleform
{
namespace Render
{

template <class T>
class Rect
{
public:
    T x1;   // +0x00
    T y1;   // +0x04
    T x2;   // +0x08
    T y2;   // +0x0C
};

template <class T>
class Matrix2x4
{
public:
    void EncloseTransform(Rect<T>* pResult, const Rect<T>& arRect) const;

    T m_afEntry[8];   // +0x00
};

}

namespace GFx
{

using Scaleform::Render::Matrix2x4;
using Scaleform::Render::Rect;

class TextFieldObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual Rect<float>& GetObjectBounds(Rect<float>* pBounds, float afValue);
};

class StaticTextCharacter
{
public:
    virtual Rect<float> GetBounds(const Matrix2x4<float>& transform) const;

    unsigned char m_pad[0x88];     // +0x08
    TextFieldObject* m_pText;      // +0x90
};

Rect<float> StaticTextCharacter::GetBounds(const Matrix2x4<float>& transform) const
{
    Rect<float> kBounds;
    Rect<float>& rObjectBounds = m_pText->GetObjectBounds(&kBounds, 0.0f);

    Rect<float> kResult;
    transform.EncloseTransform(&kResult, rObjectBounds);
    return kResult;
}

}
}
}   // namespace f4m_1422ff830

// @f4 0x1422ff9d0
namespace f4m_1422ff9d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x90];
    Object2* m90; // +0x90
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*, float);
};

void* FUN_1421ad710(void*, void*, void*);

void* FUN_1422ff9d0(Object* apArg1, void* apArg2, void* apArg3)
{
    // /GS: the game's function checks a stack cookie at [rsp + 0x30]: a local array sits below it
    unsigned char tmp[16];
    void* result = apArg1->m90->vf8(tmp, 0.0f);
    FUN_1421ad710(apArg3, apArg2, result);
    return apArg2;
}
}   // namespace f4m_1422ff9d0
