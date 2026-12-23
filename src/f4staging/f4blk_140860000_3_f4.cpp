// src/f4staging/f4blk_140860000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140863280
namespace f4m_140863280 {
void FUN_141b10fc0(BSTArrayBase* base);

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { FUN_141b10fc0(this); }
};

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    unsigned int capacity;
};

template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        T* pData = static_cast<T*>(allocator.data);
        if (pData)
        {
            unsigned int uiCount = base.size;
            for (unsigned int i = 0; i < uiCount; ++i)
                pData[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

class ActionInput
{
public:
    virtual ~ActionInput();

    char inputState[0x20];
};

class BGSActionData : public ActionInput
{
public:
    virtual ~BGSActionData() {}

    BSFixedString AnimationEvent;
    BSFixedString TargetAnimationEvent;
    char actionState[0x28];
};

class __declspec(novtable) TESActionData : public BGSActionData
{
public:
    virtual ~TESActionData() {}
};

namespace AnimationSystemUtils {

struct UtilsClipData
{
    ~UtilsClipData();

    char clipState[0x20];
};

}

class CombatAnimation
{
public:
    enum STATE
    {
        STATE_NONE
    };

    ~CombatAnimation();

    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
};

// src: PC_PDB_2019 0x140863280
CombatAnimation::~CombatAnimation()
{
}
}   // namespace f4m_140863280
