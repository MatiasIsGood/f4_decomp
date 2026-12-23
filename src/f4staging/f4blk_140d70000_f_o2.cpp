// src/f4staging/f4blk_140d70000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x140d7f140
namespace f4m_140d7f140 {
struct NiPoint3_140d7f140;
struct ExtraData_140d7f140;
struct TESWorldSpace_140d7f140;

struct RefCounted_140d7f140 {
    virtual void unk00();
    virtual void unk08();
    long refCount; 
};

struct TESObjectREFR_140d7f140 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    RefCounted_140d7f140 refCounted; 
};

struct NiPointer_140d7f140 {
    TESObjectREFR_140d7f140* ptr; 
};

struct Handle_140d7f140 {
    uint64_t value; 
};

struct OutSlot_140d7f140 {
    uint32_t value; 
};

struct Actor_140d7f140 {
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
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unkA0; 
    uint64_t unkA8; 
    uint64_t unkB0; 
    uint64_t unkB8; 
    uint64_t unkC0; 
    uint64_t unkC8; 
    uint64_t unkD0; 
    uint64_t unkD8; 
    uint64_t unkE0; 
    uint64_t unkE8; 
    uint64_t unkF0; 
    uint64_t unkF8; 
    ExtraData_140d7f140* extraData; 
};

Handle_140d7f140 FUN_140097fc0(ExtraData_140d7f140* data, OutSlot_140d7f140* out);
bool FUN_14000ac90(Handle_140d7f140 handle, NiPointer_140d7f140* result);
TESWorldSpace_140d7f140* FUN_14040f290(Actor_140d7f140* actor);
TESObjectREFR_140d7f140* FUN_1404957f0(TESWorldSpace_140d7f140* world, const NiPoint3_140d7f140* location, bool land, bool crash);

TESObjectREFR_140d7f140* FUN_140d7f140(Actor_140d7f140* actor, const NiPoint3_140d7f140& location, bool land, bool crash)
{
    NiPointer_140d7f140 marker;
    OutSlot_140d7f140 out;

    Handle_140d7f140 handle = FUN_140097fc0(actor->extraData, &out);
    marker.ptr = 0;
    FUN_14000ac90(handle, &marker);

    TESObjectREFR_140d7f140* markerPtr = marker.ptr;
    if (markerPtr == 0)
    {
        TESWorldSpace_140d7f140* world = FUN_14040f290(actor);
        if (world == 0)
            return 0;
        return FUN_1404957f0(world, &location, land, crash);
    }

    RefCounted_140d7f140& counter = markerPtr->refCounted;
    long refs = _InterlockedExchangeAdd(&counter.refCount, -1) - 1;
    if ((refs & 0x3ff) == 0)
        counter.unk08();
    return markerPtr;
}
}   // namespace f4m_140d7f140

// @f4 0x140d7f2b0
namespace f4m_140d7f2b0 {
void* FUN_14040f290();
void FUN_140495920(void*, void*);

void FUN_140d7f2b0(void*, void* object)
{
    void* result = FUN_14040f290();
    if (result != 0) {
        FUN_140495920(result, object);
    }
}
}   // namespace f4m_140d7f2b0

// @f4 0x140d7f2e0
namespace f4m_140d7f2e0 {
class Actor;
class NiAVObject;
class PlayerCharacter;
class BGSBodyPartData;
struct BGSBodyPart {
  BSFixedString partNode;
};
struct ActorMethods {
  void *referenceMethods[140];
  NiAVObject *(*Get3D)(const Actor *);
  void *actorMethods[51];
  bool (*IsDead)(const Actor *, bool);
};
class Actor {
public:
  ActorMethods *methods;
  char referenceState[0xc0 - sizeof(ActorMethods *)];
  NiPoint3 Angle;
  char positionAndState[0x130 - 0xcc];
  unsigned nMoveMode : 14, nFlyState : 3, nLifeState : 4, nKnockState : 4;
  char processState[0x484 - 0x134];
  unsigned nVisFlags;
  bool GetAnimationMoveDelta(NiPoint3 &aMoveDelta);
};

extern PlayerCharacter *DAT_145aa4388;
extern const NiPoint3 DAT_145c08da0;
extern const __m128 DAT_142c5af30, DAT_142c5aed0;
extern bool FUN_140e99520(PlayerCharacter *);
extern BGSBodyPartData *FUN_140d6fdc0(const Actor *);
extern BGSBodyPart *FUN_14055f600(const BGSBodyPartData *, int);
extern const char *FUN_141b41fe0(const BSFixedString *);
extern NiAVObject *FUN_140405e50(const Actor *);
extern NiAVObject *FUN_141c93980(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void FUN_140412510(NiAVObject *, NiAVObject *, NiPoint3 &, bool);
namespace DirectX {
void XMScalarSinCos(float *, float *, float);
}

struct NiMatrix3 {
  __m128 entry[3];

  void MakeZRotation(float angle) {
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, angle);
    entry[0] = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    entry[1] =
        _mm_mul_ps(_mm_shuffle_ps(entry[0], entry[0], 0xe1), DAT_142c5af30);
    entry[2] = DAT_142c5aed0;
  }
  NiPoint3 operator*(const NiPoint3 &point) const {
    NiPoint3 result;
    result.y = point.x * entry[1].m128_f32[0] + point.y * entry[1].m128_f32[1] +
               point.z * entry[1].m128_f32[2];
    result.z = point.x * entry[2].m128_f32[0] + point.y * entry[2].m128_f32[1] +
               point.z * entry[2].m128_f32[2];
    result.x = point.x * entry[0].m128_f32[0] + point.y * entry[0].m128_f32[1] +
               point.z * entry[0].m128_f32[2];
    return result;
  }
};

// src: PC_PDB_2019 0x140d7f2e0
bool Actor::GetAnimationMoveDelta(NiPoint3 &aMoveDelta) {
  bool result;
  if (methods->Get3D(this) && (nVisFlags & 7) == 7 &&
      !FUN_140e99520(DAT_145aa4388)) {
    if ((nKnockState == 0 || nKnockState == 7) &&
        !methods->IsDead(this, false)) {
      result = true;
    } else {
      NiAVObject *nonAccum = 0;
      BGSBodyPartData *parts = FUN_140d6fdc0(this);
      if (parts) {
        const BSFixedString &node = FUN_14055f600(parts, 0)->partNode;
        if (FUN_141b41fe0(&node))
          nonAccum = FUN_141c93980(FUN_140405e50(this), node, true, true);
      }
      FUN_140412510(FUN_140405e50(this), nonAccum, aMoveDelta,
                    !methods->IsDead(this, false));
      NiMatrix3 rotation;
      rotation.MakeZRotation(-Angle.z);
      const NiPoint3 rotated = rotation * aMoveDelta;
      aMoveDelta.x = rotated.x;
      aMoveDelta.y = rotated.y;
      aMoveDelta.z = rotated.z;
      return true;
    }
  } else
    result = false;
  aMoveDelta.x = DAT_145c08da0.x;
  aMoveDelta.y = DAT_145c08da0.y;
  aMoveDelta.z = DAT_145c08da0.z;
  return result;
}
}   // namespace f4m_140d7f2e0

// @f4 0x140d7f520
namespace f4m_140d7f520 {
enum BSEventNotifyControl
{
    kNotifyContinue,
    kNotifyStop
};
struct AnimationNotification;
class NotificationReceiver
{
public:
    virtual ~NotificationReceiver();
    virtual BSEventNotifyControl Receive(const AnimationNotification& notification, const void* eventData);
};
struct NotifiedObject
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    NotificationReceiver receiver;      // 0x38
};
struct AnimationNotification
{
    NotifiedObject* object;     // 0x00
};

// Passes a notification on to the object it names; 0 when it names none.
BSEventNotifyControl FUN_140d7f520(const AnimationNotification& notification, const void* eventData)
{
    NotifiedObject* object = notification.object;
    if (object)
        return object->receiver.Receive(notification, eventData);
    return kNotifyContinue;
}
}   // namespace f4m_140d7f520

// @f4 0x140d7f570
namespace f4m_140d7f570 {
void FUN_140e28f10(char*, char*, char*);
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d7f570(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        FUN_140e28f10(value1, arg1, arg0);
        return arg1;
    }
    float value2 = DAT_145c08da0;
    *reinterpret_cast<float*>(arg1) = value2;
    float value3 = DAT_145c08da4;
    *reinterpret_cast<float*>((arg1 + 0x4)) = value3;
    float value4 = DAT_145c08da8;
    *reinterpret_cast<float*>((arg1 + 0x8)) = value4;
    return arg1;
}
}   // namespace f4m_140d7f570

// @f4 0x140d7f620
namespace f4m_140d7f620 {
char* FUN_140e2a710(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d7f620(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        char* result2 = FUN_140e2a710(value1);
        if (result2 != 0) {
            char* value3 = *reinterpret_cast<char**>((result2 + 0x38));
            return value3;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140d7f620

// @f4 0x140d7f650
namespace f4m_140d7f650 {
class TESObjectREFR;
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : v(o.v) {}
    uint32_t v;
};

class AIProcess
{
public:
    bool IsRunningRunOnce() const;
};
void FUN_140e2a230(AIProcess* process, BSPointerHandle* out);
extern BSPointerHandle DAT_1438cce04;

class Actor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual bool IsInRunOnceAI();
    char pad[0x300 - 8];
    AIProcess* pCurrentProcess;
    char pad2[0x380 - 0x308];
    BSPointerHandle hCurrentTarget;
    bool IsFleeing();
    BSPointerHandle GetCurrentTarget();
};

// src: PC_PDB_2019 0x140d7f650
BSPointerHandle Actor::GetCurrentTarget()
{
    BSPointerHandle result;
    if (pCurrentProcess) {
        if (IsInRunOnceAI() && (!pCurrentProcess->IsRunningRunOnce() || IsFleeing())) {
            result = hCurrentTarget;
        } else {
            FUN_140e2a230(pCurrentProcess, &result);
        }
    } else {
        result = DAT_1438cce04;
    }
    return result;
}
}   // namespace f4m_140d7f650

// @f4 0x140d7f6f0
namespace f4m_140d7f6f0 {
void FUN_14000a8a0(uint32_t*);
void FUN_140e2a2a0(char*, char*, uint32_t*);
extern uint32_t DAT_1438cce04;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d7f6f0(char* arg0, char* arg1)
{
    uint32_t out1;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        if (arg1 != 0) {
            uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
            if ((value2 & 0x3FF) == 0) {
                uint32_t value4 = DAT_1438cce04;
                out1 = value4;
            } else {
                FUN_14000a8a0(&out1);
            }
            char* value6 = *reinterpret_cast<char**>((arg0 + 0x300));
            FUN_140e2a2a0(value6, arg0, &out1);
            return;
        }
        FUN_14000a8a0(&out1);
        char* value9 = *reinterpret_cast<char**>((arg0 + 0x300));
        FUN_140e2a2a0(value9, arg0, &out1);
    }
}
}   // namespace f4m_140d7f6f0

// @f4 0x140d7f750
namespace f4m_140d7f750 {
extern uint32_t DAT_1438cce04;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d7f750(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1438cce04;
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value2 != 0) {
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value2 + 0x30));
        *reinterpret_cast<uint32_t*>(arg1) = value3;
    }
    return arg1;
}
}   // namespace f4m_140d7f750

// @f4 0x140d7f780
namespace f4m_140d7f780 {
extern "C" bool FUN_14071c7d0(void* self);
extern "C" void* FUN_14008b6a0(void* self);

struct Cls_140d7f780 {
    uint8_t unk00[0x100];
    void* ptr100;
    uint8_t unk108[0x1f8];
    void* ptr300;
};

extern "C" void* FUN_140d7f780(Cls_140d7f780* self)
{
    void* p = self->ptr300;
    if (p != nullptr) {
        void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if (q == nullptr || FUN_14071c7d0(q)) {
            return FUN_14008b6a0(self->ptr100);
        }
        return q;
    }
    return nullptr;
}
}   // namespace f4m_140d7f780

// @f4 0x140d7f7f0
namespace f4m_140d7f7f0 {
extern "C" void* FUN_140098c90(void* extraDataList, void* self);

struct FUN_140d7f7f0_Struct;

typedef uint8_t (*FUN_140d7f7f0_VFunc)(FUN_140d7f7f0_Struct*, uint8_t);

struct FUN_140d7f7f0_VTable {
    uint64_t unk_field_1[192];
    FUN_140d7f7f0_VFunc func600;
};

struct FUN_140d7f7f0_Struct {
    FUN_140d7f7f0_VTable* vtable;
    uint8_t unk08[0xF8];
    uint64_t unk100;
    uint8_t unk108[0x28];
    uint32_t unk130;
};

extern "C" void* FUN_140d7f7f0(FUN_140d7f7f0_Struct* self)
{
    uint8_t result = self->vtable->func600(self, 1);
    if (result == 0) {
        if ((self->unk130 & 0x1E0000) != 0x80000) {
            return FUN_140098c90((void*)self->unk100, self);
        }
    }
    return nullptr;
}
}   // namespace f4m_140d7f7f0

// @f4 0x140d7f840
namespace f4m_140d7f840 {
struct Object;
struct Type1_300;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
	char pad108[0x1f8];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x20];
	unsigned __int64 u20;
};

unsigned char FUN_14071c7d0(unsigned __int64);
unsigned __int64 FUN_14008b6a0(unsigned __int64);

unsigned __int64 FUN_140d7f840(Object* apThis)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	if (v0)
	{
	unsigned __int64 v1 = v0->u20;
	if (v1)
	{
	unsigned char r0 = FUN_14071c7d0(v1);
	if ((unsigned char)r0)
	{
	return FUN_14008b6a0(apThis->u100);

	}
	}
	return v1;
	}
	return 0;
}
}   // namespace f4m_140d7f840

// @f4 0x140d7f8b0
namespace f4m_140d7f8b0 {
struct Globals_140d7f8b0
{
    char pad[0x360];
    uint32_t flags;   // 0x360
    bool IsBit1() const { return (flags >> 1) & 1; }
};

extern Globals_140d7f8b0* DAT_145a73360;
extern void* DAT_1458cf080;
extern const float DAT_142d302a4;

struct Target_140d7f8b0
{
    char pad[0x20];
    void* q;   // 0x20
};

struct Holder_140d7f8b0
{
    char pad[0x300];
    Target_140d7f8b0* target;   // 0x300
};

bool FUN_14071c7d0(void* q);
bool FUN_140717c60(void* q);
void FUN_1401125e0(void* manager, void* r, void* d0, float f, void* d0b, float f2, void (*callback)(), void* self);
void FUN_140e27f60();

class Object_140d7f8b0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual bool Slot192(void* arg);

    char pad08[0xb8 - 8];
    void* r;                    // 0xb8
    char padc0[0xd0 - 0xc0];
    char d0[0x30];              // 0xd0
    char pad100[0x300 - 0x100];
    void* p;                    // 0x300

    void FUN_140d7f8b0();
};

void Object_140d7f8b0::FUN_140d7f8b0()
{
    if (p && !Slot192(0) && !DAT_145a73360->IsBit1())
    {
        void* q = ((Target_140d7f8b0*)p)->q;
        if (q && r && !FUN_14071c7d0(q) && FUN_140717c60(q))
            FUN_1401125e0(DAT_1458cf080, r, d0, DAT_142d302a4, d0, DAT_142d302a4, FUN_140e27f60, this);
    }
}
}   // namespace f4m_140d7f8b0

// @f4 0x140d7ff20
namespace f4m_140d7ff20 {
// addr: 0x140d7ff20
// src: public symbols PC_PDB_2019 0x140d7ff20 (Actor::EvaluatePackageAfter3DLoaded)

class Calendar_140d7ff20 { public: float FUN_140d1dae0() const; };
extern Calendar_140d7ff20* DAT_1458d0ac0;   // calendar singleton
class AIProcess_140d7ff20 { public: void FUN_140e291d0(float afTime, bool abHigh); };   // SetLastTimeProcessed

struct BitFlags_140d7ff20 {
    uint32_t uiFlags;
    void Set(uint32_t auiMask, bool abSet) {
        if (abSet) uiFlags |= auiMask;
        else uiFlags &= ~auiMask;
    }
};

class Actor_140d7ff20 {
public:
    void FUN_140d7ff20(bool abResetAI);
    char pad000[0x2d0];
    BitFlags_140d7ff20 boolBits;            // 2d0
    char pad2d4[0x300 - 0x2d4];
    AIProcess_140d7ff20* currentProcess;    // 300
    char pad308[0x440 - 0x308];
    BitFlags_140d7ff20 boolFlags;           // 440
};

void Actor_140d7ff20::FUN_140d7ff20(bool abResetAI) {
    boolFlags.uiFlags |= 4;
    boolBits.Set(0x10000, true);
    boolBits.Set(0x20000, abResetAI);
    if (currentProcess)
        currentProcess->FUN_140e291d0(DAT_1458d0ac0->FUN_140d1dae0() - 1.0f, false);
}
}   // namespace f4m_140d7ff20

// @f4 0x140d7ffa0
namespace f4m_140d7ffa0 {
// Creates a pending message (type 0x1b) for an object, flags it and sends it, unless the
// object's state is too far along. Runs with the memory context set to 0x6d.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct Message {
    uint8_t unk00[0x20];
    uint32_t flags;  // +0x20
};

struct StateInfo {
    uint8_t unk00[0xdf];
    uint8_t state;   // +0xdf
};

Message* FUN_140717660(uint32_t type);
void FUN_14071c830(Message* message, int arg);

class Sender {
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V00a();
    virtual void V00b();
    virtual void V00c();
    virtual void V00d();
    virtual void V00e();
    virtual void V00f();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V01a();
    virtual void V01b();
    virtual void V01c();
    virtual void V01d();
    virtual void V01e();
    virtual void V01f();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V02a();
    virtual void V02b();
    virtual void V02c();
    virtual void V02d();
    virtual void V02e();
    virtual void V02f();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V03a();
    virtual void V03b();
    virtual void V03c();
    virtual void V03d();
    virtual void V03e();
    virtual void V03f();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V04a();
    virtual void V04b();
    virtual void V04c();
    virtual void V04d();
    virtual void V04e();
    virtual void V04f();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V05a();
    virtual void V05b();
    virtual void V05c();
    virtual void V05d();
    virtual void V05e();
    virtual void V05f();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V06a();
    virtual void V06b();
    virtual void V06c();
    virtual void V06d();
    virtual void V06e();
    virtual void V06f();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V07a();
    virtual void V07b();
    virtual void V07c();
    virtual void V07d();
    virtual void V07e();
    virtual void V07f();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V08a();
    virtual void V08b();
    virtual void V08c();
    virtual void V08d();
    virtual void V08e();
    virtual void V08f();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V09a();
    virtual void V09b();
    virtual void V09c();
    virtual void V09d();
    virtual void V09e();
    virtual void V09f();
    virtual void V0a0();
    virtual void V0a1();
    virtual void V0a2();
    virtual void V0a3();
    virtual void V0a4();
    virtual void V0a5();
    virtual void V0a6();
    virtual void V0a7();
    virtual void V0a8();
    virtual void V0a9();
    virtual void V0aa();
    virtual void V0ab();
    virtual void V0ac();
    virtual void V0ad();
    virtual void V0ae();
    virtual void V0af();
    virtual void V0b0();
    virtual void V0b1();
    virtual void V0b2();
    virtual void V0b3();
    virtual void V0b4();
    virtual void V0b5();
    virtual void V0b6();
    virtual void V0b7();
    virtual void V0b8();
    virtual void V0b9();
    virtual void V0ba();
    virtual void V0bb();
    virtual void V0bc();
    virtual void V0bd();
    virtual void V0be();
    virtual void V0bf();
    virtual void V0c0();
    virtual void V0c1();
    virtual void V0c2();
    virtual void V0c3();
    virtual void V0c4();
    virtual void V0c5();
    virtual void V0c6();
    virtual void V0c7();
    virtual void V0c8();
    virtual void V0c9();
    virtual void V0ca();
    virtual void V0cb();
    virtual void V0cc();
    virtual void V0cd();
    virtual void V0ce();
    virtual void V0cf();
    virtual void V0d0();
    virtual void V0d1();
    virtual void V0d2();
    virtual void V0d3();
    virtual void V0d4();
    virtual void V0d5();
    virtual void V0d6();
    virtual void V0d7();
    virtual void V0d8();
    virtual void V0d9();
    virtual void V0da();
    virtual void V0db();
    virtual void V0dc();
    virtual void V0dd();
    virtual void V0de();
    virtual void V0df();
    virtual void V0e0();
    virtual void V0e1();
    virtual void V0e2();
    virtual void V0e3();
    virtual void V0e4();
    virtual void V0e5();
    virtual void V0e6();
    virtual void V0e7();
    virtual void V0e8();
    virtual void V0e9();
    virtual void V0ea();
    virtual void V0eb();
    virtual void V0ec();
    virtual void V0ed();
    virtual void V0ee();
    virtual void V0ef();
    virtual void V0f0();
    virtual void V0f1();
    virtual void V0f2();
    virtual void V0f3();
    virtual void V0f4();
    virtual void V0f5();
    virtual void V0f6();
    virtual void V0f7();
    virtual void V0f8();
    virtual void V0f9();
    virtual void Send(Message* message, int arg, bool flag, uint8_t extra);  // +0x7d0
    uint8_t unk08[0x2f8];
    StateInfo* info;  // +0x300
    void Notify();
};

void FUN_140d7ffa0(Sender* self)
{
    ContextSave save(0x6d);
    StateInfo* info = self->info;
    if (info && info->state < 2) {
        Message* message = FUN_140717660(0x1b);
        message->flags |= 4;
        FUN_14071c830(message, 0);
        self->Send(message, 0, true, 0);
    }
    save.Restore();
}
}   // namespace f4m_140d7ffa0
