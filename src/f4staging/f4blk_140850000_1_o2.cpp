// src/f4staging/f4blk_140850000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1408516b0
namespace f4m_1408516b0 {
// src: PC_PDB_2019 0x1408516b0

extern volatile long DAT_145c08e70;  // NiRefObject live-object count

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0;  // the shared origin point

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;  // 0x08
};

class CombatObject : public NiRefObject
{
public:
};

class CombatChargingSearchData : public CombatObject
{
public:
    CombatChargingSearchData(float afChargeDistance, float afRange, bool abConsiderDirectPath, bool abIsSideChosen, bool abSidePreference);
    virtual ~CombatChargingSearchData();

    NiPoint3 StartLocation;       // 0x10
    NiPoint3 GoalLocation;        // 0x1c
    NiPoint3 StartDirection;      // 0x28
    NiPoint3 ChosenLocation;      // 0x34
    float fStartAngle;            // 0x40
    float fGoalAngle;             // 0x44
    float fCurrentAngle;          // 0x48
    float fStartDistance;         // 0x4c
    float fChargeDistance;        // 0x50
    float fRange;                 // 0x54
    unsigned int uiDirection;     // 0x58
    bool bConsiderDirectPath;     // 0x5c
    bool bIsSideChosen;           // 0x5d
    bool bSidePreference;         // 0x5e
};

CombatChargingSearchData::CombatChargingSearchData(float afChargeDistance, float afRange, bool abConsiderDirectPath, bool abIsSideChosen, bool abSidePreference) :
    StartLocation(DAT_145c08da0),
    GoalLocation(DAT_145c08da0),
    StartDirection(DAT_145c08da0),
    ChosenLocation(DAT_145c08da0),
    fStartAngle(0.0f),
    fGoalAngle(0.0f),
    fCurrentAngle(0.0f),
    fStartDistance(0.0f),
    fChargeDistance(afChargeDistance),
    fRange(afRange),
    uiDirection(0),
    bConsiderDirectPath(abConsiderDirectPath),
    bIsSideChosen(abIsSideChosen),
    bSidePreference(abSidePreference)
{
}
}   // namespace f4m_1408516b0

// @f4 0x1408518b0
namespace f4m_1408518b0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer*, unsigned int);
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* buffer;
    unsigned int size, bufferPosition;

    template<class T> void Write(T value) {
        unsigned int end = bufferPosition + sizeof(T);
        if (end > size)
            FUN_140d0a110(this, end);
        *reinterpret_cast<T*>(buffer + bufferPosition) = value;
        bufferPosition = end;
    }
};

class CombatObject : public NiRefObject {
public:
    virtual unsigned int GetObjectID() const;
    virtual void Save(BGSSaveGameBuffer& output) const;
};

class CombatChargingSearchData : public CombatObject {
public:
    NiPoint3 searchPoints[4];
    float searchValues[6];
    unsigned int searchState;
    unsigned char searchFlags[3];

    void Save(BGSSaveGameBuffer& output) const;
};

// src: RTTI and the paired save and load functions
void CombatChargingSearchData::Save(BGSSaveGameBuffer& output) const {
    output.Write(searchPoints[0]);
    output.Write(searchPoints[1]);
    output.Write(searchPoints[2]);
    output.Write(searchPoints[3]);
    output.Write(searchValues[0]);
    output.Write(searchValues[1]);
    output.Write(searchValues[2]);
    output.Write(searchValues[3]);
    output.Write(searchValues[4]);
    output.Write(searchValues[5]);
    output.Write(searchState);
    output.Write(searchFlags[0]);
    output.Write(searchFlags[1]);
    output.Write(searchFlags[2]);
}
}   // namespace f4m_1408518b0

// @f4 0x140851b70
namespace f4m_140851b70 {
struct Buffer{void FUN_140d06e20(const void*,unsigned,unsigned);};struct Point{float x,y,z;};struct Form{void* unk00;void* unk08;Point field10;Point field1c;Point field28;Point field34;unsigned field40;unsigned field44;unsigned field48;unsigned field4c;unsigned field50;unsigned field54;unsigned field58;bool field5c;bool field5d;bool field5e;void FUN_140851b70(Buffer*);};
void Form::FUN_140851b70(Buffer* b){b->FUN_140d06e20(&field10,12,4);b->FUN_140d06e20(&field1c,12,4);b->FUN_140d06e20(&field28,12,4);b->FUN_140d06e20(&field34,12,4);b->FUN_140d06e20(&field40,4,4);b->FUN_140d06e20(&field44,4,4);b->FUN_140d06e20(&field48,4,4);b->FUN_140d06e20(&field4c,4,4);b->FUN_140d06e20(&field50,4,4);b->FUN_140d06e20(&field54,4,4);b->FUN_140d06e20(&field58,4,4);b->FUN_140d06e20(&field5c,1,1);b->FUN_140d06e20(&field5d,1,1);b->FUN_140d06e20(&field5e,1,1);}
}   // namespace f4m_140851b70

// @f4 0x140851d20
namespace f4m_140851d20 {
extern "C" void FUN_141095ff0(void* self);
extern "C" float FUN_1411dad10(int value);

extern "C" void FUN_140851d20(void* self)
{
    FUN_141095ff0(self);
    uint8_t* obj = *reinterpret_cast<uint8_t**>(self);
    uint8_t* sub = *reinterpret_cast<uint8_t**>(obj + 0x170);
    sub[0x83] &= 0xF3;
    uint8_t* target = *reinterpret_cast<uint8_t**>(*reinterpret_cast<uint8_t**>(self) + 0x170);
    float result = FUN_1411dad10(5);
    *reinterpret_cast<float*>(target + 0x90) = result;
}
}   // namespace f4m_140851d20

// @f4 0x140851d70
namespace f4m_140851d70 {
// src: reasoned name. The fields this function touches.
struct Record_140851d70 {
    char unk0[0x30];
    void* value;  // 30
};

void FUN_141096310(Record_140851d70* record);  // the first step
void FUN_14108bbf0(void* target, void* value);  // the call

// src: reasoned name. Runs the first step, then calls 0x14108bbf0 on the target with the value at +0x30.
void FUN_140851d70(Record_140851d70* record, void* target)
{
    FUN_141096310(record);
    FUN_14108bbf0(target, record->value);
}
}   // namespace f4m_140851d70

// @f4 0x140851db0
namespace f4m_140851db0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* FUN_14108b190(LoadSource* a_source);

class LoadedObject_140851db0;

void FUN_141096330(LoadedObject_140851db0* a_object, LoadSource* a_source);

// Loads the first part through FUN_141096330, then the object pointer at +0x30 from the source.
class LoadedObject_140851db0
{
public:
	void FUN_140851db0(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
};

void LoadedObject_140851db0::FUN_140851db0(LoadSource* a_source)
{
	FUN_141096330(this, a_source);
	m_object = FUN_14108b190(a_source);
}
}   // namespace f4m_140851db0

// @f4 0x140851e10
namespace f4m_140851e10 {
struct Flags
{
    uint8_t unknown000[0x48];
    uint32_t unknown048;
};

struct Holder
{
    uint8_t unknown000[0x118];
    Flags* unknown118;
};

struct Settings
{
    uint8_t unknown000[0x58];
    uint32_t unknown058;
};

struct Object
{
    Holder* unknown000;
    uint8_t unknown008[0x18];
    Settings* unknown020;
};

struct Params
{
    uint8_t unknown000[0x10];
    float unknown010;
    float unknown014;
};

uint32_t FUN_140851e10(Object* object, const Params* params)
{
    uint32_t flags;
    Holder* holder = object->unknown000;
    Flags* flagsPtr = holder->unknown118;
    if (flagsPtr != nullptr)
    {
        flags = flagsPtr->unknown048 & 0xf;
    }
    else
    {
        flags = object->unknown020->unknown058;
    }
    int32_t lowValue = static_cast<int32_t>(params->unknown014);
    int32_t highValue = static_cast<int32_t>(params->unknown010);
    return (static_cast<uint32_t>((lowValue & 0x3fff) << 4)
          | static_cast<uint32_t>((highValue << 18) & 0xfffc0000))
          | flags;
}
}   // namespace f4m_140851e10
