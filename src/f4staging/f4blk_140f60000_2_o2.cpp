// src/f4staging/f4blk_140f60000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include <math.h>
#include "TESForm.h"

// @f4 0x140f62040
namespace f4m_140f62040 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    float m30;
    float m34;
    float m38;
    float m3c;
    int m40;
    int m44;
    int m48;
    unsigned int m4c;
    int m50;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_140f62040(Object* apArg1)
{
    float fLast360LOSTimeStamp = -3.4028234663852886e+38f;

    apArg1->m4c = 0xfc18fc18;
    (&apArg1->m50)[0] &= -0x80;

    apArg1->m40 = *(int*)&fLast360LOSTimeStamp;
    fLast360LOSTimeStamp = -3.4028234663852886e+38f;
    apArg1->m44 = *(int*)&fLast360LOSTimeStamp;
    fLast360LOSTimeStamp = -3.4028234663852886e+38f;
    apArg1->m48 = *(int*)&fLast360LOSTimeStamp;

    apArg1->m10 = DAT_145c08da0;
    apArg1->m14 = DAT_145c08da4;
    apArg1->m18 = DAT_145c08da8;
    apArg1->m1c = DAT_145c08da0;
    apArg1->m20 = DAT_145c08da4;
    apArg1->m24 = DAT_145c08da8;
    apArg1->m28 = DAT_145c08da0;
    apArg1->m2c = DAT_145c08da4;
    apArg1->m30 = DAT_145c08da8;
    apArg1->m34 = DAT_145c08da0;
    apArg1->m38 = DAT_145c08da4;
    apArg1->m3c = DAT_145c08da8;
}
}   // namespace f4m_140f62040

// @f4 0x140f62120
namespace f4m_140f62120 {
struct Params_140f62120 {
	uint8_t unk00[0x10];
	uint32_t unk10;
	uint32_t unk14;
	uint32_t unk18;
	uint32_t unk1c;
	uint32_t unk20;
	uint32_t unk24;
	uint32_t unk28;
	uint32_t unk2c;
	uint32_t unk30;
	uint8_t unk34[0xc];
	uint32_t unk40;
	uint32_t unk44;
	uint32_t unk48;
	uint32_t unk4c;
	uint32_t modeBits : 2;
	uint32_t flagBit2 : 1;
	uint32_t flagBit3 : 1;
	uint32_t levelBits : 3;
	uint32_t unk50High : 25;
};

void FUN_140f62120(Params_140f62120* dest, const Params_140f62120* source)
{
	if (!source)
		return;
	dest->unk4c = source->unk4c;
	dest->modeBits = source->modeBits;
	dest->flagBit2 = (uint8_t)source->flagBit2;
	dest->flagBit3 = (uint8_t)source->flagBit3;
	dest->levelBits = source->levelBits;
	dest->unk40 = source->unk40;
	dest->unk10 = source->unk10;
	dest->unk14 = source->unk14;
	dest->unk18 = source->unk18;
	dest->unk1c = source->unk1c;
	dest->unk20 = source->unk20;
	dest->unk24 = source->unk24;
	dest->unk44 = source->unk44;
	dest->unk28 = source->unk28;
	dest->unk2c = source->unk2c;
	dest->unk30 = source->unk30;
	dest->unk48 = source->unk48;
}
}   // namespace f4m_140f62120

// @f4 0x140f621f0
namespace f4m_140f621f0 {
struct BGSSaveGameBuffer;
void FUN_140d0a110(BGSSaveGameBuffer* buffer, uint32_t requiredSize);

void FUN_140d09f30(BGSSaveGameBuffer*, const void*, uint32_t, uint32_t);

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& source) : x(source.x), y(source.y), z(source.z) {}
    NiPoint3& operator=(const NiPoint3& source) {
        x = source.x;
        y = source.y;
        z = source.z;
        return *this;
    }
};

struct BGSSaveGameBuffer {
    void* unknown00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    template<class T>
    void Write(T value) {
        const uint32_t end = size + sizeof(value);
        if (end > capacity)
            FUN_140d0a110(this, end);
        *reinterpret_cast<T*>(data + size) = value;
        size = end;
    }
    void WriteByte(uint8_t value) { WriteData(&value, sizeof(value)); }
    void WriteData(const void* source, uint32_t length) {
        switch (length) {
        case 1: Write(*static_cast<const uint8_t*>(source)); break;
        case 2: Write(*static_cast<const uint16_t*>(source)); break;
        case 4: Write(*static_cast<const uint32_t*>(source)); break;
        default: FUN_140d09f30(this, source, length, 0);
        }
    }
};

struct DetectionLevel { int16_t current, previous; };
struct DetectionTime { float value; };
void FUN_140f5f4a0(const DetectionLevel*, BGSSaveGameBuffer&);
void FUN_140e8f180(const DetectionTime*, BGSSaveGameBuffer&);
struct NiRefObject { uint8_t state[0x10]; };
class DetectionState : public NiRefObject {
public:
    NiPoint3 locations[4];
    DetectionTime times[3];
    DetectionLevel level;
    uint32_t flags;
    void SaveGame(BGSSaveGameBuffer& buffer) const;
};

// src: DetectionState RTTI, caller in ActorKnowledge and the paired level/time serializers.
void DetectionState::SaveGame(BGSSaveGameBuffer& buffer) const
{
    FUN_140f5f4a0(&level, buffer);
    buffer.WriteByte((flags >> 2) & 1);
    buffer.WriteByte((flags >> 3) & 1);
    buffer.WriteByte((flags >> 4) & 7);
    buffer.WriteByte(flags & 3);
    buffer.Write(locations[0]);
    buffer.Write(locations[1]);
    buffer.Write(locations[2]);
    buffer.Write(locations[3]);
    FUN_140e8f180(&times[0], buffer);
    FUN_140e8f180(&times[1], buffer);
    FUN_140e8f180(&times[2], buffer);
}
}   // namespace f4m_140f621f0

// @f4 0x140f62420
namespace f4m_140f62420 {
// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
class AITimeStamp
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTime;
};

// src: PC_PDB_2019
class DetectionLevels
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint32_t uiLevels;
};

// src: PC_PDB_2019
class DetectionState : public NiRefObject
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPoint3 Last360LOSLocation;            // 10
    NiPoint3 LastVisibleLocation;           // 1c
    NiPoint3 LastDetectedLocation;          // 28
    NiPoint3 DetectedEventLocation;         // 34
    AITimeStamp fLast360LOSTimeStamp;       // 40
    AITimeStamp fLastDetectedTimeStamp;     // 44
    AITimeStamp fDetectionRunTimeStamp;     // 48
    DetectionLevels DetectionLevel;         // 4c
    uint32_t nDetectionType : 2;            // 50
    uint32_t bLOS : 1;
    uint32_t b360LOS : 1;
    uint32_t nLOSLocation : 3;
};

// src: PC_PDB_2019 0x140f62420
void DetectionState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    DetectionLevel.LoadGame(apLoadGameBuffer);
    {
        uint8_t data;
        apLoadGameBuffer->LoadDataEndian(&data, sizeof(data), sizeof(data));
        bLOS = data;
        apLoadGameBuffer->LoadDataEndian(&data, sizeof(data), sizeof(data));
        b360LOS = data;
        apLoadGameBuffer->LoadDataEndian(&data, sizeof(data), sizeof(data));
        nLOSLocation = data;
        apLoadGameBuffer->LoadDataEndian(&data, sizeof(data), sizeof(data));
        nDetectionType = data;
    }
    apLoadGameBuffer->LoadDataEndian(&Last360LOSLocation, sizeof(NiPoint3), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&LastVisibleLocation, sizeof(NiPoint3), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&LastDetectedLocation, sizeof(NiPoint3), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&DetectedEventLocation, sizeof(NiPoint3), sizeof(float));
    fLast360LOSTimeStamp.LoadGame(apLoadGameBuffer);
    fLastDetectedTimeStamp.LoadGame(apLoadGameBuffer);
    fDetectionRunTimeStamp.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_140f62420

// @f4 0x140f62560
namespace f4m_140f62560 {
extern char DAT_142c4cc38;
extern long DAT_145c08e70;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140f62560 {
public:
    void* vtbl;         // +0x00

    Cls140f62560* FUN_140f62560(int flags);
};

Cls140f62560* Cls140f62560::FUN_140f62560(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140f62560

// @f4 0x140f62670
namespace f4m_140f62670 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f62670(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f62670

// @f4 0x140f626c0
namespace f4m_140f626c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f626c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f626c0

// @f4 0x140f62720
namespace f4m_140f62720 {
void FUN_140011500(void* target);

int32_t FUN_140f62720(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_140f62720

// @f4 0x140f62750
namespace f4m_140f62750 {
void FUN_1400115b0(void* target);

int32_t FUN_140f62750(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_140f62750

// @f4 0x140f627d0
namespace f4m_140f627d0 {
struct Object
{
	unsigned int u0;
	unsigned int u4;
};


Object* FUN_140f627d0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u4 = 0x3f800000;
	return apThis;
}
}   // namespace f4m_140f627d0

// @f4 0x140f62a70
namespace f4m_140f62a70 {
extern char DAT_1458d51d0;


class IAnimationGraphManagerHolder
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void GetGraphVariableFloat(const void* asVariable, float& arValue) const;
};

class TESObjectREFR
{
public:
    char pad00[0x48];
    IAnimationGraphManagerHolder animGraph;     // 0x48

    float GetScale() const;
};

class Actor : public TESObjectREFR
{
};

template <class T, class V>
class ActorSpeedChannel
{
public:
    V LastSpeed;    // 0x00
    V fScale;       // 0x04

protected:
    void Reset(const T& arActorC);
};

// src: PC_PDB_2019 0x140f62a70
template <class T, class V>
void ActorSpeedChannel<T, V>::Reset(const T& arActorC)
{
    arActorC.animGraph.GetGraphVariableFloat(&DAT_1458d51d0, LastSpeed);
    V scale = arActorC.GetScale();
    fScale = scale;
    if (!(scale >= 1.192092896e-07F /* FLT_EPSILON */))
        fScale = 1.0f;
}

template class ActorSpeedChannel<Actor, float>;
}   // namespace f4m_140f62a70

// @f4 0x140f62ad0
namespace f4m_140f62ad0 {
class ScaledValueSource;
extern float DAT_14379b56c;                          // the scale
float FUN_140db8880(ScaledValueSource* source);      // the value scaled

// src: the function's name is not known. Writes the fourth argument's value (FUN_140db8880) times DAT_14379b56c to the fifth.
void FUN_140f62ad0(void* a, void* b, void* c, ScaledValueSource* source, float* result)
{
    *result = FUN_140db8880(source) * DAT_14379b56c;
}
}   // namespace f4m_140f62ad0

// @f4 0x140f62b00
namespace f4m_140f62b00 {
class ScaledValueSource;
extern float DAT_14379b56c;                          // the scale
float FUN_140db88a0(ScaledValueSource* source);      // the value scaled

// src: the function's name is not known. Writes the fourth argument's value (FUN_140db88a0) times DAT_14379b56c to the fifth.
void FUN_140f62b00(void* a, void* b, void* c, ScaledValueSource* source, float* result)
{
    *result = FUN_140db88a0(source) * DAT_14379b56c;
}
}   // namespace f4m_140f62b00

// @f4 0x140f62b30
namespace f4m_140f62b30 {
struct Integer {
    int value;
};

Integer* FUN_140f62b30(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_140f62b30

// @f4 0x140f62ca0
namespace f4m_140f62ca0 {
struct Callback
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098(const char* source, void* context);
};

struct Object
{
    uint8_t unknown000[0x48];
    Callback callback;
};

extern unsigned char DAT_1458d51d8[];

void FUN_140f62ca0(void* context, Object* object)
{
    object->callback.unknown098((const char*)DAT_1458d51d8, context);
}
}   // namespace f4m_140f62ca0

// @f4 0x140f62cd0
namespace f4m_140f62cd0 {
class ScaledValueSource;
extern float DAT_14379b56c;                          // the scale
float FUN_140db88c0(ScaledValueSource* source);      // the value scaled

// src: the function's name is not known. Writes the fourth argument's value (FUN_140db88c0) times DAT_14379b56c to the fifth.
void FUN_140f62cd0(void* a, void* b, void* c, ScaledValueSource* source, float* result)
{
    *result = FUN_140db88c0(source) * DAT_14379b56c;
}
}   // namespace f4m_140f62cd0

// @f4 0x140f62d00
namespace f4m_140f62d00 {
struct Object
{
	unsigned int u0;
	unsigned char u4;
};


Object* FUN_140f62d00(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u4 = 0;
	return apThis;
}
}   // namespace f4m_140f62d00

// @f4 0x140f62d20
namespace f4m_140f62d20 {
// src: PDB 1.10.155 (class BSFixedString)
class BSFixedString;

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT: the enumerators this function passes)
enum DEFAULT_OBJECT
{
    DO_ACTION_TURN_RIGHT = 0x60,
    DO_ACTION_TURN_LEFT = 0x61,
    DO_ACTION_TURN_STOP = 0x62,
    DO_ACTION_MOVE_FORWARD = 0x63,
    DO_ACTION_MOVE_BACKWARD = 0x64,
    DO_ACTION_MOVE_LEFT = 0x65,
    DO_ACTION_MOVE_RIGHT = 0x66
};

// src: PC_PDB_2019 0x140e39300 (QueueAnimationAction); src: PDB 1.10.155 (class, member and its parameter)
class AIProcess
{
public:
    void QueueAnimationAction(const DEFAULT_OBJECT& arAction);
};

class BSPathingLocation;

// src: PDB 1.10.155 (struct IMovementState: the virtual functions up to DoGetRotationSpeed in the PDB's order; the size, 0x8)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation&) const;
    virtual void DoGetLocation(NiPoint3&) const;
    virtual void DoGetEulerAngles(NiPoint3&) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const;
};

// src: PDB 1.10.155 (class ActorState: base; the size, 0x10)
class ActorState : public IMovementState
{
public:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int& arOut) const;

    bool GetFreezeGraphLocomotionChannel() const;  // src: PC_PDB_2019 0x140db79c0
    float GetDirection();                          // src: PC_PDB_2019 0x140db8860
    float GetDesiredSpeed() const;                 // src: PC_PDB_2019 0x140db8820

    uint8_t unknown138[0x1c8];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x188];
};

// a float constant with no name in the shared map (src: PDB 1.10.155)
extern const float DAT_14379b568;

// src: PDB 1.10.155 (class template and its members)
template <class TActor, class TChannelValue>
class ActorDirectionChannel
{
public:
    TChannelValue LastDirection;  // 00
    bool bLastFrozen;      // 04

protected:
    void operator()(const BSFixedString& __formal, const bool abAllowEventQueuesC, const TActor& arActorC,
                    TChannelValue& arfVal);
};

// src: PC_PDB_2019 0x140f62d20 (function name and the locals)
template <>
void ActorDirectionChannel<Actor, float>::operator()(const BSFixedString& __formal, const bool abAllowEventQueuesC,
                                                     const Actor& arActorC, float& arfVal)
{
    bool bfreezeDirection = false;
    arActorC.GetGraphVariableImpl(2, bfreezeDirection);
    if ((!bfreezeDirection && arActorC.GetFreezeGraphLocomotionChannel()) || (bfreezeDirection && bfreezeDirection == bLastFrozen))
    {
        arfVal = LastDirection;
        bLastFrozen = bfreezeDirection;
    }
    else
    {
        float fDir = const_cast<Actor&>(arActorC).GetDirection();  // Q14: the raw direction before wrapping, kept for the bytes (549 B with it, 549 B without but the bytes still differ; the PDB lists no such local)
        const float fTwoPi = DAT_14379b568;  // Q14: the two-pi constant, kept for the bytes (549 B with it, 568 B without; the PDB lists no such local)
        arfVal = fDir;
        if (fTwoPi >= 0.0f)
        {
            if (fDir > fTwoPi)
                arfVal = fmodf(fDir, fTwoPi);
            else if (!(fDir >= 0.0f))
                arfVal = fmodf(fDir, fTwoPi) + fTwoPi;
        }
        arfVal /= fTwoPi;

        if (abAllowEventQueuesC)
        {
            int isyncForward = 0;
            if (arActorC.GetGraphVariableImpl(13, isyncForward))
            {
                bool bSyncForward = isyncForward == 0;  // Q14: whether the graph wants forward sync, kept for the bytes (549 B with it, 555 B without; the PDB lists no such local)
                float fSpeedFactor = (!bSyncForward && arActorC.GetDesiredSpeed() > 5.0f) ? -1.0f : 1.0f;  // Q14: the signed speed factor before scaling, kept for the bytes (549 B with it, 598 B without; the PDB lists no such local)
                fSpeedFactor *= 0.025f;
                bool bOutsideZone = !(arfVal >= fSpeedFactor + 0.25f) || arfVal + 1.1920928955078125e-07f >= 0.75f - fSpeedFactor;  // Q14: whether the wrapped direction lies in the turn zone, kept for the bytes (549 B with it, 586 B without; the PDB lists no such local)
                if (bSyncForward != bOutsideZone)
                {
                    DEFAULT_OBJECT eAction = bOutsideZone ? DO_ACTION_MOVE_FORWARD : DO_ACTION_MOVE_BACKWARD;  // Q14: the action to queue, kept for the bytes (549 B with it, 549 B without but the bytes still differ; the PDB lists no such local)
                    if (arActorC.pCurrentProcess)
                        arActorC.pCurrentProcess->QueueAnimationAction(eAction);
                }
            }

            bool bLastInHalf = LastDirection > 0.0f && !(LastDirection > 0.5f);  // Q14: whether the stored direction lies in the first half, kept for the bytes (with the next flag: 549 B with both, 568 B without both; the PDB lists no such local)
            bool bCurrInHalf = arfVal > 0.0f && !(arfVal > 0.5f);  // Q14: whether the new direction lies in the first half, kept for the bytes (with the previous flag: 549 B with both, 568 B without both; the PDB lists no such local)
            if (bLastInHalf != bCurrInHalf)
            {
                DEFAULT_OBJECT eAction = bCurrInHalf ? DO_ACTION_MOVE_RIGHT : DO_ACTION_MOVE_LEFT;  // Q14: the action to queue, kept for the bytes (549 B with it, 549 B without but the bytes still differ; the PDB lists no such local)
                if (arActorC.pCurrentProcess)
                    arActorC.pCurrentProcess->QueueAnimationAction(eAction);
            }
        }

        LastDirection = arfVal;
    }
    bLastFrozen = bfreezeDirection;
}
}   // namespace f4m_140f62d20

// @f4 0x140f62f50
namespace f4m_140f62f50 {
extern unsigned char DAT_1458d51f8[];

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088(int count, uint32_t* values);
    virtual void unknown090();
    virtual void unknown098(void* source, uint32_t* values);
};

struct Container
{
    uint8_t unknown000[0x48];
    Object object;
};

void FUN_140f62f50(uint32_t* target, Container* container)
{
    container->object.unknown098(DAT_1458d51f8, target);
    container->object.unknown088(2, target + 1);
}
}   // namespace f4m_140f62f50

// @f4 0x140f62fa0
namespace f4m_140f62fa0 {
struct Object
{
	unsigned int u0;
	unsigned char u4;
};


Object* FUN_140f62fa0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u4 = 0;
	return apThis;
}
}   // namespace f4m_140f62fa0

// @f4 0x140f62fc0
namespace f4m_140f62fc0 {
// src: PC_PDB_2019 RAD_TO_DEG
extern const float DAT_14379b56c;

class BSFixedString;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

// src: RTTI and modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

private:
    unsigned int refCount;
};

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: RTTI and PC_PDB_2019 0x140d4d1e0
class IAnimationGraphManagerHolder {
public:
    bool GetGraphVariable(unsigned int index, bool& value) const
    {
        return GetGraphVariableImpl(index, value);
    }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    // The unused virtual slots are named by their position in the interface.
    virtual void UnknownGraphOperation02();
    virtual void UnknownGraphOperation03();
    virtual void UnknownGraphOperation04();
    virtual void UnknownGraphOperation05();
    virtual void UnknownGraphOperation06();
    virtual void UnknownGraphOperation07();
    virtual void UnknownGraphOperation08();
    virtual void UnknownGraphOperation09();
    virtual void UnknownGraphOperation10();
    virtual void UnknownGraphOperation11();
    virtual void UnknownGraphOperation12();
    virtual void UnknownGraphOperation13();
    virtual void UnknownGraphOperation14();
    virtual void UnknownGraphOperation15();
    virtual void UnknownGraphOperation16();
    virtual bool GetGraphVariableImpl(unsigned int index, bool& value) const;
};

// src: RTTI
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder {
};

// src: PC_PDB_2019 0x140db79c0 and 0x140db8860
class Actor : public TESObjectREFR {
public:
    bool GetFreezeGraphLocomotionChannel() const;
    float GetDirection();
};

// src: PC_PDB_2019 0x140f62fc0
template <class ActorType, class ValueType>
class ActorDirectionDegreesChannel {
protected:
    void operator()(const BSFixedString&, bool, const ActorType& actor, ValueType& direction);

private:
    float LastDirection;
    bool bLastFrozen;
};

// src: PC_PDB_2019 0x140f62fc0
template <class ActorType, class ValueType>
void ActorDirectionDegreesChannel<ActorType, ValueType>::operator()(
    const BSFixedString&, bool, const ActorType& actor, ValueType& direction)
{
    // src: reasoned name for the graph variable read by this channel
    const unsigned int freezeDirectionIndex = 2;
    bool frozen = false;
    actor.GetGraphVariable(freezeDirectionIndex, frozen);

    if ((!frozen && actor.GetFreezeGraphLocomotionChannel()) || (frozen && frozen == bLastFrozen)) {
        direction = LastDirection;
    } else {
        const float minDirection = -180.0f;
        const float maxDirection = 180.0f;
        const float fullTurn = 360.0f;
        direction = -(const_cast<ActorType&>(actor).GetDirection() * DAT_14379b56c);

        if (direction > maxDirection) {
            direction = fmodf(direction - minDirection, fullTurn) - maxDirection;
        } else if (!(direction >= minDirection)) {
            direction = fmodf(direction - minDirection, fullTurn) + maxDirection;
        }

        LastDirection = direction;
    }
    bLastFrozen = frozen;
}

template void ActorDirectionDegreesChannel<Actor, float>::operator()(
    const BSFixedString&, bool, const Actor&, float&);
}   // namespace f4m_140f62fc0
