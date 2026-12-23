// src/f4staging/f4blk_140190000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140199410
namespace f4m_140199410 {
class BSFixedString {
public:
  ~BSFixedString() throw();
  const char *data;
};

class BSScrapArrayAllocator {
public:
  BSScrapArrayAllocator() throw() : pScrapHeap(0), data(0), capacity(0) {}
  void Deallocate() throw();
  void *pScrapHeap;
  void *data;
  unsigned int capacity;
};

extern void FUN_141b10d00(BSTArrayBase *self) throw();
extern void FUN_141b10fc0(BSTArrayBase *self) throw();
extern bool FUN_141b10d50(BSTArrayBase *self, const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray(unsigned int auiReserveSize) throw() {
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, auiReserveSize, sizeof(T));
  }
  void DestructItems(unsigned aiStartIndex, unsigned aiCount) throw() {
    T *item = static_cast<T *>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
      item->~T();
  }
  ~BSScrapArray() throw() {
    if (data) {
      DestructItems(0, size);
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};

struct SubgraphIdentifier {
  unsigned __int64 identifier;
};
struct BGSBehaviorRootData {
  BSFixedString BehaviorRootFilename;
  BSFixedString BehaviorRootName;
  SubgraphIdentifier Identifier;
  bool bActive;
};
struct CollectQualifyingIdlesHelperData {
  void *pIdle;
  BSFixedString First;
  BSFixedString Second;
  void *pExtra;
};
namespace InteractionUtils {
struct InteractionData;
}

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags, formID;
};
class TESRace : public TESForm {};
class TESObjectREFR {
public:
  virtual void v000() const;
  virtual void v001() const;
  virtual void v002() const;
  virtual void v003() const;
  virtual void v004() const;
  virtual void v005() const;
  virtual void v006() const;
  virtual void v007() const;
  virtual void v008() const;
  virtual void v009() const;
  virtual void v00a() const;
  virtual void v00b() const;
  virtual void v00c() const;
  virtual void v00d() const;
  virtual void v00e() const;
  virtual void v00f() const;
  virtual void v010() const;
  virtual void v011() const;
  virtual void v012() const;
  virtual void v013() const;
  virtual void v014() const;
  virtual void v015() const;
  virtual void v016() const;
  virtual void v017() const;
  virtual void v018() const;
  virtual void v019() const;
  virtual void v01a() const;
  virtual void v01b() const;
  virtual void v01c() const;
  virtual void v01d() const;
  virtual void v01e() const;
  virtual void v01f() const;
  virtual void v020() const;
  virtual void v021() const;
  virtual void v022() const;
  virtual void v023() const;
  virtual void v024() const;
  virtual void v025() const;
  virtual void v026() const;
  virtual void v027() const;
  virtual void v028() const;
  virtual void v029() const;
  virtual void v02a() const;
  virtual void v02b() const;
  virtual void v02c() const;
  virtual void v02d() const;
  virtual void v02e() const;
  virtual void v02f() const;
  virtual void v030() const;
  virtual void v031() const;
  virtual void v032() const;
  virtual void v033() const;
  virtual void v034() const;
  virtual void v035() const;
  virtual void v036() const;
  virtual void v037() const;
  virtual void v038() const;
  virtual void v039() const;
  virtual void v03a() const;
  virtual void v03b() const;
  virtual void v03c() const;
  virtual void v03d() const;
  virtual void v03e() const;
  virtual void v03f() const;
  virtual void v040() const;
  virtual void v041() const;
  virtual void v042() const;
  virtual void v043() const;
  virtual void v044() const;
  virtual void v045() const;
  virtual void v046() const;
  virtual void v047() const;
  virtual void v048() const;
  virtual void v049() const;
  virtual void v04a() const;
  virtual void v04b() const;
  virtual void v04c() const;
  virtual void v04d() const;
  virtual void v04e() const;
  virtual void v04f() const;
  virtual void v050() const;
  virtual void v051() const;
  virtual void v052() const;
  virtual void v053() const;
  virtual void v054() const;
  virtual void v055() const;
  virtual void v056() const;
  virtual void v057() const;
  virtual void v058() const;
  virtual void v059() const;
  virtual void v05a() const;
  virtual void v05b() const;
  virtual void v05c() const;
  virtual void v05d() const;
  virtual void v05e() const;
  virtual void v05f() const;
  virtual void v060() const;
  virtual void v061() const;
  virtual void v062() const;
  virtual void v063() const;
  virtual void v064() const;
  virtual void v065() const;
  virtual void v066() const;
  virtual void v067() const;
  virtual void v068() const;
  virtual void v069() const;
  virtual void v06a() const;
  virtual void v06b() const;
  virtual void v06c() const;
  virtual void v06d() const;
  virtual void v06e() const;
  virtual void v06f() const;
  virtual void v070() const;
  virtual void v071() const;
  virtual void v072() const;
  virtual void v073() const;
  virtual void v074() const;
  virtual void v075() const;
  virtual void v076() const;
  virtual void v077() const;
  virtual void v078() const;
  virtual void v079() const;
  virtual void v07a() const;
  virtual void v07b() const;
  virtual void v07c() const;
  virtual void v07d() const;
  virtual void v07e() const;
  virtual void v07f() const;
  virtual void v080() const;
  virtual void v081() const;
  virtual void v082() const;
  virtual void v083() const;
  virtual void v084() const;
  virtual void v085() const;
  virtual void v086() const;
  virtual void v087() const;
  virtual void v088() const;
  virtual void v089() const;
  virtual void v08a() const;
  virtual void v08b() const;
  virtual void v08c() const;
  virtual void v08d() const;
  virtual void v08e() const;
  virtual void v08f() const;
  virtual void v090() const;
  virtual TESRace *GetVisualsRace() const throw();
  virtual void v092() const;
  virtual void v093() const;
  virtual void v094() const;
  virtual void v095() const;
  virtual void v096() const;
  virtual bool GetBehaviorRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData> &arBehaviorRoots) const throw();
};
enum DEFAULT_OBJECT : int {};
struct EVENT_COLLECT_FILTER;

extern bool FUN_14019c530(const BSScrapArray<BGSBehaviorRootData> &arRootA, const unsigned int &arRaceIDC, DEFAULT_OBJECT eAction, const TESObjectREFR *apActionRef, const TESObjectREFR *apActivatedRef, const EVENT_COLLECT_FILTER *apFilter, bool abIgnoreConditionsC, BSScrapArray<CollectQualifyingIdlesHelperData> &arIdleA) throw();
extern bool FUN_14019c9d0(const BSScrapArray<CollectQualifyingIdlesHelperData> &arIdleA, BSScrapArray<InteractionUtils::InteractionData> &arEntryDataA) throw();

namespace InteractionUtils {
bool CollectActionIdlesAndInteractionData(const TESObjectREFR &arActorC, const TESObjectREFR *apTargetRefrC, unsigned int auiAction, bool abOnlyCollectActiveRoots, BSScrapArray<InteractionData> &arIdleDataA);

// src: PC_PDB_2019 0x140199410
bool CollectActionIdlesAndInteractionData(const TESObjectREFR &arActorC, const TESObjectREFR *apTargetRefrC, unsigned int auiAction, bool abOnlyCollectActiveRoots, BSScrapArray<InteractionData> &arIdleDataA) {
  bool bresult = false;
  BSScrapArray<BGSBehaviorRootData> rootDataA(16);
  BSScrapArray<CollectQualifyingIdlesHelperData> idleDataA(32);
  TESRace *prace = arActorC.GetVisualsRace();
  if (arActorC.GetBehaviorRootData(abOnlyCollectActiveRoots, rootDataA) && prace) {
    unsigned int uiRaceID = prace->formID;
    if (FUN_14019c530(rootDataA, uiRaceID, static_cast<DEFAULT_OBJECT>(auiAction), &arActorC, apTargetRefrC, 0, false, idleDataA))
      bresult = FUN_14019c9d0(idleDataA, arIdleDataA);
  }
  return bresult;
}
}
}   // namespace f4m_140199410

// @f4 0x140199b60
namespace f4m_140199b60 {
// src: PC_PDB_2019 0x140199b60

extern "C" {
    void FUN_141b10d00(void* arrayBase);
    bool FUN_141b10d50(void* arrayBase, void const* functor, uint32_t count, uint32_t itemSize);
    bool FUN_141b10f40(void* arrayBase, void const* functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
    void FUN_141b10fc0(void* arrayBase);
    bool FUN_14019c9d0(void const* interactionIdleA, void* arIdleDataA);
}

class TESIdleForm;

class BSFixedString {
public:
    void* pData;
    ~BSFixedString();
};

struct SubgraphIdentifier {
    void* pData;
};

struct BGSBehaviorRootData {
    BSFixedString str0;
    BSFixedString str8;
    SubgraphIdentifier subGraphId;
    bool bFlag;
};

struct CollectQualifyingIdlesHelperData {
    SubgraphIdentifier subGraphId;
    BSFixedString str08;
    BSFixedString str10;
    const TESIdleForm* pIdle;
};

namespace InteractionUtils {
    struct InteractionData {
        char pad[0x38];
    };
}

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;

    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}
    void Deallocate();
};

template <class T>
class BSTArrayIterator {
public:
    T* ptr;
    BSTArrayIterator(T* p = 0) : ptr(p) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    BSTArrayIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const BSTArrayIterator& o) const { return ptr != o.ptr; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t a_capacity = 0) {
        FUN_141b10d00(static_cast<BSTArrayBase*>(this));
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        FUN_141b10d50(static_cast<BSTArrayBase*>(this), &functor, a_capacity, sizeof(T));
    }

    ~BSTArray() {
        if (this->data) {
            DestructItems(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
    }

    void DestructItems(uint32_t a_start, uint32_t a_count) {
        T* p = (T*)this->data + a_start;
        for (uint32_t i = 0; i < a_count; ++i) {
            p[i].~T();
        }
    }
    void Reserve(uint32_t a_count) {
        if (this->size + a_count > this->capacity) {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            FUN_141b10f40(static_cast<BSTArrayBase*>(this), &functor, this->capacity, this->size + a_count, sizeof(T));
        }
    }

    T* begin() {
        T* p = (T*)this->data;
        if (this->size == 0) {
            p = 0;
        }
        return p;
    }

    T* end() {
        if (!this->size) {
            return 0;
        }
        return (T*)this->data + this->size;
    }

    const T* begin() const {
        const T* p = (const T*)this->data;
        if (this->size == 0) {
            p = 0;
        }
        return p;
    }

    const T* end() const {
        if (!this->size) {
            return 0;
        }
        return (const T*)this->data + this->size;
    }

    template <class A1, class A2, class A3, class A4>
    uint32_t Add(A1&& a1, A2&& a2, A3&& a3, A4&& a4);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(uint32_t a_capacity = 0) : BSTArray<T, BSScrapArrayAllocator>(a_capacity) {}
};

class TESObjectREFR {
public:
    virtual void dummy_0();
    virtual void dummy_1();
    virtual void dummy_2();
    virtual void dummy_3();
    virtual void dummy_4();
    virtual void dummy_5();
    virtual void dummy_6();
    virtual void dummy_7();
    virtual void dummy_8();
    virtual void dummy_9();
    virtual void dummy_10();
    virtual void dummy_11();
    virtual void dummy_12();
    virtual void dummy_13();
    virtual void dummy_14();
    virtual void dummy_15();
    virtual void dummy_16();
    virtual void dummy_17();
    virtual void dummy_18();
    virtual void dummy_19();
    virtual void dummy_20();
    virtual void dummy_21();
    virtual void dummy_22();
    virtual void dummy_23();
    virtual void dummy_24();
    virtual void dummy_25();
    virtual void dummy_26();
    virtual void dummy_27();
    virtual void dummy_28();
    virtual void dummy_29();
    virtual void dummy_30();
    virtual void dummy_31();
    virtual void dummy_32();
    virtual void dummy_33();
    virtual void dummy_34();
    virtual void dummy_35();
    virtual void dummy_36();
    virtual void dummy_37();
    virtual void dummy_38();
    virtual void dummy_39();
    virtual void dummy_40();
    virtual void dummy_41();
    virtual void dummy_42();
    virtual void dummy_43();
    virtual void dummy_44();
    virtual void dummy_45();
    virtual void dummy_46();
    virtual void dummy_47();
    virtual void dummy_48();
    virtual void dummy_49();
    virtual void dummy_50();
    virtual void dummy_51();
    virtual void dummy_52();
    virtual void dummy_53();
    virtual void dummy_54();
    virtual void dummy_55();
    virtual void dummy_56();
    virtual void dummy_57();
    virtual void dummy_58();
    virtual void dummy_59();
    virtual void dummy_60();
    virtual void dummy_61();
    virtual void dummy_62();
    virtual void dummy_63();
    virtual void dummy_64();
    virtual void dummy_65();
    virtual void dummy_66();
    virtual void dummy_67();
    virtual void dummy_68();
    virtual void dummy_69();
    virtual void dummy_70();
    virtual void dummy_71();
    virtual void dummy_72();
    virtual void dummy_73();
    virtual void dummy_74();
    virtual void dummy_75();
    virtual void dummy_76();
    virtual void dummy_77();
    virtual void dummy_78();
    virtual void dummy_79();
    virtual void dummy_80();
    virtual void dummy_81();
    virtual void dummy_82();
    virtual void dummy_83();
    virtual void dummy_84();
    virtual void dummy_85();
    virtual void dummy_86();
    virtual void dummy_87();
    virtual void dummy_88();
    virtual void dummy_89();
    virtual void dummy_90();
    virtual void dummy_91();
    virtual void dummy_92();
    virtual void dummy_93();
    virtual void dummy_94();
    virtual void dummy_95();
    virtual void dummy_96();
    virtual void dummy_97();
    virtual void dummy_98();
    virtual void dummy_99();
    virtual void dummy_100();
    virtual void dummy_101();
    virtual void dummy_102();
    virtual void dummy_103();
    virtual void dummy_104();
    virtual void dummy_105();
    virtual void dummy_106();
    virtual void dummy_107();
    virtual void dummy_108();
    virtual void dummy_109();
    virtual void dummy_110();
    virtual void dummy_111();
    virtual void dummy_112();
    virtual void dummy_113();
    virtual void dummy_114();
    virtual void dummy_115();
    virtual void dummy_116();
    virtual void dummy_117();
    virtual void dummy_118();
    virtual void dummy_119();
    virtual void dummy_120();
    virtual void dummy_121();
    virtual void dummy_122();
    virtual void dummy_123();
    virtual void dummy_124();
    virtual void dummy_125();
    virtual void dummy_126();
    virtual void dummy_127();
    virtual void dummy_128();
    virtual void dummy_129();
    virtual void dummy_130();
    virtual void dummy_131();
    virtual void dummy_132();
    virtual void dummy_133();
    virtual void dummy_134();
    virtual void dummy_135();
    virtual void dummy_136();
    virtual void dummy_137();
    virtual void dummy_138();
    virtual void dummy_139();
    virtual void dummy_140();
    virtual void dummy_141();
    virtual void dummy_142();
    virtual void dummy_143();
    virtual void dummy_144();
    virtual void dummy_145();
    virtual void dummy_146();
    virtual void dummy_147();
    virtual void dummy_148();
    virtual void dummy_149();
    virtual void dummy_150();
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>&) const;
};

namespace InteractionUtils {
    bool GetInteractionDataForIdle(
        const TESObjectREFR& arActorC,
        const TESIdleForm& arIdleForm,
        const BSFixedString& arDynamicAnimationName,
        BSScrapArray<InteractionUtils::InteractionData>& arIdleDataA
    )
    {
        bool result = false;
        BSScrapArray<BGSBehaviorRootData> rootDataA(16);
        BSScrapArray<CollectQualifyingIdlesHelperData> interactionIdleA(32);

        if (arActorC.GetBehaviorRootData(true, rootDataA)) {
            for (const auto& rootData : rootDataA) {
                interactionIdleA.Add(arIdleForm, rootData.str8, arDynamicAnimationName, rootData.subGraphId);
            }

            arIdleDataA.Reserve(interactionIdleA.size);
            result = FUN_14019c9d0(&interactionIdleA, &arIdleDataA);
        }

        return result;
    }
}
}   // namespace f4m_140199b60

// @f4 0x140199fd0
namespace f4m_140199fd0 {
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b10f40(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiOldCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        FUN_141b10d00(this);
    }
    BSScrapArray(uint32_t auiCount)
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        T* pItems = (T*)pBuffer;
        if (pItems)
        {
            if (size) { uint64_t i = size; do { pItems->~T(); ++pItems; } while (--i); }
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, uiBufferSize, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = &((T*)pBuffer)[uiIndex];
            new (pItem) T(arItem);
        }
    }

    void reserve(uint32_t auiCount)
    {
        if (auiCount > uiBufferSize)
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            FUN_141b10f40(this, functor, uiBufferSize, auiCount, sizeof(T));
        }
    }
};

class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

class TESRace;
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

struct SubgraphIdentifier
{
    uint64_t ulIdentifier;
};

struct Unknown14019c380SubGraphArray;
struct Unknown14019c380RootArray;

bool CreateIdleRootArray(const TESRace& arRace, SEX aeSex, const Unknown14019c380SubGraphArray& arSubGraphs, Unknown14019c380RootArray& arRoots);

struct IdleRootData
{
    BSFixedString strRoot;
    BSFixedString strProject;
    void* pData;
    uint64_t uiFlags;
};

class AnimationEventDataFunctor_FUN_14002b010
{
public:
    virtual void Visit();
    ~AnimationEventDataFunctor_FUN_14002b010();
};

class IAnimationEventDataForEachFunctor : public AnimationEventDataFunctor_FUN_14002b010
{

};

namespace AnimationEventLookupSingleton
{
    bool ForEachImportantEventData(const BSFixedString& arProject, IAnimationEventDataForEachFunctor& arFunctor);
}

namespace InteractionUtils
{
    struct InteractionCombatData
    {
        char pad00[0x28];
    };

    bool CollectCombatData(const TESRace& arRace, SEX aeSex, const SubgraphIdentifier& arIdentifierC, BSScrapArray<InteractionCombatData>& arCombatData);
}

struct InteractionCombatDataCollectFunctor : public IAnimationEventDataForEachFunctor
{
    InteractionCombatDataCollectFunctor(void* const& apData, BSScrapArray<InteractionUtils::InteractionCombatData>& arCombatData)
        : pData(apData), pCombatData(&arCombatData), bFound(false) {}
    virtual void Visit();

    void* pData;
    BSScrapArray<InteractionUtils::InteractionCombatData>* pCombatData;
    bool bFound;
};

// src: PC_PDB_2019 0x140199fd0
bool InteractionUtils::CollectCombatData(const TESRace& arRace, SEX aeSex, const SubgraphIdentifier& arIdentifierC, BSScrapArray<InteractionCombatData>& arCombatData)
{
    bool bResult = false;
    BSScrapArray<SubgraphIdentifier> subGraphIDA(16);
    BSScrapArray<IdleRootData> rootDataA(16);
    subGraphIDA.push_back(arIdentifierC);
    if (CreateIdleRootArray(arRace, aeSex, (const Unknown14019c380SubGraphArray&)subGraphIDA, (Unknown14019c380RootArray&)rootDataA))
    {
        arCombatData.reserve(arCombatData.size + 32);
        for (uint32_t i = 0; i < rootDataA.size; ++i)
        {
            IdleRootData& rData = rootDataA[i];
            InteractionCombatDataCollectFunctor collectFunctor(rData.pData, arCombatData);
            AnimationEventLookupSingleton::ForEachImportantEventData(rData.strProject, collectFunctor);
            bResult = collectFunctor.bFound || bResult;
        }
    }
    return bResult;
}
}   // namespace f4m_140199fd0
