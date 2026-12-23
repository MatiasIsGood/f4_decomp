// src/f4staging/f4blk_1427f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427f43a0
namespace f4m_1427f43a0 {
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

struct BSImagespaceShaderNonHDRBlur13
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

extern void* DAT_143088388[];
extern void* DAT_143088420[];
extern void* DAT_143088438[];

void FUN_1428c8150(BSImagespaceShaderNonHDRBlur13* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur13* shader);

inline void ConstructShader(BSImagespaceShaderNonHDRBlur13* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_143088388;
    shader->shaderVtable = DAT_143088420;
    shader->EffectVtable() = DAT_143088438;
    FUN_142805d00(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderNonHDRBlur13* FUN_1427f43a0(BSImagespaceShaderNonHDRBlur13* shader)
{
    ConstructShader(shader, "ISNonHDRBlur13", "BSImageSpaceShaderNonHDRBlur13");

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
}   // namespace f4m_1427f43a0

// @f4 0x1427f4820
namespace f4m_1427f4820 {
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

struct BSImagespaceShaderNonHDRBlur15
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

extern void* DAT_1430884d8[];
extern void* DAT_143088570[];
extern void* DAT_143088588[];

void FUN_1428c8150(BSImagespaceShaderNonHDRBlur15* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur15* shader);

inline void ConstructShader(BSImagespaceShaderNonHDRBlur15* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_1430884d8;
    shader->shaderVtable = DAT_143088570;
    shader->EffectVtable() = DAT_143088588;
    FUN_142805d00(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderNonHDRBlur15* FUN_1427f4820(BSImagespaceShaderNonHDRBlur15* shader)
{
    ConstructShader(shader, "ISNonHDRBlur15", "BSImageSpaceShaderNonHDRBlur15");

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
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427f4820

// @f4 0x1427f4d20
namespace f4m_1427f4d20 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f4d20 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f4d20
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f4d20 vertexConstants; // 0x20
    ShaderNameArray_1427f4d20 pixelConstants;  // 0x38
    ShaderNameArray_1427f4d20 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The non-HDR three-tap blur image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur3@@6B@)
struct BSImagespaceShaderNonHDRBlur3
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

    ShaderBindings_1427f4d20& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f4d20*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143087cf8[];
extern void* DAT_143087d90[];
extern void* DAT_143087da8[];

void FUN_1428c8150(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the non-HDR three-tap blur shader: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderNonHDRBlur3* FUN_1427f4d20(BSImagespaceShaderNonHDRBlur3* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur3");
    shader->primaryVtable = DAT_143087cf8;
    shader->shaderVtable = DAT_143087d90;
    shader->EffectVtable() = DAT_143087da8;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427f4d20& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427f4d20& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur3";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray_1427f4d20& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f4d20

// @f4 0x1427f4f50
namespace f4m_1427f4f50 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f4f50 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f4f50
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f4f50 vertexConstants; // 0x20
    ShaderNameArray_1427f4f50 pixelConstants;  // 0x38
    ShaderNameArray_1427f4f50 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISNonHDRBlur5 image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur5@@6B@)
struct BSImagespaceShaderNonHDRBlur5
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

    ShaderBindings_1427f4f50& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f4f50*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143087e48[];
extern void* DAT_143087ee0[];
extern void* DAT_143087ef8[];

void FUN_1428c8150(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISNonHDRBlur5 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderNonHDRBlur5* FUN_1427f4f50(BSImagespaceShaderNonHDRBlur5* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur5");
    shader->primaryVtable = DAT_143087e48;
    shader->shaderVtable = DAT_143087ee0;
    shader->EffectVtable() = DAT_143087ef8;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427f4f50& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427f4f50& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur5";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray_1427f4f50& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 7;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f4f50
