#include "f4_common.h"

struct NiNode;
struct NiAVObject;
struct TESObjectREFR;
class RagDollData;

extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char* buffer, unsigned* fence);
void FUN_141b0f2e0(unsigned char* buffer, void* block, bool bForce);
unsigned char FUN_1401e3970(NiNode* node);
void FUN_1401e3b10(RagDollData* data, NiNode* node, unsigned int* boneIndex, bool bInitial);
void* FUN_140042ee0(size_t size);
}

inline void* operator new[](size_t size)
{
    return FUN_140042ee0(size);
}

struct RagDollBone
{
    float values[7];
};

struct NiNodeVTable
{
    void* reserved[4];
    NiNode* (*IsNode_2)(NiAVObject* object);
};

struct NiAVObject
{
    NiNodeVTable* vtable;
};

struct TESObjectREFRVTable
{
    void* reserved[0x460 / 8];
    NiAVObject* (*Get3D)(TESObjectREFR* ref);
};

struct TESObjectREFR
{
    TESObjectREFRVTable* vtable;
};

class __declspec(align(8)) RagDollData
{
public:
    unsigned char iBoneCount;
    unsigned char pad0[7];
    RagDollBone* pBoneArray;
    float pad1[4];

protected:
    void CreateRagDollBoneArray(TESObjectREFR* apRef);
};

void RagDollData::CreateRagDollBoneArray(TESObjectREFR* apRef) // src: PC_PDB_2019 0x1401e3a20
{
    RagDollBone* pBoneArray = this->pBoneArray;
    this->iBoneCount = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(DAT_1438cc980, pBoneArray, false);

    if (apRef == nullptr || apRef->vtable->Get3D(apRef) == nullptr)
        return;

    NiAVObject* model = apRef->vtable->Get3D(apRef);
    NiNode* node;
    if (model != nullptr)
        node = model->vtable->IsNode_2(model);
    else
        node = nullptr;

    unsigned char boneCount = FUN_1401e3970(node);
    this->iBoneCount = boneCount;
    if (boneCount == 0)
        return;

    this->pBoneArray = new RagDollBone[boneCount];
    unsigned int ibone = 0;
    FUN_1401e3b10(this, node, &ibone, true);
}
