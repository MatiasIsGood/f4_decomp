// src/f4staging/f4blk_1427e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427ed060
namespace f4m_1427ed060 {

extern char DAT_14308bf48;
extern char DAT_14308bfe0;
extern char DAT_14308bff8;
extern const char DAT_14308c058[];
extern const char DAT_14308c068[];
extern const char DAT_14308b698[];
extern const char DAT_143086e44[];
extern const char DAT_14308bf28[];

struct NameList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Shader {
    void* vtable;
    uint8_t unk_08[8];
    void* vtable_10;
    uint8_t unk_18[0x100];
    void* vtable_118;
    uint8_t unk_120[0x38];
    uint8_t member_158[0x70];
    const char* name_1c8;
    const char* name_1d0;
    uint32_t count_1d8;
    uint8_t unk_1dc[0x34];
    NameList names;
};

void FUN_1428c8150(Shader* shader, const char* name);
void FUN_142805d00(void* member, int value);
void FUN_1428c8fb0(Shader* shader);

Shader* FUN_1427ed060(Shader* shader) {
    FUN_1428c8150(shader, DAT_14308c058);
    shader->vtable = &DAT_14308bf48;
    shader->vtable_10 = &DAT_14308bfe0;
    shader->vtable_118 = &DAT_14308bff8;
    FUN_142805d00(shader->member_158, 2);
    NameList* names = &shader->names;
    shader->name_1c8 = DAT_14308c068;
    shader->name_1d0 = DAT_14308b698;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = DAT_143086e44;
        }
    }
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = DAT_14308bf28;
        }
    }
    shader->count_1d8 = 2;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427ed060

// @f4 0x1427ed430
namespace f4m_1427ed430 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ed430 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ed430
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ed430 vertexConstants; // 0x20
    ShaderNameArray_1427ed430 pixelConstants;  // 0x38
    ShaderNameArray_1427ed430 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDepthOfFieldFogged image space shader.  src: RTTI (??_7BSImagespaceShaderDepthOfFieldFogged@@6B@)
struct BSImagespaceShaderDepthOfFieldFogged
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

    ShaderBindings_1427ed430& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ed430*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308c3a8[];
extern void* DAT_14308c440[];
extern void* DAT_14308c458[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDepthOfFieldFogged shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDepthOfFieldFogged* FUN_1427ed430(BSImagespaceShaderDepthOfFieldFogged* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDepthOfFieldFogged");
    shader->primaryVtable = DAT_14308c3a8;
    shader->shaderVtable = DAT_14308c440;
    shader->EffectVtable() = DAT_14308c458;
    FUN_142805d00(&shader->Passes(), 4);

    ShaderBindings_1427ed430& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427ed430& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDepthOfFieldFogged";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");
    constants.Append("params4");
    constants.Append("params5");

    ShaderNameArray_1427ed430& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 1;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ed430

// @f4 0x1427ed750
namespace f4m_1427ed750 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ed750 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ed750
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ed750 vertexConstants; // 0x20
    ShaderNameArray_1427ed750 pixelConstants;  // 0x38
    ShaderNameArray_1427ed750 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDepthOfFieldSplitScreen image space shader.  src: RTTI (??_7BSImagespaceShaderDepthOfFieldSplitScreen@@6B@)
struct BSImagespaceShaderDepthOfFieldSplitScreen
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

    ShaderBindings_1427ed750& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ed750*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308c518[];
extern void* DAT_14308c5b0[];
extern void* DAT_14308c5c8[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDepthOfFieldSplitScreen shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDepthOfFieldSplitScreen* FUN_1427ed750(BSImagespaceShaderDepthOfFieldSplitScreen* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDepthOfFieldSplitScreen");
    shader->primaryVtable = DAT_14308c518;
    shader->shaderVtable = DAT_14308c5b0;
    shader->EffectVtable() = DAT_14308c5c8;
    FUN_142805d00(&shader->Passes(), 4);

    ShaderBindings_1427ed750& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427ed750& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDepthOfFieldSplitScreen";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");
    constants.Append("params4");
    constants.Append("params5");

    ShaderNameArray_1427ed750& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 1;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ed750

// @f4 0x1427eda70
namespace f4m_1427eda70 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427eda70 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427eda70
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427eda70 vertexConstants; // 0x20
    ShaderNameArray_1427eda70 pixelConstants;  // 0x38
    ShaderNameArray_1427eda70 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDistantBlur image space shader.  src: RTTI (??_7BSImagespaceShaderDistantBlur@@6B@)
struct BSImagespaceShaderDistantBlur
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

    ShaderBindings_1427eda70& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427eda70*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308c688[];
extern void* DAT_14308c720[];
extern void* DAT_14308c738[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDistantBlur shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDistantBlur* FUN_1427eda70(BSImagespaceShaderDistantBlur* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDistantBlur");
    shader->primaryVtable = DAT_14308c688;
    shader->shaderVtable = DAT_14308c720;
    shader->EffectVtable() = DAT_14308c738;
    FUN_142805d00(&shader->Passes(), 4);

    ShaderBindings_1427eda70& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427eda70& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDistantBlur";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");

    ShaderNameArray_1427eda70& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 2;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427eda70

// @f4 0x1427edd10
namespace f4m_1427edd10 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427edd10 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427edd10
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427edd10 vertexConstants; // 0x20
    ShaderNameArray_1427edd10 pixelConstants;  // 0x38
    ShaderNameArray_1427edd10 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDistantBlurFogged image space shader.  src: RTTI (??_7BSImagespaceShaderDistantBlurFogged@@6B@)
struct BSImagespaceShaderDistantBlurFogged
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

    ShaderBindings_1427edd10& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427edd10*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308c7d8[];
extern void* DAT_14308c870[];
extern void* DAT_14308c888[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDistantBlurFogged shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDistantBlurFogged* FUN_1427edd10(BSImagespaceShaderDistantBlurFogged* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDistantBlurFogged");
    shader->primaryVtable = DAT_14308c7d8;
    shader->shaderVtable = DAT_14308c870;
    shader->EffectVtable() = DAT_14308c888;
    FUN_142805d00(&shader->Passes(), 4);

    ShaderBindings_1427edd10& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427edd10& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDistantBlurFogged";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");
    constants.Append("params4");
    constants.Append("params5");

    ShaderNameArray_1427edd10& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 2;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427edd10
