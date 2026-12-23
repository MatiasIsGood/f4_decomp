// src/f4staging/f4blk_141b30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x141b3d040
namespace f4m_141b3d040 {
struct Vec3A
{
    char unk00[0x10];
    float x;
    float y;
    float z;
};

struct Vec3
{
    float x;
    float y;
    float z;
};

void FUN_141b3d040(const Vec3A* a, const Vec3* b, Vec3* out)
{
    out->x = (a->x > b->x) ? -(a->x - b->x) : (b->x - a->x);
    out->y = (a->y > b->y) ? -(a->y - b->y) : (b->y - a->y);
    out->z = (a->z > b->z) ? -(a->z - b->z) : (b->z - a->z);
}
}   // namespace f4m_141b3d040

// @f4 0x141b3d0c0
namespace f4m_141b3d0c0 {
struct PointCoordinates
{
    float x;
    float y;
    float z;
};

struct GridCoordinates
{
    int32_t x;
    int32_t y;
    int32_t z;
};

struct GridRegion
{
    uint8_t regionHeader[0x6c];
    GridCoordinates lower;
    GridCoordinates upper;
};

inline float SquaredEndpointDistances(float coordinate, int32_t lower, int32_t upper)
{
    float lowerDistance = static_cast<float>(lower) - coordinate;
    float upperDistance = coordinate - static_cast<float>(upper);
    return upperDistance * upperDistance + lowerDistance * lowerDistance;
}

void FUN_141b3d0c0(const GridRegion* region, PointCoordinates* distances, const PointCoordinates* point)
{
    distances->x = SquaredEndpointDistances(point->x, region->lower.x, region->upper.x);
    distances->y = SquaredEndpointDistances(point->y, region->lower.y, region->upper.y);
    distances->z = SquaredEndpointDistances(point->z, region->lower.z, region->upper.z);
}
}   // namespace f4m_141b3d0c0

// @f4 0x141b3d150
namespace f4m_141b3d150 {
struct Vec3_141b3d150 { float x, y, z; };

struct Point_141b3d150
{
    char pad00[0x10];
    float x, y, z;      // 0x10

    void FUN_141b3d150(Vec3_141b3d150* out, const Vec3_141b3d150* other, const Vec3_141b3d150* limit);
};

void Point_141b3d150::FUN_141b3d150(Vec3_141b3d150* out, const Vec3_141b3d150* other, const Vec3_141b3d150* limit)
{
    float dx = x - other->x;
    if (dx > limit->x)
        dx = limit->x;
    else if (dx < -limit->x)
        dx = -limit->x;
    out->x = x - dx;

    float dy = y - other->y;
    if (dy > limit->y)
        dy = limit->y;
    else if (dy < -limit->y)
        dy = -limit->y;
    out->y = y - dy;

    float dz = z - other->z;
    if (dz > limit->z)
        dz = limit->z;
    else if (dz < -limit->z)
        dz = -limit->z;
    out->z = z - dz;
}
}   // namespace f4m_141b3d150

// @f4 0x141b3d1e0
namespace f4m_141b3d1e0 {
// Reasoned: bit 0 of the flags as 0 or 1.
int32_t FUN_141b3d1e0(uint8_t flags)
{
    int32_t result = 0;
    if (flags & 1)
        result = 1;
    return result;
}
}   // namespace f4m_141b3d1e0

// @f4 0x141b3d1f0
namespace f4m_141b3d1f0 {
struct Point_141b3d1f0 {
    float x;
    float y;
    float z;
};

// src: reasoned; 1 when every coordinate of a is greater than b's. Name unknown.
int FUN_141b3d1f0(const Point_141b3d1f0* a, const Point_141b3d1f0* b)
{
    int result = 0;
    if (a->x > b->x && a->y > b->y && a->z > b->z) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_141b3d1f0

// @f4 0x141b3d220
namespace f4m_141b3d220 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x6c];
	unsigned __int64 u6c;
	unsigned __int64 u74;
	unsigned __int64 u7c;
	unsigned __int64 u84;
	unsigned int u8c;
	char pad90[0x2];
	unsigned short u92;
};
#pragma pack(pop)

void FUN_141b3d220(Object* apThis)
{
	apThis->u92 = 0;
	apThis->u6c = 0;
	apThis->u74 = 0;
	apThis->u7c = 0;
	apThis->u84 = 0;
	apThis->u8c = 0;
}
}   // namespace f4m_141b3d220

// @f4 0x141b3d250
namespace f4m_141b3d250 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void FUN_141b3d250(TargetStruct* dest, SourceStruct* src)
{
    dest->unk10 = src->unk00;
    dest->unk14 = src->unk04;
    dest->unk18 = src->unk08;
}
}   // namespace f4m_141b3d250

// @f4 0x141b3d270
namespace f4m_141b3d270 {
// Integer 3D point.
struct IntPoint
{
    int x;
    int y;
    int z;
};

// Running bounds and sum of the points added so far.
struct PointAccumulator
{
    uint8_t header[0x6c];
    IntPoint maximum;  // 0x6c
    IntPoint minimum;  // 0x78
    IntPoint sum;      // 0x84
    uint8_t pad90[2];
    uint16_t count;    // 0x92

    void FUN_141b3d270(int16_t x, int16_t y, int16_t z);
};

// Adds a point: updates the count, the sum and the bounding box.
void PointAccumulator::FUN_141b3d270(int16_t x, int16_t y, int16_t z)
{
    ++count;
    sum.x += x;
    sum.y += y;
    sum.z += z;
    if (count == 1)
    {
        maximum.x = x;
        maximum.y = y;
        maximum.z = z;
        minimum.x = x;
        minimum.y = y;
        minimum.z = z;
    }
    else
    {
        if (maximum.x < x)
            maximum.x = x;
        if (minimum.x > x)
            minimum.x = x;
        if (maximum.y < y)
            maximum.y = y;
        if (minimum.y > y)
            minimum.y = y;
        if (maximum.z < z)
            maximum.z = z;
        if (minimum.z > z)
            minimum.z = z;
    }
}
}   // namespace f4m_141b3d270

// @f4 0x141b3d300
namespace f4m_141b3d300 {
// FUN_141b3d300: clears a 0x94-byte object and resets its leading count field.
// src: reasoned name (the symbol is unknown; the behaviour follows from the object layout)
struct NiZeroedObject {
    uint32_t count;
};

void FUN_141b3d300(NiZeroedObject* object) {
    if (object == nullptr) {
        return;
    }
    memset(object, 0, 0x94);
    object->count = 0;
}
}   // namespace f4m_141b3d300

// @f4 0x141b3d360
namespace f4m_141b3d360 {
// A packed integer segment: start point, end point and the number of steps between them.
struct PackedSegment_141b3d360
{
    int16_t sStartX;
    int16_t sStartY;
    int16_t sStartZ;
    int16_t sEndX;
    int16_t sEndY;
    int16_t sEndZ;
    int16_t sSteps;
    int16_t sCount;
};

// Per-step stepping parameters derived from a packed segment.
struct SegmentStepper_141b3d360
{
    uint32_t uiActive;
    float fStepX;
    float fStepY;
    float fStepZ;
    float fStartX;
    float fStartY;
    float fStartZ;
    uint32_t uiValid;
    uint8_t pad20[0x30];
    float fRangeX;
    float fRangeY;
    float fRangeZ;
    float fSpreadX;
    float fSpreadY;
    float fSpreadZ;
    float fWeight;
    uint8_t pad6c[0x24];
    uint16_t usLifetime;
};


// Absolute distance per step along one axis.
inline float StepLength(int32_t iDelta, int32_t iSteps)
{
    float fDistance = static_cast<float>(iDelta);
    fDistance = fDistance < 0.0f ? -fDistance : fDistance;
    return fDistance / static_cast<float>(iSteps);
}
// src: reasoned name unknown; kept as the placeholder.
void FUN_141b3d360(SegmentStepper_141b3d360* apStepper, const PackedSegment_141b3d360* apSegment)
{
    if (apSegment->sSteps == 0 || apSegment->sCount == 0)
    {
        return;
    }

    apStepper->uiValid = 1;
    apStepper->fStartX = static_cast<float>(apSegment->sStartX);
    apStepper->fStartY = static_cast<float>(apSegment->sStartY);
    apStepper->fStartZ = static_cast<float>(apSegment->sStartZ);
    apStepper->fStepX = StepLength(apSegment->sEndX - apSegment->sStartX, apSegment->sSteps);
    apStepper->fStepY = StepLength(apSegment->sEndY - apSegment->sStartY, apSegment->sSteps);
    apStepper->fStepZ = StepLength(apSegment->sEndZ - apSegment->sStartZ, apSegment->sSteps);
    apStepper->fWeight = 1.0f;
    apStepper->uiActive = 1;
    apStepper->usLifetime = 250;
    apStepper->fRangeX = apStepper->fStepX * 6.0f;
    apStepper->fRangeY = apStepper->fStepY * 6.0f;
    apStepper->fRangeZ = apStepper->fStepZ * 6.0f;
    apStepper->fSpreadX = apStepper->fStepX * apStepper->fStepX;
    apStepper->fSpreadX += apStepper->fSpreadX;
    apStepper->fSpreadY = apStepper->fStepY * apStepper->fStepY;
    apStepper->fSpreadY += apStepper->fSpreadY;
    apStepper->fSpreadZ = apStepper->fStepZ * apStepper->fStepZ;
    apStepper->fSpreadZ += apStepper->fSpreadZ;
}
}   // namespace f4m_141b3d360

// @f4 0x141b3d4b0
namespace f4m_141b3d4b0 {
// src: PDB 1.10.155 (type and member names)
struct GyroValF
{
    float fX;
    float fY;
    float fZ;
};

// src: PDB 1.10.155 (type and member names)
struct GyroBiasEstimatePrm
{
    int32_t iEnabled;                    // 0x00
    uint32_t unk04;                      // 0x04
    uint64_t unk08;                      // 0x08
    GyroValF kCurrent;                   // 0x10
    uint8_t ucFlags;                     // 0x1c
    uint8_t unk1D;                       // 0x1d
    uint16_t unk1E;                      // 0x1e
    uint64_t unk20;                      // 0x20
    uint64_t unk28;                      // 0x28
    uint64_t unk30;                      // 0x30
    uint64_t unk38;                      // 0x38
    uint64_t unk40;                      // 0x40
    uint64_t unk48;                      // 0x48
    float fMaxStep[3];                   // 0x50
    float fVarianceLimit[3];             // 0x5c
    uint32_t unk68;                      // 0x68
    int32_t iMaxSamples[3];              // 0x6c
    int32_t iMinSamples[3];              // 0x78
    int32_t iSums[3];                    // 0x84
    uint16_t usTargetCount;              // 0x90
    uint16_t usSampleCount;              // 0x92
};

// @f4-second-body 0x141b3d270
static void FUN_141b3d270(GyroBiasEstimatePrm* apPrm, short asX, short asY, short asZ)
{
    apPrm->usSampleCount++;
    apPrm->iSums[0] += asX;
    apPrm->iSums[1] += asY;
    apPrm->iSums[2] += asZ;
    if (apPrm->usSampleCount == 1)
    {
        apPrm->iMaxSamples[0] = asX;
        apPrm->iMaxSamples[1] = asY;
        apPrm->iMaxSamples[2] = asZ;
        apPrm->iMinSamples[0] = asX;
        apPrm->iMinSamples[1] = asY;
        apPrm->iMinSamples[2] = asZ;
    }
    else
    {
        if (apPrm->iMaxSamples[0] < asX)
            apPrm->iMaxSamples[0] = asX;
        if (apPrm->iMinSamples[0] > asX)
            apPrm->iMinSamples[0] = asX;
        if (apPrm->iMaxSamples[1] < asY)
            apPrm->iMaxSamples[1] = asY;
        if (apPrm->iMinSamples[1] > asY)
            apPrm->iMinSamples[1] = asY;
        if (apPrm->iMaxSamples[2] < asZ)
            apPrm->iMaxSamples[2] = asZ;
        if (apPrm->iMinSamples[2] > asZ)
            apPrm->iMinSamples[2] = asZ;
    }
}

// @f4-second-body 0x141b3d040
static void FUN_141b3d040(GyroBiasEstimatePrm* apPrm, GyroValF* apSource, GyroValF* apDelta)
{
    apDelta->fX = apPrm->kCurrent.fX > apSource->fX ? -(apPrm->kCurrent.fX - apSource->fX) : apSource->fX - apPrm->kCurrent.fX;
    apDelta->fY = apPrm->kCurrent.fY > apSource->fY ? -(apPrm->kCurrent.fY - apSource->fY) : apSource->fY - apPrm->kCurrent.fY;
    apDelta->fZ = apPrm->kCurrent.fZ > apSource->fZ ? -(apPrm->kCurrent.fZ - apSource->fZ) : apSource->fZ - apPrm->kCurrent.fZ;
}

// Folds one full window of gyro samples into the bias estimate; true when the estimate was updated.
// src: PDB 1.10.155 0x141b3d4b0
int gbeUpdate(GyroBiasEstimatePrm* apPrm, short asX, short asY, short asZ, GyroValF* apUpdated, GyroValF* apDelta)
{
    int iResult = 0;
    if (apPrm->iEnabled == 0)
        return 0;

    FUN_141b3d270(apPrm, asX, asY, asZ);
    if (apPrm->usSampleCount == apPrm->usTargetCount)
    {
        unsigned int uiCount = apPrm->usTargetCount; // Q14: converted per division, a float local for the count compiles differently
        float fCenter[3]; // mean of the samples, per axis
        // spread of the samples around their mean, per axis
        float fVariance[3]; // Q14: kept as an array, as three locals the variances fold into the condition
        fCenter[0] = apPrm->iSums[0] / (float)uiCount;
        fCenter[1] = apPrm->iSums[1] / (float)uiCount;
        fCenter[2] = apPrm->iSums[2] / (float)uiCount;
        for (int iAxis = 0; iAxis < 3; iAxis++)
        {
            // squared distance from the mean up to the highest sample, then down to the lowest one;
            // Q14: added in two statements, as one expression the compiler orders them differently
            fVariance[iAxis] = (apPrm->iMaxSamples[iAxis] - fCenter[iAxis]) * (apPrm->iMaxSamples[iAxis] - fCenter[iAxis]);
            fVariance[iAxis] += (fCenter[iAxis] - apPrm->iMinSamples[iAxis]) * (fCenter[iAxis] - apPrm->iMinSamples[iAxis]);
        }

        if (fVariance[0] < apPrm->fVarianceLimit[0] && fVariance[1] < apPrm->fVarianceLimit[1]
            && fVariance[2] < apPrm->fVarianceLimit[2] && (apPrm->ucFlags & 1))
        {
            float fDeltaX = apPrm->kCurrent.fX - fCenter[0];
            if (fDeltaX > apPrm->fMaxStep[0])
                fDeltaX = apPrm->fMaxStep[0];
            else if (fDeltaX < -apPrm->fMaxStep[0])
                fDeltaX = -apPrm->fMaxStep[0];
            apUpdated->fX = apPrm->kCurrent.fX - fDeltaX;

            float fDeltaY = apPrm->kCurrent.fY - fCenter[1];
            if (fDeltaY > apPrm->fMaxStep[1])
                fDeltaY = apPrm->fMaxStep[1];
            else if (fDeltaY < -apPrm->fMaxStep[1])
                fDeltaY = -apPrm->fMaxStep[1];
            apUpdated->fY = apPrm->kCurrent.fY - fDeltaY;

            float fDeltaZ = apPrm->kCurrent.fZ - fCenter[2];
            if (fDeltaZ > apPrm->fMaxStep[2])
                fDeltaZ = apPrm->fMaxStep[2];
            else if (fDeltaZ < -apPrm->fMaxStep[2])
                fDeltaZ = -apPrm->fMaxStep[2];
            apUpdated->fZ = apPrm->kCurrent.fZ - fDeltaZ;

            FUN_141b3d040(apPrm, apUpdated, apDelta);
            apPrm->kCurrent = *apUpdated;
            iResult = 1;
        }

        apPrm->usSampleCount = 0;
        memset(apPrm->iMaxSamples, 0, sizeof(apPrm->iMaxSamples));
        memset(apPrm->iMinSamples, 0, sizeof(apPrm->iMinSamples));
        memset(apPrm->iSums, 0, sizeof(apPrm->iSums));
    }
    return iResult;
}
}   // namespace f4m_141b3d4b0

// @f4 0x141b3d6c0
namespace f4m_141b3d6c0 {
// What an allocation or release is for (Gamebryo).  src: Gamebryo NiMemManager
enum NiMemEventType {
    NI_UNKNOWN,
    NI_OPER_NEW,
    NI_OPER_NEW_ALIGNED,
    NI_OPER_DELETE,
    NI_OPER_DELETE_ALIGNED,
    NI_MALLOC
};

// Gamebryo's allocator interface: slot 1 allocates.  src: Gamebryo NiAllocator
class NiAllocator {
public:
    virtual ~NiAllocator();
    virtual void* Allocate(size_t& sizeInBytes, size_t& alignment, NiMemEventType eventType, bool provideAccurateSizeOnDeallocate,
                           const char* file, int line, const char* function);
};

// Gamebryo's memory manager: its allocator first.  src: Gamebryo NiMemManager
class NiMemManager {
public:
    NiAllocator* m_pkAllocator;
};

extern NiMemManager* __restrict DAT_145b67290;

// Allocates memory through the Gamebryo allocator (at least one byte, 8-byte aligned).  src: modding community (CommonLibF4 + Address Library)
void* NiMalloc(size_t size)
{
    size_t alignment = 8;
    if (!size) {
        size = 1;
    }
    size_t bytes;
    bytes = size;
    return DAT_145b67290->m_pkAllocator->Allocate(bytes, alignment, NI_MALLOC, false, 0, -1, 0);
}
}   // namespace f4m_141b3d6c0

// @f4 0x141b3d720
namespace f4m_141b3d720 {
class DispatchInterface141b3d720_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint8_t, uint64_t, uint32_t, uint64_t) = 0;
};

extern uint64_t DAT_145b67290;

uint64_t FUN_141b3d720(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = arg2;
    const uint64_t value2 = DAT_145b67290;
    outputValue2 = (arg1 == 0) ? static_cast<uint64_t>(1) : arg1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b3d720_4d*>(value4)->Invoke(reinterpret_cast<uintptr_t>(&outputValue2), reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x7), static_cast<uint8_t>(0), static_cast<uint64_t>(0), 0xffffffffu, static_cast<uint64_t>(0));
    return callResult1;
}
}   // namespace f4m_141b3d720

// @f4 0x141b3d780
namespace f4m_141b3d780 {
enum NiMemEventType
{
	kNiMemEvent_Reallocate = 6,
	kNiMemEvent_Free = 9
};

class NiAllocator  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Deallocate(void* a_memory, NiMemEventType a_event, size_t a_size);  // 10
	virtual void* Reallocate(void* a_memory, size_t& a_size, size_t& a_alignment, NiMemEventType a_event, bool a_provideAccurateSizeOnDeallocate, size_t a_currentSize, const char* a_file, int32_t a_line, const char* a_function);  // 18
};

struct NiMemManager
{
	NiAllocator* allocator;  // 00
};

extern NiMemManager* DAT_145b67290;

void* NiMalloc(size_t a_size);

void* _NiRealloc(void* a_memory, size_t a_size)
{
	if (a_size == 0 && a_memory) {
		DAT_145b67290->allocator->Deallocate(a_memory, kNiMemEvent_Free, static_cast<size_t>(-1));
		return 0;
	}
	if (!a_memory)
		return NiMalloc(a_size);
	{
		size_t size = a_size;
		NiAllocator* allocator = DAT_145b67290->allocator;
		size_t alignment = 8;
		return allocator->Reallocate(a_memory, size, alignment, kNiMemEvent_Reallocate, false, static_cast<size_t>(-1), 0, -1, 0);
	}
}
}   // namespace f4m_141b3d780

// @f4 0x141b3d830
namespace f4m_141b3d830 {
struct NiAllocator
{
    virtual ~NiAllocator() {}
    virtual void* Allocate(uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int32_t iLine, const char* pcFunction) = 0;
    virtual void Deallocate(void* pvMemory, int32_t eEventType, uint64_t stSizeInBytes) = 0;
    virtual void* Reallocate(void* pvMemory, uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, uint64_t stSizeCurrent, const char* pcFile, int32_t iLine, const int8_t* pcFunction) = 0;
};

extern NiAllocator** __restrict DAT_145b67290;

void* FUN_141b3d830(void* pvMem, uint64_t stSizeInBytes, uint64_t stAlignment)
{
    uint64_t alignmentValue;
    uint64_t sizeValue;

    if (stSizeInBytes == 0 && pvMem != 0)
    {
        (*DAT_145b67290)->Deallocate(pvMem, 10, (int64_t)-1);
        return 0;
    }

    if (pvMem == 0)
    {
        sizeValue = stSizeInBytes == 0 ? 1 : stSizeInBytes;
        alignmentValue = stAlignment;
        return (*DAT_145b67290)->Allocate(sizeValue, alignmentValue, 7, false, 0, -1, 0);
    }

    sizeValue = stSizeInBytes;
    alignmentValue = stAlignment;
    return (*DAT_145b67290)->Reallocate(pvMem, sizeValue, alignmentValue, 8, false, (uint64_t)-1, 0, -1, 0);
}
}   // namespace f4m_141b3d830

// @f4 0x141b3d920
namespace f4m_141b3d920 {
// What an allocation or release is for (Gamebryo).  src: Gamebryo NiMemManager
enum NiMemEventType {
    NI_UNKNOWN,
    NI_OPER_NEW,
    NI_OPER_NEW_ALIGNED,
    NI_OPER_DELETE,
    NI_OPER_DELETE_ALIGNED,
    NI_MALLOC,
    NI_REALLOC,
    NI_ALIGNEDMALLOC,
    NI_ALIGNEDREALLOC,
    NI_FREE,
    NI_ALIGNEDFREE
};

// Gamebryo's allocator interface: slot 2 releases memory.  src: Gamebryo NiAllocator
class NiAllocator {
public:
    virtual ~NiAllocator();
    virtual void* Allocate(size_t& sizeInBytes, size_t& alignment, NiMemEventType eventType, bool provideAccurateSizeOnDeallocate,
                           const char* file, int line, const char* function);
    virtual void Deallocate(void* memory, NiMemEventType eventType, size_t sizeInBytes);
};

// Gamebryo's memory manager: its allocator first.  src: Gamebryo NiMemManager
class NiMemManager {
public:
    NiAllocator* m_pkAllocator;
};

extern NiMemManager* DAT_145b67290;

// Releases memory from NiMalloc through the Gamebryo allocator (size unknown).  src: modding community (CommonLibF4 + Address Library)
void NiFree(void* memory)
{
    if (memory) {
        DAT_145b67290->m_pkAllocator->Deallocate(memory, NI_FREE, static_cast<size_t>(-1));
    }
}
}   // namespace f4m_141b3d920

// @f4 0x141b3d950
namespace f4m_141b3d950 {
// src: reasoned; the global allocator interface (slots 2 and 5 free memory with a tag)
class Allocator_145b67290 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* memory, unsigned int tag, long long size);
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void* memory, unsigned int tag, long long size);
};

extern Allocator_145b67290** DAT_145b67290;

// src: reasoned; frees the memory through slot 2 of the global allocator (tag 10, unknown size). Name unknown.
void _NiAlignedFree(void* memory)
{
    if (memory) {
        (*DAT_145b67290)->Slot02(memory, 10, -1);
    }
}
}   // namespace f4m_141b3d950

// @f4 0x141b3d980
namespace f4m_141b3d980 {
struct NiAllocator {
    virtual ~NiAllocator();
    virtual void* Allocate(uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int32_t iLine, const char* pcFunction);
    virtual void Deallocate(void* pvMemory, int32_t eEventType, uint64_t stSizeInBytes);
    virtual void* Reallocate(void* pvMemory, uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, uint64_t stSizeCurrent, const char* pcFile, int32_t iLine, const int8_t* pcFunction);
    virtual void* ExternalAllocate(uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int32_t iLine, const char* pcFunction);
};

struct NiMemManager {
    NiAllocator* m_pkAllocator;
};

extern NiMemManager* __restrict DAT_145b67290;

void* FUN_141b3d980(uint64_t stSizeInBytes)
{
    uint64_t sizeValue;
    uint64_t alignmentValue;
    uint64_t allocatorManager;
    uint64_t allocator;
    uint64_t vtable;

    sizeValue = stSizeInBytes == 0 ? 1 : stSizeInBytes;
    (&alignmentValue)[0] = 8;
    allocatorManager = (uint64_t)DAT_145b67290;
    allocator = *(uint64_t*)allocatorManager;
    vtable = *(uint64_t*)allocator;
    return ((NiAllocator*)allocator)->ExternalAllocate(sizeValue, alignmentValue, 11, false, 0, -1, 0);
}
}   // namespace f4m_141b3d980

// @f4 0x141b3d9e0
namespace f4m_141b3d9e0 {
class DispatchInterface141b3d9e0_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint8_t, uint64_t, uint32_t, uint64_t) = 0;
};

extern uint64_t DAT_145b67290;

uint64_t FUN_141b3d9e0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = arg2;
    const uint64_t value2 = DAT_145b67290;
    outputValue2 = (arg1 == 0) ? static_cast<uint64_t>(1) : arg1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b3d9e0_4d*>(value4)->Invoke(reinterpret_cast<uintptr_t>(&outputValue2), reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0xd), static_cast<uint8_t>(0), static_cast<uint64_t>(0), 0xffffffffu, static_cast<uint64_t>(0));
    return callResult1;
}
}   // namespace f4m_141b3d9e0

// @f4 0x141b3da40
#pragma push_macro("NI_MEM_ALIGNMENT_DEFAULT")
#pragma push_macro("NI_MEM_DEALLOC_SIZE_DEFAULT")
#pragma push_macro("NI_MEM_FILE_DEFAULT")
#pragma push_macro("NI_MEM_FUNCTION_DEFAULT")
#pragma push_macro("NI_MEM_LINE_DEFAULT")
namespace f4m_141b3da40 {
enum NiMemEventType {
    NI_UNKNOWN = 0,
    NI_EXTERNAL_MALLOC = 11,
    NI_EXTERNAL_REALLOC = 12,
    NI_EXTERNAL_FREE = 15,
};

#define NI_MEM_ALIGNMENT_DEFAULT 8
#define NI_MEM_DEALLOC_SIZE_DEFAULT static_cast<size_t>(-1)
#define NI_MEM_FILE_DEFAULT 0
#define NI_MEM_LINE_DEFAULT -1
#define NI_MEM_FUNCTION_DEFAULT 0

class NiAllocator {
public:
    virtual ~NiAllocator();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void* Allocate(size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
                           bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine,
                           const char* pcFunction) = 0;
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes) = 0;
    virtual void* Reallocate(void* pvMemory, size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
                             bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent, const char* pcFile,
                             int iLine, const char* pcFunction) = 0;
};

class NiMemManager {
public:
    static NiMemManager* GetMemManager();

    void Deallocate(void* pvMem, NiMemEventType eEventType, size_t stSizeInBytes = NI_MEM_DEALLOC_SIZE_DEFAULT) {
        m_pkAllocator->Deallocate(pvMem, eEventType, stSizeInBytes);
    }

    void* Reallocate(void* pvMem, size_t stSizeInBytes, size_t stAlignment, NiMemEventType eEventType,
                     bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent,
                     const char* pcFile = NI_MEM_FILE_DEFAULT, int iLine = NI_MEM_LINE_DEFAULT,
                     const char* pcFunction = NI_MEM_FUNCTION_DEFAULT) {
        return m_pkAllocator->Reallocate(pvMem, stSizeInBytes, stAlignment, eEventType,
                                         bProvideAccurateSizeOnDeallocate, stSizeCurrent, pcFile, iLine, pcFunction);
    }

    NiAllocator* m_pkAllocator;
};

// The memory manager instance (uninitialized data, set at runtime).
extern NiMemManager* DAT_145b67290;

inline NiMemManager* NiMemManager::GetMemManager() { return DAT_145b67290; }

void* _NiExternalMalloc(size_t stSizeInBytes);

inline void _NiExternalFree(void* pvMem) {
    if (pvMem == 0) {
        return;
    }
    NiMemManager::GetMemManager()->Deallocate(pvMem, NI_EXTERNAL_FREE);
}

// src: PC_PDB_2019 0x141b3da40
void* _NiExternalRealloc(void* pvMem, size_t stSizeInBytes) {
    if (stSizeInBytes == 0 && pvMem != 0) {
        _NiExternalFree(pvMem);
        return 0;
    } else if (pvMem == 0) {
        return _NiExternalMalloc(stSizeInBytes);
    }

    size_t stAlignment = NI_MEM_ALIGNMENT_DEFAULT;
    return NiMemManager::GetMemManager()->Reallocate(pvMem, stSizeInBytes, stAlignment, NI_EXTERNAL_REALLOC, false,
                                                     NI_MEM_DEALLOC_SIZE_DEFAULT);
}
}   // namespace f4m_141b3da40
#pragma pop_macro("NI_MEM_ALIGNMENT_DEFAULT")
#pragma pop_macro("NI_MEM_DEALLOC_SIZE_DEFAULT")
#pragma pop_macro("NI_MEM_FILE_DEFAULT")
#pragma pop_macro("NI_MEM_FUNCTION_DEFAULT")
#pragma pop_macro("NI_MEM_LINE_DEFAULT")

// @f4 0x141b3daf0
namespace f4m_141b3daf0 {
// src: PC_PDB_2019 0x141b3daf0
// Gamebryo realloc for aligned memory owned outside the engine: a zero size frees, a null block allocates,
// anything else reallocates through the memory manager's allocator.

enum NiMemEventType
{
    NI_EXTERNALALIGNEDMALLOC = 13,
    NI_EXTERNALALIGNEDREALLOC = 14,
    NI_EXTERNALALIGNEDFREE = 16
};

class NiAllocator
{
public:
    virtual ~NiAllocator();
    virtual void* Allocate(size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine, const char* pcFunction);
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes);
    virtual void* Reallocate(void* pvMemory, size_t& stSizeInBytes, size_t& stAlignment,
        NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent,
        const char* pcFile, int iLine, const char* pcFunction);
    virtual void* ExternalAllocate(size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine, const char* pcFunction);
    virtual void ExternalDeallocate(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes);
    virtual void* ExternalReallocate(void* pvMemory, size_t& stSizeInBytes, size_t& stAlignment,
        NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent,
        const char* pcFile, int iLine, const char* pcFunction);
};

class NiMemManager
{
public:
    static NiMemManager& GetMemManager();

    void* ExternalAllocate(size_t stSizeInBytes, size_t stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine, const char* pcFunction)
    {
        if (stSizeInBytes == 0)
            stSizeInBytes = 1;
        return m_pkAllocator->ExternalAllocate(stSizeInBytes, stAlignment, eEventType,
            bProvideAccurateSizeOnDeallocate, pcFile, iLine, pcFunction);
    }

    void* ExternalReallocate(void* pvMemory, size_t stSizeInBytes, size_t stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent, const char* pcFile, int iLine,
        const char* pcFunction)
    {
        return m_pkAllocator->ExternalReallocate(pvMemory, stSizeInBytes, stAlignment, eEventType,
            bProvideAccurateSizeOnDeallocate, stSizeCurrent, pcFile, iLine, pcFunction);
    }

    NiAllocator* m_pkAllocator;
};

extern NiMemManager* DAT_145b67290;   // NiMemManager::ms_pkMemManager

inline NiMemManager& NiMemManager::GetMemManager()
{
    return *DAT_145b67290;
}

inline void* _NiExternalAlignedMalloc141b3daf0(size_t stSizeInBytes, size_t stAlignment)
{
    return NiMemManager::GetMemManager().ExternalAllocate(stSizeInBytes, stAlignment,
        NI_EXTERNALALIGNEDMALLOC, false, 0, -1, 0);
}

inline void _NiExternalAlignedFree141b3daf0(void* pvMemory)
{
    NiMemManager::GetMemManager().m_pkAllocator->ExternalDeallocate(pvMemory, NI_EXTERNALALIGNEDFREE,
        (size_t)-1);
}

void* _NiExternalAlignedRealloc(void* pvMem, size_t stSizeInBytes, size_t stAlignment)
{
    if (stSizeInBytes == 0 && pvMem != 0)
    {
        _NiExternalAlignedFree141b3daf0(pvMem);
        return 0;
    }
    else if (pvMem == 0)
    {
        return _NiExternalAlignedMalloc141b3daf0(stSizeInBytes, stAlignment);
    }

    return NiMemManager::GetMemManager().ExternalReallocate(pvMem, stSizeInBytes, stAlignment,
        NI_EXTERNALALIGNEDREALLOC, false, (size_t)-1, 0, -1, 0);
}
}   // namespace f4m_141b3daf0

// @f4 0x141b3dbe0
namespace f4m_141b3dbe0 {
// src: reasoned; the global allocator interface (slots 2 and 5 free memory with a tag)
class Allocator_145b67290 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* memory, unsigned int tag, long long size);
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void* memory, unsigned int tag, long long size);
};

extern Allocator_145b67290** DAT_145b67290;

// src: reasoned; frees the memory through slot 5 of the global allocator (tag 15, unknown size). Name unknown.
void _NiExternalAlignedFree(void* memory)
{
    if (memory) {
        (*DAT_145b67290)->Slot05(memory, 15, -1);
    }
}
}   // namespace f4m_141b3dbe0

// @f4 0x141b3dc10
namespace f4m_141b3dc10 {
// src: reasoned; the global allocator interface (slots 2 and 5 free memory with a tag)
class Allocator_145b67290 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* memory, unsigned int tag, long long size);
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void* memory, unsigned int tag, long long size);
};

extern Allocator_145b67290** DAT_145b67290;

// src: reasoned; frees the memory through slot 5 of the global allocator (tag 16, unknown size). Name unknown.
void _NiExternalAlignedFree(void* memory)
{
    if (memory) {
        (*DAT_145b67290)->Slot05(memory, 16, -1);
    }
}
}   // namespace f4m_141b3dc10

// @f4 0x141b3dc40
namespace f4m_141b3dc40 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1(void*, void*, unsigned __int64, unsigned char, unsigned __int64, unsigned int, unsigned __int64);
};



void FUN_141b3dc40(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4, unsigned __int64 auiArg5, unsigned int auiArg6, unsigned __int64 auiArg7)
{
	apThis->p0->V1(&auiArg1, &auiArg2, auiArg3, (unsigned char)((unsigned char)auiArg4), auiArg5, (unsigned int)auiArg6, auiArg7);
}
}   // namespace f4m_141b3dc40

// @f4 0x141b3dca0
namespace f4m_141b3dca0 {
class ForwardedInterface141b3dca0
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Forward(void* const& first, void* const& second, void* third, bool flag, void* fifth, uint32_t sixth,
                         void* seventh);
};

struct ForwardingWrapper141b3dca0 {
    ForwardedInterface141b3dca0* target;
};

// Forwards the call to the wrapped interface, passing the first two arguments by reference.
void FUN_141b3dca0(ForwardingWrapper141b3dca0* wrapper, void* first, void* second, void* third, bool flag, void* fifth,
                   uint32_t sixth, void* seventh)
{
    wrapper->target->Forward(first, second, third, flag, fifth, sixth, seventh);
}
}   // namespace f4m_141b3dca0

// @f4 0x141b3dd30
namespace f4m_141b3dd30 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3(unsigned __int64, void*, void*, unsigned int, unsigned char, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
};



void FUN_141b3dd30(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned char auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, unsigned int auiArg8, unsigned __int64 auiArg9)
{
	apThis->p0->V3(auiArg1, &auiArg2, &auiArg3, (unsigned int)auiArg4, (unsigned char)((unsigned char)auiArg5), auiArg6, auiArg7, (unsigned int)auiArg8, auiArg9);
}
}   // namespace f4m_141b3dd30

// @f4 0x141b3dda0
namespace f4m_141b3dda0 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6(unsigned __int64, void*, void*, unsigned int, unsigned char, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
};



void FUN_141b3dda0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned char auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, unsigned int auiArg8, unsigned __int64 auiArg9)
{
	apThis->p0->V6(auiArg1, &auiArg2, &auiArg3, (unsigned int)auiArg4, (unsigned char)((unsigned char)auiArg5), auiArg6, auiArg7, (unsigned int)auiArg8, auiArg9);
}
}   // namespace f4m_141b3dda0

// @f4 0x141b3de10
namespace f4m_141b3de10 {
extern "C" bool FUN_141b3e620(void* self);
extern "C" char* FUN_141b3e730(void* self);
extern "C" char* DAT_142c17b20;
extern "C" char* DAT_142c17fe0;
extern "C" char DAT_142d20040;

extern "C" bool FUN_141b3de10(void* self)
{
    if (FUN_141b3e620(self)) {
        return false;
    }
    char* s = FUN_141b3e730(self);
    if (strstr(s, &DAT_142d20040) != nullptr) {
        return false;
    }
    char buffer[0x110];
    strcpy_s(buffer, 0x104, s);
    return true;
}
}   // namespace f4m_141b3de10

// @f4 0x141b3de80
namespace f4m_141b3de80 {
void FUN_141b3e3b0(char *path);
char *FUN_141b3e730(char *path);

// src: Windows path normalization and relative directory construction.
size_t FUN_141b3de80(char *relative, size_t capacity, const char *path,
                     const char *baseDirectory) {
  size_t length = strlen(path);
  if (capacity <= length)
    return 0;
  if (length >= 260)
    return 0;

  char target[260];
  char base[260];
  strcpy_s(target, sizeof(target), path);
  strcpy_s(base, sizeof(base), baseDirectory);
  if (base[strlen(base) - 1] != '\\')
    strcat_s(base, sizeof(base), "\\");
  FUN_141b3e3b0(target);
  FUN_141b3e3b0(base);
  char *targetTail = FUN_141b3e730(target);
  char *baseTail = FUN_141b3e730(base);
  size_t rootLength = targetTail - target;
  if (rootLength != size_t(baseTail - base))
    return 0;
  if (_strnicmp(target, base, rootLength))
    return 0;

  strcpy_s(relative, capacity, ".\\");
  char common[260];
  strcpy_s(common, sizeof(common), baseTail);
  length = strlen(common);
  if (length >= 1 && common[length - 1] == '\\')
    common[length - 1] = 0;

  char *separator;
  do {
    if (_strnicmp(targetTail, common, strlen(common)) == 0)
      break;
    strcat_s(relative, capacity, "..\\");
    separator = strrchr(common, '\\');
    if (separator)
      *separator = 0;
    else
      common[0] = 0;
  } while (separator);
  size_t prefix = strlen(common);
  if (targetTail[prefix] == '\\')
    ++prefix;
  strcat_s(relative, capacity, targetTail + prefix);
  return strlen(relative);
}
}   // namespace f4m_141b3de80
