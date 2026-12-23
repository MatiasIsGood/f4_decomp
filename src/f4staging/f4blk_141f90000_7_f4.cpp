// src/f4staging/f4blk_141f90000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>

// @f4 0x141f97170
namespace f4m_141f97170 {
extern "C" {
    extern char DAT_14382a4d0[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hknpAction : public hkReferencedObject {
public:
    uint64_t m_userData;
};

class hknpUnaryAction : public hknpAction {
public:
    uint32_t m_bodyId;
};

class hknpWorld;
class hknpVehicleData : public hkReferencedObject {};
class hknpVehicleDriverInput : public hkReferencedObject {};
class hknpVehicleSteering : public hkReferencedObject {};
class hknpVehicleEngine : public hkReferencedObject {};
class hknpVehicleTransmission : public hkReferencedObject {};
class hknpVehicleBrake : public hkReferencedObject {};
class hknpVehicleSuspension : public hkReferencedObject {};
class hknpVehicleAerodynamics : public hkReferencedObject {};
class hknpVehicleWheelCollide : public hkReferencedObject {};
class hknpTyremarksInfo : public hkReferencedObject {};
class hknpVehicleVelocityDamper : public hkReferencedObject {};
class hknpVehicleDriverInputStatus : public hkReferencedObject {};

struct hkpVehicleFrictionStatus {
    uint8_t m_axisStatus[0x48];
};

// src: PC_PDB_2019 0x141f97170
class hknpVehicleInstance : public hknpUnaryAction {
public:
    struct WheelInfo {
        uint8_t m_data[0xc0];
    };

    virtual ~hknpVehicleInstance();

    hknpWorld* m_world;
    hknpVehicleData* m_data;
    hknpVehicleDriverInput* m_driverInput;
    hknpVehicleSteering* m_steering;
    hknpVehicleEngine* m_engine;
    hknpVehicleTransmission* m_transmission;
    hknpVehicleBrake* m_brake;
    hknpVehicleSuspension* m_suspension;
    hknpVehicleAerodynamics* m_aerodynamics;
    hknpVehicleWheelCollide* m_wheelCollide;
    hknpTyremarksInfo* m_tyreMarks;
    hknpVehicleVelocityDamper* m_velocityDamper;
    hkPodArray<WheelInfo> m_wheelsInfo;
    hkpVehicleFrictionStatus m_frictionStatus;
    hknpVehicleDriverInputStatus* m_deviceStatus;
    hkPodArray<uint8_t> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;
    uint8_t m_tryingToReverse;
    float m_torque;
    float m_rpm;
    float m_mainSteeringAngle;
    float m_mainSteeringAngleAssumingNoReduction;
    hkPodArray<float> m_wheelsSteeringAngle;
    uint8_t m_isReversing;
    char m_currentGear;
    uint8_t m_delayed;
    float m_clutchDelayCountdown;
};

// src: PC_PDB_2019 0x141f97170
hknpVehicleInstance::~hknpVehicleInstance() {
    if (m_data) {
        m_data->removeReference();
    }
    if (m_driverInput) {
        m_driverInput->removeReference();
    }
    if (m_steering) {
        m_steering->removeReference();
    }
    if (m_engine) {
        m_engine->removeReference();
    }
    if (m_transmission) {
        m_transmission->removeReference();
    }
    if (m_brake) {
        m_brake->removeReference();
    }
    if (m_suspension) {
        m_suspension->removeReference();
    }
    if (m_aerodynamics) {
        m_aerodynamics->removeReference();
    }
    if (m_wheelCollide) {
        m_wheelCollide->removeReference();
    }
    if (m_velocityDamper) {
        m_velocityDamper->removeReference();
    }
    if (m_deviceStatus) {
        m_deviceStatus->removeReference();
    }
    if (m_tyreMarks) {
        m_tyreMarks->removeReference();
    }
}
}   // namespace f4m_141f97170

// @f4 0x141f97da0
namespace f4m_141f97da0 {
struct hknpVehicleData
{
	char m_previousFields[0x20];
	signed char m_numWheels;
};

struct hknpVehicleWheelCollide
{
	struct CollisionDetectionWheelOutput;
};

struct hknpVehicleAerodynamics
{
	struct AerodynamicsDragOutput
	{
		char m_storage[0x20];
	};
};

struct hknpVehicleInstance
{
	struct StepResults;
	char m_previousFields[0x28];
	hknpVehicleData* m_data;

	void stepVehicleUsingWheelCollideOutput(
		float deltaTime,
		const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo,
		StepResults& vehicleResults);
};

struct MonitorStream
{
	char* m_start;
	char* m_end;
	char* m_capacity;
	char* m_capacityMinus16;
};

struct MonitorStreamCommand
{
	const char* m_command;
	unsigned m_timestamp;
	unsigned m_padding;
};

extern const char DAT_142c630d0[];
extern const char DAT_142ea9a58[];
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
extern unsigned DAT_145b02f18;

extern "C" void FUN_141f98580(
	hknpVehicleInstance* vehicle,
	float deltaTime,
	const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo,
	hknpVehicleAerodynamics::AerodynamicsDragOutput* aerodynamicsDragInfo,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* suspensionForceAtWheel,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* totalLinearForceAtWheel);
extern "C" void FUN_141f98860(
	hknpVehicleInstance* vehicle,
	float deltaTime,
	hknpVehicleAerodynamics::AerodynamicsDragOutput* aerodynamicsDragInfo,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* suspensionForceAtWheel,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* totalLinearForceAtWheel,
	hknpVehicleInstance::StepResults* vehicleResults);

void hknpVehicleInstance::stepVehicleUsingWheelCollideOutput(
	float deltaTime,
	const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo,
	StepResults& vehicleResults) // src: PC_PDB_2019 0x141f97da0
{
	MonitorStream* monitor = static_cast<MonitorStream*>(TlsGetValue(DAT_145b02f18));
	char* streamEnd = monitor->m_end;
	if (streamEnd < monitor->m_capacityMinus16)
	{
		MonitorStreamCommand* command = reinterpret_cast<MonitorStreamCommand*>(streamEnd);
		command->m_command = DAT_142ea9a58;
		unsigned __int64 timestamp = __rdtsc();
		char* nextEnd = streamEnd + sizeof(MonitorStreamCommand);
		*reinterpret_cast<unsigned*>(nextEnd - 8) = static_cast<unsigned>(timestamp);
		monitor->m_end = nextEnd;
	}

	hkInplaceArray<float, 16, hkContainerHeapAllocator> suspensionForceAtWheel(this->m_data->m_numWheels);
	hkInplaceArray<float, 16, hkContainerHeapAllocator> totalLinearForceAtWheel(this->m_data->m_numWheels);
	hknpVehicleAerodynamics::AerodynamicsDragOutput aerodynamicsDragInfo;
	FUN_141f98580(
		this,
		deltaTime,
		cdInfo,
		&aerodynamicsDragInfo,
		&suspensionForceAtWheel,
		&totalLinearForceAtWheel);
	FUN_141f98860(
		this,
		deltaTime,
		&aerodynamicsDragInfo,
		&suspensionForceAtWheel,
		&totalLinearForceAtWheel,
		&vehicleResults);

	monitor = static_cast<MonitorStream*>(TlsGetValue(DAT_145b02f18));
	streamEnd = monitor->m_end;
	if (streamEnd < monitor->m_capacityMinus16)
	{
		MonitorStreamCommand* command = reinterpret_cast<MonitorStreamCommand*>(streamEnd);
		command->m_command = DAT_142c630d0;
		unsigned __int64 timestamp = __rdtsc();
		char* nextEnd = streamEnd + sizeof(MonitorStreamCommand);
		*reinterpret_cast<unsigned*>(nextEnd - 8) = static_cast<unsigned>(timestamp);
		monitor->m_end = nextEnd;
	}
}
}   // namespace f4m_141f97da0
