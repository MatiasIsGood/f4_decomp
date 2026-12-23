// src/f4staging/f4blk_1428c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1428cf010
namespace f4m_1428cf010 {
// src: PC_PDB_2019 0x1428cf010

namespace BSGraphics
{
    // How the renderer samples a texture bound to an effect input slot.
    enum TextureFilterMode : int
    {
        TF_Nearest = 0,
        TF_Linear = 1
    };
}

class ImageSpaceEffectParam;
class ImageSpaceTexture;
class MemoryManager;

// The allocator singleton and the state its pools publish, at their fixed addresses: the initialisation buffer it
// writes to starts at the singleton's own address.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// The engine's allocator.  src: PC_PDB_2019 (callee names)
class MemoryManager
{
public:
    // A block of uninitialised memory; the first request brings the pools up.
    void* AllocateObject(unsigned __int64 auiSize)
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        }
        return Allocate(auiSize, 0, false);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitState);
};

// A growable array of pointers that also tracks how far it has been filled in.
template <class T>
class NiTPrimitiveArray
{
public:
    void* m_pVtbl;                    // +0x00
    T* m_pBase;                       // +0x08
    unsigned short m_usMaxSize;       // +0x10
    unsigned short m_usSize;          // +0x12
    unsigned short m_usESize;         // +0x14
    unsigned short m_usGrowBy;        // +0x16
};

// An image-space effect: the inputs it reads and the textures it binds.
class ImageSpaceEffect
{
public:
    // One input slot pair: the shader input and the filter mode it is sampled with.
    struct EffectInput
    {
        int iInput1;                                  // +0x00
        BSGraphics::TextureFilterMode eFilterMode1;   // +0x04
        int iInput2;                                  // +0x08
        BSGraphics::TextureFilterMode eFilterMode2;   // +0x0c
        int iInput3;                                  // +0x10
        BSGraphics::TextureFilterMode eFilterMode3;   // +0x14
        int iInput4;                                  // +0x18
        BSGraphics::TextureFilterMode eFilterMode4;   // +0x1c
    };

    virtual void Update();   // the class is polymorphic

    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4,
                         BSGraphics::TextureFilterMode aiFilterMode1, BSGraphics::TextureFilterMode aiFilterMode2,
                         BSGraphics::TextureFilterMode aiFilterMode3, BSGraphics::TextureFilterMode aiFilterMode4);

    bool bIsActive;                                              // +0x08
    bool bParamsChanged;                                         // +0x09
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;            // +0x10
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;  // +0x28
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;             // +0x40
    NiTPrimitiveArray<ImageSpaceTexture*> pVSTextures;           // +0x58
    NiTPrimitiveArray<EffectInput*> pEffectInputs;               // +0x70
    NiTPrimitiveArray<int*> pEffectOutput;                       // +0x88
    bool bIsComputeShader;                                       // +0xa0
    unsigned int iNbOutput;                                      // +0xa4
    bool bUseDynamicResolution;                                  // +0xa8
};

// Points the effect's input slot aiEffectIndex at a new pair of inputs and filter modes.
void ImageSpaceEffect::SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4,
                                       BSGraphics::TextureFilterMode aiFilterMode1, BSGraphics::TextureFilterMode aiFilterMode2,
                                       BSGraphics::TextureFilterMode aiFilterMode3, BSGraphics::TextureFilterMode aiFilterMode4)
{
    EffectInput* pInput = (EffectInput*)DAT_1438cc980.AllocateObject(sizeof(EffectInput));

    pInput->iInput1 = aiInput1;
    pInput->eFilterMode1 = aiFilterMode1;
    pInput->iInput2 = aiInput2;
    pInput->eFilterMode2 = aiFilterMode2;
    pInput->iInput3 = aiInput3;
    pInput->eFilterMode3 = aiFilterMode3;
    pInput->iInput4 = aiInput4;
    pInput->eFilterMode4 = aiFilterMode4;

    const unsigned int uiIndex = (unsigned int)aiEffectIndex;

    // A slot past the filled part extends it; a slot that was empty counts as newly used.
    if (uiIndex >= (unsigned int)pEffectInputs.m_usSize)
    {
        pEffectInputs.m_usSize = (unsigned short)(uiIndex + 1);
        ++pEffectInputs.m_usESize;
    }
    else if (pEffectInputs.m_pBase[uiIndex] == 0)
    {
        ++pEffectInputs.m_usESize;
    }

    pEffectInputs.m_pBase[uiIndex] = pInput;
}
}   // namespace f4m_1428cf010

// @f4 0x1428cf0e0
namespace f4m_1428cf0e0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(void* mgr, void* fence);
void* FUN_141b0efd0(void* mgr, unsigned int size, void* arg, bool zero);

// ImageSpaceEffect::EffectInput  // src: PDB 1.10.155
struct EffectInput
{
    int iTexIndex;   // +0
    int iFilterMode; // +4
};

// NiTArray<EffectInput*> layout  // src: PDB 1.10.155
struct EffectInputArray
{
    void* vftable;              // +0
    EffectInput** m_pBase;      // +8
    unsigned short m_usMaxSize; // +0x10
    unsigned short m_usSize;    // +0x12
    unsigned short m_usESize;   // +0x14
    unsigned short m_usGrowBy;  // +0x16
};

// ImageSpaceEffect  // src: PDB 1.10.155
struct ImageSpaceEffect
{
    void* vftable;                     // +0
    bool bIsActive;                    // +8
    bool bParamsChanged;               // +9
    char pad0[6];                      // +0xA
    EffectInputArray pEffectList;      // +0x10
    EffectInputArray pEffectParamList; // +0x28
    EffectInputArray pTextures;        // +0x40
    EffectInputArray pVSTextures;      // +0x58
    EffectInputArray pEffectInputs;    // +0x70
};

// ImageSpaceEffect::SetEffectInputs  // src: PDB 1.10.155
void FUN_1428cf0e0(ImageSpaceEffect* effect, unsigned int aiEffectIndex,
                   int aiInput1, int aiInput2, int aiInput3, int aiInput4, int aiInput5,
                   int aiFilterMode1, int aiFilterMode2, int aiFilterMode3,
                   int aiFilterMode4, int aiFilterMode5)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    EffectInput* inputs = (EffectInput*)FUN_141b0efd0(&DAT_1438cc980, 0x28, nullptr, false);
    inputs[0].iFilterMode = aiFilterMode1;
    inputs[1].iFilterMode = aiFilterMode2;
    inputs[0].iTexIndex = aiInput1;
    inputs[2].iTexIndex = aiInput3;
    inputs[1].iTexIndex = aiInput2;
    inputs[2].iFilterMode = aiFilterMode3;
    inputs[3].iTexIndex = aiInput4;
    inputs[3].iFilterMode = aiFilterMode4;
    inputs[4].iTexIndex = aiInput5;
    inputs[4].iFilterMode = aiFilterMode5;

    if (aiEffectIndex >= effect->pEffectInputs.m_usSize)
    {
        effect->pEffectInputs.m_usSize = static_cast<unsigned short>(aiEffectIndex + 1);
        ++effect->pEffectInputs.m_usESize;
    }
    else if (effect->pEffectInputs.m_pBase[aiEffectIndex] == nullptr)
    {
        ++effect->pEffectInputs.m_usESize;
    }
    effect->pEffectInputs.m_pBase[aiEffectIndex] = inputs;
}
}   // namespace f4m_1428cf0e0

// @f4 0x1428cf1d0
namespace f4m_1428cf1d0 {
// src: PC_PDB_2019 0x1428cf1d0

namespace BSGraphics
{
    enum TextureFilterMode
    {
        TF_None,
        TF_Point,
        TF_Linear,
        TF_Anisotropic
    };
}

class ImageSpaceEffectParam;
class ImageSpaceTexture;

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAlignUp);

protected:
    static void UpdateInitState(char* apBase, unsigned int* apuiFence);

    friend class ImageSpaceEffect;
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// A Gamebryo primitive array: a value array with a 16-bit size.
template <class T>
struct NiTPrimitiveArray
{
    void* m_pVTable;        // 0x00
    T* m_pBase;             // 0x08
    uint16_t m_usMaxSize;   // 0x10
    uint16_t m_usSize;      // 0x12
    uint16_t m_usESize;     // 0x14
    uint16_t m_usGrowBy;    // 0x16
};

class ImageSpaceEffect
{
public:
    // One texture input of an image space effect: a texture index and the filter mode it is sampled with.
    struct EffectInput
    {
        int iInput1;
        BSGraphics::TextureFilterMode eFilterMode1;
        int iInput2;
        BSGraphics::TextureFilterMode eFilterMode2;
        int iInput3;
        BSGraphics::TextureFilterMode eFilterMode3;
        int iInput4;
        BSGraphics::TextureFilterMode eFilterMode4;
        int iInput5;
        BSGraphics::TextureFilterMode eFilterMode5;
        int iInput6;
        BSGraphics::TextureFilterMode eFilterMode6;
    };

    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4, int aiInput5,
                         int aiInput6, BSGraphics::TextureFilterMode aiFilterMode1,
                         BSGraphics::TextureFilterMode aiFilterMode2, BSGraphics::TextureFilterMode aiFilterMode3,
                         BSGraphics::TextureFilterMode aiFilterMode4, BSGraphics::TextureFilterMode aiFilterMode5,
                         BSGraphics::TextureFilterMode aiFilterMode6);

    void* m_pVTable;                                                     // 0x00
    bool m_bIsActive;                                                    // 0x08
    bool m_bParamsChanged;                                               // 0x09
    NiTPrimitiveArray<ImageSpaceEffect*> m_EffectList;                   // 0x10
    NiTPrimitiveArray<ImageSpaceEffectParam*> m_EffectParamList;         // 0x28
    NiTPrimitiveArray<ImageSpaceTexture*> m_Textures;                    // 0x40
    NiTPrimitiveArray<ImageSpaceTexture*> m_VSTextures;                  // 0x58
    NiTPrimitiveArray<EffectInput*> m_EffectInputs;                      // 0x70
};

void ImageSpaceEffect::SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4,
                                       int aiInput5, int aiInput6, BSGraphics::TextureFilterMode aiFilterMode1,
                                       BSGraphics::TextureFilterMode aiFilterMode2,
                                       BSGraphics::TextureFilterMode aiFilterMode3,
                                       BSGraphics::TextureFilterMode aiFilterMode4,
                                       BSGraphics::TextureFilterMode aiFilterMode5,
                                       BSGraphics::TextureFilterMode aiFilterMode6)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);

    EffectInput* pInput = (EffectInput*)DAT_1438cc980.Allocate(sizeof(EffectInput), 0, false);

    pInput->iInput1 = aiInput1;
    pInput->eFilterMode1 = aiFilterMode1;
    pInput->iInput2 = aiInput2;
    pInput->eFilterMode2 = aiFilterMode2;
    pInput->iInput3 = aiInput3;
    pInput->eFilterMode3 = aiFilterMode3;
    pInput->iInput4 = aiInput4;
    pInput->eFilterMode4 = aiFilterMode4;
    pInput->iInput5 = aiInput5;
    pInput->eFilterMode5 = aiFilterMode5;
    pInput->iInput6 = aiInput6;
    pInput->eFilterMode6 = aiFilterMode6;

    unsigned int uiIndex = (unsigned int)aiEffectIndex;

    if (uiIndex >= (unsigned int)m_EffectInputs.m_usSize)
    {
        m_EffectInputs.m_usSize = (uint16_t)(uiIndex + 1);
        ++m_EffectInputs.m_usESize;
    }
    else if (m_EffectInputs.m_pBase[uiIndex] == nullptr)
    {
        ++m_EffectInputs.m_usESize;
    }

    m_EffectInputs.m_pBase[uiIndex] = pInput;
}
}   // namespace f4m_1428cf1d0

// @f4 0x1428cf2d0
namespace f4m_1428cf2d0 {
struct SlotTable_1428cf2d0 {
    uint8_t unk00[0x48];
    void** slots;        
    uint16_t unk50;
    uint16_t highWater;  
    uint16_t count;      
};

void FUN_1428cdab0(void* object, uint32_t index);

void FUN_1428cf2d0(SlotTable_1428cf2d0* table, uint32_t index, void* object, uint32_t arg)
{
    uint16_t highWater = table->highWater;
    if (index >= highWater) {
        table->highWater = (uint16_t)(index + 1);
        if (object != 0)
            ++table->count;
    } else {
        void** slot = &table->slots[index];
        if (object != 0) {
            if (*slot == 0)
                ++table->count;
        } else {
            if (*slot != 0)
                table->count += 0xffff;
        }
    }

    table->slots[index] = object;

    if (object != 0)
        FUN_1428cdab0(object, arg);
}
}   // namespace f4m_1428cf2d0

// @f4 0x1428cf340
namespace f4m_1428cf340 {
struct IndexedEntry;
void FUN_1428cdab0(IndexedEntry* entry, uint32_t ownerIndex);

struct EntryTable
{
    std::aligned_storage<0x60, 8>::type ownerState;
    IndexedEntry** entries;
    uint16_t capacity;
    uint16_t extent;
    uint16_t occupiedCount;

    void FUN_1428cf340(uint32_t slot, IndexedEntry* entry, uint32_t ownerIndex);
};

void EntryTable::FUN_1428cf340(uint32_t slot, IndexedEntry* entry, uint32_t ownerIndex)
{
    if (slot >= extent)
    {
        extent = static_cast<uint16_t>(slot + 1);
        if (entry)
        {
            ++occupiedCount;
        }
    }
    else if (entry)
    {
        if (!entries[slot])
        {
            ++occupiedCount;
        }
    }
    else if (entries[slot])
    {
        occupiedCount += static_cast<uint16_t>(-1);
    }

    entries[slot] = entry;
    if (entry)
    {
        return FUN_1428cdab0(entry, ownerIndex);
    }
}
}   // namespace f4m_1428cf340

// @f4 0x1428cf3b0
namespace f4m_1428cf3b0 {
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceTexture;
class ImageSpaceManager;
void FUN_1428cdab0(ImageSpaceTexture*, int);

template<class T> struct NiTPrimitiveArray {
    void* vtable;
    T* data;
    unsigned short capacity, end, count, growBy;
    void SetAt(unsigned i, T value) {
        if (i >= end) {
            end = static_cast<unsigned short>(i + 1);
            if (value)
                ++count;
        } else if (value) {
            if (!data[i])
                ++count;
        } else if (data[i]) {
            --count;
        }
        data[i] = value;
    }
};
class ImageSpaceEffect {
public:
    struct EffectInput { int index, mode; };
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    struct EffectDesc;
    virtual void Dispatch(ImageSpaceEffectParam*, bool, unsigned, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam*);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(unsigned);
    virtual bool IsActive();
    virtual bool UpdateParams(ImageSpaceEffectParam*);
    virtual bool SetRenderStates(ImageSpaceEffectParam*);
    virtual bool RestoreRenderStates(ImageSpaceEffectParam*);

    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures, pVSTextures;
    NiTPrimitiveArray<EffectInput*> pEffectInputs;
    NiTPrimitiveArray<int*> pEffectOutput;
    bool bIsComputeShader;
    unsigned iNbOutput;
    bool bUseDynamicResolution;
};
class ImageSpaceEffectOption : public ImageSpaceEffect {
    NiTPrimitiveArray<bool> pEffectOn;
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428cf3b0
void ImageSpaceEffectOption::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    BorrowTextures(apParam);
    for (unsigned i = 0; i < pEffectList.end; ++i) {
        if (!pEffectOn.data[i])
            continue;
        ImageSpaceEffect* effect = pEffectList.data[i];
        EffectInput* inputs = pEffectInputs.data[i];
        int* outputs = pEffectOutput.data[i];
        unsigned outputCount = effect->iNbOutput;
        int capacity = effect->pTextures.capacity;
        for (int j = outputCount; j < capacity; ++j) {
            EffectInput& input = inputs[j - outputCount];
            if (input.index >= 0) {
                int mode = input.mode;
                ImageSpaceTexture* texture = pTextures.data[static_cast<unsigned>(input.index)];
                effect->pTextures.SetAt(j, texture);
                if (texture)
                    FUN_1428cdab0(texture, mode);
            }
        }
        for (unsigned j = 0; j < outputCount; ++j) {
            ImageSpaceTexture* texture = pTextures.data[static_cast<unsigned>(outputs[j])];
            effect->pTextures.SetAt(j, texture);
            if (texture)
                FUN_1428cdab0(texture, 0);
        }
        UpdateParams(apParam);
        ImageSpaceEffectParam* pass = pEffectParamList.data[i];
        SetRenderStates(pass);
        pEffectList.data[i]->Render(apGeometry, pass);
        RestoreRenderStates(pass);
    }
    ReturnTextures();
}
}   // namespace f4m_1428cf3b0

// @f4 0x1428cf600
namespace f4m_1428cf600 {
// NiTArray<int*, NiTMallocInterface<int*>> (Gamebryo array of 8-byte int* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_int {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<int*, NiTMallocInterface<int*>> (src: RTTI)
extern const void* const DAT_14309dd78[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<int*, NiTMallocInterface<int*>>(maxSize, growBy)
NiTArray_int* ConstructNiTArray_int(NiTArray_int* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd78;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1428cf600

// @f4 0x1428cf650
namespace f4m_1428cf650 {
// NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> (Gamebryo array of 8-byte ImageSpaceEffect::EffectInput* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_ImageSpaceEffectEffectInput {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> (src: RTTI)
extern const void* const DAT_14309dd58[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>>(maxSize, growBy)
NiTArray_ImageSpaceEffectEffectInput* ConstructNiTArray_ImageSpaceEffectEffectInput(NiTArray_ImageSpaceEffectEffectInput* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd58;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1428cf650

// @f4 0x1428cf6a0
namespace f4m_1428cf6a0 {
// NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> (Gamebryo array of 8-byte ImageSpaceEffectParam* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_ImageSpaceEffectParam {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> (src: RTTI)
extern const void* const DAT_14309dd18[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>>(maxSize, growBy)
NiTArray_ImageSpaceEffectParam* ConstructNiTArray_ImageSpaceEffectParam(NiTArray_ImageSpaceEffectParam* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd18;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1428cf6a0

// @f4 0x1428cf6f0
namespace f4m_1428cf6f0 {
// NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> (Gamebryo array of 8-byte ImageSpaceTexture* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_ImageSpaceTexture {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> (src: RTTI)
extern const void* const DAT_14309dd38[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>>(maxSize, growBy)
NiTArray_ImageSpaceTexture* ConstructNiTArray_ImageSpaceTexture(NiTArray_ImageSpaceTexture* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd38;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1428cf6f0

// @f4 0x1428cf740
namespace f4m_1428cf740 {
// NiTPrimitiveArray<int*>, a NiTArray<int*, NiTMallocInterface<int*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_int {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<int*, NiTMallocInterface<int*>> base and of NiTPrimitiveArray<int*> (src: RTTI)
extern const void* const DAT_14309dd78[];
extern const void* const DAT_14309dd88[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<int*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_int* ConstructNiTPrimitiveArray_int(NiTPrimitiveArray_int* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd78;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_14309dd88;
    return array;
}
}   // namespace f4m_1428cf740

// @f4 0x1428cf7a0
namespace f4m_1428cf7a0 {
// NiTPrimitiveArray<ImageSpaceEffect::EffectInput*>, a NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_ImageSpaceEffectEffectInput {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<ImageSpaceEffect::EffectInput*, NiTMallocInterface<ImageSpaceEffect::EffectInput*>> base and of NiTPrimitiveArray<ImageSpaceEffect::EffectInput*> (src: RTTI)
extern const void* const DAT_14309dd58[];
extern const void* const DAT_14309dd68[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<ImageSpaceEffect::EffectInput*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_ImageSpaceEffectEffectInput* ConstructNiTPrimitiveArray_ImageSpaceEffectEffectInput(NiTPrimitiveArray_ImageSpaceEffectEffectInput* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd58;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_14309dd68;
    return array;
}
}   // namespace f4m_1428cf7a0

// @f4 0x1428cf800
namespace f4m_1428cf800 {
// NiTPrimitiveArray<ImageSpaceEffectParam*>, a NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_ImageSpaceEffectParam {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>> base and of NiTPrimitiveArray<ImageSpaceEffectParam*> (src: RTTI)
extern const void* const DAT_14309dd18[];
extern const void* const DAT_14309dd28[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<ImageSpaceEffectParam*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_ImageSpaceEffectParam* ConstructNiTPrimitiveArray_ImageSpaceEffectParam(NiTPrimitiveArray_ImageSpaceEffectParam* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd18;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_14309dd28;
    return array;
}
}   // namespace f4m_1428cf800

// @f4 0x1428cf860
namespace f4m_1428cf860 {
// NiTPrimitiveArray<ImageSpaceTexture*>, a NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_ImageSpaceTexture {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*>> base and of NiTPrimitiveArray<ImageSpaceTexture*> (src: RTTI)
extern const void* const DAT_14309dd38[];
extern const void* const DAT_14309dd48[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<ImageSpaceTexture*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_ImageSpaceTexture* ConstructNiTPrimitiveArray_ImageSpaceTexture(NiTPrimitiveArray_ImageSpaceTexture* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_14309dd38;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_14309dd48;
    return array;
}
}   // namespace f4m_1428cf860

// @f4 0x1428cf9c0
namespace f4m_1428cf9c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14309dd78[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1428cf9c0(void** self, uint32_t flags) {
    self[0] = DAT_14309dd78;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428cf9c0

// @f4 0x1428cfa30
namespace f4m_1428cfa30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14309dd58[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1428cfa30(void** self, uint32_t flags) {
    self[0] = DAT_14309dd58;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428cfa30

// @f4 0x1428cfaa0
namespace f4m_1428cfaa0 {
// The engine heap: its manager object and the state word of its one-time setup.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
// The vtable of NiTArray<ImageSpaceEffectParam*, NiTMallocInterface<ImageSpaceEffectParam*>>.
extern void* DAT_14309dd18[];

void FUN_141b0f450(void* manager, uint32_t* state);
void* FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_141b3d920(void* memory);

// The parameter array: its vtable and the block it owns.
class NiTArray_ImageSpaceEffectParam {
public:
    void** vftable;
    void* base;
};

// src: RTTI (?$NiTArray@PEAVImageSpaceEffectParam@@V?$NiTMallocInterface@PEAVImageSpaceEffectParam@@@@,
// virtual function slot 0). The array's deleting destructor: rebind the vtable, release the block, then release
// the array itself when the caller asked for it.
void* NiTArray_ImageSpaceEffectParam_Delete(NiTArray_ImageSpaceEffectParam* array, uint32_t flags)
{
    array->vftable = DAT_14309dd18;
    FUN_141b3d920(array->base);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, array, false);
    }
    return array;
}
}   // namespace f4m_1428cfaa0

// @f4 0x1428cfb10
namespace f4m_1428cfb10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14309dd38[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1428cfb10(void** self, uint32_t flags) {
    self[0] = DAT_14309dd38;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428cfb10

// @f4 0x1428cfb80
namespace f4m_1428cfb80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_14309dd78[];

void FUN_141b3d920(void* elements);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

struct NiTPrimitiveIntPointerArray
{
    const void* dispatch;
    int32_t** elements;

    NiTPrimitiveIntPointerArray* FUN_1428cfb80(uint32_t deleteFlags);
};

NiTPrimitiveIntPointerArray* NiTPrimitiveIntPointerArray::FUN_1428cfb80(uint32_t deleteFlags)
{
    dispatch = DAT_14309dd78;
    FUN_141b3d920(elements);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1428cfb80

// @f4 0x1428cfbf0
namespace f4m_1428cfbf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14309dd58[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1428cfbf0(void** self, uint32_t flags) {
    self[0] = DAT_14309dd58;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428cfbf0

// @f4 0x1428cfc60
namespace f4m_1428cfc60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14309dd18[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1428cfc60(void** self, uint32_t flags) {
    self[0] = DAT_14309dd18;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428cfc60

// @f4 0x1428cfcd0
namespace f4m_1428cfcd0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

class ImageSpaceTexture;

void FUN_141b3d920(void* memory);

// src: RTTI
template <class T>
class NiTMallocInterface {
};

// src: RTTI
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray() { FUN_141b3d920(m_pBase); }

    T* m_pBase;
};

typedef NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > TextureArray1428cfcd0;

// Deleting destructor of the image-space texture array: frees its storage, then itself when asked to.
TextureArray1428cfcd0* FUN_1428cfcd0(TextureArray1428cfcd0* array, uint32_t flags)
{
    array->TextureArray1428cfcd0::~NiTArray();
    if (flags & 1)
        FUN_141b0f2e0(GetMemoryManager(), array, false);
    return array;
}
}   // namespace f4m_1428cfcd0

// @f4 0x1428cfd40
namespace f4m_1428cfd40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428ce190(void*, int);

void* FUN_1428cfd40(void* apArg1, int apArg2)
{
    FUN_1428ce190(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428cfd40

// @f4 0x1428cff60
namespace f4m_1428cff60 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void FUN_1428cff60(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(FUN_141b3d6c0(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    FUN_141b3d920(oldData);
}
}   // namespace f4m_1428cff60
