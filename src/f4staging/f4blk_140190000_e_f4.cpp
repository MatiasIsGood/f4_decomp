// src/f4staging/f4blk_140190000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x14019e140
namespace f4m_14019e140 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class ClipGeneratorData;
class BoundAnimationData;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14019e140Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& aRHS);

    const char* data;
};

namespace AnimationClipDataSingleton {

// The clip and animation data of one animation.  src: PC_PDB_2019 AnimationClipDataSingleton::AnimationClipData
struct AnimationClipData {
    AnimationClipData(const AnimationClipData& aRHS) : pClipData(aRHS.pClipData), pAnimData(aRHS.pAnimData) {}

    const ClipGeneratorData* pClipData;
    const BoundAnimationData* pAnimData;
};

}

// Names a behaviour sub-graph.  src: PC_PDB_2019 SubgraphIdentifier
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

namespace InteractionUtils {

// One animation usable in a combat interaction.  src: PC_PDB_2019 InteractionUtils::InteractionCombatData
struct InteractionCombatData {
    InteractionCombatData(const AnimationClipDataSingleton::AnimationClipData& aClipData, const SubgraphIdentifier& aIdentifier,
                          const BSFixedString& aEventName, bool abMotionDriven)
        : ClipData(aClipData), Identifier(aIdentifier), EventName(aEventName), bMotionDriven(abMotionDriven)
    {
    }

    AnimationClipDataSingleton::AnimationClipData ClipData;
    SubgraphIdentifier Identifier;
    BSFixedString EventName;
    bool bMotionDriven;
};

}

static_assert(sizeof(InteractionUtils::InteractionCombatData) == 40, "InteractionCombatData");

// A BSScrapArray<InteractionUtils::InteractionCombatData>.
template <class T>
class Unknown14019e140Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Appends an item built from the arguments and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x14019e140 (BSTArray<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>::Add)
    template <class A0, class A1, class A2, class A3>
    uint32_t FUN_14019e140(A0 aP0, A1 aP1, A2 aP2, A3 aP3)
    {
        Unknown14019e140Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(aP0, aP1, aP2, aP3);
        }
        return index;
    }
};

template uint32_t Unknown14019e140Array<InteractionUtils::InteractionCombatData>::FUN_14019e140<
    const AnimationClipDataSingleton::AnimationClipData&, const SubgraphIdentifier&, const BSFixedString&, bool>(
    const AnimationClipDataSingleton::AnimationClipData& aP0, const SubgraphIdentifier& aP1, const BSFixedString& aP2, bool aP3);
}   // namespace f4m_14019e140

// @f4 0x14019e200
namespace f4m_14019e200 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2, class A3, class A4>
    uint32_t Add(A1 first, A2 second, A3 third, A4 fourth);
};

class BSFixedString;
struct SubgraphIdentifier;

// src: PC_PDB_2019
struct BGSBehaviorRootData {
public:
    // src: PC_PDB_2019
    BGSBehaviorRootData(const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&, bool);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019 0x14019e200
template <>
template <>
uint32_t BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Add<const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&, const bool>(const BSFixedString& first, const BSFixedString& second, const SubgraphIdentifier& third, const bool fourth)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSBehaviorRootData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSBehaviorRootData*>(data) + index) BGSBehaviorRootData(first, second, third, fourth);
    }
    return index;
}
}   // namespace f4m_14019e200

// @f4 0x14019e340
namespace f4m_14019e340 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14019e340Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// Names a behavior subgraph.  src: PC_PDB_2019 SubgraphIdentifier
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

// A behavior graph root and the idle manager root that goes with it.  src: PC_PDB_2019 BGSBehaviorRootData
class BGSBehaviorRootData {
public:
    BGSBehaviorRootData(const BSFixedString& arIdleManagerRoot, const BSFixedString& arBehaviorRoot, const SubgraphIdentifier& arIdentifier,
                        bool abFirstPerson);

    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>.  src: PC_PDB_2019 (layout)
class Unknown14019e340Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Add<const BSFixedString&, const BSFixedString&, SubgraphIdentifier, const bool>.
    // src: PC_PDB_2019 0x14019e340
    uint32_t FUN_14019e340(const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3);

    void ConstructItem(uint32_t index, const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, bool aP3)
    {
        new (static_cast<BGSBehaviorRootData*>(data) + index) BGSBehaviorRootData(aP0, aP1, aP2, aP3);
    }
};

uint32_t Unknown14019e340Array::FUN_14019e340(const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3)
{
    Unknown14019e340Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSBehaviorRootData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        ConstructItem(index, aP0, aP1, aP2, aP3);
    }
    return index;
}
}   // namespace f4m_14019e340

// @f4 0x14019eb30
namespace f4m_14019eb30 {
class ScrapHeap;
class BSFixedString {
    const void* pData;
public:
    BSFixedString(const BSFixedString&);
};
struct SubgraphIdentifier { unsigned __int64 value; };
class AnimationClipDataSingleton {
public:
    class AnimationClipData {
    public:
        const class ClipGeneratorData* pClipData;
        const class BoundAnimationData* pAnimData;
    };
};

namespace InteractionUtils {
struct InteractionCombatData {
    AnimationClipDataSingleton::AnimationClipData clip;
    SubgraphIdentifier subgraph;
    BSFixedString event;
    bool firstPerson;

    InteractionCombatData(const AnimationClipDataSingleton::AnimationClipData& clipData,
                          const SubgraphIdentifier& id, const BSFixedString& eventName, bool first)
        : clip(clipData), subgraph(id), event(eventName), firstPerson(first) {}
};
}

class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3);
};

template<> template<>
// src: PC_PDB_2019 0x14019eb30
void BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::ConstructItems<
    const AnimationClipDataSingleton::AnimationClipData&, const SubgraphIdentifier&, const BSFixedString&, bool>(
    unsigned aiStartIndex, unsigned aiCount, const AnimationClipDataSingleton::AnimationClipData& aP0,
    const SubgraphIdentifier& aP1, const BSFixedString& aP2, bool aP3)
{
    InteractionUtils::InteractionCombatData* next = static_cast<InteractionUtils::InteractionCombatData*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) InteractionUtils::InteractionCombatData(aP0, aP1, aP2, aP3);
}
}   // namespace f4m_14019eb30

// @f4 0x14019ee20
namespace f4m_14019ee20 {
class TESIdleForm;
class ScrapHeap;
class BSFixedString {
    const void* pData;
public:
    BSFixedString(const BSFixedString&);
};
struct SubgraphIdentifier { unsigned __int64 value; };
struct CollectQualifyingIdlesHelperData {
    SubgraphIdentifier identifier;
    BSFixedString graph, event;
    const TESIdleForm* idle;
    CollectQualifyingIdlesHelperData(const TESIdleForm& form, const BSFixedString& graphName,
        const BSFixedString& eventName, const SubgraphIdentifier& id)
        : identifier(id), graph(graphName), event(eventName), idle(&form) {}
};

class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3);
};

template<> template<>
// src: PC_PDB_2019 0x14019ee20
void BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::ConstructItems<
    const TESIdleForm&, const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&>(
    unsigned aiStartIndex, unsigned aiCount, const TESIdleForm& aP0,
    const BSFixedString& aP1, const BSFixedString& aP2, const SubgraphIdentifier& aP3)
{
    CollectQualifyingIdlesHelperData* next = static_cast<CollectQualifyingIdlesHelperData*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CollectQualifyingIdlesHelperData(aP0, aP1, aP2, aP3);
}
}   // namespace f4m_14019ee20
