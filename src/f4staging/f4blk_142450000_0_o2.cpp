// src/f4staging/f4blk_142450000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142450310
namespace f4m_142450310 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14233fa50(void*);

void FUN_142450310(Object* apArg1)
{
    FUN_14233fa50(&apArg1->m98);
}
}   // namespace f4m_142450310

// @f4 0x142450320
namespace f4m_142450320 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};

void FUN_14233fa50(void*);

void FUN_142450320(Object* apArg1)
{
    FUN_14233fa50(&apArg1->ma0);
}
}   // namespace f4m_142450320

// @f4 0x142450330
namespace f4m_142450330 {
// src: PC_PDB_2019 0x142450330 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            class Entry;
            struct SnapshotPage;

            // src: PDB 1.10.155 (slots, layout)
            class EntryData
            {
            public:
                virtual ~EntryData();
                virtual void unknownVirtual008();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();

                uint8_t unknown008[0x8];
            };

            // src: PDB 1.10.155 (layout, GetDisplayDataBase)
            class Entry
            {
            public:
                inline const EntryData* GetDisplayDataBase() const;

                uint8_t unknown000[0x38];
            };

            // src: PDB 1.10.155 (base, members, GetCleanData)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                // the lowest bit of an item marks it destroyed
                EntryData* GetCleanData(unsigned int index) { return (EntryData*)((unsigned __int64)pData[index] & ~(unsigned __int64)1); }

                uint8_t unknown010[0x8];
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                uint8_t unknown010[0x10];
                SnapshotPage* pSnapshotPage;
                SnapshotPage* pDisplaySnapshotPage;
                SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, member)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetDisplayData)
            class EntryRef
            {
            public:
                // entry pages are 4 KB aligned: the page is the entry's address rounded down
                EntryRef(const Entry* pentry)
                {
                    pPage = (EntryPage*)((unsigned __int64)pentry & ~(unsigned __int64)(0x1000 - 1));
                    Index = unsigned(pentry - &pPage->Entries[0]);
                }

                EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }

            private:
                EntryPage* pPage;
                unsigned int Index;
            };

            const EntryData* Entry::GetDisplayDataBase() const { return EntryRef(this).GetDisplayData(); }
        }

        class State;
        class TreeCacheNode;
        class TreeCacheRoot;

        // src: PDB 1.10.155 (enum)
        enum StateType
        {
        };

        // src: PDB 1.10.155 (members)
        class StateData
        {
        public:
            union
            {
                unsigned __int64 ArraySize;
                uint8_t unknown000[0x8];
            };
            uint8_t unknown008[0x8];
        };

        // src: PDB 1.10.155 (base, IsEmpty, GetState)
        class StateBag : private StateData
        {
        public:
            bool IsEmpty() const { return ArraySize == 0; }
            const State* GetState(StateType state) const;
        };

        // src: PDB 1.10.155 (base, member, layout, GetDisplayData)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            class NodeData : public ContextImpl::EntryData
            {
            public:
                uint8_t unknown010[0x30];
                StateBag States;
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
        };

        // src: PDB 1.10.155 (slots, member)
        class CacheEffect
        {
        public:
            virtual ~CacheEffect();
            virtual StateType GetType() const = 0;
            virtual TreeCacheNode* unknown010() const = 0;
            virtual bool Update(const State* state) = 0;

            CacheEffect* pNext;
        };

        // src: PDB 1.10.155 (members)
        struct ChainOrderRecord
        {
            StateType Type;
            unsigned int ChangeFlag;
            CacheEffect* (*Factory)(TreeCacheNode* node, const State* state, CacheEffect* next);
        };

        // the effect kinds in the order they apply, each with its change flag and factory
        extern ChainOrderRecord DAT_1438a2f60[6];

        // src: PDB 1.10.155 (members)
        class TreeCacheNode
        {
        public:
            virtual ~TreeCacheNode();

            uint8_t unknown008[0x10];
            TreeCacheRoot* pRoot;
            TreeNode* pNode;
        };

        // src: PDB 1.10.155 (member, UpdateEffects)
        class CacheEffectChain
        {
        public:
            bool UpdateEffects(TreeCacheNode* node, unsigned int changeFlags);

            CacheEffect* pEffect;
        };

        bool CacheEffectChain::UpdateEffects(TreeCacheNode* node, unsigned int changeFlags)
        {
            bool parentChanged = false;

            if (!node->pNode)
            {
                return false;
            }
            const StateBag& states = node->pNode->GetDisplayData()->States;

            // walk the effects in table order: update, remove or create each kind
            CacheEffect** link = &pEffect;
            CacheEffect* effect = pEffect;

            if (!effect && states.IsEmpty())
            {
                return false;
            }

            for (unsigned __int64 i = 0; i < sizeof(DAT_1438a2f60) / sizeof(DAT_1438a2f60[0]); i++)
            {
                ChainOrderRecord& record = DAT_1438a2f60[i];

                if (effect && effect->GetType() == record.Type)
                {
                    CacheEffect* next = effect->pNext;

                    if (changeFlags & record.ChangeFlag)
                    {
                        const State* state = states.GetState(record.Type);
                        if (!state)
                        {
                            // its state is gone: the effect goes
                            delete effect;
                            *link = next;
                            parentChanged = true;
                            effect = next;
                            continue;
                        }

                        parentChanged |= effect->Update(state);
                    }
                    link = &effect->pNext;
                    effect = next;
                }
                else if (changeFlags & record.ChangeFlag)
                {
                    // no effect of this kind yet: one is made if the state is there
                    const State* state = states.GetState(record.Type);
                    if (state)
                    {
                        CacheEffect* created = record.Factory(node, state, effect);
                        if (created)
                        {
                            *link = created;
                            link = &created->pNext;
                        }
                    }
                }
            }

            return parentChanged;
        }
    }
}
}   // namespace f4m_142450330

// @f4 0x1424504c0
namespace f4m_1424504c0 {
extern "C" void FUN_14233faf0(void* param_rcx);

bool FUN_1424504c0(void* param_rcx)
{
    FUN_14233faf0((uint8_t*)param_rcx + 0x98);
    return true;
}
}   // namespace f4m_1424504c0

// @f4 0x142450ae0
namespace f4m_142450ae0 {
struct Sub_142450ae0 {
    char data[8];
};

struct Obj_142450ae0 {
    char pad[0xd8];
    int value;
    char pad2[4];
    Sub_142450ae0 sub;
};

void FUN_14233faf0(Sub_142450ae0* sub, void* arg);

bool FUN_142450ae0(Obj_142450ae0* self, int expected, void* arg)
{
    FUN_14233faf0(&self->sub, arg);
    return expected != self->value;
}
}   // namespace f4m_142450ae0

// @f4 0x142450b20
namespace f4m_142450b20 {
struct Pair_142450b20
{
    void* first;
    void* second;
};

struct VTable_142450b20
{
    void* unk00;
    void (*unk08)(void*, void*);
    void (*unk10)(void*, void*);
};

struct Source_142450b20
{
    uint64_t unk00;
    Pair_142450b20* pair;
};

struct Owner_142450b20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Pair_142450b20 stored;
};

Pair_142450b20* FUN_142398700(void* buffer, uint32_t code, void* value);

void FUN_142450b20(Owner_142450b20* owner, Source_142450b20* source)
{
    void* buffer[2];
    Pair_142450b20* pair = FUN_142398700(buffer, 14, source->pair);

    VTable_142450b20* sourceVtable = *(VTable_142450b20**)pair->first;
    void* sourceArg = pair->second;
    sourceVtable->unk08(pair->first, sourceArg);

    VTable_142450b20* ownerVtable = *(VTable_142450b20**)owner->stored.first;
    ownerVtable->unk10(owner->stored.first, owner->stored.second);

    owner->stored.first = pair->first;
    owner->stored.second = pair->second;

    VTable_142450b20* finalVtable = *(VTable_142450b20**)buffer[0];
    finalVtable->unk10(buffer[0], buffer[1]);
}
}   // namespace f4m_142450b20

// @f4 0x142450b90
namespace f4m_142450b90 {
class ChainNode {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Visit(void* first, void* second);

    ChainNode* next;
};

// Visits the chain from its far end back to node.
void FUN_142450b90(void* visitor, ChainNode* node, void* first, void* second) {
    if (node->next) {
        FUN_142450b90(visitor, node->next, first, second);
    }
    node->Visit(first, second);
}
}   // namespace f4m_142450b90
