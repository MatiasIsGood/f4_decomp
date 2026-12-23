// src/f4staging/f4blk_140320000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140321bf0
namespace f4m_140321bf0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Cell's temporary loading data, stored in thread-local storage.  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;

struct TESObjectREFR;  // src: PDB 1.10.155

// NiNode vtable order, only the slots this function calls are named.  // src: PDB 1.10.155
struct NiNode
{
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual NiNode* IsNode_2() { return nullptr; }  // slot 4, +0x20
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void AttachChild(NiNode* child, bool firstAvail) {}  // slot 58, +0x1d0
};

// BaseFormComponent  // src: PDB 1.10.155
struct BaseFormComponent
{
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
};

// TESModel  // src: PDB 1.10.155
struct TESModel : BaseFormComponent
{
    virtual const char* GetModel() { return nullptr; }  // slot 7, +0x38

    const char* cModel;         // BSFixedString
    void* pTextures;
    void* pMaterials;
    void* pAddons;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

// BGSModelMaterialSwap  // src: PDB 1.10.155
struct BGSModelMaterialSwap : TESModel
{
    void* pSwapForm;                // 0x30
    float fColorRemappingIndex;     // 0x38
};

// Stand-in for TESBoundAnimObject and the rest of the primary base chain; the
// BGSModelMaterialSwap base sits at +0x68.  // src: PDB 1.10.155
struct TESBoundAnimObject
{
    virtual void v00() {}
    char pad[0x60];
};

// TESObjectLIGH  // src: PDB 1.10.155
struct TESObjectLIGH : TESBoundAnimObject, BGSModelMaterialSwap
{
    NiNode* LoadGraphics(TESObjectREFR* apRef);
};

NiNode* FUN_140323bb0(TESObjectLIGH* self, TESObjectREFR* apRef);  // TESObject::LoadGraphics  // src: PDB 1.10.155
NiNode* FUN_141b98920(NiNode* self, unsigned int numChildren);     // NiNode::NiNode  // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, unsigned __int64 size, unsigned int align, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
void FUN_141b0f450(void* cbuffer, unsigned int* fence);             // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// Saves the thread-local tag on construction and restores it on destruction.  // src: PDB 1.10.155
struct Marker
{
    int saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x64; }
    ~Marker() { DAT_146a8c9c0 = saved; }
};

// Loads the light's model graph; an empty model name yields a bare root node.  // src: PDB 1.10.155
NiNode* TESObjectLIGH::LoadGraphics(TESObjectREFR* apRef)
{
    Marker marker;

    NiNode* graphics;
    NiNode* result;
    if (strlen(GetModel()) != 0)
    {
        graphics = FUN_140323bb0(this, apRef);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(DAT_1438cc980, 0x140, 0x10, true);
        if (memory != nullptr)
            graphics = FUN_141b98920((NiNode*)memory, 0);
        else
        {
            result = nullptr;
            goto done;
        }
    }

    if (graphics != nullptr && graphics->IsNode_2() == nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(DAT_1438cc980, 0x140, 0x10, true);
        NiNode* wrapper;
        if (memory != nullptr)
            wrapper = FUN_141b98920((NiNode*)memory, 0);
        else
            wrapper = nullptr;
        wrapper->AttachChild(graphics, true);
        result = wrapper;
    }
    else
    {
        result = graphics;
    }

done:
    return result;
}
}   // namespace f4m_140321bf0
