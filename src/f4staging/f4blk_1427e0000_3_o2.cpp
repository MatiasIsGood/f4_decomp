// src/f4staging/f4blk_1427e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427e3150
namespace f4m_1427e3150 {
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

struct BSImagespaceShaderBlur13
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

extern void* DAT_143087a18[];
extern void* DAT_143087ab0[];
extern void* DAT_143087ac8[];

void FUN_1428c8150(BSImagespaceShaderBlur13* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBlur13* shader);

inline void ConstructShader(BSImagespaceShaderBlur13* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_143087a18;
    shader->shaderVtable = DAT_143087ab0;
    shader->EffectVtable() = DAT_143087ac8;
    FUN_142805d00(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBlur13* FUN_1427e3150(BSImagespaceShaderBlur13* shader)
{
    ConstructShader(shader, "ISBlur13", "BSImagespaceShaderBlur13");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 14;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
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

    shader->Bindings().inputCount = 5;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427e3150

// @f4 0x1427e35d0
namespace f4m_1427e35d0 {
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

struct BSImagespaceShaderBlur15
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

extern void* DAT_143087b88[];
extern void* DAT_143087c20[];
extern void* DAT_143087c38[];

void FUN_1428c8150(BSImagespaceShaderBlur15* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBlur15* shader);

inline void ConstructShader(BSImagespaceShaderBlur15* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_143087b88;
    shader->shaderVtable = DAT_143087c20;
    shader->EffectVtable() = DAT_143087c38;
    FUN_142805d00(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBlur15* FUN_1427e35d0(BSImagespaceShaderBlur15* shader)
{
    ConstructShader(shader, "ISBlur15", "BSImagespaceShaderBlur15");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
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

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427e35d0

// @f4 0x1427e3ad0
namespace f4m_1427e3ad0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e3ad0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e3ad0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e3ad0 vertexConstants; // 0x20
    ShaderNameArray_1427e3ad0 pixelConstants;  // 0x38
    ShaderNameArray_1427e3ad0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The three-tap blur image space shader.  src: RTTI (??_7BSImagespaceShaderBlur3@@6B@)
struct BSImagespaceShaderBlur3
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

    ShaderBindings_1427e3ad0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e3ad0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_1430872e8[];
extern void* DAT_143087380[];
extern void* DAT_143087398[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the three-tap blur image space shader: its vtables, its two
// passes, and the constant and texture names it binds.
BSImagespaceShaderBlur3* FUN_1427e3ad0(BSImagespaceShaderBlur3* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur3");
    shader->primaryVtable = DAT_1430872e8;
    shader->shaderVtable = DAT_143087380;
    shader->EffectVtable() = DAT_143087398;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e3ad0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427e3ad0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur3";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray_1427e3ad0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e3ad0

// @f4 0x1427e3d00
namespace f4m_1427e3d00 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e3d00 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e3d00
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e3d00 vertexConstants; // 0x20
    ShaderNameArray_1427e3d00 pixelConstants;  // 0x38
    ShaderNameArray_1427e3d00 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur5 image space shader.  src: RTTI (??_7BSImagespaceShaderBlur5@@6B@)
struct BSImagespaceShaderBlur5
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

    ShaderBindings_1427e3d00& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e3d00*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143087478[];
extern void* DAT_143087510[];
extern void* DAT_143087528[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur5 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlur5* FUN_1427e3d00(BSImagespaceShaderBlur5* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur5");
    shader->primaryVtable = DAT_143087478;
    shader->shaderVtable = DAT_143087510;
    shader->EffectVtable() = DAT_143087528;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e3d00& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427e3d00& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur5";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray_1427e3d00& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e3d00

// @f4 0x1427e3fa0
namespace f4m_1427e3fa0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e3fa0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e3fa0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e3fa0 vertexConstants; // 0x20
    ShaderNameArray_1427e3fa0 pixelConstants;  // 0x38
    ShaderNameArray_1427e3fa0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur7 image space shader.  src: RTTI (??_7BSImagespaceShaderBlur7@@6B@)
struct BSImagespaceShaderBlur7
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

    ShaderBindings_1427e3fa0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e3fa0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_1430875d8[];
extern void* DAT_143087670[];
extern void* DAT_143087688[];

void FUN_1428c8150(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur7 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlur7* FUN_1427e3fa0(BSImagespaceShaderBlur7* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur7");
    shader->primaryVtable = DAT_1430875d8;
    shader->shaderVtable = DAT_143087670;
    shader->EffectVtable() = DAT_143087688;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427e3fa0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 8;
    ShaderNameArray_1427e3fa0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur7";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray_1427e3fa0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e3fa0
