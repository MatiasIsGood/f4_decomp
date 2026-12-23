// src/f4staging/f4blk_140760000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x14076b7e0
namespace f4m_14076b7e0 {
class BSPathingLocation;
class BSPathingLockData;

namespace BSPathing {
	enum DOOR_LOCK_DISPOSITION { DOOR_LOCK_DISPOSITION_0, DOOR_LOCK_DISPOSITION_1 };
}

class TeleportPath {
public:
	TeleportPath() throw();
	~TeleportPath() throw();
	float ComputeLength() throw();
	char data[0x50];
};

class Pathing {
public:
	bool BuildLowPath(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, TeleportPath* apPath, BSPathingLockData* apLockData, BSPathing::DOOR_LOCK_DISPOSITION aeDisposition, bool abFlag);
	bool ComputeLowPathDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, float* apReturnDistance);
};

// src: PC_PDB_2019 0x14076b7e0
bool Pathing::ComputeLowPathDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, float* apReturnDistance)
{
	TeleportPath tp;
	bool result;
	if (BuildLowPath(aStartLocation, aGoalLocation, &tp, 0, BSPathing::DOOR_LOCK_DISPOSITION_1, true)) {
		*apReturnDistance = tp.ComputeLength();
		result = true;
	} else {
		*apReturnDistance = 0.0f;
		result = false;
	}
	return result;
}
}   // namespace f4m_14076b7e0

// @f4 0x14076bfd0
namespace f4m_14076bfd0 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSPathingCell {
public:
    unsigned char unknown0[0x10];
    unsigned int uiWorldSpaceID;   // 0x10: 0 for an interior
    int iCellKey;                  // 0x14
};

// Which pathing cell: the worldspace and the cell's key in it.
struct PathingCellInfo {
    unsigned int uiWorldSpaceID;
    int iCellKey;
};

class TESWorldSpace {
public:
    static int GetKeyForWorldCoord(const NiPoint3& aCoord);
};

class BSPathing {
public:
    virtual ~BSPathing();

    unsigned char unknown8[0x30];
};

class BSPathingCellManager {
public:
    virtual bool GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) = 0;
};

class Pathing : public BSPathing, public BSPathingCellManager {
public:
    virtual bool GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
    bool GetPathingCell(const PathingCellInfo& aCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
};

// src: PC_PDB_2019 0x14076bfd0
// The pathing cell at aLocation, in the hint cell's worldspace (or the hint cell itself for an interior), under memory
// context 71.
bool Pathing::GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                             BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    MemoryContextScope kContext(71);
    BSPathingCell* pHintCell = aspHintCell.pPtr;
    if (pHintCell)
    {
        PathingCellInfo newCellInfo = {};
        newCellInfo.uiWorldSpaceID = aspHintCell.pPtr->uiWorldSpaceID;
        newCellInfo.iCellKey = aspHintCell.pPtr->uiWorldSpaceID ? TESWorldSpace::GetKeyForWorldCoord(aLocation) : aspHintCell.pPtr->iCellKey;
        return GetPathingCell(newCellInfo, aspRetCell);
    }
    return false;
}
}   // namespace f4m_14076bfd0
