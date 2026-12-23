// src/f4staging/f4blk_140d40000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140d451c0
namespace f4m_140d451c0 {
struct BGSFootstepEvent;
struct BGSCombatImpactEvent;
struct BGSCollisionSoundEvent;
template<class Event> class BSTEventSink { public: BSTEventSink() {} virtual ~BSTEventSink(); };
class BGSImpactManager;
extern BGSImpactManager* DAT_1459da120;
struct ImpactSingletonStorage { unsigned char storage; };
class ImpactSingletonBase : public ImpactSingletonStorage {};
class ImpactManagerSingleton : public ImpactSingletonBase
{
public:
    ImpactManagerSingleton();
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { FUN_141b10fd0(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { FUN_141b10d00(this); } };
struct ImpactDebugArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock { ConstructedSpinLock() {owningThread=0;lockCount=0;} };
class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>, public BSTEventSink<BGSCombatImpactEvent>, public BSTEventSink<BGSCollisionSoundEvent>, public ImpactManagerSingleton
{
    struct CollisionSoundHistoryItem;
    struct CollisionHistory { CollisionSoundHistoryItem* head; CollisionHistory() : head(0) {} };
    struct ImpactDebugDataManager
    {
        ImpactDebugArray DebugData;
        ConstructedSpinLock DebugDataLock;
        unsigned int uiTrackerIndex;
        int eCurrentLogLevel;
        bool bDebugEnabled, bDataChanged;
        ImpactDebugDataManager() : DebugDataLock(ConstructedSpinLock()), uiTrackerIndex(0), eCurrentLogLevel(1), bDebugEnabled(false), bDataChanged(false) {}
    };
    CollisionHistory CollisionSoundHistory;
    ImpactDebugDataManager DebugManager;
public:
    BGSImpactManager();
    virtual ~BGSImpactManager();
};
inline ImpactManagerSingleton::ImpactManagerSingleton() { DAT_1459da120 = static_cast<BGSImpactManager*>(this); }
// src: PC_PDB_2019 0x140d451c0
BGSImpactManager::BGSImpactManager() {}


}   // namespace f4m_140d451c0
