// src/f4staging/f4blk_142150000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142151290
namespace f4m_142151290 {
// src: PC_PDB_2019 0x142151290
extern const unsigned char DAT_143872fd0[16][5];
namespace Scaleform { namespace Render {
template<class T> class Matrix2x4 { public: T rows[2][4]; void SetToAppend(const Matrix2x4&,const Matrix2x4&,const Matrix2x4&); };
template<class T> class Matrix3x4 { public: T rows[3][4]; void MultiplyMatrix(const Matrix3x4&,const Matrix2x4<T>&); };
template<class T> class Matrix4x4 { public: T rows[4][4]; void MultiplyMatrix(const Matrix4x4&,const Matrix3x4<T>&); };
class MatrixState { public: char matrixData[0x1e0]; Matrix2x4<float> viewport; const Matrix4x4<float>& GetUVP() const; };
namespace MatrixPoolImpl {
struct DataHeader { void* owner; unsigned refs; unsigned short size; unsigned char units,format; };
class HMatrix {
public: DataHeader** handle;
    template<class M> const M& Get() const {
        DataHeader* data=*handle;
        int offset = DAT_143872fd0[data->format&15][4]*16;
        return *reinterpret_cast<const M*>(reinterpret_cast<const char*>(data+1)+offset);
    }
    bool Has3D() const { return ((*handle)->format & 16)!=0; }
};
}
namespace D3D1x { struct Uniform; struct ShaderPair; }
template<class U,class S> class ShaderInterfaceBase {
public:
    void SetUniform(const S&,unsigned,const float*,unsigned,unsigned,unsigned);
    void SetMatrix(const S&,unsigned,const Matrix2x4<float>&,const MatrixPoolImpl::HMatrix&,const MatrixState*,unsigned,unsigned);
};
template<> void ShaderInterfaceBase<D3D1x::Uniform,D3D1x::ShaderPair>::SetMatrix(const D3D1x::ShaderPair& sd,unsigned var,const Matrix2x4<float>& m1,const MatrixPoolImpl::HMatrix& m2,const MatrixState* matrices,unsigned index,unsigned batch) {
    if (m2.Has3D()) {
        Matrix3x4<float> model;
        model.MultiplyMatrix(m2.Get<Matrix3x4<float> >(),m1);
        Matrix4x4<float> final;
        final.MultiplyMatrix(matrices->GetUVP(),model);
        SetUniform(sd,var,final.rows[0],16,index,batch);
    } else {
        Matrix2x4<float> final;
        final.SetToAppend(m1,m2.Get<Matrix2x4<float> >(),matrices->viewport);
        SetUniform(sd,var,final.rows[0],8,index*2,batch);
    }
}
}}
}   // namespace f4m_142151290

// @f4 0x1421513e0
namespace f4m_1421513e0 {
// src: PC_PDB_2019 0x1421513e0 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template Ptr: the smart pointer, only the conversion to the pointer is used here)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum WrapMode and SampleMode, the values used here)
        enum WrapMode
        {
            Wrap_Clamp = 1
        };
        enum SampleMode
        {
            Sample_Linear = 2
        };

        // src: PDB 1.10.155 (enum PrimitiveFillType)
        enum PrimitiveFillType
        {
            PrimFill_None = 0,
            PrimFill_Mask = 1,
            PrimFill_SolidColor = 2,
            PrimFill_VColor = 3,
            PrimFill_VColor_EAlpha = 4,
            PrimFill_Texture = 5,
            PrimFill_Texture_EAlpha = 6,
            PrimFill_Texture_VColor = 7,
            PrimFill_Texture_VColor_EAlpha = 8,
            PrimFill_2Texture = 9,
            PrimFill_2Texture_EAlpha = 10,
            PrimFill_UVTexture = 11,
            PrimFill_UVTextureAlpha_VColor = 12,
            PrimFill_UVTextureDFAlpha_VColor = 13
        };

        // src: PDB 1.10.155 (enum PrimitiveFillFlags)
        enum PrimitiveFillFlags
        {
            FF_Multiply = 1,
            FF_Invert = 2,
            FF_AlphaWrite = 4,
            FF_Cxform = 8,
            FF_3DProjection = 0x10,
            FF_Blending = 0x20
        };

        // src: PDB 1.10.155 (class template Size)
        template <class T>
        class Size
        {
        public:
            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class template Matrix2x4, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& src) { *this = src; }
            Matrix2x4& operator=(const Matrix2x4& src)
            {
                M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
                M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
                return *this;
            }

            void SetIdentity()
            {
                M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
                M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
            }

            Matrix2x4& Append(const Matrix2x4& m);
        };

        // The library's static identity matrix has no name in the shared map.
        extern const Matrix2x4<float> DAT_1436d4300;

        // src: PDB 1.10.155 (class Color: the four 8-bit channels share the 32-bit value; the copy constructor is user-declared)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            Color(const Color& c) { Channels = c.Channels; }
            Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char a8 = 0)
            {
                Channels.Red = red;
                Channels.Green = green;
                Channels.Blue = blue;
                Channels.Alpha = a8;
            }

            unsigned char GetAlpha() const { return Channels.Alpha; }
            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }

            Rgb32 Channels;
        };

        // src: PDB 1.10.155 (class Cxform: two rows of four floats; the comparison stays in the library)
        class Cxform
        {
        public:
            bool operator!=(const Cxform& cx) const;
            bool RequiresBlend() const { return M[0][3] < 1.0f; }

            float M[2][4];
        };

        // The library's static identity transform has no name in the shared map.
        extern const Cxform DAT_14386c780;

        // src: PDB 1.10.155 (struct ImageFillMode: one byte of wrap and sample bits; the copy constructor is user-declared)
        struct ImageFillMode
        {
            ImageFillMode(WrapMode wrap, SampleMode sample) : Fill((unsigned char)(wrap | sample)) {}
            ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) {}

            unsigned char Fill;
        };

        // src: PDB 1.10.155 (class Texture: the stage count sits at +0x3d)
        class Texture
        {
        public:
            unsigned GetTextureStageCount() const { return TextureCount; }

            unsigned char unknown000[0x30];
            ImageSize ImgSize;                      // +0x30
            unsigned char unknown038[5];
            unsigned char TextureCount;             // +0x3d
        };

        // src: PDB 1.10.155 (class Mesh: the vertex matrix sits at +0xc0)
        class Mesh
        {
        public:
            unsigned char unknown000[0xc0];
            Matrix2x4<float> VertexMatrix;          // +0xc0
        };

        // src: PDB 1.10.155 (class MatrixState: only passed on here)
        class MatrixState;

        // src: PDB 1.10.155 (the matrix pool: handles to matrix data blocks; the element table has no name in the shared map)
        namespace MatrixPoolImpl
        {
            enum
            {
                Pool_DataUnitSize = 16
            };

            struct HMatrixConstants
            {
                enum ElementIndex
                {
                    Element_Cxform = 0,
                    Element_T0 = 1,
                    Element_T1 = 2,
                    Element_UserData = 3,
                    Element_Matrix = 4
                };

                enum FormatBits
                {
                    Has_TableMask = 15
                };

                struct ElementsInfo
                {
                    unsigned char Offsets[5];
                };
            };

            extern const HMatrixConstants::ElementsInfo DAT_143872fd0[16];

            // src: PDB 1.10.155 (class DataHeader: sits in memory before every matrix data set; the format byte is at +0xf)
            class DataHeader : public HMatrixConstants
            {
            public:
                unsigned char* GetDataStart() { return (unsigned char*)this + Pool_DataUnitSize; }
                void* GetData(ElementIndex index) { return GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize; }
                Matrix2x4<float>* GetTextureMatrixPtr(ElementIndex e) { return (Matrix2x4<float>*)GetData(e); }
                Cxform* GetCxformPtr() { return (Cxform*)GetData(Element_Cxform); }
                const ElementsInfo& GetElementInfo() const { return DAT_143872fd0[Format & Has_TableMask]; }
                bool FormatHasElement(ElementIndex index) { return (Format & (1 << index)) != 0; }

                void* pHandle;                      // +0x0
                unsigned long RefCount;             // +0x8
                short DataPageOffset;               // +0xc
                unsigned char UnitSize;             // +0xe
                unsigned char Format;               // +0xf
            };

            // src: PDB 1.10.155 (struct EntryHandle: points to the data header)
            struct EntryHandle
            {
                Matrix2x4<float>* GetTextureMatrixPtr(HMatrixConstants::ElementIndex e) { return pHeader->GetTextureMatrixPtr(e); }
                Cxform* GetCxformPtr() { return pHeader->GetCxformPtr(); }
                bool FormatHasElement(HMatrixConstants::ElementIndex index) const { return pHeader->FormatHasElement(index); }

                DataHeader* pHeader;
            };

            // src: PDB 1.10.155 (class HMatrix: a handle to the matrix data, the null handle points at the identity)
            class HMatrix : public HMatrixConstants
            {
            public:


                const Cxform& GetCxform() const
                {
                    if (!pHandle->FormatHasElement(Element_Cxform))
                        return DAT_14386c780;
                    return *pHandle->GetCxformPtr();
                }

                const Matrix2x4<float>& GetTextureMatrix(unsigned index) const
                {
                    ElementIndex element = (ElementIndex)(Element_T0 + index);
                    if (!pHandle->FormatHasElement(element))
                        return DAT_1436d4300;
                    return *pHandle->GetTextureMatrixPtr(element);
                }

                EntryHandle* pHandle;
            };
        }

        // src: PDB 1.10.155 (struct: the fill's data)
        struct PrimitiveFillData
        {
            PrimitiveFillType Type;                 // +0x0
            Color SolidColor;                       // +0x4
            ImageFillMode FillModes[2];             // +0x8
            Ptr<Texture> Textures[2];               // +0x10
            const void* pFormat;                    // +0x20
        };

        // The library's blend test on the fill data has no name in the shared map.
        bool FUN_14214f210(const PrimitiveFillData* data);
        // The library's solid test on a fill type has no name in the shared map.
        bool FUN_14232dc30(unsigned type);

        // src: PDB 1.10.155 (class PrimitiveFill: the fill data sits at +0x10)
        class PrimitiveFill
        {
        public:
            PrimitiveFillType GetType() const { return Data.Type; }
            Color GetSolidColor() const { return Data.SolidColor; }
            Texture* GetTexture(unsigned index) const { return Data.Textures[index]; }
            ImageFillMode GetFillMode(unsigned index) const { return Data.FillModes[index]; }

            unsigned char unknown000[0x10];
            PrimitiveFillData Data;                 // +0x10
            unsigned char unknown038[8];
        };

        // src: PDB 1.10.155 (class Primitive: only the mesh entry is used here)
        class Primitive
        {
        public:
            struct MeshEntry
            {
                MatrixPoolImpl::HMatrix M;          // +0x0
                Ptr<Mesh> pMesh;                    // +0x8
            };
        };

        // src: PDB 1.10.155 (class ProfileViews: the profiler; the slots this function calls are named, the others by their offset)
        class ProfileViews
        {
        public:
            virtual ~ProfileViews();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual PrimitiveFillType GetFillType(PrimitiveFillType type) const;
            virtual Color GetColor(Color c) const;
            virtual void unknown058();
            virtual Cxform GetCxform(const Cxform& cx) const;
            virtual void SetFillFlags(unsigned flags);
        };

        // src: PDB 1.10.155 (struct VertexFormat: only named)
        struct VertexFormat;

        namespace D3D1x
        {
            struct Uniform;
            struct VertexShader;
            struct FragShader;

            // src: PDB 1.10.155 (class Texture: the renderer's texture)
            class Texture : public Render::Texture
            {
            };

            // src: PDB 1.10.155 (struct, the shader type values used here)
            struct ShaderDesc
            {
                enum ShaderType
                {
                    ST_None = 0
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
                SU_cxmul = 5,
                SU_cxadd = 4,
                SU_mvp = 0xc,
                SU_tex = 0x13,
                SU_texgen = 0x14
            };
        }

        // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform bookkeeping; SetUniform0, SetUniform, SetColor, SetCxform and
        // GetParameterStage written in the class after the Scaleform GFx 4.3 source)
        template <class UniformT, class ShaderPairT>
        class ShaderInterfaceBase
        {
        public:
            unsigned GetParameterStage(const ShaderPairT& sd, unsigned var, int index = 0) const
            {
                if (sd.pVDesc->BatchUniforms[var].Offset >= 0 && index < sd.pVDesc->BatchUniforms[var].Size)
                    return 0x10000 | sd.pVDesc->BatchUniforms[var].Size;
                else if (sd.pVDesc->Uniforms[var].Location >= 0 && index < sd.pVDesc->Uniforms[var].Size)
                    return 0x10000 | sd.pVDesc->Uniforms[var].Size / sd.pVDesc->Uniforms[var].ElementSize;
                else if (sd.pFDesc->BatchUniforms[var].Offset >= 0 && index < sd.pFDesc->BatchUniforms[var].Size)
                    return 0x20000 | sd.pFDesc->BatchUniforms[var].Size;
                else if (sd.pFDesc->Uniforms[var].Location >= 0 && index < sd.pFDesc->Uniforms[var].Size)
                    return 0x20000 | sd.pFDesc->Uniforms[var].Size / sd.pVDesc->Uniforms[var].ElementSize;
                else
                    return 0;
            }

            void SetUniform0(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pVDesc->Uniforms[var].ShadowOffset + sd.pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                if (sd.pFDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pFDesc->Uniforms[var].ShadowOffset + sd.pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                UniformSet[var] = 1;
            }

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

            void SetColor(const ShaderPairT& sd, unsigned var, Color c, unsigned index = 0, unsigned batch = 0)
            {
                const float scale = 1.0f / 255.0f;
                float rgba[4] =
                {
                    c.GetRed() * scale, c.GetGreen() * scale,
                    c.GetBlue() * scale, c.GetAlpha() * scale
                };
                SetUniform(sd, var, rgba, 4, index, batch);
            }

            void SetCxform(const ShaderPairT& sd, const Cxform& cx, unsigned index = 0, unsigned batch = 0)
            {
                const float (*channels)[4] = &cx.M[0];

                SetUniform(sd, Uniforms::SU_cxmul, channels[0], 4, index, batch);
                SetUniform(sd, Uniforms::SU_cxadd, channels[1], 4, index, batch);
            }

            void SetMatrix(const ShaderPairT& sd, unsigned var, const Matrix2x4<float>& m, unsigned index = 0, unsigned batch = 0)
            {
                const float* elements = &m.M[0][0];
                SetUniform(sd, var, elements, 8, index * 2, batch);
            }

            void SetMatrix(const ShaderPairT& sd, unsigned var, const Matrix2x4<float>& m1, const MatrixPoolImpl::HMatrix& m2,
                           const MatrixState* Matrices, unsigned index = 0, unsigned batch = 0);

            void SetUserUniforms(const ShaderPairT& sd, const MatrixPoolImpl::HMatrix& m, int batch = 0);

            float UniformData[0x440];           // +0x0
            unsigned char UniformSet[0x19];     // +0x1100
            Render::Texture* Textures[4];       // +0x1120
            bool PrimitiveOpen;                 // +0x1140
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
            {
            public:
                const ShaderPair& GetCurrentShaders() const { return CurShaders; }
                bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
                void SetTexture(const ShaderPair sd, unsigned var, Render::Texture* ptexture, ImageFillMode fm, unsigned index = 0);

                void* pHal;                     // +0x1148
                ShaderPair CurShaders;          // +0x1150
                unsigned char unknown1178[0x18];
            };
        }

        // src: PDB 1.10.155 (class template StaticShaderManager: the shader choice for a fill, written after the Scaleform GFx 4.3 source)
        template <class Q1, class Q2, class Q3, class Q4, class Q5>
        class StaticShaderManager
        {
        public:
            typedef typename Q1::ShaderType ShaderType;
            typedef Q5 NativeTexture;

            virtual ~StaticShaderManager();

            ShaderType StaticShaderForFill(PrimitiveFill* pfill, unsigned& fillflags, unsigned batchType);

            const D3D1x::ShaderPair& SetPrimitiveFill(PrimitiveFill* pfill, unsigned& fillFlags, unsigned batchType, const VertexFormat* pvf,
                                                      unsigned meshCount, const MatrixState* Matrices, const Primitive::MeshEntry* pmeshes,
                                                      Q4* psi);

            unsigned char unknown008[0x20];
            ProfileViews* Profiler;                 // +0x28
            unsigned char unknown030[0x37138];
        };


        // src: PC_PDB_2019 0x1421513e0 (function name, parameter names, local names)
        template <>
        const D3D1x::ShaderPair& StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                                     D3D1x::Texture>::SetPrimitiveFill(PrimitiveFill* pfill, unsigned& fillFlags, unsigned batchType,
                                                                                       const VertexFormat* pvf, unsigned meshCount,
                                                                                       const MatrixState* Matrices, const Primitive::MeshEntry* pmeshes,
                                                                                       D3D1x::ShaderInterface* psi)
        {
            PrimitiveFillType kind = Profiler->GetFillType(pfill->GetType());

            if ((fillFlags & FF_Blending) == 0 && FUN_14214f210(&pfill->Data))
                fillFlags |= FF_Blending;

            if ((fillFlags & (FF_Blending | FF_Cxform)) != (FF_Blending | FF_Cxform))
            {
                for (unsigned i = 0; i < meshCount; i++)
                {
                    Cxform finalCx = Profiler->GetCxform(pmeshes[i].M.GetCxform());
                    if (finalCx != DAT_14386c780)
                    {
                        fillFlags |= FF_Cxform;
                        if (finalCx.RequiresBlend())
                            fillFlags |= FF_Blending;
                        break;
                    }
                }
            }

            ShaderType shaderType = StaticShaderForFill(pfill, fillFlags, batchType);

            Profiler->SetFillFlags(fillFlags);

            psi->SetStaticShader(shaderType, pvf);
            const D3D1x::ShaderPair& current = psi->GetCurrentShaders();
            bool isSolid = FUN_14232dc30(kind);

            if (isSolid)
                psi->SetColor(current, Uniforms::SU_cxmul, Profiler->GetColor(pfill->GetSolidColor()));
            else if (kind >= PrimFill_Texture)
            {
                NativeTexture* texture0 = (NativeTexture*)pfill->GetTexture(0);

                ImageFillMode mode0 = pfill->GetFillMode(0);

                psi->SetTexture(current, Uniforms::SU_tex, texture0, mode0);
                if ((kind == PrimFill_2Texture) || (kind == PrimFill_2Texture_EAlpha))
                {
                    NativeTexture* texture1 = (NativeTexture*)pfill->GetTexture(1);
                    ImageFillMode mode1 = pfill->GetFillMode(1);

                    psi->SetTexture(current, Uniforms::SU_tex, texture1, mode1, texture0->GetTextureStageCount());
                }
            }

            if (kind == PrimFill_UVTextureDFAlpha_VColor)
            {
                for (unsigned i = 0; i < meshCount; i++)
                {
                    psi->SetUserUniforms(current, pmeshes[i].M, i);
                }
            }

            unsigned texgenCount = (psi->GetParameterStage(current, Uniforms::SU_texgen) & 0xffff) >> 1;

            for (unsigned i = 0; i < meshCount; i++)
            {
                psi->SetMatrix(current, Uniforms::SU_mvp, pmeshes[i].pMesh->VertexMatrix, pmeshes[i].M, Matrices, 0, i);

                if (kind == PrimFill_Mask)
                    psi->SetColor(current, Uniforms::SU_cxmul, Profiler->GetColor(Color(128, 0, 0, 128)));
                else if (fillFlags & FF_Cxform)
                    psi->SetCxform(current, Profiler->GetCxform(pmeshes[i].M.GetCxform()), 0, i);

                for (unsigned stage = 0; stage < texgenCount; stage++)
                {
                    Matrix2x4<float> m(pmeshes[i].pMesh->VertexMatrix);
                    m.Append(pmeshes[i].M.GetTextureMatrix(stage));
                    psi->SetMatrix(current, Uniforms::SU_texgen, m, stage, i);
                }
            }

            return current;
        }


    }
}
}   // namespace f4m_1421513e0

// @f4 0x142151cf0
namespace f4m_142151cf0 {
struct MatrixState_142151cf0;
struct RefCountVImpl_142151cf0;
struct RenderTargetEntry_142151cf0;
struct RenderTargetArray_142151cf0;
struct RenderContext_142151cf0;
struct HAL_142151cf0;

void FUN_142330a60(MatrixState_142151cf0* state);
void FUN_14210ead0(MatrixState_142151cf0* state);
void FUN_14210ec90(RefCountVImpl_142151cf0* object);
void FUN_1421490a0(RenderTargetEntry_142151cf0* destination, const RenderTargetEntry_142151cf0* source);
void FUN_14214f6e0(RenderTargetArray_142151cf0* array, const void* source, uint64_t count);
void FUN_142147000(RenderTargetEntry_142151cf0* destination, const RenderTargetEntry_142151cf0* source);

struct RefCounted_142151cf0 {
    virtual void unk00() = 0;
    virtual void addRef() = 0;
    virtual void release() = 0;
};

struct RenderTargetState_142151cf0 {
    uint8_t unk00[0x20];
    void* object;
    void* unk28;
};

struct RenderTarget_142151cf0 {
    virtual void unk00() = 0;
    virtual void addRef() = 0;
    virtual void release() = 0;

    uint8_t unk08[0x18];
    RenderTargetState_142151cf0* state;
};

struct RenderContext_142151cf0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108(uint32_t flags, void* data, void* extra) = 0;
};

struct RefCountVImpl_142151cf0 {
    virtual void unk00() = 0;
};

struct MatrixState_142151cf0 {
    uint8_t unk00[0x288];
    RefCountVImpl_142151cf0* refCount;
};

struct RenderTargetEntry_142151cf0 {
    RenderTargetEntry_142151cf0()
    {
        target = 0;
        FUN_142330a60(&matrixState);
    }

    RenderTarget_142151cf0* target;
    uint64_t unk08;
    MatrixState_142151cf0 matrixState;
    uint8_t unk2a0[0x30];
    __m128i unk2d0;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint32_t unk2f0;
    uint32_t unk2f4;
    uint64_t unk2f8;
    uint64_t unk300;
    uint32_t unk308;
    uint8_t unk30c[4];
};

struct RenderTargetArray_142151cf0 {
    RenderTargetEntry_142151cf0* data;
    uint64_t size;
};

struct HAL_142151cf0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void prepare() = 0;

    uint8_t unk08Data[8];
    uint8_t flags;
    uint8_t unk11[0x267];
    RenderTargetArray_142151cf0 renderTargets;
    uint8_t unk288[0x38408];
    RenderContext_142151cf0* context;
};

// src: PC_PDB_2019 0x142151cf0
bool FUN_142151cf0(HAL_142151cf0* hal, RenderTarget_142151cf0* target, bool flag)
{
    if (hal->flags & 4)
        hal->prepare();

    if (hal->flags & 8)
        return false;

    RenderTargetEntry_142151cf0 entry;

    RenderTargetState_142151cf0* state = target->state;

    entry.unk2d0 = _mm_setzero_si128();
    entry.unk2e0 = 0;
    entry.unk2e8 = 0;
    entry.unk300 = 0;
    entry.unk2f8 = 0;
    entry.unk308 = 0;
    entry.unk2f4 = 1;
    entry.unk2f0 = 1;

    void* arg = state->object;

    if (flag) {
        void* extra = state->unk28;
        hal->context->unk108(1, &arg, extra);
    }

    target->addRef();

    if (entry.target)
        entry.target->release();

    entry.target = target;

    if (hal->renderTargets.size > 0) {
        FUN_1421490a0(&hal->renderTargets.data[0], &entry);
    } else {
        RenderTargetArray_142151cf0& array = hal->renderTargets;
        FUN_14214f6e0(&array, &array, array.size + 1);
        RenderTargetEntry_142151cf0* dst = &array.data[array.size - 1];
        if (dst)
            FUN_142147000(dst, &entry);
    }

    if (entry.matrixState.refCount)
        FUN_14210ec90(entry.matrixState.refCount);

    FUN_14210ead0(&entry.matrixState);

    if (entry.target)
        entry.target->release();

    return true;
}
}   // namespace f4m_142151cf0
