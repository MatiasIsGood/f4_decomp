// src/f4staging/f4blk_140510000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <ctype.h>
#include <intrin.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x1405195c0
namespace f4m_1405195c0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class NiAVObject;

// src: PC_PDB_2019 0x1405195c0
class TESObjectREFR {
public:
    NiAVObject* Get3D() const
    {
        // src: reasoned from the virtual dispatch for the reference's 3D.
        const size_t get3DSlot = 140;
        typedef NiAVObject* (*Get3DFunction)(const TESObjectREFR*);
        return reinterpret_cast<Get3DFunction>(virtualFunctions[get3DSlot])(this);
    }

private:
    typedef void (*VirtualFunction)();
    const VirtualFunction* virtualFunctions;
};

// src: PC_PDB_2019 0x1404e37d0
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned int&,
                                TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool VatsTarget(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                           Script*, ScriptLocals*, float&, unsigned int&);
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0f2e0
class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned);
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern void* AllocateDefaultAlignedBytes(size_t size);

// src: PC_PDB_2019 0x1401e7d70
class VatsEffectTarget {
public:
    ~VatsEffectTarget();
    void HighlightPart(unsigned int segment);
    void HighlightPart(unsigned int segment, unsigned int subsegment);

    // src: reasoned from the intrusive ownership operations.
    long refCount;
};

extern "C" VatsEffectTarget* FUN_1401e7d70(void* storage, NiAVObject* object);

// src: PC_PDB_2019 0x1401e83e0
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }

    void Release()
    {
        T* target = object;
        if (target && _InterlockedDecrement(&target->refCount) == 0) {
            target->~T();
            MemoryManager::GetSingleton()->Deallocate(target, false);
        }
    }

    T* operator->() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019 0x1401e83e0
class VatsEffectControl {
public:
    static void ClearTargets();
    static void Disable(bool);
    static void Enable(bool, bool);
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>&);
};

// src: PC_PDB_2019 0x141262e90
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern "C" ConsoleLog* DAT_1458e0ae0;

// src: PC_PDB_2019 0x1405195c0
bool Script::VatsTarget(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                        ScriptLocals* apScriptLocals, float&, unsigned int& auiOffset)
{
    char input[512];
    input[0] = '\0';
    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                                         apContainer, apScript, apScriptLocals, input))
        return false;

    if (strcmp(input, "disable") == 0) {
        VatsEffectControl::ClearTargets();
        VatsEffectControl::Disable(true);
        return true;
    }

    if (apRefObject) {
        NiAVObject* object = apRefObject->Get3D();
        if (object) {
            // src: reasoned from the target allocator's object size.
            const size_t targetSize = 0xa8;
            if (strcmp(input, "on") == 0 ||
                strcmp(input, "") == 0) {
                void* storage = AllocateDefaultAlignedBytes(targetSize);
                BSTSmartPointer<VatsEffectTarget> sptarget(
                    storage ? FUN_1401e7d70(storage, object) : nullptr);
                VatsEffectControl::AddTarget(sptarget);
                VatsEffectControl::Enable(true, false);
                sptarget.Release();
            } else if (strcmp(input, "off") == 0) {
                VatsEffectControl::Disable(true);
                return true;
            } else if (isdigit(static_cast<unsigned char>(input[0]))) {
                VatsEffectControl::ClearTargets();
                void* storage = AllocateDefaultAlignedBytes(targetSize);
                BSTSmartPointer<VatsEffectTarget> sptarget(
                    storage ? FUN_1401e7d70(storage, object) : nullptr);
                char* separator = strchr(input, '.');
                if (separator) {
                    *separator = '\n';
                    unsigned int segment = static_cast<unsigned int>(atoi(input));
                    unsigned int subsegment = static_cast<unsigned int>(atoi(separator + 1));
                    sptarget->HighlightPart(segment, subsegment);
                    DAT_1458e0ae0->PrintLine("Highlighting segment %u, subsegment %u.", segment,
                                           subsegment);
                } else {
                    unsigned int segment = static_cast<unsigned int>(atoi(input));
                    sptarget->HighlightPart(segment);
                    DAT_1458e0ae0->PrintLine("Highlighting segment %u.", segment);
                }
                VatsEffectControl::AddTarget(sptarget);
                VatsEffectControl::Enable(true, false);
                sptarget.Release();
            } else {
                DAT_1458e0ae0->PrintLine("Unknown vats target command.");
            }
        } else {
            DAT_1458e0ae0->PrintLine("Could not get 3D.");
        }
    } else {
        DAT_1458e0ae0->PrintLine("Pick a ref first.");
    }
    return true;
}
}   // namespace f4m_1405195c0

// @f4 0x1405198e0
namespace f4m_1405198e0 {
// Console command that controls screen-space ambient occlusion: "on", "off", "default",
// "debug", "blur" or a lighting strength, followed by optional radius and blur sigma.
// Prints the current settings when the effect is active.

struct ScriptParameter;
struct ScriptData;
struct ObjectReference;
struct Script;
struct ScriptLocals;
struct ConsoleLog;

struct AmbientOcclusionShader {
    virtual void EffectOperation0();
    virtual void EffectOperation1();
    virtual void EffectOperation2();
    virtual void EffectOperation3();
    virtual void EffectOperation4();
    virtual void EffectOperation5();
    virtual void EffectOperation6();
    virtual void EffectOperation7();
    virtual bool IsActive();
    bool enabled;   // 08
};

struct ShaderState {
    uint8_t effectSlots[0x228];
    AmbientOcclusionShader* ambientOcclusion;   // 228
};

struct ShaderManager {
    void* vtable;          // 00
    void* renderer;        // 08
    void* shaderTable;     // 10
    ShaderState* state;   // 18
};

extern ShaderManager* DAT_1467220e8;
extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9d030[];   // usage text

extern bool DAT_1438c98a8;    // blur pass enabled
extern float DAT_1438c98b8;   // default lighting strength
extern float DAT_1438c98d0;   // default radius
extern float DAT_1438c98e8;   // default blur sigma
extern float DAT_146723bb8;   // lighting strength
extern float DAT_146723bbc;   // radius
extern float DAT_146723bc0;   // blur sigma

bool FUN_1404e37d0(const ScriptParameter* parameters, const ScriptData* data, uint32_t* offset, ObjectReference* object,
                   ObjectReference* container, Script* script, ScriptLocals* locals, ...);
bool FUN_140ae6b50();
void FUN_140ae6b70(bool enable, int32_t unused, int32_t channel);
void FUN_141262e90(ConsoleLog* log, const char* format, ...);
bool FUN_14286ab50(float sigma);

bool FUN_1405198e0(const ScriptParameter* parameters, const ScriptData* data, ObjectReference* object,
                   ObjectReference* container, Script* script, ScriptLocals* locals, double* result, uint32_t* offset)
{
    char mode[512];
    char radius[512];
    char sigma[512];
    char strength[512];
    sigma[0] = 0;
    radius[0] = 0;
    strength[0] = 0;
    mode[0] = 0;
    if (parameters && !FUN_1404e37d0(parameters, data, offset, object, container, script, locals, mode, strength, radius, sigma))
        return false;

    AmbientOcclusionShader* shader = DAT_1467220e8->state->ambientOcclusion;
    if (strcmp(mode, "") == 0) {
        FUN_141262e90(DAT_1458e0ae0, DAT_142c9d030);
    } else {
        if (strcmp(mode, "on") == 0) {
            shader->enabled = true;
            FUN_141262e90(DAT_1458e0ae0, "SSAO is now ON.");
        } else if (strcmp(mode, "off") == 0) {
            shader->enabled = false;
            FUN_141262e90(DAT_1458e0ae0, "SSAO is now OFF.");
        } else if (strcmp(mode, "default") == 0) {
            DAT_146723bb8 = DAT_1438c98b8;
            DAT_146723bbc = DAT_1438c98d0;
            FUN_14286ab50(DAT_1438c98e8);
        } else if (strcmp(mode, "debug") == 0) {
            FUN_140ae6b70(!FUN_140ae6b50(), 0, 0x25);
        } else if (strcmp(mode, "blur") == 0) {
            DAT_1438c98a8 = !DAT_1438c98a8;
        } else {
            DAT_146723bb8 = static_cast<float>(atof(mode));
        }
        if (strcmp(radius, "") != 0)
            DAT_146723bbc = static_cast<float>(atof(radius));
        if (strcmp(sigma, "") != 0) {
            float value = static_cast<float>(atof(sigma));
            if (!FUN_14286ab50(value))
                FUN_141262e90(DAT_1458e0ae0, "Blur sigma of %f is too high; reverting to %f.", value, DAT_146723bc0);
        }
    }
    if (shader->IsActive())
        FUN_141262e90(DAT_1458e0ae0, "Lighting Strength = %f, Radius = %f, Sigma = %f", DAT_146723bb8, DAT_146723bbc, DAT_146723bc0);
    return true;
}
}   // namespace f4m_1405198e0

// @f4 0x140519c30
namespace f4m_140519c30 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool ToggleSAO(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                          TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                          unsigned int& auiOffset);
};

class ImageSpaceEffect {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual bool IsActive();

    bool bActive;
};

class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
    void ToggleSAO();
    void ActivateDownsample2X();
    void ActivateFullResolution();
};

class ImageSpaceManager {
public:
    unsigned char Pad00[0x18];
    ImageSpaceEffect** ppEffects;
};

namespace Interface3D {
class Renderer {
public:
    static bool Offscreen_QDebugMode();
    static void Offscreen_SetDebugMode(bool abEnable, bool abSecondary, unsigned int auiMode);
};
}

extern ConsoleLog* DAT_1458e0ae0;
extern ImageSpaceManager* DAT_1467220e8;
extern bool DAT_146723be0;
extern bool DAT_1438c9930;
extern float DAT_146732934;
extern float DAT_14673293c;
extern float DAT_146732938;

// src: PC_PDB_2019 0x140519c30
bool Script::ToggleSAO(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                       TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                       unsigned int& auiOffset)
{
    char param1[512];
    char input[512];
    char param0[512];
    char param2[512];
    param0[0] = param1[0] = param2[0] = input[0] = '\0';
    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                                         apScriptLocals, param0, param1, param2, input))
        return false;

    ImageSpaceManager* pManager = DAT_1467220e8;
    ImageSpaceEffect* pSAO = pManager->ppEffects[70];
    ImageSpaceEffectScalableAmbientObscuranceCS* pSAOCS =
        static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(pManager->ppEffects[71]);
    if (!strcmp(param0, "")) {
        DAT_1458e0ae0->PrintLine("\nsao - Scalable ambient obscurance settings\nsao [on | off]\nsao default\nsao z\nsao raw\nsao final\nsao [Radius] [Bias] [Intensity]");
    } else {
        if (!strcmp(param0, "on")) {
            pSAOCS->ToggleSAO();
            DAT_1458e0ae0->PrintLine("SAO CS is now ON.");
        } else if (!strcmp(param0, "off")) {
            pSAO->bActive = false;
            pSAOCS->ToggleSAO();
            DAT_1458e0ae0->PrintLine("SAO is now OFF.");
        } else if (!strcmp(param0, "async")) {
            DAT_146723be0 = !DAT_146723be0;
            if (DAT_146723be0)
                DAT_1458e0ae0->PrintLine("SSAO is now async.");
            else
                DAT_1458e0ae0->PrintLine("SSAO is now direct");
        } else if (!strcmp(param0, "cs")) {
            bool bActive = pSAOCS->IsActive();
            pSAO->bActive = bActive;
            pSAOCS->bActive = !bActive;
            DAT_1458e0ae0->PrintLine("SAO CS is now %s.", bActive ? "off" : "on");
        } else if (!strcmp(param0, "z")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x28);
        } else if (!strcmp(param0, "z1")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x2a);
        } else if (!strcmp(param0, "z2")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x2b);
        } else if (!strcmp(param0, "z3")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x2c);
        } else if (!strcmp(param0, "raw")) {
            if (!DAT_1438c9930)
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x34);
            else
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x37);
        } else if (!strcmp(param0, "final")) {
            if (!DAT_1438c9930)
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x25);
            else
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x27);
        } else if (!strcmp(param0, "downscaled")) {
            DAT_1438c9930 = !DAT_1438c9930;
            if (DAT_1438c9930) {
                static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(pManager->ppEffects[71])->ActivateDownsample2X();
                DAT_1458e0ae0->PrintLine("Downscale on");
            } else {
                static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(pManager->ppEffects[71])->ActivateFullResolution();
                DAT_1458e0ae0->PrintLine("Downscale off");
            }
        } else if (!strcmp(param0, "intensity") && strcmp(param1, "")) {
            DAT_146732938 = (float)atof(param2);
        } else {
            DAT_146732934 = (float)atof(param0);
        }
        if (strcmp(param1, ""))
            DAT_14673293c = (float)atof(param1);
        if (strcmp(param2, ""))
            DAT_146732938 = (float)atof(param2);
    }
    if (pSAO->IsActive())
        DAT_1458e0ae0->PrintLine("SAO activated.\n Radius = %f, Bias = %f, Intensity = %f", DAT_146732934, DAT_14673293c, DAT_146732938);
    return true;
}
}   // namespace f4m_140519c30
