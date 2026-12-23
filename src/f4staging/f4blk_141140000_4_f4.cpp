// src/f4staging/f4blk_141140000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411448d0
namespace f4m_1411448d0 {
extern volatile long DAT_145c08e70;
void FUN_141b10d00(void* base);

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SearchCells {
    SearchCells() : capacity(0x80000000) { FUN_141b10d00(&size); }

    uint32_t capacity;
    uint32_t unk04;
    uint8_t local[0x140];
    uint32_t size;
};

void FUN_1408b4e70(SearchCells* cells, const SearchCells& other);

// src: RTTI (CombatObject)
class CombatObject : public NiRefObject {
public:
    CombatObject() {}
    virtual ~CombatObject();

    SearchCells cells;
};

// src: RTTI (CombatPathingSearchArea)
class CombatPathingSearchArea : public CombatObject {
public:
    CombatPathingSearchArea(const SearchCells& other);
    virtual ~CombatPathingSearchArea();
};

CombatPathingSearchArea::CombatPathingSearchArea(const SearchCells& other) {
    FUN_1408b4e70(&cells, other);
}
}   // namespace f4m_1411448d0
