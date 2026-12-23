// src/f4staging/f4blk_142140000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>

// @f4 0x14214d080
namespace f4m_14214d080 {
extern void FUN_14214cfe0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_14214d080(uint64_t argument1,int64_t argument2)
{
  FUN_14214cfe0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument2 + 4), (uint64_t)(argument2 + 8), (uint64_t)(argument2 + 0xc));
  return;
}
}   // namespace f4m_14214d080

// @f4 0x14214d110
namespace f4m_14214d110 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};


void* FUN_14214d110(Object* apArg1)
{
    return &apArg1->mb0;
}
}   // namespace f4m_14214d110

// @f4 0x14214d120
namespace f4m_14214d120 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};


void* FUN_14214d120(Object* apArg1)
{
    return &apArg1->ma8;
}
}   // namespace f4m_14214d120

// @f4 0x14214d130
namespace f4m_14214d130 {
struct ID3D11View
{
    void* pVTable;
};

struct ID3D11RenderTargetView : ID3D11View
{
};

namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* pObject;
    T*& GetRawRef();
};

template <class T>
T*& Ptr<T>::GetRawRef()
{
    return pObject;
}

template class Ptr<ID3D11RenderTargetView>;
}

// src: PC_PDB_2019 0x14214d130
}   // namespace f4m_14214d130

// @f4 0x14214d140
namespace f4m_14214d140 {
struct ID3D11Query;

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
    T*& GetRawRef();
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14214d140
ID3D11Query*& Scaleform::Ptr<ID3D11Query>::GetRawRef()
{
    return pObject;
}
}   // namespace f4m_14214d140

// @f4 0x14214d150
namespace f4m_14214d150 {
struct ID3D11Resource;
struct ID3D11Texture2D;

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;

    // src: PC_PDB_2019 0x14214d150
    T*& GetRawRef()
    {
        return pObject;
    }
};

} // namespace Scaleform

template class Scaleform::Ptr<ID3D11Texture2D>;
}   // namespace f4m_14214d150

// @f4 0x14214d160
namespace f4m_14214d160 {
// Minimal stand-ins for the Direct3D types; only the pointer's shape matters here.
struct ID3D11Resource {};
struct ID3D11Texture2D : ID3D11Resource {};

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;  // offset 0

    T*& FUN_14214d160()  // src: PC_PDB_2019 0x14214d160
    {
        return pObject;
    }
};

}  // namespace Scaleform

template class Scaleform::Ptr<ID3D11Texture2D>;
}   // namespace f4m_14214d160

// @f4 0x14214d170
namespace f4m_14214d170 {
struct Obj_14214d170
{
    char pad[48];
    char f;
};

void* FUN_14214d170(Obj_14214d170* p)
{
    return &p->f;
}
}   // namespace f4m_14214d170

// @f4 0x14214d180
namespace f4m_14214d180 {
struct Obj_14214d180
{
    char pad[2];
    unsigned char f;
    unsigned char FUN_14214d180();
};

unsigned char Obj_14214d180::FUN_14214d180()
{
    return f;
}
}   // namespace f4m_14214d180

// @f4 0x14214d190
namespace f4m_14214d190 {
// src: PC_PDB_2019 0x14214d190
namespace Scaleform {
class RefCountImplCore {
public:
    int GetRefCount() const;
};
}

int Scaleform::RefCountImplCore::GetRefCount() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x8);
}
}   // namespace f4m_14214d190

// @f4 0x14214d1a0
namespace f4m_14214d1a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    void* ma0; // +0xa0
};


void* FUN_14214d1a0(Object* apArg1)
{
    return apArg1->ma0;
}
}   // namespace f4m_14214d1a0

// @f4 0x14214d1b0
namespace f4m_14214d1b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x388c8];
    unsigned char m388c8; // +0x388c8
};


void* FUN_14214d1b0(Object* apArg1)
{
    return &apArg1->m388c8;
}
}   // namespace f4m_14214d1b0

// @f4 0x14214d1c0
namespace f4m_14214d1c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14214d1c0();
};

int BGSActionData::FUN_14214d1c0() {
    return 0;
}
}   // namespace f4m_14214d1c0

// @f4 0x14214d1d0
namespace f4m_14214d1d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14214d1d0();
};

int BGSActionData::FUN_14214d1d0() {
    return 0;
}
}   // namespace f4m_14214d1d0

// @f4 0x14214d1e0
namespace f4m_14214d1e0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14214d1e0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14214d1e0()
{
    return form;
}
}   // namespace f4m_14214d1e0

// @f4 0x14214d1f0
namespace f4m_14214d1f0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14214d1f0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14214d1f0()
{
    return form;
}
}   // namespace f4m_14214d1f0

// @f4 0x14214d200
namespace f4m_14214d200 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14214d200();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14214d200()
{
    return form;
}
}   // namespace f4m_14214d200

// @f4 0x14214d210
namespace f4m_14214d210 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14214d210();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14214d210()
{
    return form;
}
}   // namespace f4m_14214d210

// @f4 0x14214d220
namespace f4m_14214d220 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14214d220();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14214d220()
{
    return form;
}
}   // namespace f4m_14214d220

// @f4 0x14214d230
namespace f4m_14214d230 {
int * FUN_14214d230(int64_t argument1,int *argument2)
{
  *argument2 = *(int *)(argument1 + 0x38) - *(int *)(argument1 + 0x30);
  argument2[1] = *(int *)(argument1 + 0x3c) - *(int *)(argument1 + 0x34);
  return argument2;
}
}   // namespace f4m_14214d230

// @f4 0x14214d250
namespace f4m_14214d250 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_14214d250(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m14;
    return apArg2;
}
}   // namespace f4m_14214d250

// @f4 0x14214d260
namespace f4m_14214d260 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int FUN_14214d260()
{
    return 3;
}
}   // namespace f4m_14214d260

// @f4 0x14214d270
namespace f4m_14214d270 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14214d270();
};

int BGSActionData::FUN_14214d270() {
    return 0;
}
}   // namespace f4m_14214d270

// @f4 0x14214d280
namespace f4m_14214d280 {
namespace Scaleform { namespace Render {

class Texture;
class VertexFormat;
class PrimitiveFillManager;

struct PrimitiveFillData
{
    unsigned int        Type;
    const VertexFormat* pFormat;
    Texture*            Textures[2];
    unsigned int        FillModes[2];
};

class PrimitiveFill
{
public:
    Texture* GetTexture(unsigned int index) const;

    void*                 RefCountBaseVtable;  // RefCountBaseNTS base: vtable + count
    int                   RefCount;
    const PrimitiveFillData Data;
    PrimitiveFillManager* pManager;
};

// src: PC_PDB_2019 0x14214d280
// Returns texture slot index of the fill.
Texture* PrimitiveFill::GetTexture(unsigned int index) const
{
    return Data.Textures[index];
}

} }
}   // namespace f4m_14214d280

// @f4 0x14214d290
namespace f4m_14214d290 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14214d290();
};

int BGSActionData::FUN_14214d290() {
    return 0;
}
}   // namespace f4m_14214d290

// @f4 0x14214d2a0
namespace f4m_14214d2a0 {
// src: PC_PDB_2019 0x14214d2a0
namespace Scaleform { namespace Render {

struct PrimitiveFillData
{
    int Type;
};

class PrimitiveFill
{
public:
    unsigned int unk00, unk04, unk08, unk0c;
    const PrimitiveFillData Data;
    unsigned char GetTextureCount() const;
};

}}

unsigned char Scaleform::Render::PrimitiveFill::GetTextureCount() const
{
    unsigned char count = 0;
    if (Data.Type >= 5)
        count = (Data.Type - 9 <= 1u) + 1;
    return count;
}
}   // namespace f4m_14214d2a0

// @f4 0x14214d2c0
namespace f4m_14214d2c0 {
// src: PC_PDB_2019 0x14214d2c0

namespace Scaleform
{
namespace Render
{
class PrimitiveFillData
{
public:
    unsigned char GetTextureCount() const;

private:
    // The primitive fill kinds are not described by the shared headers; 9 and 10
    // are the two-texture fills, 5 and up the single-texture ones.
    int m_type;
};
}
}

unsigned char Scaleform::Render::PrimitiveFillData::GetTextureCount() const
{
    if (m_type >= 5)
    {
        return (unsigned char)((m_type == 9 || m_type == 10) ? 2 : 1);
    }
    return 0;
}
}   // namespace f4m_14214d2c0

// @f4 0x14214d2e0
namespace f4m_14214d2e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x389b8];
    void* m389b8; // +0x389b8
};


void* FUN_14214d2e0(Object* apArg1)
{
    return apArg1->m389b8;
}
}   // namespace f4m_14214d2e0

// @f4 0x14214d2f0
namespace f4m_14214d2f0 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_14214d2f0();
};

void* Unk142596440::FUN_14214d2f0() {
    return unk18;
}
}   // namespace f4m_14214d2f0

// @f4 0x14214d300
namespace f4m_14214d300 {
extern const unsigned char DAT_143872fd0[];
extern const unsigned char DAT_1436d4300[];

struct EntryHandle_14214d300 { char unk00[0xf]; unsigned char flags; unsigned char Get() const { return flags; } };
struct HMatrix_14214d300 { EntryHandle_14214d300** pHandle; const char* FUN_14214d300(unsigned int index) const; };

// src: PC_PDB_2019 0x14214d300
const char* HMatrix_14214d300::FUN_14214d300(unsigned int index) const
{
    int bit = (int)index + 1;
    if (!((*pHandle)->flags & (1 << bit)))
        return (const char*)DAT_1436d4300;
    EntryHandle_14214d300* h = *pHandle;
    return (const char*)h + 0x10 + (DAT_143872fd0[(h->flags & 0xf) * 5 + bit] << 4);
}
}   // namespace f4m_14214d300

// @f4 0x14214d350
namespace f4m_14214d350 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace Render {

struct PrimitiveFillData
{
    uint32_t unknown000;
    uint8_t unknown004[0x24];
};

struct PrimitiveFill
{
    uint8_t unknown000[0x10];
    PrimitiveFillData Data;
    uint8_t unknown038[0x8];
};

}}

unsigned char FUN_14214d350(const Scaleform::Render::PrimitiveFill* object)
{
    uint32_t kind = object->Data.unknown000;
    if (kind - 5 <= 5)
    {
        if (kind - 9 <= 1)
            return 2;
        return 1;
    }
    return 0;
}
}   // namespace f4m_14214d350

// @f4 0x14214d370
namespace f4m_14214d370 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace Render
{
struct PrimitiveFillData
{
    uint32_t Type;
    uint8_t unknown004[0x1c];
};
}
}

unsigned char FUN_14214d370(const Scaleform::Render::PrimitiveFillData* object)
{
    uint32_t type = object->Type;
    if (type - 5 <= 5)
    {
        uint32_t value = type + 0xfffffff7;
        return (value <= 1 ? 1 : 0) + 1;
    }
    return 0;
}
}   // namespace f4m_14214d370

// @f4 0x14214d390
namespace f4m_14214d390 {
extern uint8_t DAT_143872fd0[];

int64_t FUN_14214d390(int64_t argument1,int argument2)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(DAT_143872fd0)
                           [(uint64_t)(*(uint8_t *)(argument1 + 0xf) & 0xf) * 5 + (int64_t)argument2] <<
              4) + 0x10 + argument1;
}
}   // namespace f4m_14214d390

// @f4 0x14214d3c0
namespace f4m_14214d3c0 {
extern uint8_t DAT_143872fd0[];

int64_t FUN_14214d3c0(int64_t *argument1,int argument2)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(DAT_143872fd0)
                           [(uint64_t)(*(uint8_t *)(*argument1 + 0xf) & 0xf) * 5 + (int64_t)argument2] <<
              4) + 0x10 + *argument1;
}
}   // namespace f4m_14214d3c0

// @f4 0x14214d3f0
namespace f4m_14214d3f0 {
struct Record_14214d3f0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned int unk38;
    unsigned char unk3c;
    unsigned char value;
};
unsigned char FUN_14214d3f0(const Record_14214d3f0* record)
{
    return record->value;
}
}   // namespace f4m_14214d3f0

// @f4 0x14214d400
namespace f4m_14214d400 {
namespace Scaleform {
namespace Render {

enum RenderBufferType {
    RenderBufferType_Invalid = 0,
    RenderBufferType_Normal = 1
};

class RenderBufferManager;
struct RenderTargetData;

class RenderBuffer {
public:
    unsigned long unk00;
    unsigned long unk04;
    unsigned long unk08;
    unsigned long unk0C;
    const RenderBufferType Type;
    unsigned long unk14;
    RenderBufferManager* pManager;
    RenderTargetData* pRenderTargetData;
    unsigned long BufferWidth;
    unsigned long BufferHeight;

    RenderBufferType FUN_14214d400() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x14214d400
Scaleform::Render::RenderBufferType Scaleform::Render::RenderBuffer::FUN_14214d400() const
{
    return Type;
}
}   // namespace f4m_14214d400

// @f4 0x14214d410
namespace f4m_14214d410 {
// src: PC_PDB_2019 0x14214d410
namespace Scaleform {
namespace Render {

enum RenderBufferType
{
    RBT_Unknown = 0,
    RBT_Vertex,
    RBT_Index,
    RBT_Texture
};

class RenderBuffer
{
public:
    // Scaleform::NewOverrideBase<72> base, 16 bytes at offset 0
    int unk00;
    int unk04;
    int unk08;
    int unk0C;

    const RenderBufferType Type;            // 0x10
    void* pManager;                         // 0x18
    void* pRenderTargetData;                // 0x20
    unsigned long BufferSizeWidth;          // 0x28
    unsigned long BufferSizeHeight;         // 0x2C

    RenderBufferType GetType() const;
};

RenderBufferType RenderBuffer::GetType() const
{
    return Type;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214d410

// @f4 0x14214d420
namespace f4m_14214d420 {
namespace Scaleform { namespace Render {
class Texture;
class VertexFormat;
namespace D3D1x {
class VertexShader;
class FragShader;
struct Uniform { enum { SU_Last = 24, SU_Count }; };
struct UniformVar {
    short Location, ShadowOffset;
    unsigned char ElementSize;
    short Size;
    unsigned char ElementCount, BatchSize;
};
struct BatchVar {
    signed char Array, Offset;
    unsigned char Size;
};
struct ShaderDesc {
    unsigned char shaderInfo[32];
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
};
struct VertexShaderDesc : ShaderDesc {};
struct FragShaderDesc : ShaderDesc {};
struct ShaderPair {
    const VertexShader* pVS;
    const VertexShaderDesc* pVDesc;
    const FragShader* pFS;
    const FragShaderDesc* pFDesc;
    const VertexFormat* pVFormat;
};
}
template<class Uniform, class ShaderPair> class ShaderInterfaceBase {
    float UniformData[1088];
    bool UniformSet[Uniform::SU_Count];
    Texture* Textures[4];
    bool PrimitiveOpen;
public:
    unsigned GetUniformSize(const ShaderPair& sd, unsigned i);
};

// src: PC_PDB_2019 0x14214d420
template<> unsigned ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::GetUniformSize(
    const D3D1x::ShaderPair& sd, unsigned i) {
    // Q14: Accumulate the selected size and return it after both stage checks.
    unsigned size = 0;
    const D3D1x::VertexShaderDesc* vertex = sd.pVDesc;
    if (vertex->BatchUniforms[i].Array <= D3D1x::Uniform::SU_Last) {
        size = vertex->Uniforms[vertex->BatchUniforms[i].Array].ElementSize * vertex->BatchUniforms[i].Size;
    } else if (vertex->Uniforms[i].Location >= 0) {
        size = vertex->Uniforms[i].Size;
    } else {
        const D3D1x::FragShaderDesc* frag = sd.pFDesc;
        if (frag->BatchUniforms[i].Array <= D3D1x::Uniform::SU_Last)
            size = frag->Uniforms[frag->BatchUniforms[i].Array].ElementSize * frag->BatchUniforms[i].Size;
        else if (frag->Uniforms[i].Location >= 0)
            size = frag->Uniforms[i].Size;
    }
    return size;
}
} }
}   // namespace f4m_14214d420

// @f4 0x14214d4b0
namespace f4m_14214d4b0 {
// addr: 0x14214d4b0
// src: reasoned

struct DataA_14214d4b0
{
    uint8_t pad[0xf];
    uint8_t flags;
};

struct DataB_14214d4b0
{
    uint8_t pad[0xf];
    volatile uint8_t flags;
};

struct Holder_14214d4b0
{
    DataA_14214d4b0* data;
};

extern uint8_t DAT_143872fd3[];

void* FUN_14214d4b0(Holder_14214d4b0** holder)
{
    DataA_14214d4b0* data = (*holder)->data;
    if ((data->flags & 8) == 0)
        return nullptr;
    DataB_14214d4b0* other = (DataB_14214d4b0*)data;
    uint32_t entry = DAT_143872fd3[(other->flags & 0xf) * 5];
    return (uint8_t*)data + ((int64_t)(int32_t)(entry << 4) + 0x10);
}
}   // namespace f4m_14214d4b0

// @f4 0x14214d4f0
namespace f4m_14214d4f0 {
extern uint8_t DAT_143872fd3[];

int64_t FUN_14214d4f0(int64_t argument1)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(DAT_143872fd3)[(uint64_t)(*(uint8_t *)(argument1 + 0xf) & 0xf) * 5] << 4) +
         0x10 + argument1;
}
}   // namespace f4m_14214d4f0

// @f4 0x14214d520
namespace f4m_14214d520 {
extern uint8_t DAT_143872fd3[];

int64_t FUN_14214d520(int64_t *argument1)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(DAT_143872fd3)[(uint64_t)(*(uint8_t *)(*argument1 + 0xf) & 0xf) * 5] << 4)
         + 0x10 + *argument1;
}
}   // namespace f4m_14214d520

// @f4 0x14214d550
namespace f4m_14214d550 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};


void* FUN_14214d550(Object* apArg1)
{
    return &apArg1->md0;
}
}   // namespace f4m_14214d550

// @f4 0x14214d560
namespace f4m_14214d560 {
float FUN_14214d560()
{
    return -1.0f;
}
}   // namespace f4m_14214d560

// @f4 0x14214d570
namespace f4m_14214d570 {
// Scaleform's pooled matrix handles: an HMatrix is a thin handle that reaches the
// pooled matrix block through an EntryHandle, and the block records its own format.

namespace Scaleform {
namespace Render {

class MatrixPoolImpl
{
public:
    // A pooled matrix block. The coefficients fill the block up to the format
    // byte; bit 4 of that byte marks a transform that carries a 3D row.
    struct Entry
    {
        uint8_t Payload[15];    // +0x00: matrix coefficients
        uint8_t Flags;          // +0x0F: block format bits
    };

    // Handle kept by an HMatrix while it owns a pooled block.
    struct EntryHandle
    {
        Entry* pEntry;          // +0x00
    };

    // Common base of the matrix handle variants; contributes no storage.
    class HMatrixConstants
    {
    };

    class HMatrix : public HMatrixConstants
    {
    public:
        EntryHandle* pHandle;   // +0x00

        bool Has3D() const;
    };
};

}
}

// src: PC_PDB_2019 0x14214d570
bool Scaleform::Render::MatrixPoolImpl::HMatrix::Has3D() const
{
    return (pHandle->pEntry->Flags >> 4) & 1;
}
}   // namespace f4m_14214d570

// @f4 0x14214d590
namespace f4m_14214d590 {
// src: PC_PDB_2019 0x14214d590

namespace Scaleform
{
namespace Render
{

template<class T>
class RectData
{
public:
    T x1;   // 0x00
    T y1;   // 0x04
    T x2;   // 0x08
    T y2;   // 0x0c
};

template<class T>
class Rect : public RectData<T>
{
public:
    T Height() const;
};

template<>
int Rect<int>::Height() const
{
    return this->y2 - this->y1;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_14214d590

// @f4 0x14214d5a0
namespace f4m_14214d5a0 {
struct Interface_142147d80;
struct Object1478a0_1421478a0;

struct Hal_14214d5a0;
struct Device_14214d5a0;
struct Context_14214d5a0;
struct ShaderManager_14214d5a0;
struct MeshCache_14214d5a0;
struct RenderSync_14214d5a0;
struct TextureManager_14214d5a0;
struct Factory_14214d5a0;

extern Context_14214d5a0* DAT_14657d420;
extern Object1478a0_1421478a0* DAT_146577eb0;

struct HalVTable_14214d5a0 {
    uint8_t unk00[8];                                        
    bool (*unk08)(Hal_14214d5a0*);                           
    uint8_t unk10[0xc0];                                     
    bool (*unkD0)(Hal_14214d5a0*);                           
    uint8_t unkD8[0x230];                                    
    void (*unk308)(Hal_14214d5a0*);                          
};

struct DeviceVTable_14214d5a0 {
    uint8_t unk00[8];                                        
    void (*unk08)(Device_14214d5a0*);                        
    void (*unk10)(Device_14214d5a0*);                        
    uint8_t unk18[0x128];                                    
    void (*unk140)(Device_14214d5a0*, Context_14214d5a0**);   
};

struct ContextVTable_14214d5a0 {
    uint8_t unk00[8];                                        
    void (*unk08)(Context_14214d5a0*);                        
    void (*unk10)(Context_14214d5a0*);                        
};

struct FactoryVTable_14214d5a0 {
    uint8_t unk00[0x70];                                     
    void* (*unk70)(Factory_14214d5a0*, Hal_14214d5a0*, uint32_t, uint32_t*); 
};

struct Device_14214d5a0 {
    DeviceVTable_14214d5a0* vtable;                          
};

struct Context_14214d5a0 {
    ContextVTable_14214d5a0* vtable;                         
};

struct Factory_14214d5a0 {
    FactoryVTable_14214d5a0* vtable;                         
};

struct ShaderManager_14214d5a0 {
    uint8_t unk00[0x38330];                                  
};

struct MeshCache_14214d5a0 {
    uint8_t unk00[0x220];                                    
};

struct RenderSync_14214d5a0 {
    uint8_t unk00[0xf0];                                     
};

struct Hal_14214d5a0 {
    HalVTable_14214d5a0* vtable;                             
    uint8_t unk08[8];                                        
    uint32_t flags;                                          
    uint8_t unk14[0x64];                                     
    void* unk78;                                             
    uint8_t unk80[0x20];                                     
    void* unkA0;                                             
    uint8_t unkA8[0x2b0];                                    
    ShaderManager_14214d5a0 shaderManager;                   
    Device_14214d5a0* device;                                
    Context_14214d5a0* context;                              
    uint8_t unk38698[0x10];                                  
    MeshCache_14214d5a0 meshCache;                           
    RenderSync_14214d5a0 renderSync;                         
    TextureManager_14214d5a0* textureManager;                
};

struct Params_14214d5a0 {
    uint8_t unk00[0x10];                                     
    void* unk10;                                             
    TextureManager_14214d5a0* textureManager;                
    void* unk20;                                             
    uint8_t unk28[8];                                        
    Device_14214d5a0* device;                                
    Context_14214d5a0* context;                              
};

bool FUN_14214fd50(RenderSync_14214d5a0* sync, Device_14214d5a0* device, Context_14214d5a0* context);
bool FUN_142152f90(Hal_14214d5a0* hal);
bool FUN_1421534f0(Hal_14214d5a0* hal);
bool FUN_142153670(Hal_14214d5a0* hal);
bool FUN_142153120(Hal_14214d5a0* hal);
bool FUN_14233bb00(ShaderManager_14214d5a0* manager, Hal_14214d5a0* hal);
bool FUN_142338910(MeshCache_14214d5a0* cache, Device_14214d5a0* device, Context_14214d5a0* context, ShaderManager_14214d5a0* manager);
void FUN_14210ebf0(void* object);
void FUN_14210ec90(Interface_142147d80*);
TextureManager_14214d5a0* FUN_1421429e0(TextureManager_14214d5a0* self, Device_14214d5a0* device, Context_14214d5a0* context, void* unk, void* queue, void* cache);
void FUN_142338fb0(MeshCache_14214d5a0* cache);
void FUN_14233c4b0(ShaderManager_14214d5a0* manager);
void* FUN_14233cc70(void* object, uint32_t count, uint64_t flags, uint32_t mode);
void FUN_1421553d0(Hal_14214d5a0* hal, uint32_t mode);

bool FUN_14214d5a0(Hal_14214d5a0* hal, const Params_14214d5a0* params)
{
    Device_14214d5a0* device;
    Context_14214d5a0* context;
    TextureManager_14214d5a0* textureManager;
    void* cache;
    uint32_t allocFlags;

    if (!hal->vtable->unk08(hal))
        return false;

    device = params->device;
    if (!device)
        return false;
    hal->device = device;

    context = params->context;
    if (!context)
        device->vtable->unk140(device, &context);
    hal->context = context;
    DAT_14657d420 = context;

    context->vtable->unk08(context);
    hal->device->vtable->unk08(hal->device);
    hal->context->vtable->unk08(hal->context);

    if (!FUN_14214fd50(&hal->renderSync, hal->device, hal->context)) {
        hal->vtable->unk308(hal);
        return false;
    }

    if (!FUN_142152f90(hal))
        goto cleanup;
    if (!FUN_1421534f0(hal))
        goto cleanup;
    if (!FUN_142153670(hal))
        goto cleanup;
    if (!FUN_142153120(hal))
        goto cleanup;
    if (!FUN_14233bb00(&hal->shaderManager, hal))
        goto cleanup;
    if (!FUN_142338910(&hal->meshCache, hal->device, hal->context, &hal->shaderManager))
        goto cleanup;

    textureManager = params->textureManager;
    if (textureManager) {
        FUN_14210ebf0(textureManager);
        if (hal->textureManager)
            FUN_14210ec90((Interface_142147d80*)hal->textureManager);
        hal->textureManager = textureManager;
    } else {
        allocFlags = 0x48;
        void* memory = (*reinterpret_cast<Factory_14214d5a0**>(&DAT_146577eb0))->vtable->unk70((*reinterpret_cast<Factory_14214d5a0**>(&DAT_146577eb0)), hal, 0x228, &allocFlags);
        textureManager = memory ? FUN_1421429e0((TextureManager_14214d5a0*)memory, hal->device, hal->context,
                                                params->unk10, hal->unk78, 0) : 0;
        if (hal->textureManager)
            FUN_14210ec90((Interface_142147d80*)hal->textureManager);
        hal->textureManager = textureManager;
        if (!textureManager) {
            FUN_142338fb0(&hal->meshCache);
            FUN_14233c4b0(&hal->shaderManager);
        }
    }

    cache = params->unk20;
    if (cache) {
        FUN_14210ebf0(cache);
        if (hal->unkA0)
            FUN_14210ec90((Interface_142147d80*)hal->unkA0);
        hal->unkA0 = params->unk20;
    } else {
        allocFlags = 0x48;
        void* memory = (*reinterpret_cast<Factory_14214d5a0**>(&DAT_146577eb0))->vtable->unk70((*reinterpret_cast<Factory_14214d5a0**>(&DAT_146577eb0)), hal, 0xb8, &allocFlags);
        cache = memory ? FUN_14233cc70(memory, 1, (uint64_t)-1, 0) : 0;
        if (hal->unkA0)
            FUN_14210ec90((Interface_142147d80*)hal->unkA0);
        hal->unkA0 = cache;
        if (!cache || !hal->vtable->unkD0(hal)) {
            hal->vtable->unk308(hal);
            return false;
        }
    }

    if (!hal->textureManager)
        goto cleanup;
    if (!hal->unkA0)
        goto cleanup;
    hal->flags |= 1;
    FUN_1421553d0(hal, 0);
    return true;

cleanup:
    hal->device->vtable->unk10(hal->device);
    hal->context->vtable->unk10(hal->context);
    hal->device = 0;
    hal->context = 0;
    return false;
}
}   // namespace f4m_14214d5a0

// @f4 0x14214d8d0
namespace f4m_14214d8d0 {
// src: PC_PDB_2019 0x14214d8d0
// Pre-allocates ReservePoolSize FenceWrapper nodes and appends them to WrapperList.

namespace Scaleform
{
    namespace Render
    {
        struct FenceWrapper
        {
            uint64_t pad00;
            uint64_t pad08;
            FenceWrapper* pPrev;
            FenceWrapper* pNext;
        };

        struct FenceWrapperNodeList
        {
            FenceWrapper* pPrev;
            FenceWrapper* pNext;

            void PushBack(FenceWrapper* p)
            {
                p->pPrev = pPrev;
                p->pNext = reinterpret_cast<FenceWrapper*>(reinterpret_cast<uint8_t*>(this) - 0x10);
                pPrev->pNext = p;
                pPrev = p;
            }
        };

        class FenceWrapperList
        {
        public:
            virtual ~FenceWrapperList();
            virtual void Initialize();
            virtual void Shutdown();
            virtual FenceWrapper* allocWrapper();

            FenceWrapperNodeList WrapperList;
            unsigned int ReservePoolSize;
        };

        void FenceWrapperList::Initialize()
        {
            for (unsigned int i = 0; i < ReservePoolSize; ++i)
            {
                WrapperList.PushBack(allocWrapper());
            }
        }
    }
}
}   // namespace f4m_14214d8d0

// @f4 0x14214d960
namespace f4m_14214d960 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14214d960()
{
    return true;
}
}   // namespace f4m_14214d960

// @f4 0x14214d970
namespace f4m_14214d970 {
extern uint8_t DAT_142eeb870[];

uint32_t FUN_14214d970(uint32_t index)
{
    return DAT_142eeb870[index] & 1;
}
}   // namespace f4m_14214d970

// @f4 0x14214d990
namespace f4m_14214d990 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14214d990()
{
    return true;
}
}   // namespace f4m_14214d990

// @f4 0x14214d9a0
namespace f4m_14214d9a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14214d9a0()
{
    return false;
}
}   // namespace f4m_14214d9a0

// @f4 0x14214d9b0
namespace f4m_14214d9b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_14214d9b0(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_14214d9b0

// @f4 0x14214d9c0
namespace f4m_14214d9c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_14214d9c0(Object* apArg1)
{
    return ((void*)apArg1->m8 == (void*)apArg1);
}
}   // namespace f4m_14214d9c0

// @f4 0x14214d9d0
namespace f4m_14214d9d0 {
namespace Scaleform {
namespace Render {
class FenceWrapper;
}

template <class T, class S = T>
class ListNode {
public:
    ListNode* pPrev;   // +0x00
    ListNode* pNext;   // +0x08
};

// A circular list: the root node is embedded in the list object.
template <class T, class S = T>
class List {
public:
    bool IsEmpty() const;

private:
    ListNode<T, S> Root;   // +0x00
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14214d9d0
template <class T, class S>
bool Scaleform::List<T, S>::IsEmpty() const
{
    return Root.pNext == (this ? (Scaleform::ListNode<T, S>*)this - 1 : 0);
}

template bool Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>::IsEmpty() const;
}   // namespace f4m_14214d9d0

// @f4 0x14214d9f0
namespace f4m_14214d9f0 {
namespace Scaleform
{
    template<class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class FenceWrapper
        {
        public:
            virtual ~FenceWrapper();

            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
        };

        namespace D3D1x
        {
            class FenceWrapper : public Render::FenceWrapper
            {
            public:
                bool IsFencePending();

                Ptr<ID3D11DeviceContext> pDeviceContext;
                Ptr<ID3D11Query>         pQuery;
            };

            // The query's data is not ready (S_FALSE) while the GPU has not reached the fence.
            // src: PC_PDB_2019 0x14214d9f0
            bool FenceWrapper::IsFencePending()
            {
                return pDeviceContext->GetData(pQuery.GetPtr(), 0, 0, D3D11_ASYNC_GETDATA_DONOTFLUSH) != S_OK;
            }
        }
    }
}
}   // namespace f4m_14214d9f0

// @f4 0x14214da20
namespace f4m_14214da20 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14214da20()
{
    return true;
}
}   // namespace f4m_14214da20

// @f4 0x14214da30
namespace f4m_14214da30 {
// src: PC_PDB_2019 0x14214da30

namespace Scaleform
{
namespace Render
{

class HAL
{
public:
    virtual bool IsInitialized() const;

private:
    __int64 unk08;          // 0x08
    unsigned int HALState;  // 0x10
};

bool HAL::IsInitialized() const
{
    return (HALState & 1) != 0;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_14214da30

// @f4 0x14214da40
namespace f4m_14214da40 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14214da40()
{
    return true;
}
}   // namespace f4m_14214da40

// @f4 0x14214da50
namespace f4m_14214da50 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14214da50()
{
    return true;
}
}   // namespace f4m_14214da50

// @f4 0x14214da60
namespace f4m_14214da60 {
// src: PC_PDB_2019 0x14214da60

struct MovieDefRootNode
{
    void* m_pValue; // 0x00
};

// A list node wrapper: the node it wraps sits just before the list object.
class List
{
public:
    bool FUN_14214da60(MovieDefRootNode const* pNode) const;
};

// Whether the given node is the one this list object carries.
bool List::FUN_14214da60(MovieDefRootNode const* pNode) const
{
    return pNode == (this ? reinterpret_cast<MovieDefRootNode const*>(this) - 1 : 0);
}
}   // namespace f4m_14214da60

// @f4 0x14214da80
namespace f4m_14214da80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

enum FenceType
{
};

class FenceFrame
{
public:
    uint8_t unknown000[0x20];
    void* unknown020;
    void* unknown028;
};

namespace D3D1x {

class FenceManager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual uint32_t unknown0e8(void* argument, uint8_t second, uint8_t third, uint32_t fourth);
};

struct Fence
{
    uint8_t unknown000[0x20];
    FenceManager* unknown020;
    void* unknown028;
};

struct List
{
    List* unknown000;
    List* unknown008;
};

class RenderSync
{
public:
    uint8_t unknown000[0x10];
    List unknown010;
    uint8_t unknown020[0x88];
    uint64_t unknown0a8;
};

bool FUN_14214da80(RenderSync* object, FenceType type, uint64_t index, const FenceFrame& frame)
{
    if (index == 0)
        return false;
    List* list = &object->unknown010;
    if (list->unknown008 == list)
        return false;
    if (index == object->unknown0a8)
        return true;
    Fence* fence = (Fence*)index;
    FenceManager* manager = fence->unknown020;
    void* argument = fence->unknown028;
    uint32_t flag = 1;
    return manager->unknown0e8(argument, 0, 0, flag) != 0;
}

}
}
}
}   // namespace f4m_14214da80

// @f4 0x14214dae0
namespace f4m_14214dae0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14214dae0()
{
    return false;
}
}   // namespace f4m_14214dae0

// @f4 0x14214daf0
namespace f4m_14214daf0 {
// src: PC_PDB_2019 0x14214daf0

namespace Scaleform
{
namespace Render
{

class HAL
{
public:
    // Raster modes the renderer distinguishes; the D3D1x backend rejects the third one.
    enum RasterModeType
    {
        RasterMode_None     = 0,
        RasterMode_Line     = 1,
        RasterMode_LineAA   = 2,
        RasterMode_Triangle = 3
    };
};

namespace D3D1x
{

class HAL : public Scaleform::Render::HAL
{
public:
    virtual bool IsRasterModeSupported(Scaleform::Render::HAL::RasterModeType mode) const;
};

bool HAL::IsRasterModeSupported(Scaleform::Render::HAL::RasterModeType mode) const
{
    return mode != RasterMode_LineAA;
}

}   // namespace D3D1x
}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_14214daf0

// @f4 0x14214db00
namespace f4m_14214db00 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14214db00()
{
    return true;
}
}   // namespace f4m_14214db00

// @f4 0x14214db10
namespace f4m_14214db10 {
// Empty stub: returns immediately without touching any state.
void FUN_14214db10() {
}
}   // namespace f4m_14214db10

// @f4 0x14214db20
namespace f4m_14214db20 {
struct Object;

struct Object
{
    uint8_t pad0[0x358];
    unsigned char m358; // +0x358
};

void FUN_14233c360(void*);

void FUN_14214db20(Object* apArg1)
{
    FUN_14233c360(&apArg1->m358);
}
}   // namespace f4m_14214db20

// @f4 0x14214db30
namespace f4m_14214db30 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshCache.h, MeshCacheItem::MoveToCacheListFront
// src: PC_PDB_2019 0x14214db30

typedef size_t UPInt;

namespace Scaleform {
namespace Render {

enum MeshCacheListType
{
    MCL_Uncached,
    MCL_InFlight,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};

class MeshCacheListSet;

class MeshCacheItem {
public:
    MeshCacheItem* pPrev;
    MeshCacheItem* pNext;
    MeshCacheListSet* pCacheList;
    MeshCacheListType ListType;
    unsigned int Type;
    uint64_t unk20, unk28, unk30, unk38;
    UPInt AllocSize;
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<MeshCacheItem*>(~UPInt(0));
        pNext = reinterpret_cast<MeshCacheItem*>(~UPInt(0));
    }
    void MoveToCacheListFront(MeshCacheListType list);
};

class MeshCacheListRoot {
public:
    MeshCacheItem* RootPrev;
    MeshCacheItem* RootNext;
    UPInt Size;
    void PushFront(MeshCacheItem* p)
    {
        p->pNext = RootNext;
        p->pPrev = (MeshCacheItem*)this;
        RootNext->pPrev = p;
        RootNext = p;
    }
};

class MeshCacheListSet {
public:
    void* pCache;
    MeshCacheListRoot Slots[MCL_ItemCount];
    void PushFront(MeshCacheListType type, MeshCacheItem* p)
    {
        p->ListType = type;
        Slots[type].PushFront(p);
        Slots[type].Size += p->AllocSize;
    }
    void RemoveNode(MeshCacheItem* p)
    {
        p->RemoveNode();
        Slots[p->ListType].Size -= p->AllocSize;
    }
};

void MeshCacheItem::MoveToCacheListFront(MeshCacheListType list)
{
    pCacheList->RemoveNode(this);
    pCacheList->PushFront(list, this);
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_14214db30

// @f4 0x14214dbb0
namespace f4m_14214dbb0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14214dbb0()
{
    return true;
}
}   // namespace f4m_14214dbb0

// @f4 0x14214dbc0
namespace f4m_14214dbc0 {
namespace Scaleform { namespace Render {
template <class T>
struct RectData {
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T> {
public:
    Rect& Offset(T x, T y);
};
}}

// src: PC_PDB_2019 0x14214dbc0
template <>
Scaleform::Render::Rect<int>& Scaleform::Render::Rect<int>::Offset(int x, int y) {
    this->x1 += x;
    this->x2 += x;
    this->y1 += y;
    this->y2 += y;
    return *this;
}
}   // namespace f4m_14214dbc0

// @f4 0x14214dbe0
namespace f4m_14214dbe0 {
void FUN_14214f600(void* self, void* arg, uint64_t count);

struct Element32_14214dbe0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ArrayOwner_14214dbe0 {
    Element32_14214dbe0* data;
    uint64_t size;
};

void FUN_14214dbe0(ArrayOwner_14214dbe0* owner, uint64_t newSize)
{
    uint64_t oldSize = owner->size;
    uint64_t removed = oldSize - newSize;

    FUN_14214f600(owner, owner, removed);

    if (removed > oldSize) {
        Element32_14214dbe0* element = &owner->data[oldSize];
        uint64_t count = removed - oldSize;
        if (count != 0) {
            do {
                if (element != 0) {
                    element->unk00 = 0;
                    element->unk08 = 0;
                    element->unk10 = 0;
                }
                ++element;
            } while (--count != 0);
        }
    }
}
}   // namespace f4m_14214dbe0

// @f4 0x14214dc50
namespace f4m_14214dc50 {
struct Container_14214f5a0;

struct Container_14214dc50 {
    void* data;          
    uint64_t count;      
};
void FUN_14214f6e0(Container_14214f5a0*,Container_14214f5a0*,uint64_t);
void FUN_14214a110(void* element, uint64_t count);

void FUN_14214dc50(Container_14214dc50* container, uint64_t newCount)
{
    uint64_t oldCount = container->count;
    uint64_t removed = oldCount - newCount;

    FUN_14214f6e0((Container_14214f5a0*)container, (Container_14214f5a0*)container, removed);

    if (removed > oldCount)
    {
        uint64_t extra = removed - oldCount;
        void* element = reinterpret_cast<char*>(container->data) + oldCount * 0x310;
        FUN_14214a110(element, extra);
    }
}
}   // namespace f4m_14214dc50
