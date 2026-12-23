// src/f4staging/f4blk_1427e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427e8140
namespace f4m_1427e8140 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e8140 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e8140
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e8140 vertexConstants; // 0x20
    ShaderNameArray_1427e8140 pixelConstants;  // 0x38
    ShaderNameArray_1427e8140 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The third bokeh depth of field pass (vertical blur).  src: RTTI (??_7BSImagespaceShaderBokehDepthOfFieldPass3@@6B@)
struct BSImagespaceShaderBokehDepthOfFieldPass3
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

    ShaderBindings_1427e8140& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e8140*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143094808[];
extern void* DAT_1430948a0[];
extern void* DAT_1430948b8[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the vertical bokeh blur pass: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBokehDepthOfFieldPass3* FUN_1427e8140(BSImagespaceShaderBokehDepthOfFieldPass3* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBokehBlurVert");
    shader->primaryVtable = DAT_143094808;
    shader->shaderVtable = DAT_1430948a0;
    shader->EffectVtable() = DAT_1430948b8;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e8140& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427e8140& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBokehDepthOfFieldPass3";
    bindings.entryName = "ISBokehBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("params4");

    ShaderNameArray_1427e8140& textures = bindings.textures;
    textures.Append("colorMap");

    bindings.inputCount = 1;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e8140

// @f4 0x1427e8a20
namespace f4m_1427e8a20 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t FUN_141b10d80(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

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
        const uint32_t index = FUN_141b10d80(&base, &allocator, heap.capacity, sizeof(const char*));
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

struct BSImagespaceShaderBrightPassBlur11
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

extern void* DAT_143088bc8[];
extern void* DAT_143088c60[];
extern void* DAT_143088c78[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur11* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlur11* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_143088bc8;
    shader->shaderVtable = DAT_143088c60;
    shader->EffectVtable() = DAT_143088c78;
    FUN_142805d00(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBrightPassBlur11* FUN_1427e8a20(BSImagespaceShaderBrightPassBlur11* shader)
{
    ConstructShader(shader, "ISBrightPassBlur11", "BSImagespaceShaderBrightPassBlur11");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 13;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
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
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427e8a20

// @f4 0x1427e8ea0
namespace f4m_1427e8ea0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t FUN_141b10d80(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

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
        const uint32_t index = FUN_141b10d80(&base, &allocator, heap.capacity, sizeof(const char*));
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

struct BSImagespaceShaderBrightPassBlur13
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

extern void* DAT_143088d28[];
extern void* DAT_143088dc0[];
extern void* DAT_143088dd8[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur13* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur13* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlur13* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_143088d28;
    shader->shaderVtable = DAT_143088dc0;
    shader->EffectVtable() = DAT_143088dd8;
    FUN_142805d00(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBrightPassBlur13* FUN_1427e8ea0(BSImagespaceShaderBrightPassBlur13* shader)
{
    ConstructShader(shader, "ISBrightPassBlur13", "BSImagespaceShaderBrightPassBlur13");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 15;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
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
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427e8ea0
