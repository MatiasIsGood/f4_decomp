// src/f4staging/f4blk_1407f0000_f_f4_mbsfixedstring-bsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"

// @f4 0x1407ff980
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1407ff980 {
namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}
// AnimationSystemUtils::GetClipInfoFromEvent: the clip that plays an animation event on a reference, if the event
// would change the reference's animation state. Bases and the string handle are the shared headers; the animation
// singletons, the behavior root record, the scrap array body and its iterator are declared here (not in include/ yet).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
class ClipGeneratorData;
class BoundAnimationData;

// A behavior graph's subgraph: one interned string handle, copied and compared as a whole (8 bytes).
struct SubgraphIdentifier
{
    BSStringPool::Entry* subGraphName;
};

// One behavior root of a reference, as TESObjectREFR::GetBehaviorRootData collects them (32 bytes).
struct BGSBehaviorRootData
{
    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

// An iterator over the array's items: the position as a bare item pointer.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : m_pItem(apItem) {}
    T& operator*() const { return *m_pItem; }
    BSTArrayIterator& operator++() { ++m_pItem; return *this; }
    bool operator!=(const BSTArrayIterator& arRHS) const { return m_pItem != arRHS.m_pItem; }

    T* m_pItem;
};

// A scrap-heap array: the allocator's block, then the element count (BSTArray<T, BSScrapArrayAllocator>).
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}

    void Reserve(uint32_t auiCount)
    {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T));
    }

    void Destroy(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
    void Clear()
    {
        if (this->data)
        {
            Destroy(0, size);
            this->Deallocate();
            size = 0;
        }
    }
    ~BSScrapArray()
    {
        Clear();
    }

    typedef BSTArrayIterator<T> iterator;
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(this->data) + size); }
    template <class Fn>
    void ForEach(const Fn& aFunc)
    {
        for (iterator it = begin(), last = end(); it != last; ++it)
        {
            if (aFunc(*it) != BSContainer::kContinue)
                break;
        }
    }
};

// The lookup of the clip generator (behavior graph) an event of a subgraph plays on.
namespace AnimationEventLookupSingleton
{
    bool GetClipGeneratorForEvent(const BSFixedString& arEventName, const BSFixedString& arSubGraphName, BSFixedString& arClipGeneratorName);
}

class AnimationClipDataSingleton
{
public:
    // A found clip: its generator data and its bound animation data (16 bytes).
    class AnimationClipData
    {
    public:
        AnimationClipData() : pClipData(0), pAnimData(0) {}
        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
    };

    bool GetClipInformation(const SubgraphIdentifier& arSubgraph, const BSFixedString& arClipGeneratorName, AnimationClipData& arClipData) const;
};

extern AnimationClipDataSingleton* DAT_1458d0770;   // AnimationClipDataSingleton::pinstanceS
namespace AnimationSystemUtils
{
    // The clip data handed back to the caller (32 bytes).
    struct UtilsClipData
    {
        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
        float fPlaybackSpeed;
        float fMotionWeight;
        float fCurrentTime;
    };

    bool WillEventChangeState(const TESObjectREFR& arObjectToCheck, const BSFixedString& arEventName);

    // The reference's own virtual slots this function reaches. The shared TESObjectREFR carries no slot list yet; in the
    // reference's table GetBehaviorRootData is slot 151 (the slots before it are named where the symbol map knows them).
    class TESObjectREFRSlotList : public TESObjectREFR
    {
    public:
        virtual void unresolved_vfunc_74();   // TESObjectREFR::Predestroy
        virtual void unresolved_vfunc_75();
        virtual void unresolved_vfunc_76();   // TESObjectREFR::GetEditorLocation
        virtual void unresolved_vfunc_77();   // TESObjectREFR::GetEditorLocation
        virtual void unresolved_vfunc_78();
        virtual void unresolved_vfunc_79();
        virtual void unresolved_vfunc_80();   // TESObjectREFR::Update3DPosition
        virtual void unresolved_vfunc_81();   // TESObjectREFR::UpdateSoundCallBack
        virtual void unresolved_vfunc_82();
        virtual void unresolved_vfunc_83();
        virtual void unresolved_vfunc_84();
        virtual void unresolved_vfunc_85();
        virtual void unresolved_vfunc_86();
        virtual void unresolved_vfunc_87();
        virtual void unresolved_vfunc_88();
        virtual void unresolved_vfunc_89();
        virtual void unresolved_vfunc_90();
        virtual void unresolved_vfunc_91();
        virtual void unresolved_vfunc_92();
        virtual void unresolved_vfunc_93();
        virtual void unresolved_vfunc_94();   // TESObjectREFR::UpdateInDialogue
        virtual void unresolved_vfunc_95();
        virtual void unresolved_vfunc_96();
        virtual void unresolved_vfunc_97();   // TESObjectREFR::StopCurrentDialogue
        virtual void unresolved_vfunc_98();   // TESObjectREFR::FadeCurrentDialogue
        virtual void unresolved_vfunc_99();
        virtual void unresolved_vfunc_100();
        virtual void unresolved_vfunc_101();  // TESObjectREFR::SetActorCause
        virtual void unresolved_vfunc_102();
        virtual void unresolved_vfunc_103();
        virtual void unresolved_vfunc_104();  // TESObjectREFR::GetActorHeightOrRefBound
        virtual void unresolved_vfunc_105();
        virtual void unresolved_vfunc_106();
        virtual void unresolved_vfunc_107();  // TESObjectREFR::SetStartingPosition
        virtual void unresolved_vfunc_108();  // TESObjectREFR::UpdateRefLight
        virtual void unresolved_vfunc_109();  // TESObjectREFR::RemoveItem
        virtual void unresolved_vfunc_110();
        virtual void unresolved_vfunc_111();
        virtual void unresolved_vfunc_112();
        virtual void unresolved_vfunc_113();
        virtual void unresolved_vfunc_114();
        virtual void unresolved_vfunc_115();  // TESObjectREFR::SendContainerChangedEvent
        virtual void unresolved_vfunc_116();
        virtual void unresolved_vfunc_117();  // TESObjectREFR::RemoveAllObjectsWorn
        virtual void unresolved_vfunc_118();  // TESObjectREFR::PostRemoveWornObject
        virtual void unresolved_vfunc_119();
        virtual void unresolved_vfunc_120();
        virtual void unresolved_vfunc_121();
        virtual void unresolved_vfunc_122();  // TESObjectREFR::AddObjecttoContainer
        virtual void unresolved_vfunc_123();  // TESObjectREFR::GetLookingAtLocation
        virtual void unresolved_vfunc_124();  // TESObjectREFR::GetMagicCaster
        virtual void unresolved_vfunc_125();  // TESObjectREFR::GetMagicTarget
        virtual void unresolved_vfunc_126();
        virtual void unresolved_vfunc_127();
        virtual void unresolved_vfunc_128();
        virtual void unresolved_vfunc_129();
        virtual void unresolved_vfunc_130();
        virtual void unresolved_vfunc_131();
        virtual void unresolved_vfunc_132();  // TESObjectREFR::DetachHavok
        virtual void unresolved_vfunc_133();  // TESObjectREFR::InitHavok
        virtual void unresolved_vfunc_134();  // TESObjectREFR::Load3D
        virtual void unresolved_vfunc_135();  // TESObjectREFR::Release3DRelatedData
        virtual void unresolved_vfunc_136();  // TESObjectREFR::Set3D
        virtual void unresolved_vfunc_137();  // TESObjectREFR::ShouldBackgroundClone
        virtual void unresolved_vfunc_138();
        virtual void unresolved_vfunc_139();  // TESObjectREFR::Get3D
        virtual void unresolved_vfunc_140();  // TESObjectREFR::Get3D
        virtual void unresolved_vfunc_141();
        virtual void unresolved_vfunc_142();
        virtual void unresolved_vfunc_143();
        virtual void unresolved_vfunc_144();  // TESObjectREFR::GetTESModel
        virtual void unresolved_vfunc_145();
        virtual void unresolved_vfunc_146();  // TESObjectREFR::GetPhysicsTransform
        virtual void unresolved_vfunc_147();  // TESObjectREFR::GetBoundMin
        virtual void unresolved_vfunc_148();  // TESObjectREFR::GetBoundMax
        virtual void unresolved_vfunc_149();
        virtual void unresolved_vfunc_150();
        virtual bool GetBehaviorRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData>& arBehaviorRoots) const;   // slot 151
    };

    // src: PC_PDB_2019 0x1407ff980
    bool GetClipInfoFromEvent(const TESObjectREFR& arObjectToCheck, const BSFixedString& arEventName, UtilsClipData& arClipData)
    {
        bool bResult = false;
        BSScrapArray<BGSBehaviorRootData> rootDataA;
        rootDataA.Reserve(16);
        if (static_cast<const TESObjectREFRSlotList&>(arObjectToCheck).GetBehaviorRootData(true, rootDataA))
        {
            rootDataA.ForEach([&](const BGSBehaviorRootData& arRootData) -> BSContainer::ForEachResult
            {
                BSFixedString clipGeneratorName;
                AnimationClipDataSingleton::AnimationClipData clipData;
                bResult = AnimationEventLookupSingleton::GetClipGeneratorForEvent(arRootData.BehaviorRootFilename, arEventName, clipGeneratorName)
                    && DAT_1458d0770->GetClipInformation(arRootData.Identifier, clipGeneratorName, clipData);
                if (bResult)
                {
                    arClipData.fMotionWeight = 1.0f;
                    arClipData.fPlaybackSpeed = 1.0f;
                    arClipData.pClipData = clipData.pClipData;
                    arClipData.fCurrentTime = 0.0f;
                    arClipData.pAnimData = clipData.pAnimData;
                }
                return bResult ? BSContainer::kAbort : BSContainer::kContinue;
            });
            if (bResult && WillEventChangeState(arObjectToCheck, arEventName))
                return true;
        }
        return false;
    }
}
}   // namespace f4m_1407ff980
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
