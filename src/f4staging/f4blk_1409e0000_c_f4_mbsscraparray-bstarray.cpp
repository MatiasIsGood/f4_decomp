// src/f4staging/f4blk_1409e0000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x1409ecab0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409ecab0 {
// src: PC_PDB_2019 0x1409ecab0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiAVObject;
class BGSObjectInstanceExtra;
namespace BGSMod { namespace Attachment { class Mod; } }

template <class T1, class T2> struct BSTTuple { T1 first; T2 second; };
typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIndex;

namespace BSCRC32
{
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aData, unsigned int auiSeed);
}

class TESObjectREFR : public TESForm
{
public:
    virtual void Unk_04a(); virtual void Unk_04b(); virtual void Unk_04c(); virtual void Unk_04d();
    virtual void Unk_04e(); virtual void Unk_04f(); virtual void Unk_050(); virtual void Unk_051();
    virtual void Unk_052(); virtual void Unk_053(); virtual void Unk_054(); virtual void Unk_055();
    virtual void Unk_056(); virtual void Unk_057(); virtual void Unk_058(); virtual void Unk_059();
    virtual void Unk_05a(); virtual void Unk_05b(); virtual void Unk_05c(); virtual void Unk_05d();
    virtual void Unk_05e(); virtual void Unk_05f(); virtual void Unk_060(); virtual void Unk_061();
    virtual void Unk_062(); virtual void Unk_063(); virtual void Unk_064(); virtual void Unk_065();
    virtual void Unk_066(); virtual void Unk_067(); virtual void Unk_068(); virtual void Unk_069();
    virtual void Unk_06a(); virtual void Unk_06b(); virtual void Unk_06c(); virtual void Unk_06d();
    virtual void Unk_06e(); virtual void Unk_06f(); virtual void Unk_070(); virtual void Unk_071();
    virtual void Unk_072(); virtual void Unk_073(); virtual void Unk_074(); virtual void Unk_075();
    virtual void Unk_076(); virtual void Unk_077(); virtual void Unk_078(); virtual void Unk_079();
    virtual void Unk_07a(); virtual void Unk_07b(); virtual void Unk_07c(); virtual void Unk_07d();
    virtual void Unk_07e(); virtual void Unk_07f(); virtual void Unk_080(); virtual void Unk_081();
    virtual void Unk_082(); virtual void Unk_083(); virtual void Unk_084(); virtual void Unk_085();
    virtual void Unk_086(); virtual void Unk_087(); virtual void Unk_088(); virtual void Unk_089();
    virtual void Unk_08a(); virtual void Unk_08b();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)  src: PC_PDB_2019 0x140405e50
};

template <class T> class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BGSObjectInstanceExtra
{
public:
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char acIndex);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return GetData()[index]; }
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>&, bool);

template <class T, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& array, const Value& value)
{
    uint32_t index = UINT32_MAX;
    for (uint32_t i = 0; i < array.QSize() && index == UINT32_MAX; ++i) {
        if (array[i] == value)
            index = i;
    }
    return index;
}

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        this->InitialReserve(kFunctor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    class iterator
    {
    public:
        iterator(T* ap) : p(ap) {}
        iterator(const iterator& a) : p(a.p) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& a) const { return p != a.p; }
        T* p;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

class BGSKeyword;

namespace BuildABot
{
class ModTreeNode
{
public:
    void SetSelectedMod(const BGSMod::Attachment::Mod* mod)
    {
        uint32_t index = Find(AvailableModA, mod);
        if (index != UINT32_MAX && index != SelectedModIdx) {
            SelectedModIdx = index;
            ClearArray(ChildrenA, true);
            if (AvailableModA[SelectedModIdx])
                RebuildChildArray();
        }
    }
    void RebuildChildArray();

    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    ModTreeNode* pParent;
    const BGSKeyword* pKeyword;
    unsigned int SelectedModIdx;
};

ModTreeNode* FindModTreeNode(ModTreeNode& arRoot, const BGSMod::Attachment::Mod* apMod, unsigned char acIndex);
void CollectModsUnderNode(const ModTreeNode& arNode, BSScrapArray<ModAndIndex>& arMods);
void DetachMod3d(NiAVObject* apObject, BGSObjectInstanceExtra* apExtra, const ModAndIndex& arModAndIdx);
}

struct BSTSetEntry
{
    const BGSMod::Attachment::Mod* key;
    BSTSetEntry* pNext;
};

// BSTSet<const BGSMod::Attachment::Mod*>  src: reasoned
class ModSet
{
public:
    unsigned int Hash(const BGSMod::Attachment::Mod* const& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey, 0);
        return uiHash;
    }

    BSTSetEntry* GetAtImpl(BSTSetEntry* apTable, unsigned int auiHash, const BGSMod::Attachment::Mod* const& akKey) const
    {
        if (apTable) {
            BSTSetEntry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey)
                        return pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEOL);
            }
        }
        return 0;
    }

    bool Contains(const BGSMod::Attachment::Mod* const& akKey) const
    {
        return GetAtImpl(pTable, Hash(akKey), akKey) != 0;
    }

    unsigned __int64 uiUnknown00;    // meaning unknown
    unsigned int uiUnknown08;        // meaning unknown
    unsigned int uiSize;             // 0x0c
    unsigned int uiFree;             // 0x10
    unsigned int uiLastFree;         // 0x14
    BSTSetEntry* pEOL;               // 0x18
    unsigned __int64 uiAllocator;    // 0x20
    BSTSetEntry* pTable;             // 0x28
};

extern ModSet DAT_143759a90;
extern BuildABot::ModTreeNode* DAT_145a5f8a8;

struct lambda_7de3b4a761200dacb87051375312a49a
{
    int operator()(const ModAndIndex& arModAndIdx) const;
    NiPointer<TESObjectREFR>& sprobot;
    BGSObjectInstanceExtra*& pobjectInstanceExtra;
};

int lambda_7de3b4a761200dacb87051375312a49a::operator()(const ModAndIndex& arModAndIdx) const
{
    if (DAT_143759a90.Contains(arModAndIdx.first)) {
        BuildABot::ModTreeNode* pnode = BuildABot::FindModTreeNode(*DAT_145a5f8a8, arModAndIdx.first, arModAndIdx.second);
        if (pnode) {
            BSScrapArray<ModAndIndex> modAndIdxForRemovalA(0x14);
            BuildABot::CollectModsUnderNode(*pnode, modAndIdxForRemovalA);
            for (auto& rModAndIdx : modAndIdxForRemovalA) {
                BuildABot::DetachMod3d(sprobot->Get3D(), pobjectInstanceExtra, rModAndIdx);
                if (rModAndIdx.first)
                    pobjectInstanceExtra->RemoveMod(rModAndIdx.first, rModAndIdx.second);
            }
            pnode->SetSelectedMod(0);
        }
    }
    return 1;
}
}   // namespace f4m_1409ecab0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
