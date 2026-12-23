// src/f4staging/f4blk_140d80000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "Setting.h"

// @f4 0x140d864d0
namespace f4m_140d864d0 {
struct CachedValues {
    enum { kRadiusCached = 1 };

    float radius;
    char unknown04[0x28];
    unsigned int flags;
};

class AIProcess {
public:
    CachedValues* CachedState() const {
        return *reinterpret_cast<CachedValues* const*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};

class Actor {
public:
    float GetRadius() const;
    float CalculateCachedRadius() const;

private:
    const AIProcess* CurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300);
    }
};

// src: PC_PDB_2019 0x140d864d0
float Actor::GetRadius() const {
    const AIProcess* process = CurrentProcess();
    const CachedValues* values = process ? process->CachedState() : nullptr;
    if (values && (static_cast<unsigned char>(~values->flags) & CachedValues::kRadiusCached) == 0) {
        return values->radius;
    }
    return CalculateCachedRadius();
}
}   // namespace f4m_140d864d0

// @f4 0x140d86500
namespace f4m_140d86500 {
struct CachedValues {
    float radius;
    float width;
    char unknown08[0x24];
    enum { kWidthCachedBit = 1 };
    unsigned int flags;
};

class AIProcess {
public:
    const CachedValues* CachedState() const {
        return *reinterpret_cast<CachedValues* const*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};

class Actor {
public:
    float GetPathingRadius() const;
    float CalculateCachedWidth() const;

private:
    const AIProcess* CurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300);
    }
};

// src: PC_PDB_2019 0x140d86500
float Actor::GetPathingRadius() const
{
    const AIProcess* process = CurrentProcess();
    const CachedValues* values = process ? process->CachedState() : nullptr;
    const bool widthCached = values && (static_cast<unsigned char>(~(values->flags >> CachedValues::kWidthCachedBit)) & 1) == 0;
    const float width = widthCached ? values->width : CalculateCachedWidth();
    return width * 0.5f + 5.0f;
}
}   // namespace f4m_140d86500

// @f4 0x140d86550
namespace f4m_140d86550 {
extern "C" float FUN_1403f8540(void* self);

struct FUN_140d86550_Struct {
    uint8_t unk00[0x418];
    void* unk418;
};

extern "C" float FUN_140d86550(FUN_140d86550_Struct* self)
{
    void* p = self->unk418;
    if (p != nullptr) {
        float scale = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x1CC);
        return FUN_1403f8540(self) * scale;
    }
    return 0.0f;
}
}   // namespace f4m_140d86550

// @f4 0x140d86590
namespace f4m_140d86590 {
// src: PC_PDB_2019 0x140d86590 (declaration types; members are read and written at byte offsets)

float FUN_140db0b80(uint8_t*);

struct Acc58_uint64_t_140d86590 {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

float FUN_140d86590(uint8_t* a0)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(a0 + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t_140d86590*)(*(uint64_t*)(a0 + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(~(uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) >> (uint8_t)0x1)) & (uint8_t)0x1) == (uint8_t)0x0)) {
            return *(float*)((uint8_t*)(uint8_t*)v0 + 0x4);
        } else {
            return FUN_140db0b80(a0);
        }
    } else {
        return FUN_140db0b80(a0);
    }
}
}   // namespace f4m_140d86590

// @f4 0x140d865d0
namespace f4m_140d865d0 {
// src: PC_PDB_2019 0x140d865d0 (declaration types; members are read and written at byte offsets)

float FUN_140db0b80(uint8_t*);

struct Acc58_uint64_t_140d865d0 {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

float FUN_140d865d0(uint8_t* a0)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(a0 + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t_140d865d0*)(*(uint64_t*)(a0 + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(~(uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) >> (uint8_t)0x1)) & (uint8_t)0x1) == (uint8_t)0x0)) {
            return *(float*)((uint8_t*)(uint8_t*)v0 + 0x4);
        } else {
            return FUN_140db0b80(a0);
        }
    } else {
        return FUN_140db0b80(a0);
    }
}
}   // namespace f4m_140d865d0

// @f4 0x140d86610
namespace f4m_140d86610 {
void FUN_140d866a0();

void FUN_140d86610(void)
{
    FUN_140d866a0();
    return;
}
}   // namespace f4m_140d86610

// @f4 0x140d86620
namespace f4m_140d86620 {
// src: PC_PDB_2019 0x140d86620 0x140def560 0x140debe00
class CachedValues {
public:
    enum Flags { CVF_LENGTH = 4 };

    float fCachedRadius;
    float fCachedWidth;
    float fCachedLength;
    char pad[0x20];
    unsigned int iFlags;

    bool IsDirty(Flags which) const { return (iFlags & which) == 0; }
};

class AIProcess {
    char pad[0x58];
    CachedValues* pCachedValues;

public:
    CachedValues* QCachedValues() const { return pCachedValues; }
};

class Actor {
    char pad[0x300];
    AIProcess* pCurrentProcess;

public:
    float CalculateCachedLength() const;
    float GetLength() const;
};

float Actor::GetLength() const {
    const CachedValues* values = pCurrentProcess ? pCurrentProcess->QCachedValues() : 0;
    return values && !values->IsDirty(CachedValues::CVF_LENGTH)
        ? values->fCachedLength
        : CalculateCachedLength();
}
}   // namespace f4m_140d86620

// @f4 0x140d86660
namespace f4m_140d86660 {
struct CachedValues
{
    uint8_t pad0[0xc];
    float m0c; // +0xc
    uint8_t pad1[0x1c];
    uint32_t m2c; // +0x2c
};

struct AIProcess
{
    uint8_t pad0[0x58];
    CachedValues* pCachedValues; // +0x58

    CachedValues* QCachedValues() const; // src: PDB 1.10.155
};

inline CachedValues* AIProcess::QCachedValues() const
{
    return pCachedValues;
}

struct Actor
{
    uint8_t pad0[0x300];
    AIProcess* pCurrentProcess; // +0x300
};

float FUN_140db0d00(const Actor* apThis);

float FUN_140d86660(const Actor* apThis)
{
    CachedValues* values = apThis->pCurrentProcess ? apThis->pCurrentProcess->QCachedValues() : NULL;
    if (values != 0)
    {
        uint8_t flag = (uint8_t)(values->m2c >> 0xf);
        flag = ~flag;
        if ((flag & 1) == 0)
            return values->m0c;
    }
    return FUN_140db0d00(apThis);
}
}   // namespace f4m_140d86660

// @f4 0x140d86820
namespace f4m_140d86820 {
// addr: 0x140d86820
// src: public symbol name, PC_PDB_2019 0x140d86820

extern "C" {
extern const float DAT_142c4b1c8;
extern const float DAT_142c5442c;
}

struct BSFixedString_140d86820 { void* pData; };

struct MovementTypeData_140d86820
{
	BSFixedString_140d86820 TypeName;
	float Speeds[7][4];
	float fFloatHeight;
	float fFlightAngleGain;
};


struct AIProcess_140d86820
{
	char pad0[0xdf];
	unsigned char ucProcessLevel;
};

struct Actor_140d86820;

struct ActorVTable_140d86820
{
	char pad0[0x2d0];
	bool (*DoesFloat)(const Actor_140d86820* pActor);
};

struct Actor_140d86820
{
	ActorVTable_140d86820* vtbl;
	char pad1[0x300 - sizeof(void*)];
	AIProcess_140d86820* pCurrentProcess;
	char pad2[0x418 - 0x308];
	void* pRace;

	float GetFloatHeight() const;
};

extern "C" {
void FUN_141b41ca0(void* pString);
void FUN_141b41e60(void* pString);
bool FUN_140e47980(AIProcess_140d86820* pProcess, MovementTypeData_140d86820* pData);
void* FUN_140db7eb0(const Actor_140d86820* pActor);
bool FUN_1406029d0(void* pRace, const void* pMovement, MovementTypeData_140d86820* pData);
void FUN_140dc3cd0(const Actor_140d86820* pActor, MovementTypeData_140d86820* pData);
}

float FUN_140d86820(const Actor_140d86820* self)
{
	float height = 0.0f;
	if (self->vtbl->DoesFloat(self))
	{
		MovementTypeData_140d86820 movementType;
		FUN_141b41ca0(&movementType.TypeName);
		for (int i = 0; i < 7; ++i)
			for (int j = 0; j < 4; ++j)
				movementType.Speeds[i][j] = 0.0f;
		movementType.fFlightAngleGain = DAT_142c5442c;
		movementType.fFloatHeight = 0.0f;

		AIProcess_140d86820* process = self->pCurrentProcess;
		if (process && FUN_140e47980(process, &movementType))
		{
			height = movementType.fFloatHeight;
		}
		else
		{
			process = self->pCurrentProcess;
			unsigned int level = 1;
			if (process)
				level = process->ucProcessLevel;
			if (process && level == 0)
			{
				const void* movement = FUN_140db7eb0(self);
				if (movement && self->pRace && FUN_1406029d0(self->pRace, movement, &movementType))
					FUN_140dc3cd0(self, &movementType);
				height = movementType.fFloatHeight;
			}
			else
				height = DAT_142c4b1c8;
		}
		FUN_141b41e60(&movementType.TypeName);
	}
	return height;
}
}   // namespace f4m_140d86820

// @f4 0x140d86eb0
namespace f4m_140d86eb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct StackObj30
{
    uint8_t m0;
    uint8_t m0_hi; // +0x0
    unsigned char m2; // +0x2
};

float FUN_140e72980(void*, void*);

bool FUN_140d86eb0(Object* apArg1)
{
    StackObj30 tmp;
    if (apArg1->m300 != 0)
    {
        void* value = apArg1->m300;
        tmp.m0 = 0x1; tmp.m0_hi = 0x0;
        tmp.m2 = 0;
        if (FUN_140e72980(value, &tmp) > 0.0f)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140d86eb0

// @f4 0x140d86f00
namespace f4m_140d86f00 {
float FUN_140d86f30(uint64_t, uint64_t, uint64_t, uint32_t);

bool FUN_140d86f00(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4)
{
    const float callResult151 = FUN_140d86f30(arg1, arg2, arg3, 0);
    return callResult151 >= arg4;
}
}   // namespace f4m_140d86f00

// @f4 0x140d86fd0
namespace f4m_140d86fd0 {
// addr: 0x140d86fd0

extern SettingT<GameSettingCollection> fActorDefaultTurningSpeed;
extern SettingT<GameSettingCollection> DAT_14371b688;

struct MaxSpeeds_140d86fd0 {
    float afSpeeds[7][4];
};

class ActorState_140d86fd0 {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual bool DoGetCurrentMaxSpeeds(MaxSpeeds_140d86fd0& arSpeeds) const;

    unsigned int uiFlags1;
};

class Actor_140d86fd0 {
public:
    char pad000[0x128];
    ActorState_140d86fd0 kState;
};

// src: public symbol name, PC_PDB_2019 0x140d86fd0
// Actor::GetTurningSpeed
float FUN_140d86fd0(const Actor_140d86fd0& arActor) {
    MaxSpeeds_140d86fd0 maxSpeeds;
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            maxSpeeds.afSpeeds[i][j] = 0.0f;
        }
    }
    const ActorState_140d86fd0& rState = arActor.kState;
    if (rState.DoGetCurrentMaxSpeeds(maxSpeeds)) {
        return maxSpeeds.afSpeeds[6][1] > maxSpeeds.afSpeeds[6][2] ? maxSpeeds.afSpeeds[6][1] : maxSpeeds.afSpeeds[6][2];
    }
    unsigned int uiFlyState = (rState.uiFlags1 >> 14) & 7;
    if (uiFlyState == 0 || uiFlyState == 5) {
        return fActorDefaultTurningSpeed.uValue.f;
    }
    return DAT_14371b688.uValue.f;
}
}   // namespace f4m_140d86fd0
