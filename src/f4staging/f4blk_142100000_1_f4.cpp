// src/f4staging/f4blk_142100000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x142101290
namespace f4m_142101290 {
void FUN_14210ec90(void* object);

namespace Scaleform {
namespace GFx {

class MultitouchInterface {
public:
    virtual ~MultitouchInterface() = 0;
    virtual unsigned int GetMaxTouchPoints() const = 0;
};

class MovieBase {
    unsigned __int64 movieBaseData;
public:
    virtual ~MovieBase() = 0;
};

class MovieDefInterface {
public:
    virtual ~MovieDefInterface() = 0;
    virtual void* ReservedSlot1() = 0;
    virtual void* ReservedSlot2() = 0;
    virtual MultitouchInterface* GetMultitouch(unsigned int index) const = 0;
};

class AutoPtr {
public:
    MultitouchInterface* ptr;
    AutoPtr(MultitouchInterface* p) : ptr(p) {}
    ~AutoPtr() { if (ptr) FUN_14210ec90(ptr); }
};

class MovieImpl : public MovieBase, public MovieDefInterface {
public:
    unsigned int GetMaxTouchPoints() const;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142101290
unsigned int Scaleform::GFx::MovieImpl::GetMaxTouchPoints() const
{
    unsigned int points = 0;
    AutoPtr multi(GetMultitouch(7));
    if (multi.ptr)
        points = multi.ptr->GetMaxTouchPoints();
    return points;
}
}   // namespace f4m_142101290

// @f4 0x1421017d0
namespace f4m_1421017d0 {
namespace Scaleform {

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    long refCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void AddRef();
};

template<class T, int Stat> class RefCountBase : public RefCountVImpl {};
template<class T> class Ptr {
public:
    T* pObject;
};

class Lock {
public:
    class Locker {
    public:
        explicit Locker(Lock& lock) : held(lock) { EnterCriticalSection(&held.section); }
        ~Locker() { LeaveCriticalSection(&held.section); }
    private:
        Lock& held;
    };
private:
    CRITICAL_SECTION section;
};

template<class T, int Stat> struct AllocatorGH;
template<class T, class Hash> class HashsetCachedEntry {
public:
    intptr_t next;
    size_t bucket;
    T value;
};

template<class T, class Hash, class AltHash, class Allocator, class Entry>
class HashSet {
    struct Table {
        size_t count;
        size_t mask;
        Entry entries[1]; // Variable-length bucket storage follows the table header.
    };
    Table* table;

public:
    template<class Key>
    const T* GetAlt(const Key& key) const
    {
        if (!table)
            return 0;

        const size_t bucket = table->mask & static_cast<size_t>(key);
        intptr_t index = bucket;
        const Entry* entry = &table->entries[index];
        if (entry->next == -2 || entry->bucket != bucket)
            return 0;

        for (;;) {
            if (entry->bucket == bucket && entry->value.state->SType == key)
                break;
            index = entry->next;
            if (index == -1)
                return 0;
            entry = &table->entries[index];
        }
        return index >= 0 ? &table->entries[index].value : 0;
    }
};

namespace GFx {

class State : public RefCountBase<State, 2> {
public:
    enum StateType : int;
    StateType SType;
};

class StateBag {
public:
    virtual void UnknownVirtual00(); // unidentified slot, keeps offsets
    virtual ~StateBag();
    virtual void SetState(State::StateType, State*);
    virtual State* GetStateAddRef(State::StateType) const;
    virtual void GetStatesAddRef(State**, const State::StateType*, unsigned) const;
};

template<class T> class LogBase {
public:
    virtual ~LogBase();
};

class StateBagImpl : public RefCountBase<StateBagImpl, 2>, public StateBag,
                     public LogBase<StateBagImpl> {
    struct StatePtr { State* state; };
    struct StatePtrHashOp;
    Ptr<StateBagImpl> pDelegate;
    HashSet<StatePtr, StatePtrHashOp, StatePtrHashOp, AllocatorGH<StatePtr, 2>,
            HashsetCachedEntry<StatePtr, StatePtrHashOp> > States;
    mutable Lock StateLock;

public:
    virtual void GetStatesAddRef(State**, const State::StateType*, unsigned) const;
};

// src: PC_PDB_2019 0x1421017d0
void StateBagImpl::GetStatesAddRef(State** pstateList, const State::StateType* pstates,
                                   unsigned int count) const
{
    bool missing = false;
    {
        Lock::Locker guard(StateLock);
        for (unsigned i = 0; i < count; ++i) {
            if (!pstateList[i]) {
                const StatePtr* found = States.GetAlt(pstates[i]);
                if (found) {
                    found->state->AddRef();
                    pstateList[i] = found->state;
                } else {
                    missing = true;
                }
            }
        }
    }
    if (missing && pDelegate.pObject)
        pDelegate.pObject->GetStatesAddRef(pstateList, pstates, count);
}

} }
}   // namespace f4m_1421017d0
