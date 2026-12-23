// src/f4staging/f4blk_142150000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421544c0
namespace f4m_1421544c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShaderHAL.h, ShaderHAL::drawMaskClearRectangles (D3D1x instantiation)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Shader.h (ShaderInterfaceBase::BeginPrimitive/SetUniform/SetUniform0), Render_Color.h (GetRGBAFloat)
// src: PC_PDB_2019 0x1421544c0


namespace Scaleform {

typedef size_t UPInt;

class IMemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* DAT_146577eb0_heap;

struct StringData { UPInt Size; long RefCount; };

class String {
public:
    UPInt HData;
    String(const char* s);
    String(const String& s);
    ~String()
    {
        StringData* d = (StringData*)(HData & ~(UPInt)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            DAT_146577eb0_heap->Free(d);
    }
};

namespace Render {

typedef unsigned char UByte;
typedef unsigned int UInt32;

struct Color {
    UByte Blue, Green, Red, Alpha;
    Color(UInt32 c) { *(UInt32*)this = c; }
    Color(const Color& c) { *(UInt32*)this = *(const UInt32*)&c; }
    UByte GetRed() const { return Red; }
    UByte GetGreen() const { return Green; }
    UByte GetBlue() const { return Blue; }
    UByte GetAlpha() const { return Alpha; }
    void GetRGBFloat(float* pr, float* pg, float* pb) const
    {
        *pr = GetRed()   == 0 ? 0 : GetRed()   / float(255);
        *pg = GetGreen() == 0 ? 0 : GetGreen() / float(255);
        *pb = GetBlue()  == 0 ? 0 : GetBlue()  / float(255);
    }
    void GetAlphaFloat(float* pa) const { *pa = GetAlpha() == 0 ? 0 : GetAlpha() / float(255); }
    void GetRGBAFloat(float* pr, float* pg, float* pb, float* pa) const
    {
        GetRGBFloat(pr, pg, pb);
        GetAlphaFloat(pa);
    }
    void GetRGBAFloat(float* prgba) const { GetRGBAFloat(&prgba[0], &prgba[1], &prgba[2], &prgba[3]); }
};

struct Matrix2F { float M[2][4]; };

class RenderEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual void Begin(String eventName);
    virtual void End();
};

class ScopedRenderEvent {
public:
    ScopedRenderEvent(RenderEvent& evt, String eventName) : EventObj(evt) { EventObj.Begin(eventName); }
    ~ScopedRenderEvent() { EventObj.End(); }
private:
    RenderEvent& EventObj;
};

class ProfileModifier {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual Color GetClearColor(Color c) const;
    unsigned FillFlags;
};

namespace D3D1x {

struct UniformVar {
    short         Location;
    short         ShadowOffset;
    unsigned char ElementSize;
    short         Size;
    unsigned char ElementCount;
    unsigned char BatchSize;
};

struct BatchVar {
    signed char   Array;
    signed char   Offset;
    unsigned char Size;
};

struct VertexShaderDesc {
    int Type;
    int Version;
    unsigned Flags;
    const UByte* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar*   BatchUniforms;
};

struct FragShaderDesc {
    int Type;
    int Version;
    unsigned Flags;
    const UByte* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar*   BatchUniforms;
};

struct VertexFormat;

struct ShaderPair {
    const void*             pVS;
    const VertexShaderDesc* pVDesc;
    const void*             pFS;
    const FragShaderDesc*   pFDesc;
    const VertexFormat*     pVFormat;
    const ShaderPair* operator->() const { return this; }
};

enum { SU_cxmul = 5, SU_mvp = 12, SU_Count = 25, SU_TotalSize = 1088 };

class ShaderInterface {
public:
    float      UniformData[SU_TotalSize];
    bool       UniformSet[SU_Count];
    void*      Textures[4];
    bool       PrimitiveOpen;
    void*      pHal;
    ShaderPair CurShaders;
    void*      pLastVS;
    void*      pLastFS;
    void*      pLastDecl;

    bool FUN_14233c6a0(unsigned shader, const VertexFormat* pvf);
    void FUN_14233b480(unsigned meshCount);
    void FUN_142152070(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);

    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;
        PrimitiveOpen = true;
        memset(UniformSet, 0, sizeof(UniformSet));
        memset(Textures, 0, sizeof(Textures));
    }

    void SetUniform0(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
    {
        if (sd->pVDesc->Uniforms[var].Size)
        {
            memcpy(UniformData + sd->pVDesc->Uniforms[var].ShadowOffset +
                   sd->pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
        if (sd->pFDesc->Uniforms[var].Size)
        {
            memcpy(UniformData + sd->pFDesc->Uniforms[var].ShadowOffset +
                   sd->pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
        UniformSet[var] = 1;
    }

    void SetUniformInline(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
    {
        if (sd->pVDesc->BatchUniforms[var].Offset >= 0)
        {
            unsigned bvar = sd->pVDesc->BatchUniforms[var].Array;
            SetUniform0(sd, sd->pVDesc->BatchUniforms[var].Array, v, n,
                        batch * sd->pVDesc->Uniforms[bvar].BatchSize + sd->pVDesc->BatchUniforms[var].Offset + index);
        }
        else if (sd->pFDesc->BatchUniforms[var].Offset >= 0)
        {
            unsigned bvar = sd->pFDesc->BatchUniforms[var].Array;
            SetUniform0(sd, sd->pFDesc->BatchUniforms[var].Array, v, n,
                        batch * sd->pFDesc->Uniforms[bvar].BatchSize + sd->pFDesc->BatchUniforms[var].Offset + index);
        }
        else
            SetUniform0(sd, var, v, n, index, batch);
    }
};

class ShaderHAL {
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
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual RenderEvent& GetEvent(unsigned e);
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void setBatchUnitSquareVertexStream();
    virtual void setBatchUnitSquareVertexStreamPerDraw();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void drawPrimitive(unsigned indexCount, unsigned meshCount);
    char pad0[0x30 - 8];
    ProfileModifier Profiler;
    char pad1[0x374c8 - 0x30 - sizeof(ProfileModifier)];
    ShaderInterface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];

    void drawMaskClearRectangles(const Matrix2F* matrices, UPInt count);
};

void ShaderHAL::drawMaskClearRectangles(const Matrix2F* matrices, UPInt count)
{
    ScopedRenderEvent GPUEvent(GetEvent(8), "HAL::drawMaskClearRectangles");

    ShaderInterface* psi = &ShaderData;
    psi->FUN_14233c6a0(0x20002, MappedXY16iAlphaSolid[1]);
    psi->BeginPrimitive();
    const ShaderPair& pso = psi->CurShaders;
    unsigned drawRangeCount = 0;

    setBatchUnitSquareVertexStream();

    for (UPInt i = 0; i < count; i += (UPInt)drawRangeCount)
    {
        drawRangeCount = ((unsigned)count < 24u) ? (unsigned)count : 24u;

        if (i != 0)
            ShaderData.BeginPrimitive();

        for (unsigned j = 0; j < drawRangeCount; j++)
        {
            ShaderData.FUN_142152070(pso, SU_mvp, &matrices[i + j].M[0][0], 8, 0, j);

            float colorf[4];
            Color c = Profiler.GetClearColor(0xFF00007F);
            c.GetRGBAFloat(colorf);
            ShaderData.SetUniformInline(pso, SU_cxmul, colorf, 4);
        }
        ShaderData.FUN_14233b480(drawRangeCount);
        setBatchUnitSquareVertexStreamPerDraw();
        drawPrimitive(drawRangeCount * 6, drawRangeCount);
    }
}

}}}
}   // namespace f4m_1421544c0
