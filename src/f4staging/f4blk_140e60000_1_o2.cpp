// src/f4staging/f4blk_140e60000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "Actor.h"
#include "BSTArray.h"

// @f4 0x140e610f0
namespace f4m_140e610f0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e610f0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140e610f0

// @f4 0x140e61120
namespace f4m_140e61120 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e61120(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140e61120

// @f4 0x140e61140
namespace f4m_140e61140 {
struct Object;
struct Type1_e0;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

unsigned __int64 FUN_14047fc20(Object*, unsigned __int64, unsigned int);
void FUN_14023ec30(unsigned __int64, void*);

unsigned char FUN_140e61140(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis)
	{
	unsigned int v0 = apThis->u10;
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	if (!((unsigned char)(v0 >> 0xe) & 1))
	{
	if (apThis->pe0->u1a == 0x20)
	{
	unsigned __int64 r0 = FUN_14047fc20(apThis, auiArg1, v0 >> 0xe);
	if (r0)
	{
	FUN_14023ec30(auiArg1, &apThis);
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140e61140

// @f4 0x140e613c0
namespace f4m_140e613c0 {
extern uint8_t DAT_145ac7520[0x400];   // the cleared buffer
extern uint32_t DAT_145ac74d0;          // its count

// src: the function's name is not known. Clears the 0x400-byte buffer DAT_145ac7520 and its count DAT_145ac74d0.
void FUN_140e613c0()
{
    memset(DAT_145ac7520, 0, 0x400);
    DAT_145ac74d0 = 0;
}
}   // namespace f4m_140e613c0

// @f4 0x140e613f0
namespace f4m_140e613f0 {
extern uint8_t DAT_145ac7520[0x400];   // the cleared buffer
extern uint32_t DAT_145ac74d0;          // its count

// src: the function's name is not known. Clears the 0x400-byte buffer DAT_145ac7520 and its count DAT_145ac74d0.
void FUN_140e613f0()
{
    memset(DAT_145ac7520, 0, 0x400);
    DAT_145ac74d0 = 0;
}
}   // namespace f4m_140e613f0

// @f4 0x140e61420
namespace f4m_140e61420 {
struct MiddleHighProcessData
{
    char pad000[0x408];
    NiPoint3 LookAtLocation;
    char pad414[0x96];
    bool bLookAt;
};

struct ActorFlags
{
    unsigned int Flags;
};

struct Actor
{
    char pad00[0x10];
    unsigned int iFormFlags;
    char pad14[0x2bc];
    ActorFlags m_uFlags;
    char pad2d4[0x2c];
    void* pCurrentProcess;
};

struct PendingTrack
{
    Actor* pActor;
    MiddleHighProcessData* pData;
    NiPoint3 TargetLocation;

    PendingTrack& operator=(const PendingTrack& rhs)
    {
        pActor = rhs.pActor;
        pData = rhs.pData;
        TargetLocation.x = rhs.TargetLocation.x;
        TargetLocation.y = rhs.TargetLocation.y;
        TargetLocation.z = rhs.TargetLocation.z;
        return *this;
    }
};

extern float DAT_145ac7450[];
extern unsigned int DAT_145ac74d0;
extern BSSpinLock DAT_145ac7518;
extern PendingTrack DAT_145ac7520[];

// src: PC_PDB_2019 0x140e61420
namespace PendingHeadTrackQueue
{
    void Update(float afTime)
    {
        DAT_145ac7518.Lock();
        for (unsigned int i = 0; i < DAT_145ac74d0; )
        {
            float remaining = DAT_145ac7450[i] - afTime;
            if (!(remaining >= 0.0f))
            {
                MiddleHighProcessData* pData = DAT_145ac7520[i].pData;
                Actor* pActor = DAT_145ac7520[i].pActor;
                if (pData->bLookAt
                    && ((unsigned char)(pActor->m_uFlags.Flags >> 9) & 1) == 0
                    && ((unsigned char)(pActor->iFormFlags >> 21) & 1) == 0
                    && ((unsigned char)(pActor->m_uFlags.Flags >> 1) & 1) != 0
                    && pActor->pCurrentProcess != nullptr)
                {
                    pData->LookAtLocation = DAT_145ac7520[i].TargetLocation;
                }
                if (DAT_145ac74d0 > 1)
                {
                    DAT_145ac7450[i] = DAT_145ac7450[DAT_145ac74d0 - 1];
                    DAT_145ac7520[i] = DAT_145ac7520[DAT_145ac74d0 - 1];
                }
                --DAT_145ac74d0;
            }
            else
            {
                DAT_145ac7450[i] = remaining;
                ++i;
            }
        }
        DAT_145ac7518.Unlock();
    }
}
}   // namespace f4m_140e61420

// @f4 0x140e615a0
namespace f4m_140e615a0 {
void FUN_140e615a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4aa);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2d0);
    if ((static_cast<uint8_t>((value2 >> 9)) & 1) != 0) {
        return;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value3 >> 0x15)) & 1) != 0) {
        return;
    }
    if ((static_cast<uint8_t>((value2 >> 1)) & 1) == 0) {
        return;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
    if (value4 == 0) {
        return;
    }
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x408) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg3 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40c) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x410) = value9;
    return;
}
}   // namespace f4m_140e615a0

// @f4 0x140e61600
namespace f4m_140e61600 {
struct MiddleHighProcessData {
	char unk000[0x408];
	NiPoint3 LookAtLocation;
	char unk414[0x96];
	bool bLookAt;
};

struct PendingTrackStaticData {
	Actor* pActor;
	MiddleHighProcessData* pData;
	NiPoint3 TargetLocation;
};

extern unsigned int DAT_145ac74d0;
extern BSSpinLock DAT_145ac7518;
extern float DAT_145ac7450[32];
extern PendingTrackStaticData DAT_145ac7520[32];

namespace PendingHeadTrackQueue {
bool CheckPendingAndUpdateTarget(MiddleHighProcessData* apData, const NiPoint3& arTargetLocation);

// src: PC_PDB_2019 0x140e61600
void AddPending(float afTime, Actor* apActor, MiddleHighProcessData* apData, const NiPoint3& arTargetLocation)
{
	DAT_145ac7518.Lock();
	if (DAT_145ac74d0 == 32) {
		if (apData->bLookAt) {
			unsigned int uiFlags = *(unsigned int*)apActor->m_uFlags;
			if (!(bool)((uiFlags >> 9) & 1) && !(bool)((apActor->iFormFlags >> 21) & 1) && (bool)((uiFlags >> 1) & 1) && apActor->pCurrentProcess)
				apData->LookAtLocation = arTargetLocation;
		}
	} else if (!CheckPendingAndUpdateTarget(apData, arTargetLocation)) {
		DAT_145ac7450[DAT_145ac74d0] = afTime;
		DAT_145ac7520[DAT_145ac74d0].pActor = apActor;
		DAT_145ac7520[DAT_145ac74d0].pData = apData;
		DAT_145ac7520[DAT_145ac74d0].TargetLocation = arTargetLocation;
		++DAT_145ac74d0;
	}
	DAT_145ac7518.Unlock();
}
}
}   // namespace f4m_140e61600

// @f4 0x140e61740
namespace f4m_140e61740 {
// addr: 0x140e61740
// src: PC_PDB_2019 0x140e61740
// src: reasoned from the global count, the entry array and the order array

struct MiddleHighProcessData;

struct HeadTrackPoint_140e61740 {
    float x;
    float y;
    float z;
    HeadTrackPoint_140e61740& operator=(const HeadTrackPoint_140e61740& a)
    {
        x = a.x;
        y = a.y;
        z = a.z;
        return *this;
    }
};

struct PendingHeadTrackEntry_140e61740 {
    void* ptr00;
    MiddleHighProcessData* data;
    HeadTrackPoint_140e61740 point;
};

extern uint32_t DAT_145ac74d0;
extern PendingHeadTrackEntry_140e61740 DAT_145ac7520[32];
extern uint32_t DAT_145ac7450[32];

void FUN_140e61740(MiddleHighProcessData* apData)
{
    uint32_t count = DAT_145ac74d0;
    uint32_t i = 0;
    if (count == 0)
        return;
    do {
        if (DAT_145ac7520[i].data == apData) {
            if (count > 1) {
                DAT_145ac7450[i] = DAT_145ac7450[count - 1];
                PendingHeadTrackEntry_140e61740& last = DAT_145ac7520[count - 1];
                DAT_145ac7520[i] = last;
            }
            --count;
            i = count;
        }
        ++i;
    } while (i < count);
    DAT_145ac74d0 = count;
}
}   // namespace f4m_140e61740

// @f4 0x140e61800
namespace f4m_140e61800 {
extern void FUN_140f3fe10(void* saveStream, void* stream);
extern void FUN_140f3fe30(void* saveStream);
extern void FUN_142519600(void* source, void* saveStream);
extern void FUN_140d0a110(void* stream, uint32_t newSize);
extern void FUN_140d09aa0(void* stream, void* handle, int flags);

// Write stream carrying a byte buffer: data at +8, byte capacity at +0x10,
// current byte count at +0x14.  src: reasoned name.
struct WriteStream
{
    void* vtable;       // +0x00
    char* data;         // +0x08
    uint32_t capacity;  // +0x10
    uint32_t size;      // +0x14
};

// The path object being saved: a float at +0x24 and a trailing handle.
// src: reasoned name.
struct PathSource
{
    char reserved[0x24]; // +0x00
    float value;         // +0x24
    void* handle;        // +0x28
};

// The temporary save-game stream wrapper.  src: reasoned name.
struct SaveStream
{
    void* vtable; // +0x00
    void* stream; // +0x08
};

void FUN_140e61800(PathSource* source, WriteStream* stream)
{
    SaveStream local;
    FUN_140f3fe10(&local, stream);
    FUN_142519600(source, &local);

    uint32_t newSize = stream->size + 4;
    float value = source->value;
    if (newSize > stream->capacity)
        FUN_140d0a110(stream, newSize);

    *(float*)(stream->data + stream->size) = value;
    stream->size = newSize;

    FUN_140d09aa0(stream, source->handle, 0);
    FUN_140f3fe30(&local);
}
}   // namespace f4m_140e61800

// @f4 0x140e61930
namespace f4m_140e61930 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_140e61930 {
    uint8_t unk00[0x30];
    Node_140e61930* next;
};

struct List_140e61930 {
    Node_140e61930* head;
};

extern "C" void FUN_140e61930(List_140e61930* self)
{
    Node_140e61930* node = self->head;
    if (node != nullptr) {
        do {
            Node_140e61930* cur = node;
            node = node->next;
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, cur, false);
        } while (node != nullptr);
        self->head = node;
    } else {
        self->head = nullptr;
    }
}
}   // namespace f4m_140e61930

// @f4 0x140e61af0
namespace f4m_140e61af0 {
extern "C" void FUN_140d06e20(void* self, void* src, uint32_t size, uint32_t align);
extern "C" void FUN_140e8f200(void* dest, void* src);
extern "C" void FUN_140009f10(void* dest, void* src);

extern "C" void FUN_140e61af0(void* self, void* src)
{
    FUN_140d06e20(src, self, 4, 4);
    FUN_140d06e20(src, reinterpret_cast<uint8_t*>(self) + 4, 12, 4);
    FUN_140e8f200(reinterpret_cast<uint8_t*>(self) + 0x10, src);
    FUN_140009f10(src, reinterpret_cast<uint8_t*>(self) + 0x14);
}
}   // namespace f4m_140e61af0
