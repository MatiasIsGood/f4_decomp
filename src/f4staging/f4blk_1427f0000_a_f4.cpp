// src/f4staging/f4blk_1427f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427fa360
namespace f4m_1427fa360 {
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

struct ConstCharArray_1427fa360 {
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
    ConstCharArray_1427fa360 vsParams;
    ConstCharArray_1427fa360 psParams;
    ConstCharArray_1427fa360 shaderTextures;
    uint8_t unk228[0x18];

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVLSSliceInterp : public BSImagespaceShader {
public:
    void* unk240;
    BSImagespaceShaderVLSSliceInterp();
};

// src: PC_PDB_2019 0x1427fa360
BSImagespaceShaderVLSSliceInterp::BSImagespaceShaderVLSSliceInterp()
    : BSImagespaceShader("ISVLSSliceInterp"), unk240(0) {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 2;
    name = "BSImagespaceShaderVLSSliceInterp";
    fxName = "ISVLS";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("islightonscreen_znear_zfar");
    psParams.PushBack("lightscreenpos_numslice_numsampperslice");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("slice_camz");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427fa360

// @f4 0x1427fa560
namespace f4m_1427fa560 {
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

struct ConstCharArray_1427fa560 {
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
    ConstCharArray_1427fa560 vsParams;
    ConstCharArray_1427fa560 psParams;
    ConstCharArray_1427fa560 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVLSSliceScatterInterp : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSliceScatterInterp();
};

// src: PC_PDB_2019 0x1427fa560
BSImagespaceShaderVLSSliceScatterInterp::BSImagespaceShaderVLSSliceScatterInterp()
    : BSImagespaceShader("ISVLSSliceScatterInterp") {
    textures.SetSize(2);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderVLSSliceScatterInterp";
    fxName = "ISVLS_SliceScatterInterp";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("worldtolightr");
    shaderTextures.PushBack("Image");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427fa560

// @f4 0x1427facc0
namespace f4m_1427facc0 {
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

struct ConstCharArray_1427facc0 {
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
    ConstCharArray_1427facc0 vsParams;
    ConstCharArray_1427facc0 psParams;
    ConstCharArray_1427facc0 shaderTextures;
    uint8_t unk228[0x18];

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderVLSSliceStencil : public BSImagespaceShader {
public:
    void* unk240;
    BSImagespaceShaderVLSSliceStencil();
};

// src: PC_PDB_2019 0x1427facc0
BSImagespaceShaderVLSSliceStencil::BSImagespaceShaderVLSSliceStencil()
    : BSImagespaceShader("ISVLSSliceStencil"), unk240(0) {
    textures.SetSize(3);
    uint32_t needed = psParams.base.size + 1;
    name = "BSImagespaceShaderVLSSliceStencil";
    fxName = "ISVLS_Stencil";
    uint32_t cap = psParams.alloc.capacity;
    psParams.ReserveTo(cap > needed ? cap : needed);
    psParams.PushBack("lightscreenpos_numslice_numsampperslice");
    shaderTextures.PushBack("Image");
    shaderTextures.PushBack("slice_interp");
    unk1d8 = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427facc0
