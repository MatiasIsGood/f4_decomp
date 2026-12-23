// src/f4staging/f4blk_140810000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"

// @f4 0x140810000
namespace f4m_140810000 {
// addr: 0x140810000
// src: reasoned from disassembly, names from PC_PDB_2019 0x140810000
// BGSSynchronizedAnimationInstance::IsActorFlaggedforEarlyExit(arActor)

class TESObjectREFR_140810000;

struct ActorHandle_140810000 {
    uint32_t handle;
};

ActorHandle_140810000* FUN_140411410(TESObjectREFR_140810000* ref, ActorHandle_140810000* out);

// One synchronized actor record.
struct SyncActor_140810000 {
    char pad0[0x108];
    ActorHandle_140810000 actorHandle;
    char pad10c[0x144 - 0x10c];
    bool earlyExit;
    char pad145[0x150 - 0x145];
};

struct BGSSynchronizedAnimationInstance_140810000 {
    char pad0[0x10];
    SyncActor_140810000* actorsData;
    uint32_t actorsCapacity;
    char pad1c[4];
    uint32_t actorsSize;
};

// Finds the record of arActor and returns its early-exit flag; false if absent.
bool FUN_140810000(BGSSynchronizedAnimationInstance_140810000* self, TESObjectREFR_140810000* arActor)
{
    SyncActor_140810000* last = 0;
    SyncActor_140810000* it = 0;
    uint32_t count = self->actorsSize;
    if (count) {
        it = self->actorsData;
        last = it + count;
    }
    bool result = false;
    for (; it != last; ++it) {
        ActorHandle_140810000 handle;
        if (FUN_140411410(arActor, &handle)->handle == it->actorHandle.handle) {
            result = it->earlyExit;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140810000

// @f4 0x140810200
namespace f4m_140810200 {
struct BSReadWriteLock_140810200
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140810200
{
    explicit BSAutoWriteLock_140810200(BSReadWriteLock_140810200* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140810200() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140810200* lock;
};

struct Entry_140810200
{
    char pad00[0x108];
    uint32_t key;                     // 0x108
    char pad10c[0x150 - 0x10c];
};

struct State_140810200
{
    char pad00[0x40];
    uint32_t flag;                    // 0x40
};

void FUN_140e00870(void* a, uint32_t b, int c) throw();
void FUN_140fe20e0(void* a, int b, int c, int d) throw();

extern uint32_t DAT_145aa4390;
extern State_140810200* DAT_1458e2a30;
extern uint32_t DAT_1458e2998;
extern void* DAT_145aa4388;

struct Owner_140810200
{
    char pad00[0x10];
    Entry_140810200* entries;         // 0x10
    char pad18[8];
    uint32_t count;                   // 0x20
    char pad24[0x40 - 0x24];
    BSReadWriteLock_140810200 lock;   // 0x40

    Entry_140810200* begin() const { return count == 0 ? 0 : entries; }
    Entry_140810200* end() const { return count == 0 ? 0 : entries + count; }
    void FUN_140810200();
};

void Owner_140810200::FUN_140810200()
{
    BSAutoWriteLock_140810200 guard(&lock);
    Entry_140810200* it = begin();
    Entry_140810200* last = end();
    for (; it != last; ++it)
    {
        if (it->key == DAT_145aa4390 && DAT_1458e2a30->flag != 0)
        {
            FUN_140e00870(DAT_145aa4388, DAT_1458e2998, 0);
            FUN_140fe20e0(DAT_1458e2a30, 0, 0, 0);
            break;
        }
    }
}
}   // namespace f4m_140810200

// @f4 0x140810ef0
namespace f4m_140810ef0 {
// src: PC_PDB_2019 0x140810ef0
class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& o) throw();
    ~BSFixedString() throw();
    unsigned int QLength() const throw();
    const char* pData;
};
struct VATS_x { char pad[0x40]; int f40; };
extern VATS_x* DAT_1458e2a30;           // src: reasoned
extern TESObjectREFR* DAT_1459d6fd0;    // src: reasoned
bool GetMatchingSyncEvent(const TESObjectREFR* a, const BSFixedString& b, const TESObjectREFR* c, BSFixedString& out) throw();
class ActionInput_x {
public:
    void* pad0;
    TESObjectREFR* akSource;
    TESObjectREFR* akTarget;
    char pad1[0x28 - 0x18];
    BSFixedString name28;
    BSFixedString name30;
};
class BGSActionData : public ActionInput_x {
public:
    bool FUN_140810ef0();
};
bool FUN_140810ef0(void* self, BGSActionData* arData)
{
    bool ok = true;
    TESObjectREFR* t = arData->akTarget;
    if (t) {
        TESObjectREFR* ref = t->cFormType == 0x41 ? t : 0;
        if (ref) {
            if (!arData->name30.QLength()) {
                if (arData->name28.QLength()) {
                    if ((DAT_1458e2a30 && DAT_1458e2a30->f40 == 0) || arData->akTarget != DAT_1459d6fd0) {
                        BSFixedString eventFoundName;
                        if (GetMatchingSyncEvent(arData->akSource, arData->name28, arData->akTarget, eventFoundName)) {
                            if (!eventFoundName.QLength())
                                ok = false;
                        }
                        arData->name30 = eventFoundName;
                    }
                }
            }
        }
    }
    return ok;
}
}   // namespace f4m_140810ef0
