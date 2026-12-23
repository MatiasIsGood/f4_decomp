// src/f4staging/f4blk_140da0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140daa180
namespace f4m_140daa180 {
class TESWorldSpace;
class TESObjectCELL;

struct BGSPackageDataList
{
    bool QUsesCurrLoc() const;
};

class TESCustomPackageData
{
public:
    char pad00[8];
    BGSPackageDataList dataList;        // 0x08
};

enum PACK_LOC_TYPE { PACK_LOC_TYPE_DUMMY = 0 };

class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
};

struct TESPackage
{
    TESCustomPackageData* GetCustomPackageData() const;

    char pad00[0x24];
    uint8_t cType;                      // 0x24
    char pad25[0x38 - 0x25];
    PackageLocation* pLocation;         // 0x38
};

struct AIProcess;
TESPackage* FUN_140e2a710(AIProcess* process) throw();   // AIProcess::GetPackageThatIsRunning

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();
    void SetPackageStartLocation(TESWorldSpace* apWorldSpace, TESObjectCELL* apCell, const NiPoint3& arPos, float afRot);

    char pad00[0xb8];
    TESObjectCELL* pParentCell;         // 0xb8
    char padc0[0xc8 - 0xc0];
    float fRotZ;                        // 0xc8
    char padcc[4];
    NiPoint3 kPosition;                 // 0xd0
};

class Actor : public TESObjectREFR
{
public:
    void RememberPackageStartLocation();

    char pad_e0[0x300 - 0xe0];
    AIProcess* pCurrentProcess;         // 0x300
};

// src: PC_PDB_2019 0x140daa180
void Actor::RememberPackageStartLocation()
{
    if (pCurrentProcess)
    {
        TESPackage* package = FUN_140e2a710(pCurrentProcess);
        if (package)
        {
            if (package->cType == 0x12)
            {
                TESCustomPackageData* data = package->GetCustomPackageData();
                if (!data || !data->dataList.QUsesCurrLoc())
                    return;
            }
            else
            {
                if (!package->pLocation || package->pLocation->GetLocType() != 2)
                    return;
            }
            TESObjectCELL* cell = pParentCell;
            SetPackageStartLocation(GetWorldspace(), cell, kPosition, fRotZ);
        }
    }
}
}   // namespace f4m_140daa180

// @f4 0x140daa230
namespace f4m_140daa230 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
    uint8_t padc0[0x8];
    float mc8; // +0xc8
    uint8_t padcc[0x4];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x2f];
    void* m100; // +0x100
    uint8_t pad108[0x1f8];
    void* m300; // +0x300
};

void* FUN_14008b5f0(void*);
void* FUN_14040f290(void*);
void* FUN_140482eb0(void*, void*, void*, void*, float);
void* FUN_140e2a710(void*);

void FUN_140daa230(Object* apArg1)
{
    void* result = FUN_14008b5f0(apArg1->m100);
    if (result != 0 && apArg1->m300 != 0)
    {
        void* result2 = FUN_140e2a710(apArg1->m300);
        if (0 != result2)
        {
            void* value3 = apArg1->mb8;
            FUN_140482eb0(apArg1, (FUN_14040f290(apArg1)), value3, &apArg1->md0, apArg1->mc8);
        }
    }
}
}   // namespace f4m_140daa230

// @f4 0x140daa2c0
namespace f4m_140daa2c0 {
struct Part;
int FUN_140e46370(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int FUN_140daa2c0();
};

// Hands the part on when there is one.
int Owner::FUN_140daa2c0()
{
    if (part)
        return FUN_140e46370(part);
    return 0;
}
}   // namespace f4m_140daa2c0

// @f4 0x140daa2e0
namespace f4m_140daa2e0 {
struct FUN_140da2320_Object
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    void* unk300;
};

extern "C" void FUN_140e46390(void* rcx, FUN_140da2320_Object* rdx, void* r8);

extern "C" void FUN_140daa2e0(FUN_140da2320_Object* rcx, void* rdx)
{
    void* target = rcx->unk300;

    if (target != nullptr)
    {
        FUN_140e46390(target, rcx, rdx);
    }
}
}   // namespace f4m_140daa2e0

// @f4 0x140daa310
namespace f4m_140daa310 {
char* FUN_140e46370(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140daa310(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        char* result2 = FUN_140e46370(value1);
        if (result2 != 0) {
            char* value3 = *reinterpret_cast<char**>((result2 + 0x28));
            return value3;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140daa310

// @f4 0x140daa340
namespace f4m_140daa340 {
class Actor;
class DetectionState;
enum DETECTION_PRIORITY : int;
enum PROCESS_TYPE { kInvalidProcess = -1, kHighProcess, kMiddleHighProcess, kMiddleLowProcess, kLowProcess };

class ActorKnowledge
{
public:
    DetectionState* RequestDetectionState(DETECTION_PRIORITY priority);
};

class AIProcess
{
public:
    PROCESS_TYPE ProcessType() const
    {
        return static_cast<PROCESS_TYPE>(reinterpret_cast<const uint8_t*>(this)[0xdf]);
    }

    ActorKnowledge* CreateActorKnowledge(Actor* observer, Actor* target);
};

class Actor
{
public:
    DetectionState* RequestDetectionState(Actor* target, DETECTION_PRIORITY priority);

private:
    AIProcess* GetCurrentProcess() const
    {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300);
    }

    PROCESS_TYPE GetCurrentProcessType() const
    {
        const AIProcess* process = GetCurrentProcess();
        return process ? process->ProcessType() : kInvalidProcess;
    }
};

// src: PC_PDB_2019 0x140daa340
DetectionState* Actor::RequestDetectionState(Actor* target, DETECTION_PRIORITY priority)
{
    if (target && GetCurrentProcessType() == kHighProcess) {
        ActorKnowledge* knowledge = GetCurrentProcess()->CreateActorKnowledge(this, target);
        if (knowledge)
            return knowledge->RequestDetectionState(priority);
    }
    return nullptr;
}
}   // namespace f4m_140daa340

// @f4 0x140daa3a0
namespace f4m_140daa3a0 {
extern "C" void* FUN_140e46390(void* self, void* a, void* b);
extern "C" void FUN_140f5d3b0(void* self, void* a, uint32_t b);

struct Cls_140daa3a0 {
    uint8_t unk00[0x300];
    void* unk300;
};

extern "C" bool FUN_140daa3a0(Cls_140daa3a0* self, void* a, void* b, uint32_t c)
{
    void* rax = self->unk300;
    void* rbx;
    if (rax != nullptr) {
        rbx = FUN_140e46390(rax, self, a);
        if (rbx != nullptr) {
            FUN_140f5d3b0(rbx, b, c);
        }
    } else {
        rbx = nullptr;
    }
    return rbx != nullptr;
}
}   // namespace f4m_140daa3a0

// @f4 0x140daa420
namespace f4m_140daa420 {
char* FUN_140e46370(char*);
void FUN_140f5d560(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140daa420(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        char* result2 = FUN_140e46370(value1);
        if (result2 != 0) {
            FUN_140f5d560(result2, arg2);
        }
        return;
    }
}
}   // namespace f4m_140daa420

// @f4 0x140daa460
namespace f4m_140daa460 {
// Owner of the data looked up here; the flag at +0xdf marks a disallowed mode.
// src: reasoned name
struct DataOwner {
    uint8_t pad000[0xdf];
    uint8_t m_blocked;      // 0x0df
};

struct Context {
    uint8_t pad000[0x300];
    DataOwner* m_owner;     // 0x300
};

// The record selected by index; bit 2 of its flags is the answer.
// src: reasoned name
struct LookupRecord {
    uint8_t pad000[0x50];
    uint32_t m_flags;       // 0x050
};

extern "C" void* FUN_140e46390(DataOwner* owner, Context* context, void* source);
extern "C" LookupRecord* FUN_140f5d620(void* table, uint32_t index);

// Reports whether the record selected for the given source has bit 2 set.
// src: reasoned name
bool FUN_140daa460(Context* context, void* source, uint32_t index)
{
    DataOwner* owner;
    LookupRecord* record;
    if (!(source != 0
          && (owner = context->m_owner) != 0
          && owner->m_blocked == 0
          && (record = (LookupRecord*)FUN_140e46390(owner, context, source)) != 0
          && (record = FUN_140f5d620(record, index)) != 0))
        return false;

    uint32_t flags = record->m_flags >> 2;
    return (flags & 1) ? true : false;
}
}   // namespace f4m_140daa460

// @f4 0x140daa4c0
namespace f4m_140daa4c0 {
// The object that owns the actor's AI state.  src: reasoned name
struct AIState
{
    char pad0[0xDF];
    unsigned char m_bFlagDF;  // +0xDF
};

// The owner of the AI state, reached through the actor.  src: reasoned name
struct AIOwner
{
    char pad0[0x300];
    AIState* m_pState;  // +0x300
};

// The record a state resolves to.  src: reasoned name
struct AIProcess
{
    char pad0[0x50];
    unsigned int m_uiFlags;  // +0x50
};



void* FUN_140e46390(AIState* aState, void* aOwner, void* aTarget);
void* FUN_140f5d620(void* aProcess, int aMode);

// True when the actor has a live AI process whose flag is set.  src: reasoned name
bool FUN_140daa4c0(AIOwner* aOwner, void* aTarget, int aMode)
{
    if (aTarget)
    {
        AIState* state = aOwner->m_pState;
        if (state && !state->m_bFlagDF)
        {
            void* process = FUN_140e46390(state, aOwner, aTarget);
            if (process)
            {
                AIProcess* resolved = (AIProcess*)FUN_140f5d620(process, aMode);
                if (resolved)
                    return (resolved->m_uiFlags >> 3) & 1 ? true : false;
            }
        }
    }
    return false;
}
}   // namespace f4m_140daa4c0

// @f4 0x140daa520
namespace f4m_140daa520 {
char* FUN_140e46390(char*, char*, char*);
char* FUN_140f5d620(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140daa520(char* arg0, char* arg1, uint32_t arg2)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
        if (value1 != 0) {
            uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0xDF));
            if (value2 == 0) {
                char* result3 = FUN_140e46390(value1, arg0, arg1);
                if (result3 != 0) {
                    char* result4 = FUN_140f5d620(result3, arg2);
                    if (result4 != 0) {
                        uint32_t value5 = *reinterpret_cast<uint32_t*>((result4 + 0x50));
                        uint32_t value6 = value5 >> 4;
                        uint32_t value7 = value6 & 7;
                        return value7;
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_140daa520

// @f4 0x140daa580
namespace f4m_140daa580 {
enum DETECTION_PRIORITY {
    DETECTION_PRIORITY_NONE = 0
};

class Actor;

class DetectionState {
public:
    char pad00[0x4c];
    int16_t levelA;
    int16_t levelB;
};

class ActorKnowledge {
public:
    DetectionState* RequestDetectionState(DETECTION_PRIORITY aePriority);
};

class AIProcess {
public:
    char pad00[0xdf];
    uint8_t unkDF;
    ActorKnowledge* CreateActorKnowledge(Actor* a1, Actor* a2);
};

class Actor {
public:
    char pad00[0x300];
    AIProcess* pCurrentProcess;

    // src: PC_PDB_2019 0x140daa580
    int RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY aePriority);
};

int Actor::RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY aePriority)
{
    if (apTarget && pCurrentProcess && !pCurrentProcess->unkDF) {
        ActorKnowledge* knowledge = pCurrentProcess->CreateActorKnowledge(this, apTarget);
        if (knowledge) {
            DetectionState* state = knowledge->RequestDetectionState(aePriority);
            if (state) {
                int16_t res = state->levelB;
                if (state->levelA > res)
                    res = state->levelA;
                return res;
            }
        }
    }
    return -1000;
}
}   // namespace f4m_140daa580

// @f4 0x140daa5f0
namespace f4m_140daa5f0 {
char* FUN_140e46390(char*, char*, char*);
char* FUN_140f5d620(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140daa5f0(char* arg0, char* arg1, uint32_t arg2)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
        if (value1 != 0) {
            uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0xDF));
            if (value2 == 0) {
                char* result3 = FUN_140e46390(value1, arg0, arg1);
                if (result3 != 0) {
                    char* result4 = FUN_140f5d620(result3, arg2);
                    if (result4 != 0) {
                        int16_t value5 = *reinterpret_cast<int16_t*>((result4 + 0x4C));
                        return value5;
                    }
                    return 0xFFFFFC18;
                }
            }
        }
    }
    return 0xFFFFFC18;
}
}   // namespace f4m_140daa5f0

// @f4 0x140daa650
namespace f4m_140daa650 {
char* FUN_140e46390(char*, char*, char*);
char* FUN_140f5d620(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140daa650(char* arg0, char* arg1, uint32_t arg2)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
        if (value1 != 0) {
            uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0xDF));
            if (value2 == 0) {
                char* result3 = FUN_140e46390(value1, arg0, arg1);
                if (result3 != 0) {
                    char* result4 = FUN_140f5d620(result3, arg2);
                    if (result4 != 0) {
                        int16_t value5 = *reinterpret_cast<int16_t*>((result4 + 0x4E));
                        return value5;
                    }
                    return 0xFFFFFC18;
                }
            }
        }
    }
    return 0xFFFFFC18;
}
}   // namespace f4m_140daa650

// @f4 0x140daa6b0
namespace f4m_140daa6b0 {
struct Pair16 {
    Pair16() {}
    Pair16(int16_t a, int16_t b) : first(a), second(b) {}
    int16_t first;
    int16_t second;
};

struct Result140f5d620 {
    uint8_t pad00[0x4c];
    Pair16 val;
};

struct Request140f5d620 {
    Result140f5d620* GetResult(int index);
};

class ActorKnowledge {};
class Actor;

class AIProcess {
public:
    ActorKnowledge* CreateActorKnowledge(Actor* self, Actor* target);
    uint8_t pad00[0xdf];
    uint8_t flagDF;
};

class Actor {
public:
    Pair16 GetKnowledgeResult(Actor* target, int index);
    uint8_t pad00[0x300];
    AIProcess* process;
};

Pair16 Actor::GetKnowledgeResult(Actor* target, int index) {
    Result140f5d620* r = 0;
    if (target && process && !process->flagDF) {
        ActorKnowledge* k = process->CreateActorKnowledge(this, target);
        if (k) {
            r = reinterpret_cast<Request140f5d620*>(k)->GetResult(index);
        }
    }
    Pair16 res = r ? r->val : Pair16(-1000, -1000);
    return res;
}
}   // namespace f4m_140daa6b0

// @f4 0x140daa730
namespace f4m_140daa730 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

class DetectionLevels {
public:
  short sLevel;
  short sMaxLevel;
  DetectionLevels(short asLevel, short asMaxLevel)
      : sLevel(asLevel), sMaxLevel(asMaxLevel) {}
};
enum DETECTION_TYPE { DETECTION_TYPE_0 = 0 };
enum ACTOR_LOS_LOCATION { NoLOS, Eyes, Torso, Head, Feet };

struct AITimeStamp {
  float fTime;
  AITimeStamp() {}
  AITimeStamp(float af) : fTime(af) {}
  operator float() const { return fTime; }
};

class DetectionState {
public:
  static void *operator new(size_t aSize) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
  }
  DetectionState() throw();
  void SetDetectionData(DetectionLevels aDetectionLevel,
                        DETECTION_TYPE aeDetectionType, bool abLOS,
                        bool ab360LOS, ACTOR_LOS_LOCATION aeLOSLocation,
                        const NiPoint3 &arTargetLocation,
                        const NiPoint3 &arDetectedLocation,
                        const NiPoint3 &arVisibleLocation) throw();
  char pad00[0x48];
  AITimeStamp fDetectionTime;
  char pad4c[4];
  unsigned int uiFlags;
  char pad54[4];
  bool GetLOS() const { return (uiFlags >> 2) & 1; }
  bool Get360LOS() const { return (uiFlags >> 3) & 1; }
};

class ActorKnowledge {
public:
  char pad00[0x28];
  DetectionState *pDetectionState;
  void SetDetectionState(DetectionState *apState) throw();
};

class Actor;
class AIProcess {
public:
  ActorKnowledge *CreateActorKnowledge(Actor *apOwner, Actor *apTarget) throw();
};

extern float DAT_143719e48;
extern float DAT_145ac7a08;

class Actor {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void Slot48();
  virtual void Slot49();
  virtual void Slot50();
  virtual void Slot51();
  virtual void Slot52();
  virtual void Slot53();
  virtual void Slot54();
  virtual void Slot55();
  virtual void Slot56();
  virtual void Slot57();
  virtual void Slot58();
  virtual void Slot59();
  virtual void Slot60();
  virtual void Slot61();
  virtual void Slot62();
  virtual void Slot63();
  virtual void Slot64();
  virtual void Slot65();
  virtual void Slot66();
  virtual void Slot67();
  virtual void Slot68();
  virtual void Slot69();
  virtual void Slot70();
  virtual void Slot71();
  virtual void Slot72();
  virtual void Slot73();
  virtual void Slot74();
  virtual void Slot75();
  virtual void Slot76();
  virtual void Slot77();
  virtual void Slot78();
  virtual void Slot79();
  virtual void Slot80();
  virtual void Slot81();
  virtual void Slot82();
  virtual void Slot83();
  virtual void Slot84();
  virtual void Slot85();
  virtual void Slot86();
  virtual void Slot87();
  virtual void Slot88();
  virtual void Slot89();
  virtual void Slot90();
  virtual void Slot91();
  virtual void Slot92();
  virtual void Slot93();
  virtual void Slot94();
  virtual void Slot95();
  virtual void Slot96();
  virtual void Slot97();
  virtual void Slot98();
  virtual void Slot99();
  virtual void Slot100();
  virtual void Slot101();
  virtual void Slot102();
  virtual void Slot103();
  virtual void Slot104();
  virtual void Slot105();
  virtual void Slot106();
  virtual void Slot107();
  virtual void Slot108();
  virtual void Slot109();
  virtual void Slot110();
  virtual void Slot111();
  virtual void Slot112();
  virtual void Slot113();
  virtual void Slot114();
  virtual void Slot115();
  virtual void Slot116();
  virtual void Slot117();
  virtual void Slot118();
  virtual void Slot119();
  virtual void Slot120();
  virtual void Slot121();
  virtual void Slot122();
  virtual void Slot123();
  virtual void Slot124();
  virtual void Slot125();
  virtual void Slot126();
  virtual void Slot127();
  virtual void Slot128();
  virtual void Slot129();
  virtual void Slot130();
  virtual void Slot131();
  virtual void Slot132();
  virtual void Slot133();
  virtual void Slot134();
  virtual void Slot135();
  virtual void Slot136();
  virtual void Slot137();
  virtual void Slot138();
  virtual void Slot139();
  virtual void Slot140();
  virtual void Slot141();
  virtual void Slot142();
  virtual void Slot143();
  virtual void Slot144();
  virtual void Slot145();
  virtual void Slot146();
  virtual void Slot147();
  virtual void Slot148();
  virtual void Slot149();
  virtual void Slot150();
  virtual void Slot151();
  virtual void Slot152();
  virtual void Slot153();
  virtual void Slot154();
  virtual void Slot155();
  virtual void Slot156();
  virtual void Slot157();
  virtual void Slot158();
  virtual void Slot159();
  virtual void Slot160();
  virtual void Slot161();
  virtual void Slot162();
  virtual void Slot163();
  virtual void Slot164();
  virtual void Slot165();
  virtual void Slot166();
  virtual void Slot167();
  virtual void Slot168();
  virtual void Slot169();
  virtual void Slot170();
  virtual void Slot171();
  virtual void Slot172();
  virtual void Slot173();
  virtual void Slot174();
  virtual void Slot175();
  virtual void Slot176();
  virtual void Slot177();
  virtual void Slot178();
  virtual void Slot179();
  virtual void Slot180();
  virtual void Slot181();
  virtual void Slot182();
  virtual void Slot183();
  virtual void Slot184();
  virtual void Slot185();
  virtual void Slot186();
  virtual void Slot187();
  virtual void Slot188();
  virtual void Slot189();
  virtual void Slot190();
  virtual void Slot191();
  virtual void Slot192();
  virtual void Slot193();
  virtual void Slot194();
  virtual void Slot195();
  virtual void Slot196();
  virtual void Slot197();
  virtual void Slot198();
  virtual void Slot199();
  virtual void Slot200();
  virtual void Slot201();
  virtual void Slot202();
  virtual void Slot203();
  virtual void Slot204();
  virtual void Slot205();
  virtual void Slot206();
  virtual void Slot207();
  virtual void Slot208();
  virtual void Slot209();
  virtual void Slot210();
  virtual void Slot211();
  virtual void Slot212();
  virtual void Slot213();
  virtual void Slot214();
  virtual void Slot215();
  virtual void Slot216();
  virtual void Slot217();
  virtual void Slot218();
  virtual void Slot219();
  virtual void Slot220();
  virtual void Slot221();
  virtual void Slot222();
  virtual void Slot223();
  virtual void Slot224();
  virtual void Slot225();
  virtual void Slot226();
  virtual void Slot227();
  virtual void Slot228();
  virtual void Slot229();
  virtual void Slot230();
  virtual void Slot231();
  virtual void Slot232();
  virtual void Slot233();
  virtual void Slot234();
  virtual void Slot235();
  virtual void Slot236();
  virtual void Slot237();
  virtual void Slot238();
  virtual void Slot239();
  virtual void Slot240();
  virtual void Slot241();
  virtual void Slot242();
  virtual void Slot243();
  virtual void Slot244();
  virtual void Slot245();
  virtual void Slot246();
  virtual void Slot247();
  virtual void Slot248();
  virtual void Slot249();
  virtual void Slot250();
  virtual void Slot251();
  virtual void Slot252();
  virtual void Slot253();
  virtual void Slot254();
  virtual void Slot255();
  virtual void Slot256();
  virtual void Slot257();
  virtual void Slot258();
  virtual void Slot259();
  virtual void Slot260();
  virtual void Slot261();
  virtual void Slot262();
  virtual void Slot263();
  virtual void Slot264();
  virtual void Slot265();
  virtual void Slot266();
  virtual void Slot267();
  virtual void Slot268();
  virtual void Slot269();
  virtual void Slot270();
  virtual void Slot271();
  virtual void Slot272();
  virtual void Slot273();
  virtual void Slot274();
  virtual const NiPoint3 &CalculateLOSLocation(NiPoint3 &aResult, ACTOR_LOS_LOCATION aeLocation) const throw();
  char pad08[0xd0 - 8];
  NiPoint3 data_location;
  char padDC[0x300 - 0xdc];
  AIProcess *currentProcess;
  void ForceDetect(Actor *apTarget, bool abForceLOS, float afTime);
};

// src: PC_PDB_2019 0x140daa730
void Actor::ForceDetect(Actor *apTarget, bool abForceLOS, float afTime) {
  if (currentProcess) {
    ActorKnowledge *pknowledge = currentProcess->CreateActorKnowledge(this, apTarget);
    if (pknowledge) {
      DetectionState *pstate = pknowledge->pDetectionState;
      if (!pstate)
        pstate = new DetectionState;
      NiPoint3 visible;
      pstate->SetDetectionData(DetectionLevels(100, 100), DETECTION_TYPE_0,
                               pstate->GetLOS() || abForceLOS,
                               pstate->Get360LOS() || abForceLOS, Torso,
                               apTarget->data_location, apTarget->data_location,
                               apTarget->CalculateLOSLocation(visible, Torso));
      pstate->fDetectionTime = (afTime >= 0 ? afTime : DAT_143719e48) + DAT_145ac7a08;
      pknowledge->SetDetectionState(pstate);
    }
  }
}
}   // namespace f4m_140daa730

// @f4 0x140daaa10
namespace f4m_140daaa10 {
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
class ActorKnowledge;
class CombatGroup;
enum DETECTION_PRIORITY {};
class DetectionState;
class AIProcess {
public:
    ActorKnowledge * CreateActorKnowledge(Actor *, Actor *);
};
class Actor {
public:
    bool CanDetectActor(Actor * apTarget);
};
class ActorKnowledge {
public:
    DetectionState * RequestDetectionState(DETECTION_PRIORITY);
};
class CombatGroup {
public:
    bool IsTarget(Actor *) const;
    int GetTargetDetectionLevel(Actor *) const;
};

// src: PC_PDB_2019 0x140daaa10
bool Actor::CanDetectActor(Actor * apTarget)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apTarget;
    uint8_t *this_00;
    bool v1;
    int v2;
    uint8_t *this_01;
    uint8_t *this_02;
    uint8_t *v3;
    short v4;

    this_01 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x790)))(self);
    if (this_01 != (uint8_t *)0x0) {
        v1 = ((CombatGroup *)(this_01))->IsTarget((Actor *)(a1));
        if (v1) {
            v2 = ((CombatGroup *)(this_01))->GetTargetDetectionLevel((Actor *)(a1));
            goto LAB_140daaaa7;
        }
    }
    if (((a1 != (uint8_t *)0x0) && (this_00 = *(uint8_t **)(self + 0x300), this_00 != (uint8_t *)0x0)) && (this_00[0xdf] == (uint8_t)0x0)) {
        this_02 = ((uint8_t *)(((AIProcess *)(this_00))->CreateActorKnowledge((Actor *)(self), (Actor *)(a1))));
        if (this_02 != (uint8_t *)0x0) {
            v3 = ((uint8_t *)(((ActorKnowledge *)((uint8_t *)this_02))->RequestDetectionState((DETECTION_PRIORITY)(2))));
            if (v3 != (uint8_t *)0x0) {
                v4 = *(short *)(v3 + 0x4e);
                if (*(short *)(v3 + 0x4c) > *(short *)(v3 + 0x4e)) {
                    v4 = *(short *)(v3 + 0x4c);
                }
                v2 = (int)v4;
                goto LAB_140daaaa7;
            }
        }
    }
    v2 = -1000;
LAB_140daaaa7:
    return (bool)(0 < v2);
}
}   // namespace f4m_140daaa10

// @f4 0x140daaad0
namespace f4m_140daaad0 {
class NiAVObject;
class Actor;

enum ACTOR_LOS_LOCATION
{
    ACTOR_LOS_NONE = 0
};

class TESForm
{
public:
    char pad00[0x1a];
    unsigned char formType;

    Actor* IsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class TESObjectREFR : public TESForm
{
public:
    NiPoint3& GetObjectCenter(NiPoint3& arCenter) const;
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
};

class Actor : public TESObjectREFR
{
public:
    bool CalculateLOS(TESObjectREFR* apTarget, float afFOV);
    ACTOR_LOS_LOCATION CalculateLOS(Actor* apTarget, float afFOV);
    NiAVObject* CalculateLOS(const NiPoint3& arTarget, NiPoint3& arHit, float afFOV);
};

// src: PC_PDB_2019 0x140daaad0
bool Actor::CalculateLOS(TESObjectREFR* apTarget, float afFOV)
{
    if (apTarget)
    {
        Actor* pActor = apTarget->IsActor();
        if (pActor)
            return CalculateLOS(pActor, afFOV) ? true : false;

        NiPoint3 center;
        NiPoint3 hit;
        const NiPoint3& rCenter = apTarget->GetObjectCenter(center);
        bool bResult = false;
        NiAVObject* pObject = CalculateLOS(rCenter, hit, afFOV);
        if (!pObject || TESObjectREFR::FindReferenceFor3D(pObject) == apTarget)
            bResult = true;
        return bResult;
    }
    return false;
}
}   // namespace f4m_140daaad0

// @f4 0x140daab90
namespace f4m_140daab90 {
class NiAVObject;
class TESObjectREFR
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
};

class Actor : public TESObjectREFR
{
public:
    NiAVObject* CalculateLOS(const NiPoint3& targetPosition, NiPoint3& hitPosition, float range);
    bool CalculateLOS(TESObjectREFR* target, const NiPoint3& targetPosition, float range);
};

// src: PC_PDB_2019 0x140daab90
bool Actor::CalculateLOS(TESObjectREFR* target, const NiPoint3& targetPosition, float range)
{
    bool visible = false;
    if (target) {
        NiPoint3 hitPosition;
        NiAVObject* hit = CalculateLOS(targetPosition, hitPosition, range);
        if (!hit || TESObjectREFR::FindReferenceFor3D(hit) == target) visible = true;
    }
    return visible;
}
}   // namespace f4m_140daab90
