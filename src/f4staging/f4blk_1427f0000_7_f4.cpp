// src/f4staging/f4blk_1427f0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427f7070
namespace f4m_1427f7070 {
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

struct ConstCharArray_1427f7070 {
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
    ConstCharArray_1427f7070 vsParams;
    ConstCharArray_1427f7070 psParams;
    ConstCharArray_1427f7070 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSAOCameraZ : public BSImagespaceShader {
public:
    BSImagespaceShaderSAOCameraZ();
};

// src: PC_PDB_2019 0x1427f7070
BSImagespaceShaderSAOCameraZ::BSImagespaceShaderSAOCameraZ()
    : BSImagespaceShader("ISSAOCameraZ") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 2;
    fxName = "ISSAOCameraZ";
    name = "BSImagespaceShaderSAOCameraZ";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ClipInfos");
    psParams.PushBack("g_ScreenInfos");
    shaderTextures.PushBack("Depth");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f7070

// @f4 0x1427f7220
namespace f4m_1427f7220 {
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

struct ConstCharArray_1427f7220 {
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
    ConstCharArray_1427f7220 vsParams;
    ConstCharArray_1427f7220 psParams;
    ConstCharArray_1427f7220 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOCameraZCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOCameraZCS();
};

// src: PC_PDB_2019 0x1427f7220
BSImagespaceShaderSAOCameraZCS::BSImagespaceShaderSAOCameraZCS()
    : BSImagespaceComputeShader("ISSAOCameraZCS") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOCameraZCS";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISSAOCameraZCS";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ClipInfos");
    shaderTextures.PushBack("Depth");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f7220

// @f4 0x1427f7390
namespace f4m_1427f7390 {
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

struct ConstCharArray_1427f7390 {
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
    ConstCharArray_1427f7390 vsParams;
    ConstCharArray_1427f7390 psParams;
    ConstCharArray_1427f7390 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSAOMinify : public BSImagespaceShader {
public:
    BSImagespaceShaderSAOMinify();
};

// src: PC_PDB_2019 0x1427f7390
BSImagespaceShaderSAOMinify::BSImagespaceShaderSAOMinify()
    : BSImagespaceShader("ISSAOMinify") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOMinify";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISSAOMinify";
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_RenderTargetResolution");
    shaderTextures.PushBack("source");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f7390

// @f4 0x1427f7500
namespace f4m_1427f7500 {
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

struct ConstCharArray_1427f7500 {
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
    ConstCharArray_1427f7500 vsParams;
    ConstCharArray_1427f7500 psParams;
    ConstCharArray_1427f7500 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOMinifyCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOMinifyCS();
};

// src: PC_PDB_2019 0x1427f7500
BSImagespaceShaderSAOMinifyCS::BSImagespaceShaderSAOMinifyCS()
    : BSImagespaceComputeShader("ISSAOMinifyCS") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderSAOMinifyCS";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISSAOMinifyCS";
    psParams.ReserveTo(cap > needed ? cap : needed);
    shaderTextures.PushBack("source");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f7500

// @f4 0x1427f7620
namespace f4m_1427f7620 {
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

struct ConstCharArray_1427f7620 {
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
    ConstCharArray_1427f7620 vsParams;
    ConstCharArray_1427f7620 psParams;
    ConstCharArray_1427f7620 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAOMipsZCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOMipsZCS();
};

// src: PC_PDB_2019 0x1427f7620
BSImagespaceShaderSAOMipsZCS::BSImagespaceShaderSAOMipsZCS()
    : BSImagespaceComputeShader("ISSAOMipsCS") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 2;
    name = "BSImagespaceShaderSAOMipsCS";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISSAOMipsCS";
    psParams.ReserveTo(cap > needed ? cap : needed);
    shaderTextures.PushBack("source");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f7620

// @f4 0x1427f7740
namespace f4m_1427f7740 {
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

struct ConstCharArray_1427f7740 {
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
    ConstCharArray_1427f7740 vsParams;
    ConstCharArray_1427f7740 psParams;
    ConstCharArray_1427f7740 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSAORawAO : public BSImagespaceShader {
public:
    BSImagespaceShaderSAORawAO();
};

// src: PC_PDB_2019 0x1427f7740
BSImagespaceShaderSAORawAO::BSImagespaceShaderSAORawAO()
    : BSImagespaceShader("ISSAORawAO") {
    textures.SetSize(5);
    uint32_t needed = psParams.base.size + 4;
    fxName = "ISSAORawAO";
    name = "BSImagespaceShaderSAORawAO";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ProjInfos");
    psParams.PushBack("g_SSAOInfos");
    psParams.PushBack("g_ScreenInfos");
    psParams.PushBack("g_movement_base_toggle");
    shaderTextures.PushBack("CS_Z_Buffer");
    shaderTextures.PushBack("Normals");
    shaderTextures.PushBack("AccumAO");
    shaderTextures.PushBack("MotionVectors");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f7740

// @f4 0x1427f7a20
namespace f4m_1427f7a20 {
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

struct ConstCharArray_1427f7a20 {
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
    ConstCharArray_1427f7a20 vsParams;
    ConstCharArray_1427f7a20 psParams;
    ConstCharArray_1427f7a20 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceComputeShader : public BSImagespaceShader {
public:
    BSImagespaceComputeShader(const char* shaderName);
};

class BSImagespaceShaderSAORawAOCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAORawAOCS();
};

// src: PC_PDB_2019 0x1427f7a20
BSImagespaceShaderSAORawAOCS::BSImagespaceShaderSAORawAOCS()
    : BSImagespaceComputeShader("ISSAORawAOCS") {
    textures.SetSize(5);
    uint32_t needed = psParams.base.size + 3;
    fxName = "ISSAORawAOCS";
    name = "BSImagespaceShaderSAORawAOCS";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("g_ProjInfos");
    psParams.PushBack("g_SSAOInfos");
    psParams.PushBack("g_ScreenInfos");
    shaderTextures.PushBack("CS_Z_Buffer");
    shaderTextures.PushBack("Normals");
    shaderTextures.PushBack("AccumAO");
    shaderTextures.PushBack("MotionVectors");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f7a20

// @f4 0x1427f7f30
namespace f4m_1427f7f30 {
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

struct ConstCharArray_1427f7f30 {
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
    ConstCharArray_1427f7f30 vsParams;
    ConstCharArray_1427f7f30 psParams;
    ConstCharArray_1427f7f30 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderSSLRBlurH : public BSImagespaceShader {
public:
    BSImagespaceShaderSSLRBlurH();
};

// src: PC_PDB_2019 0x1427f7f30
BSImagespaceShaderSSLRBlurH::BSImagespaceShaderSSLRBlurH()
    : BSImagespaceShader("ISSSLRBlurH") {
    textures.SetSize(2);
    name = "BSImagespaceShaderSSLRBlurH";
    fxName = "ISSSLRBlur";
    shaderTextures.PushBack("SrcBuffer");
    shaderTextures.PushBack("SSRInfo");
    uint32_t needed_5 = vsParams.base.size + 2;
    uint32_t cap_5 = vsParams.alloc.capacity;
    vsParams.ReserveTo(cap_5 > needed_5 ? cap_5 : needed_5);
    vsParams.PushBack("ViewportSize");
    unk1d8 = 0;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f7f30
