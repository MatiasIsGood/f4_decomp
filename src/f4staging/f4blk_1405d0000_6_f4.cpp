// src/f4staging/f4blk_1405d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405d67d0
namespace f4m_1405d67d0 {
class BGSQuestObjective;
class TESQuestStage {
public:
    char pad[0x1a];
    unsigned char cFlags;
};

class BGSInstancedQuestObjective {
public:
    BGSInstancedQuestObjective(BGSQuestObjective* apObjective, unsigned int auiInstanceID);
    bool operator==(const BGSInstancedQuestObjective& arOtherObj) const;
    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
};

class IterBase {
public:
    ~IterBase() {}
};

template <class T>
struct BSTIter : IterBase {
    T* ptr;
    BSTIter(T* p) : ptr(p) {}
    T& operator*() const { return *ptr; }
    BSTIter& operator++() { ++ptr; return *this; }
    bool operator!=(const BSTIter& o) const { return ptr != o.ptr; }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline BSTIter<T> begin() { if (!size) return BSTIter<T>(0); return BSTIter<T>(static_cast<T*>(data)); }
    __forceinline BSTIter<T> end() { if (!size) return BSTIter<T>(0); return BSTIter<T>(static_cast<T*>(data) + size); }
    __forceinline int Find(const T& arItem) const {
        int index = -1;
        unsigned int uiSize = size;
        for (unsigned int i = 0; i < uiSize && index == -1; ++i)
            if (static_cast<T*>(data)[i] == arItem)
                index = i;
        return index;
    }
};

class PlayerCharacter {
public:
    char pad[0x7d8];
    BSTArray<BGSInstancedQuestObjective> objectives;
};
extern PlayerCharacter* DAT_145aa4388;

struct QUEST_DATA {
    float fQuestDelayTime;
    unsigned short sFlags;
    char cPriority;
    char cType;
};

class TESQuest {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void AddChange(unsigned int auiChangeFlags);

    bool GetKeepInstance() const { return (data.sFlags >> 13) & 1; }
    void SetKeepInstance() {
        if (!GetKeepInstance()) {
            data.sFlags |= 0x2000;
            AddChange(2);
        }
    }
    void CalcKeepInstance();

    char pad08[0x50 - 8];
    unsigned int uiCurrentInstanceID;
    char pad54[0xf0 - 0x54];
    QUEST_DATA data;
    char padf8[0x100 - 0xf8];
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
};

// src: PC_PDB_2019 0x1405d67d0
void TESQuest::CalcKeepInstance()
{
    if (GetKeepInstance())
        return;
    bool bKeep = false;
    for (BSTIter<BGSQuestObjective*> it = m_listObjectives.begin(); it != m_listObjectives.end() && !bKeep; ++it) {
        BGSInstancedQuestObjective objInst(*it, uiCurrentInstanceID);
        bKeep = DAT_145aa4388->objectives.Find(objInst) != -1;
    }
    if (!bKeep) {
        for (BSTIter<TESQuestStage*> it = m_listStages.begin(); it != m_listStages.end() && !bKeep; ++it)
            bKeep = ((*it)->cFlags & 8) && ((*it)->cFlags & 1);
    }
    if (bKeep)
        SetKeepInstance();
}
}   // namespace f4m_1405d67d0

// @f4 0x1405d6dc0
namespace f4m_1405d6dc0 {
struct ItemForm
{
    uint8_t unk00[0x15];
    uint8_t kind;  // 15
};

struct ItemEntry
{
    uint8_t unk00[0x18];
    uint16_t id;  // 18

    ItemForm* FUN_1405f8f10(uint8_t kind);
};

struct ItemEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        ItemEntry** ptr;

        iterator(ItemEntry** p) : ptr(p) {}
        ~iterator() {}
        ItemEntry*& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<ItemEntry**>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<ItemEntry**>(data) + size); }
};

struct ItemOwner
{
    uint8_t unk00[0x100];
    ItemEntryArray entries;  // 100

    uint16_t FUN_1405d6dc0(ItemForm* form);
};

// Returns the id of the first entry that resolves to the form, or 0.
uint16_t ItemOwner::FUN_1405d6dc0(ItemForm* form)
{
    bool found = false;
    uint16_t result = 0;
    for (ItemEntryArray::iterator it = entries.begin(); it != entries.end() && !found; ++it)
    {
        if (*it && form == (*it)->FUN_1405f8f10(form->kind))
        {
            found = true;
            result = (*it)->id;
        }
    }
    return result;
}
}   // namespace f4m_1405d6dc0
