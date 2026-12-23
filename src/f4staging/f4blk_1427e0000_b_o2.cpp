// src/f4staging/f4blk_1427e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427eb070
namespace f4m_1427eb070 {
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

struct BSImagespaceShaderBrightPassBlurY15_270CS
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

extern void* DAT_14308ab98[];
extern void* DAT_14308ac30[];
extern void* DAT_14308ac48[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlurY15_270CS* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlurY15_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlurY15_270CS* shader, const char* name, const char* typeName)
{
    FUN_1428d9170(shader, name);
    shader->primaryVtable = DAT_14308ab98;
    shader->shaderVtable = DAT_14308ac30;
    shader->EffectVtable() = DAT_14308ac48;
    FUN_142805d00(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBrightPassBlurY15_270CS* FUN_1427eb070(BSImagespaceShaderBrightPassBlurY15_270CS* shader)
{
    ConstructShader(shader, "ISBrightPassBlur13_Y_270_CS", "BSImagespaceShaderBrightPassBlur15_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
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
    shader->Bindings().passFlags = 9;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427eb070

// @f4 0x1427eb620
namespace f4m_1427eb620 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427eb620 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427eb620
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427eb620 vertexConstants; // 0x20
    ShaderNameArray_1427eb620 pixelConstants;  // 0x38
    ShaderNameArray_1427eb620 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur3_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlurY3_270CS@@6B@)
struct BSImagespaceShaderBrightPassBlurY3_270CS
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

    ShaderBindings_1427eb620& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427eb620*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308b418[];
extern void* DAT_14308b4b0[];
extern void* DAT_14308b4c8[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur3_Y_270_CS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlurY3_270CS* FUN_1427eb620(BSImagespaceShaderBrightPassBlurY3_270CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur3_Y_270_CS");
    shader->primaryVtable = DAT_14308b418;
    shader->shaderVtable = DAT_14308b4b0;
    shader->EffectVtable() = DAT_14308b4c8;
    FUN_142805d00(&shader->Passes(), 3);

    ShaderBindings_1427eb620& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427eb620& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur3_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray_1427eb620& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427eb620

// @f4 0x1427eb900
namespace f4m_1427eb900 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427eb900 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427eb900
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427eb900 vertexConstants; // 0x20
    ShaderNameArray_1427eb900 pixelConstants;  // 0x38
    ShaderNameArray_1427eb900 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur5_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlurY5_270CS@@6B@)
struct BSImagespaceShaderBrightPassBlurY5_270CS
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

    ShaderBindings_1427eb900& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427eb900*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308b2a8[];
extern void* DAT_14308b340[];
extern void* DAT_14308b358[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur5_Y_270_CS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlurY5_270CS* FUN_1427eb900(BSImagespaceShaderBrightPassBlurY5_270CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur5_Y_270_CS");
    shader->primaryVtable = DAT_14308b2a8;
    shader->shaderVtable = DAT_14308b340;
    shader->EffectVtable() = DAT_14308b358;
    FUN_142805d00(&shader->Passes(), 3);

    ShaderBindings_1427eb900& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 8;
    ShaderNameArray_1427eb900& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur5_Y_270CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray_1427eb900& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427eb900

// @f4 0x1427ebc60
namespace f4m_1427ebc60 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ebc60 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ebc60
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ebc60 vertexConstants; // 0x20
    ShaderNameArray_1427ebc60 pixelConstants;  // 0x38
    ShaderNameArray_1427ebc60 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur7_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlurY7_270CS@@6B@)
struct BSImagespaceShaderBrightPassBlurY7_270CS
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

    ShaderBindings_1427ebc60& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ebc60*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308b138[];
extern void* DAT_14308b1d0[];
extern void* DAT_14308b1e8[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur7_Y_270_CS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlurY7_270CS* FUN_1427ebc60(BSImagespaceShaderBrightPassBlurY7_270CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur7_Y_270_CS");
    shader->primaryVtable = DAT_14308b138;
    shader->shaderVtable = DAT_14308b1d0;
    shader->EffectVtable() = DAT_14308b1e8;
    FUN_142805d00(&shader->Passes(), 3);

    ShaderBindings_1427ebc60& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 10;
    ShaderNameArray_1427ebc60& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur7_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray_1427ebc60& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ebc60
