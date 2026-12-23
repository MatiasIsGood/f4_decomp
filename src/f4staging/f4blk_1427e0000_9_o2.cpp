// src/f4staging/f4blk_1427e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427e93a0
namespace f4m_1427e93a0 {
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

struct BSImagespaceShaderBrightPassBlur15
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

extern void* DAT_143088e88[];
extern void* DAT_143088f20[];
extern void* DAT_143088f38[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur15* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur15* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlur15* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_143088e88;
    shader->shaderVtable = DAT_143088f20;
    shader->EffectVtable() = DAT_143088f38;
    FUN_142805d00(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBrightPassBlur15* FUN_1427e93a0(BSImagespaceShaderBrightPassBlur15* shader)
{
    ConstructShader(shader, "ISBrightPassBlur15", "BSImagespaceShaderBrightPassBlur15");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 17;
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
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427e93a0

// @f4 0x1427e9910
namespace f4m_1427e9910 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e9910 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e9910
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e9910 vertexConstants; // 0x20
    ShaderNameArray_1427e9910 pixelConstants;  // 0x38
    ShaderNameArray_1427e9910 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass three-tap blur image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlur3@@6B@)
struct BSImagespaceShaderBrightPassBlur3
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

    ShaderBindings_1427e9910& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e9910*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143088628[];
extern void* DAT_1430886c0[];
extern void* DAT_1430886d8[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass three-tap blur shader: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassBlur3* FUN_1427e9910(BSImagespaceShaderBrightPassBlur3* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur3");
    shader->primaryVtable = DAT_143088628;
    shader->shaderVtable = DAT_1430886c0;
    shader->EffectVtable() = DAT_1430886d8;
    FUN_142805d00(&shader->Passes(), 3);

    ShaderBindings_1427e9910& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 5;
    ShaderNameArray_1427e9910& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur3";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray_1427e9910& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e9910

// @f4 0x1427e9bb0
namespace f4m_1427e9bb0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e9bb0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e9bb0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e9bb0 vertexConstants; // 0x20
    ShaderNameArray_1427e9bb0 pixelConstants;  // 0x38
    ShaderNameArray_1427e9bb0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur5 image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlur5@@6B@)
struct BSImagespaceShaderBrightPassBlur5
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

    ShaderBindings_1427e9bb0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e9bb0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_1430887a8[];
extern void* DAT_143088840[];
extern void* DAT_143088858[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur5 shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlur5* FUN_1427e9bb0(BSImagespaceShaderBrightPassBlur5* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur5");
    shader->primaryVtable = DAT_1430887a8;
    shader->shaderVtable = DAT_143088840;
    shader->EffectVtable() = DAT_143088858;
    FUN_142805d00(&shader->Passes(), 3);

    ShaderBindings_1427e9bb0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray_1427e9bb0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur5";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray_1427e9bb0& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e9bb0

// @f4 0x1427e9ed0
namespace f4m_1427e9ed0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e9ed0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e9ed0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e9ed0 vertexConstants; // 0x20
    ShaderNameArray_1427e9ed0 pixelConstants;  // 0x38
    ShaderNameArray_1427e9ed0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur7 image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlur7@@6B@)
struct BSImagespaceShaderBrightPassBlur7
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

    ShaderBindings_1427e9ed0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e9ed0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143088908[];
extern void* DAT_1430889a0[];
extern void* DAT_1430889b8[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur7 shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlur7* FUN_1427e9ed0(BSImagespaceShaderBrightPassBlur7* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur7");
    shader->primaryVtable = DAT_143088908;
    shader->shaderVtable = DAT_1430889a0;
    shader->EffectVtable() = DAT_1430889b8;
    FUN_142805d00(&shader->Passes(), 3);

    ShaderBindings_1427e9ed0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 9;
    ShaderNameArray_1427e9ed0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur7";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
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

    ShaderNameArray_1427e9ed0& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e9ed0
