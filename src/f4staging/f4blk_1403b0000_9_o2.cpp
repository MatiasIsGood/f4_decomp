// src/f4staging/f4blk_1403b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <float.h>

// @f4 0x1403b9530
namespace f4m_1403b9530 {
struct Counted_1403b9530
{
    virtual void Unk00();
    virtual void Destroy();
    uint32_t refCount;      // 0x08
};

struct Item_1403b9530
{
    char pad00[0x20];
    Counted_1403b9530 counted;      // 0x20
};

void FUN_1403c4720(void* container) throw();
void FUN_1403f8eb0(Item_1403b9530* item) throw();
void FUN_1403f9030(Item_1403b9530* item, int arg) throw();

struct Container_1403b9530
{
    void FUN_1403b9530(bool flag);

    char pad00[0x70];
    Item_1403b9530** items;     // 0x70
    char pad78[0x80 - 0x78];
    int count;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0
};

void Container_1403b9530::FUN_1403b9530(bool flag)
{
    FUN_1403c4720(this);
    for (int i = count - 1; i >= 0; --i)
    {
        Item_1403b9530* item = items[i];
        if (item)
        {
            _InterlockedIncrement((long*)&item->counted.refCount);
            if (flag)
                FUN_1403f8eb0(item);
            else
                FUN_1403f9030(item, 0);
            Counted_1403b9530* c = &item->counted;
            if (((_InterlockedExchangeAdd((long*)&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }
    uint32_t expected = lock.lockCount;
    uint32_t n = expected - 1;
    if (0 == n)
    {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, n, expected);
    }
    else
    {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}
}   // namespace f4m_1403b9530

// @f4 0x1403b9cb0
namespace f4m_1403b9cb0 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& arOther) const
    {
        return NiPoint3(x + arOther.x, y + arOther.y, z + arOther.z);
    }

    NiPoint3 operator*(float afScalar) const
    {
        return NiPoint3(x * afScalar, y * afScalar, z * afScalar);
    }
};

extern const NiPoint3 DAT_145c08da0;

struct TESObjectCELL;

struct CalcMinMaxFunc
{
    TESObjectCELL* cell;
    uint32_t& processedRefCount;
    NiPoint3& minLocation;
    NiPoint3& maxLocation;

    CalcMinMaxFunc(TESObjectCELL* apCell, uint32_t& arCount, NiPoint3& arMin, NiPoint3& arMax)
        : cell(apCell), processedRefCount(arCount), minLocation(arMin), maxLocation(arMax)
    {
    }
};

extern void FUN_1403c4720(TESObjectCELL* apCell);
extern void FUN_1403c8e70(CalcMinMaxFunc* apFunc, bool abPersistent);

struct TESObjectCELL
{
    uint8_t pad00[0xc0];
    BSSpinLock spinLock; // +0xc0

    void CalcRefCenterPoint(NiPoint3& aOutCenter);
};

// src: PC_PDB_2019 0x1403b9cb0
void TESObjectCELL::CalcRefCenterPoint(NiPoint3& aOutCenter)
{
    aOutCenter = DAT_145c08da0;
    FUN_1403c4720(this);

    uint32_t processedRefCount = 0;
    NiPoint3 maxLocation;
    NiPoint3 minLocation(FLT_MAX, FLT_MAX, FLT_MAX);
    maxLocation = NiPoint3(FLT_MIN, FLT_MIN, FLT_MIN);

    CalcMinMaxFunc calcMinMaxFunc(this, processedRefCount, minLocation, maxLocation);
    FUN_1403c8e70(&calcMinMaxFunc, true);
    FUN_1403c8e70(&calcMinMaxFunc, false);

    if (processedRefCount > 0)
    {
        aOutCenter = (maxLocation + minLocation) * 0.5f;
    }

    spinLock.Unlock();
}
}   // namespace f4m_1403b9cb0
