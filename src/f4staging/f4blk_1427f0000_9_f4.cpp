// src/f4staging/f4blk_1427f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427f9460
namespace f4m_1427f9460 {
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

struct ConstCharArray_1427f9460 {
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
    ConstCharArray_1427f9460 vsParams;
    ConstCharArray_1427f9460 psParams;
    ConstCharArray_1427f9460 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderTextureMask : public BSImagespaceShader {
public:
    BSImagespaceShaderTextureMask();
};

// src: PC_PDB_2019 0x1427f9460
BSImagespaceShaderTextureMask::BSImagespaceShaderTextureMask()
    : BSImagespaceShader("ISCopyTextureMask") {
    textures.SetSize(2);
    name = "BSImagespaceShaderTextureMask";
    fxName = "ISCopy";
    shaderTextures.PushBack("Image");
    vsParams.PushBack("RotationMatrix");
    unk1d8 = 2;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f9460

// @f4 0x1427f9590
namespace f4m_1427f9590 {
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

struct ConstCharArray_1427f9590 {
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
    ConstCharArray_1427f9590 vsParams;
    ConstCharArray_1427f9590 psParams;
    ConstCharArray_1427f9590 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderUpsampleDynamicResolution : public BSImagespaceShader {
public:
    BSImagespaceShaderUpsampleDynamicResolution();
};

// src: PC_PDB_2019 0x1427f9590
BSImagespaceShaderUpsampleDynamicResolution::BSImagespaceShaderUpsampleDynamicResolution()
    : BSImagespaceShader("ISUpsampleDynamicResolution") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 2;
    name = "BSImagespaceShaderUpsampleDynamicResolution";
    uint32_t cap = psParams.alloc.capacity;
    fxName = "ISUpsampleDynamicResolution";
    psParams.ReserveTo(cap > needed ? cap : needed);
    uint32_t needed_4 = vsParams.base.size + 1;
    uint32_t cap_4 = vsParams.alloc.capacity;
    vsParams.ReserveTo(cap_4 > needed_4 ? cap_4 : needed_4);
    psParams.PushBack("g_UpsampleParameters");
    shaderTextures.PushBack("source");
    unk1dc = 4;
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f9590

// @f4 0x1427f99c0
namespace f4m_1427f99c0 {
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

struct ConstCharArray_1427f99c0 {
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
    ConstCharArray_1427f99c0 vsParams;
    ConstCharArray_1427f99c0 psParams;
    ConstCharArray_1427f99c0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVLSComposite : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSComposite();
};

// src: PC_PDB_2019 0x1427f99c0
BSImagespaceShaderVLSComposite::BSImagespaceShaderVLSComposite()
    : BSImagespaceShader("ISVLSComposite") {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderVLSComposite";
    fxName = "ISVLS";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("Param");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("Depth");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f99c0
