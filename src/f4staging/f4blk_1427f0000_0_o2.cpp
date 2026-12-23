// src/f4staging/f4blk_1427f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427f0420
namespace f4m_1427f0420 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f0420 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f0420
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f0420 vertexConstants; // 0x20
    ShaderNameArray_1427f0420 pixelConstants;  // 0x38
    ShaderNameArray_1427f0420 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample16LumCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample16LumCS@@6B@)
struct BSImagespaceShaderHDRDownSample16LumCS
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

    ShaderBindings_1427f0420& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f0420*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308e9d8[];
extern void* DAT_14308ea70[];
extern void* DAT_14308ea88[];

void FUN_1428d9170(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample16LumCS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample16LumCS* FUN_1427f0420(BSImagespaceShaderHDRDownSample16LumCS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample16LumCS");
    shader->primaryVtable = DAT_14308e9d8;
    shader->shaderVtable = DAT_14308ea70;
    shader->EffectVtable() = DAT_14308ea88;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427f0420& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427f0420& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample16LumCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray_1427f0420& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f0420

// @f4 0x1427f0610
namespace f4m_1427f0610 {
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

struct BSImagespaceShaderHDRDownSample16LumClamp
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

extern void* DAT_14308df98[];
extern void* DAT_14308e030[];
extern void* DAT_14308e048[];

void FUN_1428c8150(BSImagespaceShaderHDRDownSample16LumClamp* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderHDRDownSample16LumClamp* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16LumClamp* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_14308df98;
    shader->shaderVtable = DAT_14308e030;
    shader->EffectVtable() = DAT_14308e048;
    FUN_142805d00(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16LumClamp* FUN_1427f0610(BSImagespaceShaderHDRDownSample16LumClamp* shader)
{
    ConstructShader(shader, "ISHDRDownSample16LumClamp", "BSImagespaceShaderHDRDownSample16LumClamp");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("Param");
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
    constants.Append("BlurOffsets[15]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 2;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427f0610

// @f4 0x1427f0b80
namespace f4m_1427f0b80 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f0b80 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f0b80
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f0b80 vertexConstants; // 0x20
    ShaderNameArray_1427f0b80 pixelConstants;  // 0x38
    ShaderNameArray_1427f0b80 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample2LightAdaptCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample2LightAdaptCS@@6B@)
struct BSImagespaceShaderHDRDownSample2LightAdaptCS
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

    ShaderBindings_1427f0b80& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f0b80*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308eca8[];
extern void* DAT_14308ed40[];
extern void* DAT_14308ed58[];

void FUN_1428d9170(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample2LightAdaptCS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample2LightAdaptCS* FUN_1427f0b80(BSImagespaceShaderHDRDownSample2LightAdaptCS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample2LightAdaptCS");
    shader->primaryVtable = DAT_14308eca8;
    shader->shaderVtable = DAT_14308ed40;
    shader->EffectVtable() = DAT_14308ed58;
    FUN_142805d00(&shader->Passes(), 3);

    ShaderBindings_1427f0b80& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427f0b80& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample2LightAdaptCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("TimingData");
    constants.Append("Param");
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray_1427f0b80& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Adapt");

    bindings.inputCount = 3;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f0b80

// @f4 0x1427f0df0
namespace f4m_1427f0df0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f0df0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f0df0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f0df0 vertexConstants; // 0x20
    ShaderNameArray_1427f0df0 pixelConstants;  // 0x38
    ShaderNameArray_1427f0df0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4 image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4@@6B@)
struct BSImagespaceShaderHDRDownSample4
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

    ShaderBindings_1427f0df0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f0df0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308d858[];
extern void* DAT_14308d8f0[];
extern void* DAT_14308d908[];

void FUN_1428c8150(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4* FUN_1427f0df0(BSImagespaceShaderHDRDownSample4* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4");
    shader->primaryVtable = DAT_14308d858;
    shader->shaderVtable = DAT_14308d8f0;
    shader->EffectVtable() = DAT_14308d908;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427f0df0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427f0df0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray_1427f0df0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    bindings.passFlags = 47;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f0df0
