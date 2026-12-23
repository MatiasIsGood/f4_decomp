// src/f4staging/f4blk_140e80000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140e87780
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e87780 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The shared header's own switch: it declares the array base's constructor and destructor and the allocator
// functor's virtual destructor and const members, which the game's code uses.
#define BSTARRAY_SPECIAL_MEMBERS

class ScrapHeap;

// src: PDB 1.10.155 (members, the constructor, QBuffer and Deallocate; the constructor and QBuffer with the bodies of
// the game's own copies 0x140013d30 and 0x140011fd0); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    void* QBuffer() { return pBuffer; }
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor with a reserve size, the
// destructor, Clear and InitialReserve with their parameters); the inline members with their bodies as the template
// defines them, the constructor after its copy 0x140820180
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }
};

// src: PDB 1.10.155 (base, the constructor with a reserve size and its parameter, after its copy 0x1408200a0)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (the enumerator used here)
enum ENUM_FORM_ID
{
    WEAP_ID = 0x2B
};

class NiAVObject;
class EquippedItem;
class EquippedWeapon;

// src: PDB 1.10.155 (member, QDisableWeaponCulling); the flag is bit 16 of the second flag word, as the game's own
// copy 0x1401c8bc0 reads it; a private stand-in until include/ has it
struct RACE_DATA
{
    uint8_t unknown000[0x58];
    unsigned int uiFlags2;
    uint8_t unknown05C[0xA4];
};

class TESRace
{
public:
    bool QDisableWeaponCulling() const { return (Data.uiFlags2 & 0x10000) != 0; }

private:
    uint8_t unknown000[0x180];
    RACE_DATA Data;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (Get3D with the array; the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    bool Get3D(BSScrapArray<NiAVObject*>& ar3DA) const;

private:
    uint8_t unknown020[0xF0];
};

class AIProcess;

// src: PDB 1.10.155 (members); a private stand-in until include/ has it
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x1F0];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x110];
    TESRace* pRace;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor and call operator; the closure's
// name is ours): SetWeaponBonesCulledHelper's lambda; its call operator is the game's 0x140e87890, declared here
struct WeaponBonesCuller
{
    WeaponBonesCuller(BSScrapArray<NiAVObject*>& actor3DA, const Actor& arActor, bool& abCullStateToSet, bool& breturnVal)
        : actor3DA(actor3DA), arActor(arActor), abCullStateToSet(abCullStateToSet), breturnVal(breturnVal)
    {
    }

    BSContainer::ForEachResult operator()(const EquippedWeapon& arEquippedWeapon) const;

    BSScrapArray<NiAVObject*>& actor3DA;
    const Actor& arActor;
    bool& abCullStateToSet;
    bool& breturnVal;
};

// src: f4decomp shared symbol map (the name: the map's placeholder for the unnamed lambda type of
// AIProcess::ForEachEquippedWeapon, of which it gives this instance's ForEachEquippedItem); PDB 1.10.155 (the closure's
// member, its constructor and call operator): the lambda ForEachEquippedWeapon wraps the given functor in, for the
// equipped items of the weapon form type
struct EquippedItemFormTypeFilter_140e8a9d0
{
    EquippedItemFormTypeFilter_140e8a9d0(const WeaponBonesCuller& arFunctor) : arFunctor(arFunctor) {}

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const;

    const WeaponBonesCuller& arFunctor;
};

// src: PDB 1.10.155 (the member templates ForEachEquippedItem and ForEachEquippedWeapon with their parameters);
// ForEachEquippedWeapon with the template's body, its lambda written out as the closure above (this instance's, the
// only one this unit makes); a private stand-in until include/ has it
class AIProcess
{
public:
    template <class Filter>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const Filter& arFunctor) const;

    template <class WeaponFunctor>
    BSContainer::ForEachResult ForEachEquippedWeapon(const WeaponFunctor& arFunctor) const
    {
        return ForEachEquippedItem(WEAP_ID, EquippedItemFormTypeFilter_140e8a9d0(arFunctor));
    }
};

// `anonymous namespace'::SetWeaponBonesCulledHelper (src: PC_PDB_2019 0x140e87780, function and parameter names; PDB
// 1.10.155, local names), under its placeholder because the anonymous namespace's name cannot be bound. Culls or
// shows the bones of the actor's equipped weapons in all of its 3D; true when any bone changed.
bool FUN_140e87780(const Actor& arActor, bool abCullStateToSet)
{
    bool breturnVal = false;
    if (!arActor.pRace->QDisableWeaponCulling())
    {
        BSScrapArray<NiAVObject*> actor3DA(2);
        arActor.Get3D(actor3DA);
        if (actor3DA.size != 0)
            arActor.pCurrentProcess->ForEachEquippedWeapon(
                WeaponBonesCuller(actor3DA, arActor, abCullStateToSet, breturnVal));
    }
    return breturnVal;
}
}   // namespace f4m_140e87780
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
