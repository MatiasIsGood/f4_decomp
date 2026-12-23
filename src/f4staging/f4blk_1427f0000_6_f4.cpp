// src/f4staging/f4blk_1427f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427f6050
namespace f4m_1427f6050 {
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

struct ConstCharArray_1427f6050 {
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
    ConstCharArray_1427f6050 vsParams;
    ConstCharArray_1427f6050 psParams;
    ConstCharArray_1427f6050 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderRainSplash : public BSImagespaceShader {
public:
    BSImagespaceShaderRainSplash();
};

// src: PC_PDB_2019 0x1427f6050
BSImagespaceShaderRainSplash::BSImagespaceShaderRainSplash()
    : BSImagespaceShader("RainSplash") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 6;
    fxName = "RainSplash";
    name = "BSImagespaceShaderRainSplash";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("RainDir");
    psParams.PushBack("DepthMod");
    psParams.PushBack("OccluTransform1");
    psParams.PushBack("OccluTransform2");
    psParams.PushBack("OccluTransform3");
    psParams.PushBack("OccluTransform4");
    shaderTextures.PushBack("Normal");
    shaderTextures.PushBack("Depth");
    shaderTextures.PushBack("OcclusionMap");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f6050

// @f4 0x1427f65e0
namespace f4m_1427f65e0 {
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

struct ConstCharArray_1427f65e0 {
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
    ConstCharArray_1427f65e0 vsParams;
    ConstCharArray_1427f65e0 psParams;
    ConstCharArray_1427f65e0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderRainSplashUpdate : public BSImagespaceShader {
public:
    BSImagespaceShaderRainSplashUpdate();
};

// src: PC_PDB_2019 0x1427f65e0
BSImagespaceShaderRainSplashUpdate::BSImagespaceShaderRainSplashUpdate()
    : BSImagespaceShader("RainSplashUpdate") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderRainSplashUpdate";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "RainSplashUpdate";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("GameSpeed");
    shaderTextures.PushBack("Source");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f65e0

// @f4 0x1427f6750
namespace f4m_1427f6750 {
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

struct ConstCharArray_1427f6750 {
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
    ConstCharArray_1427f6750 vsParams;
    ConstCharArray_1427f6750 psParams;
    ConstCharArray_1427f6750 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderRefraction : public BSImagespaceShader {
public:
    BSImagespaceShaderRefraction();
};

// src: PC_PDB_2019 0x1427f6750
BSImagespaceShaderRefraction::BSImagespaceShaderRefraction()
    : BSImagespaceShader("ISRefraction") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderRefraction";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISRefraction";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Tint");
    shaderTextures.PushBack("Src0");
    shaderTextures.PushBack("Src1");
    unk1dc = 6;
    unk1d8 = 3;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f6750

// @f4 0x1427f6a80
namespace f4m_1427f6a80 {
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

struct ConstCharArray_1427f6a80 {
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
    ConstCharArray_1427f6a80 vsParams;
    ConstCharArray_1427f6a80 psParams;
    ConstCharArray_1427f6a80 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOBlurHCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOBlurHCS();
};

// src: PC_PDB_2019 0x1427f6a80
BSImagespaceShaderSAOBlurHCS::BSImagespaceShaderSAOBlurHCS()
    : BSImagespaceComputeShader("ISSAOBlurHCS") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOBlurHCS";
    fxName = "ISSAOBlurCS";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ScreenInfos");
    shaderTextures.PushBack("source");
    unk1dc = 4;
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f6a80

// @f4 0x1427f6c00
namespace f4m_1427f6c00 {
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

struct ConstCharArray_1427f6c00 {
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
    ConstCharArray_1427f6c00 vsParams;
    ConstCharArray_1427f6c00 psParams;
    ConstCharArray_1427f6c00 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSAOBlurV : public BSImagespaceShader {
public:
    BSImagespaceShaderSAOBlurV();
};

// src: PC_PDB_2019 0x1427f6c00
BSImagespaceShaderSAOBlurV::BSImagespaceShaderSAOBlurV()
    : BSImagespaceShader("ISSAOBlurV") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOBlurV";
    fxName = "ISSAOBlur";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ScreenInfos");
    shaderTextures.PushBack("source");
    unk1dc = 4;
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f6c00

// @f4 0x1427f6d80
namespace f4m_1427f6d80 {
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

struct ConstCharArray_1427f6d80 {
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
    ConstCharArray_1427f6d80 vsParams;
    ConstCharArray_1427f6d80 psParams;
    ConstCharArray_1427f6d80 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOBlurVCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOBlurVCS();
};

// src: PC_PDB_2019 0x1427f6d80
BSImagespaceShaderSAOBlurVCS::BSImagespaceShaderSAOBlurVCS()
    : BSImagespaceComputeShader("ISSAOBlurVCS") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOBlurVCS";
    fxName = "ISSAOBlurCS";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ScreenInfos");
    shaderTextures.PushBack("source");
    unk1dc = 4;
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f6d80

// @f4 0x1427f6f00
namespace f4m_1427f6f00 {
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

struct ConstCharArray_1427f6f00 {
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
    ConstCharArray_1427f6f00 vsParams;
    ConstCharArray_1427f6f00 psParams;
    ConstCharArray_1427f6f00 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOCameraAndMipsZCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOCameraAndMipsZCS();
};

// src: PC_PDB_2019 0x1427f6f00
BSImagespaceShaderSAOCameraAndMipsZCS::BSImagespaceShaderSAOCameraAndMipsZCS()
    : BSImagespaceComputeShader("ISSAOCameraZAndMipsCS") {
    textures.SetSize(4);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOCameraZAndMipsCS";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISSAOCameraZAndMipsCS";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ClipInfos");
    shaderTextures.PushBack("Depth");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f6f00
