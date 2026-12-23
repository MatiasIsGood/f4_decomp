// src/f4staging/f4blk_142150000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142152070
namespace f4m_142152070 {
namespace Scaleform { namespace Render {

namespace D3D1x {
struct UniformVar { int8_t Location; int8_t ShadowOffset; int8_t ElementSize; int8_t Size; int8_t ElementCount; int8_t pad5; int8_t pad6; int8_t pad7; int8_t pad8; uint8_t BatchSize; };
struct BatchVar { int8_t Array; int8_t Offset; int8_t Size; };
struct ShaderDesc { uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; const UniformVar* Uniforms; const BatchVar* BatchUniforms; };
struct Uniform;
struct ShaderPair { void* pShaders; const ShaderDesc* pVDesc; void* pFShader; const ShaderDesc* pFDesc; };
}

template <class U, class S>
class ShaderInterfaceBase {
public:
    void SetUniform0(const S& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);
    void SetUniform(const S& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);
};

// src: PC_PDB_2019 0x142152070
template <>
void ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::SetUniform(const D3D1x::ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch)
{
    const D3D1x::BatchVar& vb = sd.pVDesc->BatchUniforms[var];
    int8_t voff = vb.Offset;
    if (voff >= 0)
    {
        unsigned arr = vb.Array;
        SetUniform0(sd, arr, v, n, index + sd.pVDesc->Uniforms[arr].BatchSize * batch + voff, 0);
        return;
    }
    int8_t foff = sd.pFDesc->BatchUniforms[var].Offset;
    if (foff >= 0)
    {
        unsigned arr = sd.pFDesc->BatchUniforms[var].Array;
        SetUniform0(sd, arr, v, n, index + sd.pFDesc->Uniforms[arr].BatchSize * batch + foff, 0);
        return;
    }
    SetUniform0(sd, var, v, n, index, batch);
}

}}
}   // namespace f4m_142152070

// @f4 0x142152150
namespace f4m_142152150 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void FUN_142152150(Object* apArg1)
{
    apArg1->m28->vf2();
}
}   // namespace f4m_142152150

// @f4 0x142152160
namespace f4m_142152160 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void FUN_142152160(Object* apArg1)
{
    apArg1->m28->vf3();
}
}   // namespace f4m_142152160

// @f4 0x142152170
namespace f4m_142152170 {
namespace Scaleform
{
    typedef unsigned char UByte;
}

// Scaleform::Render::MatrixPoolImpl format element offsets (user data column)
extern const Scaleform::UByte DAT_143872fd3[];

namespace Scaleform
{

    namespace Render
    {
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size& sz) : Width(sz.Width), Height(sz.Height) {}

            T Width, Height;
        };

        typedef Size<unsigned> ImageSize;

        class Texture
        {
        public:
            ImageSize GetSize() const { return ImgSize; }

            char pad00[0x30];
            ImageSize ImgSize;
        };

        class MatrixPoolImpl
        {
        public:
            enum
            {
                Has_UserData = 0x08
            };

            class DataHeader
            {
            public:
                char pad00[0xf];
                UByte Format;
            };

            struct EntryHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                bool HasUserData() const { return (pHandle->pHeader->Format & Has_UserData) != 0; }
                const float* GetUserDataFloat() const
                {
                    DataHeader* pheader = pHandle->pHeader;
                    return (const float*)((UByte*)(pheader + 1) + (DAT_143872fd3[(pheader->Format & 0xf) * 5] << 4));
                }

                EntryHandle* pHandle;
            };
        };
    }
}

// 1.0f
extern const float DAT_142c48d60;
// Scaleform::Render::D3D1x::Uniform::UniformFlags
extern const Scaleform::UByte DAT_142eeb870[];

namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            struct Uniform
            {
                enum UniformType
                {
                    SU_Count = 25
                };

                enum UniformFlags
                {
                    Uniform_Builtin = 0x01,
                    Uniform_TexScale = 0x02
                };
            };

            struct ShaderPair
            {
                const void* pVS;
                const void* pVDesc;
                const void* pFS;
                const void* pFDesc;
                const void* pVFormat;
            };
        }

        template <class Uniform, class ShaderPair>
        class ShaderInterfaceBase
        {
        public:
            unsigned GetUniformSize(const ShaderPair& sd, unsigned var);
            void SetUniform(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);
            void SetUserUniforms(const ShaderPair& sd, const MatrixPoolImpl::HMatrix& m, int batch);

            float UniformData[1088];
            bool UniformSet[Uniform::SU_Count];
            Texture* Textures[4];
            bool PrimitiveOpen;
        };

        // src: PC_PDB_2019 0x142152170
        template <class Uniform, class ShaderPair>
        void ShaderInterfaceBase<Uniform, ShaderPair>::SetUserUniforms(const ShaderPair& sd, const MatrixPoolImpl::HMatrix& m, int batch)
        {
            const float* userData = !m.HasUserData() ? 0 : m.GetUserDataFloat();
            const float one = DAT_142c48d60;
            for (int i = 0; i < Uniform::SU_Count; i++)
            {
                UByte flags = DAT_142eeb870[i];
                if (flags & Uniform::Uniform_Builtin)
                    continue;
                unsigned size = GetUniformSize(sd, i);
                if (size == 0)
                    continue;
                if ((flags & Uniform::Uniform_TexScale) && size <= 4 && Textures[0])
                {
                    float scaled[4];
                    unsigned dimension = Textures[0]->GetSize().Width;
                    const float invWidth = one / dimension;
                    dimension = Textures[0]->GetSize().Height;
                    scaled[0] = userData[0] * invWidth;
                    scaled[1] = userData[1] * (one / dimension);
                    scaled[2] = userData[2];
                    scaled[3] = userData[3];
                    SetUniform(sd, i, scaled, size, 0, batch);
                }
                else
                    SetUniform(sd, i, userData, size, 0, batch);
                userData += size;
            }
        }

        template void ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::SetUserUniforms(const D3D1x::ShaderPair&, const MatrixPoolImpl::HMatrix&, int);
    }
}
}   // namespace f4m_142152170

// @f4 0x1421522e0
namespace f4m_1421522e0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1421522e0()
{
    return false;
}
}   // namespace f4m_1421522e0

// @f4 0x1421522f0
namespace f4m_1421522f0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1421522f0()
{
    return false;
}
}   // namespace f4m_1421522f0

// @f4 0x142152300
namespace f4m_142152300 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142152300()
{
    return false;
}
}   // namespace f4m_142152300

// @f4 0x142152310
namespace f4m_142152310 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142152310()
{
    return false;
}
}   // namespace f4m_142152310

// @f4 0x142152320
namespace f4m_142152320 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

void FUN_142152350(void*);

void FUN_142152320(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf2();
    }
    apArg1->m20 = 0;
    FUN_142152350(apArg1);
}
}   // namespace f4m_142152320

// @f4 0x142152350
namespace f4m_142152350 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct FenceWrapperEntry;

struct FenceLink
{
    FenceWrapperEntry* previous;
    FenceWrapperEntry* next;
};

struct EntryHeader
{
    uint8_t unknown000[0x10];
};

struct FenceWrapperEntry : EntryHeader, FenceLink
{
};

struct FenceWrapperList
{
    uint8_t unknown000[8];
    FenceLink link;
};

void FUN_14210ec90(FenceWrapperEntry* entry);

void FUN_142152350(FenceWrapperList* object)
{
    FenceLink* link = &object->link;
    while (link->next != static_cast<FenceWrapperEntry*>(link))
    {
        FenceWrapperEntry* node = object->link.next;
        node->previous->next = node->next;
        node->next->previous = node->previous;
        node->previous = (FenceWrapperEntry*)-1;
        node->next = (FenceWrapperEntry*)-1;
        FUN_14210ec90(node);
    }
}
}   // namespace f4m_142152350

// @f4 0x1421523c0
namespace f4m_1421523c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern Object* DAT_14657d420;

void FUN_1421523c0()
{
    DAT_14657d420->vf2();
    DAT_14657d420 = 0;
}
}   // namespace f4m_1421523c0

// @f4 0x1421523f0
namespace f4m_1421523f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void* vf27();
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x8f];
    void* ma0;
    uint8_t pada8[0x2b0];
    unsigned char m358;
    uint8_t pad359[0x3832f];
    Object9* m38688;
    Object8* m38690;
    Object3* m38698;
    Object4* m386a0;
    unsigned char m386a8;
    uint8_t pad386a9[0x21f];
    unsigned char m388c8;
    uint8_t pad388c9[0xef];
    void* m389b8;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object5
{
    uint8_t pad0[0xb0];
    Object6* mb0;
    Object7* mb8;
    unsigned char mc0;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object8
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object9
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

extern Object2* DAT_14657d420;
void* FUN_14210ec90(void*);
void* FUN_142144d50(void*);
void* FUN_14214fcb0(void*, int, int);
void* FUN_142153740(Object*);
void* FUN_1421537a0(Object*);
void* FUN_142153810(Object*);
void* FUN_142153880(Object*);
void* FUN_142327250(Object5*);
void* FUN_142338fb0(void*);
void* FUN_14233c4b0(void*);

bool FUN_1421523f0(Object* apArg1)
{
    if ((apArg1->m10 & 1) != 0)
    {
        unsigned char result = apArg1->vf3();
        if (result == 0)
        {
            return 0;
        }
        DAT_14657d420->vf2();
        DAT_14657d420 = 0;
        FUN_142153740(apArg1);
        FUN_142153810(apArg1);
        FUN_142153880(apArg1);
        FUN_1421537a0(apArg1);
        if (apArg1->m38698 != 0)
        {
            apArg1->m38698->vf2();
        }
        (&apArg1->m38698)[0] = 0;
        if (apArg1->m386a0 != 0)
        {
            apArg1->m386a0->vf2();
        }
        (&apArg1->m386a0)[0] = 0;
        apArg1->vf27();
        if (apArg1->ma0 != 0)
        {
            FUN_14210ec90(apArg1->ma0);
        }
        apArg1->ma0 = 0;
        Object5* sub = (Object5*)&apArg1->m388c8;
        if (sub->mb0 != 0)
        {
            sub->mb0->vf2();
        }
        (&sub->mb0)[0] = 0;
        if (sub->mb8 != 0)
        {
            sub->mb8->vf2();
        }
        (&sub->mb8)[0] = 0;
        FUN_142327250(sub);
        FUN_14214fcb0(&sub->mc0, 0, 0);
        FUN_142144d50(apArg1->m389b8);
        if (apArg1->m389b8 != 0)
        {
            FUN_14210ec90(apArg1->m389b8);
        }
        apArg1->m389b8 = 0;
        FUN_14233c4b0(&apArg1->m358);
        FUN_142338fb0(&apArg1->m386a8);
        apArg1->m38690->vf2();
        Object9* value21 = apArg1->m38688;
        apArg1->m38690 = 0;
        value21->vf2();
        apArg1->m38688 = 0;
    }
    return true;
}
}   // namespace f4m_1421523f0

// @f4 0x142152580
namespace f4m_142152580 {
class Texture
{
public:
    __declspec(nothrow) virtual void Slot0() = 0;
    __declspec(nothrow) virtual void Slot1() = 0;
    __declspec(nothrow) virtual void Slot2() = 0;
    __declspec(nothrow) virtual void Slot3() = 0;
    __declspec(nothrow) virtual uint32_t GetFormat() = 0;
};

struct PrimitiveFill
{
    uint8_t pad0[0x10];
    uint32_t m_type;
    uint8_t pad14[0xc];
    Texture* m_texture;
};

class ProfileViews
{
public:
    __declspec(nothrow) virtual void Slot0() = 0;
    __declspec(nothrow) virtual void Slot1() = 0;
    __declspec(nothrow) virtual void Slot2() = 0;
    __declspec(nothrow) virtual void Slot3() = 0;
    __declspec(nothrow) virtual void Slot4() = 0;
    __declspec(nothrow) virtual void Slot5() = 0;
    __declspec(nothrow) virtual void Slot6() = 0;
    __declspec(nothrow) virtual void Slot7() = 0;
    __declspec(nothrow) virtual void Slot8() = 0;
    __declspec(nothrow) virtual uint32_t GetFillType(uint32_t type) = 0;
};

struct StaticShaderManager
{
    void* VTable;
    uint8_t pad8[0x20];
    ProfileViews* Profiler;

    __declspec(nothrow) uint32_t FUN_142152580(PrimitiveFill* pfill, uint32_t& fillflags, uint32_t batchType);
};

extern "C" __declspec(nothrow) uint32_t FUN_14213a480(uint32_t format);
extern "C" __declspec(nothrow) uint32_t FUN_142152690(StaticShaderManager* manager, uint32_t fillType, uint32_t& fillflags, uint32_t batchType);

uint32_t StaticShaderManager::FUN_142152580(PrimitiveFill* pfill, uint32_t& fillflags, uint32_t batchType)
{
    uint32_t type = pfill->m_type;
    uint32_t fillType = Profiler->GetFillType(type);
    uint32_t primitiveType = 0;
    uint32_t shaderFlags = 0;

    if (fillType - 5u > 1u)
        goto fallback;

    primitiveType = pfill->m_type;
    if (primitiveType - 5u > 3u && static_cast<int32_t>(primitiveType) < 0xb)
        goto fallback;

    if (FUN_14213a480(pfill->m_texture->GetFormat()) < 3u)
        goto fallback;

    shaderFlags = (pfill->m_type == 6u) ? 0x40020u : 0x40000u;
    if (FUN_14213a480(pfill->m_texture->GetFormat()) == 4u)
        shaderFlags += 0x2000u;

    if (shaderFlags != 0x20800u)
    {
        uint32_t flags = fillflags;
        if ((flags & 0xcu) == 0xcu)
            shaderFlags += 0x100u;
        else if (flags & 8u)
            shaderFlags += 0x10u;
    }

    switch (batchType)
    {
    case 1u:
        shaderFlags += 2u;
        break;
    case 2u:
        shaderFlags += 4u;
        break;
    }

    if (fillflags & 1u)
        ++shaderFlags;
    if (fillflags & 0x10u)
        shaderFlags += 8u;

    return shaderFlags;

fallback:
    return FUN_142152690(this, fillType, fillflags, batchType);
}
}   // namespace f4m_142152580

// @f4 0x142152690
namespace f4m_142152690 {
uint32_t FUN_142152690(void* context, int32_t format, uint32_t* flags, uint32_t count)
{
    uint32_t result;

    switch (format)
    {
    case 3:
        result = 0x8001u;
        break;
    case 4:
        result = 0x8021u;
        break;
    case 5:
        result = 1u;
        break;
    case 6:
        result = 0x21u;
        break;
    case 7:
        result = 0x401u;
        break;
    case 8:
        result = 0x421u;
        break;
    case 9:
        result = 0x201u;
        break;
    case 10:
        result = 0x221u;
        break;
    case 11:
        result = 0x21000u;
        break;
    case 12:
        *flags |= 8u;
        result = 0x20800u;
        goto countAdjust;
    default:
        *flags &= ~8u;
        result = 0x20000u;
        break;
    }

    {
        uint32_t bits = *flags;
        if ((bits & 0xCu) == 0xCu)
            result += 0x100u;
        else if (bits & 8u)
            result += 0x10u;
    }

countAdjust:
    switch (count)
    {
    case 1:
        result += 2u;
        break;
    case 2:
        result += 4u;
        break;
    }

    {
        uint32_t bits = *flags;
        if (bits & 1u)
            ++result;
        if (bits & 2u)
            result += 0x40u;
        if (bits & 0x10u)
            result += 8u;
    }

    return result;
}
}   // namespace f4m_142152690

// @f4 0x142152780
namespace f4m_142152780 {
class Worker_142152780
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual int unke8(void* arg, int a, int b, int c);
};

struct TaskOwner_142152780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Worker_142152780* worker;
    void* task;
};

void FUN_14203ff30(int unused);

void FUN_142152780(TaskOwner_142152780* owner)
{
    Worker_142152780* worker = owner->worker;
    void* task = owner->task;

    while (worker->unke8(task, 0, 0, 0))
    {
        FUN_14203ff30(0);
        worker = owner->worker;
        task = owner->task;
    }
}
}   // namespace f4m_142152780

// @f4 0x1421527f0
namespace f4m_1421527f0 {
typedef void (*Callback0V)(void);
typedef void (*Callback1V)(uint64_t);
extern void FUN_142152780(uint64_t);

void FUN_1421527f0(int64_t *argument1,uint64_t argument2,int64_t argument3)
{
  if (argument3 != 0) {
    if (argument3 == argument1[0x15]) {
      ((Callback0V)(*(uint64_t *)(*argument1 + 0x10)))();
      ((Callback1V)(*(uint64_t *)(*argument1 + 8)))((uint64_t)(argument1));
    }
    FUN_142152780((uint64_t)(argument3));
  }
  return;
}
}   // namespace f4m_1421527f0

// @f4 0x142152850
namespace f4m_142152850 {
struct Allocator_142152850
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* Allocate(uint32_t size, uint32_t align);
};

extern Allocator_142152850* DAT_146577eb0;

struct Source_142152850
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    void* unk28;
};

void FUN_142146430(void* dest, void* src1, void* src2);

void FUN_142152850(Source_142152850* source)
{
    Allocator_142152850* allocator = DAT_146577eb0;
    void* block = allocator->Allocate(0x30, 0);
    if (block)
        FUN_142146430(block, source->unk20, source->unk28);
}
}   // namespace f4m_142152850

// @f4 0x142152890
namespace f4m_142152890 {
// Empty stub: returns immediately without touching any state.
void FUN_142152890() {
}
}   // namespace f4m_142152890

// @f4 0x142152a20
namespace f4m_142152a20 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_142152a20(int64_t argument1,int argument2)
{
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x38690) + 0x158)))((uint64_t)(*(int64_t **)(argument1 + 0x38690)), (uint64_t)(*(uint64_t *)(argument1 + 0x38b50 + (int64_t)argument2 * 8)));
  return;
}
}   // namespace f4m_142152a20

// @f4 0x142152b50
namespace f4m_142152b50 {
struct FlagsHolder_142152b50
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;   
};

void FUN_142336020(void* object);

bool FUN_142152b50(FlagsHolder_142152b50* object, uint32_t mask)
{
    if ((object->flags & mask) != mask)
    {
        FUN_142336020(object);
        return false;
    }
    return true;
}
}   // namespace f4m_142152b50
