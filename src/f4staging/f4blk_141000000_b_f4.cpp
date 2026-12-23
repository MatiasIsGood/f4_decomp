// src/f4staging/f4blk_141000000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x14100b560
namespace f4m_14100b560 {
class CombatSearchData_14100b560 {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    volatile long refCount;          // +0x08
    uint8_t unk0c[0x130 - 0x0c];
    uint64_t searchResult;           // +0x130
    uint8_t unk138[0x16c - 0x138];
    BSSpinLock lock;                 // +0x16c
};

template <class T>
struct RefPtr_14100b560 {
    ~RefPtr_14100b560()
    {
        T* object = ptr;
        if (object) {
            const long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* ptr;
};

class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    uint64_t unk08;
};

class CombatCoverSearchResult : public CombatObjectBase {
public:
    virtual ~CombatCoverSearchResult();

    RefPtr_14100b560<CombatSearchData_14100b560> search;   // +0x10
    RefPtr_14100b560<CombatSearchData_14100b560> other;    // +0x18
};

// src: RTTI (vtable ??_7CombatCoverSearchResult@@6B@)
// Clears the search's result under its lock, then drops both references.
CombatCoverSearchResult::~CombatCoverSearchResult()
{
    CombatSearchData_14100b560* data = search.ptr;
    BSAutoLock<BSSpinLock> guard(data->lock);
    data->searchResult = 0;
}
}   // namespace f4m_14100b560
