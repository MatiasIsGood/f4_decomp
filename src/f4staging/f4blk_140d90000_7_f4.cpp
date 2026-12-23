// src/f4staging/f4blk_140d90000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140d97050
namespace f4m_140d97050 {
// src: PC_PDB_2019 0x140d97050

class Actor;

extern const float DAT_1437299a8;

extern "C" void FUN_141b10d00(BSTArrayBase* self);
extern "C" void FUN_141b10fc0(BSTArrayBase* self);
extern "C" bool FUN_141b10d50(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& functor,
                              uint32_t count, uint32_t itemSize);

// The scrap-heap allocator a BSTArray uses for short-lived storage.
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    void* heap;          // 0x00
    void* data;          // 0x08
    uint32_t capacity;   // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        BSTArrayBase* base = this;
        FUN_141b10d00(base);
        base->size = 0;
    }

    ~BSTArray()
    {
        if (Allocator::data)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
    }

    T* GetData() const { return static_cast<T*>(Allocator::data); }
};

class TESObjectREFR
{
public:
    template <class Visitor>
    void ForEachEquippedItem(Visitor& visitor) const;
};

class Actor : public TESObjectREFR
{
public:
    float CalcArmorRating();

    uint8_t pad00[0x47c - sizeof(TESObjectREFR)];
    float fArmorRating;          // 0x47c
    float fArmorBaseFactorSum;   // 0x480
};

namespace ActorUtils
{
    // Number of equipped-item slots the visitor prepares room for.
    enum
    {
        kEquippedItemReserve = 44
    };

    class ArmorRatingVisitorBase
    {
    public:
        ArmorRatingVisitorBase(const Actor& arActor, bool abCheckEquipped);
        virtual void Visit(const void* apItem);

        const Actor& rActor;      // 0x08
        float fRating;            // 0x10
        float fArmorPerks;        // 0x14
        bool bCheckEquipped;      // 0x18
    };

    class ArmorRatingVisitor : public ArmorRatingVisitorBase
    {
    public:
        ArmorRatingVisitor(const Actor& arActor, bool abCheckEquipped)
            : ArmorRatingVisitorBase(arActor, abCheckEquipped)
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
                static_cast<BSScrapArrayAllocator*>(&m_equipped));
            FUN_141b10d50(static_cast<BSTArrayBase*>(&m_equipped), functor,
                          kEquippedItemReserve, sizeof(const void*));
        }
        virtual void Visit(const void* apItem);

        BSTArray<const void*, BSScrapArrayAllocator> m_equipped;   // 0x20
    };
}

// Armor rating is cached; a negative value means "needs to be recalculated".
float Actor::CalcArmorRating()
{
    if (fArmorRating < 0.0f)
    {
        fArmorRating = 0.0f;
        ActorUtils::ArmorRatingVisitor visitor(*this, true);
        ForEachEquippedItem(visitor);
        fArmorRating = visitor.fRating;
        fArmorBaseFactorSum = static_cast<float>(visitor.m_equipped.size) * DAT_1437299a8;
    }
    return fArmorRating;
}
}   // namespace f4m_140d97050

// @f4 0x140d972a0
namespace f4m_140d972a0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *self, unsigned int *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

class TESForm;
class TESObjectREFR;
class Actor;
class BGSLocation;
class AIProcess;
class TrespassPackage;
class ExtraDataList;
class TESObjectCELL;
class BGSStoryEventManager;

extern bool FUN_1403af860(TESObjectCELL *self, TESObjectREFR *apActor);
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...);
extern void FUN_140ae1e90(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning);
extern TrespassPackage *FUN_14008b730(ExtraDataList *self);
extern TESForm *FUN_1403b3220(const TESObjectCELL *self);
extern void FUN_1400880c0(ExtraDataList *self, TrespassPackage *apPack);
extern BGSLocation *FUN_1403af4d0(TESObjectCELL *self);
extern BGSStoryEventManager &FUN_14038ad70();
extern unsigned int FUN_1407ed840(BGSStoryEventManager *self, unsigned int auiIndex, const void *apEvent);
extern void FUN_140e2cc70(AIProcess *self, bool abFlag);
extern void FUN_140f5bc50(const Actor *apTrespasser);
extern void FUN_140094a10(ExtraDataList *self);

class TrespassPackage {
public:
  TrespassPackage(Actor *apActor, TESForm *apOwner, int aiValue);
  static __forceinline void *operator new(unsigned __int64 size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
  char data[0xe8];
};

class BGSTrespassEvent {
public:
  BGSTrespassEvent(TESObjectREFR *apTrespasser, TESObjectREFR *apActor, BGSLocation *apLocation, bool abFlag);
  char data[0x20];
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual void v58();
  virtual void v59();
  virtual void v60();
  virtual void v61();
  virtual void v62();
  virtual void v63();
  virtual void v64();
  virtual void v65();
  virtual void v66();
  virtual void v67();
  virtual void v68();
  virtual void v69();
  virtual void v70();
  virtual void v71();
  virtual void v72();
  virtual void v73();
  virtual void v74();
  virtual void v75();
  virtual void v76();
  virtual void v77();
  virtual void v78();
  virtual void v79();
  virtual void v80();
  virtual void v81();
  virtual void v82();
  virtual void v83();
  virtual void v84();
  virtual void v85();
  virtual void v86();
  virtual void v87();
  virtual void v88();
  virtual void v89();
  virtual void v90();
  virtual void v91();
  virtual void v92();
  virtual void v93();
  virtual void v94();
  virtual void v95();
  virtual void v96();
  virtual void v97();
  virtual void v98();
  virtual void v99();
  virtual void v100();
  virtual void v101();
  virtual void v102();
  virtual void v103();
  virtual void v104();
  virtual void v105();
  virtual void v106();
  virtual void v107();
  virtual void v108();
  virtual void v109();
  virtual void v110();
  virtual void v111();
  virtual void v112();
  virtual void v113();
  virtual void v114();
  virtual void v115();
  virtual void v116();
  virtual void v117();
  virtual void v118();
  virtual void v119();
  virtual void v120();
  virtual void v121();
  virtual void v122();
  virtual void v123();
  virtual void v124();
  virtual void v125();
  virtual void v126();
  virtual void v127();
  virtual void v128();
  virtual void v129();
  virtual void v130();
  virtual void v131();
  virtual void v132();
  virtual void v133();
  virtual void v134();
  virtual void v135();
  virtual void v136();
  virtual void v137();
  virtual void v138();
  virtual void v139();
  virtual void v140();
  virtual void v141();
  virtual void v142();
  virtual void v143();
  virtual void v144();
  virtual void v145();
  virtual void v146();
  virtual void v147();
  virtual void v148();
  virtual void v149();
  virtual void v150();
  virtual void v151();
  virtual void v152();
  virtual void v153();
  virtual void v154();
  virtual void v155();
  virtual void v156();
  virtual void v157();
  virtual void v158();
  virtual void v159();
  virtual void v160();
  virtual void v161();
  virtual void v162();
  virtual void v163();
  virtual void v164();
  virtual void v165();
  virtual void v166();
  virtual void v167();
  virtual void v168();
  virtual void v169();
  virtual void v170();
  virtual void v171();
  virtual void v172();
  virtual void v173();
  virtual void v174();
  virtual void v175();
  virtual void v176();
  virtual void v177();
  virtual void v178();
  virtual void v179();
  virtual void v180();
  virtual void v181();
  virtual void v182();
  virtual void v183();
  virtual void v184();
  virtual void v185();
  virtual void v186();
  virtual void v187();
  virtual void v188();
  virtual void v189();
  virtual void v190();
  virtual void v191();
  virtual void v192();
  virtual void v193();
  virtual void v194();
  virtual void v195();
  virtual void v196();
  virtual void v197();
  virtual void v198();
  virtual void v199();
  virtual void v200();
  virtual void v201();
  virtual void v202();
  virtual void v203();
  virtual void v204();
  virtual void v205();
  virtual void v206();
  virtual void v207();
  virtual void v208();
  virtual void v209();
  virtual void v210();
  virtual void v211();
  virtual void v212();
  virtual void v213();
  virtual void v214();
  virtual void v215();
  virtual void v216();
  virtual void v217();
  virtual void v218();
  virtual void v219();
  virtual void v220();
  virtual void v221();
  virtual void v222();
  virtual void v223();
  virtual void v224();
  virtual void v225();
  virtual void v226();
  virtual void v227();
  virtual void v228();
  virtual void v229();
  virtual void v230();
  virtual void v231();
  virtual void v232();
  virtual void v233();
  virtual void v234();
  virtual void v235();
  virtual void v236();
  virtual void v237();
  virtual void v238();
  virtual void v239();
  virtual void v240();
  virtual void v241();
  virtual void v242();
  virtual void v243();
  virtual void v244();
  virtual void v245();
  virtual void v246();
  virtual void v247();
  virtual void v248();
  virtual void v249();
  virtual void v250();
  virtual void v251();
  virtual void v252();
  virtual void v253();
  virtual bool IsInCombat() const;
  char refData[0xb8 - 0x8];
  TESObjectCELL *parentCell;
  char refData2[0x100 - 0xc0];
  ExtraDataList *extraList;
};
extern TESObjectREFR *DAT_145aa4388;
class Actor : public TESObjectREFR {
public:
  void SetTrespassing();
  char actorData[0x2d0 - 0x108];
  unsigned int m_uFlags;
  char actorData2[0x300 - 0x2d4];
  AIProcess *currentProcess;
  char actorData3[0x43c - 0x308];
  unsigned int uiFlags;
  TESObjectREFR *GetTrespassRef() { return IsPlayerTeammate() ? DAT_145aa4388 : this; }
  bool IsPlayerTeammate() const { return (m_uFlags >> 26) & 1; }
};

extern Actor *DAT_1459d6fd0;
extern const char DAT_142c57b00[];
extern const char *DAT_143732260;
extern int DAT_14371ba50;
extern unsigned int DAT_14374ab3c;

// src: PC_PDB_2019 0x140d972a0
void Actor::SetTrespassing() {
  const bool bWasTrespassing = (uiFlags >> 12) & 1;
  TESObjectCELL *pCell = parentCell;
  if (this != DAT_1459d6fd0) {
    uiFlags &= ~0x1000u;
    return;
  }
  if (pCell && FUN_1403af860(pCell, GetTrespassRef())) {
    uiFlags |= 0x1000;
    if (!IsInCombat() && !bWasTrespassing) {
      char strTemp[260];
      FUN_1400431d0(strTemp, 260, DAT_142c57b00, DAT_143732260);
      FUN_140ae1e90(strTemp, 0, true, true);
    } else if (bWasTrespassing && FUN_14008b730(extraList)) {
      return;
    }
    FUN_1400880c0(extraList, new TrespassPackage(this, FUN_1403b3220(pCell), DAT_14371ba50));
    BGSTrespassEvent trespassevent(0, this, FUN_1403af4d0(pCell), false);
    FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab3c, &trespassevent);
    FUN_140e2cc70(currentProcess, false);
    if (!bWasTrespassing)
      FUN_140f5bc50(this);
  } else {
    uiFlags &= ~0x1000u;
    FUN_140094a10(extraList);
  }
}
}   // namespace f4m_140d972a0

// @f4 0x140d977b0
namespace f4m_140d977b0 {
class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BipedAnim {
public:
    ~BipedAnim();
    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
    static void operator delete(void* allocation) { MemoryManager::GetSingleton().Deallocate(allocation, false); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    ~BSTSmartPointer() {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        T* next = rhs.ptr;
        if (next != ptr) {
            T* previous = ptr;
            ptr = next;
            if (ptr)
                ptr->IncRef();
            if (previous && previous->DecRef() == 0)
                delete previous;
        }
        return *this;
    }

private:
    T* ptr;
};

class TESObjectREFR {
public:
    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const {
        return vtable->getBiped(this, firstPerson);
    }

private:
    struct VTable {
        void* beforeGetBiped[0x508 / sizeof(void*)];
        const BSTSmartPointer<BipedAnim>& (*getBiped)(const TESObjectREFR*, bool);
    };
    const VTable* vtable;
};

class Actor : public TESObjectREFR {
public:
    void HideShield(bool hide);
    void HideShieldHelper(BSTSmartPointer<BipedAnim> biped, bool hide);
};

class PlayerCharacter : public Actor {};

extern Actor* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140d977b0
void Actor::HideShield(bool hide) {
    BSTSmartPointer<BipedAnim> biped = GetBiped(false);
    HideShieldHelper(biped, hide);
    if (this == DAT_1459d6fd0) {
        biped = DAT_145aa4388->GetBiped(true);
        HideShieldHelper(biped, hide);
    }
}
}   // namespace f4m_140d977b0
