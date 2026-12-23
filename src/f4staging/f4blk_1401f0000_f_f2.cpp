// src/f4staging/f4blk_1401f0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <math.h>

// @f4 0x1401ffdb0
namespace f4m_1401ffdb0 {
extern "C" float DAT_142c48d60;
extern "C" float DAT_1436dbbe8;

class TESBoundObject : public TESForm {};
class BGSComponent : public TESForm {};

class TESObjectREFR
{
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    unsigned int GetComponentItemCount(BGSComponent* apComponent, bool abIncludeScrap) const;
};

struct lambda_0c7c8bb89cd00506b9e868a4b338ae87
{
    const bool& useScaledCount;
    TESObjectREFR* const& inventory;
    unsigned char& hasMaterials;
    unsigned int& buildLimit;

    unsigned int operator()(TESForm* apForm, unsigned int auiCount) const;
};

// src: PC_PDB_2019 0x1401ffdb0
unsigned int lambda_0c7c8bb89cd00506b9e868a4b338ae87::operator()(TESForm* apForm, unsigned int auiCount) const
{
    unsigned int requiredCount;
    if (useScaledCount) {
        float minimum = DAT_142c48d60;
        float scaledCount = static_cast<float>(auiCount) * DAT_1436dbbe8;
        if (scaledCount >= minimum)
            minimum = scaledCount;
        requiredCount = static_cast<unsigned int>(minimum);
    } else {
        requiredCount = auiCount;
    }

    const unsigned int unavailable = 0;
    if (apForm && requiredCount) {
        unsigned int availableCount = unavailable;
        if (apForm->IsBoundObject()) {
            TESObjectREFR* container = inventory;
            availableCount = container->GetInventoryObjectCount(static_cast<TESBoundObject*>(apForm));
        }
        const unsigned char componentFormType = 8;
        if (apForm->cFormType == componentFormType)
            availableCount += inventory->GetComponentItemCount(static_cast<BGSComponent*>(apForm), true);

        if (availableCount < requiredCount) {
            hasMaterials = static_cast<unsigned char>(unavailable);
        } else {
            const float ratio = static_cast<float>(availableCount) / static_cast<float>(requiredCount);
            unsigned int affordable = static_cast<unsigned int>(floorf(ratio));
            if (buildLimit < affordable)
                affordable = buildLimit;
            buildLimit = affordable;
        }
    }
    return hasMaterials != unavailable;
}
}   // namespace f4m_1401ffdb0

// @f4 0x1401fff50
namespace f4m_1401fff50 {
extern float DAT_1436dbd20;
extern float DAT_142c48d60;
extern float DAT_1436dbd50;
extern float DAT_1436dbd38;

float FUN_1401fff50(float value)
{
    float limit = DAT_1436dbd20 * DAT_1436dbd20;
    float t = value;
    if (!(value < limit))
        t = limit;
    float f;
    if (limit != 0.0f)
        f = DAT_142c48d60 - (limit - t) / limit;
    else
        f = DAT_142c48d60;
    return (DAT_1436dbd50 - DAT_1436dbd38) * f + DAT_1436dbd38;
}
}   // namespace f4m_1401fff50
