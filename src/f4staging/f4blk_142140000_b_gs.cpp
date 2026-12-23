// src/f4staging/f4blk_142140000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include <string.h>

// @f4 0x14214b960
namespace f4m_14214b960 {
struct ID3D11InputLayout;
struct ID3D11VertexShader;
struct ID3D11PixelShader;
struct ID3D11ShaderResourceView;
struct ID3D11SamplerState;

namespace Scaleform
{
// src: Reasoned names for the heap interface and tagged string storage.
class MemoryHeap
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void Free(void* allocation);
};

extern MemoryHeap* DAT_146577eb0;

class String
{
public:
    String(const char* text);
    String(const String& other);
    void Release()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(TaggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            DAT_146577eb0->Free(data);
    }

private:
    struct DataDesc
    {
        size_t Size;
        long RefCount;
    };

    uintptr_t TaggedData;
};

namespace Render
{
class Texture;
struct VertexFormat;

// src: PC_PDB_2019 0x14214b960
template <class T>
class Matrix2x4Data
{
public:
    T M[2][4]; // src: Reasoned name for the row-major coefficients.
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

// src: Reasoned names for the default image sampler mode.
struct ImageFillMode
{
    ImageFillMode() : Mode(0) {}
    ImageFillMode(const ImageFillMode& other) : Mode(other.Mode) {}

    unsigned char Mode;
};

enum EventType
{
    Event_DrawableCopyback = 22 // src: "HAL::DrawableCopyback"
};

class RenderEvent
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void Begin(String label); // src: Reasoned from the scoped render event.
    virtual void End(); // src: Reasoned from the scoped render event.
};

class ScopedRenderEvent
{
public:
    ScopedRenderEvent(RenderEvent& event, String label) : Event(event)
    {
        Event.Begin(label);
        label.Release();
    }

    void End()
    {
        Event.End();
    }

private:
    RenderEvent& Event;
};

namespace D3D1x
{
struct Uniform;
struct VertexShaderDesc;
struct ShaderDesc
{
    enum ShaderType
    {
        ST_Copyback = 3 // src: Reasoned from the copyback shader selection.
    };
};
class VertexShader;
class PixelShader;
class HAL;

// src: Reasoned names for the shader and input layout bindings.
struct ShaderPair
{
    const VertexShaderDesc* VertexDesc;
    const ShaderDesc* PixelDesc;
    VertexShader* Vertex;
    PixelShader* Pixel;
    ID3D11InputLayout* Layout;
};

class ShaderManager
{
    // src: PC_PDB_2019 0x14214b960. The shader manager occupies this subobject.
    std::aligned_storage<225648, 8>::type ManagerState;
};
}

// src: PC_PDB_2019 0x142152070
template <class UniformType, class ShaderPairType>
class ShaderInterfaceBase
{
public:
    void SetUniform(const ShaderPairType& shaders, unsigned index, const float* values,
                    unsigned count, unsigned batch, unsigned arrayOffset);

protected:
    // src: Reasoned names for the constant and resource state used by the shader interface.
    float UniformData[1024];
    bool UniformSet[256];
    struct ShaderBindings
    {
        ID3D11VertexShader* VertexShader;
        ID3D11PixelShader* PixelShader;
        ID3D11InputLayout* InputLayout;
    };
    ShaderBindings AppliedShaders;
    bool HasAppliedShaders;
    ID3D11ShaderResourceView* AppliedTextures[4];
    bool PrimitiveOpen;
};

namespace D3D1x
{
// src: PC_PDB_2019 0x14233c6a0
class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
{
public:
    bool SetStaticShader(ShaderDesc::ShaderType type, const VertexFormat* format);
    void SetTexture(ShaderPair shaders, unsigned index, Texture* texture,
                    ImageFillMode fillMode, unsigned stage);
    void Finish(unsigned meshCount);

    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;

        PrimitiveOpen = true;
        memset(&AppliedShaders, 0, sizeof(AppliedShaders));
        HasAppliedShaders = false;
        memset(AppliedTextures, 0, sizeof(AppliedTextures));
    }

    const ShaderPair& GetCurrentShaders() const { return CurrentShaders; }

private:
    HAL* RenderHAL;
    ShaderPair CurrentShaders;
    ID3D11SamplerState* AppliedSamplers[3];
};
}

// src: PC_PDB_2019 0x142332fd0
class HAL
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual void ReservedSlot46();
    virtual void ReservedSlot47();
    virtual void ReservedSlot48();
    virtual void ReservedSlot49();
    virtual void ReservedSlot50();
    virtual void ReservedSlot51();
    virtual void ReservedSlot52();
    virtual void ReservedSlot53();
    virtual void ReservedSlot54();
    virtual void ReservedSlot55();
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual RenderEvent& GetEvent(EventType event);
    virtual void ReservedSlot61();
    virtual void ReservedSlot62();
    virtual void ReservedSlot63();
    virtual void ReservedSlot64();
    virtual void ReservedSlot65();
    virtual void ReservedSlot66();
    virtual void ReservedSlot67();
    virtual void ReservedSlot68();
    virtual void ReservedSlot69();
    virtual void ReservedSlot70();
    virtual void ReservedSlot71();
    virtual void ReservedSlot72();
    virtual void ReservedSlot73();
    virtual void ReservedSlot74();
    virtual void drawScreenQuad(); // src: PC_PDB_2019 0x142154900

private:
    // src: PC_PDB_2019 0x14214b960. The base subobject ends at Shader.
    std::aligned_storage<808, 8>::type RenderState;
};

// src: PC_PDB_2019 0x14214b960
template <class Manager, class Interface>
class ShaderHAL : public HAL
{
public:
    virtual void DrawableCopyback(Texture* source, const Matrix2x4<float>& mvpOriginal,
                                  const Matrix2x4<float>& texgen, unsigned int flagMask);

private:
    const D3D1x::ShaderPair Shader;
    Manager SManager;
    Interface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];
};

enum CopybackUniform
{
    Uniform_MVP = 12,     // src: Reasoned from the transformed quad.
    Uniform_Texture = 19, // src: Reasoned from the source texture binding.
    Uniform_Texgen = 20   // src: Reasoned from the texture coordinate matrix.
};

// src: PC_PDB_2019 0x14214b960
template <>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawableCopyback(
    Texture* source, const Matrix2x4<float>& mvpOriginal, const Matrix2x4<float>& texgen,
    unsigned int)
{
    ScopedRenderEvent event(GetEvent(Event_DrawableCopyback), String("HAL::DrawableCopyback"));

    D3D1x::ShaderInterface& shaderData = ShaderData;
    shaderData.SetStaticShader(D3D1x::ShaderDesc::ST_Copyback, MappedXY16iAlphaTexture[1]);
    shaderData.BeginPrimitive();

    Matrix2x4Data<float> mvp = {{
        { mvpOriginal.M[0][0], mvpOriginal.M[0][1], mvpOriginal.M[0][2], mvpOriginal.M[0][3] },
        { mvpOriginal.M[1][0], mvpOriginal.M[1][1], mvpOriginal.M[1][2], mvpOriginal.M[1][3] }
    }};
    shaderData.SetUniform(shaderData.GetCurrentShaders(), Uniform_MVP, mvp.M[0], 8, 0, 0);
    shaderData.SetUniform(shaderData.GetCurrentShaders(), Uniform_Texgen, texgen.M[0], 8, 0, 0);
    shaderData.SetTexture(shaderData.GetCurrentShaders(), Uniform_Texture, source, ImageFillMode(), 0);
    shaderData.Finish(1);
    drawScreenQuad();
    event.End();
}
}
}
}   // namespace f4m_14214b960

// @f4 0x14214bce0
namespace f4m_14214bce0 {
// src: PC_PDB_2019 0x14214bce0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template Size)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(const Size<T>& sz) { Width = sz.Width; Height = sz.Height; }

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (class template Matrix2x4, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned)
        template <class T>
        class Matrix2x4Data
        {
        public:
            static const unsigned Rows = 2;
            T M[Rows][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            static const unsigned Rows = 2;
            __declspec(align(16)) float M[Rows][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;
            Matrix2x4() {}
            Matrix2x4(T m00, T m01, T m02, T m03, T m10, T m11, T m12, T m13)
            {
                M[0][0] = m00; M[0][1] = m01; M[0][2] = m02; M[0][3] = m03;
                M[1][0] = m10; M[1][1] = m11; M[1][2] = m12; M[1][3] = m13;
            }
            Matrix2x4(const Matrix2x4& src) { *this = src; }

            Matrix2x4& operator=(const Matrix2x4& src)
            {
                M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
                M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
                return *this;
            }

            T& Tx() { return M[0][3]; }
            T& Ty() { return M[1][3]; }

            static Matrix2x4 Translation(T dx, T dy) { return Matrix2x4(1, 0, 0, dx, 0, 1, 0, dy); }
            static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, 0, sy, 0, 0); }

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

            Matrix2x4& PrependScaling(T sx, T sy) { return Prepend(Scaling(sx, sy)); }
            Matrix2x4& PrependTranslation(T dx, T dy)
            {
                M[0][3] += M[0][0] * dx + M[0][1] * dy;
                M[1][3] += M[1][0] * dx + M[1][1] * dy;
                return *this;
            }
        };

        // src: PDB 1.10.155 (class and struct stand-ins: only named)
        class Cxform;
        class Texture;
        struct VertexFormat;

        // src: PDB 1.10.155 (enums of the image fill mode, written after the Scaleform GFx 4.3 source)
        enum WrapMode
        {
            Wrap_Repeat = 0x00,
            Wrap_Clamp = 0x01
        };
        enum SampleMode
        {
            Sample_Point = 0x00,
            Sample_Linear = 0x02
        };

        // src: PDB 1.10.155 (struct ImageFillMode)
        struct ImageFillMode
        {
            unsigned char Fill;
            ImageFillMode(WrapMode wrap, SampleMode sample) : Fill((unsigned char)(wrap | sample)) {}
            ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) {}
        };

        namespace D3D1x
        {
            struct Uniform;
            struct ShaderDesc;
            class Texture;
            struct VertexShader;
            struct FragShader;

            // src: PDB 1.10.155 (struct UniformVar, written after the Scaleform GFx 4.3 source)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct BatchVar)
            struct BatchVar
            {
                signed char Array;
                signed char Offset;
                unsigned char Size;
            };

            // src: PDB 1.10.155 (struct, the shader descriptions: only the uniform tables are used here)
            struct VertexShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
                unsigned char unknown030[0x88];
            };
            struct FragShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
            };

            // src: PDB 1.10.155 (struct, the pair of current shaders)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;
            };
        }

        // src: PDB 1.10.155 (uniform slot numbers, the ones used here)
        namespace Uniforms
        {
            enum
            {
                SU_mvp = 0xc,
                SU_tex = 0x13,
                SU_texgen = 0x14
            };
        }

        // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform and texture bookkeeping)
        template <class UniformT, class ShaderPairT>
        class ShaderInterfaceBase
        {
        public:
            // src: PC_PDB_2019 0x142151fa0 (function name, parameter names)
            // @f4-second-body 0x142151fa0
            void SetUniform0(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pVDesc->Uniforms[var].ShadowOffset + sd.pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                if (sd.pFDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pFDesc->Uniforms[var].ShadowOffset + sd.pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                UniformSet[var] = 1;
            }

            // src: PC_PDB_2019 0x142152070 (function name, parameter names)
            // @f4-second-body 0x142152070
            void SetUniform(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pVDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pVDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pVDesc->Uniforms[arrayVar].BatchSize + sd.pVDesc->BatchUniforms[var].Offset + index);
                }
                else if (sd.pFDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pFDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pFDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pFDesc->Uniforms[arrayVar].BatchSize + sd.pFDesc->BatchUniforms[var].Offset + index);
                }
                else
                    SetUniform0(sd, var, v, n, index, batch);
            }

            void SetMatrix(const ShaderPairT& sd, unsigned var, const Matrix2x4<float>& m, unsigned index = 0, unsigned batch = 0)
            {
                const float* rows = &m.M[0][0];
                SetUniform(sd, var, rows, 8, index * 2, batch);
            }

            const ShaderPairT& GetCurrentShaders() const { return CurShaders; }

            float UniformData[0x440];           // +0x0
            unsigned char UniformSet[0x19];     // +0x1100
            Render::Texture* Textures[4];       // +0x1120
            bool PrimitiveOpen;                 // +0x1140
            unsigned char unknown141[0xf];
            ShaderPairT CurShaders;             // +0x1150
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
            {
            public:
                void SetTexture(ShaderPair pso, unsigned stage, Render::Texture* ptexture, Render::ImageFillMode fm, unsigned index = 0);
                void Finish(unsigned meshCount);
            };
        }

        // src: PDB 1.10.155 (class template; only the drawable finish entry is written here)
        template <class SDesc, class VSDesc, class UDesc, class SI, class Tex>
        class StaticShaderManager
        {
        public:
            enum DrawableImageFlags
            {
                CPF_HalfPixelOffset = 0x1,
                CPF_InvertedViewport = 0x2
            };

            bool DrawableFinish(unsigned srcCount, Render::Texture** tex, const Matrix2x4<float>* texgen, Size<int> texsize,
                                const Matrix2x4<float>& mvpOriginal, SI* psi, unsigned flags);
        };

        template <>
        bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                 D3D1x::Texture>::DrawableFinish(unsigned srcCount, Render::Texture** tex,
                                                                 const Matrix2x4<float>* texgen, Size<int> texsize,
                                                                 const Matrix2x4<float>& mvpOriginal,
                                                                 D3D1x::ShaderInterface* psi, unsigned flags)
        {
            const D3D1x::ShaderPair& pso = psi->GetCurrentShaders();

            Matrix2x4<float> mvp = mvpOriginal;

            if (flags & CPF_InvertedViewport)
            {
                mvp.PrependTranslation(0.0f, 1.0f);
                mvp.PrependScaling(1.0f, -1.0f);
            }
            if (flags & CPF_HalfPixelOffset)
            {
                mvp.Tx() -= 1.0f / texsize.Width;
                mvp.Ty() += 1.0f / texsize.Height;
            }

            psi->SetMatrix(pso, Uniforms::SU_mvp, mvp);

            for (unsigned i = 0; i < srcCount; ++i)
            {
                psi->SetTexture(pso, Uniforms::SU_tex, tex[i], ImageFillMode(Wrap_Clamp, Sample_Point), i);
                psi->SetMatrix(pso, Uniforms::SU_texgen, texgen[i], i);
            }
            psi->Finish(1);
            return true;
        }
    }
}
}   // namespace f4m_14214bce0
