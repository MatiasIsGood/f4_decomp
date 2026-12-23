// src/f4staging/f4blk_1400c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1400c3b10
namespace f4m_1400c3b10 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void FUN_1400abb50(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraDecalGroup : public BSExtraData
{
public:
    virtual ~ExtraDecalGroup();

    DoorTeleportData* teleportData;
};

ExtraDecalGroup::~ExtraDecalGroup()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        FUN_1400abb50(data);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400c3b10

// @f4 0x1400c3bc0
namespace f4m_1400c3bc0 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};

struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraCellGrassData : BSExtraData { Arr arr; void* extra; ExtraCellGrassData(); virtual ~ExtraCellGrassData(); };
ExtraCellGrassData::ExtraCellGrassData() : BSExtraData(0xa7), extra(0) {}
}   // namespace f4m_1400c3bc0
