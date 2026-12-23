// src/f4staging/f4blk_1427e0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427ee030
namespace f4m_1427ee030 {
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

struct ConstCharArray_1427ee030 {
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
    ConstCharArray_1427ee030 vsParams;
    ConstCharArray_1427ee030 psParams;
    ConstCharArray_1427ee030 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderDoubleVision : public BSImagespaceShader {
public:
    BSImagespaceShaderDoubleVision();
};

// src: PC_PDB_2019 0x1427ee030
BSImagespaceShaderDoubleVision::BSImagespaceShaderDoubleVision()
    : BSImagespaceShader("ISDoubleVision") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 2;
    fxName = "ISDoubleVision";
    name = "BSImagespaceShaderDoubleVision";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("blurParams");
    psParams.PushBack("doubleVisParams");
    shaderTextures.PushBack("Src0");
    shaderTextures.PushBack("Src1");
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427ee030

// @f4 0x1427ee5a0
namespace f4m_1427ee5a0 {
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

struct ConstCharArray_1427ee5a0 {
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
    ConstCharArray_1427ee5a0 vsParams;
    ConstCharArray_1427ee5a0 psParams;
    ConstCharArray_1427ee5a0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderFullScreenColor : public BSImagespaceShader {
public:
    BSImagespaceShaderFullScreenColor();
};

// src: PC_PDB_2019 0x1427ee5a0
BSImagespaceShaderFullScreenColor::BSImagespaceShaderFullScreenColor()
    : BSImagespaceShader("ISFullScreenColor") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderFullScreenColor";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISFullScreenColor";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("FullScreenColor");
    shaderTextures.PushBack("Image");
    unk1d8 = 2;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427ee5a0

// @f4 0x1427ee710
namespace f4m_1427ee710 {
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

struct ConstCharArray_1427ee710 {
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
    ConstCharArray_1427ee710 vsParams;
    ConstCharArray_1427ee710 psParams;
    ConstCharArray_1427ee710 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderGammaCorrect : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrect();
};

// src: PC_PDB_2019 0x1427ee710
BSImagespaceShaderGammaCorrect::BSImagespaceShaderGammaCorrect()
    : BSImagespaceShader("ISGamma") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 0;
    fxName = "ISGamma";
    name = "BSImagespaceShaderGammaCorrect";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    shaderTextures.PushBack("Image");
    unk1dc = 4;
    unk1d8 = 1;
    unk120 = 0;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427ee710

// @f4 0x1427ee840
namespace f4m_1427ee840 {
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
    struct SubItem { uint8_t unk00[0xa8]; uint8_t flagA8; };
    uint8_t unk120;
    uint8_t unk121[0x0f];
    SubItem** subItems;
    uint16_t unk138;
    uint16_t subItemCount;
    uint8_t unk13c[0x1c];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];
};

extern "C" {
bool FUN_141b10f40(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, uint32_t oldCap, uint32_t newCapArg, uint32_t itemSize);
void FUN_1428c8fb0(void* shader);
}

struct ConstCharArray_1427ee840 {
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
    ConstCharArray_1427ee840 vsParams;
    ConstCharArray_1427ee840 psParams;
    ConstCharArray_1427ee840 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderGammaCorrectLUT : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrectLUT();
};

// src: PC_PDB_2019 0x1427ee840
BSImagespaceShaderGammaCorrectLUT::BSImagespaceShaderGammaCorrectLUT()
    : BSImagespaceShader("ISGammaLUT") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 2;
    name = "BSImagespaceShaderGammaCorrectLUT";
    fxName = "ISGamma";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("dynamicResolutionInfos");
    psParams.PushBack("LUTWeights");
    shaderTextures.PushBack("Image");
    unk1dc = 4;
    unk1d8 = 1;
    unk120 = 1;
    for (uint32_t i = 0; i < subItemCount; ++i) {
        subItems[i]->flagA8 = 1;
    }
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427ee840

// @f4 0x1427eea30
namespace f4m_1427eea30 {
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

struct ConstCharArray_1427eea30 {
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
    ConstCharArray_1427eea30 vsParams;
    ConstCharArray_1427eea30 psParams;
    ConstCharArray_1427eea30 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderGammaCorrectResize : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrectResize();
};

// src: PC_PDB_2019 0x1427eea30
BSImagespaceShaderGammaCorrectResize::BSImagespaceShaderGammaCorrectResize()
    : BSImagespaceShader("ISGamma") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderGammaCorrectResize";
    fxName = "ISGammaResize";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("dynamicResolutionInfos");
    shaderTextures.PushBack("Image");
    unk1dc = 4;
    unk1d8 = 1;
    unk1c0 = 0;
    unk120 = 0;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427eea30

// @f4 0x1427eebb0
namespace f4m_1427eebb0 {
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

struct ConstCharArray_1427eebb0 {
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
    ConstCharArray_1427eebb0 vsParams;
    ConstCharArray_1427eebb0 psParams;
    ConstCharArray_1427eebb0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderGammaLinearize : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaLinearize();
};

// src: PC_PDB_2019 0x1427eebb0
BSImagespaceShaderGammaLinearize::BSImagespaceShaderGammaLinearize()
    : BSImagespaceShader("ISGammaLinearize") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 0;
    name = "BSImagespaceShaderGammaLinearize";
    fxName = "ISGamma";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    shaderTextures.PushBack("Image");
    unk1dc = 4;
    unk1d8 = 1;
    unk120 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427eebb0

// @f4 0x1427eece0
namespace f4m_1427eece0 {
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

struct ConstCharArray_1427eece0 {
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
    ConstCharArray_1427eece0 vsParams;
    ConstCharArray_1427eece0 psParams;
    ConstCharArray_1427eece0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderGreyScale : public BSImagespaceShader {
public:
    BSImagespaceShaderGreyScale();
};

// src: PC_PDB_2019 0x1427eece0
BSImagespaceShaderGreyScale::BSImagespaceShaderGreyScale()
    : BSImagespaceShader("ISCopyGreyScale") {
    textures.SetSize(2);
    name = "BSImagespaceShaderGreyScale";
    fxName = "ISCopy";
    shaderTextures.PushBack("Image");
    psParams.PushBack("ColorSelect");
    unk1d8 = 2;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427eece0
