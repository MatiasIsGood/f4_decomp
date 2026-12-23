// src/f4staging/f4blk_141d60000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d629a0
#pragma push_macro("F4_BC6H_DECODE_DECL")
namespace f4m_141d629a0 {
#ifndef F4_BC6H_DECODE_DECL
#define F4_BC6H_DECODE_DECL
namespace DirectX { class HDRColorA; class D3DX_BC6H { public: void Decode(bool, HDRColorA*) const; void Encode(bool, const HDRColorA* const); }; }
#endif

void FUN_141d629a0(DirectX::HDRColorA* colors, const DirectX::D3DX_BC6H* block)
{
    block->Decode(false, colors);
}
}   // namespace f4m_141d629a0
#pragma pop_macro("F4_BC6H_DECODE_DECL")

// @f4 0x141d629c0
#pragma push_macro("F4_BC6H_DECODE_DECL")
namespace f4m_141d629c0 {
#ifndef F4_BC6H_DECODE_DECL
#define F4_BC6H_DECODE_DECL
namespace DirectX { class HDRColorA; class D3DX_BC6H { public: void Decode(bool, HDRColorA*) const; void Encode(bool, const HDRColorA* const); }; }
#endif

void FUN_141d629c0(DirectX::HDRColorA* colors, const DirectX::D3DX_BC6H* block)
{
    block->Decode(true, colors);
}
}   // namespace f4m_141d629c0
#pragma pop_macro("F4_BC6H_DECODE_DECL")

// @f4 0x141d629e0
namespace f4m_141d629e0 {
// Same code as 0x141654f60 (matched). Original name unknown.

void FUN_141d5e3a0(void*, void*);

void FUN_141d629e0(void* apArg1, void* apArg2)
{
    FUN_141d5e3a0(apArg2, apArg1);
}
}   // namespace f4m_141d629e0

// @f4 0x141d62a00
namespace f4m_141d62a00 {
// Same code as 0x141930290 (matched). Original name unknown.

void FUN_141d5bd70(void*, int, void*);

void FUN_141d62a00(void* apArg1, void* apArg2)
{
    FUN_141d5bd70(apArg1, 0, apArg2);
}
}   // namespace f4m_141d62a00

// @f4 0x141d62a10
namespace f4m_141d62a10 {
namespace DirectX { class HDRColorA; class D3DX_BC6H { public: void Encode(bool, const HDRColorA* const); }; }

void FUN_141d62a10(DirectX::D3DX_BC6H* encoder, const DirectX::HDRColorA* colors)
{
    encoder->Encode(true, colors);
}
}   // namespace f4m_141d62a10

// @f4 0x141d62a20
namespace f4m_141d62a20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141d5f110();

void FUN_141d62a20(void)
{
    FUN_141d5f110();
    return;
}
}   // namespace f4m_141d62a20

// @f4 0x141d62be0
#pragma push_macro("NDEBUG")
namespace f4m_141d62be0 {
#define NDEBUG
namespace DirectX {
const size_t BC6H_MAX_REGIONS = 2;
class LDRColorA {
public:
    uint8_t r, g, b, a;
};
class INTColor {
public:
    int r, g, b;
    INTColor() {}
    INTColor(int nr, int ng, int nb) {r = nr; g = ng; b = nb;}
    INTColor& operator += (const INTColor& c)
    {
        r += c.r;
        g += c.g;
        b += c.b;
        return *this;
    }
    INTColor& operator &= (const INTColor& c)
    {
        r &= c.r;
        g &= c.g;
        b &= c.b;
        return *this;
    }
    INTColor& SignExtend(const LDRColorA& Prec);
};
struct INTEndPntPair
{
    INTColor A;
    INTColor B;
};
void TransformInverse(INTEndPntPair aEndPts[], const LDRColorA& Prec, bool bSigned);
// src: PC_PDB_2019 0x141d62be0
void TransformInverse(INTEndPntPair aEndPts[], const LDRColorA& Prec, bool bSigned)
{
    INTColor WrapMask((1 << Prec.r) - 1, (1 << Prec.g) - 1, (1 << Prec.b) - 1);
    aEndPts[0].B += aEndPts[0].A; aEndPts[0].B &= WrapMask;
    aEndPts[1].A += aEndPts[0].A; aEndPts[1].A &= WrapMask;
    aEndPts[1].B += aEndPts[0].A; aEndPts[1].B &= WrapMask;
    if (bSigned)
    {
        aEndPts[0].B.SignExtend(Prec);
        aEndPts[1].A.SignExtend(Prec);
        aEndPts[1].B.SignExtend(Prec);
    }
}
}
}   // namespace f4m_141d62be0
#pragma pop_macro("NDEBUG")

// @f4 0x141d62d30
namespace f4m_141d62d30 {
int FUN_141d62d30(int value, uint8_t roundUp)
{
    if (value == 0)
        return 0;

    if (value > 0) {
        int count = 0;
        int shifted = value;
        do {
            ++count;
            shifted >>= 1;
        } while (shifted != 0);
        return count + (roundUp != 0 ? 1 : 0);
    }

    int count = 0;
    while (value < -1) {
        value >>= 1;
        ++count;
    }
    return count + 1;
}
}   // namespace f4m_141d62d30
