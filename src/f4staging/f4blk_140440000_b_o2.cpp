// src/f4staging/f4blk_140440000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14044b080
namespace f4m_14044b080 {
struct BGSLocationLoadedEventSink;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BGSLocationLoadedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSLocationLoadedEvent>
struct BGSLocationLoadedEventSource {
    BSSpinLock lock;
    BGSLocationLoadedEventSinkPtrArray sinks;
    BGSLocationLoadedEventSinkPtrArray pendingRegisters;
    BGSLocationLoadedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b080();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSLocationLoadedEventSource::FUN_14044b080()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b080

// @f4 0x14044b120
namespace f4m_14044b120 {
struct BGSOnPlayerCompanionDismissSink;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BGSOnPlayerCompanionDismissSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerCompanionDismiss>
struct BGSOnPlayerCompanionDismissSource {
    BSSpinLock lock;
    BGSOnPlayerCompanionDismissSinkPtrArray sinks;
    BGSOnPlayerCompanionDismissSinkPtrArray pendingRegisters;
    BGSOnPlayerCompanionDismissSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b120();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerCompanionDismissSource::FUN_14044b120()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b120

// @f4 0x14044b1c0
namespace f4m_14044b1c0 {
struct BGSOnPlayerCreateRobotEventSink;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerCreateRobotEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerCreateRobotEvent>
struct BGSOnPlayerCreateRobotEventSource {
    BSSpinLock lock;
    BGSOnPlayerCreateRobotEventSinkPtrArray sinks;
    BGSOnPlayerCreateRobotEventSinkPtrArray pendingRegisters;
    BGSOnPlayerCreateRobotEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b1c0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerCreateRobotEventSource::FUN_14044b1c0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b1c0

// @f4 0x14044b260
namespace f4m_14044b260 {
struct BGSOnPlayerEnterVertibirdEventSink;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerEnterVertibirdEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerEnterVertibirdEvent>
struct BGSOnPlayerEnterVertibirdEventSource {
    BSSpinLock lock;
    BGSOnPlayerEnterVertibirdEventSinkPtrArray sinks;
    BGSOnPlayerEnterVertibirdEventSinkPtrArray pendingRegisters;
    BGSOnPlayerEnterVertibirdEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b260();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerEnterVertibirdEventSource::FUN_14044b260()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b260

// @f4 0x14044b300
namespace f4m_14044b300 {
struct BGSOnPlayerFallLongDistancesSink;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BGSOnPlayerFallLongDistancesSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerFallLongDistances>
struct BGSOnPlayerFallLongDistancesSource {
    BSSpinLock lock;
    BGSOnPlayerFallLongDistancesSinkPtrArray sinks;
    BGSOnPlayerFallLongDistancesSinkPtrArray pendingRegisters;
    BGSOnPlayerFallLongDistancesSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b300();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerFallLongDistancesSource::FUN_14044b300()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b300

// @f4 0x14044b3a0
namespace f4m_14044b3a0 {
struct BGSOnPlayerFireWeaponEventSink;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerFireWeaponEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerFireWeaponEvent>
struct BGSOnPlayerFireWeaponEventSource {
    BSSpinLock lock;
    BGSOnPlayerFireWeaponEventSinkPtrArray sinks;
    BGSOnPlayerFireWeaponEventSinkPtrArray pendingRegisters;
    BGSOnPlayerFireWeaponEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b3a0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerFireWeaponEventSource::FUN_14044b3a0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b3a0

// @f4 0x14044b440
namespace f4m_14044b440 {
struct BGSOnPlayerHealTeammateEventSink;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerHealTeammateEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerHealTeammateEvent>
struct BGSOnPlayerHealTeammateEventSource {
    BSSpinLock lock;
    BGSOnPlayerHealTeammateEventSinkPtrArray sinks;
    BGSOnPlayerHealTeammateEventSinkPtrArray pendingRegisters;
    BGSOnPlayerHealTeammateEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b440();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerHealTeammateEventSource::FUN_14044b440()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b440

// @f4 0x14044b4e0
namespace f4m_14044b4e0 {
struct BGSOnPlayerModArmorWeaponEventSink;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerModArmorWeaponEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerModArmorWeaponEvent>
struct BGSOnPlayerModArmorWeaponEventSource {
    BSSpinLock lock;
    BGSOnPlayerModArmorWeaponEventSinkPtrArray sinks;
    BGSOnPlayerModArmorWeaponEventSinkPtrArray pendingRegisters;
    BGSOnPlayerModArmorWeaponEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b4e0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerModArmorWeaponEventSource::FUN_14044b4e0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b4e0

// @f4 0x14044b580
namespace f4m_14044b580 {
struct BGSOnPlayerModRobotEventSink;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerModRobotEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerModRobotEvent>
struct BGSOnPlayerModRobotEventSource {
    BSSpinLock lock;
    BGSOnPlayerModRobotEventSinkPtrArray sinks;
    BGSOnPlayerModRobotEventSinkPtrArray pendingRegisters;
    BGSOnPlayerModRobotEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b580();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerModRobotEventSource::FUN_14044b580()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b580

// @f4 0x14044b620
namespace f4m_14044b620 {
struct BGSOnPlayerSwimmingEventSink;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerSwimmingEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerSwimmingEvent>
struct BGSOnPlayerSwimmingEventSource {
    BSSpinLock lock;
    BGSOnPlayerSwimmingEventSinkPtrArray sinks;
    BGSOnPlayerSwimmingEventSinkPtrArray pendingRegisters;
    BGSOnPlayerSwimmingEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b620();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerSwimmingEventSource::FUN_14044b620()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b620

// @f4 0x14044b6c0
namespace f4m_14044b6c0 {
struct BGSOnPlayerUseWorkBenchEventSink;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerUseWorkBenchEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerUseWorkBenchEvent>
struct BGSOnPlayerUseWorkBenchEventSource {
    BSSpinLock lock;
    BGSOnPlayerUseWorkBenchEventSinkPtrArray sinks;
    BGSOnPlayerUseWorkBenchEventSinkPtrArray pendingRegisters;
    BGSOnPlayerUseWorkBenchEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b6c0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerUseWorkBenchEventSource::FUN_14044b6c0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b6c0

// @f4 0x14044b760
namespace f4m_14044b760 {
struct BGSOnSpeechChallengeAvailableSink;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BGSOnSpeechChallengeAvailableSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnSpeechChallengeAvailable>
struct BGSOnSpeechChallengeAvailableSource {
    BSSpinLock lock;
    BGSOnSpeechChallengeAvailableSinkPtrArray sinks;
    BGSOnSpeechChallengeAvailableSinkPtrArray pendingRegisters;
    BGSOnSpeechChallengeAvailableSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b760();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnSpeechChallengeAvailableSource::FUN_14044b760()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b760

// @f4 0x14044b800
namespace f4m_14044b800 {
struct BGSRadiationDamageEventSink;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BGSRadiationDamageEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSRadiationDamageEvent>
struct BGSRadiationDamageEventSource {
    BSSpinLock lock;
    BGSRadiationDamageEventSinkPtrArray sinks;
    BGSRadiationDamageEventSinkPtrArray pendingRegisters;
    BGSRadiationDamageEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b800();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSRadiationDamageEventSource::FUN_14044b800()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b800

// @f4 0x14044b8a0
namespace f4m_14044b8a0 {
struct HolotapeChatterEventSink;  // BSTEventSink<HolotapeChatterEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct HolotapeChatterEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<HolotapeChatterEvent>
struct HolotapeChatterEventSource {
    BSSpinLock lock;
    HolotapeChatterEventSinkPtrArray sinks;
    HolotapeChatterEventSinkPtrArray pendingRegisters;
    HolotapeChatterEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b8a0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void HolotapeChatterEventSource::FUN_14044b8a0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b8a0

// @f4 0x14044b940
namespace f4m_14044b940 {
struct HolotapePlayEventSink;  // BSTEventSink<HolotapePlayEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct HolotapePlayEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<HolotapePlayEvent>
struct HolotapePlayEventSource {
    BSSpinLock lock;
    HolotapePlayEventSinkPtrArray sinks;
    HolotapePlayEventSinkPtrArray pendingRegisters;
    HolotapePlayEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b940();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void HolotapePlayEventSource::FUN_14044b940()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b940

// @f4 0x14044b9e0
namespace f4m_14044b9e0 {
struct TESActivateEventSink;  // BSTEventSink<TESActivateEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct TESActivateEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESActivateEvent>
struct TESActivateEventSource {
    BSSpinLock lock;
    TESActivateEventSinkPtrArray sinks;
    TESActivateEventSinkPtrArray pendingRegisters;
    TESActivateEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044b9e0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESActivateEventSource::FUN_14044b9e0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b9e0

// @f4 0x14044ba80
namespace f4m_14044ba80 {
struct TESActiveEffectApplyRemoveEventSink;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct TESActiveEffectApplyRemoveEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESActiveEffectApplyRemoveEvent>
struct TESActiveEffectApplyRemoveEventSource {
    BSSpinLock lock;
    TESActiveEffectApplyRemoveEventSinkPtrArray sinks;
    TESActiveEffectApplyRemoveEventSinkPtrArray pendingRegisters;
    TESActiveEffectApplyRemoveEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044ba80();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESActiveEffectApplyRemoveEventSource::FUN_14044ba80()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044ba80

// @f4 0x14044bb20
namespace f4m_14044bb20 {
struct TESActorLocationChangeEventSink;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct TESActorLocationChangeEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESActorLocationChangeEvent>
struct TESActorLocationChangeEventSource {
    BSSpinLock lock;
    TESActorLocationChangeEventSinkPtrArray sinks;
    TESActorLocationChangeEventSinkPtrArray pendingRegisters;
    TESActorLocationChangeEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044bb20();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESActorLocationChangeEventSource::FUN_14044bb20()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bb20

// @f4 0x14044bbc0
namespace f4m_14044bbc0 {
struct TESBookReadEventSink;  // BSTEventSink<TESBookReadEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct TESBookReadEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESBookReadEvent>
struct TESBookReadEventSource {
    BSSpinLock lock;
    TESBookReadEventSinkPtrArray sinks;
    TESBookReadEventSinkPtrArray pendingRegisters;
    TESBookReadEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044bbc0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESBookReadEventSource::FUN_14044bbc0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bbc0

// @f4 0x14044bc60
namespace f4m_14044bc60 {
struct TESCellAttachDetachEventSink;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct TESCellAttachDetachEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCellAttachDetachEvent>
struct TESCellAttachDetachEventSource {
    BSSpinLock lock;
    TESCellAttachDetachEventSinkPtrArray sinks;
    TESCellAttachDetachEventSinkPtrArray pendingRegisters;
    TESCellAttachDetachEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044bc60();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCellAttachDetachEventSource::FUN_14044bc60()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bc60

// @f4 0x14044bd00
namespace f4m_14044bd00 {
struct TESCellFullyLoadedEventSink;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct TESCellFullyLoadedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCellFullyLoadedEvent>
struct TESCellFullyLoadedEventSource {
    BSSpinLock lock;
    TESCellFullyLoadedEventSinkPtrArray sinks;
    TESCellFullyLoadedEventSinkPtrArray pendingRegisters;
    TESCellFullyLoadedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044bd00();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCellFullyLoadedEventSource::FUN_14044bd00()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bd00

// @f4 0x14044bda0
namespace f4m_14044bda0 {
struct TESCellReadyToApplyDecalsEventSink;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct TESCellReadyToApplyDecalsEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCellReadyToApplyDecalsEvent>
struct TESCellReadyToApplyDecalsEventSource {
    BSSpinLock lock;
    TESCellReadyToApplyDecalsEventSinkPtrArray sinks;
    TESCellReadyToApplyDecalsEventSinkPtrArray pendingRegisters;
    TESCellReadyToApplyDecalsEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044bda0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCellReadyToApplyDecalsEventSource::FUN_14044bda0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bda0

// @f4 0x14044be40
namespace f4m_14044be40 {
struct TESCombatEventSink;  // BSTEventSink<TESCombatEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct TESCombatEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCombatEvent>
struct TESCombatEventSource {
    BSSpinLock lock;
    TESCombatEventSinkPtrArray sinks;
    TESCombatEventSinkPtrArray pendingRegisters;
    TESCombatEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044be40();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCombatEventSource::FUN_14044be40()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044be40

// @f4 0x14044bee0
namespace f4m_14044bee0 {
struct TESCommandModeCompleteCommandEventSink;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct TESCommandModeCompleteCommandEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCommandModeCompleteCommandEvent>
struct TESCommandModeCompleteCommandEventSource {
    BSSpinLock lock;
    TESCommandModeCompleteCommandEventSinkPtrArray sinks;
    TESCommandModeCompleteCommandEventSinkPtrArray pendingRegisters;
    TESCommandModeCompleteCommandEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044bee0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCommandModeCompleteCommandEventSource::FUN_14044bee0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bee0

// @f4 0x14044bf80
namespace f4m_14044bf80 {
struct TESCommandModeEnterEventSink;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct TESCommandModeEnterEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCommandModeEnterEvent>
struct TESCommandModeEnterEventSource {
    BSSpinLock lock;
    TESCommandModeEnterEventSinkPtrArray sinks;
    TESCommandModeEnterEventSinkPtrArray pendingRegisters;
    TESCommandModeEnterEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044bf80();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCommandModeEnterEventSource::FUN_14044bf80()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bf80
