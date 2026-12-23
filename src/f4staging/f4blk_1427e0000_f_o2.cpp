// src/f4staging/f4blk_1427e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427ef190
namespace f4m_1427ef190 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ef190 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ef190
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ef190 vertexConstants; // 0x20
    ShaderNameArray_1427ef190 pixelConstants;  // 0x38
    ShaderNameArray_1427ef190 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur15_480CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRBlurX15_480CS@@6B@)
struct BSImagespaceShaderHDRBlurX15_480CS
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

    ShaderBindings_1427ef190& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ef190*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143089168[];
extern void* DAT_143089200[];
extern void* DAT_143089218[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur15_480CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRBlurX15_480CS* FUN_1427ef190(BSImagespaceShaderHDRBlurX15_480CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur15_480CS");
    shader->primaryVtable = DAT_143089168;
    shader->shaderVtable = DAT_143089200;
    shader->EffectVtable() = DAT_143089218;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427ef190& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 2;
    ShaderNameArray_1427ef190& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur15_480CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray_1427ef190& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ef190

// @f4 0x1427ef350
namespace f4m_1427ef350 {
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

struct BSImagespaceShaderHDRDownSample16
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

extern void* DAT_14308dcb8[];
extern void* DAT_14308dd50[];
extern void* DAT_14308dd68[];

void FUN_1428c8150(BSImagespaceShaderHDRDownSample16* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderHDRDownSample16* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_14308dcb8;
    shader->shaderVtable = DAT_14308dd50;
    shader->EffectVtable() = DAT_14308dd68;
    FUN_142805d00(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16* FUN_1427ef350(BSImagespaceShaderHDRDownSample16* shader)
{
    ConstructShader(shader, "ISHDRDownSample16", "BSImagespaceShaderHDRDownSample16");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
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
}   // namespace f4m_1427ef350

// @f4 0x1427ef8c0
namespace f4m_1427ef8c0 {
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

struct BSImagespaceShaderHDRDownSample16LightAdapt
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

extern void* DAT_14308e298[];
extern void* DAT_14308e330[];
extern void* DAT_14308e348[];

void FUN_1428c8150(BSImagespaceShaderHDRDownSample16LightAdapt* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderHDRDownSample16LightAdapt* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16LightAdapt* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_14308e298;
    shader->shaderVtable = DAT_14308e330;
    shader->EffectVtable() = DAT_14308e348;
    FUN_142805d00(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16LightAdapt* FUN_1427ef8c0(BSImagespaceShaderHDRDownSample16LightAdapt* shader)
{
    ConstructShader(shader, "ISHDRDownSample16LightAdapt", "BSImagespaceShaderHDRDownSample16LightAdapt");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 19;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("TimingData");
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
    textures.Append("Adapt");

    shader->Bindings().inputCount = 3;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427ef8c0

// @f4 0x1427efeb0
namespace f4m_1427efeb0 {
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

struct BSImagespaceShaderHDRDownSample16Lum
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

extern void* DAT_14308d9e8[];
extern void* DAT_14308da80[];
extern void* DAT_14308da98[];

void FUN_1428c8150(BSImagespaceShaderHDRDownSample16Lum* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderHDRDownSample16Lum* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16Lum* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_14308d9e8;
    shader->shaderVtable = DAT_14308da80;
    shader->EffectVtable() = DAT_14308da98;
    FUN_142805d00(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16Lum* FUN_1427efeb0(BSImagespaceShaderHDRDownSample16Lum* shader)
{
    ConstructShader(shader, "ISHDRDownSample16Lum", "BSImagespaceShaderHDRDownSample16Lum");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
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
}   // namespace f4m_1427efeb0
