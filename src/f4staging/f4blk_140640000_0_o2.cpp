// src/f4staging/f4blk_140640000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x140640080
namespace f4m_140640080 {
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeKeyMask;

class hknpShape : public hkReferencedObject
{
public:
    hkReal getConvexRadius() const { return m_convexRadius; }

private:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
};

struct hknpQueryFilterData
{
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUlong m_userData;
};

struct hknpClosestPointsQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUlong m_reserved;
    const hknpShape* m_shape;
    hkReal m_maxDistance;

    hkReal getMaxDistance() const { return m_maxDistance; }
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeScaling
{
    hkPadSpu<hkReal> m_convexRadius;
    hkBool32 m_isScaled;
    hkBool32 m_isFlipped;
    hkVector4f m_scale;
    hkVector4f m_offset;

    hknpShapeScaling(const hknpShapeScaling& other)
        : m_isScaled(other.m_isScaled), m_isFlipped(other.m_isFlipped), m_scale(other.m_scale), m_offset(other.m_offset)
    {
        m_convexRadius = other.m_convexRadius;
    }
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hknpShapeScaling m_shapeScaling;

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : m_body(other.m_body), m_rootShape(other.m_rootShape), m_parentShape(other.m_parentShape),
          m_shapeKeyPath(other.m_shapeKeyPath), m_shapeToWorld(other.m_shapeToWorld), m_shapeKeyMask(nullptr),
          m_shapeScaling(other.m_shapeScaling)
    {}
};

class hknpCollisionQueryCollector
{
public:
    const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
    void setEarlyOutThreshold(hkSimdFloat32Parameter threshold) { m_earlyOutThreshold = threshold; }

private:
    virtual ~hknpCollisionQueryCollector();
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
                          const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                          const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                          const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
                          hknpCollisionQueryCollector* collector) const;
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    bool memoryAvailable() const { return m_end < m_capacityMinusPadding; }
    TimerCommand* getEnd() const { return m_end; }
    void setEnd(TimerCommand* end) { m_end = end; }

    void addTimerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* command = getEnd();
            command->m_command = name;
            command->m_time0 = static_cast<hkUint32>(__rdtsc());
            setEnd(command + 1);
        }
    }

private:
    TimerCommand* m_start;
    TimerCommand* m_end;
    TimerCommand* m_capacity;
    TimerCommand* m_capacityMinusPadding;
};

extern const char DAT_142c630d0[]; // Monitor timer end command.

inline void endQueryTimer(hkMonitorStream& monitor)
{
    monitor.addTimerCommand(DAT_142c630d0);
}

extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

class hknpShapeQueryInterface
{
public:
    static void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape,
                                 const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                                 hknpCollisionQueryCollector* collector);
};

namespace
{
__forceinline hkVector4f inverseRotateQueryColumn(const hkMatrix3f& rotation, hkVector4fParameter column)
{
    hkVector4f x = rotation.getColumn<0>();
    hkVector4f y = rotation.getColumn<1>();
    hkVector4f z = rotation.getColumn<2>();
    const __m128 xyLow = _mm_unpacklo_ps(x.getQuad(), y.getQuad());
    const __m128 rowZ = _mm_shuffle_ps(_mm_unpackhi_ps(x.getQuad(), y.getQuad()), z.getQuad(), _MM_SHUFFLE(3, 2, 1, 0));
    x.getQuad() = _mm_movelh_ps(xyLow, z.getQuad());
    y.getQuad() = _mm_shuffle_ps(_mm_movehl_ps(x.getQuad(), xyLow), z.getQuad(), _MM_SHUFFLE(3, 1, 1, 0));
    z.getQuad() = rowZ;

    const __m128 columnX = _mm_shuffle_ps(column.getQuad(), column.getQuad(), _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 columnY = _mm_shuffle_ps(column.getQuad(), column.getQuad(), _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 columnZ = _mm_shuffle_ps(column.getQuad(), column.getQuad(), _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 productX = _mm_mul_ps(x.getQuad(), columnX);
    const __m128 productY = _mm_mul_ps(y.getQuad(), columnY);
    const __m128 productZ = _mm_mul_ps(columnZ, z.getQuad());
    hkVector4f result;
    result.getQuad() = _mm_add_ps(_mm_add_ps(productX, productY), productZ);
    return result;
}

__forceinline void setQueryToTarget(hkTransformf& result, const hkTransformf& targetToWorld, const hkTransformf& queryToWorld)
{
    int column = 3;
    do
    {
        result.getColumn(column) = inverseRotateQueryColumn(targetToWorld.getRotation(), queryToWorld.getColumn(column));
    } while (--column >= 0);

    hkVector4f translation;
    translation.setSub(queryToWorld.getTranslation(), targetToWorld.getTranslation());
    result.getTranslation()._setRotatedInverseDir(targetToWorld.getRotation(), translation);
}
}

// src: shared symbol map
void hknpShapeQueryInterface::getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
                                               const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape,
                                               const hknpQueryFilterData& targetFilterData,
                                               const hknpShapeQueryInfo& targetShapeInfo,
                                               hknpCollisionQueryCollector* collector)
{
    hkMonitorStream* monitor = DAT_145b02f18.getData();
    monitor->addTimerCommand("TtGetClosestPoints");

    hknpShapeQueryInfo queryInfo(queryShapeInfo);
    queryInfo.m_shapeScaling.m_convexRadius = query.m_shape->getConvexRadius();
    hknpShapeQueryInfo targetInfo(targetShapeInfo);
    targetInfo.m_shapeScaling.m_convexRadius = targetShape.getConvexRadius();

    const hkTransformf& queryToWorld = *queryShapeInfo.m_shapeToWorld;
    const hkTransformf& targetToWorld = *targetShapeInfo.m_shapeToWorld;
    hkTransformf queryToTarget;
    setQueryToTarget(queryToTarget, targetToWorld, queryToWorld);

    hkSimdFloat32 threshold;
    threshold.setMin(collector->getEarlyOutThreshold(), hkSimdFloat32::fromFloat(query.getMaxDistance()));
    collector->setEarlyOutThreshold(threshold);
    context->m_dispatcher->getClosestPoints(context, query, queryInfo, &targetShape, targetFilterData, targetInfo,
                                            queryToTarget, false, collector);

    endQueryTimer(*monitor);
}
}   // namespace f4m_140640080

// @f4 0x140640320
namespace f4m_140640320 {
extern unsigned long DAT_145b02f18;     // monitor stream thread-local slot

class hknpShape;
class hknpCollisionQueryCollector;
struct hknpBody;
struct hknpShapeKeyMask;
class hknpCollisionFilter;
struct hknpCollisionQueryContext;

class hkMonitorStream
{
public:
	struct TimerCommand
	{
		const char* pUnknown00; // meaning unknown
		unsigned int uiUnknown08; // meaning unknown
	};

	char* pUnknown00; // meaning unknown
	TimerCommand* pUnknown08; // meaning unknown
	char* pUnknown10; // meaning unknown
	TimerCommand* pUnknown18; // meaning unknown
};

// src: reasoned
struct hknpMaterialId
{
	unsigned short uiUnknown00; // meaning unknown
};

// src: PC_PDB_2019 0x140828ed0
struct hknpQueryFilterData
{
	hknpQueryFilterData()
	{
		m_materialId.uiUnknown00 = 0xffff;
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}

	hknpMaterialId m_materialId;                    // 0x00
	hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x04
	hkPadSpu<unsigned __int64> m_userData;          // 0x08
};

// src: reasoned
struct hknpShapeKeyPath
{
	hknpShapeKeyPath()
	{
		uiUnknown00 = 0xffffffff;
		iUnknown04 = 0;
	}

	unsigned int uiUnknown00; // meaning unknown
	int iUnknown04; // meaning unknown
};

// src: PC_PDB_2019 0x140828ed0
struct hknpShapeQueryInfo
{
	hknpShapeQueryInfo()
	{
		m_body = 0;
		m_rootShape = 0;
		m_parentShape = 0;
		m_shapeToWorld = 0;
		m_shapeKeyMask = 0;
		m_shapeConvexRadius = 0.0f;
		m_shapeIsScaled = 0;
		m_shapeScaleMode = 0;
		m_shapeScale.set(1.0f, 1.0f, 1.0f, 1.0f);
		m_shapeScaleOffset.setZero();
	}

	hkPadSpu<const hknpBody*> m_body;                   // 0x00
	hkPadSpu<const hknpShape*> m_rootShape;             // 0x08
	hkPadSpu<const hknpShape*> m_parentShape;           // 0x10
	hknpShapeKeyPath m_shapeKeyPath;                    // 0x18
	hkPadSpu<const hkTransformf*> m_shapeToWorld;       // 0x20
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;   // 0x28
	hkPadSpu<float> m_shapeConvexRadius;                // 0x30
	hkPadSpu<unsigned int> m_shapeIsScaled;             // 0x34
	hkPadSpu<unsigned int> m_shapeScaleMode;            // 0x38
	hkVector4f m_shapeScale;                            // 0x40
	hkVector4f m_shapeScaleOffset;                      // 0x50
};

// src: reasoned
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> pUnknown00; // meaning unknown
	hknpQueryFilterData unknown08; // meaning unknown
	hkPadSpu<unsigned char> uiUnknown18; // meaning unknown
};

// src: PC_PDB_2019 0x140640320
struct hknpClosestPointsQuery : hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;     // 0x20
	hkPadSpu<float> m_maxDistance;          // 0x28
};

// src: PC_PDB_2019 0x140640320
class hknpShape : public hkReferencedObject
{
public:
	unsigned short m_flags;             // 0x10
	unsigned char m_numShapeKeyBits;    // 0x12
	unsigned char m_dispatchType;       // 0x13
	float m_convexRadius;               // 0x14
};

// src: PC_PDB_2019 0x140640320
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;                        // 0x08
	hkSimdFloat32 m_earlyOutThreshold;  // 0x10
};

// src: PC_PDB_2019 0x1415789e0
class hknpCollisionQueryDispatcherBase
{
public:
	void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
		const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
		const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
		const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector) const;
};

// src: PC_PDB_2019 0x140640320
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x00
};

// src: PC_PDB_2019 0x140640320
class hknpShapeQueryInterface
{
public:
	static void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
		const hkTransformf& queryShapeToWorld, const hknpShape& targetShape,
		const hkTransformf& targetShapeToWorld, hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x140640320
void hknpShapeQueryInterface::getClosestPoints(hknpCollisionQueryContext* queryContext,
	const hknpClosestPointsQuery& query, const hkTransformf& queryShapeToWorld, const hknpShape& targetShape,
	const hkTransformf& targetShapeToWorld, hknpCollisionQueryCollector* collector)
{
	hkMonitorStream* monitorStream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
	if (monitorStream->pUnknown08 < monitorStream->pUnknown18)
	{
		hkMonitorStream::TimerCommand* command = monitorStream->pUnknown08;
		command->pUnknown00 = "TtGetClosestPoints";
		command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
		monitorStream->pUnknown08 = command + 1;
	}

	hknpShapeQueryInfo queryShapeInfo;
	queryShapeInfo.m_shapeToWorld = &queryShapeToWorld;
	queryShapeInfo.m_shapeConvexRadius = query.m_shape.val()->m_convexRadius;

	hknpQueryFilterData targetShapeFilterData;

	hknpShapeQueryInfo targetShapeInfo;
	targetShapeInfo.m_shapeToWorld = &targetShapeToWorld;

	{
		hkMonitorStream* dispatcherMonitorStream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
		if (dispatcherMonitorStream->pUnknown08 < dispatcherMonitorStream->pUnknown18)
		{
			hkMonitorStream::TimerCommand* command = dispatcherMonitorStream->pUnknown08;
			command->pUnknown00 = "TtGetClosestPoints";
			command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
			dispatcherMonitorStream->pUnknown08 = command + 1;
		}

		hknpShapeQueryInfo queryInfo;
		queryInfo = queryShapeInfo;
		queryInfo.m_shapeConvexRadius = query.m_shape.val()->m_convexRadius;
		hknpShapeQueryInfo targetInfo;
		targetInfo = targetShapeInfo;
		targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;

		const hkTransformf& targetTransform = *targetInfo.m_shapeToWorld.val();
		const hkTransformf& queryTransform = *queryInfo.m_shapeToWorld.val();
		// Transform from the query shape space into the target shape space.
		hkTransformf queryToTarget;
		int i = 3;
		do
		{
			queryToTarget.getColumn(i)._setRotatedInverseDir(targetTransform.getRotation(), queryTransform.getColumn(i));
		} while (--i >= 0);
		hkVector4f translationDifference;
		translationDifference.setSub(queryTransform.getTranslation(), targetTransform.getTranslation());
		queryToTarget.getColumn(3)._setRotatedInverseDir(targetTransform.getRotation(), translationDifference);

		collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
			hkSimdFloat32::fromFloat(query.m_maxDistance.val()));

		queryContext->m_dispatcher->getClosestPoints(queryContext, query, queryInfo, &targetShape,
			targetShapeFilterData, targetInfo, queryToTarget, false, collector);

		if (dispatcherMonitorStream->pUnknown08 < dispatcherMonitorStream->pUnknown18)
		{
			hkMonitorStream::TimerCommand* command = dispatcherMonitorStream->pUnknown08;
			command->pUnknown00 = "Et";
			command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
			dispatcherMonitorStream->pUnknown08 = command + 1;
		}
	}

	if (monitorStream->pUnknown08 < monitorStream->pUnknown18)
	{
		hkMonitorStream::TimerCommand* command = monitorStream->pUnknown08;
		command->pUnknown00 = "Et";
		command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
		monitorStream->pUnknown08 = command + 1;
	}
}
}   // namespace f4m_140640320

// @f4 0x1406407f0
namespace f4m_1406407f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406407f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406407f0

// @f4 0x140640840
namespace f4m_140640840 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140640840(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140640840

// @f4 0x140640890
namespace f4m_140640890 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_140640890(int64_t argument1,uint64_t argument2,uint64_t argument3)



{

  int64_t *value1;

  int64_t *value2;

  

  value2 = *(int64_t **)(argument1 + 0x20);

  while (value2 != (int64_t *)0x0) {

    value1 = (int64_t *)value2[2];

    (*reinterpret_cast<const StoredCallback1*>((*value2 + 8)))((uint64_t)(value2), (uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(argument3));

    value2 = value1;

  }

  return;

}
}   // namespace f4m_140640890

// @f4 0x140640900
namespace f4m_140640900 {
extern "C" bool FUN_14000ac90(const uint32_t* handle, void** out);

struct Cls_140640900 {
    uint8_t unk00[0x1c];
    uint32_t unk1c;
};

struct RefCounted_140640900 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140640900(Cls_140640900* self, void* a2, void* a3, bool* out)
{
    uint32_t handle = self->unk1c;
    void* result = nullptr;
    FUN_14000ac90(&handle, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[0x71])(ptr, a3, self);
        RefCounted_140640900* rc = reinterpret_cast<RefCounted_140640900*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    } else {
        *out = true;
    }
}
}   // namespace f4m_140640900

// @f4 0x140640d40
namespace f4m_140640d40 {
extern "C" void FUN_1400244d0(BSSpinLock* self, uint32_t flag);
extern "C" void FUN_140642710(void* self, void* ptr, bool flag);
extern "C" BSSpinLock DAT_1459db878;
extern "C" char DAT_1459db860;
extern "C" volatile long DAT_1459db87c;

extern "C" void FUN_140640d40(void* self)
{
    uint32_t value = *reinterpret_cast<uint32_t*>(self);
    FUN_1400244d0(&DAT_1459db878, 0);
    FUN_140642710(&DAT_1459db860, &value, false);
    long count = DAT_1459db87c;
    long next = count - 1;
    if (next == 0) {
        DAT_1459db878.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1459db87c, next, count);
    } else {
        _InterlockedDecrement(&DAT_1459db87c);
    }
}
}   // namespace f4m_140640d40

// @f4 0x140640ef0
namespace f4m_140640ef0 {
extern __declspec(thread) uint64_t DAT_146a8c8b0;

void FUN_140640ef0(uint64_t arg1)
{
    DAT_146a8c8b0 = arg1;
}
}   // namespace f4m_140640ef0

// @f4 0x140640f20
namespace f4m_140640f20 {
// src: PC_PDB_2019 0x140640f20 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BGSZoneTargetListener
{
public:
    BGSZoneTargetListener();
    virtual ~BGSZoneTargetListener();
    uint8_t pad08[0x8];
};

class bhkTrapListener
{
public:
    bhkTrapListener() : unk08(0) {}
    virtual ~bhkTrapListener();

    uint64_t unk08;   // 08
};

class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
public:
    TESTrapListener();

    bool bForceUpdateAll;   // 20
};

TESTrapListener::TESTrapListener()
    : BGSZoneTargetListener(), bForceUpdateAll(false)
{
}
}   // namespace f4m_140640f20
