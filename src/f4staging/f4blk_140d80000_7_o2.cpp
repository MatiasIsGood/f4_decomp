// src/f4staging/f4blk_140d80000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d87060
namespace f4m_140d87060 {
// Actor::GetMoveModeSpeed (0x140d87060): the speed of the actor's current move mode (run or walk, sneaking or not),
// denormalised against the race's (or else the movement state's) maximum speeds.

namespace Movement
{
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    fSpeeds[i][j] = 0.0f;
        }
        float fSpeeds[7][4];
    };
}

class BGSMovementType
{
public:
    enum BaseMoveType
    {
        BASE_MOVE_TYPE_WALK = 0
    };
};

namespace MovementUtils
{
    float DenormalizeSpeed(float afNormalizedSpeed, const Movement::MaxSpeeds& arMaxSpeeds, bool abUseRotation);
}

class TESRace
{
public:
    BGSMovementType* GetBaseMovementType(BGSMovementType::BaseMoveType aeType) const;
    bool GetMaxSpeedsForMovementType(const BGSMovementType* apType, Movement::MaxSpeeds& arSpeeds) const;
};

class AIProcess
{
public:
    char cPad00[0xdf];
    unsigned char cProcessLevel;    // df
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void G001();
    virtual void G002();
    virtual void G003();
    virtual void G004();
    virtual void G005();
    virtual void G006();
    virtual void G007();
    virtual void G008();
    virtual void G009();
    virtual void G010();
    virtual void G011();
    virtual void G012();
    virtual void G013();
    virtual void G014();
    virtual void G015();
    virtual void G016();
    virtual bool GetGraphVariableImplBool(unsigned int auiVariable, bool& arbValue) const;   // 88

    bool GetGraphVariableBool(unsigned int auiVariable) const
    {
        bool bValue = false;
        GetGraphVariableImplBool(auiVariable, bValue);
        return bValue;
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void A001();
    virtual void A002();
    virtual void A003();
    virtual void A004();
    virtual void A005();
    virtual void A006();
    virtual void A007();
    virtual void A008();
    virtual void A009();
    virtual void A010();
    virtual void A011();
    virtual void A012();
    virtual void A013();
    virtual void A014();
    virtual void A015();
    virtual void A016();
    virtual void A017();
    virtual void A018();
    virtual void A019();
    virtual void A020();
    virtual void A021();
    virtual void A022();
    virtual void A023();
    virtual void A024();
    virtual void A025();
    virtual void A026();
    virtual void A027();
    virtual void A028();
    virtual void A029();
    virtual void A030();
    virtual void A031();
    virtual void A032();
    virtual void A033();
    virtual void A034();
    virtual void A035();
    virtual void A036();
    virtual void A037();
    virtual void A038();
    virtual void A039();
    virtual void A040();
    virtual void A041();
    virtual void A042();
    virtual void A043();
    virtual void A044();
    virtual void A045();
    virtual void A046();
    virtual void A047();
    virtual void A048();
    virtual void A049();
    virtual void A050();
    virtual void A051();
    virtual void A052();
    virtual void A053();
    virtual void A054();
    virtual void A055();
    virtual void A056();
    virtual void A057();
    virtual void A058();
    virtual void A059();
    virtual void A060();
    virtual void A061();
    virtual void A062();
    virtual void A063();
    virtual void A064();
    virtual void A065();
    virtual void A066();
    virtual void A067();
    virtual void A068();
    virtual void A069();
    virtual void A070();
    virtual void A071();
    virtual void A072();
    virtual void A073();
    virtual void A074();
    virtual void A075();
    virtual void A076();
    virtual void A077();
    virtual void A078();
    virtual void A079();
    virtual void A080();
    virtual void A081();
    virtual void A082();
    virtual void A083();
    virtual void A084();
    virtual void A085();
    virtual void A086();
    virtual void A087();
    virtual void A088();
    virtual void A089();
    virtual void A090();
    virtual void A091();
    virtual void A092();
    virtual void A093();
    virtual void A094();
    virtual void A095();
    virtual void A096();
    virtual void A097();
    virtual void A098();
    virtual void A099();
    virtual void A100();
    virtual void A101();
    virtual void A102();
    virtual void A103();
    virtual void A104();
    virtual void A105();
    virtual void A106();
    virtual void A107();
    virtual void A108();
    virtual void A109();
    virtual void A110();
    virtual void A111();
    virtual void A112();
    virtual void A113();
    virtual void A114();
    virtual void A115();
    virtual void A116();
    virtual void A117();
    virtual void A118();
    virtual void A119();
    virtual void A120();
    virtual void A121();
    virtual void A122();
    virtual void A123();
    virtual void A124();
    virtual void A125();
    virtual void A126();
    virtual void A127();
    virtual void A128();
    virtual void A129();
    virtual void A130();
    virtual void A131();
    virtual void A132();
    virtual void A133();
    virtual void A134();
    virtual void A135();
    virtual void A136();
    virtual void A137();
    virtual void A138();
    virtual void A139();
    virtual void A140();
    virtual void A141();
    virtual void A142();
    virtual void A143();
    virtual void A144();
    virtual void A145();
    virtual void A146();
    virtual void A147();
    virtual void A148();
    virtual void A149();
    virtual void A150();
    virtual void A151();
    virtual void A152();
    virtual void A153();
    virtual void A154();
    virtual void A155();
    virtual void A156();
    virtual void A157();
    virtual void A158();
    virtual void A159();
    virtual void A160();
    virtual void A161();
    virtual void A162();
    virtual void A163();
    virtual void A164();
    virtual void A165();
    virtual void A166();
    virtual void A167();
    virtual void A168();
    virtual void A169();
    virtual void A170();
    virtual void A171();
    virtual void A172();
    virtual void A173();
    virtual void A174();
    virtual void A175();
    virtual void A176();
    virtual void A177();
    virtual void A178();
    virtual void A179();
    virtual void A180();
    virtual void A181();
    virtual void A182();
    virtual void A183();
    virtual void A184();
    virtual void A185();
    virtual void A186();
    virtual void A187();
    virtual void A188();
    virtual void A189();
    virtual void A190();
    virtual void A191();
    virtual void A192();
    virtual void A193();
    virtual void A194();
    virtual void A195();
    virtual void A196();
    virtual void A197();
    virtual void A198();
    virtual void A199();
    virtual void A200();
    virtual void A201();
    virtual void A202();
    virtual void A203();
    virtual void A204();
    virtual void A205();
    virtual void A206();
    virtual void A207();
    virtual void A208();
    virtual void A209();
    virtual void A210();
    virtual void A211();
    virtual void A212();
    virtual void A213();
    virtual void A214();
    virtual void A215();
    virtual void A216();
    virtual void A217();
    virtual void A218();
    virtual void A219();
    virtual void A220();
    virtual void A221();
    virtual void A222();
    virtual void A223();
    virtual void A224();
    virtual void A225();
    virtual void A226();
    virtual void A227();
    virtual void A228();
    virtual void A229();
    virtual void A230();
    virtual void A231();
    virtual void A232();
    virtual void A233();
    virtual void A234();
    virtual void A235();
    virtual void A236();
    virtual void A237();
    virtual void A238();
    virtual void A239();
    virtual void A240();
    virtual void A241();
    virtual void A242();
    virtual void A243();
    virtual void A244();
    virtual void A245();
    virtual void A246();
    virtual void A247();
    virtual void A248();
    virtual void A249();
    virtual void A250();
    virtual void A251();
    virtual void A252();
    virtual void A253();
    virtual bool IsRunAllowed() const;     // 7f0

    char cPad08[0x48 - 0x08];
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder
{
public:
    char cPad50[0x110 - 0x50];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    char cPad08[0x18 - 0x08];
};

class IMovementState
{
public:
    virtual ~IMovementState();
    virtual void M001();
    virtual void M002();
    virtual void M003();
    virtual void M004();
    virtual void M005();
    virtual void M006();
    virtual void M007();
    virtual void M008();
    virtual void M009();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const;     // 50
};

class ActorState : public IMovementState
{
public:
    unsigned int uiFlags01;     // 08
    unsigned int uiFlags02;     // 0c
};

template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(unsigned int auiBit) const { return ((m_flags >> auiBit) & 1) != 0; }
    T m_flags;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    float GetMoveModeSpeed() const;
    BGSMovementType::BaseMoveType GetCurrentMovementType() const;
    float GetNormalizedSpeedFromMoveMode(bool abRunning, bool abSneaking) const;
    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1; }

    char cPad138[0x2d0 - 0x138];
    NiTFlags<unsigned int, Actor> m_uFlags;     // 2d0
    char cPad2d4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;     // 300
    char cPad308[0x418 - 0x308];
    TESRace* pRace;                 // 418
};

// src: PC_PDB_2019 0x140d87060
float Actor::GetMoveModeSpeed() const
{
    const bool bHighProcess = GetProcessLevel() == 0;
    const bool bRunning = !bHighProcess && IsRunAllowed() && !m_uFlags.GetBit(14);
    const bool bSneaking = bHighProcess && GetGraphVariableBool(0xc);
    Movement::MaxSpeeds kSpeeds;
    bool bFound = pRace != 0;
    if (bFound)
    {
        BGSMovementType* pType = pRace->GetBaseMovementType(GetCurrentMovementType());
        bFound = pType && pRace->GetMaxSpeedsForMovementType(pType, kSpeeds);
    }
    if (!bFound)
        bFound = GetMaxSpeeds(kSpeeds);
    float fSpeed = 0.0f;
    if (bFound)
        fSpeed = MovementUtils::DenormalizeSpeed(GetNormalizedSpeedFromMoveMode(bRunning, bSneaking), kSpeeds, false);
    return fSpeed;
}
}   // namespace f4m_140d87060

// @f4 0x140d871c0
namespace f4m_140d871c0 {
// The object whose value at +0x128 receives the computed float.  src: reasoned name
struct Object
{
    uint8_t pad000[0x128];
    float   field128;   // +0x128
};

// Computes the value.  src: reasoned name
extern "C" float FUN_140d872f0(Object* self, uint8_t a, uint8_t b);
// Stores the value into the target.  src: reasoned name
extern "C" float FUN_1424cbc30(void* target, float value);

// Computes the value and stores it into the object's field.  src: reasoned name
float FUN_140d871c0(Object* self)
{
    return FUN_1424cbc30(&self->field128, FUN_140d872f0(self, 0, 0));
}
}   // namespace f4m_140d871c0

// @f4 0x140d871f0
namespace f4m_140d871f0 {
class ActorValueInfo;

// The actor value forms singleton: the carry weight value at 0x80.
class ActorValueList {
public:
    uint64_t unk00;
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
    uint64_t unk78;
    ActorValueInfo* carryWeight;
};

ActorValueList* FUN_14006b1f0();
void FUN_140560d00(uint32_t entryPoint, void* perkOwner, float* value);

// The actor value interface: slot 1 returns a value.  src: modding community (F4SE ActorValueOwner)
class ActorValueOwner {
public:
    virtual void v000();
    virtual float GetValue(ActorValueInfo* info);
};

// A placed object with its actor value interface at 0x58.  src: modding community (F4SE TESObjectREFR)
class TESObjectREFR {
public:
    float GetCarryWeight();

    uint64_t unk00;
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
    ActorValueOwner actorValues;
};

// Carry weight: the actor value, adjusted by perk entry point 10.  src: modding community (F4SE 0.6.23)
float TESObjectREFR::GetCarryWeight()
{
    ActorValueInfo* info = FUN_14006b1f0()->carryWeight;
    float weight = actorValues.GetValue(info);
    FUN_140560d00(10, this, &weight);
    return weight;
}
}   // namespace f4m_140d871f0

// @f4 0x140d87240
namespace f4m_140d87240 {
// addr: 0x140d87240
// src: reasoned name

typedef struct { float GetCarryWeight(); } TESObjectREFR;
extern void* DAT_1459d6fd0;
extern TESObjectREFR* DAT_145aa4388;
extern bool FUN_140ea3ba0(void);
extern bool FUN_140024370(void*);
extern float FUN_140400470(void*);

bool FUN_140d87240(void* param)
{
    if (param == DAT_1459d6fd0 && !FUN_140ea3ba0() && !FUN_140024370(param))
    {
        TESObjectREFR* p = DAT_145aa4388;
        uint32_t a = (uint32_t)DAT_145aa4388->GetCarryWeight();
        uint32_t b = (uint32_t)FUN_140400470(p);
        return (b > a) ? true : false;
    }
    return false;
}
}   // namespace f4m_140d87240

// @f4 0x140d87810
namespace f4m_140d87810 {
// Sets or clears flag 0x8 of the actor's flags (+0x43c) and, when its AI process (+0x300) is a middle-high or high
// process, tells the process (FUN_140e79dc0 when set, FUN_140e79df0 when cleared). Real names unknown.

struct AIProcess140d87810
{
    int32_t GetProcessLevel() const { return processLevel; }
    void FUN_140e79dc0();
    void FUN_140e79df0();

    char unk00[0xdf];
    uint8_t processLevel;   // df
};

// The process level, or -1 without a process.
inline int32_t GetProcessLevel140d87810(const AIProcess140d87810* process)
{
    return process ? process->GetProcessLevel() : -1;
}

struct Actor140d87810
{
    void SetFlag8(bool value);

    char unk000[0x300];
    AIProcess140d87810* process;   // 300
    char unk308[0x43c - 0x308];
    uint32_t flags;                // 43c
};

void Actor140d87810::SetFlag8(bool value)
{
    if (value)
        flags |= 8;
    else
        flags &= ~8u;
    if (GetProcessLevel140d87810(process) <= 1 && GetProcessLevel140d87810(process) >= 0) {
        if (value)
            process->FUN_140e79dc0();
        else
            process->FUN_140e79df0();
    }
}
}   // namespace f4m_140d87810

// @f4 0x140d87870
namespace f4m_140d87870 {
extern "C" void* DAT_145aa4388;
extern "C" void FUN_140da35a0(void* self, bool flag);

struct Cls_140d87870 {
    uint8_t unk00[0x43c];
    uint32_t flags43c;
};

extern "C" void FUN_140d87870(Cls_140d87870* self, uint8_t value)
{
    uint32_t bit = (self->flags43c >> 0xb) & 1;
    if (value != static_cast<uint8_t>(bit)) {
        FUN_140da35a0(DAT_145aa4388, true);
    }
    if (value != 0) {
        self->flags43c |= 0x800;
    } else {
        self->flags43c &= 0xfffff7ff;
    }
}
}   // namespace f4m_140d87870

// @f4 0x140d878e0
namespace f4m_140d878e0 {
// When virtual slot 192 allows it, returns the flag (+0x1c) of the actor's extra data of type 0x5c (ExtraDataList at
// +0x100, looked up under its lock by FUN_140080680); false otherwise or without it. Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock140d878e0
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void FUN_141b10930(BSReadWriteLock140d878e0* lock) throw();   // BSReadWriteLock::LockForWrite
void FUN_141b10bf0(BSReadWriteLock140d878e0* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock140d878e0
{
    BSAutoWriteLock140d878e0(BSReadWriteLock140d878e0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoWriteLock140d878e0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    BSReadWriteLock140d878e0* lock;
};

struct BSExtraData140d878e0
{
    char unk00[0x1c];
    bool value;   // 1c
};

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList140d878e0
{
    BSExtraData140d878e0* FUN_140080680(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList140d878e0
{
    BSExtraData140d878e0* GetByType(uint8_t type)
    {
        BSAutoWriteLock140d878e0 locker(&lock);
        return list.FUN_140080680(type);
    }

    void* vtable;                        // 00
    BaseExtraList140d878e0 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock140d878e0 lock;       // 20
};

class Actor140d878e0
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual bool IsAllowed(uint32_t mode);   // slot 192

    bool GetExtraValue();

    char unk008[0x100 - 0x008];
    ExtraDataList140d878e0* extraList;   // 100
};

bool Actor140d878e0::GetExtraValue()
{
    if (IsAllowed(0)) {
        BSExtraData140d878e0* extra = extraList->GetByType(0x5c);
        if (extra)
            return extra->value;
    }
    return false;
}
}   // namespace f4m_140d878e0

// @f4 0x140d87a00
namespace f4m_140d87a00 {
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
enum PACK_LOC_TYPE {};
enum PACK_TARG_TYPE {};
enum PTYPE {};
class PackageLocation;
class PackageTarget;
class TESObjectREFR;
class TESPackage;
unsigned char * InitializeFields0And8And10(unsigned char *);
void FUN_140d87a00(uint8_t *self,uint8_t *a1,uint8_t *a2);
class AIProcess {
public:
    void ComputeLastTimeProcessed();
    bool GetCurrentActionComplete() const;
    int GetCurrentProcedureIndex() const;
    bool IsTargetActivated() const;
    bool IsPackageDoneOnce() const;
    void ClearActionHeadTrackTarget(Actor *, bool);
    void SetRunOncePackage(TESPackage *, Actor *);
};
class Actor {
public:
    void InitiateDoNothingPackage();
};
class PackageLocation {
public:
    void SetLocType(PACK_LOC_TYPE);
    void SetLocReference(TESObjectREFR *);
};
class PackageTarget {
public:
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR *);
    void SetTargValue(int);
};
class TESPackage {
public:
    static TESPackage * CreatePackage(PTYPE);
    void SetPackageLocation(PackageLocation const *);
    void SetPackageTarget(PackageTarget *);
    bool IsInterruptPackage();
};

extern uint32_t DAT_1438cce04;
uint8_t * FUN_14000a8a0(uint8_t *, uint8_t *);
void FUN_140087ed0(uint8_t *, uint8_t *, int, uint64_t, bool, bool, bool);

uint8_t FUN_1407264f0(uint8_t *);
void FUN_1407265f0(uint8_t *);

void FUN_1407293e0(uint8_t *);

uint64_t FUN_140e2a230(uint64_t, uint32_t *);

int64_t FUN_140e2a710(int64_t);

void FUN_140e77e90(uint8_t *, uint8_t *, uint32_t *);

void FUN_140d87a00(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint8_t *v1;
    char v2;
    bool v3;
    bool v4;
    bool v5;
    int v6;
    int64_t v7;
    uint8_t *v8;
    uint64_t v9;
    uint32_t home_8;
    uint8_t *home_10;
    uint8_t s78[24];
    uint8_t s60[40];

    home_10 = a1;
    v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x7f0)))(self));
    if (v2 == '\0') {
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetRunOncePackage((TESPackage *)((uint8_t *)0x0), (Actor *)(self));
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearActionHeadTrackTarget((Actor *)(self), false);
        if (*(int64_t *)(self + 0x300) != 0) {
            v7 = FUN_140e2a710(*(int64_t *)(self + 0x300));
            if (v7 != 0) {
                v8 = (uint8_t *)0x0;
                if (*(int64_t *)(self + 0x300) != 0) {
                    v8 = (uint8_t *)FUN_140e2a710(*(int64_t *)(self + 0x300));
                }
                v3 = ((TESPackage *)(v8))->IsInterruptPackage();
                if (v3) {
                    (*(void (**)(uint8_t *))(*(int64_t *)self + 0x7b0))(self);
                }
            }
        }
        v8 = ((uint8_t *)(TESPackage::CreatePackage((PTYPE)(0x25))));
        *(uint32_t *)(v8 + 0x20) = *(uint32_t *)(v8 + 0x20) | 6;
        FUN_1407264f0(s60);
        ((PackageLocation *)(s60))->SetLocType((PACK_LOC_TYPE)(0));
        ((PackageLocation *)(s60))->SetLocReference((TESObjectREFR *)((uint8_t *)self));
        ((TESPackage *)(v8))->SetPackageLocation((PackageLocation const *)(s60));
        InitializeFields0And8And10((uint8_t *)s78);
        ((TESPackage *)(v8))->SetPackageTarget((PackageTarget *)(s78));
        *(uint32_t *)(v8 + 0xc0) = 0x1b;
        ((PackageTarget *)(*(uint8_t **)(v8 + 0x40)))->SetTargType((PACK_TARG_TYPE)(0));
        ((PackageTarget *)(*(uint8_t **)(v8 + 0x40)))->SetTargReference((TESObjectREFR *)((uint8_t *)a1));
        ((PackageTarget *)(*(uint8_t **)(v8 + 0x40)))->SetTargValue(0);
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ComputeLastTimeProcessed();
        v7 = *(int64_t *)(*(uint8_t **)(self + 0x300) + 0x20);
        if (v7 != 0) {
            v1 = *(uint8_t **)(self + 0x100);
            v3 = ((AIProcess *)(*(uint8_t **)(self + 0x300)))->IsPackageDoneOnce();
            v5 = ((AIProcess *)(*(uint8_t **)(self + 0x300)))->IsTargetActivated();
            v4 = ((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetCurrentActionComplete();
            v9 = FUN_140e2a230(*(uint64_t *)(self + 0x300),&home_8);
            v6 = ((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetCurrentProcedureIndex();
            FUN_140087ed0(v1,(uint8_t *)(v7),v6,v9,v4,v5,v3);
            a1 = home_10;
        }
        if (!((a2 == (uint8_t *)0x0) || ((*(uint32_t *)(a2 + 0x28) & 0x3ff) != 0))) {
            home_8 = DAT_1438cce04;
        }
        else {
            FUN_14000a8a0((uint8_t *)&home_8, a2);
        }
        FUN_140e77e90(*(uint8_t **)(self + 0x300),self,&home_8);
        (*(void (**)(uint8_t *, uint8_t *, uint64_t, bool, uint8_t))(*(int64_t *)self + 2000))(self,v8,0,true,0);
        ((Actor *)(a1))->InitiateDoNothingPackage();
        FUN_1407293e0(s78);
        FUN_1407265f0(s60);
    }
    return;
}
}   // namespace f4m_140d87a00
