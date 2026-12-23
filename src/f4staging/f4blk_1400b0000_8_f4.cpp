// src/f4staging/f4blk_1400b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1400b8170
namespace f4m_1400b8170 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void FUN_1400dfee0(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraTeleport : public BSExtraData
{
public:
    virtual ~ExtraTeleport();

    DoorTeleportData* teleportData;
};

ExtraTeleport::~ExtraTeleport()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        FUN_1400dfee0(data);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400b8170

// @f4 0x1400b8270
namespace f4m_1400b8270 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void FUN_1400de830(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraMapMarker : public BSExtraData
{
public:
    virtual ~ExtraMapMarker();

    DoorTeleportData* teleportData;
};

ExtraMapMarker::~ExtraMapMarker()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        FUN_1400de830(data);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400b8270

// @f4 0x1400b8f70
namespace f4m_1400b8f70 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void FUN_1401e3150(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraRagDollData : public BSExtraData
{
public:
    virtual ~ExtraRagDollData();

    DoorTeleportData* teleportData;
};

ExtraRagDollData::~ExtraRagDollData()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        FUN_1401e3150(data);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400b8f70
