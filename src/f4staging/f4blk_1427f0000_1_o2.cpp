// src/f4staging/f4blk_1427f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427f10a0
namespace f4m_1427f10a0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f10a0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        FUN_141b10f40(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f10a0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f10a0 vertexConstants; // 0x20
    ShaderNameArray_1427f10a0 pixelConstants;  // 0x38
    ShaderNameArray_1427f10a0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4CS@@6B@)
struct BSImagespaceShaderHDRDownSample4CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f10a0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f10a0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308e718[];
extern void* DAT_14308e7b0[];
extern void* DAT_14308e7c8[];

void FUN_1428d9170(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4CS* FUN_1427f10a0(BSImagespaceShaderHDRDownSample4CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4CS");
    shader->primaryVtable = DAT_14308e718;
    shader->shaderVtable = DAT_14308e7b0;
    shader->EffectVtable() = DAT_14308e7c8;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427f10a0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427f10a0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4CS";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray_1427f10a0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    bindings.passFlags = 47;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f10a0

// @f4 0x1427f12a0
namespace f4m_1427f12a0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f12a0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        FUN_141b10f40(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f12a0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f12a0 vertexConstants; // 0x20
    ShaderNameArray_1427f12a0 pixelConstants;  // 0x38
    ShaderNameArray_1427f12a0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4LightAdapt image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4LightAdapt@@6B@)
struct BSImagespaceShaderHDRDownSample4LightAdapt
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f12a0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f12a0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308e108[];
extern void* DAT_14308e1a0[];
extern void* DAT_14308e1b8[];

void FUN_1428c8150(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4LightAdapt shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4LightAdapt* FUN_1427f12a0(BSImagespaceShaderHDRDownSample4LightAdapt* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4LightAdapt");
    shader->primaryVtable = DAT_14308e108;
    shader->shaderVtable = DAT_14308e1a0;
    shader->EffectVtable() = DAT_14308e1b8;
    FUN_142805d00(&shader->Passes(), 3);

    ShaderBindings_1427f12a0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray_1427f12a0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4LightAdapt";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("TimingData");
    constants.Append("Param");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray_1427f12a0& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Adapt");

    bindings.inputCount = 2;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f12a0

// @f4 0x1427f15c0
namespace f4m_1427f15c0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f15c0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        FUN_141b10f40(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f15c0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f15c0 vertexConstants; // 0x20
    ShaderNameArray_1427f15c0 pixelConstants;  // 0x38
    ShaderNameArray_1427f15c0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4LumCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4LumCS@@6B@)
struct BSImagespaceShaderHDRDownSample4LumCS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f15c0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f15c0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308e878[];
extern void* DAT_14308e910[];
extern void* DAT_14308e928[];

void FUN_1428d9170(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4LumCS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4LumCS* FUN_1427f15c0(BSImagespaceShaderHDRDownSample4LumCS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4LumCS");
    shader->primaryVtable = DAT_14308e878;
    shader->shaderVtable = DAT_14308e910;
    shader->EffectVtable() = DAT_14308e928;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427f15c0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427f15c0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4LumCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray_1427f15c0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f15c0

// @f4 0x1427f17b0
namespace f4m_1427f17b0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f17b0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        FUN_141b10f40(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f17b0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f17b0 vertexConstants; // 0x20
    ShaderNameArray_1427f17b0 pixelConstants;  // 0x38
    ShaderNameArray_1427f17b0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4LumClamp image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4LumClamp@@6B@)
struct BSImagespaceShaderHDRDownSample4LumClamp
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f17b0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f17b0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308de18[];
extern void* DAT_14308deb0[];
extern void* DAT_14308dec8[];

void FUN_1428c8150(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4LumClamp shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4LumClamp* FUN_1427f17b0(BSImagespaceShaderHDRDownSample4LumClamp* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4LumClamp");
    shader->primaryVtable = DAT_14308de18;
    shader->shaderVtable = DAT_14308deb0;
    shader->EffectVtable() = DAT_14308dec8;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427f17b0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427f17b0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4LumClamp";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("Param");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray_1427f17b0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f17b0

// @f4 0x1427f1a50
namespace f4m_1427f1a50 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f1a50 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        FUN_141b10f40(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f1a50
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f1a50 vertexConstants; // 0x20
    ShaderNameArray_1427f1a50 pixelConstants;  // 0x38
    ShaderNameArray_1427f1a50 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4RGB2Lum image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4RGB2Lum@@6B@)
struct BSImagespaceShaderHDRDownSample4RGB2Lum
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f1a50& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f1a50*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308db58[];
extern void* DAT_14308dbf0[];
extern void* DAT_14308dc08[];

void FUN_1428c8150(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4RGB2Lum shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4RGB2Lum* FUN_1427f1a50(BSImagespaceShaderHDRDownSample4RGB2Lum* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4RGB2Lum");
    shader->primaryVtable = DAT_14308db58;
    shader->shaderVtable = DAT_14308dbf0;
    shader->EffectVtable() = DAT_14308dc08;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427f1a50& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427f1a50& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4RGB2Lum";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray_1427f1a50& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f1a50

// @f4 0x1427f1cf0
namespace f4m_1427f1cf0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f1cf0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        FUN_141b10f40(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f1cf0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f1cf0 vertexConstants; // 0x20
    ShaderNameArray_1427f1cf0 pixelConstants;  // 0x38
    ShaderNameArray_1427f1cf0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample64RGB2LumCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample64RGB2LumCS@@6B@)
struct BSImagespaceShaderHDRDownSample64RGB2LumCS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f1cf0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f1cf0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308eb38[];
extern void* DAT_14308ebd0[];
extern void* DAT_14308ebe8[];

void FUN_1428d9170(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample64RGB2LumCS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample64RGB2LumCS* FUN_1427f1cf0(BSImagespaceShaderHDRDownSample64RGB2LumCS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample64RGB2LumCS");
    shader->primaryVtable = DAT_14308eb38;
    shader->shaderVtable = DAT_14308ebd0;
    shader->EffectVtable() = DAT_14308ebe8;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427f1cf0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427f1cf0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample64RGB2LumCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray_1427f1cf0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f1cf0
