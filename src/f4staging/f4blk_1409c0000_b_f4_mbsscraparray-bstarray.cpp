// src/f4staging/f4blk_1409c0000_b_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "ENUM_FORM_ID.h"

// @f4 0x1409cb3f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409cb3f0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


class BGSKeyword;
class TBO_InstanceData;
class TESObjectARMO;
class TESNPC;
class BGSOutfit;
class NiAVObject;

BGSKeyword* FUN_1401e2a30();

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        this->InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    void push_back(const T& arItem)
    {
        uint32_t uiIndex = this->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// Range-for over a pointer array.  src: PC_PDB_2019 (BSTArray iterator)
template <class T> struct ArrayIterator
{
    ArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    ArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const ArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T> inline ArrayIterator<T> begin(BSScrapArray<T>& arArray)
{
    return ArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}
template <class T> inline ArrayIterator<T> end(BSScrapArray<T>& arArray)
{
    return ArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

// The form list of one form type.  src: PC_PDB_2019 (BSTArray<TESForm*>)
struct FormArray
{
    TESForm** data;
    uint32_t capacity;
    uint32_t uiPad0C;
    uint32_t size;
};

inline ArrayIterator<TESForm*> begin(FormArray& arArray) { return ArrayIterator<TESForm*>(arArray.size == 0 ? 0 : arArray.data); }
inline ArrayIterator<TESForm*> end(FormArray& arArray) { return ArrayIterator<TESForm*>(arArray.size == 0 ? 0 : arArray.data + arArray.size); }

// src: PC_PDB_2019 (TESDataHandler::formArrays)
class TESDataHandler
{
public:
    void* unk00[0x64];
    FormArray kArmorForms;
};

extern void* DAT_1458cf080;

// src: PC_PDB_2019 (IKeywordFormBase, slot 1)
class KeywordFormInterface
{
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// The keyword part of an armor.  src: PC_PDB_2019 (TESObjectARMO, BGSKeywordForm at 0x208)
struct ArmorKeywordView : public TESForm
{
    void* unk20[0x3d];
    void* pKeywordForm;   // BGSKeywordForm
    KeywordFormInterface kKeywords;
};

// The reference's virtual slots past TESForm's.  src: PC_PDB_2019 (TESObjectREFR vtable)
class ReferenceVirtuals : public Actor
{
public:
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
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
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
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
};

// src: PC_PDB_2019 (TESNPC)
struct NPCOutfitView
{
    void* unk00[0x56];
    BGSOutfit* pDefOutfit;
};

inline BGSOutfit* GetDefaultOutfit(NPCOutfitView* apNPC)
{
    if (apNPC)
        return apNPC->pDefOutfit;
    return 0;
}

uint32_t FUN_1403ffea0(const TESObjectREFR* apRef, BGSKeyword* apKeyword, ENUM_FORM_ID aeFormType, bool abUseMerged, BSScrapArray<TESForm*>* apForms);
NPCOutfitView* FUN_140da4320(const Actor* apActor);

// The functor that looks for the frame the actor stands in.  src: PC_PDB_2019 (lambda of GetPowerArmorArmorObject)
struct ArmorFindFunctor
{
    ArmorFindFunctor(Actor& arActor, TESObjectARMO*& arpReturnArmor, bool& arbFoundFrame) : rActor(arActor), rpReturnArmor(arpReturnArmor), rbFoundFrame(arbFoundFrame) {}

    Actor& rActor;
    TESObjectARMO*& rpReturnArmor;
    bool& rbFoundFrame;
};

// The functor that looks for the outfit's frame keyword.  src: PC_PDB_2019 (lambda of GetPowerArmorArmorObject)
struct OutfitKeywordFunctor
{
    BGSOutfit*& rpOutfit;
    bool& rbFoundFrame;
    TESObjectARMO*& rpReturnArmor;
    TESObjectARMO*& rpArmor;
};

BSContainer::ForEachResult FUN_1409d7a00(const BSScrapArray<TESObjectARMO*>* apArray, const ArmorFindFunctor& arFunctor);
void FUN_1409dacf0(const void* apKeywordForm, const OutfitKeywordFunctor& arFunctor);

namespace PowerArmor
{
TESObjectARMO* GetDefaultFrame();
bool QActorInPowerArmor(const Actor& arActor);

// src: PC_PDB_2019 0x1409cb3f0
TESObjectARMO* GetPowerArmorArmorObject(Actor& arForActor, bool abIgnoreInArmor)
{
    TESObjectARMO* preturnArmor = GetDefaultFrame();
    if (!abIgnoreInArmor && QActorInPowerArmor(arForActor))
    {
        BSScrapArray<TESForm*> framesA(1);
        FUN_1403ffea0(&arForActor, FUN_1401e2a30(), static_cast<ENUM_FORM_ID>(0x1d), false, &framesA);
        if (framesA.size > 0)
        {
            TESForm* pframe = framesA[0];
            preturnArmor = pframe && pframe->cFormType == 0x1d ? reinterpret_cast<TESObjectARMO*>(pframe) : 0;
        }
    }
    else
    {
        BSScrapArray<TESObjectARMO*> framesA(5);
        for (TESForm* pform : static_cast<TESDataHandler*>(DAT_1458cf080)->kArmorForms)
        {
            ArmorKeywordView* parmor = static_cast<ArmorKeywordView*>(pform);
            if (parmor && parmor->kKeywords.HasKeyword(FUN_1401e2a30(), 0))
                framesA.push_back(reinterpret_cast<TESObjectARMO*>(parmor));
        }

        bool bfoundFrame = false;
        FUN_1409d7a00(&framesA, ArmorFindFunctor(arForActor, preturnArmor, bfoundFrame));
        if (!bfoundFrame && !static_cast<ReferenceVirtuals&>(arForActor).Get3D())
        {
            BGSOutfit* poutfit = GetDefaultOutfit(FUN_140da4320(&arForActor));
            if (poutfit)
            {
                for (TESObjectARMO* parmor : framesA)
                {
                    OutfitKeywordFunctor kOutfit = { poutfit, bfoundFrame, preturnArmor, parmor };
                    FUN_1409dacf0(&reinterpret_cast<ArmorKeywordView*>(parmor)->pKeywordForm, kOutfit);
                    if (bfoundFrame)
                        break;
                }
            }
        }
    }
    return preturnArmor;
}
}
}   // namespace f4m_1409cb3f0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
