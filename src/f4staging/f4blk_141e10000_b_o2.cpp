// src/f4staging/f4blk_141e10000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <emmintrin.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x141e1b0d0
namespace f4m_141e1b0d0 {
void FUN_141e1b0e0(void*, void*, unsigned char);

void FUN_141e1b0d0(void* apArg1, void* apArg2)
{
    FUN_141e1b0e0(apArg1, apArg2, 1);
}
}   // namespace f4m_141e1b0d0

// @f4 0x141e1b900
namespace f4m_141e1b900 {
extern "C" __m128 DAT_143828670;

struct Cls_141e1b900 {
    uint8_t unk00[0x10];
    __m128 field_10;
    uint8_t unk20[8];
    uint32_t field_28;
};

extern "C" void FUN_141e1b900(Cls_141e1b900* self)
{
    __m128 v = DAT_143828670;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->field_10 = v;
    self->field_28 = 0;
}
}   // namespace f4m_141e1b900

// @f4 0x141e1bae0
namespace f4m_141e1bae0 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x408.  src: reasoned name
struct Owner {
    char unknown000[0x408];
    Member member;

    void FUN_141e1bae0(Arg* arg);
};

void FUN_141e1c300(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::FUN_141e1bae0(Arg* arg)
{
    Arg* copy = arg;
    FUN_141e1c300(&member, &copy);
}
}   // namespace f4m_141e1bae0

// @f4 0x141e1bb10
namespace f4m_141e1bb10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x408];
    unsigned char m408; // +0x408
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b11720(Object2*);

void FUN_141e1bb10(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m408;
    Object4* value8 = (Object4*)sub->m0;
    if (sub->m0 != 0)
    {
        Object4* value7 = (Object4*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = &sub->m0->m70;
            int value3 = sub->m10;
            Object4* cur = (Object4*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    Object5* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object4*)((uint8_t*)cur + 0x80);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        FUN_141b11720(sub);
        sub->m10 = 0;
        value8 = value7;
    }
}
}   // namespace f4m_141e1bb10

// @f4 0x141e1be40
namespace f4m_141e1be40 {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1  // src: reasoned from the collision visitor's return value
};
}

template <class T>
class NiPointer  // src: PC_PDB_2019 0x141e1be40
{
public:
    T* object;  // src: reasoned intrusive pointer storage
};

struct __declspec(align(16)) hknpCollisionResult  // src: PC_PDB_2019 0x141e1be40
{
    std::aligned_storage<0x60, 16>::type resultData;
};

class CFilter  // src: PC_PDB_2019 0x141d80640
{
public:
    unsigned int collisionLayerAndFlags;  // src: reasoned from the layer mask
};

class bhkNPCollisionObject  // src: PC_PDB_2019 0x141d80640
{
public:
    CFilter GetCollisionFilterInfo() const;  // src: PC_PDB_2019 0x141d80640
};

class bhkTrapListener  // src: PC_PDB_2019 0x141d6e910
{
public:
    virtual ~bhkTrapListener();
    virtual bool contactPointAddedCallback(const hknpCollisionResult& point);    // src: derived callbacks at 0x1406412a0
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& point);  // src: derived callbacks at 0x140641380
};

class bhkWorld  // src: PC_PDB_2019 0x141d6e910
{
public:
    std::aligned_storage<0x160, 16>::type worldData;
    bhkTrapListener* trapListener;  // src: reasoned from the contact callbacks
};

class hknpBSWorld  // src: PC_PDB_2019 0x141d83d90
{
public:
    std::aligned_storage<0x6d0, 16>::type physicsWorldData;
    bhkWorld* world;  // src: reasoned back pointer to the owning world
};

hknpBSWorld* FUN_141d7f860(bhkNPCollisionObject* collisionObject);

class bhkCharacterPointCollector  // src: PC_PDB_2019 0x141e1be40
{
public:
    enum bhkCollisionObjectState
    {
        kContactAdded,
        kContactRemoved
    };  // src: reasoned from the contact callbacks

    struct CollisionData
    {
        bhkCollisionObjectState eColState;
        hknpCollisionResult Point;
        NiPointer<bhkNPCollisionObject> spColObj;
    };

    struct CollisionHandlerFunc
    {
        BSContainer::ForEachResult operator()(CollisionData& arData);
    };
};

// Q14: Keep each address comparison local to the lookup that needs it.
template <class T>
inline bool HasAddress(T* pointer)
{
    const uintptr_t address = reinterpret_cast<uintptr_t>(pointer);
    const uintptr_t nullAddress = 0;
    return memcmp(&address, &nullAddress, sizeof(address)) != 0;
}

// src: PC_PDB_2019 0x141e1be40
BSContainer::ForEachResult bhkCharacterPointCollector::CollisionHandlerFunc::operator()(CollisionData& arData)
{
    hknpBSWorld* physicsWorld = FUN_141d7f860(arData.spColObj.object);
    bhkWorld* missingWorld;
    // Q14: Share the null representation between the world and listener lookups.
    memset(&missingWorld, 0, sizeof(missingWorld));
    bhkTrapListener* listener = reinterpret_cast<bhkTrapListener*>(missingWorld);
    bhkWorld* world = physicsWorld ? physicsWorld->world : missingWorld;

    if (HasAddress(world)) {
        const CFilter filter = arData.spColObj.object->GetCollisionFilterInfo();
        const unsigned int layer = filter.collisionLayerAndFlags & 0x7f;
        // src: modding community collision layer names
        const unsigned int trapLayer = 14;
        const unsigned int cloudTrapLayer = 16;
        if (layer == trapLayer || layer == cloudTrapLayer) {
            listener = world->trapListener;
        }

        if (HasAddress(listener)) {
            if (arData.eColState == kContactAdded) {
                listener->contactPointAddedCallback(arData.Point);
            } else if (arData.eColState == kContactRemoved) {
                listener->contactPointRemovedCallback(arData.Point);
            }
        }
    } else if (HasAddress(physicsWorld)) {
        arData.eColState = kContactRemoved;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_141e1be40

// @f4 0x141e1bfb0
namespace f4m_141e1bfb0 {
extern unsigned char DAT_142c4a948[];
int FUN_141b10d80(__int64, __int64, int, int);

int FUN_141e1bfb0(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr = *(__int64*)obj;
    unsigned int value = *(int*)((char*)ptr + 8);
    __int64 value2 = (__int64)&locals;
    __int64 value3 = ptr + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    unsigned int value4 = FUN_141b10d80(value3, value2, value, 8);
    if (value4 != -1) {
        ptr2 = *(__int64*)ptr + ((__int64)value4 << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = *(__int64*)((char*)obj2 + 0x70);
            ptr3 = *(__int64*)((char*)obj2 + 0x70);
            if (ptr3 != 0) {
                _InterlockedIncrement((long*)((char*)ptr3 + 8));
            }
            *(__int64*)ptr2 = ptr3;
        }
    }
    return 1;
}
}   // namespace f4m_141e1bfb0
