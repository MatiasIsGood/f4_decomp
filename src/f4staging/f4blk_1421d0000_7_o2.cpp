// src/f4staging/f4blk_1421d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d73d0
namespace f4m_1421d73d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1421d73d0();
};

int BGSActionData::FUN_1421d73d0() {
    return 0;
}
}   // namespace f4m_1421d73d0

// @f4 0x1421d73e0
namespace f4m_1421d73e0 {
struct Object_1421d73e0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t value;   
};

struct Container_1421d73e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object_1421d73e0* entries;   
};

uint32_t FUN_1421d73e0(Container_1421d73e0* container, uint32_t index)
{
    return container->entries[index].unk08;
}
}   // namespace f4m_1421d73e0

// @f4 0x1421d73f0
namespace f4m_1421d73f0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421d73f0() {
}
}   // namespace f4m_1421d73f0

// @f4 0x1421d7400
namespace f4m_1421d7400 {
namespace Scaleform {
namespace Render {
class GradientData;
class Image;
struct VertexFormat;
extern "C" const VertexFormat DAT_143872f80;
extern "C" const VertexFormat DAT_1438a0518;

struct ImageFillMode {
    unsigned char Mode;
    ImageFillMode(const ImageFillMode& mode) : Mode(mode.Mode) {}
};
enum FillType { Fill_Mask = 1, Fill_VColor = 3 };
enum PrimitiveFillType { PrimFill_UVTexture = 11 };
enum MeshGenFlags { MeshGen_Mask = 2, MeshGen_Scale9 = 8 };

class FillData {
    FillType Type;
    union {
        unsigned Color;
        Image* pImage;
        GradientData* pGradient;
    };

public:
    PrimitiveFillType PrimFill;
    ImageFillMode FillMode;
    const VertexFormat* pFormat;

    explicit FillData(FillType type);
    explicit FillData(GradientData* gradient);
    FillData(Image* image, ImageFillMode mode);

    FillData& operator=(const FillData& fill)
    {
        Type = fill.Type;
        Color = fill.Color;
        pImage = fill.pImage;
        pGradient = fill.pGradient;
        PrimFill = fill.PrimFill;
        FillMode = fill.FillMode;
        pFormat = fill.pFormat;
        return *this;
    }
};

enum ImageFormat : int;
template <class T> class Rect;
template <class T> class Size;
class ImageData;
class Palette;

class ImageBase {
public:
    virtual ~ImageBase();
    enum ImageType : int;
    typedef void (*CopyScanline)(unsigned char*, const unsigned char*, size_t, Palette*, void*);

    virtual void AddRef();
    virtual void Release();
    virtual ImageType GetImageType() const;
    virtual ImageFormat GetFormat() const;
    virtual Size<unsigned long> GetSize() const;
    virtual Rect<unsigned long> GetRect() const;
    virtual unsigned GetMipmapCount() const;
    virtual bool Decode(ImageData* data, CopyScanline copyScanline, void* argument) const;
    virtual Image* GetAsImage();
};

struct ComplexFill {
    char RefCountState[0x10];
    ImageBase* pImage;
    GradientData* pGradient;
    float ImageMatrix[2][4];
    ImageFillMode FillMode;
};

class RefCountVImpl {
    unsigned RefCount;
public:
    virtual ~RefCountVImpl();
};

class MeshProvider {
    char ProviderState[0x10];

public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual void GetData();
    virtual void OnEvict();
    virtual void GetIdentityBounds();
    virtual void GetBounds();
    virtual void GetCorrectBounds();
    virtual bool HitTestShape();
    virtual unsigned GetLayerCount() const;
    virtual unsigned GetFillCount(unsigned layer, unsigned flags) const;
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags);
};

class ShapeMeshProvider : public RefCountVImpl, public MeshProvider {
    struct DrawLayer {
        unsigned StartPos;
        unsigned FillToStyleTable;
        unsigned FillCount;
        unsigned StrokeStyle;
        unsigned Image9GridType;
    };

    ComplexFill* getComplexFill(unsigned layer, unsigned fill, unsigned* style) const;
    DrawLayer* DrawLayers;

public:
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags);
};

// src: PC_PDB_2019 0x1421d7400
void ShapeMeshProvider::GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags)
{
    if (flags & MeshGen_Mask) {
        *data = FillData(Fill_Mask);
        data->pFormat = &DAT_143872f80;
    } else {
        ComplexFill* complex = getComplexFill(layer, fill, nullptr);
        if (complex) {
            if (complex->pGradient) {
                *data = FillData(complex->pGradient);
            } else {
                ImageBase* image = complex->pImage;
                *data = FillData(image->GetAsImage(), complex->FillMode);
                if (DrawLayers[layer].Image9GridType && (flags & MeshGen_Scale9)) {
                    data->PrimFill = PrimFill_UVTexture;
                    data->pFormat = &DAT_1438a0518;
                }
            }
        } else {
            *data = FillData(Fill_VColor);
        }
    }
}
}
}
}   // namespace f4m_1421d7400

// @f4 0x1421d7570
namespace f4m_1421d7570 {
// Empty stub: returns immediately without touching any state.
void FUN_1421d7570() {
}
}   // namespace f4m_1421d7570

// @f4 0x1421d7920
namespace f4m_1421d7920 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct FillStyleType
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* unknown008;
};

struct ShapeData
{
    uint8_t unknown000[0x18];
    FillStyleType* fills;
};

void FUN_1421d7920(const ShapeData* object, uint32_t index, FillStyleType* style)
{
    FillStyleType* source = &object->fills[index - 1];
    style->unknown000 = source->unknown000;
    if (source->unknown008)
        FUN_14210ebf0(source->unknown008);
    if (style->unknown008)
        FUN_14210ec90(style->unknown008);
    style->unknown008 = source->unknown008;
}
}   // namespace f4m_1421d7920

// @f4 0x1421d7970
namespace f4m_1421d7970 {
struct Provider_1421d7970
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t arg, void* out) = 0;
};

struct Holder_1421d7970
{
    uint64_t unk00;
    uint64_t unk08;
    Provider_1421d7970* unk10;
};

struct Context_1421d7970
{
    uint64_t unk00;
    uint64_t unk08;
    Provider_1421d7970* unk10;
    Holder_1421d7970* unk18;
    float unk20;
};

struct ResultSlot_1421d7970
{
    uint32_t unk00;
    uint64_t unk08;
};

struct WorkState_1421d7970
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

struct QueryValue_1421d7970
{
    uint32_t unk00;
};

struct InputValue_1421d7970
{
    uint32_t unk00;
};

extern uint32_t* FUN_142365b10(uint32_t* out, uint32_t* in, uint32_t* state, float value);
extern void FUN_14210ec90(void* ptr);

void FUN_1421d7970(Context_1421d7970* context, uint32_t arg, ResultSlot_1421d7970* result)
{
    context->unk10->unk20(arg, result);

    if (context->unk18 != 0 && context->unk20 != 0.0f)
    {
        WorkState_1421d7970 state;
        state.unk10 = 0;

        context->unk18->unk10->unk20(arg, &state.unk08);

        if (result->unk08 == 0)
        {
            QueryValue_1421d7970 queriedValue;
            queriedValue.unk00 = state.unk08;
            InputValue_1421d7970 inputValue;
            inputValue.unk00 = result->unk00;
            result->unk00 = *FUN_142365b10(reinterpret_cast<uint32_t*>(&state), reinterpret_cast<uint32_t*>(&inputValue), reinterpret_cast<uint32_t*>(&queriedValue), context->unk20);
        }

        if (state.unk10 != 0)
            FUN_14210ec90(state.unk10);
    }
}
}   // namespace f4m_1421d7970

// @f4 0x1421d7a20
namespace f4m_1421d7a20 {
struct Target_1421d7a20;

struct ResultState_1421d7a20 {
    ResultState_1421d7a20() : cleanup(0) {}
    uint32_t value;                    
    uint32_t unk04;                    
    void* cleanup;                     
};

struct InnerObject_1421d7a20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void query(int index, ResultState_1421d7a20* state);
};

struct MiddleObject_1421d7a20 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    InnerObject_1421d7a20* inner;      
};

struct PrimaryObject_1421d7a20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void apply(int index, Target_1421d7a20* target, float value);
};

struct Target_1421d7a20 {
    uint32_t value;                    
    uint32_t unk04;                    
    uint64_t field08;                  
};

struct Owner_1421d7a20 {
    uint8_t unk00[0x58];               
    PrimaryObject_1421d7a20* primary;  
    MiddleObject_1421d7a20* middle;    
};

extern uint32_t* FUN_142365b10(uint32_t* out, uint32_t* in, uint32_t* state, float value);
extern void FUN_14210ec90(void* ptr);

void FUN_1421d7a20(Owner_1421d7a20* owner, int index, Target_1421d7a20* target, float value)
{
    owner->primary->apply(index, target, value);

    if (owner->middle != 0 && value != 0.0f) {
        ResultState_1421d7a20 state;
        owner->middle->inner->query(index, &state);

        if (target->field08 == 0) {
            uint32_t stateValue = state.value;
            uint32_t in = target->value;
            uint32_t out;
            target->value = *FUN_142365b10(&out, &in, &stateValue, value);
        }

        if (state.cleanup != 0)
            FUN_14210ec90(state.cleanup);
    }
}
}   // namespace f4m_1421d7a20

// @f4 0x1421d7ad0
namespace f4m_1421d7ad0 {
struct Obj_1421d7ad0
{
    char pad[32];
    int f;
    int FUN_1421d7ad0();
};

int Obj_1421d7ad0::FUN_1421d7ad0()
{
    return f;
}
}   // namespace f4m_1421d7ad0

// @f4 0x1421d7ae0
namespace f4m_1421d7ae0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void FUN_1421d7ae0(Object* apArg1)
{
    apArg1->m10->vf2();
}
}   // namespace f4m_1421d7ae0

// @f4 0x1421d7af0
namespace f4m_1421d7af0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void FUN_1421d7af0(Object* apArg1)
{
    apArg1->m58->vf2();
}
}   // namespace f4m_1421d7af0

// @f4 0x1421d7b00
namespace f4m_1421d7b00 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_1436d4300[];

uint64_t FUN_1421d7b00(int64_t *argument1,uint64_t argument2)
{
  ((Callback3V)(*(uint64_t *)(*argument1 + 0x30)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(DAT_1436d4300));
  return argument2;
}
}   // namespace f4m_1421d7b00

// @f4 0x1421d7b20
namespace f4m_1421d7b20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object2* FUN_1421d7b20(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m60;
    apArg2->m4 = apArg1->m64;
    apArg2->m8 = apArg1->m68;
    apArg2->mc = apArg1->m6c;
    return apArg2;
}
}   // namespace f4m_1421d7b20

// @f4 0x1421d7b40
namespace f4m_1421d7b40 {
namespace Scaleform
{
namespace Render
{

struct ArrayStaticBuffPOD
{
    void *Data;
    unsigned int Size;
    unsigned int Capacity;
};

struct Scale9GridTess // src: PDB 1.10.155
{
    char Vertices[0x180];
    unsigned int VerCount;
    unsigned int Reserved;
    ArrayStaticBuffPOD Indices;

    unsigned int GetIndexCount() const; // src: PC_PDB_2019 0x1421d7b40
};

unsigned int Scale9GridTess::GetIndexCount() const // src: PC_PDB_2019 0x1421d7b40
{
    return Indices.Size;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d7b40

// @f4 0x1421d7b50
namespace f4m_1421d7b50 {
struct Object;

struct Object
{
    uint8_t pad0[0x230];
    void* m230; // +0x230
};


void* FUN_1421d7b50(Object* apArg1)
{
    return apArg1->m230;
}
}   // namespace f4m_1421d7b50

// @f4 0x1421d7b60
namespace f4m_1421d7b60 {
void FUN_1420cfec0(void* self, void* arg);

struct Transform_1421d7b60 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint32_t unk10;   
    uint32_t unk14;   
    uint32_t unk18;   
    uint32_t unk1c;   
};

Transform_1421d7b60* FUN_1421d7b60(void* arg, Transform_1421d7b60* self)
{
    self->unk00 = 0x3f800000;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk1c = 0;
    *(uint64_t*)&self->unk14 = 0x3f800000;
    FUN_1420cfec0(self, arg);
    return self;
}
}   // namespace f4m_1421d7b60

// @f4 0x1421d7bb0
namespace f4m_1421d7bb0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1421d7bb0()
{
    return 1;
}
}   // namespace f4m_1421d7bb0

// @f4 0x1421d7bc0
namespace f4m_1421d7bc0 {
struct Obj_1421d7bc0
{
    char pad[32];
    int f;
};

int FUN_1421d7bc0(Obj_1421d7bc0* p)
{
    return p->f;
}
}   // namespace f4m_1421d7bc0

// @f4 0x1421d7bd0
namespace f4m_1421d7bd0 {
struct Table_1421d7bd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t* rows;   
};

uint32_t FUN_1421d7bd0(Table_1421d7bd0* table, uint32_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return table->rows[scaled];
}
}   // namespace f4m_1421d7bd0

// @f4 0x1421d7be0
namespace f4m_1421d7be0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{
class ShapeMeshProvider
{
public:
    unsigned int FUN_1421d7be0(unsigned int layer) const;

    unsigned char unknown000[0x28];
    unsigned int* strokes;
};
}
}

unsigned int Scaleform::Render::ShapeMeshProvider::FUN_1421d7be0(unsigned int layer) const
{
    uint64_t index = (uint64_t)layer * 5;
    return strokes[index + 3];
}
}   // namespace f4m_1421d7be0

// @f4 0x1421d7bf0
namespace f4m_1421d7bf0 {
struct Obj_1421d7bf0
{
    void* f;
    void* FUN_1421d7bf0();
};

void* Obj_1421d7bf0::FUN_1421d7bf0()
{
    return f;
}
}   // namespace f4m_1421d7bf0

// @f4 0x1421d7c00
namespace f4m_1421d7c00 {
struct Obj_1421d7c00
{
    char pad[88];
    char f;
};

void* FUN_1421d7c00(Obj_1421d7c00* p)
{
    return &p->f;
}
}   // namespace f4m_1421d7c00

// @f4 0x1421d7c10
namespace f4m_1421d7c10 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    float m90; // +0x90
};


float FUN_1421d7c10(Object* apArg1)
{
    return apArg1->m90;
}
}   // namespace f4m_1421d7c10

// @f4 0x1421d7c20
namespace f4m_1421d7c20 {
// FUN_1421d7c20: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1421d7c20(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421d7c20

// @f4 0x1421d7c30
namespace f4m_1421d7c30 {
// src: PC_PDB_2019 0x1421d7c30

namespace Scaleform
{
    namespace Render
    {
        // The header of a paged array: the page table, the element count and the capacity.
        struct PagedArray
        {
            void** m_pPageTable;
            unsigned int Size;
            unsigned int Capacity;
        };

        // The stroke sorter's path arrays; only the output path count is read here.
        class StrokeSorter
        {
        public:
            unsigned int GetPathCount() const;

        private:
            uint8_t m_reserved[0xa0];
            PagedArray OutPaths;
        };

        // src: PC_PDB_2019 0x1421d7c30
        unsigned int StrokeSorter::GetPathCount() const
        {
            return OutPaths.Size;
        }
    }
}
}   // namespace f4m_1421d7c30

// @f4 0x1421d7c40
namespace f4m_1421d7c40 {
struct Obj_1421d7c40
{
    void* f;
    void* FUN_1421d7c40();
};

void* Obj_1421d7c40::FUN_1421d7c40()
{
    return f;
}
}   // namespace f4m_1421d7c40

// @f4 0x1421d7c50
namespace f4m_1421d7c50 {
struct Obj_1421d7c50
{
    void* f;
    void* FUN_1421d7c50();
};

void* Obj_1421d7c50::FUN_1421d7c50()
{
    return f;
}
}   // namespace f4m_1421d7c50

// @f4 0x1421d7c60
namespace f4m_1421d7c60 {
struct Obj_1421d7c60
{
    void* f;
    void* FUN_1421d7c60();
};

void* Obj_1421d7c60::FUN_1421d7c60()
{
    return f;
}
}   // namespace f4m_1421d7c60

// @f4 0x1421d7c70
namespace f4m_1421d7c70 {
struct Obj_1421d7c70
{
    void* f;
    void* FUN_1421d7c70();
};

void* Obj_1421d7c70::FUN_1421d7c70()
{
    return f;
}
}   // namespace f4m_1421d7c70

// @f4 0x1421d7c80
namespace f4m_1421d7c80 {
struct Obj_1421d7c80
{
    void* f;
    void* FUN_1421d7c80();
};

void* Obj_1421d7c80::FUN_1421d7c80()
{
    return f;
}
}   // namespace f4m_1421d7c80

// @f4 0x1421d7c90
namespace f4m_1421d7c90 {
struct Obj_1421d7c90
{
    char pad[80];
    __int64 f;
};

__int64 FUN_1421d7c90(Obj_1421d7c90* p)
{
    return p->f;
}
}   // namespace f4m_1421d7c90

// @f4 0x1421d7ca0
namespace f4m_1421d7ca0 {
struct Record_1421d7ca0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 value;
};
unsigned __int64 FUN_1421d7ca0(const Record_1421d7ca0* record)
{
    return record->value;
}
}   // namespace f4m_1421d7ca0

// @f4 0x1421d7cb0
namespace f4m_1421d7cb0 {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
};

void FUN_142937ace(float, float, float, float);

void FUN_1421d7cb0(Object* apArg1)
{
    FUN_142937ace((((apArg1->m14 * 0.70710677f) + (apArg1->m10 * 0.70710677f)) * ((apArg1->m14 * 0.70710677f) + (apArg1->m10 * 0.70710677f))) + (((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)) * ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f))), apArg1->m10 * 0.70710677f, 0.70710677f, ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)) * ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)));
}
}   // namespace f4m_1421d7cb0

// @f4 0x1421d7d00
namespace f4m_1421d7d00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_14236c210(void*);

void FUN_1421d7d00(Object* apArg1)
{
    FUN_14236c210(apArg1->m8);
}
}   // namespace f4m_1421d7d00

// @f4 0x1421d7d10
namespace f4m_1421d7d10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    float m0; // +0x0
    float m4; // +0x4
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
};

void FUN_142937ace(float, float, float, float);

void FUN_1421d7d10(Object* apArg1)
{
    FUN_142937ace((((apArg1->m8->m14 * 0.70710677f) + (apArg1->m8->m10 * 0.70710677f)) * ((apArg1->m8->m14 * 0.70710677f) + (apArg1->m8->m10 * 0.70710677f))) + (((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)) * ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f))), apArg1->m8->m10 * 0.70710677f, 0.70710677f, ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)) * ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)));
}
}   // namespace f4m_1421d7d10

// @f4 0x1421d7d60
namespace f4m_1421d7d60 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421d7d60();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421d7d60()
{
    return form;
}
}   // namespace f4m_1421d7d60

// @f4 0x1421d7d70
namespace f4m_1421d7d70 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421d7d70();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421d7d70()
{
    return form;
}
}   // namespace f4m_1421d7d70

// @f4 0x1421d7d80
namespace f4m_1421d7d80 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421d7d80();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421d7d80()
{
    return form;
}
}   // namespace f4m_1421d7d80

// @f4 0x1421d7d90
namespace f4m_1421d7d90 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421d7d90();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421d7d90()
{
    return form;
}
}   // namespace f4m_1421d7d90

// @f4 0x1421d7da0
namespace f4m_1421d7da0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421d7da0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421d7da0()
{
    return form;
}
}   // namespace f4m_1421d7da0

// @f4 0x1421d7db0
namespace f4m_1421d7db0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421d7db0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421d7db0()
{
    return form;
}
}   // namespace f4m_1421d7db0

// @f4 0x1421d7dc0
namespace f4m_1421d7dc0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421d7dc0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421d7dc0()
{
    return form;
}
}   // namespace f4m_1421d7dc0

// @f4 0x1421d7dd0
namespace f4m_1421d7dd0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421d7dd0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421d7dd0()
{
    return form;
}
}   // namespace f4m_1421d7dd0

// @f4 0x1421d7de0
namespace f4m_1421d7de0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421d7de0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421d7de0()
{
    return form;
}
}   // namespace f4m_1421d7de0

// @f4 0x1421d7df0
namespace f4m_1421d7df0 {
struct Obj_1421d7df0
{
    char pad[120];
    int f;
};

int FUN_1421d7df0(Obj_1421d7df0* p)
{
    return p->f;
}
}   // namespace f4m_1421d7df0

// @f4 0x1421d7e00
namespace f4m_1421d7e00 {
struct Obj_1421d7e00
{
    char pad[80];
    int f;
    int FUN_1421d7e00();
};

int Obj_1421d7e00::FUN_1421d7e00()
{
    return f;
}
}   // namespace f4m_1421d7e00

// @f4 0x1421d7ec0
namespace f4m_1421d7ec0 {
// src: PC_PDB_2019 0x1421d7ec0
// Scaleform::Render::ShapeDataFloatTempl<
//     Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle
// Copies the indexed stroke style into the caller's slot.

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <class T, int N, class Policy>
class Array
{
};

template <class T, int N, class Policy>
class ArrayLH_POD
{
public:
	T* m_pData;        // 0x0
	int m_size;        // 0x8
	int m_capacity;    // 0xc
	int m_allocFlags;  // 0x10
};

namespace Render
{

class FillStyleType
{
};

struct StrokeStyleType
{
public:
	StrokeStyleType& operator=(StrokeStyleType const& other);

	char m_data[40];
};

// Shared state of a shape data object.
class ShapeDataInterface
{
public:
	virtual ~ShapeDataInterface();

	int m_refCount;   // 0x8
	int m_flags;      // 0xc
};

template <class T>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
	virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const;

	int Status;                                                                 // 0x10
	Scaleform::ArrayLH_POD<FillStyleType, 2, Scaleform::ArrayDefaultPolicy> Fills;  // 0x18
	Scaleform::ArrayLH_POD<StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy> Strokes;  // 0x30
};

template <class T>
void ShapeDataFloatTempl<T>::GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const
{
	*p = Strokes.m_pData[idx - 1];
}

}   // namespace Render
}   // namespace Scaleform

template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int idx, Scaleform::Render::StrokeStyleType* p) const;
}   // namespace f4m_1421d7ec0
