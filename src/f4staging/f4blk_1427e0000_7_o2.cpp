// src/f4staging/f4blk_1427e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427e71e0
namespace f4m_1427e71e0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e71e0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e71e0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e71e0 vertexConstants; // 0x20
    ShaderNameArray_1427e71e0 pixelConstants;  // 0x38
    ShaderNameArray_1427e71e0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur5_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurY5_270CS@@6B@)
struct BSImagespaceShaderBlurY5_270CS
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

    ShaderBindings_1427e71e0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e71e0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308a498[];
extern void* DAT_14308a530[];
extern void* DAT_14308a548[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur5_Y_270_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurY5_270CS* FUN_1427e71e0(BSImagespaceShaderBlurY5_270CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur5_Y_270_CS");
    shader->primaryVtable = DAT_14308a498;
    shader->shaderVtable = DAT_14308a530;
    shader->EffectVtable() = DAT_14308a548;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e71e0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray_1427e71e0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur5_Y_270CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray_1427e71e0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e71e0

// @f4 0x1427e74c0
namespace f4m_1427e74c0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e74c0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e74c0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e74c0 vertexConstants; // 0x20
    ShaderNameArray_1427e74c0 pixelConstants;  // 0x38
    ShaderNameArray_1427e74c0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur7_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurY7_270CS@@6B@)
struct BSImagespaceShaderBlurY7_270CS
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

    ShaderBindings_1427e74c0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e74c0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308a338[];
extern void* DAT_14308a3d0[];
extern void* DAT_14308a3e8[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur7_Y_270_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurY7_270CS* FUN_1427e74c0(BSImagespaceShaderBlurY7_270CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur7_Y_270_CS");
    shader->primaryVtable = DAT_14308a338;
    shader->shaderVtable = DAT_14308a3d0;
    shader->EffectVtable() = DAT_14308a3e8;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e74c0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 9;
    ShaderNameArray_1427e74c0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur7_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray_1427e74c0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e74c0

// @f4 0x1427e7820
namespace f4m_1427e7820 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e7820 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e7820
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e7820 vertexConstants; // 0x20
    ShaderNameArray_1427e7820 pixelConstants;  // 0x38
    ShaderNameArray_1427e7820 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur9_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurY9_270CS@@6B@)
struct BSImagespaceShaderBlurY9_270CS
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

    ShaderBindings_1427e7820& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e7820*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308a1d8[];
extern void* DAT_14308a270[];
extern void* DAT_14308a288[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur9_Y_270_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurY9_270CS* FUN_1427e7820(BSImagespaceShaderBlurY9_270CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur9_Y_270_CS");
    shader->primaryVtable = DAT_14308a1d8;
    shader->shaderVtable = DAT_14308a270;
    shader->EffectVtable() = DAT_14308a288;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e7820& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 11;
    ShaderNameArray_1427e7820& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur9_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");

    ShaderNameArray_1427e7820& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e7820

// @f4 0x1427e7f10
namespace f4m_1427e7f10 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e7f10 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e7f10
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e7f10 vertexConstants; // 0x20
    ShaderNameArray_1427e7f10 pixelConstants;  // 0x38
    ShaderNameArray_1427e7f10 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The second bokeh depth of field pass (horizontal blur).  src: RTTI (??_7BSImagespaceShaderBokehDepthOfFieldPass2@@6B@)
struct BSImagespaceShaderBokehDepthOfFieldPass2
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

    ShaderBindings_1427e7f10& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e7f10*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143094698[];
extern void* DAT_143094730[];
extern void* DAT_143094748[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the horizontal bokeh blur pass: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBokehDepthOfFieldPass2* FUN_1427e7f10(BSImagespaceShaderBokehDepthOfFieldPass2* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBokehBlurHoriz");
    shader->primaryVtable = DAT_143094698;
    shader->shaderVtable = DAT_143094730;
    shader->EffectVtable() = DAT_143094748;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e7f10& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427e7f10& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBokehDepthOfFieldPass2";
    bindings.entryName = "ISBokehBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("params4");

    ShaderNameArray_1427e7f10& textures = bindings.textures;
    textures.Append("colorMap");

    bindings.inputCount = 1;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e7f10
