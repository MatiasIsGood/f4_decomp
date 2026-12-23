// src/f4staging/f4blk_140190000_b_o2_mbsscraparray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x14019b3f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14019b3f0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern void FUN_141b10d00(BSTArrayBase*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b41e60(BSFixedString*) throw();
extern bool FUN_141b10d50(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned) throw();
extern void FUN_141b114b0(BSScrapArrayAllocator*) throw();

template<class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    explicit BSScrapArray(unsigned reserve) {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, functor, reserve, sizeof(T));
    }
    __forceinline ~BSScrapArray() throw() {
        if (data) {
            T* item = static_cast<T*>(data);
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~T();
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

namespace AnimationSystemUtils {
struct UtilsClipData {
    void* clip;
    void* animation;
    float playbackParameters[3];
    ~UtilsClipData() throw();
};
}

struct EVENT_COLLECT_FILTER {
    unsigned __int64 flags;
    EVENT_COLLECT_FILTER() throw();
};
class TESRace;
class TESBoundObject;
enum SEX : int {};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct __declspec(align(16)) OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};
class TESObjectREFR {
public:
    char referenceState[0xc0];
    OBJ_REFR data;
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    bool IsFurniture() const throw();
    float GetScale() const throw();
};
namespace InteractionUtils {
struct InteractionData {
    BSScrapArray<AnimationSystemUtils::UtilsClipData> clips;
    unsigned __int64 subgraph;
    BSFixedString event;
    const void* idle;
    ~InteractionData() throw() { FUN_141b41e60(&event); }
};
}
extern const NiPoint3 DAT_145c08da0;
extern bool FUN_1403152e0(const TESObjectREFR&) throw();
extern bool FUN_140199140(const TESRace&, SEX, bool, int, unsigned, const TESObjectREFR*, const TESObjectREFR&,
                          const EVENT_COLLECT_FILTER*, BSScrapArray<InteractionUtils::InteractionData>&) throw();
extern bool FUN_140801a40(float, const BSScrapArray<AnimationSystemUtils::UtilsClipData>&, NiPoint3&, NiPoint3&,
                          float&, NiPoint3&, NiPoint3&, NiPoint3&, NiPoint3&) throw();
namespace InteractionUtils {
// src: PC_PDB_2019 0x14019b3f0
bool GetFurnitureExitTranslation(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace,
                                 SEX aInteractingSex, bool abForPlayer, TESObjectREFR& arInteractionRef,
                                 NiPoint3& arTranslationOUT) {
    bool result = false;
    BSScrapArray<InteractionData> exitData(9);
    TESBoundObject* furniture = arInteractionRef.IsFurniture() ? arInteractionRef.GetObjectReference() : 0;
    if (furniture) {
        EVENT_COLLECT_FILTER filter;
        FUN_140199140(arInteractingRace, aInteractingSex, abForPlayer && furniture && FUN_1403152e0(arInteractionRef),
                      2, 0x8b, &arInteractingRef, arInteractionRef, &filter, exitData);
        if (exitData.size) {
            NiPoint3 endRotation(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
            NiPoint3 startVelocity(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
            NiPoint3 endVelocity(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
            NiPoint3 startRotationSpeed(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
            NiPoint3 endRotationSpeed(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
            float fendTime = 0.0f;
            if (FUN_140801a40(arInteractingRef.GetScale(), static_cast<InteractionData*>(exitData.data)->clips,
                              arTranslationOUT, endRotation, fendTime, startVelocity, endVelocity,
                              startRotationSpeed, endRotationSpeed))
                result = true;
        }
    }
    return result;
}
}
}   // namespace f4m_14019b3f0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
