// src/f4staging/f4blk_140d30000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140d37830
namespace f4m_140d37830 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char *apString);
    ~BSFixedString();
    BSFixedString &operator=(BSFixedString &&aRhs);

    void *pData;
};

extern void DAT_140d4ce70();
extern void DAT_140c8d100();
extern void FUN_14082f2d0();
extern void FUN_14082f300();

struct BSAudioCallbacks
{
    void (*pGetSoundByID)();
    void (*pGetSoundByName)();
    void (*pPostProcess)();
    BSAudioCallbacks() : pGetSoundByID(0), pGetSoundByName(0), pPostProcess(DAT_140d4ce70) {}
};

extern const float DAT_142c48d60;

struct BSAudioInit
{
    BSAudioCallbacks Callbacks;
    BSFixedString SystemName;
    BSFixedString MissingAssetSoundFile;
    void *pUserData;
    unsigned int uiAudioCacheSize;
    unsigned int uiMaxAudioCacheSize;
    unsigned int uiMaxSizeForCachedSound;
    unsigned int uiAudioHWThread;
    unsigned int uiStreamingThreshold;
    float fMasterVolume;
    bool bUseNullImpl;
    bool bDisableAudioCache;
    bool bAsyncLoads;
    BSAudioInit()
        : pUserData(0), uiAudioCacheSize(0), uiMaxAudioCacheSize(0), uiMaxSizeForCachedSound(0),
          uiAudioHWThread(0), uiStreamingThreshold(0xffffffff), fMasterVolume(DAT_142c48d60),
          bUseNullImpl(false), bDisableAudioCache(false), bAsyncLoads(false) {}
};

class BSAudioManager
{
public:
    static void InitSDM();
    void Initialize(BSAudioInit &arAudioInitializer);
    void SetMasterVolume(float afNewVol);
    unsigned char pad[0x214];
    unsigned char ucMaxSounds;
};
extern BSAudioManager &FUN_141ac9a70();   // BSAudioManager::QPlatformInstance

namespace LipSynchAnimDB {
class LipAudioInterface;
LipAudioInterface *QLipAudioInterface();
}

namespace TESAudio {
SettingT<INIPrefSettingCollection> &QMasterAudioVolumeSetting();
}

extern SettingT<INISettingCollection> sAudioAPI;
extern SettingT<INISettingCollection> bEnableAudio;
extern SettingT<INISettingCollection> bEnableFileStreamer;
extern SettingT<INISettingCollection> bEnableAsyncLoads;
extern SettingT<INISettingCollection> uMaxSizeForCachedSound;
extern SettingT<INISettingCollection> fDefaultMasterVolume;
extern SettingT<INISettingCollection> uiAudioHWThread;
extern SettingT<INISettingCollection> uiInitialCacheSize;
extern SettingT<INISettingCollection> uiMaxAudioCacheSize;
extern SettingT<INISettingCollection> sMissingAssetSoundFile;
extern SettingT<INISettingCollection> uStreamingThreshold;
extern SettingT<INISettingCollection> hAsyncReadPriorityThreshold;

class Main
{
public:
    void Main_AudioInit();
};

// src: PC_PDB_2019 0x140d37830
void Main::Main_AudioInit()
{
    BSAudioInit audioInit;
    audioInit.SystemName = BSFixedString(sAudioAPI.uValue.str);
    audioInit.bAsyncLoads = bEnableAsyncLoads.uValue.b;
    audioInit.uiAudioCacheSize = uiInitialCacheSize.uValue.u;
    audioInit.uiMaxAudioCacheSize = uiMaxAudioCacheSize.uValue.u;
    audioInit.uiAudioHWThread = uiAudioHWThread.uValue.u;
    audioInit.uiMaxSizeForCachedSound = uMaxSizeForCachedSound.uValue.u;
    audioInit.uiStreamingThreshold = uStreamingThreshold.uValue.u;
    audioInit.fMasterVolume = fDefaultMasterVolume.uValue.f;
    audioInit.bUseNullImpl = !bEnableAudio.uValue.b;
    audioInit.bDisableAudioCache = !bEnableFileStreamer.uValue.b;
    audioInit.MissingAssetSoundFile = BSFixedString(sMissingAssetSoundFile.uValue.str);
    audioInit.pUserData = LipSynchAnimDB::QLipAudioInterface();
    audioInit.Callbacks.pGetSoundByID = FUN_14082f2d0;
    audioInit.Callbacks.pGetSoundByName = FUN_14082f300;
    audioInit.Callbacks.pPostProcess = DAT_140c8d100;
    BSAudioManager::InitSDM();
    FUN_141ac9a70().Initialize(audioInit);
    unsigned char ucMaxSounds = hAsyncReadPriorityThreshold.uValue.h < 0xff ? hAsyncReadPriorityThreshold.uValue.h : 0xff;
    FUN_141ac9a70().ucMaxSounds = ucMaxSounds;
    float fMasterVolume = TESAudio::QMasterAudioVolumeSetting().uValue.f;
    FUN_141ac9a70().SetMasterVolume(fMasterVolume);
}
}   // namespace f4m_140d37830

// @f4 0x140d37db0
namespace f4m_140d37db0 {
// Builds the world scene graph at start-up: the world root, the shadow scene
// node, the sky and weather nodes, and the LOD root nodes.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextScope
{
    explicit ContextScope(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ContextScope() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* heap, int* initState);

static inline void* HeapAllocate(size_t size, uint32_t alignment, bool aligned)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, alignment, aligned);
}

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

struct Flags64 { void Set(uint64_t m) { bits |= m; } uint64_t bits; };
struct SceneObj
{
    void FUN_141b97820(const BSFixedString& name);
    void SetName(const char* name) { FUN_141b97820(BSFixedString(name)); }
    void SetFadeNode() { flags.Set(0x800); fade = 1.0f; }
    void SetNoCull() { flags.Set(0x2000); }
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            ((void (*)(SceneObj*))vtbl[1])(this);
    }
    void AttachChild(SceneObj* child, bool first) { ((void (*)(SceneObj*, SceneObj*, bool))vtbl[58])(this, child, first); }
    void SetAt(int index, SceneObj* child) { ((void (*)(SceneObj*, int, SceneObj*))vtbl[65])(this, index, child); }
    SceneObj* GetAt(uint16_t index) { return count <= index ? 0 : children[index]; }

    void**     vtbl;             // +0x00
    long       refCount;         // +0x08
    uint8_t    unk0c[0x1c];
    uint16_t   flags28;          // +0x28
    uint8_t    unk2a[0x36];
    float      translate[3];     // +0x60
    uint8_t    unk6c[0x50];
    float      fade;             // +0xbc
    uint8_t    unkc0[0x48];
    Flags64    flags;            // +0x108
    uint8_t    unk110[0x10];
    uint8_t    unk120[8];        // +0x120
    SceneObj** children;         // +0x128
    uint16_t   capacity;         // +0x130
    uint16_t   count;            // +0x132
    uint8_t    unk134[0xc];
    SceneObj*  camera;           // +0x140
    uint32_t   unk148;           // +0x148
    uint8_t    unk14c[0x38];
    uint32_t   viewport[4];      // +0x184
    uint8_t    unk194[0x90];
    uint8_t    unk224;           // +0x224
};

struct ObjPtr
{
    SceneObj* operator->() const { return ptr; }
    operator SceneObj*() const { return ptr; }
    void Set(SceneObj* obj)
    {
        if (ptr != obj)
        {
            SceneObj* old = ptr;
            if (obj)
                obj->IncRef();
            ptr = obj;
            if (old)
                old->DecRef();
        }
    }
    SceneObj* ptr;
};

struct UpdateData
{
    UpdateData() : time(0.0f), unk08(0), unk10(0), flags(0) {}
    float    time;
    void*    unk08;
    void*    unk10;
    uint32_t flags;
};

extern ObjPtr DAT_145aa4358;
extern ObjPtr DAT_146721fc8;
extern ObjPtr DAT_145aa4380;
extern ObjPtr DAT_145aa4370;
extern ObjPtr DAT_145aa4378;
extern ObjPtr DAT_145a544c0;
extern ObjPtr DAT_145a544b8;
extern ObjPtr DAT_14609a030;
extern SceneObj* DAT_145aa4168;
extern SceneObj* DAT_145aa4248;
extern SceneObj* DAT_145aa41d8;
extern uint32_t DAT_1438c50f8;
extern uint32_t DAT_1438c50fc;
extern uint32_t DAT_1438c5100;
extern uint32_t DAT_1438c5104;
extern float DAT_14378ec48;
extern float DAT_1438c50c0;

SceneObj* FUN_140d55d60(void* mem, const char* name, int a, int b);
SceneObj* FUN_14280e5b0(void* mem, int a, int b);
SceneObj* FUN_14289a6f0(void* mem);
SceneObj* FUN_141cd8790(void* mem);
SceneObj* FUN_141b98920(void* mem, int count);
SceneObj* FUN_14289a540(void* mem);
SceneObj* FUN_141cd5a70(void* mem);
void FUN_1403de4c0(void* a, int b);
void FUN_1427d4f90();
void FUN_1427d6190(int index, SceneObj* node);
void FUN_14284d790(SceneObj* node);
void FUN_14289a7b0(SceneObj* node, float a);
void FUN_1427d61b0(int index, SceneObj* node);
void FUN_140d3c770();
void FUN_140d3c810();
void FUN_141ba3be0(SceneObj* node, UpdateData* data);

void FUN_140d37db0(void* owner, void* arg)
{
    ContextScope scope(0x68);

    void* mem = HeapAllocate(0x170, 0x10, true);
    SceneObj* world = mem ? FUN_140d55d60(mem, "World", 0, 0) : 0;
    DAT_145aa4358.Set(world);

    mem = HeapAllocate(0x330, 0x10, true);
    SceneObj* shadow = mem ? FUN_14280e5b0(mem, 0x100, 4) : 0;
    FUN_1403de4c0(shadow->unk120, 0xb);
    FUN_1427d4f90();
    SceneObj* camera = DAT_145aa4358->camera;
    camera->viewport[0] = DAT_1438c50f8;
    camera->viewport[1] = DAT_1438c50fc;
    camera->viewport[2] = DAT_1438c5100;
    camera->viewport[3] = DAT_1438c5104;
    shadow->unk224 = 0;
    FUN_1427d6190(0, shadow);
    FUN_1427d6190(0, shadow);
    FUN_14284d790(shadow);
    DAT_146721fc8.Set(DAT_145aa4358->camera);
    DAT_145aa4358->AttachChild(shadow, true);

    mem = HeapAllocate(0x88, 0, false);
    DAT_145aa4380.Set(mem ? FUN_14289a6f0(mem) : 0);
    DAT_145aa4380->flags28 |= 1;
    FUN_14289a7b0(DAT_145aa4380, 1.0f);
    FUN_1427d61b0(0, DAT_145aa4380);

    mem = HeapAllocate(0x150, 0x10, true);
    DAT_145aa4370.Set(mem ? FUN_141cd8790(mem) : 0);
    DAT_145aa4370->unk148 = 1;
    DAT_145aa4370->SetNoCull();
    DAT_145aa4370->FUN_141b97820(BSFixedString("Sky"));
    shadow->SetAt(0, DAT_145aa4370);

    mem = HeapAllocate(0x140, 0x10, true);
    DAT_145aa4378.Set(mem ? FUN_141b98920(mem, 0) : 0);
    DAT_145aa4378->SetFadeNode();
    DAT_145aa4378->SetNoCull();
    DAT_145aa4378->FUN_141b97820(BSFixedString("Weather"));
    shadow->SetAt(1, DAT_145aa4378);

    FUN_140d3c770();
    FUN_140d3c810();

    mem = HeapAllocate(0x150, 0x10, true);
    DAT_145aa4168 = mem ? FUN_14289a540(mem) : 0;
    DAT_145aa4168->FUN_141b97820(BSFixedString("LODRoot"));
    shadow->SetAt(2, DAT_145aa4168);

    mem = HeapAllocate(0x140, 0x10, true);
    SceneObj* landLOD = mem ? FUN_141b98920(mem, 0) : 0;
    landLOD->SetFadeNode();
    landLOD->SetNoCull();
    landLOD->FUN_141b97820(BSFixedString("LandAndObjectLOD"));
    DAT_145aa4168->AttachChild(landLOD, true);

    DAT_1438c50c0 = DAT_14378ec48;

    mem = HeapAllocate(0x140, 0x10, true);
    DAT_145aa4248 = mem ? FUN_141b98920(mem, 0) : 0;
    DAT_145aa4248->SetFadeNode();
    DAT_145aa4248->SetNoCull();
    DAT_145aa4248->FUN_141b97820(BSFixedString("WaterLOD"));
    DAT_145aa4168->AttachChild(DAT_145aa4248, true);
    DAT_145a544c0.Set(DAT_145aa4248);

    mem = HeapAllocate(0x140, 0x10, true);
    SceneObj* trees = mem ? FUN_141b98920(mem, 0) : 0;
    trees->SetFadeNode();
    trees->SetNoCull();
    trees->FUN_141b97820(BSFixedString("LOD Trees"));
    landLOD->AttachChild(trees, true);
    DAT_145a544b8.Set(trees);

    mem = HeapAllocate(0x140, 0x10, true);
    DAT_145aa41d8 = mem ? FUN_141b98920(mem, 0) : 0;
    DAT_145aa41d8->SetFadeNode();
    DAT_145aa41d8->SetNoCull();
    DAT_145aa41d8->FUN_141b97820(BSFixedString("ObjectLODRoot"));
    shadow->SetAt(3, DAT_145aa41d8);

    mem = HeapAllocate(0x160, 0x10, true);
    SceneObj* extra = mem ? FUN_141cd5a70(mem) : 0;
    extra->SetFadeNode();
    DAT_14609a030.Set(extra);
    shadow->SetAt(5, extra);

    SceneObj* first = DAT_145aa4358->GetAt(0);
    first->translate[0] = 0.0f;
    first->translate[1] = 0.0f;
    first->translate[2] = 128.0f;

    UpdateData data;
    FUN_141ba3be0(DAT_145aa4358, &data);
}
}   // namespace f4m_140d37db0
