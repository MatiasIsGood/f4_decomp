// src/f4staging/f4blk_1427f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427f80e0
namespace f4m_1427f80e0 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool FUN_141b10f40(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void FUN_1428c8fb0(void* shader);
}

struct ConstCharArray_1427f80e0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        FUN_141b10f40(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f80e0 vsParams;
    ConstCharArray_1427f80e0 psParams;
    ConstCharArray_1427f80e0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSSLRBlurV : public BSImagespaceShader {
public:
    BSImagespaceShaderSSLRBlurV();
};

// src: PC_PDB_2019 0x1427f80e0
BSImagespaceShaderSSLRBlurV::BSImagespaceShaderSSLRBlurV()
    : BSImagespaceShader("ISSSLRBlurV") {
    textures.SetSize(2);
    name = "BSImagespaceShaderSSLRBlurV";
    fxName = "ISSSLRBlur";
    shaderTextures.PushBack("SrcBuffer");
    shaderTextures.PushBack("SSRInfo");
    unk1d8 = 0;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f80e0

// @f4 0x1427f8d20
namespace f4m_1427f8d20 {
class ImageSpaceTexture;

template <typename T>
class NiTMallocInterface {};

template <typename T, typename Alloc>
class NiTArray {
public:
    uint8_t unk00[0x18];
    void SetSize(uint32_t newSize);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    uint8_t unk08[0x08];
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders();
};

class BSShader : public NiRefObject, public BSReloadShaderI {
public:
    uint8_t unk18[0x100];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool FUN_141b10f40(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void FUN_1428c8fb0(void* shader);
}

struct ConstCharArray_1427f8d20 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    __forceinline void ReserveTo(uint32_t newCap) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        FUN_141b10f40(&base, functor, alloc.capacity, newCap, sizeof(const char*));
    }

    __forceinline void PushBack(const char* s) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(const char*));
        if (idx != 0xffffffffu) {
            const char** slot = &static_cast<const char**>(alloc.data)[idx];
            if (slot) {
                *slot = s;
            }
        }
    }
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    const char* name;
    const char* fxName;
    uint32_t unk1d8;
    uint8_t unk1dc;
    uint8_t unk1dd[0x03];
    ConstCharArray_1427f8d20 vsParams;
    ConstCharArray_1427f8d20 psParams;
    ConstCharArray_1427f8d20 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderTemporalAAPipboy : public BSImagespaceShader {
public:
    BSImagespaceShaderTemporalAAPipboy();
};

// src: PC_PDB_2019 0x1427f8d20
BSImagespaceShaderTemporalAAPipboy::BSImagespaceShaderTemporalAAPipboy()
    : BSImagespaceShader("ISTemporalAAPipboy") {
    textures.SetSize(7);
    uint32_t needed = psParams.base.size + 7;
    name = "BSImagespaceShaderTemporalAAPipboy";
    fxName = "ISTemporalAA";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("InverseSize_MaxUV");
    psParams.PushBack("UVOffset_SampleWeight8_Zero");
    psParams.PushBack("SampleWeights0123");
    psParams.PushBack("SampleWeights4567");
    psParams.PushBack("LowFrequency_HighFrequency_Sharpen_Overlay");
    psParams.PushBack("PreviousInverseSize_PreviousMaxUV");
    shaderTextures.PushBack("source");
    shaderTextures.PushBack("accumulationBuffer");
    shaderTextures.PushBack("motionBuffer");
    shaderTextures.PushBack("depthBuffer");
    shaderTextures.PushBack("effectMask");
    unk1dc = 4;
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f8d20
