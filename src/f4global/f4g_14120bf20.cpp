#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// Combat path specializations used as template arguments.  src: RTTI (class keys in the executable)
class CombatCoveredPath { public: virtual void slot0(); };
class CombatPathRequestMultiGoal {};
class CombatPathDestinationLocations {};

// Covered combat path with multiple goals and a list of destination locations.  src: RTTI (vtable/class key)
template <class TPath, class TRequest, class TDestination>
class CombatPathT {
public:
    virtual void slot0();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t destinationsVftable;  // +0x78
    uint64_t destinations;         // +0x80
};

void FUN_1408ab4a0(CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>* self, void* a2, void* a4);
void FUN_141208910(void* self, void* source);

inline void* operator new(size_t, void* place) { return place; }

// Constructs a multi-goal covered path over a set of destination locations.  src: RTTI (vtable of CombatPathT)
typedef CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations> MultiGoalCoveredPath;

MultiGoalCoveredPath* FUN_14120bf20(MultiGoalCoveredPath* self, void* a2, void* a3, void* a4)
{
    FUN_1408ab4a0(self, a2, a4);
    self->destinationsVftable = 0;
    FUN_141208910(&self->destinations, a3);
    new (self) MultiGoalCoveredPath();
    return self;
}
