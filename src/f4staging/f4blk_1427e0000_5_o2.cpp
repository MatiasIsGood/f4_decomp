// src/f4staging/f4blk_1427e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427e54a0
namespace f4m_1427e54a0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e54a0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e54a0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e54a0 vertexConstants; // 0x20
    ShaderNameArray_1427e54a0 pixelConstants;  // 0x38
    ShaderNameArray_1427e54a0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur3_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX3_480CS@@6B@)
struct BSImagespaceShaderBlurX3_480CS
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

    ShaderBindings_1427e54a0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e54a0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143089c48[];
extern void* DAT_143089ce0[];
extern void* DAT_143089cf8[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur3_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX3_480CS* FUN_1427e54a0(BSImagespaceShaderBlurX3_480CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur3_X_480_CS");
    shader->primaryVtable = DAT_143089c48;
    shader->shaderVtable = DAT_143089ce0;
    shader->EffectVtable() = DAT_143089cf8;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e54a0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 5;
    ShaderNameArray_1427e54a0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur3_X_480_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray_1427e54a0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e54a0

// @f4 0x1427e5710
namespace f4m_1427e5710 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e5710 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e5710
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e5710 vertexConstants; // 0x20
    ShaderNameArray_1427e5710 pixelConstants;  // 0x38
    ShaderNameArray_1427e5710 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur5_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX5_480CS@@6B@)
struct BSImagespaceShaderBlurX5_480CS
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

    ShaderBindings_1427e5710& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e5710*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143089ae8[];
extern void* DAT_143089b80[];
extern void* DAT_143089b98[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur5_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX5_480CS* FUN_1427e5710(BSImagespaceShaderBlurX5_480CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur5_X_480_CS");
    shader->primaryVtable = DAT_143089ae8;
    shader->shaderVtable = DAT_143089b80;
    shader->EffectVtable() = DAT_143089b98;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e5710& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray_1427e5710& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur5_X_480_CS";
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

    ShaderNameArray_1427e5710& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e5710

// @f4 0x1427e59f0
namespace f4m_1427e59f0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e59f0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e59f0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e59f0 vertexConstants; // 0x20
    ShaderNameArray_1427e59f0 pixelConstants;  // 0x38
    ShaderNameArray_1427e59f0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur7_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX7_480CS@@6B@)
struct BSImagespaceShaderBlurX7_480CS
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

    ShaderBindings_1427e59f0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e59f0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143089988[];
extern void* DAT_143089a20[];
extern void* DAT_143089a38[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur7_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX7_480CS* FUN_1427e59f0(BSImagespaceShaderBlurX7_480CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur7_X_480_CS");
    shader->primaryVtable = DAT_143089988;
    shader->shaderVtable = DAT_143089a20;
    shader->EffectVtable() = DAT_143089a38;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e59f0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 9;
    ShaderNameArray_1427e59f0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur7_X_480_CS";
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

    ShaderNameArray_1427e59f0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e59f0

// @f4 0x1427e5d50
namespace f4m_1427e5d50 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e5d50 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e5d50
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e5d50 vertexConstants; // 0x20
    ShaderNameArray_1427e5d50 pixelConstants;  // 0x38
    ShaderNameArray_1427e5d50 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur9_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX9_480CS@@6B@)
struct BSImagespaceShaderBlurX9_480CS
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

    ShaderBindings_1427e5d50& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e5d50*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143089828[];
extern void* DAT_1430898c0[];
extern void* DAT_1430898d8[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur9_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX9_480CS* FUN_1427e5d50(BSImagespaceShaderBlurX9_480CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur9_X_480_CS");
    shader->primaryVtable = DAT_143089828;
    shader->shaderVtable = DAT_1430898c0;
    shader->EffectVtable() = DAT_1430898d8;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e5d50& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 11;
    ShaderNameArray_1427e5d50& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur9_X_480_CS";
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

    ShaderNameArray_1427e5d50& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e5d50
