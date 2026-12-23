// src/f4staging/f4blk_142150000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>
#include <string.h>

// @f4 0x142150040
namespace f4m_142150040 {
struct F4Size
{
    int Width;
    int Height;
};

struct F4ShaderInterface
{
    char reserved[0x1100];
    bool uniformSet[25];
    void* textures[4];
    bool primitiveOpen;
};

extern "C"
{
    bool FUN_14233c6a0(void* psi, int shaderType, const void* pvf);
    bool FUN_14214bce0(void* self, int numTextures, void** tex, const void* texgen,
                       const F4Size* size, const void* mvp, F4ShaderInterface* psi,
                       unsigned int flags);

    bool FUN_142150040(void* self, void** tex, const void* texgen, const F4Size* texsize,
                       const void* mvp, bool mergeAlpha, bool destAlpha,
                       const void* pvf, F4ShaderInterface* psi, unsigned int flags)
    {
        int shaderType = 0xe0000;
        if (tex[2] != nullptr)
            shaderType = 0xe0080;

        if (!destAlpha)
            shaderType += 0x20;
        else if (mergeAlpha)
            shaderType += 0x40;

        if (!FUN_14233c6a0(psi, shaderType, pvf))
            return false;

        if (!psi->primitiveOpen)
        {
            psi->primitiveOpen = true;
            memset(psi->uniformSet, 0, sizeof(psi->uniformSet));
            memset(psi->textures, 0, sizeof(psi->textures));
        }

        F4Size size;
        size.Width = texsize->Width;
        size.Height = texsize->Height;
        return FUN_14214bce0(self, 2 + (tex[2] != nullptr), tex, texgen, &size, mvp, psi, flags);
    }
}
}   // namespace f4m_142150040

// @f4 0x142150160
namespace f4m_142150160 {
// src: PC_PDB_2019 0x142150160 (function name, parameter names)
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

            friend Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
            {
                return Matrix2x4(m1).Prepend(m2);
            }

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
            class Texture;
            struct VertexShader;
            struct FragShader;

            // src: PDB 1.10.155 (struct, the shader type values used here)
            struct ShaderDesc
            {
                enum ShaderType
                {
                    ST_TexTGCxform = 0x11
                };
            };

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
            void SetCxform(const ShaderPairT& pso, const Cxform& cx, unsigned bind = 0, unsigned flags = 0);

            void BeginPrimitive()
            {
                if (PrimitiveOpen)
                    return;
                PrimitiveOpen = true;
                memset(UniformSet, 0, sizeof(UniformSet));
                memset(Textures, 0, sizeof(Textures));
            }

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
                bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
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

            bool SetDrawableCxform(Render::Texture** tex, const Matrix2x4<float>* texgen, const Size<int>& texsize,
                                   const Cxform* cx, const VertexFormat* pvf, SI* psi, unsigned flags);

            bool DrawableFinish(unsigned srcCount, Render::Texture** tex, const Matrix2x4<float>* texgen, Size<int> texsize,
                                const Matrix2x4<float>& mvpOriginal, SI* psi, unsigned flags);
        };

        // src: PC_PDB_2019 0x14214bce0 (function name, parameter names)
        // @f4-second-body 0x14214bce0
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

        template <>
        bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                 D3D1x::Texture>::SetDrawableCxform(Render::Texture** tex, const Matrix2x4<float>* texgen,
                                                                    const Size<int>& texsize, const Cxform* cx,
                                                                    const VertexFormat* pvf, D3D1x::ShaderInterface* psi,
                                                                    unsigned flags)
        {
            if (!psi->SetStaticShader(D3D1x::ShaderDesc::ST_TexTGCxform, pvf))
                return false;
            psi->BeginPrimitive();
            const D3D1x::ShaderPair& pso = psi->GetCurrentShaders();

            psi->SetCxform(pso, *cx);

            Matrix2x4<float> mvp = Matrix2x4<float>::Scaling(2, -2) * Matrix2x4<float>::Translation(-0.5f, -0.5f);
            return DrawableFinish(1, tex, texgen, texsize, mvp, psi, flags);
        }
    }
}
}   // namespace f4m_142150160

// @f4 0x142150330
namespace f4m_142150330 {
// src: PC_PDB_2019 0x142150330 (function name, parameter names)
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

            friend Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
            {
                return Matrix2x4(m1).Prepend(m2);
            }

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

        // src: PDB 1.10.155 (class template Matrix4x4; written after the Scaleform GFx 4.3 source: four rows of four, 16-byte aligned for floats)
        template <class T>
        class Matrix4x4
        {
        public:
            __declspec(align(16)) T M[4][4];
        };

        // src: PDB 1.10.155 (class and struct stand-ins: only named)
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
            class Texture;
            struct VertexShader;
            struct FragShader;

            // src: PDB 1.10.155 (struct, the shader type values used here)
            struct ShaderDesc
            {
                enum ShaderType
                {
                    ST_DrawableMerge = 0x100000
                };
            };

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
            void BeginPrimitive()
            {
                if (PrimitiveOpen)
                    return;
                PrimitiveOpen = true;
                memset(UniformSet, 0, sizeof(UniformSet));
                memset(Textures, 0, sizeof(Textures));
            }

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
                bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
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

            bool SetDrawableMergeFill(Render::Texture** tex, const Matrix2x4<float>* texgen, const Size<int>& texsize,
                                      const Matrix4x4<float>* cxmul, const VertexFormat* pvf, SI* psi, unsigned flags);

            bool DrawableFinish(unsigned srcCount, Render::Texture** tex, const Matrix2x4<float>* texgen, Size<int> texsize,
                                const Matrix2x4<float>& mvpOriginal, SI* psi, unsigned flags);
        };

        // src: PC_PDB_2019 0x14214bce0 (function name, parameter names)
        // @f4-second-body 0x14214bce0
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

        template <>
        bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                 D3D1x::Texture>::SetDrawableMergeFill(Render::Texture** tex, const Matrix2x4<float>* texgen,
                                                                       const Size<int>& texsize, const Matrix4x4<float>* cxmul,
                                                                       const VertexFormat* pvf, D3D1x::ShaderInterface* psi,
                                                                       unsigned flags)
        {
            if (!psi->SetStaticShader(D3D1x::ShaderDesc::ST_DrawableMerge, pvf))
                return false;
            psi->BeginPrimitive();
            const D3D1x::ShaderPair& pso = psi->GetCurrentShaders();

            psi->SetUniform(pso, 5, &cxmul[0].M[0][0], 16);
            psi->SetUniform(pso, 6, &cxmul[1].M[0][0], 16);

            Matrix2x4<float> mvp = Matrix2x4<float>::Scaling(2, -2) * Matrix2x4<float>::Translation(-0.5f, -0.5f);
            return DrawableFinish(2, tex, texgen, texsize, mvp, psi, flags);
        }
    }
}
}   // namespace f4m_142150330

// @f4 0x142150550
namespace f4m_142150550 {
namespace Scaleform
{
namespace Render
{
    class Texture;
    struct VertexFormat;

    template <class T>
    class Matrix2x4;

    template <class T>
    class Size
    {
    public:
        T Width;
        T Height;

        Size(const Size<T>& size) : Width(size.Width), Height(size.Height) {}
    };

    enum WrapMode
    {
        Wrap_Repeat = 0,
        Wrap_Clamp = 1
    };

    enum SampleMode
    {
        Sample_Point = 0,
        Sample_Linear = 2
    };

    struct ImageFillMode
    {
        unsigned char Fill;

        ImageFillMode(WrapMode wrap, SampleMode sample) : Fill(static_cast<unsigned char>(wrap | sample)) {}
        ImageFillMode(const ImageFillMode& mode) : Fill(mode.Fill) {}
    };

    // Uniform values and texture bindings collected for the primitive being drawn.
    template <class Uniforms, class Shader>
    class ShaderInterfaceBase
    {
    public:
        float UniformData[0x440];
        bool UniformSet[25];
        Texture* Textures[4];
        bool PrimitiveOpen;

        void BeginPrimitive()
        {
            if (!PrimitiveOpen)
            {
                PrimitiveOpen = true;
                memset(UniformSet, 0, sizeof(UniformSet));
                memset(Textures, 0, sizeof(Textures));
            }
        }
    };

    namespace D3D1x
    {
        class HAL;
        class Texture;
        struct VertexShaderDesc;
        struct FragShaderDesc;
        struct VertexShader;
        struct FragShader;

        struct ShaderDesc
        {
            enum ShaderType
            {
                ST_DrawablePaletteMap = 0x140000
            };
        };

        struct Uniform
        {
            enum UniformType
            {
                SU_srctex = 0x11
            };
        };

        struct ShaderPair
        {
            const VertexShader* pVS;
            const VertexShaderDesc* pVDesc;
            const FragShader* pFS;
            const FragShaderDesc* pFDesc;
            const VertexFormat* pVFormat;
        };

        class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
        {
        public:
            HAL* pHal;
            ShaderPair CurShaders;

            const ShaderPair& GetCurrentShaders() const { return CurShaders; }
            bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
            void SetTexture(ShaderPair sp, unsigned stage, Render::Texture* ptexture, ImageFillMode fm, unsigned index);
        };
    }

    template <class ShaderDesc, class VertexShaderDesc, class Uniform, class ShaderInterface, class NativeTexture>
    class StaticShaderManager
    {
    public:
        bool DrawableFinish(unsigned textureCount, Texture** tex, const Matrix2x4<float>* texgen, Size<int> texsize,
                            const Matrix2x4<float>& mvp, ShaderInterface* psi, unsigned flags);
        bool SetDrawablePaletteMap(Texture** tex, const Matrix2x4<float>* texgen, Size<int> texsize,
                                   const Matrix2x4<float>& mvp, Texture* paletteMap, const VertexFormat* pvf,
                                   ShaderInterface* psi, unsigned flags);
    };
}
}

// src: PC_PDB_2019 0x142150550
template <>
bool Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::SetDrawablePaletteMap(
    Scaleform::Render::Texture** tex, const Scaleform::Render::Matrix2x4<float>* texgen, Scaleform::Render::Size<int> texsize,
    const Scaleform::Render::Matrix2x4<float>& mvp, Scaleform::Render::Texture* paletteMap,
    const Scaleform::Render::VertexFormat* pvf, Scaleform::Render::D3D1x::ShaderInterface* psi, unsigned flags)
{
    using namespace Scaleform::Render;

    if (!psi->SetStaticShader(D3D1x::ShaderDesc::ST_DrawablePaletteMap, pvf))
        return false;

    psi->BeginPrimitive();
    psi->SetTexture(psi->GetCurrentShaders(), D3D1x::Uniform::SU_srctex, paletteMap, ImageFillMode(Wrap_Clamp, Sample_Point), 0);
    return DrawableFinish(1, tex, texgen, texsize, mvp, psi, flags);
}
}   // namespace f4m_142150550

// @f4 0x1421506b0
namespace f4m_1421506b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    void* ma8; // +0xa8
};

void FUN_14210ebf0(void*);

void* FUN_1421506b0(Object* apArg1)
{
    if (apArg1->ma8 != 0)
    {
        FUN_14210ebf0(apArg1->ma8);
    }
    return apArg1->ma8;
}
}   // namespace f4m_1421506b0

// @f4 0x1421506e0
namespace f4m_1421506e0 {
extern uint64_t FUN_142152690(void);
extern void FUN_14233c6a0(uint64_t, uint64_t, uint64_t);

int64_t FUN_1421506e0(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4,uint64_t argument5,int64_t argument6)
{
  uint32_t value1;

  value1 = (uint32_t)FUN_142152690();
  FUN_14233c6a0((uint64_t)(argument6), (uint64_t)(value1), (uint64_t)(argument5));
  if (*(char *)(argument6 + 0x1140) == '\0') {
    *(uint8_t *)(argument6 + 0x1140) = 1;
    *(uint64_t *)(argument6 + 0x1100) = 0;
    *(uint64_t *)(argument6 + 0x1108) = 0;
    *(uint64_t *)(argument6 + 0x1110) = 0;
    *(uint8_t *)(argument6 + 0x1118) = 0;
    *(uint64_t *)(argument6 + 0x1120) = 0;
    *(uint64_t *)(argument6 + 0x1128) = 0;
    *(uint64_t *)(argument6 + 0x1130) = 0;
    *(uint64_t *)(argument6 + 0x1138) = 0;
  }
  return argument6 + 0x1150;
}
}   // namespace f4m_1421506e0

// @f4 0x142150760
namespace f4m_142150760 {
struct Obj_142150760 { unsigned f; virtual void FUN_142150760(int, unsigned flags); };
void Obj_142150760::FUN_142150760(int, unsigned flags) { f = flags; }
}   // namespace f4m_142150760

// @f4 0x142150770
namespace f4m_142150770 {
// Empty stub: returns immediately without touching any state.
void FUN_142150770() {
}
}   // namespace f4m_142150770
