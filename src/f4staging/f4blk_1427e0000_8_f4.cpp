// src/f4staging/f4blk_1427e0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427e8370
namespace f4m_1427e8370 {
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

struct ConstCharArray_1427e8370 {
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
    ConstCharArray_1427e8370 vsParams;
    ConstCharArray_1427e8370 psParams;
    ConstCharArray_1427e8370 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderBokehDepthOfFieldPass4 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass4();
};

// src: PC_PDB_2019 0x1427e8370
BSImagespaceShaderBokehDepthOfFieldPass4::BSImagespaceShaderBokehDepthOfFieldPass4()
    : BSImagespaceShader("ISBokehBlurComposite") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 4;
    name = "BSImagespaceShaderBokehDepthOfFieldPass4";
    fxName = "ISBokehBlur";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("params");
    psParams.PushBack("params2");
    psParams.PushBack("params3");
    psParams.PushBack("params4");
    uint32_t needed_8 = vsParams.base.size + 1;
    uint32_t cap_8 = vsParams.alloc.capacity;
    vsParams.ReserveTo(cap_8 > needed_8 ? cap_8 : needed_8);
    vsParams.PushBack("ScreenResolution");
    shaderTextures.PushBack("colorMap");
    shaderTextures.PushBack("colorMap2");
    shaderTextures.PushBack("depthMap");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427e8370

// @f4 0x1427e8690
namespace f4m_1427e8690 {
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

struct ConstCharArray_1427e8690 {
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
    ConstCharArray_1427e8690 vsParams;
    ConstCharArray_1427e8690 psParams;
    ConstCharArray_1427e8690 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderBokehDepthOfFieldPass4Fogged : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass4Fogged();
};

// src: PC_PDB_2019 0x1427e8690
BSImagespaceShaderBokehDepthOfFieldPass4Fogged::BSImagespaceShaderBokehDepthOfFieldPass4Fogged()
    : BSImagespaceShader("ISBokehBlurCompositeFogged") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 6;
    name = "BSImagespaceShaderBokehDepthOfFieldPass4";
    fxName = "ISBokehBlur";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("params");
    psParams.PushBack("params2");
    psParams.PushBack("params3");
    psParams.PushBack("params4");
    psParams.PushBack("params5");
    psParams.PushBack("params6");
    uint32_t needed_10 = vsParams.base.size + 1;
    uint32_t cap_10 = vsParams.alloc.capacity;
    vsParams.ReserveTo(cap_10 > needed_10 ? cap_10 : needed_10);
    vsParams.PushBack("ScreenResolution");
    shaderTextures.PushBack("colorMap");
    shaderTextures.PushBack("colorMap2");
    shaderTextures.PushBack("depthMap");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427e8690
