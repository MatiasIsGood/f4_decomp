// src/f4staging/f4blk_140580000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x14058d540
namespace f4m_14058d540 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T>
class BSTArrayConstIterator {
    const T* current;
public:
    explicit BSTArrayConstIterator(const T* p) : current(p) {}
    bool operator==(const BSTArrayConstIterator& rhs) const { return current == rhs.current; }
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
    const T& operator*() const { return *current; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> Iterator;
    Iterator begin() const {
        if (!size) return Iterator(0);
        return Iterator(static_cast<const T*>(data));
    }
    Iterator end() const {
        if (!size) return Iterator(0);
        return Iterator(static_cast<const T*>(data) + size);
    }
};

extern bool DAT_1459da8b0;   // bRandomscenerunning
extern float DAT_1459da8b4;  // fAnotherRandomSceneTimer

class CombatFormulas {
public:
    static float GetRandomBetween(float minimum, float maximum);
};

class BGSScene {
    unsigned char baseClasses[40];
    unsigned int m_uFlags;
    unsigned char beforeActors[28];
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;
    unsigned char beforeTemplate[80];
    BGSScene* pTemplateScene;

public:
    class CanActorsRunSceneFunctor {
    public:
        BGSScene* pScene;
        bool bCanRun, bInHigh, bEndInterrupt;

        CanActorsRunSceneFunctor() : bCanRun(true), bInHigh(false), bEndInterrupt(false) {}
        BSContainer::ForEachResult operator()(unsigned int actorID);
    };

    const BSTArray<unsigned int, BSTArrayHeapAllocator>& GetActors() const {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }
    void SetSceneRandomDialoguePack();
    bool HasSceneFlag(unsigned int bit) const { return ((m_uFlags >> bit) & 1) != 0; }
    bool CanActorsRunScene();
};

// src: PC_PDB_2019 0x14058d540
bool BGSScene::CanActorsRunScene() {
    bool canRun = true;
    CanActorsRunSceneFunctor func;
    func.pScene = this;
    SetSceneRandomDialoguePack();

    const auto& actors = GetActors();
    auto actor = actors.begin();
    const auto last = actors.end();
    // Q14: Take the result separately on early termination and on exhaustion.
    while (actor != last) {
        if (func(*actor) != BSContainer::Continue) {
            canRun = func.bCanRun;
            break;
        }
        if (++actor == last) {
            canRun = func.bCanRun;
            break;
        }
    }

    if (HasSceneFlag(5)) {
        if (DAT_1459da8b0 || DAT_1459da8b4 > 0.0f) {
            canRun = false;
        } else {
            DAT_1459da8b0 = true;
            DAT_1459da8b4 = CombatFormulas::GetRandomBetween(5.0f, 10.0f);
        }
    }
    return canRun;
}
}   // namespace f4m_14058d540

// @f4 0x14058d740
namespace f4m_14058d740 {
uint64_t FUN_140592830(uint64_t, uint64_t);

uint64_t FUN_14058d740(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = arg1;
    const uint64_t callResult1 = FUN_140592830((arg1 + 0x90), reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_14058d740

// @f4 0x14058d770
namespace f4m_14058d770 {
struct Owner_14058d770;

struct Accumulator_14058d770
{
    Owner_14058d770* owner;
    float first;
    float second;
};

int FUN_1405915f0(Accumulator_14058d770* acc, void* item);

struct Owner_14058d770
{
    char pad00[0x90];
    void** data;            // 0x90
    char pad98[0xa0 - 0x98];
    uint32_t size;          // 0xa0

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }

    float FUN_14058d770(float* out);
};

float Owner_14058d770::FUN_14058d770(float* out)
{
    Accumulator_14058d770 acc;
    acc.owner = this;
    acc.first = 0.0f;
    void** it = begin();
    void** last = end();
    for (; it != last; ++it)
    {
        if (FUN_1405915f0(&acc, *it) != 1)
            break;
    }
    *out = acc.second;
    return acc.first;
}
}   // namespace f4m_14058d770

// @f4 0x14058d820
namespace f4m_14058d820 {
struct Quest;
struct QuestAlias;
struct WorldReference;

struct QuestAliasArray
{
    QuestAlias** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    QuestAlias** IteratorAt(uint32_t index) const
    {
        QuestAlias** result = 0;
        if (count)
            result = entries + index;
        return result;
    }

    QuestAlias** Begin() const { return IteratorAt(0); }
    QuestAlias** End() const { return IteratorAt(count); }
};

struct ReferenceAliasVisitor
{
    Quest* quest;
    WorldReference* reference;

    uint32_t FUN_1405916f0(QuestAlias* alias);
};

struct Quest
{
    QuestAliasArray& Aliases()
    {
        const size_t aliasArrayOffset = 0x90;
        return *reinterpret_cast<QuestAliasArray*>(reinterpret_cast<char*>(this) + aliasArrayOffset);
    }

    void FUN_14058d820(WorldReference* reference);
};

void Quest::FUN_14058d820(WorldReference* reference)
{
    ReferenceAliasVisitor visitor = { this, reference };
    QuestAlias** entry = Aliases().Begin();
    QuestAlias** end = Aliases().End();
    for (; entry != end; ++entry)
    {
        if (visitor.FUN_1405916f0(*entry) != 1)
            break;
    }
}
}   // namespace f4m_14058d820

// @f4 0x14058d890
namespace f4m_14058d890 {
extern "C" int32_t FUN_14058f5e0(void* self, void* pData);
extern "C" int32_t FUN_14058c6c0(void* self, int32_t iIndex, uint32_t uiFlags);
extern "C" void    FUN_14058d8f0(void* self, int32_t iIndex, bool bFlag, uint32_t uiFlags);

// Maps the data block into the object's storage and stamps the entry with the
// caller's flags.  src: reasoned name
void FUN_14058d890(void* self, void* pData, uint32_t uiFlags, bool bFlag)
{
    if (pData == 0)
        return;

    int32_t iIndex = FUN_14058f5e0(self, pData);
    if (iIndex == -1)
        return;

    int32_t iSlot = FUN_14058c6c0(self, iIndex, uiFlags);
    FUN_14058d8f0(self, iSlot, bFlag, uiFlags);
}
}   // namespace f4m_14058d890
