// src/f4staging/f4blk_1427e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x1427ecbf0
namespace f4m_1427ecbf0 {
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

struct ConstCharArray_1427ecbf0 {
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
    ConstCharArray_1427ecbf0 vsParams;
    ConstCharArray_1427ecbf0 psParams;
    ConstCharArray_1427ecbf0 shaderTextures;

    BSImagespaceShader(const char* shaderName);
};

class BSImagespaceShaderCopyScaleBias : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyScaleBias();
};

// src: PC_PDB_2019 0x1427ecbf0
BSImagespaceShaderCopyScaleBias::BSImagespaceShaderCopyScaleBias()
    : BSImagespaceShader("ISCopyScaleBias") {
    textures.SetSize(2);
    name = "BSImagespaceShaderCopyScaleBias";
    fxName = "ISCopy";
    shaderTextures.PushBack("Image");
    vsParams.PushBack("ScaleBias");
    unk1d8 = 2;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427ecbf0

// @f4 0x1427ecf80
namespace f4m_1427ecf80 {
// src: RTTI
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(void* stream);
};

// src: RTTI
class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
};

// src: RTTI (NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *> >)
template <class T> class NiTMallocInterface
{
};

// src: RTTI
template <class T, class TAlloc> class NiTArray
{
public:
    virtual ~NiTArray();

    // src: PC_PDB_2019 0x142805d00
    void SetSize(unsigned int maxSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: RTTI
template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

class ImageSpaceEffectParam;
class ImageSpaceTexture;

// src: RTTI
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();

    bool m_bIsActive;                                            // src: modding community
    bool m_bParamsChanged;                                       // src: modding community
    NiTPrimitiveArray<ImageSpaceEffect*> m_EffectList;           // src: modding community
    NiTPrimitiveArray<ImageSpaceEffectParam*> m_EffectParamList; // src: modding community
    NiTPrimitiveArray<ImageSpaceTexture*> m_Textures;            // src: modding community
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
};

// An array of string pointers on the heap.  src: RTTI (class key)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void push_back(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(this->data) + index) T(value);
        }
    }
};

// src: RTTI
class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    // src: PC_PDB_2019 0x1428c8150
    BSImagespaceShader(const char* name);

    const char* shaderName;     // 1C8  src: reasoned name
    const char* fileName;       // 1D0  src: reasoned name
    uint32_t unk1D8;
    uint32_t unk1DC;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    BSTArray<const char*, BSTArrayHeapAllocator> textureNames;  // 210  src: reasoned name
};

// Loads the shader's compiled programs.
void FUN_1428c8fb0(BSImagespaceShader* shader);

// src: RTTI
class BSImagespaceShaderCopyVisAlpha : public BSImagespaceShader
{
public:
    BSImagespaceShaderCopyVisAlpha();
    virtual ~BSImagespaceShaderCopyVisAlpha();
};

// src: PC_PDB_2019 0x1427ecf80
BSImagespaceShaderCopyVisAlpha::BSImagespaceShaderCopyVisAlpha() : BSImagespaceShader("ISCopyVisAlpha")
{
    m_Textures.SetSize(2);
    shaderName = "BSImagespaceShaderCopyVisAlpha";
    fileName = "ISCopy";
    textureNames.push_back("Image");
    unk1D8 = 2;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427ecf80
