// src/f4staging/f4blk_1410b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1410b1680
namespace f4m_1410b1680 {
struct Type_1458e0ad8;

struct Type_1458e0ad8
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type_1458e0ad8* DAT_1458e0ad8;

unsigned __int64 FUN_1410b1680()
{

	return DAT_1458e0ad8->u290 & 0xfffffffffe2faecf;
}
}   // namespace f4m_1410b1680

// @f4 0x1410b16a0
namespace f4m_1410b16a0 {
struct Type_1458e0ad8;

struct Type_1458e0ad8
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type_1458e0ad8* DAT_1458e0ad8;
void FUN_1410b8e40(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1410b16a0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	FUN_1410b8e40(auiArg0, auiArg1, auiArg2, DAT_1458e0ad8->u290 & 0xfffffffffe2faecf, auiArg3, auiArg4, auiArg5);
}
}   // namespace f4m_1410b16a0

// @f4 0x1410b16f0
namespace f4m_1410b16f0 {
// Line-of-sight style query: runs the pick FUN_1410b8e40 with the global collision filter (minus a fixed set of
// layers) and reports success when it hits nothing in the way or when what it hit is the target itself.

struct CollisionSettings
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t filterMask;  // 290
};

extern CollisionSettings* DAT_1458e0ad8;

struct PickQuery
{
	bool FUN_1410b8e40(void* a_from, void* a_to, uint64_t a_filter, void* a_extra, void** a_hit, void* a_options);
	bool FUN_1410b16f0(void* a_target, void* a_from, void* a_to, void* a_extra, void** a_hit, void* a_options);
};

bool PickQuery::FUN_1410b16f0(void* a_target, void* a_from, void* a_to, void* a_extra, void** a_hit, void* a_options)
{
	void* hit = 0;
	return FUN_1410b8e40(a_from, a_to, DAT_1458e0ad8->filterMask & ~0x1D05130ull, a_extra, a_hit ? a_hit : &hit,
	                     a_options) ||
	       (a_hit ? *a_hit == a_target : hit == a_target);
}
}   // namespace f4m_1410b16f0

// @f4 0x1410b17b0
namespace f4m_1410b17b0 {
struct Type_1458e0ad8;

struct Type_1458e0ad8
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type_1458e0ad8* DAT_1458e0ad8;
void FUN_1410b8e40(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1410b17b0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_1410b8e40(0, auiArg0, auiArg1, DAT_1458e0ad8->u290 & 0xffffffffbe2faecf, auiArg2, auiArg3, auiArg4);
}
}   // namespace f4m_1410b17b0

// @f4 0x1410b1cf0
namespace f4m_1410b1cf0 {
// src: PC_PDB_2019 0x1410b1cf0
extern float DAT_145ac7a08; // current AI time

struct AITimeStamp_1410b1cf0
{
    float fTime;
};

static inline float GetElapsed_1410b1cf0(AITimeStamp_1410b1cf0 aTime) { return DAT_145ac7a08 - aTime.fTime; }

class DetectionState
{
public:
    virtual ~DetectionState();
    virtual void DeleteThis();
    long m_uiRefCount;
    char pad0c[0x3c];
    AITimeStamp_1410b1cf0 kLOSTime; // +0x48
    char pad4c[4];
    unsigned int uiFlags;           // +0x50
    bool GetLOS() const { return (uiFlags >> 3) & 1; }
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() { if (_InterlockedDecrement(&m_uiRefCount) == 0) DeleteThis(); }
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class Actor : public TESObjectREFR
{
public:
    DetectionState* GetDetectionState(Actor* apTarget);
};

class CombatUtilities
{
public:
    static bool CalculateLOS(Actor* apActor, TESObjectREFR* apTarget, const NiPoint3& arFrom, const NiPoint3& arTo, int aiLOSFlags) throw();
    static bool CheckLOS(Actor& arActor, Actor& arTarget);
};

bool CombatUtilities::CheckLOS(Actor& arActor, Actor& arTarget)
{
    bool bLOS;
    DetectionState* pState = arActor.GetDetectionState(&arTarget);
    NiPointer<DetectionState> spState = pState;
    if (!pState || GetElapsed_1410b1cf0(pState->kLOSTime) >= 2.0f)
        bLOS = CalculateLOS(&arActor, &arTarget, arActor.data.Location, arTarget.data.Location, -1);
    else
        bLOS = pState->GetLOS();
    return bLOS;
}
}   // namespace f4m_1410b1cf0

// @f4 0x1410b1e70
namespace f4m_1410b1e70 {
struct FoundFlag {
    bool* found;
};

struct FoundVisitor {
    FoundFlag* flag;
};

struct FormList;
void FUN_1410bd990(FormList* list, uint8_t formType, FoundVisitor* visitor);

struct Owner {
    bool FUN_1410b1da0();
    bool FUN_1410b1e70();

    uint8_t unk000[0x300];
    FormList* list;
};

// Returns whether a matching entry exists.
bool Owner::FUN_1410b1e70() {
    bool found = false;
    if (list) {
    FoundFlag flag;
    flag.found = &found;
    FoundVisitor visitor;
    visitor.flag = &flag;
    FUN_1410bd990(list, 0x2b, &visitor);
    if (found) {
        return found;
    }
    return FUN_1410b1da0() ? true : found;
    }
    return false;
}
}   // namespace f4m_1410b1e70
