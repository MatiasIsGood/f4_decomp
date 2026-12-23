// src/f4staging/f4blk_1422e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1422e3000
namespace f4m_1422e3000 {
struct Object_1422e3000 {
    char pad00[0x30];
    void* pTarget;
};

void FUN_142291ed0(void* target);

void FUN_1422e3000(Object_1422e3000* object)
{
    void* target = object->pTarget;
    if (target != 0)
        FUN_142291ed0(target);
}
}   // namespace f4m_1422e3000

// @f4 0x1422e3010
namespace f4m_1422e3010 {
struct Object;

struct Object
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
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

void FUN_14210ecb0(void*);

void FUN_1422e3010(Object* apArg1)
{
    apArg1->vf24();
    if (apArg1->m30 != 0)
    {
        FUN_14210ecb0(apArg1->m30);
    }
    apArg1->m30 = 0;
}
}   // namespace f4m_1422e3010

// @f4 0x1422e3060
namespace f4m_1422e3060 {
typedef void (*Callback0V)(void);

void FUN_1422e3060(int64_t *argument1,char argument2)
{
  if ((char)argument1[9] == argument2) {
    *(bool *)(argument1 + 9) = (char)argument1[9] == '\0';
                     ((Callback0V)(*(uint64_t *)(*argument1 + 0xe0)))();
    return;
  }
  return;
}
}   // namespace f4m_1422e3060

// @f4 0x1422e3080
namespace f4m_1422e3080 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1422e3080(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1422e3080

// @f4 0x1422e3090
namespace f4m_1422e3090 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1422e3090(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1422e3090

// @f4 0x1422e30a0
namespace f4m_1422e30a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object3
{
    Object4* m0;
    uint8_t pad8[0x58];
};

struct Object2
{
    uint8_t pad0[0x2978];
    Object3 m2978[1];
    uint8_t pad29d8[0x57c];
    uint8_t m2f54;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    Object5* m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf7();
    virtual void vf6();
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
    virtual int vf81();
    int m8;
};

struct Object6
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
    virtual void vf12(void*);
};

extern "C" Object6* DAT_146577eb0;
void FUN_14210ecb0(void*);
void FUN_142292450(void*, const wchar_t*, uint64_t);
uint64_t FUN_142293100(void*);
uint64_t FUN_142293670(void*);
void FUN_1422975f0(void*, const wchar_t*, uint64_t, uint64_t, uint64_t);

struct IMEManagerBase
{
    uint8_t pad0[0x20];
    Object2* pMovie;
    uint8_t pad28[0x8];
    void* pTextField;

    void FUN_1422e30a0(const wchar_t* pstr, uint64_t len);
};

void IMEManagerBase::FUN_1422e30a0(const wchar_t* pstr, uint64_t len)
{
    if (pTextField != 0)
    {
        FUN_142292450(pTextField, pstr, len);
        return;
    }
    Object2* movie = pMovie;
    if (movie != 0)
    {
        Object3* sub = &movie->m2978[movie->m2f54];
        Object4* hoist0 = sub->m0;
        if (hoist0 != 0)
        {
            if (hoist0->m8 != 0)
            {
                if (hoist0->m8->m8 == 0)
                {
                    return;
                }
                Object5* value3 = hoist0->m8;
                hoist0->m8->m8 = hoist0->m8->m8 + 1;
                ++value3->m8;
                FUN_14210ecb0(value3);
                if (value3->vf81() == 4)
                {
                    uint64_t endIdx = FUN_142293670(value3);
                    uint64_t beginIdx = FUN_142293100(value3);
                    FUN_1422975f0(value3, pstr, beginIdx, endIdx, len);
                }
                FUN_14210ecb0(value3);
            }
            else
            {
                if (--hoist0->m0 == 0)
                {
                    DAT_146577eb0->vf12(hoist0);
                }
                sub->m0 = 0;
            }
        }
    }
}
}   // namespace f4m_1422e30a0

// @f4 0x1422e31a0
namespace f4m_1422e31a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* FUN_1422e23c0(void*, void*, void*);

void* FUN_1422e31a0(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = FUN_1422e23c0(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1422e31a0

// @f4 0x1422e31f0
namespace f4m_1422e31f0 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

void FUN_14210ec90(void*);

void FUN_1422e31f0(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_1422e31f0

// @f4 0x1422e3220
namespace f4m_1422e3220 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_1422e3220();
};

// FUN_1422e3220: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_1422e3220()
{
    return this->unk20;
}
}   // namespace f4m_1422e3220

// @f4 0x1422e3230
namespace f4m_1422e3230 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1422e3230();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1422e3230()
{
    return form;
}
}   // namespace f4m_1422e3230

// @f4 0x1422e3240
namespace f4m_1422e3240 {
extern void FUN_142123730(uint64_t, uint64_t);
extern uint64_t FUN_142124f30(uint64_t);

bool FUN_1422e3240(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  if (argument2 != 0) {
    FUN_142123730((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x18) + 0x18));
  }
  value1 = FUN_142124f30((uint64_t)(*(int64_t *)(argument1 + 0x18) + 0x18));
  return value1 != 0;
}
}   // namespace f4m_1422e3240

// @f4 0x1422e3280
namespace f4m_1422e3280 {
struct Holder_1422e3280
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;   
};

void FUN_142100860(void* object);

bool FUN_1422e3280(Holder_1422e3280* holder)
{
    void* object = holder->unk20;
    if (object != 0)
    {
        FUN_142100860(object);
        return true;
    }
    return false;
}
}   // namespace f4m_1422e3280

// @f4 0x1422e32a0
namespace f4m_1422e32a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x2f54];
    unsigned char m2f54; // +0x2f54
};

struct Object3
{
    uint8_t pad0[0x2978];
    Object4* m2978; // +0x2978
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    Object5* m8; // +0x8
};

struct Object5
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
    virtual int vf81();
    int m8; // +0x8
};

struct Object6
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
    virtual void* vf12(void*);
};

extern Object6* DAT_146577eb0;
void* FUN_14210ecb0(void*);
void* FUN_142293350(void*);

void* FUN_1422e32a0(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m20 + ((((unsigned __int64)(unsigned int)apArg1->m20->m2f54) * 3) << 5));
        if (sub->m2978 != 0)
        {
            if (sub->m2978->m8 != 0)
            {
                if (sub->m2978->m8->m8 == 0)
                {
                    return 0;
                }
                Object5* value3 = sub->m2978->m8;
                sub->m2978->m8->m8 = sub->m2978->m8->m8 + 1;
                ++value3->m8;
                FUN_14210ecb0(value3);
                int result2 = value3->vf81();
                if (result2 == 4)
                {
                    ++value3->m8;
                    void* result3 = FUN_142293350(value3);
                    FUN_14210ecb0(value3);
                    FUN_14210ecb0(value3);
                    return result3;
                }
                FUN_14210ecb0(value3);
                return 0;
            }
            void* value11 = sub->m2978;
            if (--sub->m2978->m0 == 0)
            {
                DAT_146577eb0->vf12(value11);
            }
            sub->m2978 = 0;
        }
    }
    return 0;
}
}   // namespace f4m_1422e32a0

// @f4 0x1422e3380
namespace f4m_1422e3380 {
const char* FUN_1422e3380()
{
    return "UNKNOWN";
}
}   // namespace f4m_1422e3380

// @f4 0x1422e3390
namespace f4m_1422e3390 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422e3390()
{
    return false;
}
}   // namespace f4m_1422e3390

// @f4 0x1422e33a0
namespace f4m_1422e33a0 {
int64_t FUN_1422e33a0(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1422e33a0

// @f4 0x1422e33d0
namespace f4m_1422e33d0 {
namespace Scaleform
{
    template <class T> class FixedSizeHash;
    template <class T> class Ptr;

    namespace GFx
    {
        class Movie;
        class ASIMEManager;
    }

    // Hash table node holding a key, its value and the hash policy. The reference
    // wrapper exposes the hash of the referenced key.
    template <class Key, class Value, class Hash>
    class HashNode
    {
    public:
        class NodeRef
        {
        public:
            Key pKey;

            unsigned __int64 GetHash() const;
        };
    };

    template <class Key, class Value, class Hash>
    unsigned __int64 HashNode<Key, Value, Hash>::NodeRef::GetHash() const
    {
        size_t n = 8;
        unsigned __int64 h = 0x1505;
        do
        {
            --n;
            h = h * 0x1003f + reinterpret_cast<const unsigned char*>(pKey)[n];
        } while (n != 0);
        return h;
    }

    // src: PC_PDB_2019 0x1422e33d0
    template unsigned __int64 HashNode<GFx::Movie*, Ptr<GFx::ASIMEManager>, FixedSizeHash<GFx::Movie*> >::NodeRef::GetHash() const;
}
}   // namespace f4m_1422e33d0

// @f4 0x1422e3400
namespace f4m_1422e3400 {
void FUN_142122cc0(void*, const char*);

void* FUN_1422e3400(void* apArg1, void* apArg2)
{
    FUN_142122cc0(apArg2, "UNKNOWN");
    return apArg2;
}
}   // namespace f4m_1422e3400

// @f4 0x1422e35c0
namespace f4m_1422e35c0 {
void FUN_142122cc0(void*, const char*);

void* FUN_1422e35c0(void* apArg1, void* apArg2)
{
    FUN_142122cc0(apArg2, "Unknown");
    return apArg2;
}
}   // namespace f4m_1422e35c0

// @f4 0x1422e35f0
namespace f4m_1422e35f0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1422e35f0();
};

int BGSActionData::FUN_1422e35f0() {
    return 0;
}
}   // namespace f4m_1422e35f0

// @f4 0x1422e3600
namespace f4m_1422e3600 {
// src: PC_PDB_2019 0x1422e3600
namespace Scaleform { namespace GFx {

namespace Text { class IMEStyle { public: enum Category { V0, V1, V2, V3, V4 }; }; }

class TextField
{
public:
    void HighlightCompositionStringText(unsigned __int64 pos, unsigned __int64 len, Text::IMEStyle::Category hcategory);
};

class IMEManagerBase
{
public:
    enum TextHighlightStyle { V0, V1, V2, V3, V4 };
    void HighlightText(unsigned __int64 pos, unsigned __int64 len, TextHighlightStyle style, bool clause);
    char pad[0x30];
    TextField* pTextField;
};

void IMEManagerBase::HighlightText(unsigned __int64 pos, unsigned __int64 len, TextHighlightStyle style, bool clause)
{
    if (pTextField)
    {
        Text::IMEStyle::Category cat;
        switch (style)
        {
        case V0: cat = Text::IMEStyle::V0; break;
        case V1: cat = Text::IMEStyle::V1; break;
        case V2: cat = Text::IMEStyle::V2; break;
        case V3: cat = Text::IMEStyle::V3; break;
        case V4: cat = Text::IMEStyle::V4; break;
        default: cat = Text::IMEStyle::V0; break;
        }
        pTextField->HighlightCompositionStringText(pos, len, cat);
    }
}

} }
}   // namespace f4m_1422e3600

// @f4 0x1422e3660
namespace f4m_1422e3660 {
// Empty stub: returns immediately without touching any state.
void FUN_1422e3660() {
}
}   // namespace f4m_1422e3660

// @f4 0x1422e3670
namespace f4m_1422e3670 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
class Log;

namespace GFx {
class FileOpenerBase;

class IMEManagerBase
{
public:
    virtual void unknown000();
    virtual unsigned long Init(Log* plog, FileOpenerBase* fileOpener, const char* xmlFileName, bool bcheckIMEExists);
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();

    uint8_t unknown008[0x50];
    bool bCheckIMEExists;
    uint8_t unknown059[0x7];
    Log* pLog;
};

}
}

unsigned long FUN_1422e3670(Scaleform::GFx::IMEManagerBase* object, Scaleform::Log* plog, Scaleform::GFx::FileOpenerBase* fileOpener, const char* xmlFileName, bool bcheckIMEExists)
{
    object->bCheckIMEExists = bcheckIMEExists;
    return 1;
}
}   // namespace f4m_1422e3670

// @f4 0x1422e3680
namespace f4m_1422e3680 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct CandidateList
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual bool unknown068();
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    CandidateList* candidateList;
};

bool FUN_1422e3680(IMEManagerBase* object)
{
    CandidateList* candidateList = object->candidateList;
    if (candidateList != nullptr)
        return candidateList->unknown068();
    return false;
}
}   // namespace f4m_1422e3680

// @f4 0x1422e36a0
namespace f4m_1422e36a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1422e36a0(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1422e36a0

// @f4 0x1422e36b0
namespace f4m_1422e36b0 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1422e36b0(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1422e36b0

// @f4 0x1422e36d0
namespace f4m_1422e36d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1422e36d0(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace f4m_1422e36d0

// @f4 0x1422e36e0
namespace f4m_1422e36e0 {
struct UnkObject_1422e36e0 {
    uint8_t unk00[0xfc];
    uint32_t flags;      
};

uint32_t FUN_1422e36e0(UnkObject_1422e36e0* obj)
{
    return (obj->flags >> 11) & 1;
}
}   // namespace f4m_1422e36e0

// @f4 0x1422e36f0
namespace f4m_1422e36f0 {
namespace Scaleform { namespace GFx {
class TextField {
public:
    bool IsIMEEnabled() const;
    bool IsReadOnly() const;
    bool IsIMEDisabledFlag() const { return ((Flags >> 11) & 1) != 0; }
    bool IsPassword() const { return ((Flags >> 2) & 1) != 0; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint32_t unkf8;
    uint32_t Flags;   // fc
};
}}

// src: PC_PDB_2019 0x1422e36f0
bool Scaleform::GFx::TextField::IsIMEEnabled() const {
    return !IsIMEDisabledFlag() && !IsReadOnly() && !IsPassword();
}
}   // namespace f4m_1422e36f0

// @f4 0x1422e3730
namespace f4m_1422e3730 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


bool FUN_1422e3730(Object* apArg1, void* apArg2)
{
    return (apArg1->m20 == apArg2);
}
}   // namespace f4m_1422e3730

// @f4 0x1422e3740
namespace f4m_1422e3740 {
// Empty stub: returns immediately without touching any state.
void FUN_1422e3740() {
}
}   // namespace f4m_1422e3740

// @f4 0x1422e3750
namespace f4m_1422e3750 {
// Empty stub: returns immediately without touching any state.
void FUN_1422e3750() {
}
}   // namespace f4m_1422e3750

// @f4 0x1422e3760
namespace f4m_1422e3760 {
struct Object_1422e3760 {
    char pad00[0x20];
    void* pTarget;
};

void FUN_142100860(void* target);

void FUN_1422e3760(Object_1422e3760* object)
{
    void* target = object->pTarget;
    if (target != 0)
        FUN_142100860(target);
}
}   // namespace f4m_1422e3760

// @f4 0x1422e3770
namespace f4m_1422e3770 {
// Empty stub: returns immediately without touching any state.
void FUN_1422e3770() {
}
}   // namespace f4m_1422e3770

// @f4 0x1422e3780
namespace f4m_1422e3780 {
// Empty stub: returns immediately without touching any state.
void FUN_1422e3780() {
}
}   // namespace f4m_1422e3780

// @f4 0x1422e3790
namespace f4m_1422e3790 {
struct Object;

struct Object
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
    virtual unsigned char vf30(void*, void*, void*);
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

void FUN_14210ecb0(void*);

void FUN_1422e3790(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if ((apArg1->vf30(apArg2, apArg3, apArg4)) != 0)
    {
        if (apArg1->m30 != 0)
        {
            if (apArg4 == apArg1->m30)
            {
                apArg1->vf24();
                if (apArg1->m30 != 0)
                {
                    FUN_14210ecb0(apArg1->m30);
                }
                apArg1->m30 = 0;
            }
        }
    }
}
}   // namespace f4m_1422e3790

// @f4 0x1422e37f0
namespace f4m_1422e37f0 {
// Empty stub: returns immediately without touching any state.
void FUN_1422e37f0() {
}
}   // namespace f4m_1422e37f0

// @f4 0x1422e3800
namespace f4m_1422e3800 {
// Empty stub: returns immediately without touching any state.
void FUN_1422e3800() {
}
}   // namespace f4m_1422e3800

// @f4 0x1422e3810
namespace f4m_1422e3810 {
// Empty stub: returns immediately without touching any state.
void FUN_1422e3810() {
}
}   // namespace f4m_1422e3810

// @f4 0x1422e3820
namespace f4m_1422e3820 {
struct Object_1422e3820 {
    char pad00[0x30];
    void* pTarget;
};

void FUN_1422974a0(void* target);

void FUN_1422e3820(Object_1422e3820* object)
{
    void* target = object->pTarget;
    if (target != 0)
        FUN_1422974a0(target);
}
}   // namespace f4m_1422e3820

// @f4 0x1422e3830
namespace f4m_1422e3830 {
void FUN_1422e1f50();

void FUN_1422e3830(void)
{
    FUN_1422e1f50();
    return;
}
}   // namespace f4m_1422e3830

// @f4 0x1422e3840
namespace f4m_1422e3840 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

void FUN_14210ecb0(void*);

int FUN_1422e3840(Object* apArg1)
{
    if (apArg1->m30 != 0)
    {
        FUN_14210ecb0(apArg1->m30);
    }
    apArg1->m30 = 0;
    apArg1->m20 = 0;
    return 0;
}
}   // namespace f4m_1422e3840

// @f4 0x1422e38a0
namespace f4m_1422e38a0 {
// Empty stub: returns immediately without touching any state.
void FUN_1422e38a0() {
}
}   // namespace f4m_1422e38a0

// @f4 0x1422e38b0
namespace f4m_1422e38b0 {
namespace Scaleform
{
class Log;

// src: PC_PDB_2019, reference count implementation symbols
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

private:
    int RefCount;
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void AddRef() throw();
    void Release() throw();
};

class RefCountNTSImpl : public RefCountImplCore
{
public:
    void Release() const;
};

// src: PC_PDB_2019, reference-counted pointer instantiations
template <class T>
class Ptr
{
public:
    T* pObject;

    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }

    Ptr& operator=(const Ptr& other) throw()
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

};

// src: reasoned names for the tagged string descriptor and its character data
class String
{
public:
    const char* ToCStr() const
    {
        return reinterpret_cast<const DataDesc*>(Descriptor & ~uintptr_t(3))->Data;
    }

private:
    struct DataDesc
    {
        size_t Size;
        int RefCount;
        char Data[1];
    };

    uintptr_t Descriptor;
};

// src: reasoned reconstruction of the global heap's allocation interface
class MemoryHeap
{
public:
    virtual void HeapSlot00() = 0;
    virtual void HeapSlot01() = 0;
    virtual void HeapSlot02() = 0;
    virtual void HeapSlot03() = 0;
    virtual void HeapSlot04() = 0;
    virtual void HeapSlot05() = 0;
    virtual void HeapSlot06() = 0;
    virtual void HeapSlot07() = 0;
    virtual void HeapSlot08() = 0;
    virtual void HeapSlot09() = 0;
    virtual void* Alloc(size_t size, const void* info) = 0;
};

extern MemoryHeap* DAT_146577eb0;
extern const uintptr_t DAT_142d274a0;
extern const uintptr_t DAT_142ee7fc8;

namespace GFx
{

class ASIMEManager;
class IMEManagerBase;
class Loader;
class Movie;
class TextField;

// src: PC_PDB_2019, CreateASIMEManager and ASMovieRootBase symbols
class ASSupport
{
public:
    virtual ~ASSupport();
    virtual void SupportSlot01() = 0;
    virtual Ptr<ASIMEManager> CreateASIMEManager() = 0;
};

class ASMovieRootBase : public RefCountVImpl
{
public:
    // src: reasoned names for the movie root's movie and script support
    Movie* pMovie;
    ASSupport* pASSupport;
};

class StateBag
{
public:
    virtual ~StateBag();
};

// src: PC_PDB_2019, Movie and State layouts
class Movie : public RefCountVImpl, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};

class State : public RefCountVImpl
{
private:
    unsigned StateType;
};

class TextField : public RefCountNTSImpl
{
};

// src: reasoned placement of the virtual hooks and callback ownership slots
class ASIMEManager : public RefCountVImpl
{
public:
    struct IMEFuncHandler
    {
        const uintptr_t* VTable;
        mutable volatile int RefCount;
        IMEManagerBase* pManager;

        explicit IMEFuncHandler(IMEManagerBase* manager)
        {
            VTable = &DAT_142d274a0;
            pManager = manager;
            RefCount = 1;
            VTable = &DAT_142ee7fc8;
        }

        static void* operator new(size_t size) throw()
        {
            return DAT_146577eb0->Alloc(size, 0);
        }

        void Release() { reinterpret_cast<RefCountVImpl*>(this)->Release(); }
    };

    virtual void ScriptSlot01() = 0;
    virtual void ScriptSlot02() = 0;
    virtual void ScriptSlot03() = 0;
    virtual void ScriptSlot04() = 0;
    virtual void ScriptSlot05() = 0;
    virtual void ScriptSlot06() = 0;
    virtual void ScriptSlot07() = 0;
    virtual void ScriptSlot08() = 0;
    virtual void ScriptSlot09() = 0;
    virtual void ScriptSlot10() = 0;
    virtual void ScriptSlot11() = 0;
    virtual void ScriptSlot12() = 0;
    virtual void ScriptSlot13() = 0;
    virtual void ScriptSlot14() = 0;
    virtual void ScriptSlot15() = 0;
    virtual void ScriptSlot16() = 0;
    virtual void ScriptSlot17() = 0;
    virtual void ScriptSlot18() = 0;
    virtual void SetCandidateListPath(const char* path) = 0;
    virtual void SetActiveMovie(Movie* movie) = 0;
    virtual void SetIMEManager(IMEManagerBase* manager) = 0;

private:
    uintptr_t ScriptState00;
    uintptr_t ScriptState01;
    uintptr_t ScriptState02;
    uintptr_t ScriptState03;
    uintptr_t ScriptState04;
    uintptr_t ScriptState05;
    uintptr_t ScriptState06;
    uintptr_t ScriptState07;
    uintptr_t ScriptState08;
    uintptr_t ScriptState09;
    uintptr_t ScriptState10;
    uintptr_t ScriptState11;
    uintptr_t ScriptState12;
    uintptr_t ScriptState13;
    uintptr_t ScriptState14;

public:
    Ptr<IMEFuncHandler> CandidateListFuncHandler;
    Ptr<IMEFuncHandler> LanguageBarFuncHandler;
};

// src: reasoned reconstruction of the movie-to-manager hash and its node reference
struct MovieManagerHash
{
    struct Entry
    {
        intptr_t NextInChain;
        size_t HashValue;
        Movie* Key;
        Ptr<ASIMEManager> Value;
    };

    struct Table
    {
        size_t EntryCount;
        intptr_t SizeMask;
        Entry Entries[1];
    };

    struct NodeRef
    {
        Movie* const& Key;
        const Ptr<ASIMEManager>& Value;
    };

    Table* pTable;
};

intptr_t FUN_1422e23c0(const MovieManagerHash* hash, Movie* const& key);
void FUN_1422e2200(MovieManagerHash* hash, void* allocator, const MovieManagerHash::NodeRef& node, size_t hashValue);

// src: PC_PDB_2019 0x1422e38b0, with reasoned names for unresolved virtual hooks
class __declspec(novtable) IMEManagerBase : public State
{
public:
    virtual void IMESlot01() = 0;
    virtual void IMESlot02() = 0;
    virtual void IMESlot03() = 0;
    virtual void IMESlot04() = 0;
    virtual void ResetMovieState() = 0;
    virtual void IMESlot06() = 0;
    virtual void IMESlot07() = 0;
    virtual void IMESlot08() = 0;
    virtual void IMESlot09() = 0;
    virtual void IMESlot10() = 0;
    virtual void IMESlot11() = 0;
    virtual void IMESlot12() = 0;
    virtual void IMESlot13() = 0;
    virtual void IMESlot14() = 0;
    virtual void IMESlot15() = 0;
    virtual void IMESlot16() = 0;
    virtual void IMESlot17() = 0;
    virtual void IMESlot18() = 0;
    virtual void IMESlot19() = 0;
    virtual void IMESlot20() = 0;
    virtual void IMESlot21() = 0;
    virtual void IMESlot22() = 0;
    virtual void IMESlot23() = 0;
    virtual void OnFinalize() = 0;
    virtual void IMESlot25() = 0;
    virtual void IMESlot26() = 0;
    virtual void IMESlot27() = 0;
    virtual void IMESlot28() = 0;
    virtual void IMESlot29() = 0;
    virtual void IMESlot30() = 0;
    virtual void IMESlot31() = 0;
    virtual void OnSetActiveMovie(Movie* movie) = 0;
    virtual void SetActiveMovie(Movie* pmovie);

private:
    Ptr<ASIMEManager> pASIMEManager;
    Movie* pMovie;
    Loader* pLoader;
    Ptr<TextField> pTextField;
    int64_t CursorPosition;
    String CandidateSwfPath;
    bool IMEDisabled;
    MovieManagerHash MovieASIMEManagerHash;
    bool bCheckIMEExists;
    Log* pLog;
};

// src: PC_PDB_2019 0x1422e38b0
void IMEManagerBase::SetActiveMovie(Movie* pmovie)
{
    if (pmovie == pMovie)
        return;

    OnSetActiveMovie(pmovie);
    OnFinalize();
    if (pTextField.pObject)
        pTextField.pObject->Release();
    pTextField.pObject = 0;
    if (pmovie)
    {
        MovieManagerHash* managers = &MovieASIMEManagerHash;
        intptr_t index = FUN_1422e23c0(managers, pmovie);
        if (index >= 0 && managers && managers->pTable && index <= managers->pTable->SizeMask)
        {
            const MovieManagerHash::Entry& entry = managers->pTable->Entries[index];
            if (entry.Value.pObject)
                entry.Value.pObject->AddRef();
            if (pASIMEManager.pObject)
                pASIMEManager.pObject->Release();
            pASIMEManager.pObject = entry.Value.pObject;
        }
        else
        {
            ResetMovieState();
            ASSupport* support = pmovie->pASMovieRoot->pASSupport;
            if (support)
            {
                pASIMEManager = support->CreateASIMEManager();
                if (pASIMEManager.GetPtr())
                {
                    pASIMEManager->SetIMEManager(this);
                    pASIMEManager->SetCandidateListPath(CandidateSwfPath.ToCStr());

                    ASIMEManager::IMEFuncHandler* candidateHandler = new ASIMEManager::IMEFuncHandler(this);
                    ASIMEManager::IMEFuncHandler*& candidateSlot = pASIMEManager->CandidateListFuncHandler.pObject;
                    if (candidateSlot)
                        candidateSlot->Release();
                    candidateSlot = candidateHandler;

                    ASIMEManager::IMEFuncHandler* languageHandler = new ASIMEManager::IMEFuncHandler(this);
                    ASIMEManager::IMEFuncHandler*& languageSlot = pASIMEManager->LanguageBarFuncHandler.pObject;
                    if (languageSlot)
                        languageSlot->Release();
                    languageSlot = languageHandler;

                    pASIMEManager->SetActiveMovie(pmovie);
                    MovieManagerHash::NodeRef node = {pmovie, pASIMEManager};
                    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&pmovie);
                    size_t hash = 5381;
                    size_t remaining = sizeof(pmovie);
                    do
                    {
                        hash = hash * 65599 + bytes[--remaining];
                    } while (remaining);
                    FUN_1422e2200(managers, managers, node, hash);
                }
            }
        }
    }
    if (pTextField.pObject)
        pTextField.pObject->Release();
    pTextField.pObject = 0;
    pMovie = pmovie;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422e38b0

// @f4 0x1422e3b60
namespace f4m_1422e3b60 {
// Scaleform GFx IME support. The shared headers do not declare these GFx classes yet, so the
// members and the virtual-function slots this function uses are declared here.

namespace Scaleform {
namespace GFx {

// The colours, font sizes and flags a movie applies to its IME candidate list.
class IMECandidateListStyle;

// The reference-counted pointer the engine keeps its managers in.
template <class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    T* pObject;                     // 0x00
};

// The movie side of the IME: the style is pushed into the movie's own IME state.
class MovieImpl
{
public:
    void SetIMECandidateListStyle(const IMECandidateListStyle& style);
};

// The platform side of the IME. Only the last virtual below is called by this function; the ones
// before it are declared for their slots, which the class's vtable fixes (the shared map names
// some of them, the rest are unnamed code).
class ASIMEManager
{
public:
    virtual ~ASIMEManager();                        // 0x00
    virtual void FUN_14241bf00();                   // 0x08
    virtual void FUN_142419eb0();                   // 0x10
    virtual void FUN_14241b340();                   // 0x18
    virtual void FUN_14241a7c0();                   // 0x20
    virtual void FUN_14241a900();                   // 0x28
    virtual void FUN_14241a8d0();                   // 0x30
    virtual void FUN_14241a8a0();                   // 0x38
    virtual void FUN_14241a840();                   // 0x40
    virtual void FUN_14241a870();                   // 0x48
    virtual void FUN_14241a810();                   // 0x50
    virtual void FUN_14241a7e0();                   // 0x58
    virtual void FUN_14241a790();                   // 0x60
    virtual bool IsCandidateListReady();            // 0x68 false until a platform manager overrides it
};

// The base of every engine state; its only virtual is the destructor.
class State
{
public:
    virtual ~State();

private:
    uint8_t StateStorage[0x10];     // 0x08 engine bookkeeping, not touched here
};

// The movie-independent base of the IME manager: it owns the platform manager and the movie, and
// hands the candidate list style to both.
class IMEManagerBase : public State
{
public:
    bool SetCandidateListStyle(const IMECandidateListStyle& style);

    virtual ~IMEManagerBase();                      // 0x00
    virtual void FUN_1422e3670();                   // 0x08 Init
    virtual void FUN_1422e3660();                   // 0x10 IMECommand
    virtual void FUN_1422e3810();                   // 0x18
    virtual void FUN_1422e35f0();                   // 0x20 HandleIMEEvent
    virtual void FUN_1422e2ff0();                   // 0x28 ClearCandidateListPath
    virtual void FUN_1422e3c10();                   // 0x30
    virtual void FUN_1422e3380();                   // 0x38 GetConversionMode
    virtual void FUN_1422e3c30();                   // 0x40
    virtual void FUN_1422e3390();                   // 0x48 GetEnabled
    virtual void FUN_1422e3400();                   // 0x50 GetInputLanguage
    virtual void FUN_1422e2d70();                   // 0x58 BroadcastIMEConversion
    virtual void FUN_1422e2e50();                   // 0x60
    virtual void FUN_1422e2e30();                   // 0x68
    virtual void FUN_1422e2e10();                   // 0x70
    virtual void FUN_1422e2dd0();                   // 0x78
    virtual void FUN_1422e2df0();                   // 0x80
    virtual void FUN_1422e2db0();                   // 0x88
    virtual void FUN_1422e2d90();                   // 0x90
    virtual void FUN_1422e2d50();                   // 0x98
    virtual void FUN_1422e38a0();                   // 0xa0 SendLangBarMessage
    virtual void FUN_1422e3bf0();                   // 0xa8 SetConversionMode
    virtual void FUN_1422e32a0();                   // 0xb0 GetCompositionString
    virtual void FUN_1422e3800();                   // 0xb8 OnShutdown
    virtual void FUN_1422e3780();                   // 0xc0
    virtual void OnCandidateListStyleRequest(const IMECandidateListStyle& style);   // 0xc8

private:
    Ptr<ASIMEManager> pASIMEManager;    // 0x18
    MovieImpl* pMovie;                  // 0x20
};

} // namespace GFx
} // namespace Scaleform

// Pushes the candidate list style to the movie and to the platform IME manager; false when there is
// no platform manager that can show a candidate list.
// src: PC_PDB_2019 0x1422e3b60
bool Scaleform::GFx::IMEManagerBase::SetCandidateListStyle(const Scaleform::GFx::IMECandidateListStyle& style)
{
    if (pMovie)
        pMovie->SetIMECandidateListStyle(style);

    if (pASIMEManager && pASIMEManager->IsCandidateListReady())
    {
        OnCandidateListStyleRequest(style);
        return true;
    }

    return false;
}
}   // namespace f4m_1422e3b60

// @f4 0x1422e3bc0
namespace f4m_1422e3bc0 {
// src: PC_PDB_2019 0x1422e3bc0

namespace Scaleform {
namespace GFx {

class TextField
{
public:
    __int64 GetCaretIndex() const;
    void SetCompositionStringPosition(unsigned __int64 pos);
};

class State
{
public:
    virtual ~State();

private:
    void* m_unk08;
    void* m_unk10;
};

class IMEManagerBase : public State
{
public:
    void SetCompositionPosition();

private:
    void* pASIMEManager; // 0x18
    void* pMovie;        // 0x20
    void* pLoader;       // 0x28
    TextField* pTextField; // 0x30
};

void IMEManagerBase::SetCompositionPosition()
{
    if (pTextField)
        pTextField->SetCompositionStringPosition(pTextField->GetCaretIndex());
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422e3bc0

// @f4 0x1422e3bf0
namespace f4m_1422e3bf0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422e3bf0()
{
    return false;
}
}   // namespace f4m_1422e3bf0

// @f4 0x1422e3c00
namespace f4m_1422e3c00 {
// src: PC_PDB_2019 0x1422e3c00

class TextField;

extern void FUN_142298120(void* pTextField, wchar_t const* pstr, unsigned __int64 len);

namespace Scaleform { namespace GFx {

class IMEManagerBase
{
public:
    char pad0[0x30];
    TextField* pTextField;

    void SetCompositionText(wchar_t const* pstr, unsigned __int64 len);
};

void IMEManagerBase::SetCompositionText(wchar_t const* pstr, unsigned __int64 len)
{
    if (pTextField)
        FUN_142298120(pTextField, pstr, len);
}

}}
}   // namespace f4m_1422e3c00

// @f4 0x1422e3c10
namespace f4m_1422e3c10 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422e3c10()
{
    return false;
}
}   // namespace f4m_1422e3c10

// @f4 0x1422e3c20
namespace f4m_1422e3c20 {
struct Object_1422e3c20 {
    char pad00[0x30];
    void* pTarget;
};

void FUN_1422981b0(void* target);

void FUN_1422e3c20(Object_1422e3c20* object)
{
    void* target = object->pTarget;
    if (target != 0)
        FUN_1422981b0(target);
}
}   // namespace f4m_1422e3c20

// @f4 0x1422e3c30
namespace f4m_1422e3c30 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422e3c30()
{
    return false;
}
}   // namespace f4m_1422e3c30

// @f4 0x1422e3c40
namespace f4m_1422e3c40 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};


void FUN_1422e3c40(Object* apArg1, void* apArg2)
{
    apArg1->m80 = apArg2;
}
}   // namespace f4m_1422e3c40

// @f4 0x1422e3c50
namespace f4m_1422e3c50 {
struct Object_1422e3c50 {
    char pad00[0x30];
    void* pTarget;
};

void FUN_14229a310(void* target);

void FUN_1422e3c50(Object_1422e3c50* object)
{
    void* target = object->pTarget;
    if (target != 0)
        FUN_14229a310(target);
}
}   // namespace f4m_1422e3c50

// @f4 0x1422e3db0
namespace f4m_1422e3db0 {
// src: PC_PDB_2019 0x1422e3db0

extern "C" void FUN_14210ec90(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* DAT_146577eb0;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        DAT_146577eb0->Free(ptr);
    }
};

template <class T, int SID>
struct AllocatorGH {
    __forceinline static void* Alloc(void*, size_t size) {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        if (ptr) {
            DAT_146577eb0->Free(ptr);
        }
    }
};

template <class T, int SID>
struct AllocatorDH {
    __forceinline static void* Alloc(void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return static_cast<MemoryHeap*>(pheapAddr)->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        DAT_146577eb0->Free(ptr);
    }
};

template <class C>
class Ptr {
public:
    C* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            FUN_14210ec90(pObject);
        }
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline size_t operator()(const T& data) const {
        size_t size = sizeof(T);
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        size_t hash = 5381;
        while (size > 0) {
            --size;
            hash = hash * 65599 + p[size];
        }
        return hash;
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline size_t operator()(const T& data) const {
        return (size_t)data;
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

namespace Scaleform { namespace GFx {
class Movie;
class ASIMEManager;
}}

typedef Scaleform::HashNode<
    Scaleform::GFx::Movie*,
    Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,
    Scaleform::FixedSizeHash<Scaleform::GFx::Movie*> > NodeT;
typedef NodeT::NodeHashF HashFT;
typedef Scaleform::AllocatorGH<Scaleform::GFx::Movie*, 2> AllocT;
typedef Scaleform::HashsetCachedNodeEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, NodeT::NodeAltHashF, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                size_t hv = HashFT()(e->Value);
                newHash.add<NodeT>(pheapAddr, e->Value, hv);
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_1422e3db0

// @f4 0x1422e3f30
namespace f4m_1422e3f30 {
// src: PC_PDB_2019 0x1422e3f30

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
class StringLH : public String {
public:
    StringLH();
};

namespace GFx {

// Maps a font name to the font resource created for it.
class FontMap {
public:
    struct MapEntry {
        void* pFont;   // +0x00
        void* pExtra;  // +0x08
    };
};

}  // namespace GFx

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace f4m_1422e3f30
