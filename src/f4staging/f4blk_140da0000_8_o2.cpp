// src/f4staging/f4blk_140da0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"

// @f4 0x140da87d0
namespace f4m_140da87d0 {
struct GameClock;

struct ActorLocation
{
    void* vtable;
    uint8_t locationState[0x2a];
    uint8_t flags;
};

extern GameClock* DAT_1458d0ac0;

int32_t FUN_140d1db40(GameClock* clock);
bool FUN_140480d10(Actor* actor, void* location);
ActorLocation* FUN_14047f420(Actor* actor);
bool FUN_14040ec60(Actor* actor);
void FUN_140380de0(uint32_t formId, int32_t updateTime);

void FUN_140da87d0(Actor* actor, int32_t updateTime)
{
    if (updateTime == -1)
    {
        actor->iLastSeenTime = FUN_140d1db40(DAT_1458d0ac0);
    }
    else
    {
        actor->iLastSeenTime = updateTime;
    }

    if (FUN_140480d10(actor, 0))
    {
        int32_t recordedTime = actor->iLastSeenTime;
        ActorLocation* location = FUN_14047f420(actor);
        if ((location && (location->flags & 1)) || !FUN_14040ec60(actor))
        {
            recordedTime = -1;
        }
        FUN_140380de0(actor->iFormID, recordedTime);
    }
}
}   // namespace f4m_140da87d0

// @f4 0x140da8850
namespace f4m_140da8850 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140da8850(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x134));
    uint32_t value2 = value1 >> 0x12;
    uint32_t value3 = value2 & 3;
    uint32_t value4 = value3 - 1;
    bool value5 = (value4 & 0xFFFFFFFD) == 0;
    return value5;
}
}   // namespace f4m_140da8850

// @f4 0x140da8ad0
namespace f4m_140da8ad0 {
extern "C" void* FUN_140e72d50(void* self);
extern "C" int FUN_1416a60d0(void* self);
extern "C" void* FUN_141721160(void* self, uint32_t id);

struct Cls_140da8ad0 {
    uint8_t unk00[0x300];
    void* unk300;
};

struct Cls_140da8ad0_inner {
    uint8_t unk00[0x2a0];
    uint8_t unk2a0[0x18];
    void* unk2b8;
};

extern "C" bool FUN_140da8ad0(Cls_140da8ad0* self)
{
    void* p = self->unk300;
    bool result = false;
    if (p != nullptr) {
        Cls_140da8ad0_inner* obj = static_cast<Cls_140da8ad0_inner*>(FUN_140e72d50(p));
        if (obj != nullptr) {
            void* a = obj->unk2b8;
            int id1 = FUN_1416a60d0(obj->unk2a0);
            void* r = FUN_141721160(a, static_cast<uint32_t>(id1));
            if (r != nullptr) {
                void* b = obj->unk2b8;
                int id2 = FUN_1416a60d0(obj->unk2a0);
                void* r2 = FUN_141721160(b, static_cast<uint32_t>(id2));
                void** vtbl = *reinterpret_cast<void***>(r2);
                int v = reinterpret_cast<int(*)(void*)>(vtbl[4])(r2);
                if (v == 2) {
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140da8ad0

// @f4 0x140da8e60
namespace f4m_140da8e60 {
struct Part;
int FUN_140e2a710(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int FUN_140da8e60();
};

// Hands the part on when there is one.
int Owner::FUN_140da8e60()
{
    if (part)
        return FUN_140e2a710(part);
    return 0;
}
}   // namespace f4m_140da8e60

// @f4 0x140da8e80
namespace f4m_140da8e80 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Result0
{
	char pad00[0x24];
	unsigned char u24;
};

Result0* FUN_140e2a710(unsigned __int64);

unsigned char FUN_140da8e80(Object* apThis)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	Result0* r0 = FUN_140e2a710(v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u24 == 0x1c)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140da8e80
