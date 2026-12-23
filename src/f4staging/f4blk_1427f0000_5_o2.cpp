// src/f4staging/f4blk_1427f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427f5200
namespace f4m_1427f5200 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f5200 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f5200
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f5200 vertexConstants; // 0x20
    ShaderNameArray_1427f5200 pixelConstants;  // 0x38
    ShaderNameArray_1427f5200 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISNonHDRBlur7 image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur7@@6B@)
struct BSImagespaceShaderNonHDRBlur7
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

    ShaderBindings_1427f5200& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f5200*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143087f98[];
extern void* DAT_143088030[];
extern void* DAT_143088048[];

void FUN_1428c8150(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISNonHDRBlur7 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderNonHDRBlur7* FUN_1427f5200(BSImagespaceShaderNonHDRBlur7* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur7");
    shader->primaryVtable = DAT_143087f98;
    shader->shaderVtable = DAT_143088030;
    shader->EffectVtable() = DAT_143088048;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427f5200& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 8;
    ShaderNameArray_1427f5200& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur7";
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

    ShaderNameArray_1427f5200& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f5200

// @f4 0x1427f5520
namespace f4m_1427f5520 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f5520 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f5520
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f5520 vertexConstants; // 0x20
    ShaderNameArray_1427f5520 pixelConstants;  // 0x38
    ShaderNameArray_1427f5520 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISNonHDRBlur9 image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur9@@6B@)
struct BSImagespaceShaderNonHDRBlur9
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

    ShaderBindings_1427f5520& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f5520*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_1430880e8[];
extern void* DAT_143088180[];
extern void* DAT_143088198[];

void FUN_1428c8150(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISNonHDRBlur9 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderNonHDRBlur9* FUN_1427f5520(BSImagespaceShaderNonHDRBlur9* shader)
{
    FUN_1428c8150(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur9");
    shader->primaryVtable = DAT_1430880e8;
    shader->shaderVtable = DAT_143088180;
    shader->EffectVtable() = DAT_143088198;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427f5520& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 10;
    ShaderNameArray_1427f5520& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur9";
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
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");

    ShaderNameArray_1427f5520& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f5520

// @f4 0x1427f58b0
namespace f4m_1427f58b0 {
// The allocator callback value used by the engine's heap arrays.  src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];
extern const unsigned char DAT_1430908d8[];
extern const unsigned char DAT_143090970[];
extern const unsigned char DAT_143090988[];
extern const char DAT_1430849dc[];  // "Color"
extern const char DAT_143086e30[];  // "TexelSize"
extern const char DAT_143086e44[];  // "Image"
extern const char DAT_143086e60[];  // "VScan"
extern const char DAT_1430909e8[];  // "ISPipboyScreen"
extern const char DAT_1430909f8[];  // "BSImagespaceShaderPipboyScreen"
extern const char DAT_143090a18[];  // "Params0"
extern const char DAT_143090a20[];  // "Params1"
extern const char DAT_143090a28[];  // "Scanlines"

// BSImagespaceShader::BSImagespaceShader  // src: PDB 1.10.155
void FUN_1428c8150(void* shader, const char* programName);
// NiTArray<ImageSpaceTexture*>::SetSize  // src: PDB 1.10.155
void FUN_142805d00(void* array, uint32_t count);
// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
bool FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t allocSize, uint32_t newAllocSize, uint32_t itemSize);
// BSImagespaceShader::Initialize  // src: PDB 1.10.155
void FUN_1428c8fb0(void* shader);

// The engine's dynamic array: allocator (buffer, capacity) then the element count.  src: PDB 1.10.155
template <class T, class Allocator>
class GameArray : public Allocator {
public:
    BSTArrayBase base;

    void SetAllocSize(uint32_t count) {
        FUN_141b10f40(&base, BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, count, sizeof(T));
    }

    void Add(const char* name) {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(const char*));
        if (index != uint32_t(-1)) {
            const char** slot = reinterpret_cast<const char**>(this->data) + index;
            if (slot != nullptr) {
                *slot = name;
            }
        }
    }
};

// The Pip-Boy screen imagespace shader.  src: PDB 1.10.155
class BSImagespaceShaderPipboyScreen {
public:
    BSImagespaceShaderPipboyScreen();  // src: PC_PDB_2019 0x1427f58b0

    const unsigned char* niRefObjectVtable;
    unsigned char niRefObjectTail[8];
    const unsigned char* reloadShaderVtable;
    unsigned char reloadShaderTail[0x100];
    const unsigned char* imageSpaceEffectVtable;
    unsigned char imageSpaceEffectTail[0x38];
    unsigned char textures[0x70];
    const char* techniqueName;
    const char* fxFilename;
    uint32_t version;
    unsigned char minTempRegisters;
    unsigned char versionTail[0x1b];
    GameArray<const char*, BSTArrayHeapAllocator> pixelConstantNames;
    GameArray<const char*, BSTArrayHeapAllocator> textureNames;
    unsigned char tail[0x18];
};

BSImagespaceShaderPipboyScreen::BSImagespaceShaderPipboyScreen() {
    const char* programName = DAT_1430909e8;
    FUN_1428c8150(this, programName);

    niRefObjectVtable = DAT_1430908d8;
    reloadShaderVtable = DAT_143090970;
    imageSpaceEffectVtable = DAT_143090988;
    FUN_142805d00(textures, 4);

    uint32_t size = pixelConstantNames.base.size;
    fxFilename = programName;
    GameArray<const char*, BSTArrayHeapAllocator>* array = &pixelConstantNames;
    techniqueName = DAT_1430909f8;
    uint32_t capacity = pixelConstantNames.capacity;
    uint32_t newCapacity = size + 4;
    if (capacity > newCapacity) {
        newCapacity = capacity;
    }
    array->SetAllocSize(newCapacity);

    array->Add(DAT_143086e30);
    array->Add(DAT_143090a18);
    array->Add(DAT_143090a20);
    array->Add(DAT_1430849dc);

    array = &textureNames;
    array->Add(DAT_143086e44);
    array->Add(DAT_143090a28);
    array->Add(DAT_143086e60);

    minTempRegisters = 13;
    version = 2;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f58b0

// @f4 0x1427f5cf0
namespace f4m_1427f5cf0 {
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_143086e3c[];
extern unsigned char DAT_143086e44[];
extern unsigned char DAT_14308f698[];
extern unsigned char DAT_14308f6c8[];
extern unsigned char DAT_14308f848[];
extern unsigned char DAT_14308f8e0[];
extern unsigned char DAT_14308f8f8[];
extern unsigned char DAT_14308f958[];
extern unsigned char DAT_14308f970[];
int FUN_141b10d80(__int64, __int64, int, int);
void FUN_141b10f40(__int64, __int64, int, int, int);
void FUN_142805d00(__int64, int);
void FUN_1428c8150(__int64, __int64);
void FUN_1428c8fb0(__int64);

__int64 FUN_1427f5cf0(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr5;
    FUN_1428c8150(obj, (__int64)DAT_14308f958);
    __int64 value = obj + 344;
    *(__int64*)obj = (__int64)DAT_14308f848;
    *(__int64*)((char*)obj + 0x10) = (__int64)DAT_14308f8e0;
    *(__int64*)((char*)obj + 0x118) = (__int64)DAT_14308f8f8;
    FUN_142805d00(value, 2);
    unsigned int value2 = *(int*)((char*)obj + 0x208);
    __int64 ptr = obj + 504;
    unsigned int value3 = value2 + 2;
    *(__int64*)((char*)obj + 0x1c8) = (__int64)DAT_14308f970;
    *(__int64*)((char*)obj + 0x1d0) = (__int64)DAT_14308f698;
    unsigned int value4 = *(int*)((char*)obj + 0x200);
    unsigned int value5 = *(int*)((char*)ptr + 8);
    __int64 value6 = (__int64)&locals;
    __int64 value7 = ptr + 16;
    unsigned int value8 = value4 > value3 ? value4 : value3;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    FUN_141b10f40(value7, value6, value5, value8, 8);
    unsigned int value9 = *(int*)((char*)ptr + 8);
    __int64 value10 = (__int64)&locals;
    __int64 value11 = ptr + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    unsigned int value12 = FUN_141b10d80(value11, value10, value9, 8);
    if (value12 != -1) {
        ptr2 = *(__int64*)ptr + ((__int64)value12 << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = (__int64)DAT_143086e3c;
        }
    }
    unsigned int value13 = *(int*)((char*)ptr + 8);
    __int64 value14 = (__int64)&locals;
    __int64 value15 = ptr + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    unsigned int value16 = FUN_141b10d80(value15, value14, value13, 8);
    if (value16 != -1) {
        ptr3 = *(__int64*)ptr + ((__int64)value16 << 3);
        if (ptr3 != 0) {
            *(__int64*)ptr3 = (__int64)DAT_14308f6c8;
        }
    }
    __int64 ptr4 = obj + 528;
    __int64 value17 = (__int64)&locals;
    unsigned int value18 = *(int*)((char*)ptr4 + 8);
    __int64 value19 = ptr4 + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr4;
    unsigned int value20 = FUN_141b10d80(value19, value17, value18, 8);
    if (value20 != -1) {
        ptr5 = *(__int64*)ptr4 + ((__int64)value20 << 3);
        if (ptr5 != 0) {
            *(__int64*)ptr5 = (__int64)DAT_143086e44;
        }
    }
    FUN_1428c8fb0(obj);
    return obj;
}
}   // namespace f4m_1427f5cf0

// @f4 0x1427f5ea0
namespace f4m_1427f5ea0 {
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_143086e3c[];
extern unsigned char DAT_143086e44[];
extern unsigned char DAT_14308f698[];
extern unsigned char DAT_14308f6c8[];
extern unsigned char DAT_14308f6e8[];
extern unsigned char DAT_14308f780[];
extern unsigned char DAT_14308f798[];
extern unsigned char DAT_14308f7f8[];
extern unsigned char DAT_14308f810[];
int FUN_141b10d80(__int64, __int64, int, int);
void FUN_141b10f40(__int64, __int64, int, int, int);
void FUN_142805d00(__int64, int);
void FUN_1428c8150(__int64, __int64);
void FUN_1428c8fb0(__int64);

__int64 FUN_1427f5ea0(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr5;
    FUN_1428c8150(obj, (__int64)DAT_14308f7f8);
    __int64 value = obj + 344;
    *(__int64*)obj = (__int64)DAT_14308f6e8;
    *(__int64*)((char*)obj + 0x10) = (__int64)DAT_14308f780;
    *(__int64*)((char*)obj + 0x118) = (__int64)DAT_14308f798;
    FUN_142805d00(value, 2);
    unsigned int value2 = *(int*)((char*)obj + 0x208);
    __int64 ptr = obj + 504;
    unsigned int value3 = value2 + 2;
    *(__int64*)((char*)obj + 0x1c8) = (__int64)DAT_14308f810;
    *(__int64*)((char*)obj + 0x1d0) = (__int64)DAT_14308f698;
    unsigned int value4 = *(int*)((char*)obj + 0x200);
    unsigned int value5 = *(int*)((char*)ptr + 8);
    __int64 value6 = (__int64)&locals;
    __int64 value7 = ptr + 16;
    unsigned int value8 = value4 > value3 ? value4 : value3;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    FUN_141b10f40(value7, value6, value5, value8, 8);
    unsigned int value9 = *(int*)((char*)ptr + 8);
    __int64 value10 = (__int64)&locals;
    __int64 value11 = ptr + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    unsigned int value12 = FUN_141b10d80(value11, value10, value9, 8);
    if (value12 != -1) {
        ptr2 = *(__int64*)ptr + ((__int64)value12 << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = (__int64)DAT_143086e3c;
        }
    }
    unsigned int value13 = *(int*)((char*)ptr + 8);
    __int64 value14 = (__int64)&locals;
    __int64 value15 = ptr + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    unsigned int value16 = FUN_141b10d80(value15, value14, value13, 8);
    if (value16 != -1) {
        ptr3 = *(__int64*)ptr + ((__int64)value16 << 3);
        if (ptr3 != 0) {
            *(__int64*)ptr3 = (__int64)DAT_14308f6c8;
        }
    }
    __int64 ptr4 = obj + 528;
    __int64 value17 = (__int64)&locals;
    unsigned int value18 = *(int*)((char*)ptr4 + 8);
    __int64 value19 = ptr4 + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr4;
    unsigned int value20 = FUN_141b10d80(value19, value17, value18, 8);
    if (value20 != -1) {
        ptr5 = *(__int64*)ptr4 + ((__int64)value20 << 3);
        if (ptr5 != 0) {
            *(__int64*)ptr5 = (__int64)DAT_143086e44;
        }
    }
    FUN_1428c8fb0(obj);
    return obj;
}
}   // namespace f4m_1427f5ea0
