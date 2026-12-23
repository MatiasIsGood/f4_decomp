// src/f4staging/f4blk_1427f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427f3100
namespace f4m_1427f3100 {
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

struct ConstCharArray_1427f3100 {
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
    ConstCharArray_1427f3100 vsParams;
    ConstCharArray_1427f3100 psParams;
    ConstCharArray_1427f3100 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderMap : public BSImagespaceShader {
public:
    BSImagespaceShaderMap();
};

// src: PC_PDB_2019 0x1427f3100
BSImagespaceShaderMap::BSImagespaceShaderMap()
    : BSImagespaceShader("ISMap") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderMap";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISMap";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("CameraPos");
    shaderTextures.PushBack("Src0");
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f3100

// @f4 0x1427f3260
namespace f4m_1427f3260 {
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

struct ConstCharArray_1427f3260 {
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
    ConstCharArray_1427f3260 vsParams;
    ConstCharArray_1427f3260 psParams;
    ConstCharArray_1427f3260 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderModMenuEffect : public BSImagespaceShader {
public:
    BSImagespaceShaderModMenuEffect();
};

// src: PC_PDB_2019 0x1427f3260
BSImagespaceShaderModMenuEffect::BSImagespaceShaderModMenuEffect()
    : BSImagespaceShader("ISModMenu") {
    textures.SetSize(5);
    uint32_t needed = psParams.base.size + 1;
    fxName = "ISModMenu";
    name = "BSImagespaceShaderModMenuEffect";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Color");
    psParams.PushBack("HighlightColor");
    psParams.PushBack("Params0");
    psParams.PushBack("TexelSize");
    shaderTextures.PushBack("Albedo");
    shaderTextures.PushBack("Mask");
    shaderTextures.PushBack("Normals");
    shaderTextures.PushBack("Image");
    unk1dc = 5;
    unk1d8 = 5;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f3260

// @f4 0x1427f3540
namespace f4m_1427f3540 {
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

struct ConstCharArray_1427f3540 {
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
    ConstCharArray_1427f3540 vsParams;
    ConstCharArray_1427f3540 psParams;
    ConstCharArray_1427f3540 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderModMenuGlowComposite : public BSImagespaceShader {
public:
    BSImagespaceShaderModMenuGlowComposite();
};

// src: PC_PDB_2019 0x1427f3540
BSImagespaceShaderModMenuGlowComposite::BSImagespaceShaderModMenuGlowComposite()
    : BSImagespaceShader("ISModMenuGlow") {
    textures.SetSize(6);
    uint32_t needed = psParams.base.size + 1;
    fxName = "ISModMenuGlow";
    name = "BSImagespaceShaderModMenuGlowComposite";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Color");
    psParams.PushBack("HighlightColor");
    psParams.PushBack("Params0");
    psParams.PushBack("TexelSize");
    shaderTextures.PushBack("Albedo");
    shaderTextures.PushBack("Mask");
    shaderTextures.PushBack("Normals");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("FX");
    unk1dc = 5;
    unk1d8 = 5;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f3540

// @f4 0x1427f3860
namespace f4m_1427f3860 {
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

struct ConstCharArray_1427f3860 {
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
    ConstCharArray_1427f3860 vsParams;
    ConstCharArray_1427f3860 psParams;
    ConstCharArray_1427f3860 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderMotionBlur : public BSImagespaceShader {
public:
    BSImagespaceShaderMotionBlur();
};

// src: PC_PDB_2019 0x1427f3860
BSImagespaceShaderMotionBlur::BSImagespaceShaderMotionBlur()
    : BSImagespaceShader("ISMotionBlur") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 2;
    fxName = "ISMotionBlur";
    name = "BSImagespaceShaderMotionBlur";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_MotionBlurParam");
    psParams.PushBack("g_DynamicResolutionParam");
    shaderTextures.PushBack("source");
    shaderTextures.PushBack("MotionVectors");
    unk1dc = 4;
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f3860

// @f4 0x1427f3a50
namespace f4m_1427f3a50 {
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

struct ConstCharArray_1427f3a50 {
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
    ConstCharArray_1427f3a50 vsParams;
    ConstCharArray_1427f3a50 psParams;
    ConstCharArray_1427f3a50 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderNoiseNormalmap : public BSImagespaceShader {
public:
    BSImagespaceShaderNoiseNormalmap();
};

// src: PC_PDB_2019 0x1427f3a50
BSImagespaceShaderNoiseNormalmap::BSImagespaceShaderNoiseNormalmap()
    : BSImagespaceShader("ISNoiseNormalmap") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 6;
    name = "BSImagespaceShaderNoiseNormalmap";
    fxName = "ISNoise";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("fTexScroll0");
    psParams.PushBack("fTexScroll1");
    psParams.PushBack("fTexScroll2");
    psParams.PushBack("fNoiseScale");
    psParams.PushBack("fTexScale");
    psParams.PushBack("fAmplitude");
    shaderTextures.PushBack("NoiseMap");
    unk1dc = 13;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f3a50

// @f4 0x1427f3cf0
namespace f4m_1427f3cf0 {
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

struct ConstCharArray_1427f3cf0 {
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
    ConstCharArray_1427f3cf0 vsParams;
    ConstCharArray_1427f3cf0 psParams;
    ConstCharArray_1427f3cf0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderNoiseScrollAndBlend : public BSImagespaceShader {
public:
    BSImagespaceShaderNoiseScrollAndBlend();
};

// src: PC_PDB_2019 0x1427f3cf0
BSImagespaceShaderNoiseScrollAndBlend::BSImagespaceShaderNoiseScrollAndBlend()
    : BSImagespaceShader("ISNoiseScrollAndBlend") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 6;
    name = "BSImagespaceShaderNoiseScrollAndBlend";
    fxName = "ISNoise";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("fTexScroll0");
    psParams.PushBack("fTexScroll1");
    psParams.PushBack("fTexScroll2");
    psParams.PushBack("fNoiseScale");
    psParams.PushBack("fTexScale");
    psParams.PushBack("fAmplitude");
    shaderTextures.PushBack("NoiseMap");
    unk1dc = 17;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f3cf0
