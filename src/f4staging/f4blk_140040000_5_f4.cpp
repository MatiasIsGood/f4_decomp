// src/f4staging/f4blk_140040000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>

// @f4 0x140045550
namespace f4m_140045550 {
class InitActionI
{
public:
    virtual ~InitActionI();

    void SetNext(std::unique_ptr<InitActionI> aupNext)
    {
        upNext = std::move(aupNext);
    }

    template <class Func>
    void ForEach(const Func& arFunc);

    std::unique_ptr<InitActionI> upNext;
};

struct lambda_0d0705f6f07f702c9b3c9fc8c11bbfa0
{
    std::unique_ptr<InitActionI>* pupNext;

    bool operator()(InitActionI& arAction) const
    {
        if (!arAction.upNext)
        {
            arAction.SetNext(std::move(*pupNext));
            return false;
        }
        return true;
    }
};

// src: PC_PDB_2019 0x140045550
template <>
void InitActionI::ForEach<lambda_0d0705f6f07f702c9b3c9fc8c11bbfa0>(
    const lambda_0d0705f6f07f702c9b3c9fc8c11bbfa0& arFunc)
{
    for (InitActionI* pIter = this; pIter; pIter = pIter->upNext.get())
    {
        if (!arFunc(*pIter))
        {
            break;
        }
    }
}
}   // namespace f4m_140045550

// @f4 0x140045630
namespace f4m_140045630 {
// src: PC_PDB_2019 (InitActionI, Shared/ExtraData/ExtraInitActions.cpp): one queued init action; the actions form a
// singly linked chain owned through upNext.
class InitActionI
{
public:
    virtual ~InitActionI();

    template <class Func>
    void ForEach(const Func& arFunc)
    {
        for (InitActionI* pAction = this; pAction; pAction = pAction->upNext.get()) {
            if (arFunc(*pAction))
                return;
        }
    }

    std::unique_ptr<InitActionI> upNext;  // 08
};

// The lambda of the original (it captures the action to unlink by reference): finds the action whose successor is
// the target and splices the target out of the chain, which deletes it.
struct UnlinkInitActionFunc
{
    bool operator()(InitActionI& arAction) const
    {
        if (arAction.upNext.get() == rpTarget) {
            std::unique_ptr<InitActionI> upRest(std::move(rpTarget->upNext));
            arAction.upNext = std::move(upRest);
            return true;
        }
        return false;
    }

    InitActionI* const& rpTarget;

private:
    UnlinkInitActionFunc& operator=(const UnlinkInitActionFunc&);
};

// src: PC_PDB_2019 0x140045630: InitActionI::ForEach<lambda> (Shared/ExtraData/ExtraInitActions.cpp)
template void InitActionI::ForEach<UnlinkInitActionFunc>(const UnlinkInitActionFunc& arFunc);
}   // namespace f4m_140045630

// @f4 0x140045ee0
namespace f4m_140045ee0 {
struct BSReadWriteLock;
void FUN_141b10930(BSReadWriteLock* lock);
void FUN_141b10bf0(BSReadWriteLock* lock);

// Holds a read lock for a scope.  src: modding community (BSAutoReadLock)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

struct LockedTable {
    uint64_t unk00;
    uint8_t table[0x18];
    uint8_t lock[8];
};

struct TableEntry;
TableEntry* FUN_140080680(void* table, bool create);

struct TableOwner {
    TableEntry* FUN_140045ee0(bool create);

    uint8_t unk000[0x100];
    LockedTable* data;
};

// Looks up the entry under the table's read lock.
TableEntry* TableOwner::FUN_140045ee0(bool create) {
    LockedTable* locked = data;
    BSAutoReadLock guard(reinterpret_cast<BSReadWriteLock*>(locked->lock));
    return FUN_140080680(locked->table, create);
}
}   // namespace f4m_140045ee0
