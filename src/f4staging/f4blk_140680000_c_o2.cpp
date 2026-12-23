// src/f4staging/f4blk_140680000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14068c530
namespace f4m_14068c530 {
// Second argument points at an 8-byte value the callee reads.
void FUN_1406926f0(void* owner, void* value);

void FUN_14068c530(void* owner, void* value)
{
    void* saved = value;
    FUN_1406926f0(owner, &saved);
}
}   // namespace f4m_14068c530

// @f4 0x14068c550
namespace f4m_14068c550 {
struct Localm18;

struct Localm18
{
	unsigned __int64 u0;
	unsigned char u8;
	unsigned char u9;
	char pad0a[0x6];
};

extern char DAT_1461e0900[];
void FUN_141d0b390(void*);
void FUN_1406927b0(unsigned __int64, void*);
void FUN_141d0b3b0(void*);

void FUN_14068c550(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned char auiArg2, unsigned char auiArg3)
{
	Localm18 kLocalm18;
	FUN_141d0b390(DAT_1461e0900);
	kLocalm18.u0 = auiArg1;
	kLocalm18.u8 = (unsigned char)((unsigned char)auiArg2);
	kLocalm18.u9 = (unsigned char)((unsigned char)auiArg3);
	FUN_1406927b0(auiArg0, &kLocalm18);
	FUN_141d0b3b0(DAT_1461e0900);
}
}   // namespace f4m_14068c550

// @f4 0x14068c5d0
namespace f4m_14068c5d0 {
class Object;
struct Local8;

class Object
{

public:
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
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
};

struct Local8
{
	unsigned __int64 u0;
};

void FUN_1406926f0(unsigned __int64, void*);

void FUN_14068c5d0(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	kLocal8.u0 = auiArg1;
	unsigned __int64 r0 = apThis->V140();
	FUN_1406926f0(r0, &kLocal8);
}
}   // namespace f4m_14068c5d0

// @f4 0x14068c600
namespace f4m_14068c600 {
class Object;
struct Local8;

class Object
{

public:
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
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
};

struct Local8
{
	unsigned __int64 u0;
};

void FUN_140692870(unsigned __int64, void*);

void FUN_14068c600(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	kLocal8.u0 = auiArg1;
	unsigned __int64 r0 = apThis->V140();
	FUN_140692870(r0, &kLocal8);
}
}   // namespace f4m_14068c600

// @f4 0x14068c630
namespace f4m_14068c630 {
typedef uint64_t (*Callback1R)(uint64_t);
extern void FUN_1406927b0(uint64_t, uint64_t);
extern uint64_t FUN_140da4320(int64_t *);

struct FaceFunctor {
  uint64_t npc;
  bool flag1;
  bool flag2;
};

void FUN_14068c630(int64_t *argument1)
{
  uint64_t value1;
  FaceFunctor frame;

  frame.npc = FUN_140da4320(argument1);
  frame.flag1 = false;
  frame.flag2 = false;
  value1 = ((Callback1R)(*(uint64_t *)(*argument1 + 0x460)))((uint64_t)(argument1));
  FUN_1406927b0((uint64_t)(value1), (uint64_t)(&frame));
  return;
}
}   // namespace f4m_14068c630

// @f4 0x14068c670
namespace f4m_14068c670 {
struct BSFaceGenUtils;
struct Object2;
struct Actor;
struct Object4;

struct BSFaceGenUtils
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
    virtual Object2* vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void* vf139(int);
    uint8_t pad8[0x438];
    int m440;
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
    virtual Object4* vf46(void*);
};

struct Actor
{
    uint8_t pad0[0x170];
    unsigned char m170;
};

struct Object4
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
    virtual void* vf10();
};

struct StackObj30
{
    float m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    int m18;
};

extern unsigned char DAT_143733d88;
extern unsigned char DAT_143733da0;
void* FUN_1405b52e0(void*, void*, unsigned char, int, unsigned char);
void* FUN_1405b5cc0(void*, void*);
void* FUN_1405b5dc0(void*, void*, Object2*);
void* FUN_140685870(Object2*, void*, void*, int);
void FUN_14068b6e0(Object2*, void*, void*, uint8_t);
void* FUN_14068bfc0(Object2*, void*, void*, int);
void* FUN_140692630(Object2*, void*);
unsigned char FUN_1406940a0(void*, void*);
void* FUN_140da4320(BSFaceGenUtils*);
void* FUN_141ba3be0(Object2*, void*);

void FUN_14068c670(BSFaceGenUtils* apThis, Actor* apActor)
{
    unsigned char tmp;
    StackObj30 tmp2;
    if (apThis != 0)
    {
        void* result = apThis->vf139(0);
        Object2* result2 = (Object2*)apThis->vf129();
        void* result3 = FUN_140da4320(apThis);
        BSFaceGenUtils* value16 = (BSFaceGenUtils*)apThis;
        if (result3 != 0)
        {
            FUN_14068b6e0(result2, apActor, result3, (uint8_t)(((unsigned int)apThis->m440 >> 5) & 1));
            FUN_1405b5dc0(result3, apActor, result2);
            Object4* result6 = (Object4*)result2->vf46(&apActor->m170);
            BSFaceGenUtils* value13 = (BSFaceGenUtils*)apThis;
            if (result6 != 0)
            {
                void* result7 = result6->vf10();
                if (result7 != 0)
                {
                    FUN_1405b5cc0(result3, result7);
                    if (DAT_143733d88 != 0 || DAT_143733da0 != 0)
                    {
                        tmp = 1;
                        FUN_140692630(result2, &tmp);
                    }
                    FUN_14068bfc0(result2, apActor, result3, 0);
                    FUN_140685870(result2, result, result7, 0);
                    tmp2.m8 = 0;
                    tmp2.m10 = 0;
                    tmp2.m0 = 0.0f;
                    tmp2.m18 = 0;
                    FUN_141ba3be0(result2, &tmp2);
                }
                value13 = (BSFaceGenUtils*)result7;
            }
            unsigned char result13 = FUN_1406940a0(result3, apActor);
            if (result13 == 0)
            {
                FUN_1405b52e0(result3, apActor, 1, 0, result13);
            }
            value16 = value13;
        }
    }
}
}   // namespace f4m_14068c670

// @f4 0x14068c7e0
namespace f4m_14068c7e0 {
extern "C" void* FUN_140da4320(void* self);
extern "C" void FUN_1406921f0(void* self, void* args);

struct Cls_14068c7e0 {
    void** vtable;
};

struct Args_14068c7e0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_14068c7e0(Cls_14068c7e0* self, void* a2)
{
    void* rdi = FUN_140da4320(self);
    void** r8 = self->vtable;
    void* rax = reinterpret_cast<void*(*)(void*)>(r8[0x81])(self);
    if (rdi != nullptr && rax != nullptr) {
        Args_14068c7e0 args;
        args.unk00 = rdi;
        args.unk08 = rax;
        args.unk10 = a2;
        FUN_1406921f0(rax, &args);
    }
}
}   // namespace f4m_14068c7e0

// @f4 0x14068c850
namespace f4m_14068c850 {
struct Actor;
struct Procedure;

struct ProcedureArray
{
    Procedure** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    Procedure** GetIterator(uint32_t index) const
    {
        if (!count)
            return 0;
        return entries + index;
    }
};

struct Procedure
{
    ProcedureArray* GetChildren()
    {
        return reinterpret_cast<ProcedureArray*>(reinterpret_cast<uint8_t*>(this) + 0x78);
    }
};

struct Actor
{
    typedef void* (*GetProcedureStateMethod)(Actor*);
    const void* const* methods;

    void* GetProcedureState()
    {
        return reinterpret_cast<GetProcedureStateMethod>(methods[129])(this);
    }
};

void FUN_14068c7e0(Actor* actor, Procedure* procedure);
void FUN_1406914f0(ProcedureArray* children, Actor* const* actor);
void FUN_14068c670(Actor* actor, Procedure* procedure);

void FUN_14068c850(Actor* actor, Procedure* previous, Procedure* replacement)
{
    if (actor->GetProcedureState())
    {
        if (previous)
        {
            FUN_14068c7e0(actor, previous);
            Actor* owner = actor;
            FUN_1406914f0(previous->GetChildren(), &owner);
        }
        if (replacement)
        {
            FUN_14068c670(actor, replacement);
            ProcedureArray* children = replacement->GetChildren();
            Procedure** child = children->GetIterator(0);
            Procedure** end = children->GetIterator(children->count);
            for (; child != end; ++child)
                FUN_14068c670(actor, *child);
        }
    }
}
}   // namespace f4m_14068c850

// @f4 0x14068c900
namespace f4m_14068c900 {
class Actor;
class BGSColorForm;
class TESRace;

enum SEX { kMale, kFemale };

class BGSHeadPart {
public:
    enum HeadPartType { kHair = 2 };
};

namespace detail {
    template <class Char, bool Localized>
    class BSFixedString {
    public:
        const Char* data;
    };
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

class NiColor {
public:
    NiColor(const NiColor& color) : r(color.r), g(color.g), b(color.b) {}

    unsigned int PackRGB() const {
        unsigned int color = static_cast<unsigned char>(b * 255.0f);
        color = (color << 8) | static_cast<unsigned char>(g * 255.0f);
        return (color << 8) | static_cast<unsigned char>(r * 255.0f);
    }

    float r;
    float g;
    float b;
};

struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator*(float factor) const {
        return NiPoint3(x * factor, y * factor, z * factor);
    }
    friend NiPoint3 operator+(const NiPoint3& first, const NiPoint3& second) {
        return NiPoint3(first.x + second.x, first.y + second.y, first.z + second.z);
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0;
extern float DAT_1437342a0;

namespace BGSCharacterMorph {
    struct Group;

    struct Transform {
        Transform() : translation(DAT_145c08da0), rotation(DAT_145c08da0), scale(DAT_145c08da0) {}

        NiPoint3 translation;
        NiPoint3 rotation;
        NiPoint3 scale;
    };

    class FacialBoneRegion {
    public:
        Transform transform;
        char regionData[4];
        detail::BSFixedString<char, true> name;
        char morphData[0x58];
        unsigned int id;
    };
}

namespace BGSCharacterTint {
    enum EntrySlot { kSkinTone = 12 };

    namespace Template {
        class Entry {
        public:
            char entryData[0x1c];
            unsigned short index;
        };

        class Groups {
        public:
            Entry* GetFirstEntryForSlot(EntrySlot slot) const;
        };
    }
}

namespace {
    template <class T>
    class FaceGenArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    public:
        bool empty() const { return size == 0; }
        T* begin() const {
            if (empty())
                return nullptr;
            return static_cast<T*>(data);
        }
        T* end() const {
            if (empty())
                return nullptr;
            return static_cast<T*>(data) + size;
        }
    };

    struct FaceGenRaceData {
        char appearanceData[0x38];
        FaceGenArray<BGSCharacterMorph::Group*>* morphGroups;
        FaceGenArray<BGSCharacterMorph::FacialBoneRegion*>* boneRegions;
    };
}

class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegionByIndex(SEX sex, unsigned int index) const;
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(SEX sex, const char* name) const;

    unsigned int GetFacialBoneRegionCount(SEX sex) const {
        const FaceGenRaceData* data = faceGenData[sex];
        return data && data->boneRegions ? data->boneRegions->size : 0;
    }

    template <class Visitor>
    void ForEachMorphGroup(SEX sex, const Visitor& visitor) const {
        const FaceGenRaceData* data = faceGenData[sex];
        if (data && data->morphGroups) {
            const auto* groups = data->morphGroups;
            auto begin = groups->begin();
            const auto end = groups->end();
            while (begin != end && visitor(*begin) == 1)
                ++begin;
        }
    }

    char raceData[0x698];
    FaceGenRaceData* faceGenData[2];
};

class TESNPC {
public:
    SEX GetSex();
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType type) const;
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType type);
    const BGSColorForm* GetHairColor() const;
    void SetHairColor(BGSColorForm* color);
    const BGSCharacterTint::Template::Groups* GetTintingTemplate() const;
    void SetTintingData(unsigned short index, float intensity, unsigned int color);
    void GetFacialBoneRegionTransform(unsigned int id, BGSCharacterMorph::Transform& transform) const;
    void SetFacialBoneRegionTransform(unsigned int id, const BGSCharacterMorph::Transform& transform);
    void ResetMorphSliderValues();

    char npcData[0x1b8];
    TESRace* race;
};

class Actor {
public:
    TESNPC* GetNPC() const;
};

class TESDataHandler;
extern Actor* DAT_145aa4388;
extern TESDataHandler* DAT_1458cf080;
extern TESRace* DAT_1459daeb8;

enum GeneticParent { kFirstParent = 1, kSecondParent };
enum FormType { kHeadPartForm = 15 };

struct FindInheritedHair {
    FindInheritedHair(TESNPC& actor, const BGSHeadPart* const& parentHair, BGSHeadPart*& inheritedHair)
        : actor(actor), parentHair(parentHair), inheritedHair(inheritedHair) {}
    FindInheritedHair(const FindInheritedHair& other)
        : actor(other.actor), parentHair(other.parentHair), inheritedHair(other.inheritedHair) {}

    TESNPC& actor;
    const BGSHeadPart* const& parentHair;
    BGSHeadPart*& inheritedHair;
};

struct ReplaceActorHair {
    TESNPC& actor;
};

// Capture order for the out-of-line morph visitor.
class lambda_174deb3653c65a5bca6baf64c542baf8 {
public:
    lambda_174deb3653c65a5bca6baf64c542baf8(const TESNPC& firstParent, TESNPC& actor, TESRace* const& race,
                                            const TESNPC& secondParent, const GeneticParent& preferredParent)
        : firstParent(firstParent), actor(actor), race(race), secondParent(secondParent), preferredParent(preferredParent) {}

    int operator()(BGSCharacterMorph::Group* group) const;

    const TESNPC& firstParent;
    TESNPC& actor;
    TESRace* const& race;
    const TESNPC& secondParent;
    const GeneticParent& preferredParent;
};

struct ApplyUnpairedMorphs {
    int operator()(BGSCharacterMorph::Group* group) const;

    TESRace* const& race;
    const TESNPC& firstParent;
    TESNPC& actor;
};

void FUN_140691c20(TESDataHandler* data, FormType type, FindInheritedHair match);
void FUN_1406901a0(const ReplaceActorHair& replace, BGSHeadPart* previousHair, BGSHeadPart* inheritedHair);
int FUN_1406905e0(const ApplyUnpairedMorphs& visitor, BGSCharacterMorph::Group* group);

inline int ApplyUnpairedMorphs::operator()(BGSCharacterMorph::Group* group) const {
    return FUN_1406905e0(*this, group);
}

namespace BSFaceGenUtils {
    NiColor GetBlendedSkinTone(const TESNPC& firstParent, const TESNPC& secondParent);

    // src: PC_PDB_2019 0x14068c900
    void ApplyGeneticsToActor(const TESNPC& firstParent, const TESNPC& secondParent, TESNPC& actor, TESNPC* actorTemplate) {
        const SEX firstSex = const_cast<TESNPC&>(firstParent).GetSex();
        GeneticParent preferredParent = actor.GetSex() == firstSex ? kFirstParent : kSecondParent;
        {
            const ReplaceActorHair replaceHair = { actor };
            const TESNPC* hairSource = preferredParent == kFirstParent ? &firstParent : &secondParent;
            if (&firstParent == DAT_145aa4388->GetNPC()) {
                hairSource = &firstParent;
            } else if (&secondParent == DAT_145aa4388->GetNPC()) {
                hairSource = &secondParent;
            }

            const BGSHeadPart* const parentHair = hairSource->GetHeadPart(BGSHeadPart::kHair);
            if (parentHair) {
                BGSHeadPart* previousHair = actor.GetHeadPart(BGSHeadPart::kHair);
                BGSHeadPart* inheritedHair = nullptr;
                FUN_140691c20(DAT_1458cf080, kHeadPartForm, FindInheritedHair(actor, parentHair, inheritedHair));
                if (inheritedHair)
                    FUN_1406901a0(replaceHair, previousHair, inheritedHair);
            }
        }

        if (DAT_1459daeb8 && actor.race != DAT_1459daeb8) {
            const BGSColorForm* hairColor = firstParent.GetHairColor();
            if (hairColor)
                actor.SetHairColor(const_cast<BGSColorForm*>(hairColor));
        }

        {
            const NiColor skinToneColor = GetBlendedSkinTone(firstParent, secondParent);
            const unsigned int skinColor = skinToneColor.PackRGB();
            if (actor.GetTintingTemplate()) {
                const auto skinTone = actor.GetTintingTemplate()->GetFirstEntryForSlot(BGSCharacterTint::kSkinTone);
                if (skinTone) {
                    actor.SetTintingData(skinTone->index, 1.0f, skinColor);
                    if (actorTemplate)
                        actorTemplate->SetTintingData(skinTone->index, 1.0f, skinColor);
                }
            }
        }

        if (firstParent.race == secondParent.race && firstParent.race == actor.race) {
            TESRace* const race = firstParent.race;

            const unsigned int regionCount = race->GetFacialBoneRegionCount(const_cast<TESNPC&>(firstParent).GetSex());
            for (unsigned int index = 0; index < regionCount; ++index) {
                const auto firstRegion = race->GetFacialBoneRegionByIndex(const_cast<TESNPC&>(firstParent).GetSex(), index);
                const char* name = GetTextAfterLocalizationId_1401b2e10(firstRegion->name);
                const auto secondRegion = race->GetFacialBoneRegion(const_cast<TESNPC&>(secondParent).GetSex(), name);
                if (secondRegion) {
                    BGSCharacterMorph::Transform firstTransform;
                    firstParent.GetFacialBoneRegionTransform(firstRegion->id, firstTransform);
                    BGSCharacterMorph::Transform secondTransform;
                    secondParent.GetFacialBoneRegionTransform(secondRegion->id, secondTransform);
                    const float firstWeight = DAT_1437342a0;
                    const float secondWeight = 1.0f - firstWeight;
                    BGSCharacterMorph::Transform blended;
                    blended.translation = firstTransform.translation * firstWeight + secondTransform.translation * secondWeight;
                    blended.rotation = firstTransform.rotation * firstWeight + secondTransform.rotation * secondWeight;
                    blended.scale = firstTransform.scale * firstWeight + secondTransform.scale * secondWeight;
                    actor.SetFacialBoneRegionTransform(preferredParent == kFirstParent ? firstRegion->id : secondRegion->id, blended);
                }
            }

            actor.ResetMorphSliderValues();
            race->ForEachMorphGroup(const_cast<TESNPC&>(firstParent).GetSex(),
                                    lambda_174deb3653c65a5bca6baf64c542baf8(firstParent, actor, race, secondParent, preferredParent));
            if (preferredParent == kSecondParent) {
                const ApplyUnpairedMorphs applyUnpaired = { race, firstParent, actor };
                race->ForEachMorphGroup(const_cast<TESNPC&>(secondParent).GetSex(), applyUnpaired);
            }
        }
    }
}
}   // namespace f4m_14068c900

// @f4 0x14068cec0
namespace f4m_14068cec0 {
struct RenderState;
struct SceneNode;
struct Camera;
struct SceneTarget;

struct Point3
{
    float x;
    float y;
    float z;
};

struct Point4
{
    float x;
    float y;
    float z;
    float w;


};

struct PositionVisitor
{
    const Point4* position;
};

extern RenderState* DAT_145aa4388;
extern SceneTarget* DAT_1459dad60;
extern SceneTarget* DAT_1459dad98;

uint32_t FUN_140d74610(RenderState* state);
Camera* FUN_140da4320(RenderState* state);
Point3* FUN_14068fe40(Point3* result, Camera* camera, SceneTarget* target);
uint32_t FUN_1406926f0(SceneNode* node, PositionVisitor& visitor);

void FUN_14068cec0(SceneNode* node)
{
    SceneTarget* target = FUN_140d74610(DAT_145aa4388) == 0 ? DAT_1459dad98 : DAT_1459dad60;
    if (target)
    {
        Point3 projected;
        const Point3* point = FUN_14068fe40(&projected, FUN_140da4320(DAT_145aa4388), target);
        Point4 position;
        position.x = point->x;
        position.y = point->y;
        position.z = point->z;
        position.w = 1.0f;
        PositionVisitor visitor = {&position};
        FUN_1406926f0(node, visitor);
    }
}
}   // namespace f4m_14068cec0
