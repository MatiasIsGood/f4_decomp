// src/f4staging/f4blk_1427f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427fb400
namespace f4m_1427fb400 {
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

struct ConstCharArray_1427fb400 {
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
    ConstCharArray_1427fb400 vsParams;
    ConstCharArray_1427fb400 psParams;
    ConstCharArray_1427fb400 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVatsTarget : public BSImagespaceShader {
public:
    BSImagespaceShaderVatsTarget();
};

// src: PC_PDB_2019 0x1427fb400
BSImagespaceShaderVatsTarget::BSImagespaceShaderVatsTarget()
    : BSImagespaceShader("ISVatsTarget") {
    textures.SetSize(5);
    uint32_t needed = psParams.base.size + 1;
    fxName = "ISVatsTarget";
    name = "BSImagespaceShaderVatsTarget";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("TexelSize");
    psParams.PushBack("Params");
    psParams.PushBack("Color");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Mask");
    shaderTextures.PushBack("Effects");
    shaderTextures.PushBack("VScan");
    unk1dc = 5;
    unk1d8 = 5;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427fb400

// @f4 0x1427fb6a0
namespace f4m_1427fb6a0 {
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

struct ConstCharArray_1427fb6a0 {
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
    ConstCharArray_1427fb6a0 vsParams;
    ConstCharArray_1427fb6a0 psParams;
    ConstCharArray_1427fb6a0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVatsTargetDebug : public BSImagespaceShader {
public:
    BSImagespaceShaderVatsTargetDebug();
};

// src: PC_PDB_2019 0x1427fb6a0
BSImagespaceShaderVatsTargetDebug::BSImagespaceShaderVatsTargetDebug()
    : BSImagespaceShader("ISVatsTargetDebug") {
    textures.SetSize(6);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderVatsTarget";
    fxName = "ISVatsTarget";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("TexelSize");
    psParams.PushBack("Params");
    psParams.PushBack("Color");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Mask");
    shaderTextures.PushBack("Normals");
    shaderTextures.PushBack("Effects");
    shaderTextures.PushBack("VScan");
    unk1dc = 5;
    unk1d8 = 5;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427fb6a0

// @f4 0x1427fb980
namespace f4m_1427fb980 {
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

struct ConstCharArray_1427fb980 {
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
    ConstCharArray_1427fb980 vsParams;
    ConstCharArray_1427fb980 psParams;
    ConstCharArray_1427fb980 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderWaterBlendHeightmaps : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterBlendHeightmaps();
};

// src: PC_PDB_2019 0x1427fb980
BSImagespaceShaderWaterBlendHeightmaps::BSImagespaceShaderWaterBlendHeightmaps()
    : BSImagespaceShader("ISWaterBlendHeightmaps") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 6;
    name = "BSISWaterBlendHeightmaps";
    fxName = "ISWaterDisplacement";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Time");
    psParams.PushBack("BlendAmount");
    psParams.PushBack("TextureOffset");
    psParams.PushBack("fDamp");
    psParams.PushBack("RainVars");
    psParams.PushBack("WadingVars");
    shaderTextures.PushBack("HeightMap01");
    shaderTextures.PushBack("HeightMap02");
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427fb980
