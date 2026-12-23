// src/f4staging/f4blk_1411f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411f9020
namespace f4m_1411f9020 {
extern "C" float FUN_1411dad10(int a);

int FUN_1411f9020(float a) {
    for (int i = 5; i >= 1; --i) {
        if (a >= FUN_1411dad10(i))
            return i;
    }
    return 0;
}
}   // namespace f4m_1411f9020

// @f4 0x1411f9070
namespace f4m_1411f9070 {
extern float DAT_1438aa420;
extern float DAT_1438aa408;

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class ActorState {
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
    virtual float GetBoundRadius() const;
    uint8_t pad[16];
};

class Actor {
public:
    bool IsQuadruped() const;

    uint8_t pad0[0xd0];
    NiPoint3 location;
    uint8_t pad1[0x128 - 0xdc];
    ActorState actorState;
    uint8_t pad2[1168 - 0x128 - sizeof(ActorState)];
};

namespace ActorUtils {
    float GetActorBoundLocation(const Actor& arActor, NiPoint3& arOut);
}

class BSPathingAvoidNode {
public:
    enum AVOID_NODE_TYPE {
        TYPE_2 = 2
    };

    BSPathingAvoidNode(const NiPoint3& p1, float radius, float cost, AVOID_NODE_TYPE type)
        : Point1(p1), fRadius(radius), fCost(cost), eType(type) {}

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

class CombatPathUtilities {
public:
    static BSPathingAvoidNode CreateActorAvoidNode(const Actor& arActor, float afAvoidNodeCost);
};

// src: PC_PDB_2019 0x1411f9070
BSPathingAvoidNode CombatPathUtilities::CreateActorAvoidNode(const Actor& arActor, float afAvoidNodeCost) {
    NiPoint3 actorLocation = arActor.location;
    float fRadius = arActor.IsQuadruped()
        ? ActorUtils::GetActorBoundLocation(arActor, actorLocation)
        : arActor.actorState.GetBoundRadius();

    float cost = (afAvoidNodeCost >= 0.0f) ? afAvoidNodeCost : DAT_1438aa420;
    return BSPathingAvoidNode(actorLocation, DAT_1438aa408 + fRadius, cost, BSPathingAvoidNode::TYPE_2);
}
}   // namespace f4m_1411f9070

// @f4 0x1411f9150
namespace f4m_1411f9150 {
float FUN_140d864d0(void* object);

float FUN_1411f9150(void* first, void* second, float offset)
{
    float firstValue = FUN_140d864d0(first);
    float total = firstValue + offset;
    float secondValue = FUN_140d864d0(second);
    return secondValue + total;
}
}   // namespace f4m_1411f9150

// @f4 0x1411f91a0
namespace f4m_1411f91a0 {
struct MemoryManager;

extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern "C" uint8_t DAT_1465948e0;

struct Request_1411f91a0 {
    long refCount;                  
};

extern "C" void FUN_14249c4f0(Request_1411f91a0* request);
void FUN_141b0f450(MemoryManager*, int32_t*);
extern "C" void FUN_141b0f2e0(uint64_t* heap, Request_1411f91a0* object, int mode);

static inline void ReleaseRequest_1411f91a0(Request_1411f91a0* request)
{
    if (request && _InterlockedDecrement(reinterpret_cast<long*>(&request->refCount)) == 0) {
        FUN_14249c4f0(request);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<MemoryManager*>(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), reinterpret_cast<int32_t*>(&DAT_1438cce00));
        FUN_141b0f2e0(reinterpret_cast<uint64_t*>(&DAT_1438cc980), request, 0);
    }
}

struct Item_1411f91a0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual float unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual bool unk38(Request_1411f91a0** out) = 0;
};

struct Inner_1411f91a0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual Item_1411f91a0* unk18(void* key) = 0;
};

struct Wrapper_1411f91a0 {
    Inner_1411f91a0* inner;         
};

struct Dest_1411f91a0 {
    void* unk00;                    
    float value;                    
};

struct StoredValue_1411f91a0 {
    Request_1411f91a0* request;     
    float value;                    
};

extern "C" Wrapper_1411f91a0* FUN_140dadbf0(void* provider, Dest_1411f91a0* dest);
extern "C" void FUN_14000d7d0(Dest_1411f91a0* dest, const StoredValue_1411f91a0* value);

bool FUN_1411f91a0(void* provider, Dest_1411f91a0* dest)
{
    bool changed = false;
    Request_1411f91a0* request = 0;
    Wrapper_1411f91a0* wrapper = FUN_140dadbf0(provider, dest);
    Item_1411f91a0* item = wrapper->inner->unk18(&DAT_1465948e0);
    if (item != 0 && item->unk38(&request))
    {
        float value = item->unk18();
        StoredValue_1411f91a0 stored;
        stored.request = request;
        if (stored.request)
            _InterlockedIncrement(reinterpret_cast<long*>(&stored.request->refCount));
        Request_1411f91a0* held = stored.request;
        stored.value = value;
        FUN_14000d7d0(dest, &stored);
        dest->value = value;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            Request_1411f91a0* toRelease = stored.request;
            FUN_14249c4f0(toRelease);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(reinterpret_cast<MemoryManager*>(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), reinterpret_cast<int32_t*>(&DAT_1438cce00));
            FUN_141b0f2e0(reinterpret_cast<uint64_t*>(&DAT_1438cc980), toRelease, 0);
        }
        changed = true;
    }
    ReleaseRequest_1411f91a0(request);
    return changed;
}
}   // namespace f4m_1411f91a0

// @f4 0x1411f96f0
namespace f4m_1411f96f0 {
// Counter block reached through the owner's data.
struct CountBlock
{
    uint8_t pad00[0x30];
    uint32_t count;  // 0x30
};

// Data with a counter block at 0x40.
struct OwnerData
{
    uint8_t pad00[0x40];
    CountBlock* counts;  // 0x40
};

// Packed flag word handed to the query.
struct QueryFlags
{
    uint64_t bits;

    bool IsRequested() const { return (bits >> 15) & 1; }
    bool IsForced() const { return (bits >> 34) & 1; }
};

struct QueryOwner
{
    uint8_t pad000[0x328];
    OwnerData* data;  // 0x328

    bool FUN_1411f96f0(QueryFlags flags);
};

bool FUN_1403f4d70(QueryOwner* owner);

// True when requested and either forced or the owner has more than one entry and passes its own check.
bool QueryOwner::FUN_1411f96f0(QueryFlags flags)
{
    if (flags.IsRequested() && (flags.IsForced() || (data && data->counts->count > 1 && FUN_1403f4d70(this))))
        return true;
    return false;
}
}   // namespace f4m_1411f96f0

// @f4 0x1411f9740
namespace f4m_1411f9740 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xa0];
	unsigned int ua0;
};

unsigned char FUN_14249dde0(Type1_0*);

unsigned char FUN_1411f9740(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	if (v0->ua0 >= 2)
	{
	unsigned char r0 = FUN_14249dde0(v0);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1411f9740

// @f4 0x1411f9be0
namespace f4m_1411f9be0 {
extern "C" void FUN_140f3fe10(void* self);
extern "C" void FUN_140f3fe30(void* self);

struct VTable_1411f9be0 {
    void* unk00;
    void (*unk08)(void* self, float value);
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void (*unk68)(void* self, void* arg);
};

struct Obj_1411f9be0 {
    uint32_t unk00;
    uint32_t unk04;
    float unk08;
};

extern "C" void FUN_1411f9be0(Obj_1411f9be0* self)
{
    uint64_t local[2];
    FUN_140f3fe10(local);
    VTable_1411f9be0* vt = *reinterpret_cast<VTable_1411f9be0**>(local);
    vt->unk68(local, self);
    vt = *reinterpret_cast<VTable_1411f9be0**>(local);
    vt->unk08(local, self->unk08);
    FUN_140f3fe30(local);
}
}   // namespace f4m_1411f9be0

// @f4 0x1411f9c30
namespace f4m_1411f9c30 {
extern "C" void FUN_140f3fa20(void* self);
extern "C" void FUN_140f3fa40(void* self);

struct FUN_1411f9c30_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void FUN_1411f9c30(FUN_1411f9c30_Struct* self)
{
    uint64_t obj[2];
    FUN_140f3fa20(&obj);
    void** vtable = *reinterpret_cast<void***>(&obj);
    reinterpret_cast<void(*)(void*, FUN_1411f9c30_Struct*)>(vtable[0x70 / 8])(&obj, self);
    vtable = *reinterpret_cast<void***>(&obj);
    reinterpret_cast<void(*)(void*, uint64_t*)>(vtable[1])(&obj, &self->unk08);
    FUN_140f3fa40(&obj);
}
}   // namespace f4m_1411f9c30
