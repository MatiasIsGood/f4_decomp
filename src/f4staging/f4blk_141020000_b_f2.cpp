// src/f4staging/f4blk_141020000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x14102bf90
namespace f4m_14102bf90 {
// src: PC_PDB_2019 0x14102bf90  CombatGroup::UpdateSearchLocations

// src: PC_PDB_2019 0x14102bf90 (name, declaration, CombatGroup layout); setting names from the symbol map

extern SettingT<GameSettingCollection> fCombatSearchLocationRemoveScoreThreshold;
extern SettingT<GameSettingCollection>* DAT_1437b83e8[];  // base score setting per search-location type
extern float DAT_145ac7a08;                                // current AI timer time
extern float DAT_142c48d68;                                // validity upper bound

class AITimeStamp
{
public:
    bool IsValid() const { return fTime > -FLT_MAX && fTime < DAT_142c48d68; }
    float GetAge() const { return DAT_145ac7a08 - fTime; }

    float fTime;
};

class CombatSearchLocation
{
public:
    enum FLAGS
    {
        kFlag_Assigned = 1
    };

    float GetScore() const { return DAT_1437b83e8[iType]->uValue.f - TimeStamp.GetAge(); }
    void SetAssigned(bool abSet)
    {
        if (abSet)
            uiFlags |= kFlag_Assigned;
        else
            uiFlags &= ~kFlag_Assigned;
    }

    char _pad0[0x1c];
    int iType;                // 1c
    AITimeStamp TimeStamp;    // 20
    unsigned int _pad24;
    unsigned int uiFlags;     // 28
    unsigned int _pad2c;
};

template <class T>
class BSTSearchLocationArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    void RemoveFast(uint32_t index)
    {
        uint32_t n = (size - index - 1 < 1) ? size - index - 1 : 1;
        MoveItems(data, index, size - n, n, sizeof(T));
        --size;
    }
};

class CombatGroup
{
public:
    struct SearchLocationAssignedFunctor
    {
        CombatSearchLocation& rLocation;
    };

    int FUN_141035f50(const SearchLocationAssignedFunctor& afunctor, bool abArg) throw();
    void UpdateSearchLocations();

    char _pad0[0xe0];
    BSTSearchLocationArray<CombatSearchLocation> SearchLocations;  // e0
};

void CombatGroup::UpdateSearchLocations()
{
    for (uint32_t i = 0; i < SearchLocations.size; ++i)
    {
        CombatSearchLocation& rLocation = SearchLocations[i];
        if (rLocation.TimeStamp.IsValid() && rLocation.GetScore() >= fCombatSearchLocationRemoveScoreThreshold.uValue.f)
        {
            SearchLocationAssignedFunctor functor = { rLocation };
            bool bAssigned = FUN_141035f50(functor, false) != 0;
            SearchLocations[i].SetAssigned(bAssigned);
        }
        else
        {
            SearchLocations.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace f4m_14102bf90
