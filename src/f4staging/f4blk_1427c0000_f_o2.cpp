// src/f4staging/f4blk_1427c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1427cf7c0
namespace f4m_1427cf7c0 {
// src: PC_PDB_2019 0x1427cf7c0

class NiColor
{
public:
    float r;    // 0x00
    float g;    // 0x04
    float b;    // 0x08
};

template <class T, class U>
struct ArrayEqualFunctor
{
};

template <class T, class Allocator>
class BSTArray
{
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(allocator.data)[index];
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(functor, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
            *pEntry = arValue;
    }
    return index;
}

template <class T, class EqualFunctor, class Allocator, class U>
unsigned int Find(BSTArray<T, Allocator> const& arArray, U const& arValue, unsigned int aStartIndex, EqualFunctor const& aFunctor);

extern BSTArray<NiColor, BSTArrayHeapAllocator> DAT_146721918;

class BSLightingShaderProperty
{
public:
    static unsigned int AddToDebugTintTable(NiColor const& aColor);
};

unsigned int BSLightingShaderProperty::AddToDebugTintTable(NiColor const& aColor)
{
    ArrayEqualFunctor<NiColor, NiColor> equal;
    uint32_t index = Find(DAT_146721918, aColor, 0, equal);
    if (index == uint32_t(-1))
        index = AppendValue(DAT_146721918, aColor);
    return index;
}
}   // namespace f4m_1427cf7c0

// @f4 0x1427cf860
namespace f4m_1427cf860 {
extern "C" uint64_t FUN_1427d4dd0(uint32_t id);

struct Node_1427cf860 {
    uint8_t* unk00;
    uint64_t unk08;
    uint8_t unk10[0x28];
    Node_1427cf860* unk38;
};

struct List_1427cf860 {
    uint8_t unk00[0x38];
    Node_1427cf860* head;
};

extern "C" void FUN_1427cf860(List_1427cf860* self, uint16_t value)
{
    Node_1427cf860* node = self->head;
    if (node == nullptr) {
        return;
    }
    do {
        uint64_t id = FUN_1427d4dd0(4);
        if (node->unk08 == id) {
            uint8_t* p = node->unk00;
            if (p != nullptr) {
                p[7] = static_cast<uint8_t>(value);
            }
        }
        node = node->unk38;
    } while (node != nullptr);
}
}   // namespace f4m_1427cf860

// @f4 0x1427cf8b0
namespace f4m_1427cf8b0 {
class BSLightingShaderProperty
{
public:
    bool AcceptsEffectData() const;

private:
    char m_kUnused00[0x30];        // +0x00
    unsigned long long m_uiFlags;  // +0x30
};

bool BSLightingShaderProperty::AcceptsEffectData() const
{
    bool bAccept = true;

    if ((m_uiFlags & 0x8000) > 0 || (m_uiFlags & 4) > 0)
        bAccept = false;

    return bAccept;
}
}   // namespace f4m_1427cf8b0

// @f4 0x1427cf8d0
namespace f4m_1427cf8d0 {
struct ShaderTexture;

// Visitor over shader textures: Visit returns <= 0 to stop the walk.
class TextureVisitor
{
public:
    virtual ~TextureVisitor();
    virtual int Visit(ShaderTexture* texture);
};

// Shader material; slot 11 fills out with up to max textures and returns how many.
class ShaderMaterial
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual uint32_t GetTextures(ShaderTexture** out, uint32_t max);
};

// Extra texture set of the property: three optional textures.
struct ExtraTextures
{
    uint8_t headerData[0x10];
    ShaderTexture* first;   // 0x10
    ShaderTexture* second;  // 0x18
    ShaderTexture* third;   // 0x20
};

// BSLightingShaderProperty: the extra textures at 0x50 and the material at 0x58.
struct LightingShaderProperty
{
    uint8_t headerData[0x50];
    ExtraTextures* extraTextures;  // 0x50
    ShaderMaterial* material;      // 0x58
};

// Visits the material's textures and then the extra ones; stops at the first result <= 0 and returns it.
int FUN_1427cf8d0(LightingShaderProperty* property, TextureVisitor* visitor)
{
    int result = 1;
    ShaderTexture* textures[20];
    uint32_t count = property->material->GetTextures(textures, 20);
    for (uint32_t i = 0; i < count; ++i)
    {
        result = visitor->Visit(textures[i]);
        if (result <= 0)
            return result;
    }

    ExtraTextures* extra = property->extraTextures;
    if (extra)
    {
        if (extra->first)
        {
            result = visitor->Visit(extra->first);
            if (result <= 0)
                return result;
        }
        if (extra->second)
        {
            result = visitor->Visit(extra->second);
            if (result <= 0)
                return result;
        }
        if (extra->third)
        {
            result = visitor->Visit(extra->third);
            if (result <= 0)
                return result;
        }
    }
    return result;
}
}   // namespace f4m_1427cf8d0

// @f4 0x1427cf9c0
namespace f4m_1427cf9c0 {
struct NiAlphaProperty;

class BSLightingShaderProperty
{
public:
    unsigned int ComputeCRC32(NiAlphaProperty* apAlphaProperty) const;
};

struct NiColorA_1427cf9c0 {
    float r;
    float g;
    float b;
    float a;
};

struct FlagBits_1427cf9c0 {
    uint16_t unk00 : 1;
    uint16_t unk01 : 4;
    uint16_t unk05 : 4;
    uint16_t unk09 : 1;
    uint16_t unk0a : 3;
    uint8_t unk02;
};

struct FlagsObject_1427cf9c0 {
    uint8_t unk00[0x28];
    FlagBits_1427cf9c0 flags;
};

extern "C" {
extern FlagsObject_1427cf9c0* DAT_145c0a0b0;
void FUN_141b10740(void*, const void*, uint32_t, uint32_t);
}

struct VirtualObject_1427cf9c0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint32_t unk18(uint32_t arg, bool flag) = 0;
    uint8_t unknown08[0x28];
    uint32_t unk30;
};

struct MainObject_1427cf9c0 {
    uint8_t unk00[0x58];
    VirtualObject_1427cf9c0* unk58;
    uint8_t unk60[0x10];
    NiColorA_1427cf9c0 kProjectedUVParams;
    NiColorA_1427cf9c0 kProjectedUVColor;
    uint8_t unk90[0x28];
    NiColorA_1427cf9c0* pEmitColor;
    uint8_t unkC0[8];
    float unkC8;
    float unkCC;
    float unkD0;
    float unkD4;
};

struct Data_1427cf9c0 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    uint8_t unk3c;
    uint8_t unk3d;
    uint16_t pad3e;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint8_t unk4c;
    uint8_t pad4d[3];
};

// src: PC_PDB_2019 0x1427cf9c0
unsigned int BSLightingShaderProperty::ComputeCRC32(NiAlphaProperty* apAlphaProperty) const
{
    Data_1427cf9c0 db;
    db.unk10 = 0.0f;
    db.unk14 = 0.0f;
    db.unk18 = 0.0f;
    db.unk1c = 0.0f;
    db.unk20 = 0.0f;
    db.unk24 = 0.0f;
    db.unk28 = 0.0f;
    db.unk2c = 0.0f;
    db.unk30 = 0.0f;
    db.unk34 = 0.0f;
    db.unk38 = 0.0f;

    MainObject_1427cf9c0* self = (MainObject_1427cf9c0*)this;
    VirtualObject_1427cf9c0* vobj = self->unk58;
    uint32_t seed = vobj->unk18(vobj->unk30, false);
    NiColorA_1427cf9c0* source = self->pEmitColor;

    db.unk00 = self->unkC8;
    db.unk04 = self->unkCC;
    db.unk08 = self->unkD0;
    db.unk0c = self->unkD4;
    db.unk10 = source->r;
    db.unk14 = source->g;
    db.unk18 = source->b;
    db.unk20 = self->kProjectedUVParams.g;
    db.unk1c = self->kProjectedUVParams.r;
    db.unk28 = self->kProjectedUVParams.a;
    db.unk24 = self->kProjectedUVParams.b;
    db.unk30 = self->kProjectedUVColor.g;
    db.unk2c = self->kProjectedUVColor.r;
    db.unk38 = self->kProjectedUVColor.a;
    db.unk34 = self->kProjectedUVColor.b;

    FlagsObject_1427cf9c0* effective = apAlphaProperty ? (FlagsObject_1427cf9c0*)apAlphaProperty : DAT_145c0a0b0;
    db.unk3c = effective->flags.unk02;
    db.unk3d = effective->flags.unk09;
    db.unk40 = effective->flags.unk0a;
    db.unk44 = effective->flags.unk01;
    db.unk48 = effective->flags.unk05;
    db.unk4c = effective->flags.unk00;

    uint32_t result;
    FUN_141b10740(&result, &db, 0x50, seed);
    return result;
}
}   // namespace f4m_1427cf9c0

// @f4 0x1427cfb40
namespace f4m_1427cfb40 {
uint64_t FUN_1427bba60(uint64_t);
uint64_t FUN_14287d350(uint64_t);
uint64_t FUN_14287d600(uint64_t, uint32_t);

uint64_t FUN_1427cfb40(uint64_t arg1)
{
    uint64_t loopValue1 = arg1 + 0x90;
    uint64_t loopValue2 = static_cast<uint64_t>(2);
    for (;;) {
        const uint64_t callResult351 = FUN_1427bba60(loopValue1);
        loopValue1 = (loopValue1 + 8);
        loopValue2 = (loopValue2 - 1);
        if (loopValue2 != 0) {
            continue;
        } else {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa8);
            loopValue1 = value491;
            if (loopValue1 == 0) {
                return callResult351;
            } else {
                FUN_14287d350(loopValue1);
                const uint64_t callResult751 = FUN_14287d600(loopValue1, static_cast<uint32_t>(loopValue2 + 0x58));
                *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = loopValue2;
                return callResult751;
            }
        }
    }
}
}   // namespace f4m_1427cfb40

// @f4 0x1427cfbd0
namespace f4m_1427cfbd0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1427cfbd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1427cfbd0

// @f4 0x1427cfc60
namespace f4m_1427cfc60 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1427cfc60(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427cfc60

// @f4 0x1427cfc80
namespace f4m_1427cfc80 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1427cfc80(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427cfc80

// @f4 0x1427cfcb0
namespace f4m_1427cfcb0 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void FUN_141b10740(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-80 handle for the object and value.
uint32_t FUN_1427cfcb0(Object* object, uint32_t value)
{
    Handle handle;
    FUN_141b10740(&handle, object, 80, value);
    return handle.value;
}
}   // namespace f4m_1427cfcb0

// @f4 0x1427cfce0
namespace f4m_1427cfce0 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x50-byte object, continuing from seed.
uint32_t FUN_1427cfce0(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0x50, seed);
    return result;
}
}   // namespace f4m_1427cfce0

// @f4 0x1427cfed0
namespace f4m_1427cfed0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427cfed0: construct the array allocator and base, then return it.
void* FUN_1427cfed0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427cfed0

// @f4 0x1427cff10
namespace f4m_1427cff10 {
struct NiColor;  // NiColor
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiColor, BSTArrayHeapAllocator>
struct NiColorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1427cff10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiColorArray::FUN_1427cff10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1427cff10

// @f4 0x1427cffa0
namespace f4m_1427cffa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1427cc9f0(void*, int);

void* FUN_1427cffa0(void* apArg1, int apArg2)
{
    FUN_1427cc9f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427cffa0
