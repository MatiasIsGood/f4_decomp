#include "BSTArray.h"

// BSScript::ArrayWrapper<Actor*> GameScript::`anonymous namespace'::mem_Actor_GetAllCombatTargets
// src: PC_PDB_2019 0x1413887f0
void FUN_141b10d00(BSTArrayBase* apThis); // BSTArrayBase::BSTArrayBase
void FUN_141b10fc0(BSTArrayBase* apThis); // BSTArrayBase::~BSTArrayBase
bool FUN_141b10d50(BSTArrayBase* apThis, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCount, uint32_t auiItemSize); // BSTArrayBase::InitialReserve

class BSScrapArrayAllocator
{
public:
    void Deallocate();
    void* pAllocator;     // +0x00
    void* data;           // +0x08
    uint32_t capacity;    // +0x10
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiCount)
    {
        this->pAllocator = 0;
        this->data = 0;
        this->capacity = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        FUN_141b10d50(this, kFunctor, auiCount, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiCount) : BSTArray<T, BSScrapArrayAllocator>(auiCount) {}
};

class Actor;

namespace BSScript {

class IVirtualMachine;

class TypeInfo
{
public:
    enum RawType { kNone = 0 };
    TypeInfo() : uiData(0) { eRawType = kNone; }
    TypeInfo(const TypeInfo& arRhs) : uiData(arRhs.uiData) {}
    union
    {
        RawType eRawType;
        unsigned __int64 uiData;
    };
};

class Variable
{
public:
    Variable() : uiValue(0) {}
    ~Variable() { Cleanup(); }
    void ChangeType_1413887f0(const TypeInfo& arType)
    {
        Variable kOld;
        kOld.kType.uiData = kType.uiData;
        kType.uiData = arType.uiData;
        kOld.uiValue = uiValue;
        uiValue = 0;
    }
private:
    void Cleanup();
public:
    TypeInfo kType;            // +0x00
    unsigned __int64 uiValue;  // +0x08
};

template <class T> class ArrayWrapper : public Variable
{
public:
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
    ArrayWrapper(IVirtualMachine& arVM) { ChangeType_1413887f0(QTypeInfo(arVM)); }
    template <class A> void ReplaceArray(const ::BSTArray<T, A>& arArray, IVirtualMachine& arVM);
};

}

class CombatGroup;
struct TargetsLambda_1413887f0
{
    BSScrapArray<Actor*>* pTargets;
};

class CombatGroup
{
public:
    void FUN_141393ee0(const TargetsLambda_1413887f0& arFunctor, bool abFlag); // CombatGroup::ForEachTargetT<lambda const>
    char pad00[0x18];
    uint32_t uiTargetCount; // +0x18
};

class Actor
{
public:
    virtual ~Actor();
    virtual void v008();
    virtual void v010();
    virtual void v018();
    virtual void v020();
    virtual void v028();
    virtual void v030();
    virtual void v038();
    virtual void v040();
    virtual void v048();
    virtual void v050();
    virtual void v058();
    virtual void v060();
    virtual void v068();
    virtual void v070();
    virtual void v078();
    virtual void v080();
    virtual void v088();
    virtual void v090();
    virtual void v098();
    virtual void v0a0();
    virtual void v0a8();
    virtual void v0b0();
    virtual void v0b8();
    virtual void v0c0();
    virtual void v0c8();
    virtual void v0d0();
    virtual void v0d8();
    virtual void v0e0();
    virtual void v0e8();
    virtual void v0f0();
    virtual void v0f8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();
    virtual void v1d0();
    virtual void v1d8();
    virtual void v1e0();
    virtual void v1e8();
    virtual void v1f0();
    virtual void v1f8();
    virtual void v200();
    virtual void v208();
    virtual void v210();
    virtual void v218();
    virtual void v220();
    virtual void v228();
    virtual void v230();
    virtual void v238();
    virtual void v240();
    virtual void v248();
    virtual void v250();
    virtual void v258();
    virtual void v260();
    virtual void v268();
    virtual void v270();
    virtual void v278();
    virtual void v280();
    virtual void v288();
    virtual void v290();
    virtual void v298();
    virtual void v2a0();
    virtual void v2a8();
    virtual void v2b0();
    virtual void v2b8();
    virtual void v2c0();
    virtual void v2c8();
    virtual void v2d0();
    virtual void v2d8();
    virtual void v2e0();
    virtual void v2e8();
    virtual void v2f0();
    virtual void v2f8();
    virtual void v300();
    virtual void v308();
    virtual void v310();
    virtual void v318();
    virtual void v320();
    virtual void v328();
    virtual void v330();
    virtual void v338();
    virtual void v340();
    virtual void v348();
    virtual void v350();
    virtual void v358();
    virtual void v360();
    virtual void v368();
    virtual void v370();
    virtual void v378();
    virtual void v380();
    virtual void v388();
    virtual void v390();
    virtual void v398();
    virtual void v3a0();
    virtual void v3a8();
    virtual void v3b0();
    virtual void v3b8();
    virtual void v3c0();
    virtual void v3c8();
    virtual void v3d0();
    virtual void v3d8();
    virtual void v3e0();
    virtual void v3e8();
    virtual void v3f0();
    virtual void v3f8();
    virtual void v400();
    virtual void v408();
    virtual void v410();
    virtual void v418();
    virtual void v420();
    virtual void v428();
    virtual void v430();
    virtual void v438();
    virtual void v440();
    virtual void v448();
    virtual void v450();
    virtual void v458();
    virtual void v460();
    virtual void v468();
    virtual void v470();
    virtual void v478();
    virtual void v480();
    virtual void v488();
    virtual void v490();
    virtual void v498();
    virtual void v4a0();
    virtual void v4a8();
    virtual void v4b0();
    virtual void v4b8();
    virtual void v4c0();
    virtual void v4c8();
    virtual void v4d0();
    virtual void v4d8();
    virtual void v4e0();
    virtual void v4e8();
    virtual void v4f0();
    virtual void v4f8();
    virtual void v500();
    virtual void v508();
    virtual void v510();
    virtual void v518();
    virtual void v520();
    virtual void v528();
    virtual void v530();
    virtual void v538();
    virtual void v540();
    virtual void v548();
    virtual void v550();
    virtual void v558();
    virtual void v560();
    virtual void v568();
    virtual void v570();
    virtual void v578();
    virtual void v580();
    virtual void v588();
    virtual void v590();
    virtual void v598();
    virtual void v5a0();
    virtual void v5a8();
    virtual void v5b0();
    virtual void v5b8();
    virtual void v5c0();
    virtual void v5c8();
    virtual void v5d0();
    virtual void v5d8();
    virtual void v5e0();
    virtual void v5e8();
    virtual void v5f0();
    virtual void v5f8();
    virtual void v600();
    virtual void v608();
    virtual void v610();
    virtual void v618();
    virtual void v620();
    virtual void v628();
    virtual void v630();
    virtual void v638();
    virtual void v640();
    virtual void v648();
    virtual void v650();
    virtual void v658();
    virtual void v660();
    virtual void v668();
    virtual void v670();
    virtual void v678();
    virtual void v680();
    virtual void v688();
    virtual void v690();
    virtual void v698();
    virtual void v6a0();
    virtual void v6a8();
    virtual void v6b0();
    virtual void v6b8();
    virtual void v6c0();
    virtual void v6c8();
    virtual void v6d0();
    virtual void v6d8();
    virtual void v6e0();
    virtual void v6e8();
    virtual void v6f0();
    virtual void v6f8();
    virtual void v700();
    virtual void v708();
    virtual void v710();
    virtual void v718();
    virtual void v720();
    virtual void v728();
    virtual void v730();
    virtual void v738();
    virtual void v740();
    virtual void v748();
    virtual void v750();
    virtual void v758();
    virtual void v760();
    virtual void v768();
    virtual void v770();
    virtual void v778();
    virtual void v780();
    virtual void v788();
    virtual CombatGroup* GetCombatGroup_1413887f0() const; // slot 242 (+0x790)
};

namespace GameScript { namespace {
BSScript::ArrayWrapper<Actor*> FUN_1413887f0(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf)
{
    BSScript::ArrayWrapper<Actor*> kResult(*apVM);
    CombatGroup* pGroup = apSelf->GetCombatGroup_1413887f0();
    if (pGroup)
    {
        BSScrapArray<Actor*> targets(pGroup->uiTargetCount);
        TargetsLambda_1413887f0 kFunctor = { &targets };
        pGroup->FUN_141393ee0(kFunctor, false);
        kResult.ReplaceArray(targets, *apVM);
    }
    return kResult;
}
} }

BSScript::ArrayWrapper<Actor*> (*keep_1413887f0)(BSScript::IVirtualMachine*, unsigned int, Actor*) = &GameScript::FUN_1413887f0;
