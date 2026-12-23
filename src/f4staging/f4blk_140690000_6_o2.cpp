// src/f4staging/f4blk_140690000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140696110
namespace f4m_140696110 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140696110 {
    uint8_t unknown0[1];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_140696110(Owner_140696110* p, bool value) { p->value = value; }
}   // namespace f4m_140696110

// @f4 0x140696120
namespace f4m_140696120 {
extern "C" void FUN_1406968e0(void* self, void* a2, void* a3, void* a4, float a5);

extern "C" void FUN_140696120(void* self, void* a2, void* a3, void* a4)
{
    float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x78);
    void* r10 = a4;
    void* p20 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a4) + 0x20);
    void* p8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r10) + 8);
    FUN_1406968e0(a2, reinterpret_cast<uint8_t*>(a3) + 0xD8, p8, p20, value);
}
}   // namespace f4m_140696120

// @f4 0x1406961c0
namespace f4m_1406961c0 {
// src: PC_PDB_2019 0x1406961c0
struct TESObjectTREE;  // src: PDB 1.10.155

struct BSTreeManager  // src: PDB 1.10.155
{
    enum etTreePart  // src: PDB 1.10.155
    {
        TREE_PART_TRUNK,
        TREE_PART_BRANCH,
        TREE_PART_LEAF,
    };

    void SetTreeFlexibility(TESObjectTREE* apBaseTree, float afValue, etTreePart aeTreePart);
};

struct OBJ_TREE  // src: PDB 1.10.155
{
    float fTrunkFlexibility;
    float fBranchFlexibility;
    float fTrunkAmplitude;
    float fFrontAmplitude;
    float fBackAmplitude;
    float fSideAmplitude;
    float fFrontFrequency;
    float fBackFrequency;
    float fSideFrequency;
    float fUnused;
    float fLeafAmplitude;
    float fLeafFrequency;
};

struct TESObjectTREE  // src: PDB 1.10.155
{
    char base[216];
    OBJ_TREE Data;
};

void BSTreeManager::SetTreeFlexibility(TESObjectTREE* apBaseTree, float afValue, etTreePart aeTreePart)  // src: PC_PDB_2019 0x1406961c0
{
    switch (aeTreePart)
    {
    case TREE_PART_TRUNK:
        apBaseTree->Data.fTrunkFlexibility = afValue;
        apBaseTree->Data.fTrunkAmplitude = afValue * 0.1f * 0.4f;
        break;

    case TREE_PART_BRANCH:
    {
        float amplitude = 0.4f;
        apBaseTree->Data.fBranchFlexibility = afValue;
        float value = afValue * 0.1f;
        float frequency = 0.0f;
        float scaled = value * 0.4f;
        if (!(scaled > 0.4f))
        {
            amplitude = scaled;
            if (!(scaled >= 0.0f))
                amplitude = 0.0f;
        }
        apBaseTree->Data.fBackAmplitude = amplitude;
        apBaseTree->Data.fFrontAmplitude = amplitude * 0.75f;
        apBaseTree->Data.fSideAmplitude = amplitude * 0.85f;
        float chosen = 5.0f;
        float frequencyScaled = value * chosen;
        if (frequencyScaled > chosen || (chosen = frequencyScaled, frequencyScaled >= 0.0f))
            frequency = chosen;
        apBaseTree->Data.fFrontFrequency = frequency;
        apBaseTree->Data.fBackFrequency = frequency;
        apBaseTree->Data.fSideFrequency = frequency * 0.8f;
        break;
    }

    case TREE_PART_LEAF:
    {
        float amplitude = 10.0f;
        float value = afValue * 0.1f;
        float frequency = 0.0f;
        float scaled = value * 10.0f;
        if (!(scaled > 10.0f))
        {
            amplitude = scaled;
            if (!(scaled >= 0.0f))
                amplitude = 0.0f;
        }
        float chosen = 5.0f;
        float frequencyScaled = value * chosen;
        if (frequencyScaled > chosen || (chosen = frequencyScaled, frequencyScaled >= 0.0f))
            frequency = chosen;
        apBaseTree->Data.fLeafAmplitude = amplitude;
        apBaseTree->Data.fLeafFrequency = frequency;
        break;
    }
    }
}
}   // namespace f4m_1406961c0

// @f4 0x140696fd0
namespace f4m_140696fd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140696fd0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140696fd0
