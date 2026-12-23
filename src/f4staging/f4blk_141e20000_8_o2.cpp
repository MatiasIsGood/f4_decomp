// src/f4staging/f4blk_141e20000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e28060
namespace f4m_141e28060 {
class hclUpdateAllVertexFramesOperator;

// src: RTTI (slot 8 of hclUpdateAllVertexFramesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141e28060(hclUpdateAllVertexFramesOperator* object)
{
}
}   // namespace f4m_141e28060

// @f4 0x141e28070
namespace f4m_141e28070 {
struct Operator_141e28070
{
    uint8_t unk00[0x88];    
    uint8_t enableN;        
    uint8_t enableT;        
    uint8_t enableTB;       
};

struct Buffer_141e28070
{
    uint8_t unk00[0x20];    
    uint8_t input0Simd;     
    uint8_t unk21[0x27];    
    uint8_t input1Simd;     
    uint8_t unk49[0x07];    
    void* firstBuffer;      
    uint8_t unk58[0x08];    
    uint8_t output0Simd;    
    uint8_t unk61[0x07];    
    void* secondBuffer;     
    uint8_t unk70[0x08];    
    uint8_t output1Simd;    
};

extern "C" void FUN_141e284c0(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void FUN_141e29610(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void FUN_141e2a680(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void FUN_141e2ae20(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void FUN_141e2b600(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void FUN_141e2bd60(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void FUN_141e2c540(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void FUN_141e2cee0(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void FUN_141e2d8f0(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void FUN_141e2e2a0(const Operator_141e28070* oper, Buffer_141e28070* buffer);
extern "C" void FUN_141e2ecb0(const Operator_141e28070* oper, Buffer_141e28070* buffer);

void FUN_141e28070(const Operator_141e28070* oper, Buffer_141e28070* buffer)
{
    uint8_t a = buffer->input0Simd & 1;
    uint8_t b = buffer->input1Simd & 1;

    if (oper->enableN != 0)
    {
        uint8_t mode = (uint8_t)(a + a + b);
        switch (mode)
        {
        case 0:
            FUN_141e284c0(oper, buffer);
            break;
        case 1:
            FUN_141e284c0(oper, buffer);
            break;
        case 2:
            FUN_141e284c0(oper, buffer);
            break;
        case 3:
            FUN_141e29610(oper, buffer);
            break;
        }
    }

    if (oper->enableT != 0 && buffer->firstBuffer != 0)
    {
        uint8_t c = buffer->output0Simd & 1;
        if (oper->enableTB != 0 && buffer->secondBuffer != 0)
        {
            uint8_t d = buffer->output1Simd & 1;
            uint8_t index = (uint8_t)(a + a + b);
            index = (uint8_t)((uint8_t)(index << 1) + c);
            index = (uint8_t)((uint8_t)(index << 1) + d);
            switch (index)
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                FUN_141e2c540(oper, buffer);
                break;
            case 8:
            case 9:
            case 10:
                FUN_141e2e2a0(oper, buffer);
                break;
            case 11:
                FUN_141e2ecb0(oper, buffer);
                break;
            case 12:
            case 13:
            case 14:
                FUN_141e2cee0(oper, buffer);
                break;
            case 15:
                FUN_141e2d8f0(oper, buffer);
                break;
            }
        }
        else
        {
            uint8_t index = (uint8_t)(a + a + b);
            index = (uint8_t)((uint8_t)(index << 1) + c);
            switch (index)
            {
            case 0:
            case 1:
            case 2:
            case 3:
                FUN_141e2a680(oper, buffer);
                break;
            case 4:
            case 5:
                FUN_141e2bd60(oper, buffer);
                break;
            case 6:
                FUN_141e2ae20(oper, buffer);
                break;
            case 7:
                FUN_141e2b600(oper, buffer);
                break;
            }
        }
    }
}
}   // namespace f4m_141e28070

// @f4 0x141e282b0
namespace f4m_141e282b0 {
extern __declspec(align(16)) const hkInt32 DAT_142c66af0[4];

class hclNormalsFlipper {
public:
    static void FUN_141e282b0(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                               hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7);
};

// src: PC_PDB_2019 0x141ebf770
void hclNormalsFlipper::FUN_141e282b0(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                                       hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7)
{
    const hkVector4f& one = hkVector4f::getConstant<HK_QUADREAL_1>();
    const hkQuadFloat32 twoQuad = *(__m128*)DAT_142c66af0;
    hkVector4f two; two.m_quad = twoQuad;

    hkVector4f f0; f0.setAll(hkFloat32(byte_flip >> 7));
    hkVector4f f1; f1.setAll(hkFloat32((byte_flip >> 6) & 1));
    hkVector4f f2; f2.setAll(hkFloat32((byte_flip >> 5) & 1));
    hkVector4f f3; f3.setAll(hkFloat32((byte_flip >> 4) & 1));
    hkVector4f f4; f4.setAll(hkFloat32((byte_flip >> 3) & 1));
    hkVector4f f5; f5.setAll(hkFloat32((byte_flip >> 2) & 1));
    hkVector4f f6; f6.setAll(hkFloat32((byte_flip >> 1) & 1));
    hkVector4f f7; f7.setAll(hkFloat32(byte_flip & 1));

    f0.mul(two); f0.setSub(one, f0);
    f1.mul(two); f1.setSub(one, f1);
    f2.mul(two); f2.setSub(one, f2);
    f3.mul(two); f3.setSub(one, f3);
    f4.mul(two); f4.setSub(one, f4);
    f5.mul(two); f5.setSub(one, f5);
    f6.mul(two); f6.setSub(one, f6);
    f7.mul(two); f7.setSub(one, f7);

    N0.mul(f0);
    N1.mul(f1);
    N2.mul(f2);
    N3.mul(f3);
    N4.mul(f4);
    N5.mul(f5);
    N6.mul(f6);
    N7.mul(f7);
}
}   // namespace f4m_141e282b0
