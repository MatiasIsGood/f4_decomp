// src/f4staging/f4blk_140ec0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ec69e0
namespace f4m_140ec69e0 {
// src: PC_PDB_2019 0x140ec69e0

class TESImageSpaceModifier;
class NiAVObject;

class BGSDefaultObjectManager {
public:
    char pad[0x5b0];
    TESImageSpaceModifier* lowHealthIMod;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier*, float, NiAVObject*);
};

extern "C" TESImageSpaceModifier* DAT_145ac7bc8;
extern "C" bool DAT_145ac8ae8;
extern "C" unsigned DAT_145ac8aec;
extern "C" float DAT_145ac8af0;

extern "C" float DAT_14372a770;
extern "C" float DAT_14372a788;
extern "C" float DAT_1437961b0;
extern "C" float DAT_143796198;
extern "C" float DAT_142c48d60;

void FireLowHealthIMod(float afHealthPct)
{
    if (!DAT_145ac7bc8)
        DAT_145ac7bc8 = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().lowHealthIMod;

    unsigned guard = DAT_145ac8aec;
    bool shouldFlerp;
    if (!(guard & 1)) {
        guard |= 1;
        DAT_145ac8aec = guard;
        shouldFlerp = (DAT_14372a770 != DAT_14372a788) && (DAT_1437961b0 != DAT_143796198);
        DAT_145ac8ae8 = shouldFlerp;
    } else {
        shouldFlerp = DAT_145ac8ae8;
    }

    float ratio;
    if (!(guard & 2)) {
        guard |= 2;
        DAT_145ac8aec = guard;
        ratio = shouldFlerp ? (DAT_1437961b0 - DAT_143796198) / (DAT_14372a788 - DAT_14372a770)
                            : DAT_142c48d60;
        DAT_145ac8af0 = ratio;
    } else {
        ratio = DAT_145ac8af0;
    }

    if (DAT_145ac7bc8) {
        float value = DAT_1437961b0;
        if (shouldFlerp) {
            if (afHealthPct > DAT_14372a770)
                afHealthPct = DAT_14372a770;
            else if (afHealthPct < DAT_14372a788)
                afHealthPct = DAT_14372a788;
            value = (afHealthPct - DAT_14372a770) * ratio + DAT_143796198;
        }
        ImageSpaceModifierInstanceForm::Trigger(DAT_145ac7bc8, value, 0);
    }
}
}   // namespace f4m_140ec69e0
