// src/f4staging/f4blk_140ce0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <stdlib.h>

// @f4 0x140ce5130
namespace f4m_140ce5130 {
// src: string "Unknown global data type %u in InitGlobalData()": runs the global data step for each id in [first, last)
// with a shared work context; unknown ids are reported.

struct StepContext {
    char pad00[0x30];
};
void FUN_140d069a0(StepContext* context);
void FUN_140d069d0(StepContext* context);

void FUN_1400fc840(void* system, StepContext* context);
void FUN_141086c80(void* system, StepContext* context);
void FUN_1412bdca0(StepContext* context);
void FUN_140d14740(void* system);
void* FUN_140128cb0();
void FUN_140655180(void* system, StepContext* context);
void FUN_140f8e2f0(void* system);
void FUN_140f43fe0(void* system, StepContext* context);
void FUN_140ca46e0(void* system, StepContext* context);
void FUN_140f10200(void* system, StepContext* context);
void FUN_140cd9da0(const char* format, ...);

extern void* DAT_145aa4288;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_1458cee98;
extern "C" const char DAT_142d37498[];

// Steps 1001 and 1003-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

void FUN_140f0fa90(void* system, StepContext* context);
void FUN_14069a290(StepContext* context);

void FUN_140ce5130(uint32_t first, uint32_t last)
{
    StepContext context;
    FUN_140d069a0(&context);
    for (uint32_t id = first; id < last; ++id) {
        switch (id) {
        case 100:
            FUN_140f0fa90(DAT_1458cee98, &context);
            break;
        case 103:
            FUN_14069a290(&context);
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
        case 101: case 102: case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111:
        case 112: case 113: case 114: case 115: case 116: case 117:
        case 1000:
            break;
        case 1001: SkipStep(&context, 1); break;
        case 1003: SkipStep(&context, 3); break;
        case 1004: SkipStep(&context, 4); break;
        case 1005: SkipStep(&context, 5); break;
        case 1006: SkipStep(&context, 6); break;
        case 1007: SkipStep(&context, 7); break;
        default:
            FUN_140cd9da0(DAT_142d37498, id);
            break;
        }
    }
    FUN_140d069d0(&context);
}
}   // namespace f4m_140ce5130

// @f4 0x140ce52a0
namespace f4m_140ce52a0 {
// Runs the step for one system id with a work context; returns false for ids with no step, reporting unknown ids.

struct StepContext {
    char pad00[0x30];
};
void FUN_140d069a0(StepContext* context);
void FUN_140d069d0(StepContext* context);

void FUN_1400fc840(void* system, StepContext* context);
void FUN_141086c80(void* system, StepContext* context);
void FUN_1412bdca0(StepContext* context);
void FUN_140d14740(void* system);
void* FUN_140128cb0();
void FUN_140655180(void* system, StepContext* context);
void FUN_140f8e2f0(void* system);
void FUN_140f43fe0(void* system, StepContext* context);
void FUN_140ca46e0(void* system, StepContext* context);
void FUN_140f10200(void* system, StepContext* context);
void FUN_140cd9da0(const char* format, ...);

extern void* DAT_145aa4288;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_1458cee98;
extern "C" const char DAT_142d37498[];

// Steps 1001 and 1003-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

void FUN_140f0fa90(void* system, StepContext* context);
void FUN_14069a290(StepContext* context);

bool FUN_140ce52a0(uint32_t id, StepContext* context)
{
    switch (id) {
    case 100:
        FUN_140f0fa90(DAT_1458cee98, context);
        return true;
    case 103:
        FUN_14069a290(context);
        return true;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
    case 101: case 102: case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111:
    case 112: case 113: case 114: case 115: case 116: case 117:
    case 1000:
        break;
    case 1001: SkipStep(context, 1); break;
    case 1003: SkipStep(context, 3); break;
    case 1004: SkipStep(context, 4); break;
    case 1005: SkipStep(context, 5); break;
    case 1006: SkipStep(context, 6); break;
    case 1007: SkipStep(context, 7); break;
    default:
        FUN_140cd9da0(DAT_142d37498, id);
        break;
    }
    return false;
}
}   // namespace f4m_140ce52a0

// @f4 0x140ce53e0
namespace f4m_140ce53e0 {
// Runs one step per system id in [first, last) with a shared work context; unknown ids are reported.

struct StepContext {
    char pad00[0x30];
};
void FUN_140d069a0(StepContext* context);
void FUN_140d069d0(StepContext* context);

void FUN_1400fc840(void* system, StepContext* context);
void FUN_141086c80(void* system, StepContext* context);
void FUN_1412bdca0(StepContext* context);
void FUN_140d14740(void* system);
void* FUN_140128cb0();
void FUN_140655180(void* system, StepContext* context);
void FUN_140f8e2f0(void* system);
void FUN_140f43fe0(void* system, StepContext* context);
void FUN_140ca46e0(void* system, StepContext* context);
void FUN_140f10200(void* system, StepContext* context);
void FUN_140cd9da0(const char* format, ...);

extern void* DAT_145aa4288;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_1458cee98;
extern "C" const char DAT_142d374c8[];

// Steps 1001-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

void FUN_140ce53e0(uint32_t first, uint32_t last)
{
    StepContext context;
    FUN_140d069a0(&context);
    for (uint32_t id = first; id < last; ++id) {
        switch (id) {
        case 2:
            FUN_1400fc840(DAT_145aa4288, &context);
            break;
        case 101:
            FUN_141086c80(DAT_1459d9dc8, &context);
            break;
        case 102:
            FUN_1412bdca0(&context);
            break;
        case 4:
            FUN_140d14740(DAT_1458d0788);
            break;
        case 6:
            FUN_140655180(FUN_140128cb0(), &context);
            break;
        case 116:
            FUN_140f8e2f0(DAT_1459d75c0);
            break;
        case 109:
            FUN_140f43fe0(DAT_1459da218, &context);
            break;
        case 113:
            FUN_140ca46e0(DAT_1458ceb30, &context);
            break;
        case 1000:
            FUN_140f10200(DAT_1458cee98, &context);
            break;
        case 0: case 1: case 3: case 5: case 7: case 8: case 9: case 10: case 11:
        case 100: case 103: case 104: case 105: case 106: case 107: case 108: case 110: case 111: case 112:
        case 114: case 115: case 117:
            break;
        case 1001: SkipStep(&context, 1); break;
        case 1002: SkipStep(&context, 2); break;
        case 1003: SkipStep(&context, 3); break;
        case 1004: SkipStep(&context, 4); break;
        case 1005: SkipStep(&context, 5); break;
        case 1006: SkipStep(&context, 6); break;
        case 1007: SkipStep(&context, 7); break;
        default:
            FUN_140cd9da0(DAT_142d374c8, id);
            break;
        }
    }
    FUN_140d069d0(&context);
}
}   // namespace f4m_140ce53e0

// @f4 0x140ce5600
namespace f4m_140ce5600 {
// Runs the step for one system id with a work context; returns false for ids with no step, reporting unknown ids.

struct StepContext {
    char pad00[0x30];
};
void FUN_140d069a0(StepContext* context);
void FUN_140d069d0(StepContext* context);

void FUN_1400fc840(void* system, StepContext* context);
void FUN_141086c80(void* system, StepContext* context);
void FUN_1412bdca0(StepContext* context);
void FUN_140d14740(void* system);
void* FUN_140128cb0();
void FUN_140655180(void* system, StepContext* context);
void FUN_140f8e2f0(void* system);
void FUN_140f43fe0(void* system, StepContext* context);
void FUN_140ca46e0(void* system, StepContext* context);
void FUN_140f10200(void* system, StepContext* context);
void FUN_140cd9da0(const char* format, ...);

extern void* DAT_145aa4288;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_1458cee98;
extern "C" const char DAT_142d374c8[];

// Steps 1001-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

bool FUN_140ce5600(uint32_t id, StepContext* context)
{
    switch (id) {
    case 2:
        FUN_1400fc840(DAT_145aa4288, context);
        return true;
    case 101:
        FUN_141086c80(DAT_1459d9dc8, context);
        return true;
    case 102:
        FUN_1412bdca0(context);
        return true;
    case 4:
        FUN_140d14740(DAT_1458d0788);
        return true;
    case 6:
        FUN_140655180(FUN_140128cb0(), context);
        return true;
    case 116:
        FUN_140f8e2f0(DAT_1459d75c0);
        return true;
    case 109:
        FUN_140f43fe0(DAT_1459da218, context);
        return true;
    case 113:
        FUN_140ca46e0(DAT_1458ceb30, context);
        return true;
    case 1000:
        FUN_140f10200(DAT_1458cee98, context);
        return true;
    case 0: case 1: case 3: case 5: case 7: case 8: case 9: case 10: case 11:
    case 100: case 103: case 104: case 105: case 106: case 107: case 108: case 110: case 111: case 112:
    case 114: case 115: case 117:
        break;
    case 1001: SkipStep(context, 1); break;
    case 1002: SkipStep(context, 2); break;
    case 1003: SkipStep(context, 3); break;
    case 1004: SkipStep(context, 4); break;
    case 1005: SkipStep(context, 5); break;
    case 1006: SkipStep(context, 6); break;
    case 1007: SkipStep(context, 7); break;
    default:
        FUN_140cd9da0(DAT_142d374c8, id);
        break;
    }
    return false;
}
}   // namespace f4m_140ce5600

// @f4 0x140ce5810
namespace f4m_140ce5810 {
extern "C" void FUN_140d069a0(void* self);
extern "C" void FUN_140d069d0(void* self);
extern "C" void FUN_140ce5940(uint32_t index, void* self, uint8_t flag);

extern "C" void FUN_140ce5810(uint8_t flag)
{
    uint8_t buf[0x30];
    FUN_140d069a0(buf);
    for (uint32_t i = 0; i < 0xc; ++i) {
        FUN_140ce5940(i, buf, flag);
    }
    FUN_140d069d0(buf);

    FUN_140d069a0(buf);
    for (uint32_t i = 0x64; i < 0x76; ++i) {
        FUN_140ce5940(i, buf, flag);
    }
    FUN_140d069d0(buf);

    FUN_140d069a0(buf);
    for (uint32_t i = 0x3e8; i < 0x3f0; ++i) {
        FUN_140ce5940(i, buf, flag);
    }
    FUN_140d069d0(buf);
}
}   // namespace f4m_140ce5810

// @f4 0x140ce58d0
namespace f4m_140ce58d0 {
extern "C" void FUN_140d069a0(void* self);
extern "C" void FUN_140ce5940(uint32_t index, void* self, uint8_t flag);
extern "C" void FUN_140d069d0(void* self);

extern "C" void FUN_140ce58d0(uint32_t start, uint32_t end, uint8_t flag)
{
    uint8_t buf[0x30];
    FUN_140d069a0(buf);
    if (start < end) {
        do {
            FUN_140ce5940(start, buf, flag);
            ++start;
        } while (start < end);
    }
    FUN_140d069d0(buf);
}
}   // namespace f4m_140ce58d0

// @f4 0x140ce5940
namespace f4m_140ce5940 {
struct RevertContext;
struct GlobalDataManager;
extern void FUN_140cd9da0(const char* message, ...);
extern GlobalDataManager* DAT_145aa4288;
extern void FUN_1400fccb0(GlobalDataManager*, RevertContext*);
extern void FUN_140ce6800();
extern GlobalDataManager* DAT_1458cee98;
extern void FUN_140f0faa0(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* DAT_1459d9dc8;
extern void FUN_141086db0(GlobalDataManager*, RevertContext*);
extern void FUN_1412bdc50(RevertContext*);
extern GlobalDataManager* DAT_1458d0780;
extern void FUN_141b217d0(GlobalDataManager*);
extern void FUN_140ce6bf0();
extern void FUN_140d55840();
extern GlobalDataManager* FUN_140128cb0();
extern void FUN_140655250(GlobalDataManager*, RevertContext*);
extern void FUN_14069a420(RevertContext*);
extern void FUN_140c8eae0(RevertContext*);
extern void FUN_140381ef0(RevertContext*);
extern void FUN_1405d9620(RevertContext*);
extern GlobalDataManager* DAT_145a59110;
extern void FUN_140834f70(GlobalDataManager*);
extern GlobalDataManager* DAT_1458d0778;
extern void FUN_1407fa5a0(GlobalDataManager*, RevertContext*);
extern void FUN_140153460(RevertContext*);
extern GlobalDataManager* DAT_1459d75c0;
extern void FUN_140f8d410(GlobalDataManager*);
extern GlobalDataManager* DAT_145ad4930;
extern void FUN_140f5ff40(GlobalDataManager*);
extern GlobalDataManager* DAT_1459da218;
extern void FUN_140f43ff0(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* DAT_1458ceb30;
extern void FUN_140ca4630(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* FUN_14038ad70();
extern void FUN_1407ed820(GlobalDataManager*, RevertContext*);
extern void FUN_140075a10(RevertContext*);
extern GlobalDataManager* DAT_145a057e0;
extern void FUN_14002a350(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* DAT_1458ceb20;
extern void FUN_14001ae50(GlobalDataManager*, RevertContext*);
extern void FUN_140cc10b0();
extern void FUN_140f10470(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* DAT_1458d3308;
extern void FUN_141373e80(GlobalDataManager*);
extern GlobalDataManager* DAT_1458e2a30;
extern void FUN_140fe39f0(GlobalDataManager*, float, float);
extern GlobalDataManager* DAT_1459d7608;
extern void FUN_140812330(GlobalDataManager*);
extern GlobalDataManager* DAT_145aa4278;
extern void FUN_140d3cba0(GlobalDataManager*, RevertContext*);
extern void FUN_140623c00(RevertContext*);
extern GlobalDataManager* DAT_145a6ad70;
extern void FUN_140faa6c0(GlobalDataManager*);

bool FUN_140ce5940(unsigned dataType, RevertContext* context, bool revertPlayer) {
    switch (dataType) {
    case 2:
        FUN_1400fccb0(DAT_145aa4288, context);
        return true;
    case 3:
        if (!revertPlayer) return false;
        FUN_140ce6800();
        return true;
    case 100:
        FUN_140f0faa0(DAT_1458cee98, context);
        return true;
    case 101:
        FUN_141086db0(DAT_1459d9dc8, context);
        return true;
    case 102:
        FUN_1412bdc50(context);
        return true;
    case 9:
        FUN_141b217d0(DAT_1458d0780);
        return true;
    case 5:
        FUN_140ce6bf0();
        return true;
    case 0:
        FUN_140d55840();
        return true;
    case 6:
        FUN_140655250(FUN_140128cb0(), context);
        return true;
    case 103:
        FUN_14069a420(context);
        return true;
    case 7:
        FUN_140c8eae0(context);
        return true;
    case 105:
        FUN_140381ef0(context);
        return true;
    case 106:
        FUN_1405d9620(context);
        return true;
    case 107:
        FUN_140834f70(DAT_145a59110);
        return true;
    case 10:
        FUN_1407fa5a0(DAT_1458d0778, context);
        return true;
    case 11:
        FUN_140153460(context);
        return true;
    case 116:
        FUN_140f8d410(DAT_1459d75c0);
        return true;
    case 104:
        FUN_140f5ff40(DAT_145ad4930);
        return true;
    case 109:
        FUN_140f43ff0(DAT_1459da218, context);
        return true;
    case 113:
        FUN_140ca4630(DAT_1458ceb30, context);
        return true;
    case 110:
        FUN_1407ed820(FUN_14038ad70(), context);
        return true;
    case 111:
        FUN_140075a10(context);
        return true;
    case 114:
        FUN_14002a350(DAT_145a057e0, context);
        return true;
    case 115:
        FUN_14001ae50(DAT_1458ceb20, context);
        return true;
    case 117:
        FUN_140cc10b0();
        return true;
    case 1000:
        FUN_140f10470(DAT_1458cee98, context);
        return true;
    case 1001:
        FUN_141373e80(DAT_1458d3308);
        return true;
    case 1003:
        FUN_140fe39f0(DAT_1458e2a30, 0.0f, 1.0f);
        return true;
    case 1004:
        FUN_140812330(DAT_1459d7608);
        return true;
    case 1005:
        FUN_140d3cba0(DAT_145aa4278, context);
        return true;
    case 1006:
        FUN_140623c00(context);
        return true;
    case 1007:
        FUN_140faa6c0(DAT_145a6ad70);
        return true;
    case 1:
    case 4:
    case 8:
    case 108:
    case 112:
    case 1002:
        return false;
    default:
        FUN_140cd9da0("Unknown global data type %u in RevertGlobalData()", dataType);
        return false;
    }
}
}   // namespace f4m_140ce5940

// @f4 0x140ce5d50
namespace f4m_140ce5d50 {
class TESForm;
class TESWorldSpace;

class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void FUN_140d09aa0(BGSSaveGameBuffer *self, const TESForm *apForm, unsigned int aiUnusuedMetaDataArg);
extern void FUN_140d09eb0(BGSSaveGameBuffer *self, const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char *Buffer;
    unsigned iBufferSize, iBufferPosition;
    template <class T>
    void Save(const T *source, unsigned bytes, unsigned flags = 0) {
        if (bytes != sizeof(T)) {
            FUN_140d09eb0(this, source, bytes, sizeof(T), flags);
            return;
        }
        T value = *source;
        unsigned end = iBufferPosition + sizeof(T);
        if (end > iBufferSize)
            FUN_140d0a110(this, end);
        *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }
    void Save(const NiPoint3 *source, unsigned bytes, unsigned flags = 0) {
        if (bytes != sizeof(NiPoint3)) {
            FUN_140d09eb0(this, source, bytes, sizeof(NiPoint3), flags);
            return;
        }
        float x = source->x;
        float y = source->y;
        float z = source->z;
        unsigned end = iBufferPosition + sizeof(NiPoint3);
        if (end > iBufferSize)
            FUN_140d0a110(this, end);
        NiPoint3 *pDest = reinterpret_cast<NiPoint3 *>(Buffer + iBufferPosition);
        pDest->x = x;
        pDest->y = y;
        pDest->z = z;
        iBufferPosition = end;
    }
};

class TES {
public:
    char tesState[0x48];
    int iCurrentGridX;
    int iCurrentGridY;
};

class PlayerCharacter : public TESObjectREFR {
public:
    void CheckBorderRegion();
};

struct SaveLoadManager {
    char managerState[0xfa0];
    unsigned uiNextID;
};

extern const TESWorldSpace *FUN_1400f7a80(const TES *self);
extern const TESWorldSpace *FUN_14040f290(const TESObjectREFR *self);
extern PlayerCharacter *DAT_145aa4388;
extern TES *DAT_145aa4288;
extern SaveLoadManager *DAT_1458cf080;

class BGSSaveLoadGlobalData {
public:
    static void SaveLocationData(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140ce5d50
void BGSSaveLoadGlobalData::SaveLocationData(BGSSaveGameBuffer *apSaveGameBuffer) {
    DAT_145aa4388->CheckBorderRegion();
    unsigned int uinextID = DAT_1458cf080->uiNextID;
    apSaveGameBuffer->Save(&uinextID, sizeof(uinextID));
    FUN_140d09aa0(apSaveGameBuffer, reinterpret_cast<const TESForm *>(FUN_1400f7a80(DAT_145aa4288)), 0);
    int icurrentGridX = DAT_145aa4288->iCurrentGridX;
    int icurrentGridY = DAT_145aa4288->iCurrentGridY;
    apSaveGameBuffer->Save(&icurrentGridX, sizeof(icurrentGridX));
    apSaveGameBuffer->Save(&icurrentGridY, sizeof(icurrentGridY));
    const TESForm *playerLocation = reinterpret_cast<const TESForm *>(FUN_14040f290(DAT_145aa4388));
    if (!playerLocation)
        playerLocation = reinterpret_cast<const TESForm *>(DAT_145aa4388->pParentCell);
    FUN_140d09aa0(apSaveGameBuffer, playerLocation, 0);
    NiPoint3 kPlayerPosition = DAT_145aa4388->data.Location;
    apSaveGameBuffer->Save(&kPlayerPosition, sizeof(kPlayerPosition));
}
}   // namespace f4m_140ce5d50

// @f4 0x140ce5ee0
namespace f4m_140ce5ee0 {
struct Position { float x, y, z; };
class TESForm {
public:
    virtual void Destroy();
    char formHeader[0xc];
    unsigned formId;
    unsigned short changeFlags;
    unsigned char formType;
};
class TESWorldSpace : public TESForm {
public:
    char worldData[0x88 - sizeof(TESForm)];
    unsigned char worldFlags;
};
class TESObjectCELL : public TESForm {};
class TESObjectREFR : public TESForm {
public:
    char referenceData[0x28 - sizeof(TESForm)];
    unsigned handleCount;
    char referenceState[0x8c];
    TESObjectCELL* parentCell;
    Position rotation;
    unsigned transformFlags;
    Position position;
};
struct WorldManager {
    char state[0x48];
    int gridX, gridY;
    char gridState[8];
    void* bufferedCell;
};
struct SaveGameManager { char state[0x360]; unsigned flags; };
struct CellEvent { unsigned playerHandle, cellId, flags; };
struct EventQueue {
    virtual void Destroy();
    virtual void Dispatch(CellEvent* event, unsigned flags);
};
struct LoadBuffer;
struct DataHandler;
struct LocationManager;
extern WorldManager* DAT_145aa4288;
extern TESObjectREFR* DAT_145aa4388;
extern DataHandler* DAT_1458cf080;
extern SaveGameManager* DAT_145a73360;
extern LocationManager* DAT_1458d0888;
extern bool DAT_143795e18;
extern const char* DAT_143789bb8;
extern unsigned DAT_1438cce04;

void FUN_140d06e20(LoadBuffer*, void*, unsigned size, unsigned alignment);
void FUN_140d06bc0(LoadBuffer*, unsigned* id);
TESForm* FUN_140152c90(unsigned id);
void FUN_1400f7a90(WorldManager*, TESWorldSpace*, bool);
void FUN_140ebc6c0(TESObjectREFR*, Position*, Position*, TESObjectCELL*, bool);
void FUN_140ebd140(TESObjectREFR*, Position*, Position*, TESWorldSpace*, bool);
bool FUN_140493200(TESWorldSpace*);
bool FUN_140497fe0(TESWorldSpace*, Position*);
bool FUN_140492f70(TESWorldSpace*, Position*);
TESObjectCELL* FUN_140066950(TESWorldSpace*, unsigned grid);
void FUN_140e9d430(TESObjectREFR*, TESObjectCELL*, TESWorldSpace*);
void FUN_1400f57c0(WorldManager*, Position*, unsigned, unsigned);
TESObjectCELL* FUN_140113480(DataHandler*, int x, int y, TESWorldSpace*, bool create);
void* FUN_1403b30f0(TESObjectCELL*);
void FUN_1403b6420(TESObjectCELL*, TESObjectREFR*);
void FUN_1400f8250(WorldManager*, Position*);
EventQueue* FUN_140c9ce60();
void FUN_1400229c0(unsigned* handle, TESObjectREFR*);
void FUN_1400f68f0(WorldManager*, bool enable, bool force);
TESWorldSpace* FUN_14040f290(TESObjectREFR*);
TESObjectCELL* FUN_140492560(TESWorldSpace*, int x, int y);
TESObjectCELL* FUN_140112a80(DataHandler*, int x, int y, unsigned flags, TESWorldSpace*);
void FUN_1403bafb0(TESObjectCELL*, Position*, Position*, bool);
void FUN_140d245d0();
void FUN_141ba5b50(unsigned);
void FUN_14018c970(LocationManager*);

static inline TESForm* ReadForm(LoadBuffer* buffer) {
    unsigned id = 0;
    FUN_140d06bc0(buffer, &id);
    return FUN_140152c90(id);
}

static inline short GridCoordinate(float component) {
    float whole = static_cast<float>(static_cast<int>(component));
    if (!(component - whole >= 0.0f))
        whole -= 1.0f;
    return static_cast<short>(static_cast<int>(whole) >> 12);
}

void FUN_140ce5ee0(LoadBuffer* buffer)
{
    unsigned version;
    FUN_140d06e20(buffer, &version, 4, 4);
    TESWorldSpace* savedWorld = dynamic_cast<TESWorldSpace*>(ReadForm(buffer));
    int gridX, gridY;
    FUN_140d06e20(buffer, &gridX, 4, 4);
    FUN_140d06e20(buffer, &gridY, 4, 4);
    TESForm* location = ReadForm(buffer);
    Position position;
    FUN_140d06e20(buffer, &position, sizeof(position), 4);
    if (location && location->formType == 0x3f) {
        if (savedWorld) FUN_1400f7a90(DAT_145aa4288, savedWorld, true);
        TESObjectCELL* cell = static_cast<TESObjectCELL*>(location);
        if (DAT_145aa4388->parentCell != cell)
            FUN_140ebc6c0(DAT_145aa4388, &position, &DAT_145aa4388->rotation, cell, false);
        DAT_145aa4288->gridX = gridX;
        DAT_145aa4288->gridY = gridY;
    } else {
        if (location && location->formType == 0x4a) {
            TESWorldSpace* world = static_cast<TESWorldSpace*>(location);
            if (savedWorld) {
                FUN_1400f7a90(DAT_145aa4288, savedWorld, true);
                DAT_145aa4288->bufferedCell = 0;
                if (savedWorld->worldFlags & 0x40) {
                    DAT_145aa4288->gridX = 0x7fffffff;
                    DAT_145aa4288->gridY = 0x7fffffff;
                }
            }
            if (!FUN_140493200(world) || !DAT_143795e18 ||
                (FUN_140497fe0(world, &position) && FUN_140492f70(world, &position))) {
                FUN_140e9d430(DAT_145aa4388, FUN_140066950(world,
                    (static_cast<unsigned>(gridX) << 16) | static_cast<unsigned short>(gridY)), world);
                FUN_1400f7a90(DAT_145aa4288, world, true);
                Position origin = { float(static_cast<short>(gridX) * 4096),
                    float(static_cast<short>(gridY) * 4096), 0.0f };
                FUN_1400f57c0(DAT_145aa4288, &origin, 0, 0);
                short x = GridCoordinate(position.x);
                short y = GridCoordinate(position.y);
                TESObjectCELL* cell = FUN_140113480(DAT_1458cf080, x, y, world, false);
                if (!cell || !FUN_1403b30f0(cell)) {
                    if (DAT_145aa4388->parentCell) FUN_1403b6420(DAT_145aa4388->parentCell, DAT_145aa4388);
                    FUN_1400f8250(DAT_145aa4288, &origin);
                    cell = FUN_140113480(DAT_1458cf080, x, y, world, true);
                }
                if (cell) {
                    EventQueue* queue = FUN_140c9ce60();
                    unsigned cellId = cell->formId;
                    unsigned handle;
                    if (DAT_145aa4388 && !(DAT_145aa4388->handleCount & 0x3ff))
                        handle = DAT_1438cce04;
                    else {
                        unsigned playerHandle;
                        FUN_1400229c0(&playerHandle, DAT_145aa4388);
                        handle = playerHandle;
                    }
                    CellEvent event = { handle, cellId, 0 };
                    queue->Dispatch(&event, 0);
                    DAT_145a73360->flags |= 0x20;
                    FUN_140ebc6c0(DAT_145aa4388, &position, &DAT_145aa4388->rotation, cell, false);
                    DAT_145a73360->flags &= ~0x20;
                    goto finished;
                }
            }
        }
        DAT_145a73360->flags |= 0x40;
        if (DAT_145aa4388->parentCell) FUN_1403b6420(DAT_145aa4388->parentCell, DAT_145aa4388);
        FUN_1400f68f0(DAT_145aa4288, false, false);
        TESObjectREFR* marker = dynamic_cast<TESObjectREFR*>(FUN_140152c90(strtol(DAT_143789bb8, 0, 16)));
        if (marker) {
            Position start = { marker->position.x, marker->position.y, marker->position.z };
            Position rotation = { marker->rotation.x, marker->rotation.y, marker->rotation.z };
            TESObjectCELL* cell = marker->parentCell;
            TESWorldSpace* world = FUN_14040f290(marker);
            if (world) {
                FUN_140ebd140(DAT_145aa4388, &start, &rotation, world, true);
                goto finished;
            }
            if (cell) {
                FUN_140ebc6c0(DAT_145aa4388, &start, &rotation, cell, true);
                goto finished;
            }
        }
        TESWorldSpace* world = dynamic_cast<TESWorldSpace*>(FUN_140152c90(0x3c));
        if (world) {
            TESObjectCELL* cell = FUN_140066950(world, 0);
            if (!cell) cell = FUN_140492560(world, 0, 0);
            if (!cell) cell = FUN_140112a80(DAT_1458cf080, 0, 0, 0, world);
            if (cell) {
                Position rotation;
                FUN_1403bafb0(cell, &position, &rotation, true);
                FUN_140ebc6c0(DAT_145aa4388, &position, &rotation, cell, false);
            }
        }
    }
finished:
    FUN_1400f68f0(DAT_145aa4288, true, false);
    FUN_140d245d0();
    FUN_141ba5b50(0);
    FUN_14018c970(DAT_1458d0888);
}
}   // namespace f4m_140ce5ee0
