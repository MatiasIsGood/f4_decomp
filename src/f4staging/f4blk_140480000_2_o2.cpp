// src/f4staging/f4blk_140480000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x140482070
namespace f4m_140482070 {
// FUN_140482070: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140482070 {
    uint64_t unk00;  // 00

    void FUN_14008c200();
};

struct Object_140482070 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_140482070* inner;  // 100

    void FUN_140482070();
};

void Object_140482070::FUN_140482070()
{
    inner->FUN_14008c200();
}
}   // namespace f4m_140482070

// @f4 0x1404827b0
namespace f4m_1404827b0 {
struct TESObjectREFR;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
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
    virtual void* vf140();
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
    virtual void* vf140();
    uint8_t pad8[0xe8];
    Object6* mf0;
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned short m20;
};

struct Object7
{
    uint8_t pad0[0x20];
    unsigned short m20;
};

struct Object8
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj20
{
    float m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    int m18;
};

extern uint32_t DAT_1436d9b50;
extern unsigned char DAT_1436d9990;
extern unsigned char DAT_1458d4e90[];
void* FUN_14000ac90(BSSimpleList<uint32_t>*, void*);
BSSimpleList<uint32_t>* FUN_14008c660(void*);
void* FUN_1401cfac0(void*, float, int);
void* FUN_140401810(void*);
unsigned char FUN_14040ee40(void*);
void* FUN_140483650(void*, void*, void*, void*);
void* FUN_140483d80(void*, void*, void*);
void* FUN_141ba3be0(void*, void*);
Object3* FUN_141c93980(void*, void*, unsigned char, bool);

struct TESObjectREFR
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
    virtual void* vf140();
    void FUN_1404827b0();
    uint8_t pad8[0xe8];
    Object7* pLoadedData;
    uint8_t padf8[0x8];
    void* m100;
};

void TESObjectREFR::FUN_1404827b0()
{
    BSSimpleList<uint32_t>* result = FUN_14008c660(this->m100);
    if (result && (result->m_pkNext || result->m_item))
    {
        Object3* result3 = FUN_141c93980(this->vf140(), DAT_1458d4e90, 1, true);
        if (result3)
        {
            void* ud = result3->vf4();
            if (ud)
            {
                do
                {
                    Object4* spchild = 0;
                    FUN_14000ac90(result, &spchild);
                    Object8* value16 = (Object8*)spchild;
                    if (spchild != 0)
                    {
                        Object5* value7 = (Object5*)spchild;
                        void* result6 = spchild->vf140();
                        if (result6 != 0)
                        {
                            if (DAT_1436d9990 != 0)
                            {
                                FUN_140483d80(this, ud, value7);
                            }
                            else
                            {
                                void* result8 = value7->vf140();
                                FUN_140483650(this, ud, value7, result8);
                                if (value7->mf0 != 0)
                                {
                                    value7->mf0->m20 |= 0x2000;
                                }
                                FUN_140401810(value7);
                                unsigned char result11 = FUN_14040ee40(value7);
                                if (result11 != 0 && this->pLoadedData != 0)
                                {
                                    this->pLoadedData->m20 |= 0x100;
                                }
                            }
                        }
                        value16 = (Object8*)value7;
                    }
                    BSSimpleList<uint32_t>* value21 = result->m_pkNext;
                    if (value16 != 0)
                    {
                        Object9* sub = (Object9*)&value16->m20;
                        long result12 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                        if (((result12 - 1) & 0x3ff) == 0)
                        {
                            sub->vf1();
                        }
                    }
                    result = value21;
                } while (result != 0);
                void* result14 = this->vf140();
                StackObj20 tmp2;
                tmp2.m8 = 0;
                tmp2.m0 = 0.0f;
                tmp2.m10 = 0;
                tmp2.m18 = 0;
                FUN_141ba3be0(result14, &tmp2);
                FUN_1401cfac0(result14, (float)((__int64)(DAT_1436d9b50)), 0);
            }
        }
    }
}
}   // namespace f4m_1404827b0

// @f4 0x140482990
namespace f4m_140482990 {
// addr: 0x140482990
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct BSHandleRefObject_140482990
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_140482990
{
    char pad00[0x20];
    BSHandleRefObject_140482990 handleRefObject;
    char pad30[0xd0];
    void* extraList;
};

template <class T>
struct NiPointer_140482990
{
    T* m_pObject;

    ~NiPointer_140482990() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject_140482990* o = &m_pObject->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

BSSimpleList<uint32_t>* FUN_14008c660(void* extraList) throw();
bool FUN_14000ac90(const uint32_t* handle, TESObjectREFR_140482990** out) throw();
void FUN_1404824f0(TESObjectREFR_140482990* refr) throw();

void FUN_140482990(TESObjectREFR_140482990* self)
{
    BSSimpleList<uint32_t>* node = FUN_14008c660(self->extraList);
    if (node && (node->m_pkNext || node->m_item))
    {
        do
        {
            TESObjectREFR_140482990* raw = 0;
            FUN_14000ac90(&node->m_item, &raw);
            NiPointer_140482990<TESObjectREFR_140482990> refr;
            refr.m_pObject = raw;
            if (refr.m_pObject)
                FUN_1404824f0(refr.m_pObject);
            node = node->m_pkNext;
        } while (node);
    }
}
}   // namespace f4m_140482990

// @f4 0x140482a30
namespace f4m_140482a30 {
// src: Gamebryo (NiMatrix3: three 16-byte rows)
class __declspec(align(16)) NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMatrix)
    {
        for (int i = 0; i < 3; ++i)
        {
            const float f3 = arMatrix.m_pEntry[i][3];
            const float f2 = arMatrix.m_pEntry[i][2];
            const float f1 = arMatrix.m_pEntry[i][1];
            const float f0 = arMatrix.m_pEntry[i][0];
            m_pEntry[i][0] = f0;
            m_pEntry[i][1] = f1;
            m_pEntry[i][2] = f2;
            m_pEntry[i][3] = f3;
        }
        return *this;
    }
    float m_pEntry[3][4];
};

// src: Gamebryo (NiTransform: rotation, translation, scale)
class __declspec(align(16)) NiTransform
{
public:
    NiTransform() { m_fScale = 1.0f; }
    // Copies the transform as four 16-byte rows; the scale default is written first and then overwritten
    // by the last row (translation and scale).
    NiTransform(const NiTransform& arTransform)
    {
        const float* pSource = &arTransform.m_Rotate.m_pEntry[0][0];
        float* pDest = &m_Rotate.m_pEntry[0][0];
        _mm_store_ps(pDest, _mm_load_ps(pSource));
        _mm_store_ps(pDest + 4, _mm_load_ps(pSource + 4));
        _mm_store_ps(pDest + 8, _mm_load_ps(pSource + 8));
        m_fScale = 1.0f;
        _mm_store_ps(pDest + 12, _mm_load_ps(pSource + 12));
    }

    NiTransform operator*(const NiTransform& arTransform) const;

    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

class BSFixedString;

// src: PC_PDB_2019 (NiAVObject: its parent at 0x28, local transform at 0x30)
class NiNode;
class NiAVObject
{
public:
    char cData00[0x28];
    NiNode* m_pkParent;          // 0x28
    NiTransform m_kLocal;        // 0x30
};

class NiNode : public NiAVObject
{
};

// src: PC_PDB_2019 (BSUtilities)
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryCore, bool abDontAttach);
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetAttachNodeInitialTransform(const NiTransform& arTransform);
};

extern const BSFixedString DAT_1458d4e90;   // the name of the attach node

// src: PC_PDB_2019 (TESObjectREFR; virtual slots from the class vtable)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void SetBiped3DLoading(unsigned int auiCount);   // slot 119 (+0x3b8) (name assumed)
    virtual void OnBipedLoaded();   // slot 120 (+0x3c0) (name assumed)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460) (name assumed)

    void StoreRefAttachNodeInitialPosition();

    char cData08[0x18 - 0x8];
    unsigned short sInGameFormFlags;   // 0x18
    char cData1A[0x100 - 0x1a];
    ExtraDataList* pExtraList;         // 0x100
};

// Saves the attach node's transform relative to the root of the reference's 3D in its extra data.
// src: PC_PDB_2019 0x140482a30
void TESObjectREFR::StoreRefAttachNodeInitialPosition()
{
    if (static_cast<unsigned char>(sInGameFormFlags >> 2) & 1)
    {
        NiAVObject* pAttachNode = BSUtilities::GetObjectByName(Get3D(), DAT_1458d4e90, true, true);
        if (pAttachNode)
        {
            NiTransform kTransform(pAttachNode->m_kLocal);
            for (NiNode* pParent = pAttachNode->m_pkParent; pParent; pParent = pParent->m_pkParent)
                kTransform = pParent->m_kLocal * kTransform;
            pExtraList->SetAttachNodeInitialTransform(kTransform);
        }
    }
}
}   // namespace f4m_140482a30

// @f4 0x140482d70
namespace f4m_140482d70 {
uint64_t FUN_1403f4da0(uint64_t);
uint64_t FUN_1403f5d50(uint64_t);
uint64_t FUN_14008cc80(uint64_t, uint64_t);
uint64_t FUN_140411410(uint64_t, uint64_t);
uint64_t FUN_14008cb10(uint64_t, uint64_t);
class DispatchInterface140482d70_7f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_1459d6fd0;

void FUN_140482d70(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    uint32_t outputValue2;
    if (!(arg2 == 0)) {
        if (!(arg1 == 0)) {
            const uint64_t value301 = DAT_1459d6fd0;
            if (!(arg1 == value301)) {
                const uint64_t callResult421 = FUN_1403f4da0(arg2);
                if (!(static_cast<uint8_t>(callResult421) != 0)) {
                    const uint64_t callResult541 = FUN_1403f5d50(arg2);
                    if (!(static_cast<uint8_t>(callResult541) != 0)) {
                        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
                        FUN_14008cc80(value631, arg2);
                        FUN_140411410(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
                        const uint32_t value911 = outputValue1;
                        const uint64_t value951 = *reinterpret_cast<const uint64_t*>(arg2 + 0x100);
                        outputValue2 = value911;
                        FUN_14008cb10(value951, reinterpret_cast<uintptr_t>(&outputValue2));
                        const uint64_t value1161 = *reinterpret_cast<const uint64_t*>(arg2);
                        reinterpret_cast<DispatchInterface140482d70_7f*>(arg2)->Invoke(0x80000000u);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140482d70

// @f4 0x140482e10
namespace f4m_140482e10 {
extern void **FUN_14008b5f0(void *extraData);
// src: reasoned — resolves an extra-data form only when its type matches.
void *GetTypedExtraForm74(const void *object) {
  void *extraData = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(object) + 0x100);
  void **holder = FUN_14008b5f0(extraData);
  if (holder && *holder) {
    void *form = *holder;
    if (*(static_cast<const uint8_t *>(form) + 0x1A) == 74)
      return form;
  }
  return 0;
}
}   // namespace f4m_140482e10

// @f4 0x140482e40
namespace f4m_140482e40 {
extern void **FUN_14008b5f0(void *extraData);
// src: reasoned — resolves an extra-data form only when its type matches.
void *GetTypedExtraForm63(const void *object) {
  void *extraData = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(object) + 0x100);
  void **holder = FUN_14008b5f0(extraData);
  if (holder && *holder) {
    void *form = *holder;
    if (*(static_cast<const uint8_t *>(form) + 0x1A) == 63)
      return form;
  }
  return 0;
}
}   // namespace f4m_140482e40

// @f4 0x140482e70
namespace f4m_140482e70 {
extern "C" void* FUN_14008b5f0(void* self);

struct FUN_140482e70_Struct {
    uint8_t unk00[0xd0];
    uint64_t unkD0;
    uint8_t unkD8[0x28];
    void* unk100;
};

extern "C" void* FUN_140482e70(FUN_140482e70_Struct* self)
{
    void* result = FUN_14008b5f0(self->unk100);
    if (result != nullptr) {
        return reinterpret_cast<uint8_t*>(result) + 8;
    }
    return &self->unkD0;
}
}   // namespace f4m_140482e70

// @f4 0x140482eb0
namespace f4m_140482eb0 {
struct Self
{
    void**   m_pVt;
    uint8_t  m_auGap08[0xf8];
    void*    m_pField100;
};

typedef void (*VFunc)(Self* self, int arg);

extern "C" void FUN_140087ab0(void* p, void* a2, void* a3, void* a4, float a5);

void FUN_140482eb0(Self* self, void* a2, void* a3, void* a4, float a5)
{
    FUN_140087ab0(self->m_pField100, a2, a3, a4, a5);
    ((VFunc)self->m_pVt[13])(self, 0x800);
}
}   // namespace f4m_140482eb0

// @f4 0x140482f40
namespace f4m_140482f40 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140482f40(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140482f40

// @f4 0x140482f70
namespace f4m_140482f70 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140482f70(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140482f70
