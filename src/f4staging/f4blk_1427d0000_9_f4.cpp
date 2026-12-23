// src/f4staging/f4blk_1427d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1427d9ab0
namespace f4m_1427d9ab0 {
class ImageSpaceManager;
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceEffect {
public:
    struct EffectDesc;
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    virtual void Dispatch(ImageSpaceEffectParam*, bool, unsigned, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
};
template<class T> struct NiTPrimitiveArray {
    void* vtable;
    T* data;
    unsigned short capacity, end, count, growBy;
    T operator[](unsigned index) const { return data[index]; }
};
struct ImageSpaceBaseData {
    float fHDRDataA[9], fCinematicDataA[3], fTintDataA[4], fDOFDataA[6];
};
struct ImageSpaceLUTData {
    const char* pFilenameA[4];
    float fWeightA[4];
    void* spTextureA[4];
    void* pTextureA[4];
};
struct NiColorA { float r, g, b, a; };
class ImageSpaceManager {
    int ScissorRect[4];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    BSTriShape *spScreenTriShape, *spScreenTriShapeColors, *spDynamicScreenTriShape, *spPartialScreenTriShape;
    bool bEnablePartialRender;
    int iMainTarget;
    NiColorA kRefractionTint;
    const ImageSpaceBaseData* pBaseData;
    char overrideAndCurrentData[0xc8];
    ImageSpaceLUTData LUTData;
    void* pOverrideLUTData;
    float MotionBlurIntensity, MotionBlurMaxBlur;
    unsigned ForceNoBokehDepthOfField;
    bool bIsReady;
public:
    void Initialize();
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned* apuiInitFence);
static inline void FreeMemory(void* p) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(p, false);
}
extern void FUN_1427db4d0(ImageSpaceManager* self);
extern void FUN_1427e0e70(ImageSpaceManager* self);
extern void FUN_1427dabe0(ImageSpaceManager* self);
extern void *DAT_146733370, *DAT_146733380;
extern float DAT_142c48d60;
extern ImageSpaceBaseData DAT_1467220f0;
extern int DAT_1438c5208;

// src: PC_PDB_2019 0x1427d9ab0
void ImageSpaceManager::Initialize() {
    MemoryContext context(31);
    if (bIsReady)
        return;
    FUN_1427db4d0(this);
    FUN_1427e0e70(this);
    bIsReady = true;
    for (int i = 0; i < 72; ++i) {
        ImageSpaceEffect* effect = pEffectList[i];
        if (effect)
            effect->Setup(this, 0);
    }
    {
        MemoryContext freeContext(31);
        FreeMemory(DAT_146733370);
        FreeMemory(DAT_146733380);
    }
    kRefractionTint.r = 0.0f;
    kRefractionTint.g = 0.0f;
    kRefractionTint.b = 0.0f;
    kRefractionTint.a = 0.3f;
    memset(&DAT_1467220f0, 0, sizeof(DAT_1467220f0));
    DAT_1467220f0.fHDRDataA[6] = DAT_142c48d60;
    pBaseData = &DAT_1467220f0;
    FUN_1427dabe0(this);
    for (int i = 0; i < 4; ++i) {
        LUTData.pTextureA[i] = 0;
        LUTData.fWeightA[i] = 0;
    }
    iMainTarget = 1;
    DAT_1438c5208 = 2;
}
}   // namespace f4m_1427d9ab0

// @f4 0x1427d9e70
namespace f4m_1427d9e70 {
class ImageSpaceEffectParam;
class BSTriShape;
class ImageSpaceManager;
class ImageSpaceEffect {
  public:
    struct EffectDesc;
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual void Dispatch(ImageSpaceEffectParam *, bool, unsigned, EffectDesc *);
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(unsigned);
    virtual bool IsActive();
};
class BSShader {
  public:
    virtual ~BSShader();
    char shaderState[0x110];
};
class BSImagespaceShaderCopy : public BSShader, public ImageSpaceEffect {};
extern void FUN_142801cd0(BSImagespaceShaderCopy *, int dest, int src);
namespace BSGraphics {
class RenderTargetManager;
}
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern void FUN_141d31940(BSGraphics::RenderTargetManager *, int, int, int, bool);
extern void FUN_1427e1460(ImageSpaceManager *, int, int);
extern void FUN_1427da240(ImageSpaceManager *, ImageSpaceEffect *, int, int, ImageSpaceEffectParam *);
extern unsigned DAT_1467220e0;
extern int DAT_1438c5204, DAT_1438c5208, DAT_1438c520c;
extern ImageSpaceManager *DAT_1467220e8;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ImageSpaceContext {
    unsigned previous;
    ImageSpaceContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 31; }
    ~ImageSpaceContext() { DAT_146a8c9c0 = previous; }
};
template <class T> struct NiTPrimitiveArray {
    void *vtable;
    T *data;
    unsigned short capacity, end, count, growBy;
    T operator[](unsigned index) const { return data[index]; }
};
class ImageSpaceManager {
    char managerState[0x10];
    NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;
    char renderState[0x18d];
    bool bSaveTarget;
    static void CopyTarget(int dest, int src) {
        BSImagespaceShaderCopy *copy = static_cast<BSImagespaceShaderCopy *>(DAT_1467220e8->pEffectList[72]);
        if (copy)
            FUN_142801cd0(copy, dest, src);
    }

  public:
    void RenderEffectRange(int aiFirst, int aiLast, int aiSourceTarget, int aiDestTarget);
};

// src: PC_PDB_2019 0x1427d9e70
void ImageSpaceManager::RenderEffectRange(int aiFirst, int aiLast, int aiSourceTarget, int aiDestTarget) {
    FUN_141d31940(&DAT_14384fd30, 0, 3, 0, false);
    FUN_1427e1460(this, aiFirst, aiLast);
    bool oddSame = (DAT_1467220e0 & 1) && aiSourceTarget == aiDestTarget;
    bool same = aiSourceTarget == aiDestTarget;
    if (DAT_1438c5204 != -1) {
        int source = aiSourceTarget;
        int dest;
        if (DAT_1467220e0 == 1 && !oddSame) {
            if (bSaveTarget)
                DAT_1438c520c = dest = DAT_1438c5208;
            else
                dest = aiDestTarget;
        } else
            dest = DAT_1438c5208;
        for (int index = aiFirst; index <= DAT_1438c5204; ++index) {
            if (index == DAT_1438c5204 && !oddSame && !same) {
                if (bSaveTarget)
                    DAT_1438c520c = dest;
                else
                    dest = aiDestTarget;
            }
            if (pEffectList[index] && pEffectList[index]->IsActive()) {
                {
                    ImageSpaceContext context;
                    FUN_1427da240(this, pEffectList[index], source, dest, 0);
                }
                if (index == DAT_1438c5204 && same && dest == DAT_1438c5208)
                    CopyTarget(aiDestTarget, DAT_1438c5208);
                int old = source;
                source = dest;
                dest = old;
            }
        }
    } else {
        CopyTarget(aiDestTarget, aiSourceTarget);
    }
}
}   // namespace f4m_1427d9e70
