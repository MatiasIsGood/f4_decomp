// src/f4staging/f4blk_140190000_b_f4_mbsscraparray-bstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x14019bb20
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14019bb20 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class TESObjectREFR { public: float GetScale() const; };
class TESRace;
enum SEX : int;
class BGSKeyword : public TESForm {};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {};
namespace BSStringPool { class Entry; }
class BSFixedString {
public:
    BSStringPool::Entry* pData;
    ~BSFixedString();
};
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    explicit BSTArray(unsigned reserve) {
        InitialReserve(BSTArrayAllocatorFunctor<A>(this), reserve, sizeof(T));
    }
    ~BSTArray() { Clear(true); }
    void Clear(bool freeMemory) {
        if (data) {
            DestructItems(0, size);
            if (freeMemory)
                Deallocate();
            size = 0;
        }
    }
    void DestructItems(unsigned start, unsigned count) {
        T* item = static_cast<T*>(data) + start;
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
};
namespace BGSMod { namespace Template {
struct Item;
class Items : public BaseFormComponent { BSTArray<Item*, BSTArrayHeapAllocator> ItemA; };
}}
class BGSPreviewTransform : public BaseFormComponent { class BGSTransform* pTransform; };
class BGSSoundTagComponent : public BaseFormComponent {};
class TESBoundObject : public TESForm {
    struct { short BoundMin[3], BoundMax[3]; } BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};
class TESFullName : public BaseFormComponent { BSFixedString strFullName; };
class TESModel : public BaseFormComponent {
    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    unsigned* pAddonsA;
    unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};
class BGSModelMaterialSwap : public TESModel {
    class BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};
class BGSDestructibleObjectForm : public BaseFormComponent { class DestructibleObjectData* pData; };
class BGSOpenCloseForm { public: virtual ~BGSOpenCloseForm(); };
class TESObjectACTI : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap,
                      public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm {};
class TESFurniture : public TESObjectACTI {};
template<class T> class BSTSingletonImplicit { public: static T& QInstance(); };
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm* pObjectArray[394];
};

struct EVENT_COLLECT_FILTER {
    unsigned AnimationFilter;
    bool bDefaultCheckConditions;
    EVENT_COLLECT_FILTER();
};

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned reserve) : BSTArray<T, BSScrapArrayAllocator>(reserve) {}
};

namespace AnimationSystemUtils {
struct UtilsClipData {
    const struct ClipGeneratorData* pClipData;
    const struct BoundAnimationData* pAnimData;
    float fPlaybackSpeed, fMotionWeight, fCurrentTime;
    ~UtilsClipData();
};
bool GetAnimationEndpoint(float, const BSScrapArray<UtilsClipData>&, NiPoint3&,
                          NiPoint3&, float&, NiPoint3&, NiPoint3&, NiPoint3&, NiPoint3&);
}
class TESIdleForm;
struct SubgraphIdentifier { uint64_t ulIdentifier; };
namespace BGSAnimationSubGraphDataSingleton { enum Role : int; }
extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
namespace InteractionUtils {
struct InteractionData {
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    SubgraphIdentifier Identifier;
    const BSFixedString DynamicAnimationFilename;
    const TESIdleForm& rIdleToPlay;
};
bool CollectInteractionData(const TESRace&, SEX, bool, BGSAnimationSubGraphDataSingleton::Role,
                            unsigned, const TESObjectREFR*, const IKeywordFormBase*,
                            const EVENT_COLLECT_FILTER*, BSScrapArray<InteractionData>&);

// src: PC_PDB_2019 0x14019bb20
bool GetFurnitureExitTranslation(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace,
                                 SEX aInteractingSex, bool abForPlayer, TESFurniture& arFurniture,
                                 NiPoint3& arTranslationOUT) {
    bool result = false;
    BSScrapArray<InteractionData> exitData(9);
    EVENT_COLLECT_FILTER filter;
    bool usePlayerKeyword = false;
    if (abForPlayer) {
        BGSDefaultObjectManager& manager = BGSDefaultObjectManager::QInstance();
        usePlayerKeyword = arFurniture.HasKeyword(static_cast<BGSKeyword*>(manager.pObjectArray[222]), 0);
    }
    CollectInteractionData(arInteractingRace, aInteractingSex, usePlayerKeyword,
                           static_cast<BGSAnimationSubGraphDataSingleton::Role>(2), 0x8b,
                           &arInteractingRef, &arFurniture, &filter, exitData);
    if (exitData.size) {
        NiPoint3 endRotation(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
        NiPoint3 startVelocity(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
        NiPoint3 endVelocity(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
        NiPoint3 startRotationSpeed(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
        NiPoint3 endRotationSpeed(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
        float fendTime = 0.0f;
        float scale = arInteractingRef.GetScale();
        if (AnimationSystemUtils::GetAnimationEndpoint(scale, static_cast<InteractionData*>(exitData.data)->ClipData,
                arTranslationOUT, endRotation, fendTime, startVelocity, endVelocity, startRotationSpeed, endRotationSpeed))
            result = true;
    }
    return result;
}
}
}   // namespace f4m_14019bb20
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
