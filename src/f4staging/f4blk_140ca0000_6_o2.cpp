// src/f4staging/f4blk_140ca0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x140ca63f0
namespace f4m_140ca63f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x170];
    int m170; // +0x170
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(unsigned char);
};

struct Object3
{
    uint8_t pad0[0x128];
    void* m128; // +0x128
    uint8_t pad130[0xd8];
    void* m208; // +0x208
};

Object3* FUN_14006b1f0();
unsigned char FUN_140ca64b0(void*, void*);

bool FUN_140ca63f0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m170 == 5)
    {
        if (apArg1->vf192(1) == 0)
        {
            if ((void*)apArg2 != (void*)FUN_14006b1f0()->m128 && (void*)apArg2 != (void*)FUN_14006b1f0()->m208)
            {
                return ((FUN_140ca64b0(apArg1, apArg2)) == 0);
            }
            if ((FUN_140ca64b0(apArg1, FUN_14006b1f0()->m128)) != 0 || (FUN_140ca64b0(apArg1, FUN_14006b1f0()->m208)) != 0)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_140ca63f0

// @f4 0x140ca64b0
namespace f4m_140ca64b0 {
struct ExtraDataList_140ca64b0;

struct Owner_140ca64b0
{
    bool (**unk00)(Owner_140ca64b0*, bool);
    uint8_t unk08[0xf8];
    ExtraDataList_140ca64b0* extraData;
};

struct Limb_140ca64b0
{
    uint8_t unk00[0x24];
    uint8_t limb;
};

struct LimbData_140ca64b0
{
    uint8_t unk00[0x20];
    Limb_140ca64b0** limbs;
    uint8_t unk28[8];
    uint32_t count;
};

struct Match_140ca64b0
{
    uint8_t unk00[0x100];
    const void* bound;
};

extern Owner_140ca64b0* DAT_1459d6fd0;

extern "C" LimbData_140ca64b0* FUN_1400971c0(const ExtraDataList_140ca64b0* list);
extern "C" bool FUN_1400971d0(ExtraDataList_140ca64b0* list);
extern "C" void* FUN_140d6fdc0(Owner_140ca64b0* owner);
extern "C" Match_140ca64b0* FUN_14055f600(void* source, uint8_t limb);

bool FUN_140ca64b0(Owner_140ca64b0* owner, const void* tag)
{
    bool found = false;
    LimbData_140ca64b0* limbData = FUN_1400971c0(owner->extraData);
    if (limbData != 0)
    {
        if (owner == DAT_1459d6fd0 && !owner->unk00[192](owner, false))
        {
            FUN_1400971d0(owner->extraData);
        }
        else if (limbData->count > 0)
        {
            void* source = FUN_140d6fdc0(owner);
            if (source != 0)
            {
                for (uint32_t i = 0; i < limbData->count && !found; ++i)
                {
                    Limb_140ca64b0* limb = limbData->limbs[i];
                    Match_140ca64b0* match = FUN_14055f600(source, limb->limb);
                    found = match != 0 && match->bound == tag;
                }
            }
        }
    }
    return found;
}
}   // namespace f4m_140ca64b0

// @f4 0x140ca6740
namespace f4m_140ca6740 {
struct Object
{
    uint8_t unknown000[0x134];
    uint32_t unknown134;
    uint8_t unknown138[0x1c8];
    void* unknown300;
};

void FUN_140ca8b70(void* target, uint8_t index, float*** result);

float FUN_140ca6740(Object* object)
{
    float result = 0.0f;
    if (object->unknown300 != 0)
    {
        int32_t state = (object->unknown134 >> 1) & 7;
        if (state >= 3)
        {
            float* value = &result;
            float** values = &value;
            FUN_140ca8b70(object->unknown300, 0x2b, &values);
        }
    }
    return result;
}
}   // namespace f4m_140ca6740

// @f4 0x140ca6aa0
namespace f4m_140ca6aa0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }
    void SetVector(__m128 point) { _mm_store_ps(&x, point); }
    __m128 GetVector() const { return _mm_load_ps(&x); }
};

class TESObjectREFR {
public:
    float GetScale() const;
    const NiPoint3A& GetPosition() const { return position; }

    const NiPoint3& QueryBoundMax(NiPoint3& result) const { return dispatch->getBoundMax(this, result); }
    const NiPoint3& QueryBoundMin(NiPoint3& result) const { return dispatch->getBoundMin(this, result); }

private:
    struct Dispatch {
        void* precedingBounds[0x498 / sizeof(void*)];
        const NiPoint3& (*getBoundMin)(const TESObjectREFR*, NiPoint3&);
        const NiPoint3& (*getBoundMax)(const TESObjectREFR*, NiPoint3&);
    };
    const Dispatch* dispatch;
    unsigned char precedingPosition[0xc8];
    NiPoint3A position;
};

class Actor : public TESObjectREFR {
public:
    NiPoint3& GetActorRotation(NiPoint3& rotation) const;
};

namespace ActorUtils {
void ApplyActorRotation(const NiPoint3& rotation, NiPoint3& position);

// src: PC_PDB_2019 0x140ca6aa0
float GetActorBoundLocation(const Actor& actor, NiPoint3& position)
{
    NiPoint3 bound;
    const NiPoint3A maximum(actor.QueryBoundMax(bound));
    const NiPoint3A minimum(actor.QueryBoundMin(bound));
    NiPoint3A center;
    const float scale = actor.GetScale();
    const __m128 bottom = minimum.GetVector();
    const __m128 top = maximum.GetVector();
    const __m128 dimensions = _mm_sub_ps(top, bottom);
    const float width = _mm_cvtss_f32(dimensions);
    const float length = _mm_cvtss_f32(_mm_shuffle_ps(dimensions, dimensions, _MM_SHUFFLE(1, 1, 1, 1)));
    const float diameter = width > length ? width : length;
    center.SetVector(_mm_mul_ps(_mm_mul_ps(_mm_add_ps(top, bottom), _mm_set1_ps(0.5f)),
                               _mm_set1_ps(scale)));
    NiPoint3 rotation;
    ApplyActorRotation(actor.GetActorRotation(rotation), center);
    center.z = 0.0f;
    const __m128 location = _mm_add_ps(actor.GetPosition().GetVector(), center.GetVector());
    position.x = _mm_cvtss_f32(location);
    position.y = _mm_cvtss_f32(_mm_shuffle_ps(location, location, _MM_SHUFFLE(1, 1, 1, 1)));
    position.z = _mm_cvtss_f32(_mm_shuffle_ps(location, location, _MM_SHUFFLE(2, 2, 2, 2)));
    return diameter * 0.5f * scale;
}
}
}   // namespace f4m_140ca6aa0

// @f4 0x140ca6d90
namespace f4m_140ca6d90 {
struct InventoryForm
{
    void* vtable;
    uint64_t formState;
    uint32_t flags;
    uint32_t formId;
    uint16_t formVersion;
    uint8_t formType;
};

struct InventoryRules
{
    uint8_t ruleState[0x1c0];
    uint32_t keywordId;
};

struct InventoryMenu
{
    uint8_t menuState[0x418];
    InventoryRules* rules;
};

bool FUN_140dff2b0(InventoryMenu* menu);
bool FUN_140332e60(InventoryForm* form, uint32_t keywordId);

bool FUN_140ca6d90(InventoryMenu* menu, InventoryForm* form)
{
    if (FUN_140dff2b0(menu))
    {
        if (form->formType == 0x1d && !FUN_140332e60(form, menu->rules->keywordId))
            return true;
    }
    else
    {
        const uint32_t formType = form->formType;
        if (formType == 29 || formType == 34 || formType == 43 || formType == 44)
            return true;
    }
    return false;
}
}   // namespace f4m_140ca6d90
