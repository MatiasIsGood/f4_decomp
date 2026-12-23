// src/f4staging/f4blk_1427f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427fa160
namespace f4m_1427fa160 {
// Element-count part with the capacity change that keeps at least the current size.
struct NameArrayBase : BSTArrayBase {
    bool FUN_141b10f40(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
};

// Array of constant or texture names.
struct NameArray : BSTArrayHeapAllocator, NameArrayBase {
    void SetCapacity(uint32_t newCapacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        FUN_141b10f40(functor, capacity, newCapacity, sizeof(const char*));
    }
    void PushBack(const char* name)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
            new (static_cast<const char**>(data) + index) const char*(name);
    }
};

// Fixed table of shader resource slots with a 16-bit count.
struct ShaderSlotTable {
    void* unk00;
    void** slots;
    uint16_t count;
    uint16_t capacity;
    uint16_t used;
    uint16_t unk16;
    void FUN_142805d00(uint16_t newCount);
};

extern const void* DAT_143091378[];
extern const void* DAT_143091410[];
extern const void* DAT_143091428[];

class BSImagespaceShaderVLSSliceCoord {
public:
    const void* const* vtable;
    uint64_t unk08;
    const void* const* reloadShaderVtable;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    const void* const* imageSpaceEffectVtable;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    ShaderSlotTable slots;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    const char* shaderName;
    const char* techniqueName;
    uint32_t unk1D8;
    uint32_t unk1DC;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    NameArray constants;
    NameArray textures;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    void* unk240;

    void FUN_1428c8fb0();
    BSImagespaceShaderVLSSliceCoord* FUN_1427fa160();
};
void FUN_1428c8150(BSImagespaceShaderVLSSliceCoord* shader, const char* name);

BSImagespaceShaderVLSSliceCoord* BSImagespaceShaderVLSSliceCoord::FUN_1427fa160()
{
    FUN_1428c8150(this, "ISVLSCoord");
    vtable = DAT_143091378;
    reloadShaderVtable = DAT_143091410;
    unk240 = 0;
    imageSpaceEffectVtable = DAT_143091428;
    slots.FUN_142805d00(3);
    shaderName = "BSImagespaceShaderVLSSliceCoord";
    techniqueName = "ISVLS_Coord";
    uint32_t count = constants.size + 2;
    constants.SetCapacity(constants.capacity > count ? constants.capacity : count);
    constants.PushBack("islightonscreen_znear_zfar");
    constants.PushBack("lightscreenpos_numslice_numsampperslice");
    textures.PushBack("Image");
    textures.PushBack("Depth");
    unk1D8 = 1;
    FUN_1428c8fb0();
    return this;
}
}   // namespace f4m_1427fa160

// @f4 0x1427fa6d0
namespace f4m_1427fa6d0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        FUN_141b10f40(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = base.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderVLSSliceScatterRay
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    void*& SliceState()
    {
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x240);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143091828[];
extern void* DAT_1430918c0[];
extern void* DAT_1430918d8[];

void FUN_1428c8150(BSImagespaceShaderVLSSliceScatterRay* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderVLSSliceScatterRay* shader);

inline void ConstructShader(BSImagespaceShaderVLSSliceScatterRay* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_143091828;
    shader->shaderVtable = DAT_1430918c0;
    shader->EffectVtable() = DAT_1430918d8;
    shader->SliceState() = 0;
    FUN_142805d00(&shader->Passes(), 6);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISVLS_SliceScatterRay";
}

BSImagespaceShaderVLSSliceScatterRay* FUN_1427fa6d0(BSImagespaceShaderVLSSliceScatterRay* shader)
{
    ConstructShader(shader, "ISVLSSliceScatterRay", "BSImagespaceShaderVLSSliceScatterRay");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("lightcenter");
    constants.Append("lightposition");
    constants.Append("globalvieworigin");
    constants.Append("lightrightdir");
    constants.Append("lightspecularscale");
    constants.Append("lightspotdir");
    constants.Append("vls_numsamples_zfar_znear_zscale");
    constants.Append("localtolights");
    constants.Append("localtolightt");
    constants.Append("localtolightr");
    constants.Append("localtolightq");
    constants.Append("vlsattenuationscaleunknown");
    constants.Append("worldtolights");
    constants.Append("worldtolightt");
    constants.Append("worldtolightr");
    constants.Append("worldtolightq");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("ShadowMap");
    textures.Append("Depth");
    textures.Append("slice_coord");
    textures.Append("slice_camz");

    shader->Bindings().inputCount = 1;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427fa6d0

// @f4 0x1427fae80
namespace f4m_1427fae80 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        FUN_141b10f40(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = base.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderVLSSpotLight
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143091e48[];
extern void* DAT_143091ee0[];
extern void* DAT_143091ef8[];

void FUN_1428c8150(BSImagespaceShaderVLSSpotLight* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderVLSSpotLight* shader);

inline void ConstructShader(BSImagespaceShaderVLSSpotLight* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_143091e48;
    shader->shaderVtable = DAT_143091ee0;
    shader->EffectVtable() = DAT_143091ef8;
    FUN_142805d00(&shader->Passes(), 4);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISVLS";
}

BSImagespaceShaderVLSSpotLight* FUN_1427fae80(BSImagespaceShaderVLSSpotLight* shader)
{
    ConstructShader(shader, "ISVLSSpotLight", "BSImagespaceShaderVLSSpotLight");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("lightcenter");
    constants.Append("lightposition");
    constants.Append("globalvieworigin");
    constants.Append("lightrightdir");
    constants.Append("lightspecularscale");
    constants.Append("lightspotdir");
    constants.Append("vls_numsamples_zfar_znear_zscale");
    constants.Append("localtolights");
    constants.Append("localtolightt");
    constants.Append("localtolightr");
    constants.Append("localtolightq");
    constants.Append("vlsattenuationscaleunknown");
    constants.Append("worldtolights");
    constants.Append("worldtolightt");
    constants.Append("worldtolightr");
    constants.Append("worldtolightq");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("ShadowMap");
    textures.Append("Depth");

    shader->Bindings().inputCount = 2;
    shader->Bindings().passFlags = 0x2f;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427fae80
