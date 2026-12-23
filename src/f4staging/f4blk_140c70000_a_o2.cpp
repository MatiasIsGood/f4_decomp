// src/f4staging/f4blk_140c70000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BSTArray.h"

// @f4 0x140c7a120
namespace f4m_140c7a120 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class ActiveEffect;

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        T* pOld = m_pObject;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(const T* apObject) const { return m_pObject == apObject; }

    T* m_pObject;
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            delete this;
    }

    volatile long m_uiRefCount;            // 0x08
    char unknown010[0xa8 - 0x10];
    NiPointer<ActiveEffect> spSourceEffect;  // 0xa8
};

class PeakValueModifierEffect : public ActiveEffect
{
};

// Lambda: finds the peak value modifier driven by this effect and hands it this effect's source.
struct FindPeakValueModifierFromSource
{
    PeakValueModifierEffect*& rpFound;
    ActiveEffect* pThis;

    BSContainer::ForEachResult FUN_140c7a120(ActiveEffect* const& arpEffect) const;
};

// src: PC_PDB_2019 0x140c7a120 (<lambda>::operator(), PeakValueModifierEffect.cpp)
BSContainer::ForEachResult FindPeakValueModifierFromSource::FUN_140c7a120(ActiveEffect* const& arpEffect) const
{
    ActiveEffect* pEffect = arpEffect;
    rpFound = dynamic_cast<PeakValueModifierEffect*>(pEffect);
    if (rpFound)
    {
        if (rpFound->spSourceEffect == pThis)
            rpFound->spSourceEffect = pThis->spSourceEffect;
        else
            rpFound = 0;
    }
    return static_cast<BSContainer::ForEachResult>(rpFound == 0);
}
}   // namespace f4m_140c7a120

// @f4 0x140c7a2d0
namespace f4m_140c7a2d0 {
// addr: 0x140c7a2d0
// src: public symbol name, PC_PDB_2019 0x140c7a2d0
// Predicate applied to each active effect: records a peak value modifier
// effect that either has the same owner field or matches the peak value.
struct EffectSetting_140c7a2d0 {
    char pad0[0xd0];
    int archetype;
};
struct ActiveEffect_140c7a2d0 {
    char pad0[0x84];
    unsigned int flags;
    char pad88[0x20];
    void* target;
    bool CheckFlag(unsigned int f) const // inlined accessor
    {
        return (flags >> f) & 1;
    }
};
extern "C" EffectSetting_140c7a2d0* FUN_140c4eb80(ActiveEffect_140c7a2d0*);
extern "C" bool FUN_140c79e10(void*, ActiveEffect_140c7a2d0*);
struct PeakLambda_140c7a2d0 {
    void* self;
    ActiveEffect_140c7a2d0** result;
};
enum ForEachResult_140c7a2d0 { kStop_140c7a2d0, kContinue_140c7a2d0 };
struct Ptr_140c7a2d0 {
    ActiveEffect_140c7a2d0* p;
    ActiveEffect_140c7a2d0* get() const // inlined accessor
    {
        return p;
    }
    operator bool() const // inlined accessor
    {
        return p != 0;
    }
};
ForEachResult_140c7a2d0 FUN_140c7a2d0(PeakLambda_140c7a2d0* l, const Ptr_140c7a2d0& arspEffect) {
    if (arspEffect && FUN_140c4eb80(arspEffect.get())->archetype == 0x22) {
        ActiveEffect_140c7a2d0* e = arspEffect.get();
        bool found = e->target == l->self;
        found |= (e->CheckFlag(10) && FUN_140c79e10(l->self, e));
        if (found) *l->result = e;
    }
    return (ForEachResult_140c7a2d0)(*l->result == 0);
}
}   // namespace f4m_140c7a2d0

// @f4 0x140c7a380
namespace f4m_140c7a380 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7a380(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7a380

// @f4 0x140c7a400
namespace f4m_140c7a400 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7a400(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7a400

// @f4 0x140c7a480
namespace f4m_140c7a480 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7a480(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7a480

// @f4 0x140c7a510
namespace f4m_140c7a510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7a510(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7a510

// @f4 0x140c7a560
namespace f4m_140c7a560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7a560(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7a560

// @f4 0x140c7a5e0
namespace f4m_140c7a5e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c7a5e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c7a5e0

// @f4 0x140c7a600
namespace f4m_140c7a600 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c7a600(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c7a600

// @f4 0x140c7a630
namespace f4m_140c7a630 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c7a630 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c7a630 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c7a630* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c7a630* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c7a630(void* context, Entry140c7a630** item)
{
    EntryManager140c7a630* manager = DAT_1458cd0a0;
    Entry140c7a630* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c7a630

// @f4 0x140c7a680
namespace f4m_140c7a680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7a680(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7a680

// @f4 0x140c7a6f0
namespace f4m_140c7a6f0 {
namespace BSContainer {
// src: PC_PDB_2019 for the type, reasoned names for the results.
enum ForEachResult {
    Stop,
    Continue
};
}

class Actor;
class ActorValueInfo;
class EffectItem;
class MagicItem;
class MagicTarget;
class NiNode;
class ReferenceEffect;
class TESBoundObject;
class BGSKeyword;

// src: modding community for the effect archetype.
namespace EffectArchetypes {
enum ArchetypeID {
    PeakValueModifier = 34
};
}

class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;
};

class BGSMenuDisplayObject {
public:
    virtual ~BGSMenuDisplayObject();

    TESForm* menuDisplayObject;
};

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();

    BGSKeyword** keywords;
    uint32_t keywordCount;
    const BGSKeywordForm* keywordBase;
};

// src: modding community for the form layout and reasoned names for the effect data.
class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm {
public:
    bool (*conditionFilter)(const EffectSetting*, void*);
    void* conditionFilterData;

    struct EffectSettingData {
        uint32_t flags;
        float baseCost;
        TESForm* associatedForm;
        ActorValueInfo* magicSkill;
        ActorValueInfo* resistance;
        uint16_t counterEffectCount;
        TESForm* light;
        float taperWeight;
        TESForm* hitShader;
        TESForm* enchantShader;
        uint32_t minimumSkill;
        uint32_t spellmakingArea;
        float spellmakingCastingTime;
        float taperCurve;
        float taperDuration;
        float secondaryValueWeight;
        EffectArchetypes::ArchetypeID archetype;
    };

    EffectSettingData effectData;
};

class ActiveEffect;

// src: modding-community type names and reasoned names for the sound and hit-effect state.
class ActiveEffectReferenceEffectController {
public:
    virtual ~ActiveEffectReferenceEffectController();

    ActiveEffect* activeEffect;
    NiNode* attachRoot;
    ReferenceEffect* hitEffect;
};

struct BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    uint32_t state;
};

// src: PC_PDB_2019 0x140c4eb80 for QEffectSetting, modding-community layout.
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;

    ActiveEffectReferenceEffectController hitEffectController;
    BSSoundHandle persistentSound;
    uint32_t casterHandle;
    NiNode* magicNode;
    MagicItem* spell;
    EffectItem* effect;
    MagicTarget* target;
    TESBoundObject* source;
    BSSimpleList<ReferenceEffect*> hitEffects;
    MagicItem* displacementSpell;
    float elapsedSeconds;
    float duration;
    float magnitude;
    uint32_t flags;
    uint32_t conditionStatus;
    uint16_t uniqueID;
    uint16_t castingSource;
};

// src: PC_PDB_2019 type in the array's element declaration.
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x140c8a820 for the type, reasoned names for the actor-value state.
class ValueModifierEffect : public ActiveEffect {
public:
    Actor* targetActor;
    ActorValueInfo* actorValue;
    float appliedMagnitude;
};

// src: PC_PDB_2019 0x140c79e10 for IsPeakValueMatch, reasoned name for the chain link.
class PeakValueModifierEffect : public ValueModifierEffect {
public:
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> nextPeak;

    bool IsPeakValueMatch(PeakValueModifierEffect* candidate);
};

// src: reasoned name for the predicate that finds a match in the peak effect chain.
struct FindMatchingPeakEffect {
    PeakValueModifierEffect* source;
    PeakValueModifierEffect*& match;

    BSContainer::ForEachResult operator()(
        const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& entry) const
    {
        ActiveEffect* effect = entry.get();
        if (effect && effect->QEffectSetting()->effectData.archetype == EffectArchetypes::PeakValueModifier) {
            PeakValueModifierEffect* peak = static_cast<PeakValueModifierEffect*>(entry.get());
            const bool linksToSource = peak->nextPeak.get() == source;
            // Q14: Test the low byte after shifting the flag into place.
            const unsigned int peakMatchFlagBit = 10;
            const uint8_t shiftedFlags = static_cast<uint8_t>(peak->flags >> peakMatchFlagBit);
            const int matchesSource = (shiftedFlags & 1) && source->IsPeakValueMatch(peak) ? 1 : 0;
            if (static_cast<uint8_t>(linksToSource) | static_cast<uint8_t>(matchesSource)) {
                match = peak;
            }
        }
        return static_cast<BSContainer::ForEachResult>(match == nullptr);
    }
};

// src: PC_PDB_2019 for BSTArray and ForEach, reasoned iterator names.
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : item(nullptr) {}
    explicit BSTArrayConstIterator(const T* item) : item(item) {}

    const T& operator*() const { return *item; }
    bool operator!=(const T* end) const { return item != end; }
    BSTArrayConstIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    const T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        if (!size) {
            return BSTArrayConstIterator<T>();
        }
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }

    const T* end() const
    {
        if (!size) {
            return nullptr;
        }
        return static_cast<const T*>(this->data) + size;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x140c7a6f0
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::
    ForEach<FindMatchingPeakEffect>(const FindMatchingPeakEffect& functor)
{
    const BSTArrayConstIterator<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> > first = begin();
    const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>* const finish = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (auto current = first; current != finish; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c7a6f0

// @f4 0x140c7a7e0
namespace f4m_140c7a7e0 {
class TESObjectREFR;

void FUN_140c7a6f0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c7a7e0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c7a7e0()
{
    unk18++;
    FUN_140c7a6f0(this);
    unk18--;
}
}   // namespace f4m_140c7a7e0

// @f4 0x140c7a800
namespace f4m_140c7a800 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c7a120(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c7a800(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c7a120(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c7a800

// @f4 0x140c7a870
namespace f4m_140c7a870 {
class TESObjectREFR;

void FUN_140c7a800(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c7a870();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c7a870()
{
    unk18++;
    FUN_140c7a800(this);
    unk18--;
}
}   // namespace f4m_140c7a870

// @f4 0x140c7a890
namespace f4m_140c7a890 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c7a1f0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c7a890(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c7a1f0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c7a890

// @f4 0x140c7a900
namespace f4m_140c7a900 {
class TESObjectREFR;

void FUN_140c7a890(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c7a900();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c7a900()
{
    unk18++;
    FUN_140c7a890(this);
    unk18--;
}
}   // namespace f4m_140c7a900

// @f4 0x140c7a920
namespace f4m_140c7a920 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c7a6f0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c7a920(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c7a6f0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c7a920

// @f4 0x140c7a960
namespace f4m_140c7a960 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c7a800(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c7a960(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c7a800(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c7a960

// @f4 0x140c7a9a0
namespace f4m_140c7a9a0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c7a890(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c7a9a0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c7a890(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c7a9a0

// @f4 0x140c7a9e0
namespace f4m_140c7a9e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    Object2* ma8; // +0xa8
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d311c8[];
extern unsigned char DAT_1438cc980[];
void* FUN_140c4e550(void*);
void* FUN_140c50020(Object*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140c7a9e0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d311c8;
    FUN_140c50020(apArg1, apArg2);
    if (apArg1->ma8 != 0)
    {
        Object2* value2 = apArg1->ma8;
        if (_InterlockedDecrement((long*)&apArg1->ma8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    FUN_140c4e550(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c7a9e0

// @f4 0x140c7ab00
namespace f4m_140c7ab00 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7ab00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7ab00

// @f4 0x140c7ab50
namespace f4m_140c7ab50 {
// An item whose word at +0xC carries a three-bit state in bits 28 to 30; the word is shared with other threads.
struct StatefulItem
{
	unsigned long long m_word00;
	unsigned int m_word08;
	volatile unsigned int m_flags0C;
};

// The list at +0x100 of the manager object.
struct ItemList
{
	unsigned long long m_word00;
};

struct ItemManager
{
	unsigned long long m_word00;
	unsigned long long m_word08;
	unsigned long long m_word10;
	unsigned long long m_word18;
	unsigned long long m_word20;
	unsigned long long m_word28;
	unsigned long long m_word30;
	unsigned long long m_word38;
	unsigned long long m_word40;
	unsigned long long m_word48;
	unsigned long long m_word50;
	unsigned long long m_word58;
	unsigned long long m_word60;
	unsigned long long m_word68;
	unsigned long long m_word70;
	unsigned long long m_word78;
	unsigned long long m_word80;
	unsigned long long m_word88;
	unsigned long long m_word90;
	unsigned long long m_word98;
	unsigned long long m_wordA0;
	unsigned long long m_wordA8;
	unsigned long long m_wordB0;
	unsigned long long m_wordB8;
	unsigned long long m_wordC0;
	unsigned long long m_wordC8;
	unsigned long long m_wordD0;
	unsigned long long m_wordD8;
	unsigned long long m_wordE0;
	unsigned long long m_wordE8;
	unsigned long long m_wordF0;
	unsigned long long m_wordF8;
	ItemList m_list;
};

extern ItemManager* DAT_1458cd0a0;

void FUN_14000e040(ItemList* a_list, StatefulItem* a_item);

struct ItemVisitor
{
	bool FUN_140c7ab50(StatefulItem*& a_item);
};

bool ItemVisitor::FUN_140c7ab50(StatefulItem*& a_item)
{
	StatefulItem* item = a_item;
	ItemManager* manager = DAT_1458cd0a0;
	unsigned int state = item->m_flags0C & 0x70000000;
	if (state == 0x10000000 || state == 0x20000000)
	{
		FUN_14000e040(&manager->m_list, item);
		state = item->m_flags0C;
	}
	return true;
}
}   // namespace f4m_140c7ab50

// @f4 0x140c7abb0
namespace f4m_140c7abb0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c7abb0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140c7abb0

// @f4 0x140c7abe0
namespace f4m_140c7abe0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c7abe0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140c7abe0

// @f4 0x140c7ac10
namespace f4m_140c7ac10 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7ac10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7ac10

// @f4 0x140c7ac90
namespace f4m_140c7ac90 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7ac90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7ac90

// @f4 0x140c7ad10
namespace f4m_140c7ad10 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7ad10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7ad10

// @f4 0x140c7ada0
namespace f4m_140c7ada0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c7ada0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c7ada0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c7ada0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c7ada0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c7ada0(void* context, Entry140c7ada0** item)
{
    EntryManager140c7ada0* manager = DAT_1438ccfd0;
    Entry140c7ada0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c7ada0

// @f4 0x140c7adf0
namespace f4m_140c7adf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7adf0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7adf0

// @f4 0x140c7ae70
namespace f4m_140c7ae70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c7ae70(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c7ae70

// @f4 0x140c7ae90
namespace f4m_140c7ae90 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c7ae90(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c7ae90

// @f4 0x140c7aee0
namespace f4m_140c7aee0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c7aee0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c7aee0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c7aee0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c7aee0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c7aee0(void* context, Entry140c7aee0** item)
{
    EntryManager140c7aee0* manager = DAT_1458cd0a0;
    Entry140c7aee0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c7aee0

// @f4 0x140c7af30
namespace f4m_140c7af30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7af30(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7af30

// @f4 0x140c7afb0
namespace f4m_140c7afb0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140c7afb0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c7afb0

// @f4 0x140c7aff0
namespace f4m_140c7aff0 {
void FUN_1400115b0(void* apArg1);

int FUN_140c7aff0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140c7aff0
