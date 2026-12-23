// src/f4staging/f4blk_141c30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cfloat>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c38030
namespace f4m_141c38030 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
};

extern void* DAT_142e21318[];
void FUN_141c396a0(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

Object* FUN_141c38030(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_141c396a0(apThis, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	apThis->pVtable = DAT_142e21318;
	apThis->u60 = 0x7f7fffff7f7fffff;
	apThis->u68 = 0x7f7fffff7f7fffff;
	apThis->u70 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c38030

// @f4 0x141c38080
namespace f4m_141c38080 {
struct NiQuaternion {
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiQuatTransform {
public:
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;

    NiQuatTransform(const NiQuatTransform& rhs) {
        m_kTranslate = rhs.m_kTranslate;
        m_kRotate = rhs.m_kRotate;
        m_fScale = rhs.m_fScale;
    }
};

class NiBSplineTransformInterpolator {
public:
    virtual ~NiBSplineTransformInterpolator();
    NiBSplineTransformInterpolator(NiQuatTransform kPoseValue);

    uint64_t m_base08;
    uint64_t m_base10;
    uint64_t m_base18;
    uint64_t m_base20;
    uint64_t m_base28;
    uint64_t m_base30;
    uint64_t m_base38;
    uint64_t m_base40;
    uint64_t m_base48;
    uint64_t m_base50;
    uint64_t m_base58;
};

class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator {
public:
    float m_afCompScalars[6];

    NiBSplineCompTransformInterpolator(NiQuatTransform kPoseValue);
};

// src: PC_PDB_2019 0x141c38080
NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator(NiQuatTransform kPoseValue)
    : NiBSplineTransformInterpolator(kPoseValue)
{
    for (unsigned int ui = 0; ui < 6; ++ui) {
        m_afCompScalars[ui] = FLT_MAX;
    }
}
}   // namespace f4m_141c38080

// @f4 0x141c38450
namespace f4m_141c38450 {
class NiBSplineCompTransformInterpolator;

bool FUN_141c38450(const NiBSplineCompTransformInterpolator*)
{
    return true;
}
}   // namespace f4m_141c38450

// @f4 0x141c38460
namespace f4m_141c38460 {
void FUN_141c37f50();

void FUN_141c38460(void)
{
    FUN_141c37f50();
    return;
}
}   // namespace f4m_141c38460

// @f4 0x141c38470
namespace f4m_141c38470 {
void FUN_141c55c40();

void FUN_141c38470(void)
{
    FUN_141c55c40();
    return;
}
}   // namespace f4m_141c38470

// @f4 0x141c38480
namespace f4m_141c38480 {
void FUN_141c55c40();

void FUN_141c38480(void)
{
    FUN_141c55c40();
    return;
}
}   // namespace f4m_141c38480

// @f4 0x141c38490
namespace f4m_141c38490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c55c40(void*, int);

void* FUN_141c38490(void* apArg1, int apArg2)
{
    FUN_141c55c40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c38490

// @f4 0x141c384f0
namespace f4m_141c384f0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b9b0;

class NiBSplineCompTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompTransformInterpolator::GetRTTI() const
{
    return &DAT_145c0b9b0;
}
}   // namespace f4m_141c384f0

// @f4 0x141c38500
namespace f4m_141c38500 {
void FUN_141c2bd50();

void FUN_141c38500(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c38500

// @f4 0x141c38510
namespace f4m_141c38510 {
void FUN_141c2bd80();

void FUN_141c38510(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c38510

// @f4 0x141c38520
namespace f4m_141c38520 {
void FUN_141c2bd70();

void FUN_141c38520(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c38520

// @f4 0x141c38530
namespace f4m_141c38530 {
void FUN_141c2bd60();

void FUN_141c38530(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c38530

// @f4 0x141c38540
namespace f4m_141c38540 {
void FUN_141c2bd40();

void FUN_141c38540(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c38540

// @f4 0x141c38640
namespace f4m_141c38640 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
};

void FUN_141c558f0();

void FUN_141c38640(Object* apThis, Arg1* apArg1)
{
	FUN_141c558f0();
	apArg1->u30 = apThis->u30;
	unsigned int v0 = apThis->u34;
	apArg1->u34 = v0;
}
}   // namespace f4m_141c38640

// @f4 0x141c38680
namespace f4m_141c38680 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBSplineFloatInterpolator@@); the two fields this function streams
struct NiBSplineFloatInterpolatorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
};

void FUN_141c559a0(NiBSplineFloatInterpolatorView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiBSplineFloatInterpolator) and RTTI. Streams the base part, then
// the fields at +0x30 and +0x34.
void LoadBinary(NiBSplineFloatInterpolatorView* object, PairStream& stream)
{
    FUN_141c559a0(object, stream);
    PairLoadBinary(stream, object->value30);
    PairLoadBinary(stream, object->value34);
}
}   // namespace f4m_141c38680

// @f4 0x141c386f0
namespace f4m_141c386f0 {
void FUN_141c55a70();

void FUN_141c386f0(void)
{
    FUN_141c55a70();
    return;
}
}   // namespace f4m_141c386f0

// @f4 0x141c38700
namespace f4m_141c38700 {
unsigned char FUN_141c55a80();

bool FUN_141c38700()
{
    unsigned char result = FUN_141c55a80();
    return result != 0;
}
}   // namespace f4m_141c38700

// @f4 0x141c38720
namespace f4m_141c38720 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBSplineFloatInterpolator@@); the two fields this function streams
struct NiBSplineFloatInterpolatorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
};

void FUN_141c55af0(NiBSplineFloatInterpolatorView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiBSplineFloatInterpolator) and RTTI. Streams the base part, then
// the fields at +0x30 and +0x34.
void SaveBinary(NiBSplineFloatInterpolatorView* object, PairStream& stream)
{
    FUN_141c55af0(object, stream);
    PairSaveBinary(stream, object->value30);
    PairSaveBinary(stream, object->value34);
}
}   // namespace f4m_141c38720

// @f4 0x141c387e0
namespace f4m_141c387e0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBSplineFloatInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBSplineInterpolator(NiBSplineData* data, NiBSplineBasisData* basis);

private:
    char interpState[32];
};

class NiBSplineFloatInterpolator : public NiBSplineInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineFloatInterpolator();

private:
    NiBSplineFloatInterpolator()
        : NiBSplineInterpolator(nullptr, nullptr),
          m_fFloatValue(0.0f), m_kFloatCPHandle(0xffff) {}

    float m_fFloatValue;
    unsigned int m_kFloatCPHandle;
};

// src: PC_PDB_2019 0x141c387e0
NiObject* NiBSplineFloatInterpolator::CreateObject()
{
    AutoMemContext context(kBSplineFloatInterpolator);
    NiBSplineFloatInterpolator* object = new NiBSplineFloatInterpolator;
    return object;
}
}   // namespace f4m_141c387e0

// @f4 0x141c388a0
namespace f4m_141c388a0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned int u34;
};

extern void* DAT_142e21558[];
void FUN_141c55eb0(Object*, unsigned __int64, unsigned __int64);

Object* FUN_141c388a0(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned __int64 auiArg3)
{
	FUN_141c55eb0(apThis, auiArg1, auiArg3);
	apThis->u30 = 0;
	apThis->pVtable = DAT_142e21558;
	apThis->u34 = (unsigned int)auiArg2;
	return apThis;
}
}   // namespace f4m_141c388a0

// @f4 0x141c388e0
namespace f4m_141c388e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	float f30;
	unsigned int u34;
};

extern void* DAT_142e21558[];
void FUN_141c55eb0(Object*, unsigned int, unsigned int);

Object* FUN_141c388e0(Object* apThis, float afArg1)
{
	FUN_141c55eb0(apThis, 0, 0);
	apThis->u34 = 0xffff;
	apThis->f30 = afArg1;
	apThis->pVtable = DAT_142e21558;
	return apThis;
}
}   // namespace f4m_141c388e0

// @f4 0x141c389d0
namespace f4m_141c389d0 {
class NiBSplineCompFloatInterpolator;

bool FUN_141c389d0(const NiBSplineCompFloatInterpolator*)
{
    return true;
}
}   // namespace f4m_141c389d0

// @f4 0x141c389e0
namespace f4m_141c389e0 {
class Data_141c389e0 {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;  // 08
};

struct Interpolator_141c389e0 {
    char unk00[0x20];
    Data_141c389e0* data;   // 20
    char unk28[8];
    float value;            // 30
    unsigned int cache;     // 34
};

// src: modding community (NiFloatInterpolator::SetPoseValue shape): stores the pose value and drops the key data. Name unknown.
void FUN_141c389e0(Interpolator_141c389e0* interpolator, float value)
{
    interpolator->value = value;
    Data_141c389e0* data = interpolator->data;
    if (data) {
        interpolator->cache = 0xffff;
        interpolator->data = 0;
        if (_InterlockedDecrement(&data->refCount) == 0) {
            data->DeleteThis();
        }
    }
}
}   // namespace f4m_141c389e0

// @f4 0x141c38a20
namespace f4m_141c38a20 {
class NiBSplineCompFloatInterpolator;

unsigned int FUN_141c38a20(const NiBSplineCompFloatInterpolator*)
{
    return 1u;
}
}   // namespace f4m_141c38a20

// @f4 0x141c38a30
namespace f4m_141c38a30 {
class NiBSplineCompFloatInterpolator
{
public:
    int FUN_141c38a30(unsigned short value);
};

// Whether the supplied 16-bit value is zero.
int NiBSplineCompFloatInterpolator::FUN_141c38a30(unsigned short value)
{
    unsigned short a = 0;
    unsigned short b = 0;
    return (a == b) && (b == value);
}
}   // namespace f4m_141c38a30

// @f4 0x141c38a50
namespace f4m_141c38a50 {
// Channel numbers of NiBSplineCompFloatInterpolator.
enum BSplineCompFloatInterpolatorChannel { FLOAT_CHANNEL };

// FUN_141c38a50: NiBSplineCompFloatInterpolator, virtual function slot 63; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t FUN_141c38a50(void* self, uint16_t channel)
{
    if (FLOAT_CHANNEL == channel)
        return 3;
    return 0;
}
}   // namespace f4m_141c38a50

// @f4 0x141c38a70
namespace f4m_141c38a70 {
struct Object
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
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual int unknown1e8(uint32_t value);
};

bool FUN_141c38a70(Object* object, uint16_t index)
{
    uint16_t expectedIndex = 0;
    if (expectedIndex == index)
        return object->unknown1e8(expectedIndex) == expectedIndex;
    return false;
}
}   // namespace f4m_141c38a70

// @f4 0x141c38ab0
namespace f4m_141c38ab0 {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineFloatInterpolator); Handle as nif.xml (NifTools) names it
class NiBSplineFloatInterpolator
{
public:
    virtual ~NiBSplineFloatInterpolator();
    uint32_t FUN_141c38ab0(uint16_t channel) const;

    unsigned char unknown008[0x2C];
    uint32_t handle;    // 034
};

uint32_t NiBSplineFloatInterpolator::FUN_141c38ab0(uint16_t channel) const
{
    if (channel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace f4m_141c38ab0

// @f4 0x141c38ad0
namespace f4m_141c38ad0 {
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineFloatInterpolator); Handle as nif.xml (NifTools) names it
class NiBSplineFloatInterpolator
{
public:
    virtual ~NiBSplineFloatInterpolator();
    void FUN_141c38ad0(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x2C];
    uint32_t handle;    // 034
};

void NiBSplineFloatInterpolator::FUN_141c38ad0(uint32_t newHandle, uint16_t channel)
{
    if (channel == 0)
        handle = newHandle;
}
}   // namespace f4m_141c38ad0

// @f4 0x141c38af0
namespace f4m_141c38af0 {
void FUN_141c387e0();

void FUN_141c38af0(void)
{
    FUN_141c387e0();
    return;
}
}   // namespace f4m_141c38af0

// @f4 0x141c38b00
namespace f4m_141c38b00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c55c40(void*, int);

void* FUN_141c38b00(void* apArg1, int apArg2)
{
    FUN_141c55c40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c38b00

// @f4 0x141c38b60
namespace f4m_141c38b60 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b9c0;

class NiBSplineFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineFloatInterpolator::GetRTTI() const
{
    return &DAT_145c0b9c0;
}
}   // namespace f4m_141c38b60

// @f4 0x141c38b70
namespace f4m_141c38b70 {
void FUN_141c2bd80();

void FUN_141c38b70(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c38b70

// @f4 0x141c38b80
namespace f4m_141c38b80 {
void FUN_141c2bd70();

void FUN_141c38b80(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c38b80

// @f4 0x141c38b90
namespace f4m_141c38b90 {
void FUN_141c2bd90();

void FUN_141c38b90(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c38b90

// @f4 0x141c38ba0
namespace f4m_141c38ba0 {
void FUN_141c2bd60();

void FUN_141c38ba0(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c38ba0

// @f4 0x141c38bb0
namespace f4m_141c38bb0 {
void FUN_141c2bd40();

void FUN_141c38bb0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c38bb0

// @f4 0x141c38cc0
namespace f4m_141c38cc0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

void FUN_141c558f0();

void FUN_141c38cc0(Object* apThis, Arg1* apArg1)
{
	FUN_141c558f0();
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	unsigned int v0 = apThis->u3c;
	apArg1->u3c = v0;
}
}   // namespace f4m_141c38cc0

// @f4 0x141c38d00
namespace f4m_141c38d00 {
// NiBSplinePoint3Interpolator, virtual function slot 27.  src: RTTI (owner field)
// Helpers are bound to their addresses in the shared symbol map.
void FUN_141c559a0(void* a1, void* a2);
void FUN_141b8f960(void* a1, void* a2);

// The spline basis object stored on a data source at +0x398.  src: RTTI + executable offsets
struct BSplineBasis {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual size_t AccumulateControlPoints(float* out, int count) = 0; // vtable +0x28
    size_t m_accumulated; // +8
};

// The data object handed to the interpolator.  src: executable offsets
struct SplineDataSource {
    char _pad[0x398];
    BSplineBasis* basis; // +0x398
};

// The point-3 spline interpolator.  src: RTTI (owner)
struct NiBSplinePoint3Interpolator {
    char _base[0x30];
    char _controlPoints[0x0c]; // +0x30
    float m_value;             // +0x3c
};

void NiBSplinePoint3Interpolator__Update(NiBSplinePoint3Interpolator* self, SplineDataSource* data)
{
    FUN_141c559a0(self, data);
    FUN_141b8f960(self->_controlPoints, data);

    BSplineBasis* basis = data->basis;
    basis->m_accumulated += basis->AccumulateControlPoints(&self->m_value, 4);
}
}   // namespace f4m_141c38d00

// @f4 0x141c38d50
namespace f4m_141c38d50 {
void FUN_141c55a70();

void FUN_141c38d50(void)
{
    FUN_141c55a70();
    return;
}
}   // namespace f4m_141c38d50

// @f4 0x141c38d60
namespace f4m_141c38d60 {
unsigned char FUN_141c55a80();

bool FUN_141c38d60()
{
    unsigned char result = FUN_141c55a80();
    return result != 0;
}
}   // namespace f4m_141c38d60

// @f4 0x141c38d80
namespace f4m_141c38d80 {
// Writes a point B-spline interpolator: its base class's data, its constant value, then its control-point
// handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void FUN_141c55af0(NiStream& stream);   // NiBSplineInterpolator::SaveBinary, the base class's own
};

// Layout after CommonLibF4 NiPoint3.h.
class NiPoint3
{
public:
    void FUN_141b8f9f0(NiStream& stream);   // writes the point

    float x;
    float y;
    float z;
};

// src: RTTI (NiBSplinePoint3Interpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    void FUN_141c38d80(NiStream& stream);

    unsigned char unknown010[0x20];
    NiPoint3 value;
    uint32_t handle;
};

void NiBSplinePoint3Interpolator::FUN_141c38d80(NiStream& stream)
{
    NiBSplineInterpolator::FUN_141c55af0(stream);
    value.FUN_141b8f9f0(stream);
    stream.ostr->Write(&handle, sizeof(handle));
}
}   // namespace f4m_141c38d80

// @f4 0x141c38e40
namespace f4m_141c38e40 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        const unsigned int fence = DAT_1438cce00;
        if (fence != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBSplinePoint3Interpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBSplineInterpolator(NiBSplineData* data, NiBSplineBasisData* basis);

private:
    char interpState[32];
};

struct NiPoint3
{
    NiPoint3() : x(0.0f), y(0.0f), z(0.0f) {}
    float x, y, z;
};

class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplinePoint3Interpolator();

private:
    NiBSplinePoint3Interpolator()
        : NiBSplineInterpolator(nullptr, nullptr), m_kPoint3CPHandle(0xffff), m_kPoint3Value() {}

    NiPoint3 m_kPoint3Value;
    unsigned int m_kPoint3CPHandle;
};

// src: PC_PDB_2019 0x141c38e40
NiObject* NiBSplinePoint3Interpolator::CreateObject()
{
    AutoMemContext context(kBSplinePoint3Interpolator);
    NiBSplinePoint3Interpolator* object = new NiBSplinePoint3Interpolator;
    return object;
}
}   // namespace f4m_141c38e40

// @f4 0x141c38f00
namespace f4m_141c38f00 {
extern void* DAT_142e21798[]; // ??_7NiBSplinePoint3Interpolator@@6B@

struct NiBSplinePoint3Interpolator;
void FUN_141c55eb0(NiBSplinePoint3Interpolator* object, void* data, void* basis); // base constructor

// src: RTTI
struct NiBSplinePoint3Interpolator
{
    NiBSplinePoint3Interpolator* FUN_141c38f00(void* data, uint32_t handle, void* basis); // constructor

    void**   vtable; // 0x00
    uint8_t  unk08[0x28];
#pragma pack(push, 4)
    struct Cache
    {
        void Clear()
        {
            unk00 = NULL;
            unk08 = 0;
        }
        void*    unk00; // 0x30
        uint32_t unk08; // 0x38
    } cache;
#pragma pack(pop)
    uint32_t handle; // 0x3c
};

NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator::FUN_141c38f00(void* data, uint32_t h, void* basis)
{
    FUN_141c55eb0(this, data, basis);
    vtable = DAT_142e21798;
    cache.Clear();
    handle = h;
    return this;
}
}   // namespace f4m_141c38f00

// @f4 0x141c38f50
namespace f4m_141c38f50 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* DAT_142e21798[];
void FUN_141c55eb0(Object*, unsigned int, unsigned int);

Object* FUN_141c38f50(Object* apThis, Arg1* apArg1)
{
	FUN_141c55eb0(apThis, 0, 0);
	apThis->pVtable = DAT_142e21798;
	apThis->u30 = apArg1->u0;
	apThis->u34 = apArg1->u4;
	apThis->u38 = apArg1->u8;
	apThis->u3c = 0xffff;
	return apThis;
}
}   // namespace f4m_141c38f50
