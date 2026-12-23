// src/f4staging/f4blk_140ca0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x140ca70c0
namespace f4m_140ca70c0 {
// addr: 0x140ca70c0
// src: reasoned

class Base140ca70c0
{
};

class ActorValue : public Base140ca70c0
{
public:
    char pad[0x38];
    void* unk38;
};

template <class T>
class BSTSingletonImplicit : public Base140ca70c0
{
public:
    static T& QInstance();
};

class SubObj : public Base140ca70c0
{
public:
    const void* const* vtable;
};

class Actor : public Base140ca70c0
{
public:
    char pad[0x58];
    SubObj b58;
};

typedef float (*FloatFn)(SubObj*, void*);

namespace ActorUtils
{
class ArmorRatingVisitorBase : public Base140ca70c0
{
public:
    ArmorRatingVisitorBase(Actor* a, bool c);
    virtual ~ArmorRatingVisitorBase();
    Actor* actor;
    int count;
    float rating;
    bool check;
};
}

ActorUtils::ArmorRatingVisitorBase::ArmorRatingVisitorBase(Actor* a, bool c)
{
    actor = a;
    count = 0;
    rating = 0.0f;
    check = c;
    ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
    float r = ((FloatFn)a->b58.vtable[1])(&a->b58, av.unk38);
    rating = r;
    if (r == 0.0f)
        rating = 1.0f;
}
}   // namespace f4m_140ca70c0

// @f4 0x140ca7450
namespace f4m_140ca7450 {
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class ActorValueInfo;
class MagicItem;
class TESActorBase;
class TESClass;
class TESForm;
class TESRace;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x18];
};

// src: PC_PDB_2019 0x140054d70 (GetPropertyValue); src: PDB 1.10.155 (class; the size, 0x10)
class BGSPropertySheet
{
public:
    float GetPropertyValue(const ActorValueInfo& arInfo) const;

    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (the intermediate bases of TESRace, by their PDB sizes)
class TESFullName
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class TESDescription)
class TESDescription
{
public:
    uint8_t unknown000[0x18];
};
// src: PDB 1.10.155 (class TESSpellList)
class TESSpellList
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class BGSSkinForm)
class BGSSkinForm
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class BGSBipedObjectForm)
class BGSBipedObjectForm
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class BGSKeywordForm)
class BGSKeywordForm
{
public:
    uint8_t unknown000[0x20];
};
// src: PDB 1.10.155 (class BGSAttackDataForm)
class BGSAttackDataForm
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class TESTexture)
class TESTexture
{
public:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (class and bases, the property sheet base at 0xa8; the size, 0x6d8)
class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList, public BGSSkinForm,
    public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm, public BGSPropertySheet
{
public:
    uint8_t unknown0b8[0x620];
};

// src: PDB 1.10.155 (class and bases, the property sheet base at 0x58; the size, 0x70)
class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture, public BGSPropertySheet
{
public:
    uint8_t unknown068[0x8];
};

// src: PDB 1.10.155 (the intermediate bases of TESActorBase, by their PDB sizes)
class TESBoundAnimObject
{
public:
    uint8_t unknown000[0x68];
};
// src: PDB 1.10.155 (class TESActorBaseData)
class TESActorBaseData
{
public:
    uint8_t unknown000[0x68];
};
// src: PDB 1.10.155 (class TESContainer)
class TESContainer
{
public:
    uint8_t unknown000[0x18];
};
// src: PDB 1.10.155 (class TESAIForm)
class TESAIForm
{
public:
    uint8_t unknown000[0x28];
};
// src: PDB 1.10.155 (class BGSDestructibleObjectForm)
class BGSDestructibleObjectForm
{
public:
    uint8_t unknown000[0x10];
};
// src: PDB 1.10.155 (class BGSPerkRankArray)
class BGSPerkRankArray
{
public:
    uint8_t unknown000[0x18];
};

// src: PDB 1.10.155 (class ActorValueOwner, its virtual functions in the PDB's order; the size, 0x8)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float aValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float aValue);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& arInfo, float aValue);
    virtual float GetModifier(int aeModifier, const ActorValueInfo& arInfo) const;
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float aValue);
    virtual void SetActorValue(const ActorValueInfo& arInfo, float aValue);
    virtual bool GetIsPlayerOwner() const;
};

// src: PDB 1.10.155 (class and bases, the property sheet base at 0x1a0; the size, 0x1b0)
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer, public TESSpellList,
    public TESAIForm, public TESFullName, public ActorValueOwner, public BGSDestructibleObjectForm, public BGSSkinForm,
    public BGSKeywordForm, public BGSAttackDataForm, public BGSPerkRankArray, public BGSPropertySheet
{
};

// src: PDB 1.10.155 (class, the first base and the damage data member; the size, 0x30)
class BGSDamageType : public TESForm
{
public:
    struct Data
    {
        ActorValueInfo* pResistance; // 00
        MagicItem* pSpell;           // 08
    };

    const ActorValueInfo* QResistance() const { return kData.pResistance; }

    Data kData; // 20
};

// src: PDB 1.10.155 (struct template and its members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& arFirst, const TSecond& aSecond) : First(arFirst), Second(aSecond) {}

    TFirst First;   // 00
    TSecond Second; // 08
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc
{
    uint8_t unknown000[0x8];
};

// src: PC_PDB_2019 0x140caa6e0 (Reserve); src: PDB 1.10.155 (class template and bases; the size, 0x40)
template <class TElement, class TAllocator, int BufferSize>
class BSTObjectArena : protected TAllocator
{
public:
    TElement* Allocate() { return static_cast<TElement*>(Reserve()); }

    uint8_t unknown008[0x38];

private:
    void* Reserve();
};

// src: PDB 1.10.155 (class; the size, 0x10)
class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();
};

// src: PDB 1.10.155 (class template; the size, 0x8)
template <class TEvent>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
// src: PDB 1.10.155 (class IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};
// src: PDB 1.10.155 (class IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: PDB 1.10.155 (class and the first bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    uint8_t unknown060[0xb0];
};

// src: PDB 1.10.155 (class and the first base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is ActorUtils::CalculateDamageTypeResistances.
// src: PDB 1.10.155 (the lambda type of ActorUtils::CalculateDamageTypeResistances and its captures)
class lambda_3150f22aff2b49731c07ebebfc7ea952
{
public:
    TESRace*& pactorRace;     // 00
    TESClass*& pactorClass;   // 08
    TESActorBase*& pactorBase; // 10
    BSTObjectArena<BSTTuple<const ActorValueInfo&, float>, BSTObjectArenaScrapAlloc, 32>& saveValuesA; // 18
    Actor& arActor;           // 20

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PDB 1.10.155 (<lambda_3150f22aff2b49731c07ebebfc7ea952>::operator())
BSContainer::ForEachResult lambda_3150f22aff2b49731c07ebebfc7ea952::operator()(TESForm* apForm) const
{
    const ActorValueInfo* pInfo = apForm ? static_cast<BGSDamageType*>(apForm)->QResistance() : 0;
    if (!pInfo) return BSContainer::Continue;

    float fTotalValue = (pactorRace ? static_cast<BGSPropertySheet*>(pactorRace)->GetPropertyValue(*pInfo) : 0)
        + (pactorClass ? static_cast<BGSPropertySheet*>(pactorClass)->GetPropertyValue(*pInfo) : 0)
        + (pactorBase ? static_cast<BGSPropertySheet*>(pactorBase)->GetPropertyValue(*pInfo) : 0);

    if (fTotalValue != 0)
    {
        new (saveValuesA.Allocate()) BSTTuple<const ActorValueInfo&, float>(*pInfo, fTotalValue);
    }

    arActor.SetActorValue(*pInfo, 0);
    return BSContainer::Continue;
}
}   // namespace f4m_140ca7450
