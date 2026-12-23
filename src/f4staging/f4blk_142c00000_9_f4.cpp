// src/f4staging/f4blk_142c00000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x142c090d0
namespace f4m_142c090d0 {
// src: PC_PDB_2019 0x142b4b710: fLensFlareFalloffRange. One definition, two functions: its dynamic initializer 0x142b4b710 and its atexit
// destructor 0x142c090d0.
SettingT<INISettingCollection> fLensFlareFalloffRange("fLensFlareFalloffRange:ImageSpace", 256.0f);
}   // namespace f4m_142c090d0

// @f4 0x142c09160
namespace f4m_142c09160 {
// src: PC_PDB_2019 0x142b4b7e0: fDefaultFOV. One definition, two functions: its dynamic initializer 0x142b4b7e0 and its atexit
// destructor 0x142c09160.
SettingT<INISettingCollection> fDefaultFOV("fDefaultFOV:Display", 80.0f);
}   // namespace f4m_142c09160

// @f4 0x142c091d0
namespace f4m_142c091d0 {
// src: PC_PDB_2019 0x142b4b8a0: bDefaultLandscape_WetnessControl_UseScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b4b8a0 and its atexit
// destructor 0x142c091d0.
SettingT<INISettingCollection> bDefaultLandscape_WetnessControl_UseScreenSpaceReflections("bDefaultLandscape_WetnessControl_UseScreenSpaceReflections", true);
}   // namespace f4m_142c091d0

// @f4 0x142c09210
namespace f4m_142c09210 {
// src: PC_PDB_2019 0x142b4b900: fDefaultLandscape_WetnessControl_EnvMapScale. One definition, two functions: its dynamic initializer 0x142b4b900 and its atexit
// destructor 0x142c09210.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_EnvMapScale("fDefaultLandscape_WetnessControl_EnvMapScale", 1.5f);
}   // namespace f4m_142c09210

// @f4 0x142c09250
namespace f4m_142c09250 {
// src: PC_PDB_2019 0x142b4b970: fDefaultLandscape_WetnessControl_FresnelPower. One definition, two functions: its dynamic initializer 0x142b4b970 and its atexit
// destructor 0x142c09250.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_FresnelPower("fDefaultLandscape_WetnessControl_FresnelPower", 0.65f);
}   // namespace f4m_142c09250

// @f4 0x142c09290
namespace f4m_142c09290 {
// src: PC_PDB_2019 0x142b4b9e0: fDefaultLandscape_WetnessControl_Metalness. One definition, two functions: its dynamic initializer 0x142b4b9e0 and its atexit
// destructor 0x142c09290.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_Metalness("fDefaultLandscape_WetnessControl_Metalness", 0.35f);
}   // namespace f4m_142c09290

// @f4 0x142c092d0
namespace f4m_142c092d0 {
// src: PC_PDB_2019 0x142b4ba50: fDefaultLandscape_WetnessControl_SpecMin. One definition, two functions: its dynamic initializer 0x142b4ba50 and its atexit
// destructor 0x142c092d0.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecMin("fDefaultLandscape_WetnessControl_SpecMin", 0.3f);
}   // namespace f4m_142c092d0

// @f4 0x142c09310
namespace f4m_142c09310 {
// src: PC_PDB_2019 0x142b4bac0: fDefaultLandscape_WetnessControl_SpecPowerScale. One definition, two functions: its dynamic initializer 0x142b4bac0 and its atexit
// destructor 0x142c09310.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecPowerScale("fDefaultLandscape_WetnessControl_SpecPowerScale", 2.75f);
}   // namespace f4m_142c09310

// @f4 0x142c09350
namespace f4m_142c09350 {
// src: PC_PDB_2019 0x142b4bb30: fDefaultLandscape_WetnessControl_SpecScale. One definition, two functions: its dynamic initializer 0x142b4bb30 and its atexit
// destructor 0x142c09350.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecScale("fDefaultLandscape_WetnessControl_SpecScale", 0.5f);
}   // namespace f4m_142c09350

// @f4 0x142c09430
namespace f4m_142c09430 {
// src: PC_PDB_2019 0x142b4bcf0: fVatsEffectScanlineFrequency. One definition, two functions: its dynamic initializer 0x142b4bcf0 and its atexit
// destructor 0x142c09430.
SettingT<INISettingCollection> fVatsEffectScanlineFrequency("fVatsEffectScanlineFrequency:VATS", 180.0f);
}   // namespace f4m_142c09430

// @f4 0x142c094f0
namespace f4m_142c094f0 {
// src: PC_PDB_2019 0x142b4bec0: bMeshCombinerMaterialComparison. One definition, two functions: its dynamic initializer 0x142b4bec0 and its atexit
// destructor 0x142c094f0.
SettingT<INISettingCollection> bMeshCombinerMaterialComparison("bMeshCombinerMaterialComparison:Display", false);
}   // namespace f4m_142c094f0

// @f4 0x142c09640
namespace f4m_142c09640 {
// src: PC_PDB_2019 0x142b4c020: bComputeShaderDeferredTiledLighting. One definition, two functions: its dynamic initializer 0x142b4c020 and its atexit
// destructor 0x142c09640.
SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting("bComputeShaderDeferredTiledLighting:Display", true);
}   // namespace f4m_142c09640

// @f4 0x142c09680
namespace f4m_142c09680 {
// src: PC_PDB_2019 0x142b4c080: bForceIgnoreSmoothness. One definition, two functions: its dynamic initializer 0x142b4c080 and its atexit
// destructor 0x142c09680.
SettingT<INIPrefSettingCollection> bForceIgnoreSmoothness("bForceIgnoreSmoothness:Display", false);
}   // namespace f4m_142c09680

// @f4 0x142c096c0
namespace f4m_142c096c0 {
// src: PC_PDB_2019 0x142b4c0e0: bNVGodrays_ForceCasters. One definition, two functions: its dynamic initializer 0x142b4c0e0 and its atexit
// destructor 0x142c096c0.
SettingT<INIPrefSettingCollection> bNVGodrays_ForceCasters("bVolumetricLightingForceCasters:Display", false);
}   // namespace f4m_142c096c0

// @f4 0x142c09700
namespace f4m_142c09700 {
// src: PC_PDB_2019 0x142b4c140: bSinglePassDirShadow. One definition, two functions: its dynamic initializer 0x142b4c140 and its atexit
// destructor 0x142c09700.
SettingT<INIPrefSettingCollection> bSinglePassDirShadow("bSinglePassDirShadow:Display", true);
}   // namespace f4m_142c09700

// @f4 0x142c09740
namespace f4m_142c09740 {
// src: PC_PDB_2019 0x142b4c1a0: bUseAutoDynamicResolution. One definition, two functions: its dynamic initializer 0x142b4c1a0 and its atexit
// destructor 0x142c09740.
SettingT<INISettingCollection> bUseAutoDynamicResolution("bUseAutoDynamicResolution:Display", false);
}   // namespace f4m_142c09740

// @f4 0x142c09780
namespace f4m_142c09780 {
// src: PC_PDB_2019 0x142b4c200: bZPrePass. One definition, two functions: its dynamic initializer 0x142b4c200 and its atexit
// destructor 0x142c09780.
SettingT<INISettingCollection> bZPrePass("bZPrePass:Display", true);
}   // namespace f4m_142c09780

// @f4 0x142c097d0
namespace f4m_142c097d0 {
// src: PC_PDB_2019 0x142b4c280: fBlendSplitDirShadow. One definition, two functions: its dynamic initializer 0x142b4c280 and its atexit
// destructor 0x142c097d0.
SettingT<INIPrefSettingCollection> fBlendSplitDirShadow("fBlendSplitDirShadow:Display", 100.0f);
}   // namespace f4m_142c097d0

// @f4 0x142c09810
namespace f4m_142c09810 {
// src: PC_PDB_2019 0x142b4c2f0: iMaxFocusShadows. One definition, two functions: its dynamic initializer 0x142b4c2f0 and its atexit
// destructor 0x142c09810.
SettingT<INIPrefSettingCollection> iMaxFocusShadows("iMaxFocusShadows:Display", 1);
}   // namespace f4m_142c09810

// @f4 0x142c09850
namespace f4m_142c09850 {
// src: PC_PDB_2019 0x142b4c350: iMaxFocusShadowsDialogue. One definition, two functions: its dynamic initializer 0x142b4c350 and its atexit
// destructor 0x142c09850.
SettingT<INIPrefSettingCollection> iMaxFocusShadowsDialogue("iMaxFocusShadowsDialogue:Display", 4);
}   // namespace f4m_142c09850

// @f4 0x142c09890
namespace f4m_142c09890 {
// src: PC_PDB_2019 0x142b4c3b0: iTiledLightingMinLights. One definition, two functions: its dynamic initializer 0x142b4c3b0 and its atexit
// destructor 0x142c09890.
SettingT<INIPrefSettingCollection> iTiledLightingMinLights("iTiledLightingMinLights:Display", 40);
}   // namespace f4m_142c09890

// @f4 0x142c09d50
namespace f4m_142c09d50 {
// src: PC_PDB_2019 0x142b4ca20: bDisableComputeShaderOnCombinations. One definition, two functions: its dynamic initializer 0x142b4ca20 and its atexit
// destructor 0x142c09d50.
SettingT<INISettingCollection> bDisableComputeShaderOnCombinations("bDisableComputeShaderOnCombinations:General", false);
}   // namespace f4m_142c09d50

// @f4 0x142c09dc0
namespace f4m_142c09dc0 {
// src: PC_PDB_2019 0x142b4caa0: bWarnOnMaterialCollisions. One definition, two functions: its dynamic initializer 0x142b4caa0 and its atexit
// destructor 0x142c09dc0.
SettingT<INISettingCollection> bWarnOnMaterialCollisions("bWarnOnMaterialCollisions:General", false);
}   // namespace f4m_142c09dc0

// @f4 0x142c09f20
namespace f4m_142c09f20 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes, int bManualReset, int bInitialState, const char* lpName);

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }

    ~BSTArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

private:
    void DestructItems(unsigned uiStart, unsigned uiCount);
};

namespace BSMTAManager {
    class RegisterBatchRendererPassTask;
    class RegisterObjectTask;
}

// BSTArray<BSMTAManager::RegisterObjectTask>::DestructItems
void FUN_142861a80(BSTArray<BSMTAManager::RegisterObjectTask>* array, unsigned uiStart, unsigned uiCount);

template <>
inline void BSTArray<BSMTAManager::RegisterObjectTask>::DestructItems(unsigned uiStart, unsigned uiCount)
{
    FUN_142861a80(this, uiStart, uiCount);
}

// An event object that wakes a waiting thread.
class BSEventFlag {
public:
    BSEventFlag() { hEvent = CreateEventA(0, 0, 0, 0); }
    ~BSEventFlag() { CloseHandle(hEvent); }

    void* hEvent;
};

namespace BSMTAManager {
    // The work queued for one render job.
    struct JobData {
        BSTArray<RegisterBatchRendererPassTask> BatchRendererPassTaskA;
        BSTArray<RegisterObjectTask> ObjectTaskA;
        BSEventFlag Event;
    };

    void dynamic_atexit_destructor_for_JobDataA();
}

// BSMTAManager::JobDataA, one entry per render job.
extern BSMTAManager::JobData DAT_146723aa0[3];

// The exit-time destructor the compiler writes for the JobDataA array: the entries are destroyed from the
// last to the first.
// src: PC_PDB_2019 0x142c09f20
void BSMTAManager::dynamic_atexit_destructor_for_JobDataA()
{
    JobData* pEntry = DAT_146723aa0 + 3;
    int iIndex = 2;
    do {
        --pEntry;
        pEntry->~JobData();
    } while (--iIndex >= 0);
}
}   // namespace f4m_142c09f20
