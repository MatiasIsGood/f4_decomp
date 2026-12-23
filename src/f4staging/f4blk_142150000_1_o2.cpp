// src/f4staging/f4blk_142150000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x142151240
namespace f4m_142151240 {
// Empty stub: returns immediately without touching any state.
void FUN_142151240() {
}
}   // namespace f4m_142151240

// @f4 0x142151250
namespace f4m_142151250 {
namespace Scaleform { namespace Render {

template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    void SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty);
};

// src: PC_PDB_2019 0x142151250
template <class T>
void Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
{
    this->M[0][0] = v0_Sx;
    this->M[0][1] = v1_ShX;
    this->M[0][2] = 0;
    this->M[0][3] = v2_Tx;
    this->M[1][0] = v3_Shy;
    this->M[1][1] = v4_Sy;
    this->M[1][2] = 0;
    this->M[1][3] = v5_Ty;
}

template class Matrix2x4<float>;

}}
}   // namespace f4m_142151250

// @f4 0x1421513b0
namespace f4m_1421513b0 {
void FUN_142152070(void* arg0, void* arg1, void* arg2, void* arg3, uint32_t a, uint32_t b, uint32_t c);

void FUN_1421513b0(void* arg0, void* arg1, void* arg2, void* arg3, uint32_t count, uint32_t extra)
{
    uint32_t doubled = count + count;
    FUN_142152070(arg0, arg1, arg2, arg3, 8, doubled, extra);
}
}   // namespace f4m_1421513b0

// @f4 0x142151eb0
namespace f4m_142151eb0 {
void FUN_142151eb0(int64_t argument1,uint32_t argument2)
{
  *(uint32_t *)(*(int64_t *)(argument1 + 0x28) + 0x284) = argument2;
  *(uint8_t *)(*(int64_t *)(argument1 + 0x28) + 0x280) = 1;
  return;
}
}   // namespace f4m_142151eb0

// @f4 0x142151ed0
namespace f4m_142151ed0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x288];
    void* m288; // +0x288
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void FUN_142151ed0(Object* apArg1, void* apArg2)
{
    Object2* value2 = apArg1->m28;
    if (apArg2 != 0)
    {
        void* value = apArg1->m28;
        FUN_14210ebf0(apArg2, apArg2);
        value2 = (Object2*)value;
    }
    if (value2->m288 != 0)
    {
        FUN_14210ec90(value2->m288);
    }
    value2->m288 = apArg2;
}
}   // namespace f4m_142151ed0

// @f4 0x142151f20
namespace f4m_142151f20 {
extern float DAT_142c48d60;
extern float DAT_142ebc5ec;

struct Param_142151f20 {
    float value;        
    float unk04;
    float unk08;
    float unk0c;
};

struct Handler_142151f20 {
    virtual void unk00();
    virtual void unk08(Param_142151f20* param);
};

struct Owner_142151f20 {
    char unk00[0x28];
    void* unk28;
};

struct Inner_142151f20 {
    char unk00[0x288];
    Handler_142151f20* handler;
};

void FUN_142151f20(Owner_142151f20* owner, Param_142151f20* param)
{
    if (param->value == 0.0f)
    {
        float one = DAT_142c48d60;
        float d = param->unk0c;
        float root = sqrtf(one / d / d + one);
        param->value = param->unk08 / root * DAT_142ebc5ec;
    }

    Inner_142151f20* inner = (Inner_142151f20*)owner->unk28;
    Handler_142151f20* handler = inner->handler;
    if (handler != 0)
        handler->unk08(param);
}
}   // namespace f4m_142151f20

// @f4 0x142151fa0
namespace f4m_142151fa0 {
// src: PC_PDB_2019 0x142151fa0
namespace Scaleform { namespace Render {

class Texture;
class VertexFormat;

namespace D3D1x {
struct Uniform
{
    short ShadowOffset;          // +0x00
    short Location;              // +0x02
    unsigned char ElementSize;   // +0x04
    unsigned char pad05;
    short Size;                  // +0x06
    short BatchSize;             // +0x08
};
struct ShaderDescBase { char pad[0x20]; const Uniform* Uniforms; };
struct VertexShaderDesc : ShaderDescBase {};
struct FragShaderDesc : ShaderDescBase {};
struct VertexShader;
struct FragShader;
struct ShaderPair
{
    const VertexShader* pVS;
    const VertexShaderDesc* pVDesc;
    const FragShader* pFS;
    const FragShaderDesc* pFDesc;
    const VertexFormat* pVFormat;
};
}

template <class Uniform, class Shader> class ShaderInterfaceBase
{
public:
    void SetUniform0(const Shader& sd, unsigned int var, const float* v, unsigned int n, unsigned int index, unsigned int batch)
    {
        if (sd.pVDesc->Uniforms[var].Size)
            memcpy(UniformData + sd.pVDesc->Uniforms[var].Location + index * sd.pVDesc->Uniforms[var].ElementSize, v, n * sizeof(float));
        if (sd.pFDesc->Uniforms[var].Size)
            memcpy(UniformData + sd.pFDesc->Uniforms[var].Location + index * sd.pFDesc->Uniforms[var].ElementSize, v, n * sizeof(float));
        UniformSet[var] = true;
    }
    float UniformData[1088];      // +0x0000
    bool UniformSet[25];          // +0x1100
    Texture* Textures[4];         // +0x1120
    bool PrimitiveOpen;           // +0x1140
};

template void ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::SetUniform0(const D3D1x::ShaderPair&, unsigned int, const float*, unsigned int, unsigned int, unsigned int);

} }
}   // namespace f4m_142151fa0
