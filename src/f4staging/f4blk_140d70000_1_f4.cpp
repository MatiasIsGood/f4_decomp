// src/f4staging/f4blk_140d70000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d71320
namespace f4m_140d71320 {
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const char* entry;
};

struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    class ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena : public Allocator {
    struct Block {
        T items[BlockSize];
        Block* next;
    };

public:
    struct Iterator {
        T* item;
        Block* block;
        Iterator(T* position, Block* page) : item(position), block(page) {}
        Iterator(const Iterator& other) : item(other.item), block(other.block) {}

        const T& operator*() const { return *item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }
        Iterator& operator++()
        {
            ++item;
            if (item >= block->items + BlockSize) {
                block = block->next;
                if (block)
                    item = block->items;
            }
            return *this;
        }
    };

    BSTObjectArena()
        : firstBlock(0), tailLink(&firstBlock), lastBlock(0), freeBlocks(0), write(0), read(0), size(0)
    {}
    ~BSTObjectArena();

    Iterator begin() const
    {
        return read == write ? end() : Iterator(firstBlock ? read : 0, firstBlock);
    }

    Iterator end() const
    {
        T* item = write;
        if (lastBlock && item >= lastBlock->items + BlockSize && lastBlock->next)
            item = lastBlock->next->items;
        return Iterator(item, 0);
    }

private:
    Block* firstBlock;
    Block** tailLink;
    Block* lastBlock;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned int size;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> IdleRoots;

class AIProcess {
public:
    bool GetSubGraphIdleManagerRoots(bool firstPerson, IdleRoots& roots) const;
};

enum SEX { Male, Female };
class TESNPC {
public:
    SEX GetSex();
};

class TESRace {
public:
    unsigned char raceData[0x348];
    BSFixedString idleRootNames[2];
};

class TESIdleForm {
public:
    unsigned char idleData[0x48];
    BSFixedString rootName;
};

class IDLE_ANIM_ROOT {
public:
    unsigned char rootData[0x40];
    BSFixedString name;
};

class TESIdleManager {
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* name) const;
};

extern "C" TESIdleManager* DAT_1458d0aa0;

class Actor {
public:
    bool CanUseIdle(TESIdleForm* idle) const;

private:
    const TESRace* GetRace() const { return vtable->getRace(this); }
    struct VirtualFunctions {
        void* precedingMethods[145];
        const TESRace* (*getRace)(const Actor*);
    };
    const VirtualFunctions* vtable;
    unsigned char referenceData[0xd8];
    TESNPC* baseNPC;
    unsigned char actorData[0x218];
    AIProcess* process;
};

// src: PC_PDB_2019 0x140d71320
bool Actor::CanUseIdle(TESIdleForm* idle) const
{
    IdleRoots roots;
    const SEX sex = baseNPC->GetSex();
    const IDLE_ANIM_ROOT* raceRoot = DAT_1458d0aa0->GetIdleAnimRoot(GetRace()->idleRootNames[sex].QString());
    if (idle) {
        if (raceRoot && idle->rootName == raceRoot->name)
            return true;
        if (process && process->GetSubGraphIdleManagerRoots(false, roots)) {
            for (const BSFixedString& root : roots) {
                if (root == idle->rootName)
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140d71320

// @f4 0x140d71a60
namespace f4m_140d71a60 {
class BSAnimationGraphManager
{
public:
    virtual void* DeleteThis(unsigned int flags);
    volatile long refCount;     // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pObject(0) {}
    ~BSTSmartPointer() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((_InterlockedDecrement(&p->refCount)) == 0)
                p->DeleteThis(1);
        }
    }
    T* pObject;
};

struct DoesStrafeLambda_140d71a60
{
    bool* pResult;
};

void FUN_140dd4b90(BSAnimationGraphManager* manager, const DoesStrafeLambda_140d71a60& arFunctor);

class IAnimationGraphManagerHolder
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arManager) const;
};

class Actor
{
public:
    bool DoesStrafe();

    char pad00[0x48];
    IAnimationGraphManagerHolder animationGraphHolder;      // 0x48
};

// src: PC_PDB_2019 0x140d71a60
bool Actor::DoesStrafe()
{
    bool bresult = false;
    {
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        DoesStrafeLambda_140d71a60 functor = { &bresult };
        if (animationGraphHolder.GetAnimationGraphManager(spManager))
            FUN_140dd4b90(spManager.pObject, functor);
    }
    return bresult;
}
}   // namespace f4m_140d71a60
