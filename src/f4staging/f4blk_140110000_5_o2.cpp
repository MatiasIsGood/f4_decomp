// src/f4staging/f4blk_140110000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1401151e0
namespace f4m_1401151e0 {
class TESBoundObject {
public:
    char formData[0x1a];
    unsigned char formType;
};
class BGSHazard;
class TESWorldSpace;
class ActorCause;
class PlayerCharacter;
extern TESObjectREFR *DAT_145aa4388;
extern unsigned DAT_1438cce04;
extern NiPoint3 DAT_145c08da0;
template<int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned value;
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}
};
template<class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public H {};
class HandleManager;
template<class T, class M> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T *apPtr);
};
struct SpawnData {
    BGSHazard *pHazard;
    TESObjectCELL *pCell;
    NiPoint3 Location, ImpactNormal, ForwardVector;
    ActorCause *pActorCause;
    float fDuration, fRadius, fMagnitude;
    bool bMustSpawn, bPersistent, bIgnoreRadiusCheck;
    SpawnData()
        : pHazard(0), pCell(0), ImpactNormal(DAT_145c08da0), ForwardVector(DAT_145c08da0), pActorCause(0),
          fDuration(0.0f), fRadius(0.0f), fMagnitude(0.0f), bMustSpawn(false), bPersistent(false),
          bIgnoreRadiusCheck(false) {}
};
class Hazard : public TESObjectREFR {
public:
    static Hazard *Spawn(const SpawnData &arSpawnData);
};
extern TESObjectCELL *FUN_140066950(TESWorldSpace const *self, unsigned int auiKey);
extern TESWorldSpace *FUN_14040f290(TESObjectREFR *self);
static inline float FloorToFloat(float value) {
    float t = static_cast<float>(static_cast<int>(value));
    return value - t >= 0.0f ? t : t - 1.0f;
}
static __forceinline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apRef) {
    if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0)
        return BSPointerHandle<TESObjectREFR>();
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}
class TESDataHandler {
public:
    BSPointerHandle<TESObjectREFR> CreateHazardAtLocation(TESBoundObject *apObject, const NiPoint3 &aLocation,
                                                          TESObjectCELL *apInterior, TESWorldSpace *apWorld,
                                                          bool abForcePersist);
};

// src: PC_PDB_2019 0x1401151e0
BSPointerHandle<TESObjectREFR> TESDataHandler::CreateHazardAtLocation(TESBoundObject *apObject,
                                                                      const NiPoint3 &aLocation,
                                                                      TESObjectCELL *apInterior,
                                                                      TESWorldSpace *apWorld, bool abForcePersist) {
    Hazard *pHazard = 0;
    if (apObject && apObject->formType == 0x34) {
        TESObjectCELL *pCell;
        if (apWorld) {
            short x = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.x)) >> 12);
            short y = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.y)) >> 12);
            pCell = FUN_140066950(apWorld, (static_cast<unsigned>(x) << 16) | static_cast<unsigned short>(y));
            if (!pCell)
                FUN_14040f290(DAT_145aa4388);
        } else {
            pCell = apInterior;
        }
        if (pCell) {
            SpawnData spawnData;
            spawnData.pHazard = reinterpret_cast<BGSHazard *>(apObject);
            spawnData.pCell = pCell;
            spawnData.Location = aLocation;
            spawnData.bMustSpawn = true;
            spawnData.bPersistent = abForcePersist;
            pHazard = Hazard::Spawn(spawnData);
        }
    }
    return GetHandle(pHazard);
}
}   // namespace f4m_1401151e0

// @f4 0x140115390
namespace f4m_140115390 {
int64_t FUN_140115390(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  int value3;

  

  value1 = (int64_t *)(argument1 + 0xfb0);

  if (argument2 != 0) {

    for (; (value1 != (int64_t *)0x0 && (value2 = *value1, value2 != 0));

        value1 = (int64_t *)value1[1]) {

      value3 = _stricmp((const char*)(argument2), (const char*)(value2 + 0x70));

      if (value3 == 0) {

        return value2;

      }

    }

  }

  return 0;

}
}   // namespace f4m_140115390

// @f4 0x1401156a0
namespace f4m_1401156a0 {
extern BSSpinLock DAT_1458d31c0;

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_1401156a0
{
    explicit BSAutoLock_1401156a0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_1401156a0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Registry_1401156a0
{
    char pad00[0xfa0];
    uint32_t count;                   // 0xfa0
    char pad_fa4[0xff0 - 0xfa4];
    char table[0x21];                 // 0xff0
    uint8_t locked;                   // 0x1011

    void FUN_1401156a0(uint32_t id);
};

void FUN_1400b08a0(void* table, uint32_t* id) throw();

void Registry_1401156a0::FUN_1401156a0(uint32_t id)
{
    if (id != 0 && (id & 0xff000000) == 0xff000000 && locked == 0 && id < count && (id & 0xffffff) > 0x7ff)
    {
        BSAutoLock_1401156a0 guard(&DAT_1458d31c0);
        FUN_1400b08a0(table, &id);
    }
}
}   // namespace f4m_1401156a0

// @f4 0x140115740
namespace f4m_140115740 {
// TESDataHandler::GetNextID  // src: PC_PDB_2019 0x140115740

extern "C" BSSpinLock DAT_1458d31c0;
extern "C" void* DAT_145a73360;

void* FUN_140152c90(unsigned int aId);
bool FUN_140cde380(void* apGame, unsigned int aId);
bool FUN_140153090(unsigned int aId);

struct ReleasedIdArray {
    unsigned int* data;
    unsigned char pad[8];
    union {
        unsigned int count;
        volatile unsigned int vcount;
    };
};

class TESDataHandler {
public:
    unsigned int GetNextID();
private:
    unsigned char pad0[0xfa0];
    unsigned int iNextID;
    unsigned char pad1[0x4c];
    ReleasedIdArray releasedIds;
};

unsigned int TESDataHandler::GetNextID()
{
    unsigned int id = 0;
    DAT_1458d31c0.Lock();

    while (releasedIds.count != 0)
    {
        id = releasedIds.data[releasedIds.vcount - 1];
        if (FUN_140152c90(id) || FUN_140cde380(DAT_145a73360, id) || FUN_140153090(id))
            id = 0;
        else
            id = releasedIds.data[releasedIds.vcount - 1];
        --releasedIds.count;
        if (id == 0)
            continue;
        break;
    }

    if (id == 0)
    {
        for (;;)
        {
            id = iNextID;
            if (!FUN_140152c90(id) && !FUN_140cde380(DAT_145a73360, id) && !FUN_140153090(id))
            {
                id = iNextID;
                iNextID = id + 1;
                if ((iNextID & 0xffffff) >= 0x3fffff)
                    iNextID = (iNextID & 0xff000000) + 0x800;
                break;
            }
            ++iNextID;
            if ((iNextID & 0xffffff) >= 0x3fffff)
                iNextID = (iNextID & 0xff000000) + 0x800;
        }
    }

    DAT_1458d31c0.Unlock();
    return id;
}
}   // namespace f4m_140115740

// @f4 0x1401158c0
namespace f4m_1401158c0 {
extern "C" bool FUN_140129850(void* self);
extern "C" bool FUN_140131f80(void* self);
extern "C" uint32_t FUN_140126d40(void* self, void* other);
extern "C" uint8_t FUN_140126ce0(void* self, void* other);
extern "C" void FUN_1401304e0(void* self, uint8_t value);

struct Cls_1401158c0 {
    uint8_t unk00[0xfc0];
    uint8_t unk_fc0[0x10];
};

struct Obj_1401158c0 {
    uint8_t unk00[0x372];
    uint16_t unk_372;
};

extern "C" void FUN_1401158c0(Cls_1401158c0* self, Obj_1401158c0* obj)
{
    uint8_t* rbx = self->unk_fc0;
    if (FUN_140129850(rbx)) {
        return;
    }
    if (FUN_140131f80(obj)) {
        uint32_t v = FUN_140126d40(rbx, obj);
        FUN_1401304e0(obj, 0xfe);
        obj->unk_372 = static_cast<uint16_t>(v);
        return;
    }
    uint8_t v = FUN_140126ce0(rbx, obj);
    FUN_1401304e0(obj, v);
    obj->unk_372 = 0;
}
}   // namespace f4m_1401158c0

// @f4 0x140115940
namespace f4m_140115940 {
// The thread-local value at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int DAT_146a8c9c0;

// Updates the object's state.  src: reasoned name
extern "C" void FUN_140132170(void* self);

// The object.  src: reasoned name
struct Self
{
    char pad000[0xfb0];
};

// Runs the update under a temporary thread-local value.
// src: reasoned name
void FUN_140115940(Self* self)
{
    int old = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;

    FUN_140132170((char*)self + 0xfb0);

    DAT_146a8c9c0 = old;
}
}   // namespace f4m_140115940
