// src/f4staging/f4blk_140c60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140c6e050
namespace f4m_140c6e050 {
uint64_t FUN_14006d310(uint64_t, uint64_t, uint64_t);

uint64_t FUN_140c6e050(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value131 == 0)) {
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value241);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value131 + 0x48);
        if (!(value301 != value271)) {
            const uint32_t value361 = *reinterpret_cast<const uint32_t*>(value131 + 0x84);
            if (!((static_cast<uint8_t>(((static_cast<uint64_t>((value361 >> 15)) & 0xffffffffffffff00ULL) | (~static_cast<uint8_t>((value361 >> 15))))) & 1) == 0)) {
                const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value131 + 0x50);
                const uint64_t callResult551 = FUN_14006d310(value511, arg2, value271);
                if (!(static_cast<uint8_t>(callResult551) != 0)) {
                    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value641);
                    const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg2);
                    if (!(value711 == value681)) {
                        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                        *reinterpret_cast<uint8_t*>(value761) = 0;
                    }
                }
            }
        }
    }
    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value941 = *reinterpret_cast<const uint8_t*>(value831);
    return static_cast<uint8_t>(value941 != static_cast<uint8_t>(0));
}
}   // namespace f4m_140c6e050

// @f4 0x140c6e0e0
namespace f4m_140c6e0e0 {
extern "C" void* FUN_140c4eb80(void* ptr);

struct Cls_140c6e0e0 {
    void* unk00;
    uint8_t* unk08;
    void** unk10;
};

extern "C" bool FUN_140c6e0e0(Cls_140c6e0e0* self, void** other)
{
    void* rcx = *other;
    if (rcx != nullptr) {
        void* rax = FUN_140c4eb80(rcx);
        void* r8 = self->unk00;
        int r9d = *static_cast<int*>(r8);
        if (*reinterpret_cast<int*>(static_cast<uint8_t*>(rax) + 0xd0) == r9d) {
            uint8_t* rax2 = self->unk08;
            if (*rax2 != 0) {
                goto store;
            }
            void* rax3 = *other;
            uint32_t ecx = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rax3) + 0x84);
            ecx >>= 0xf;
            uint8_t cl = static_cast<uint8_t>(~ecx);
            if ((cl & 1) == 0) {
                goto done;
            }
        store:
            void** rcx2 = self->unk10;
            void* rax4 = *other;
            *rcx2 = rax4;
        }
    }
done:
    void** rcx3 = self->unk10;
    return *rcx3 == nullptr;
}
}   // namespace f4m_140c6e0e0

// @f4 0x140c6e170
namespace f4m_140c6e170 {
class MagicItem;
class TESBoundObject;

struct ActiveEffect
{
    uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    void* pEffect;
    void* pTarget;
    TESBoundObject* pSource;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : entry(apEntry) {}
        T& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        T* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<T*>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<T*>(data) + size);
    }
};

class ActiveEffectList
{
public:
    BSTArray<ActiveEffect*> effects;
    uint8_t traversalCount;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();
};

struct ActiveEffectSearch
{
    MagicTarget* target;
    bool* found;
    TESBoundObject* const* source;
};

int FUN_140c6e170(const ActiveEffectSearch* search, MagicItem* apEnch)
{
    if (apEnch)
    {
        bool* found = search->found;
        TESBoundObject* const* source = search->source;
        ActiveEffectList* list = search->target->GetActiveEffectList();
        if (list)
        {
            ++list->traversalCount;
            for (ActiveEffect* effect : list->effects)
            {
                *found = effect && effect->pSpell == apEnch && effect->pSource == *source;
                if (*found)
                    break;
            }
            --list->traversalCount;
        }
    }
    return *search->found ? 0 : 1;
}
}   // namespace f4m_140c6e170

// @f4 0x140c6e2d0
namespace f4m_140c6e2d0 {
void* FUN_140c4eb80(void* item);

// A visitor: records whether the item resolves to the target; stops on the first match.
struct Visitor_140c6e2d0
{
    int FUN_140c6e2d0(void* const* item);

    bool*  found;  // 0x00
    void** target; // 0x08
};

int Visitor_140c6e2d0::FUN_140c6e2d0(void* const* item)
{
    *found = *item && FUN_140c4eb80(*item) == *target;
    return *found == false;
}
}   // namespace f4m_140c6e2d0

// @f4 0x140c6e3a0
namespace f4m_140c6e3a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Actor;

class Effect
{
public:
    unsigned int GetHostileFlag(void) const;
};

class ActiveEffect
{
public:
    bool IsCaster(class Actor const* actor) const;

    unsigned char unknown000[0x50];
    Effect* effect;
};

struct Item
{
    ActiveEffect* active;
};

struct Output
{
    bool* flag;
    Actor** actor;
};

int FUN_140c6e3a0(Output* object, Item* item)
{
    *object->flag = item->active
        && (uint8_t)item->active->effect->GetHostileFlag()
        && item->active->IsCaster(*object->actor);
    return *object->flag == false;
}
}   // namespace f4m_140c6e3a0

// @f4 0x140c6e430
namespace f4m_140c6e430 {
extern "C" void* FUN_140c4eb80(void* self);
extern "C" float FUN_140c4eb90(void* self);

struct Cls_140c6e430 {
    void** unk00;
    float* unk08;
};

extern "C" int FUN_140c6e430(Cls_140c6e430* self, void** arg)
{
    void* p = *arg;
    if (p != nullptr) {
        void* r = FUN_140c4eb80(p);
        void** table = self->unk00;
        if (r == *table) {
            float v = FUN_140c4eb90(*arg);
            *self->unk08 = v;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140c6e430

// @f4 0x140c6e4b0
namespace f4m_140c6e4b0 {
float FUN_140c4eb90(uint64_t, uint64_t);

uint32_t FUN_140c6e4b0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
    if (value4 != value3) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const float callResult1 = FUN_140c4eb90(value1, value3);
    const float value7 = *reinterpret_cast<const float*>(value5);
    *reinterpret_cast<float*>(value5) = (callResult1 + value7);
    return 1;
}
}   // namespace f4m_140c6e4b0

// @f4 0x140c6e4f0
namespace f4m_140c6e4f0 {
// The effect state the scalars are taken from.  src: reasoned name
struct EffectState {
    uint8_t m_pad00[0x70];      // 0x00
    uint32_t m_uFlags70;        // 0x70
    uint8_t m_pad74[0x2c];      // 0x74
    float m_fPitch;             // 0xa0
    uint8_t m_padA4[0x20];      // 0xa4
    float m_fRangeMax;          // 0xc4
    float m_fRangeMin;          // 0xc8
};

// The object that owns the effect state.  src: reasoned name
struct EffectOwner {
    uint8_t m_pad00[0x10];      // 0x00
    EffectState* m_pState;      // 0x10
};

// Returns the number of live instances of the effect.  src: traced callee
extern "C" int32_t FUN_14006d290(void* self);

// Applies the effect parameters.  src: traced callee
extern "C" void FUN_140666060(float first, float second, float third,
                              float fourth, float fifth);

// Re-applies the effect with the state's current parameters.  src: reasoned name
float FUN_140c6e4f0(EffectOwner* self)
{
    // Each parameter is read from the state as it is muted, so the muted flag
    // word is consulted again for every value.
    EffectState* state1 = self->m_pState;
    float rangeMax = (state1->m_uFlags70 & 0x600) == 0 ? state1->m_fRangeMax : 0.0f;

    EffectState* state2 = self->m_pState;
    float pitch = (state2->m_uFlags70 & 0x600) == 0 ? state2->m_fPitch : 0.0f;

    EffectState* state3 = self->m_pState;
    float rangeMin = (state3->m_uFlags70 & 0x600) == 0 ? state3->m_fRangeMin : 0.0f;

    EffectState* state4 = self->m_pState;
    float offset = (state4->m_uFlags70 & 0x600) == 0 ? state4->m_fRangeMin : 0.0f;

    int32_t count = FUN_14006d290(self);
    FUN_140666060(0.0f, (float)count + offset, rangeMin, pitch, rangeMax);

    return 0.0f;
}
}   // namespace f4m_140c6e4f0

// @f4 0x140c6e5e0
namespace f4m_140c6e5e0 {
class NiAVObject;

// An image space modifier (a form)
class TESImageSpaceModifier : public TESForm
{
};

class ImageSpaceModifierInstanceForm
{
public:
    static ImageSpaceModifierInstanceForm* TriggerIfNotActive(TESImageSpaceModifier* apModifier, float afStrength, NiAVObject* apObject);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Manager of the default objects
class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unkA0;   // 0xa0
    void* unkA8;   // 0xa8
    void* unkB0;   // 0xb0
    void* unkB8;   // 0xb8
    TESForm* unkC0;   // 0xc0: an image space modifier
};

// An item (spell, ingredient or potion) whose effect has an archetype; only that virtual slot is used here
class MagicItem
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual int unresolved_vfunc_103();   // +0x338: the archetype of the effect
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
};

class AlchemyItem : public MagicItem
{
public:
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unkA0;   // 0xa0
    void* unkA8;   // 0xa8
    void* unkB0;   // 0xb0
    void* unkB8;   // 0xb8
    void* unkC0;   // 0xc0
    void* unkC8;   // 0xc8
    void* unkD0;   // 0xd0
    void* unkD8;   // 0xd8
    void* unkE0;   // 0xe0
    void* unkE8;   // 0xe8
    void* unkF0;   // 0xf0
    void* unkF8;   // 0xf8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* unk130;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
    void* unk148;   // 0x148
    void* unk150;   // 0x150
    void* unk158;   // 0x158
    void* unk160;   // 0x160
    void* unk168;   // 0x168
    void* unk170;   // 0x170
    void* unk178;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* unk190;   // 0x190
    void* unk198;   // 0x198
    void* unk1A0;   // 0x1a0
    void* unk1A8;   // 0x1a8
    void* unk1B0;   // 0x1b0
};

class ActiveEffect;
class MagicTarget
{
public:
    bool IsLastEffect(MagicItem* apItem, ActiveEffect* apEffect);
    bool IsAddicted(AlchemyItem* apItem);
};

class Visitor;

// The dynamic array on a heap block: the block (with the buffer and its capacity) first, then the number of items
template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != -1)
        {
            T* pItem = (T*)data + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
        return uiIndex;
    }

private:
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;   // 0x00
};

// Result of a for-each visitor
enum ForEachResult
{
    VisitStop = 0,
    VisitContinue = 1
};

// An active effect on a target
class ActiveEffect
{
public:
    bool ShouldUpdate() const;

    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    MagicItem* unk48;   // 0x48: the item the effect comes from
    void* unk50;   // 0x50
    MagicTarget* unk58;   // 0x58: the target of the effect
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    unsigned int unk80;   // 0x80
    unsigned int unk84;   // 0x84: flags

protected:
    void UpdateEffect(float afDeltaTime);

public:
    friend ForEachResult FUN_140c6e5e0(Visitor* apVisitor, const BSTSmartPointer<ActiveEffect>* apEffect);
};

// A reference; its magic target is the part compared here
class TESObjectREFR : public TESForm
{
public:
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unkA0;   // 0xa0
    void* unkA8;   // 0xa8
    void* unkB0;   // 0xb0
    void* unkB8;   // 0xb8
    void* unkC0;   // 0xc0
    void* unkC8;   // 0xc8
    void* unkD0;   // 0xd0
    void* unkD8;   // 0xd8
    void* unkE0;   // 0xe0
    void* unkE8;   // 0xe8
    void* unkF0;   // 0xf0
    void* unkF8;   // 0xf8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
};

class PlayerCharacter : public TESObjectREFR, public MagicTarget
{
};

extern PlayerCharacter* DAT_145aa4388;

// A visitor of a for-each over the active effects: the time passed since the last update and the list that
// receives the effects found with flag 31 set and flag 30 clear
class Visitor
{
public:
    float* unk00;   // 0x00
    BSTArray<ActiveEffect*>* unk08;   // 0x08
};

// The visitor of a for-each over the active effects: updates every effect that should be updated; when flag 31
// of an effect was clear before and flag 18 is set, sets flag 31 and, if the target of the effect is the player
// and its item is the last one of that kind and not one the player is addicted to, starts an image space
// modifier; puts every effect with flag 31 set and flag 30 clear into the visitor's list
ForEachResult FUN_140c6e5e0(Visitor* apVisitor, const BSTSmartPointer<ActiveEffect>* apEffect)
{
    ActiveEffect* pEffect = apEffect->get();
    if (pEffect)
    {
        const bool bFlag31 = (bool)((pEffect->unk84 >> 0x1f) & 1);
        if (pEffect->ShouldUpdate())
        {
            pEffect->UpdateEffect(*apVisitor->unk00);
        }
        if (!bFlag31 && (bool)((pEffect->unk84 >> 0x12) & 1))
        {
            AlchemyItem* pDrug = (AlchemyItem*)pEffect->unk48;
            MagicTarget* pTarget = pEffect->unk58;
            pEffect->unk84 |= 0x80000000;
            if (pTarget == (MagicTarget*)DAT_145aa4388 && pDrug->unresolved_vfunc_103() == 7 && pTarget->IsLastEffect(pDrug, pEffect))
            {
                if (!(pDrug->unresolved_vfunc_103() == 7 && pTarget->IsAddicted(pDrug)))
                {
                    if (pDrug->unk1B0)
                    {
                        TESImageSpaceModifier* pModifier = dynamic_cast<TESImageSpaceModifier*>(BGSDefaultObjectManager::QInstance().unkC0);
                        if (pModifier)
                        {
                            ImageSpaceModifierInstanceForm::TriggerIfNotActive(pModifier, 1.0f, 0);
                        }
                    }
                }
            }
        }
        if ((bool)((pEffect->unk84 >> 0x1f) & 1) && !(bool)((pEffect->unk84 >> 0x1e) & 1))
        {
            apVisitor->unk08->Add(pEffect);
        }
    }
    return VisitContinue;
}
}   // namespace f4m_140c6e5e0

// @f4 0x140c6e7e0
namespace f4m_140c6e7e0 {
extern uint32_t DAT_1438cce04;

class Actor;
class MagicItem;

class EffectItem {
public:
    bool Compare(const EffectItem* apOther) const;
};

template <int Bits, int Gen>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}
    uint32_t m_uiHandle;
};

template <class T, class THandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
};

class ActiveEffect {
public:
    void Dispel(bool abForce);

    bool IsFlagSet(uint32_t auiBit) const {
        return (static_cast<uint8_t>(uiFlags >> auiBit) & 1) != 0;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    uint32_t unk3C;
    uint64_t unk40;
    MagicItem* pSpell;
    EffectItem* pEffect;
    uint64_t unk58;
    void* pSource;
    uint64_t unk68, unk70, unk78;
    uint32_t unk80;
    uint32_t uiFlags;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class TPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct DispelEffectFunctor;

class MagicTarget {
public:
    uint64_t unk00, unk08;
    uint8_t ucFlags;

private:
    friend struct DispelEffectFunctor;
    void QueueSpellDispel(
        const MagicItem* apSpell,
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster,
        const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspActiveEffect);
};

struct DispelEffectFunctor {
    MagicItem* const* ppSpell;
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* phCaster;
    ActiveEffect* const* ppMatchEffect;
    bool* pbStop;
    MagicTarget* pTarget;
    bool* pbDispelled;

    unsigned int operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspActiveEffect) const;
};

// src: PC_PDB_2019 0x140c6e7e0
unsigned int DispelEffectFunctor::operator()(
    const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspActiveEffect) const {
    ActiveEffect* pEffect = arspActiveEffect.pPtr;
    unsigned int uiResult = 0;
    if (pEffect && !pEffect->IsFlagSet(18)) {
        if (pEffect->pSpell == *ppSpell) {
            uint32_t uiCaster = phCaster->m_uiHandle;
            if (uiCaster == DAT_1438cce04 || pEffect->hCaster.m_uiHandle == uiCaster) {
                int bMatches = 1;
                if (*ppMatchEffect) {
                    bMatches = ((*ppMatchEffect)->pSource == pEffect->pSource);
                }
                if (bMatches) {
                    bool bDispel = true;
                    if (*ppMatchEffect) {
                        bDispel = !pEffect->pEffect->Compare((*ppMatchEffect)->pEffect);
                        *pbStop = !bDispel;
                    }
                    if (bDispel) {
                        if (pTarget->ucFlags & 1) {
                            pTarget->QueueSpellDispel(*ppSpell, *phCaster, arspActiveEffect);
                        } else {
                            pEffect->Dispel(true);
                        }
                        *pbDispelled = true;
                    }
                }
            }
        }
    }
    return *pbStop ? 1 : 0;
}
}   // namespace f4m_140c6e7e0

// @f4 0x140c6e910
namespace f4m_140c6e910 {
struct Entry {
    char pad[0x48];
    void* ownerKey;
    void* categoryKey;
    char pad2[0x84 - 0x58];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 18) & 1) != 0; }
};

struct Filter {
    void** ownerKey;
    void** requiredTag;
    void** categoryKey;
    bool* keepGoing;
};

bool FUN_140c4fcb0(Entry* entry, void* tag);
void FUN_140c4ede0(Entry* entry, bool value);

int FUN_140c6e910(Filter* filter, Entry** slot)
{
    Entry* entry = *slot;
    if (entry && !entry->IsHidden() && entry->ownerKey == *filter->ownerKey) {
        void* tag = *filter->requiredTag;
        if (!tag || FUN_140c4fcb0(entry, tag)) {
            if (entry->categoryKey == *filter->categoryKey) {
                FUN_140c4ede0(entry, true);
                if (*filter->keepGoing) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c6e910

// @f4 0x140c6e9b0
namespace f4m_140c6e9b0 {
// A magic effect (the definition of an effect); only two of its virtual slots are used here
class MagicEffect
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual int unresolved_vfunc_103();   // +0x338: the archetype of the effect
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual bool unresolved_vfunc_117();   // +0x3a8
};

class ActiveEffect
{
public:
    void Dispel(bool abForce);

    MagicEffect* GetMagicEffect() const { return unk48; }

    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    MagicEffect* unk48;   // 0x48: the magic effect this active effect was made from
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    unsigned int unk80;   // 0x80
    unsigned int unk84;   // 0x84: flags, bit 0x12 keeps an effect from being dispelled
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;   // 0x00
};

// Result of a for-each visitor
enum ForEachResult
{
    VisitStop = 0,
    VisitContinue = 1
};

// A visitor that dispels effects of one archetype; its first field points to that archetype's value
class Visitor
{
public:
    int* unk00;   // 0x00
};

// The visitor of a for-each over the active effects: dispels every effect that may be dispelled and whose
// archetype is the visitor's value, or is of archetype 7 with the effect's flag set when the value is 5
ForEachResult FUN_140c6e9b0(Visitor* apVisitor, const BSTSmartPointer<ActiveEffect>* apEffect)
{
    ActiveEffect* pEffect = apEffect->get();
    if (pEffect && !((bool)((pEffect->unk84 >> 0x12) & 1)))
    {
        MagicEffect* pArchetype = pEffect->GetMagicEffect();
        MagicEffect* pMatch = (pArchetype->unresolved_vfunc_103() == 7) ? pEffect->GetMagicEffect() : 0;
        const bool bFlag = pMatch ? pMatch->unresolved_vfunc_117() : false;
        const int iValue = *apVisitor->unk00;
        if (pEffect->GetMagicEffect()->unresolved_vfunc_103() == iValue || (bFlag && iValue == 5))
        {
            pEffect->Dispel(true);
        }
    }
    return VisitContinue;
}
}   // namespace f4m_140c6e9b0

// @f4 0x140c6ea80
namespace f4m_140c6ea80 {
struct Filter;
struct Owner;

struct Item
{
    uint8_t unk00[0x84];
    uint32_t flags;

    bool IsFlag18() const { return (flags >> 18) & 1; }
    bool FUN_140c4fcb0(Filter* filter);
    Owner* FUN_140c4eb80();
    void FUN_140c4ede0(bool enable);
};

struct ItemList
{
    void FUN_140c6daa0(Item* item);
};

// Visitor: items of the captured owner that pass the optional filter are enabled and collected.
struct CollectMatchingItems
{
    Filter** filter;
    Owner** owner;
    ItemList* results;

    int FUN_140c6ea80(Item* const& entry);
};

int CollectMatchingItems::FUN_140c6ea80(Item* const& entry)
{
    Item* item = entry;
    bool matches = !*filter || item->FUN_140c4fcb0(*filter);
    if (item && !item->IsFlag18() && item->FUN_140c4eb80() == *owner && matches)
    {
        item->FUN_140c4ede0(true);
        results->FUN_140c6daa0(item);
    }
    return 1;
}
}   // namespace f4m_140c6ea80

// @f4 0x140c6eb30
namespace f4m_140c6eb30 {
uint64_t FUN_140c4eb80(uint64_t);
uint64_t FUN_140c4ede0(uint64_t, uint8_t);
uint64_t FUN_140c6daa0(uint64_t, uint64_t);

uint32_t FUN_140c6eb30(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
    if ((static_cast<uint8_t>((value2 >> 0x12)) & 1) != 0) {
        return 1;
    }
    const uint64_t callResult1 = FUN_140c4eb80(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
    if (callResult1 != value5) {
        return 1;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value1 + 0x48);
    if (value8 == value7) {
        return 1;
    }
    FUN_140c4ede0(value1, 1);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_140c6daa0(value10, value1);
    return 1;
}
}   // namespace f4m_140c6eb30

// @f4 0x140c6ebc0
namespace f4m_140c6ebc0 {
struct Actor;
struct ActiveEffect_140c6ebc0;
struct EffectSetting_140c6ebc0;
struct MagicTarget_140c6ebc0;

extern "C" {
bool FUN_140c4fcb0(ActiveEffect_140c6ebc0* pEffect, const Actor* pActor);
EffectSetting_140c6ebc0* FUN_140c4eb80(ActiveEffect_140c6ebc0* pEffect);
void FUN_140c4ede0(ActiveEffect_140c6ebc0* pEffect, bool bDispel);
void FUN_140c6daa0(MagicTarget_140c6ebc0* pTarget, ActiveEffect_140c6ebc0& effect);
}

// src: PC_PDB_2019 0x140c6ebc0
// addr: 0x140c6ebc0
struct ActiveEffect_140c6ebc0
{
    void* pVtable;                     // +0x00
    unsigned char pad[0x84 - 0x08];    // +0x08
    unsigned int uiFlags;              // +0x84
};

struct EffectSetting_140c6ebc0
{
    unsigned char pad[0xd0];           // +0x00
    int eArchetype;                    // +0xd0
};

struct MagicTarget_140c6ebc0
{
    unsigned char pad[0x08];
};

// Captured smart pointers of the lambda: the effect to test, the archetype
// object and the target that owns the effect list.
struct DispelContext_140c6ebc0
{
    ActiveEffect_140c6ebc0* pEffectToCheck;      // +0x00
    void* pArchetypeCheck;             // +0x08
    MagicTarget_140c6ebc0* pTarget;              // +0x10
};

// src: reasoned - dispels an active effect whose archetype matches the captured effect.
int FUN_140c6ebc0(DispelContext_140c6ebc0* ctx, ActiveEffect_140c6ebc0** ppEffect)
{
    ActiveEffect_140c6ebc0* pCheckEffect = ctx->pEffectToCheck;
    ActiveEffect_140c6ebc0* pEffect = *ppEffect;
    void* pVtable = *(void**)pCheckEffect;

    bool bCaster = pVtable == nullptr || FUN_140c4fcb0(pEffect, (const Actor*)pVtable);

    if (pEffect != nullptr && ((unsigned char)((unsigned int)pEffect->uiFlags >> 0x12) & 1) == 0)
    {
        EffectSetting_140c6ebc0* pSetting = FUN_140c4eb80(pEffect);
        if (pSetting->eArchetype == *(const int*)ctx->pArchetypeCheck && bCaster)
        {
            FUN_140c4ede0(pEffect, true);
            FUN_140c6daa0(ctx->pTarget, *pEffect);
        }
    }
    return 1;
}
}   // namespace f4m_140c6ebc0

// @f4 0x140c6ec80
namespace f4m_140c6ec80 {
uint64_t FUN_140c4ede0(uint64_t, uint32_t, uint64_t);

uint32_t FUN_140c6ec80(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
        if (!((static_cast<uint8_t>((value2 >> 0x12)) & 1) != 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1 + 0x60);
            if (!(value5 != value4)) {
                const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6);
                FUN_140c4ede0(value1, static_cast<uint32_t>(value7), arg1);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140c6ec80

// @f4 0x140c6ece0
namespace f4m_140c6ece0 {
extern "C" void FUN_140c4ede0(void* self, uint8_t flag);

extern "C" int FUN_140c6ece0(void** self, void** param)
{
    void* obj = *param;
    if (obj != nullptr) {
        uint8_t* flag = reinterpret_cast<uint8_t*>(*self);
        if (*flag != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x84) |= 0x80000000U;
        }
        FUN_140c4ede0(obj, 1);
    }
    return 1;
}
}   // namespace f4m_140c6ece0

// @f4 0x140c6ed20
namespace f4m_140c6ed20 {
// src: REASONED - anonymous-namespace GetEffectsDispel: a spell that is not permanent still
// dispels its effects unless the effect type says otherwise; the dispel effect type asks the
// spell for its own answer.

class MagicItem
{
public:
    bool IsPermanent() const;
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual int GetEffectType() const;
    virtual void V104();
    virtual int GetDispelFlag() const;
};

bool FUN_140c6ed20(MagicItem const& arSpell)
{
    bool bDispel = !arSpell.IsPermanent();
    if (bDispel)
    {
        switch (arSpell.GetEffectType())
        {
        case 0:
        case 2:
        case 3:
        case 7:
        case 8:
        case 11:
        case 13:
            bDispel = true;
            break;
        case 6:
            bDispel = arSpell.GetDispelFlag() != 0;
            break;
        default:
            break;
        }
    }
    return bDispel;
}
}   // namespace f4m_140c6ed20

// @f4 0x140c6edf0
namespace f4m_140c6edf0 {
struct Item_140c6edf0 {
    char pad0[0x48];
    void* owner;            // 0x48
    void* key;              // 0x50
    char pad58[0x20];
    uint32_t state;         // 0x78
    char pad7c[8];
    uint32_t flags;         // 0x84
    bool IsFlagged() const { return (flags >> 18) & 1; }
};

struct Ref_140c6edf0 {
    char pad0[0x50];
    void* key;              // 0x50
};

bool FUN_140c4fcb0(Item_140c6edf0* item, Ref_140c6edf0* ref);
bool FUN_14006cfe0(void* a, void* b);

struct Closure_140c6edf0 {
    void** owner;               // 0x00
    Ref_140c6edf0** first;      // 0x08
    Ref_140c6edf0** second;     // 0x10
    bool* found;                // 0x18

    int FUN_140c6edf0(Item_140c6edf0** item);
};

int Closure_140c6edf0::FUN_140c6edf0(Item_140c6edf0** pItem)
{
    Item_140c6edf0* it = *pItem;
    if (it && !it->IsFlagged() && it->owner == *owner) {
        Ref_140c6edf0* a = *first;
        if (!a || FUN_140c4fcb0(it, a)) {
            Ref_140c6edf0* b = *second;
            int differs = 1;
            if (b)
                differs = FUN_14006cfe0(it->key, b->key) == 0;
            if (differs) {
                it->state = 0;
                *found = true;
            }
        }
    }
    return !*found;
}
}   // namespace f4m_140c6edf0

// @f4 0x140c6eeb0
namespace f4m_140c6eeb0 {
struct Target_140c6eeb0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void Update(float delay, bool now); // slot 7

    uint8_t unk08[0x40];
    void*   owner; // 0x48
    uint8_t unk50[0x20];
    void*   value; // 0x70
};

// A visitor: sets the value on targets owned by *owner.
struct Visitor_140c6eeb0
{
    int FUN_140c6eeb0(Target_140c6eeb0** target);

    void** owner; // 0x00
    void** value; // 0x08
};

int Visitor_140c6eeb0::FUN_140c6eeb0(Target_140c6eeb0** target)
{
    Target_140c6eeb0* t = *target;
    if (t && t->owner == *owner)
    {
        t->value = *value;
        t->Update(0.0f, true);
    }
    return 1;
}
}   // namespace f4m_140c6eeb0

// @f4 0x140c6ef00
namespace f4m_140c6ef00 {
class Target_140c6ef00
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void Slot7(float value, bool flag);
};

struct Handle_140c6ef00
{
    Target_140c6ef00* target;
};

class Owner_140c6ef00
{
public:
    int FUN_140c6ef00(Handle_140c6ef00* handle);
};

int Owner_140c6ef00::FUN_140c6ef00(Handle_140c6ef00* handle)
{
    Target_140c6ef00* target = handle->target;
    if (target)
        target->Slot7(0.0f, true);
    return 1;
}
}   // namespace f4m_140c6ef00

// @f4 0x140c6ef30
namespace f4m_140c6ef30 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(float, unsigned char);
};



unsigned int FUN_140c6ef30(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	v0->V7(0.0f, 1);
	}
	return 1;
}
}   // namespace f4m_140c6ef30

// @f4 0x140c6efc0
namespace f4m_140c6efc0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c6efc0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint16_t value2 = *reinterpret_cast<uint16_t*>(arg0);
        uint16_t value3 = *reinterpret_cast<uint16_t*>((value1 + 0x8C));
        if (value3 == value2) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
            if (value1 != value4) {
                long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
                *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
                if (value4 != 0) {
                    long value6 = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
                    if (value6 == 0) {
                        char* value7 = *reinterpret_cast<char**>(value4);
                        (*reinterpret_cast<void (***)(char*, uint32_t, char*, char*)>(value4))[0](value4, 1, value1, arg0);
                    }
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140c6efc0
