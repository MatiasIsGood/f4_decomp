// src/f4staging/f4blk_1409e0000_d_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"

// @f4 0x1409ed490
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409ed490 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(uint32_t count) { InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), count, sizeof(T)); }
    ~BSTArray() { Clear(true); }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
    uint32_t QSize() const { return size; }
    uint32_t Find(const T& item) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
            if ((*this)[i] == item)
                index = i;
        }
        return index;
    }
    void Clear(bool freeBuffer)
    {
        if (this->data) {
            if (freeBuffer)
                this->Deallocate();
            size = 0;
        }
    }
    void Remove(uint32_t index)
    {
        if (size == 1) {
            Clear(false);
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& other) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    BSScrapArray(uint32_t count) : BSTArray<T, BSScrapArrayAllocator>(count) {}
};

class BGSKeyword {
public:
    enum KeywordType {
        KEYWORD_ATTACH_POINT = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, uint16_t index);
};

class BGSTypedKeywordValueArray {
public:
    uint32_t QSize() const { return size; }
    uint16_t operator[](uint32_t index) const { return values[index]; }

    uint16_t* values;
    uint32_t size;
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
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
    BGSTypedKeywordValueArray attachParents;
};
}
}

class BGSObjectInstanceExtra {
public:
    void AddMod(const BGSMod::Attachment::Mod& mod, unsigned char attachIndex, unsigned char rank, bool update);
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& items, bool freeBuffer);

namespace BuildABot {
class ModTreeNode {
    ModTreeNode* AddChild(const BGSKeyword& keyword, unsigned char index, bool unk);

public:
    __forceinline void SelectMod(uint32_t index)
    {
        modIndex = index;
        ClearArray(children, true);
        const BGSMod::Attachment::Mod*& selected = mods[modIndex];
        if (selected) {
            if (parent && parent->attachIndex)
                attachIndex = parent->attachIndex;
            const BGSMod::Attachment::Mod* mod = selected;
            if (mod) {
                for (uint32_t i = 0; i < mod->attachParents.QSize(); ++i) {
                    BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KEYWORD_ATTACH_POINT, mod->attachParents[i]);
                    if (keyword)
                        AddChild(*keyword, attachIndex, true);
                }
            }
        }
    }
    uint64_t unk00;
    BSTArray<ModTreeNode*, BSTArrayHeapAllocator> children;
    BSTArray<const BGSMod::Attachment::Mod*, BSTArrayHeapAllocator> mods;
    ModTreeNode* parent;
    uint64_t unk40;
    uint32_t modIndex;
    unsigned char attachIndex;
};

void AttemptRemovedModsAttach(BGSObjectInstanceExtra* apObjectInstanceExtra);

// @f4-second-body 0x1409e9350
inline ModTreeNode* FindModTreeNode(ModTreeNode& node, const BGSMod::Attachment::Mod* mod, unsigned char attachIndex)
{
    ModTreeNode* found = 0;
    if (node.attachIndex == attachIndex && node.mods.Find(mod) != 0xffffffff)
        return &node;
    for (uint32_t i = 0; i < node.children.QSize() && !found; ++i) {
        if (node.children[i])
            found = FindModTreeNode(*node.children[i], mod, attachIndex);
    }
    return found;
}
}

typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIndex;

extern BuildABot::ModTreeNode* DAT_145a5f8b0;
extern BSTArray<ModAndIndex, BSTArrayHeapAllocator> DAT_145a5f9d0;

// src: PC_PDB_2019 0x1409ed490
void BuildABot::AttemptRemovedModsAttach(BGSObjectInstanceExtra* apObjectInstanceExtra)
{
    if (DAT_145a5f8b0) {
        BSScrapArray<ModAndIndex> tempModAndIdxForRemovalA(DAT_145a5f9d0.QSize());
        DAT_145a5f9d0.CopyTo(tempModAndIdxForRemovalA);

        bool attached;
        do {
            attached = false;
            for (uint32_t i = 0; i < tempModAndIdxForRemovalA.QSize() && !attached; ++i) {
                ModTreeNode* root = DAT_145a5f8b0;
                const BGSMod::Attachment::Mod* mod = tempModAndIdxForRemovalA[i].first;
                ModTreeNode* node = FindModTreeNode(*root, mod, tempModAndIdxForRemovalA[i].second);
                if (node && root != node) {
                    attached = true;
                    uint32_t index = node->mods.Find(mod);
                    if (index != 0xffffffff && index != node->modIndex)
                        node->SelectMod(index);
                    if (apObjectInstanceExtra)
                        apObjectInstanceExtra->AddMod(*tempModAndIdxForRemovalA[i].first, tempModAndIdxForRemovalA[i].second, 1, true);
                    tempModAndIdxForRemovalA.Remove(i);
                }
            }
        } while (attached);
    }
}
}   // namespace f4m_1409ed490
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
