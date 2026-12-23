// src/f4staging/f4blk_141c30000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x141c39080
namespace f4m_141c39080 {
class NiBSplineCompPoint3Interpolator;

bool FUN_141c39080(const NiBSplineCompPoint3Interpolator*)
{
    return true;
}
}   // namespace f4m_141c39080

// @f4 0x141c39090
namespace f4m_141c39090 {
struct Vec3_141c39090 { float x, y, z; };

class Refd_141c39090
{
public:
    virtual void Dummy() {}
    virtual void Destroy() {}

    volatile long refCount;
};

struct Holder_141c39090
{
    char pad[0x20];
    Refd_141c39090* object;
    uint64_t pad2;
    Vec3_141c39090 pos;
    uint32_t index;

    void FUN_141c39090(const Vec3_141c39090* p);
};

void Holder_141c39090::FUN_141c39090(const Vec3_141c39090* p)
{
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    Refd_141c39090* o = object;
    if (o) {
        index = 0xffff;
        object = 0;
        if (_InterlockedDecrement((long*)&o->refCount) == 0)
            o->Destroy();
    }
}
}   // namespace f4m_141c39090

// @f4 0x141c390e0
namespace f4m_141c390e0 {
class NiBSplineCompPoint3Interpolator;

unsigned int FUN_141c390e0(const NiBSplineCompPoint3Interpolator*)
{
    return 1u;
}
}   // namespace f4m_141c390e0

// @f4 0x141c390f0
namespace f4m_141c390f0 {
// Channel numbers of NiBSplineCompPoint3Interpolator.
enum BSplineCompPoint3InterpolatorChannel { POINT3_CHANNEL };

// FUN_141c390f0: NiBSplineCompPoint3Interpolator, virtual function slot 62; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t FUN_141c390f0(void* self, uint16_t channel)
{
    if (POINT3_CHANNEL == channel)
        return 3;
    return 0;
}
}   // namespace f4m_141c390f0

// @f4 0x141c39110
namespace f4m_141c39110 {
// Channel numbers of NiBSplineCompPoint3Interpolator.
enum BSplineCompPoint3InterpolatorChannel { POINT3_CHANNEL };

// FUN_141c39110: NiBSplineCompPoint3Interpolator, virtual function slot 63; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t FUN_141c39110(void* self, uint16_t channel)
{
    if (POINT3_CHANNEL == channel)
        return 3;
    return 0;
}
}   // namespace f4m_141c39110

// @f4 0x141c39130
namespace f4m_141c39130 {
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

bool FUN_141c39130(Object* object, uint16_t index)
{
    uint16_t expectedIndex = 0;
    if (expectedIndex == index)
        return object->unknown1e8(expectedIndex) == expectedIndex;
    return false;
}
}   // namespace f4m_141c39130

// @f4 0x141c39170
namespace f4m_141c39170 {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplinePoint3Interpolator); Handle as nif.xml (NifTools) names it
class NiBSplinePoint3Interpolator
{
public:
    virtual ~NiBSplinePoint3Interpolator();
    uint32_t FUN_141c39170(uint16_t channel) const;

    unsigned char unknown008[0x34];
    uint32_t handle;    // 03C
};

uint32_t NiBSplinePoint3Interpolator::FUN_141c39170(uint16_t channel) const
{
    if (channel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace f4m_141c39170

// @f4 0x141c39190
namespace f4m_141c39190 {
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplinePoint3Interpolator); Handle as nif.xml (NifTools) names it
class NiBSplinePoint3Interpolator
{
public:
    virtual ~NiBSplinePoint3Interpolator();
    void FUN_141c39190(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x34];
    uint32_t handle;    // 03C
};

void NiBSplinePoint3Interpolator::FUN_141c39190(uint32_t newHandle, uint16_t channel)
{
    if (channel == 0)
        handle = newHandle;
}
}   // namespace f4m_141c39190

// @f4 0x141c391b0
namespace f4m_141c391b0 {
void FUN_141c38e40();

void FUN_141c391b0(void)
{
    FUN_141c38e40();
    return;
}
}   // namespace f4m_141c391b0

// @f4 0x141c391c0
namespace f4m_141c391c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c55c40(void*, int);

void* FUN_141c391c0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c391c0

// @f4 0x141c39220
namespace f4m_141c39220 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b9d0;

class NiBSplinePoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplinePoint3Interpolator::GetRTTI() const
{
    return &DAT_145c0b9d0;
}
}   // namespace f4m_141c39220

// @f4 0x141c39230
namespace f4m_141c39230 {
void FUN_141c2bd50();

void FUN_141c39230(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c39230

// @f4 0x141c39240
namespace f4m_141c39240 {
void FUN_141c2bd80();

void FUN_141c39240(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c39240

// @f4 0x141c39250
namespace f4m_141c39250 {
void FUN_141c2bd90();

void FUN_141c39250(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c39250

// @f4 0x141c39260
namespace f4m_141c39260 {
void FUN_141c2bd60();

void FUN_141c39260(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c39260

// @f4 0x141c39270
namespace f4m_141c39270 {
void FUN_141c2bd40();

void FUN_141c39270(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c39270

// @f4 0x141c393a0
namespace f4m_141c393a0 {
// src: FNV derived clone member-copy reference; target eleven dword fields with unresolved semantic types.
struct Clone;struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;unsigned field30;unsigned field34;unsigned field38;unsigned field3c;unsigned field40;unsigned field44;unsigned field48;unsigned field4c;unsigned field50;unsigned field54;unsigned field58;void FUN_141c558f0(Object*,Clone&);void FUN_141c393a0(Object*,Clone&);};
void Object::FUN_141c393a0(Object* destination,Clone& clone){FUN_141c558f0(destination,clone);destination->field30=field30;destination->field34=field34;destination->field38=field38;destination->field3c=field3c;destination->field40=field40;destination->field44=field44;destination->field48=field48;destination->field4c=field4c;destination->field50=field50;destination->field54=field54;destination->field58=field58;}
}   // namespace f4m_141c393a0

// @f4 0x141c39410
namespace f4m_141c39410 {
extern "C" void FUN_141c559a0(void* self);
extern "C" void FUN_141c1c000(void* self, void* param);

struct VTable_141c39410 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* (*func28)(void* self, void* dest, uint32_t size);
};

struct Stream_141c39410 {
    void* vtable;
    uint64_t unk08;
};

struct Reader_141c39410 {
    uint8_t unk000[0x398];
    Stream_141c39410* stream;
};

struct Target_141c39410 {
    uint8_t unk00[0x30];
    uint8_t unk30[0x20];
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

extern "C" void FUN_141c39410(Target_141c39410* self, Reader_141c39410* reader)
{
    FUN_141c559a0(self);
    FUN_141c1c000(reinterpret_cast<uint8_t*>(self) + 0x30, reader);

    Stream_141c39410* stream = reader->stream;
    VTable_141c39410* vtbl = reinterpret_cast<VTable_141c39410*>(stream->vtable);
    void* result = vtbl->func28(stream, reinterpret_cast<uint8_t*>(self) + 0x50, 4);
    stream->unk08 += reinterpret_cast<uint64_t>(result);

    stream = reader->stream;
    vtbl = reinterpret_cast<VTable_141c39410*>(stream->vtable);
    result = vtbl->func28(stream, reinterpret_cast<uint8_t*>(self) + 0x54, 4);
    stream->unk08 += reinterpret_cast<uint64_t>(result);

    stream = reader->stream;
    vtbl = reinterpret_cast<VTable_141c39410*>(stream->vtable);
    result = vtbl->func28(stream, reinterpret_cast<uint8_t*>(self) + 0x58, 4);
    stream->unk08 += reinterpret_cast<uint64_t>(result);
}
}   // namespace f4m_141c39410

// @f4 0x141c394b0
namespace f4m_141c394b0 {
void FUN_141c55a70();

void FUN_141c394b0(void)
{
    FUN_141c55a70();
    return;
}
}   // namespace f4m_141c394b0

// @f4 0x141c394c0
namespace f4m_141c394c0 {
unsigned char FUN_141c55a80();

bool FUN_141c394c0()
{
    unsigned char result = FUN_141c55a80();
    return result != 0;
}
}   // namespace f4m_141c394c0

// @f4 0x141c394e0
namespace f4m_141c394e0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class SplineBinaryStream {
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

// src: Gamebryo (NiStream: slot 11 saves an object's link ID; its input stream at +0x398, output stream at +0x3A0)
class SplineStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void SaveLinkID(const void* object);   // slot 11

    uint8_t unk008[0x390];
    SplineBinaryStream* input;    // 398
    SplineBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void SplineSaveBinary(SplineStream& stream, const T& value)
{
    SplineBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBSplineTransformInterpolator@@); the fields this function streams
struct NiBSplineTransformInterpolatorStreamView {
    uint8_t unk00[0x30];
    uint8_t transform[0x20];   // 30 (an NiQuatTransform)
    uint32_t translationHandle;  // 50
    uint32_t rotationHandle;     // 54
    uint32_t scaleHandle;        // 58
};

void FUN_141c55af0(NiBSplineTransformInterpolatorStreamView* interpolator, SplineStream& stream);  // NiBSplineInterpolator::SaveBinary
void FUN_141c1c050(void* transform, SplineStream& stream);                                         // NiQuatTransform::SaveBinary

// src: RTTI (slot 30 of NiBSplineTransformInterpolator's vtable) and Gamebryo
// (NiBSplineTransformInterpolator::SaveBinary): the base interpolator, the transform, then the three control-point
// handles.
void SaveBinary(NiBSplineTransformInterpolatorStreamView* interpolator, SplineStream& stream)
{
    FUN_141c55af0(interpolator, stream);
    FUN_141c1c050(interpolator->transform, stream);
    SplineSaveBinary(stream, interpolator->translationHandle);
    SplineSaveBinary(stream, interpolator->rotationHandle);
    SplineSaveBinary(stream, interpolator->scaleHandle);
}
}   // namespace f4m_141c394e0

// @f4 0x141c39580
namespace f4m_141c39580 {
struct Part_141c39580 {
    unsigned __int64 unk00, unk08, unk10, unk18;
    bool FUN_141c20d60(Part_141c39580* other);
};
struct NiBSplineTransformInterpolator {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28;
    Part_141c39580 part30;
    unsigned int unk50, unk54, unk58;
    bool FUN_141c55b80(NiBSplineTransformInterpolator* other);
    bool FUN_141c39580(NiBSplineTransformInterpolator* other);
};
bool NiBSplineTransformInterpolator::FUN_141c39580(NiBSplineTransformInterpolator* other)
{
    if (FUN_141c55b80(other) && !part30.FUN_141c20d60(&other->part30) &&
        other->unk50 == unk50 && other->unk54 == unk54 && other->unk58 == unk58)
        return true;
    return false;
}
}   // namespace f4m_141c39580

// @f4 0x141c395f0
namespace f4m_141c395f0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class Created_FUN_141c396a0 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    Created_FUN_141c396a0(uint32_t a, uint32_t b, uint32_t c, uint32_t d, void* e) throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

Created_FUN_141c396a0* FUN_141c395f0()
{
    ContextSave context(0x74);
    Created_FUN_141c396a0* result = new Created_FUN_141c396a0(0, 0xffff, 0xffff, 0xffff, 0);
    context.Restore();
    return result;
}
}   // namespace f4m_141c395f0

// @f4 0x141c396a0
namespace f4m_141c396a0 {
class NiPoint3
{
public:
	NiPoint3& operator=(const NiPoint3& pt)
	{
		x = pt.x;
		y = pt.y;
		z = pt.z;
		return *this;
	}

	float x, y, z;
};

class NiQuaternion
{
public:
	float m_fW, m_fX, m_fY, m_fZ;
};

extern const NiPoint3 DAT_14384a538;     // NiQuatTransform::INVALID_TRANSLATE
extern const NiQuaternion DAT_145c0a848; // NiQuatTransform::INVALID_ROTATE
extern const float DAT_142e1ce4c;        // NiQuatTransform::INVALID_SCALE

class NiQuatTransform
{
public:
	NiQuatTransform()
	{
		m_kTranslate = DAT_14384a538;
		m_kRotate = DAT_145c0a848;
		m_fScale = DAT_142e1ce4c;
	}

	NiPoint3 m_kTranslate;
	NiQuaternion m_kRotate;
	float m_fScale;
};

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator
{
public:
	virtual ~NiBSplineInterpolator();

protected:
	NiBSplineInterpolator(NiBSplineData* pkData, NiBSplineBasisData* pkBasisData);

	char pad08[0x30 - 0x8];
};

class NiBSplineTransformInterpolator : public NiBSplineInterpolator
{
public:
	NiBSplineTransformInterpolator(NiBSplineData* pkData, unsigned int kTransCPHandle, unsigned int kRotCPHandle,
		unsigned int kScaleCPHandle, NiBSplineBasisData* pkBasisData);
	virtual ~NiBSplineTransformInterpolator();

protected:
	NiQuatTransform m_kTransformValue;
	unsigned int m_kTransCPHandle;
	unsigned int m_kRotCPHandle;
	unsigned int m_kScaleCPHandle;
};

// src: PC_PDB_2019 0x141c396a0 (Gamebryo NiBSplineTransformInterpolator.cpp)
NiBSplineTransformInterpolator::NiBSplineTransformInterpolator(NiBSplineData* pkData, unsigned int kTransCPHandle,
	unsigned int kRotCPHandle, unsigned int kScaleCPHandle, NiBSplineBasisData* pkBasisData)
	: NiBSplineInterpolator(pkData, pkBasisData), m_kTransCPHandle(kTransCPHandle), m_kRotCPHandle(kRotCPHandle),
	  m_kScaleCPHandle(kScaleCPHandle)
{
}
}   // namespace f4m_141c396a0

// @f4 0x141c39750
namespace f4m_141c39750 {
struct NiBSplineTransformInterpolator;

void FUN_141c55eb0(NiBSplineTransformInterpolator* interpolator, void* data, void* basisData); // base class constructor

// src: modding community (NiQuatTransform)
struct QuatTransform_141c39750
{
    float translate[3];
    float rotate[4];
    float scale;
};

// src: RTTI
struct NiBSplineTransformInterpolator
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiBSplineTransformInterpolator() {}
    virtual void unk00();

    NiBSplineTransformInterpolator* FUN_141c39750(const QuatTransform_141c39750& transform);

    uint8_t                 unk08[0x28];
    QuatTransform_141c39750 transform;       // 0x30
    uint32_t                handles[3];      // 0x50, translate, rotate, scale
};

// Constructor, written out by hand: a fixed pose with no spline channels.
NiBSplineTransformInterpolator* NiBSplineTransformInterpolator::FUN_141c39750(const QuatTransform_141c39750& transform)
{
    FUN_141c55eb0(this, NULL, NULL);
    this->NiBSplineTransformInterpolator::NiBSplineTransformInterpolator();
    this->transform = transform;
    handles[0] = 0xFFFF;
    handles[1] = 0xFFFF;
    handles[2] = 0xFFFF;
    return this;
}
}   // namespace f4m_141c39750

// @f4 0x141c39a00
namespace f4m_141c39a00 {
class NiBSplineCompTransformInterpolator;

bool FUN_141c39a00(const NiBSplineCompTransformInterpolator*)
{
    return true;
}
}   // namespace f4m_141c39a00

// @f4 0x141c39a10
namespace f4m_141c39a10 {
struct Point_141c39a10 {
    float x;
    float y;
    float z;

    Point_141c39a10& operator=(const Point_141c39a10& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct Interpolator_141c39a10 {
    char unk00[0x20];
    void* data;              // 20
    char unk28[8];
    Point_141c39a10 value;   // 30
    char unk3c[0x14];
    unsigned int cache;      // 50
};

// src: reasoned; stores the pose point and invalidates the cache when there is key data. Name unknown.
void FUN_141c39a10(Interpolator_141c39a10* interpolator, const Point_141c39a10* value)
{
    interpolator->value = *value;
    if (interpolator->data) {
        interpolator->cache = 0xffff;
    }
}
}   // namespace f4m_141c39a10

// @f4 0x141c39a40
namespace f4m_141c39a40 {
struct Color_141c39a40 {
    float r;
    float g;
    float b;
    float a;

    Color_141c39a40& operator=(const Color_141c39a40& other)
    {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }
};

struct Interpolator_141c39a40 {
    char unk00[0x20];
    void* data;              // 20
    char unk28[0x14];
    Color_141c39a40 value;   // 3c
    char unk4c[8];
    unsigned int cache;      // 54
};

// src: reasoned; stores the pose colour and invalidates the cache when there is key data. Name unknown.
void FUN_141c39a40(Interpolator_141c39a40* interpolator, const Color_141c39a40* value)
{
    interpolator->value = *value;
    if (interpolator->data) {
        interpolator->cache = 0xffff;
    }
}
}   // namespace f4m_141c39a40

// @f4 0x141c39a70
namespace f4m_141c39a70 {
struct StandInStruct {
    uint8_t pad0[0x20];
    uint64_t field20;
    uint8_t pad28[0x24];
    float field4c;
    uint8_t pad50[0x8];
    uint32_t field58;
};

void FUN_141c39a70(StandInStruct* obj, float value)
{
    float* slot = &obj->field4c;
    *slot = value;
    if (obj->field20 != 0)
    {
        obj->field58 = 0xffff;
    }
}
}   // namespace f4m_141c39a70

// @f4 0x141c39b40
namespace f4m_141c39b40 {
class NiBSplineCompTransformInterpolator;

unsigned int FUN_141c39b40(const NiBSplineCompTransformInterpolator*)
{
    return 3u;
}
}   // namespace f4m_141c39b40

// @f4 0x141c39b50
namespace f4m_141c39b50 {
// The number of components a channel's values have: 3 (translation), 4 (rotation), 1 (scale), 0 for any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiBSplineTransformInterpolator)
class NiBSplineTransformInterpolator
{
public:
    virtual ~NiBSplineTransformInterpolator();
    uint32_t FUN_141c39b50(uint16_t channel) const;
};

uint32_t NiBSplineTransformInterpolator::FUN_141c39b50(uint16_t channel) const
{
    switch (channel)
    {
    case 0:
        return 3;
    case 1:
        return 4;
    case 2:
        return 1;
    default:
        return 0;
    }
}
}   // namespace f4m_141c39b50

// @f4 0x141c39b80
namespace f4m_141c39b80 {
// The degree of a B-spline transform interpolator's curve on a channel: cubic (3) for translation, rotation and
// scale, 0 for any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineTransformInterpolator)
class NiBSplineTransformInterpolator
{
public:
    virtual ~NiBSplineTransformInterpolator();
    uint32_t FUN_141c39b80(uint16_t channel) const;
};

uint32_t NiBSplineTransformInterpolator::FUN_141c39b80(uint16_t channel) const
{
    switch (channel)
    {
    case 0:   // translation
        return 3;
    case 1:   // rotation
        return 3;
    case 2:   // scale
        return 3;
    default:
        return 0;
    }
}
}   // namespace f4m_141c39b80

// @f4 0x141c39c40
namespace f4m_141c39c40 {
// The data handle of a channel: translation, rotation or scale for channels 0 to 2; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiBSplineTransformInterpolator); the handles as the NIF format names them (src: nif.xml (NifTools),
// Translation Handle, Rotation Handle, Scale Handle).
class NiBSplineTransformInterpolator
{
public:
    virtual ~NiBSplineTransformInterpolator();
    uint32_t FUN_141c39c40(uint16_t channel) const;

    unsigned char unknown008[0x48];
    uint32_t translationHandle;   // 050
    uint32_t rotationHandle;      // 054
    uint32_t scaleHandle;         // 058
};

uint32_t NiBSplineTransformInterpolator::FUN_141c39c40(uint16_t channel) const
{
    switch (channel)
    {
    case 0:
        return translationHandle;
    case 1:
        return rotationHandle;
    case 2:
        return scaleHandle;
    default:
        return 0xFFFF;
    }
}
}   // namespace f4m_141c39c40

// @f4 0x141c39c70
namespace f4m_141c39c70 {
// Sets the handle of one channel of a B-spline transform interpolator: 0 translation, 1 rotation, 2 scale; any
// other channel is ignored.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiBSplineTransformInterpolator); the handles as the NIF format names them (NifTools nif.xml).
class NiBSplineTransformInterpolator : public NiObject
{
public:
    void FUN_141c39c70(uint32_t handle, uint16_t channel);

    unsigned char unknown010[0x40];
    uint32_t translationHandle;
    uint32_t rotationHandle;
    uint32_t scaleHandle;
};

void NiBSplineTransformInterpolator::FUN_141c39c70(uint32_t handle, uint16_t channel)
{
    switch (channel)
    {
    case 0:
        translationHandle = handle;
        break;
    case 1:
        rotationHandle = handle;
        break;
    case 2:
        scaleHandle = handle;
        break;
    }
}
}   // namespace f4m_141c39c70

// @f4 0x141c39ca0
namespace f4m_141c39ca0 {
void FUN_141c395f0();

void FUN_141c39ca0(void)
{
    FUN_141c395f0();
    return;
}
}   // namespace f4m_141c39ca0

// @f4 0x141c39cb0
namespace f4m_141c39cb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c55c40(void*, int);

void* FUN_141c39cb0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c39cb0

// @f4 0x141c39d10
namespace f4m_141c39d10 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b9e8;

class NiBSplineTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineTransformInterpolator::GetRTTI() const
{
    return &DAT_145c0b9e8;
}
}   // namespace f4m_141c39d10

// @f4 0x141c39d20
namespace f4m_141c39d20 {
void FUN_141c2bd50();

void FUN_141c39d20(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c39d20

// @f4 0x141c39d30
namespace f4m_141c39d30 {
void FUN_141c2bd80();

void FUN_141c39d30(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c39d30

// @f4 0x141c39d40
namespace f4m_141c39d40 {
void FUN_141c2bd70();

void FUN_141c39d40(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c39d40

// @f4 0x141c39d50
namespace f4m_141c39d50 {
void FUN_141c2bd60();

void FUN_141c39d50(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c39d50

// @f4 0x141c39d60
namespace f4m_141c39d60 {
void FUN_141c2bd40();

void FUN_141c39d60(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c39d60

// @f4 0x141c39d70
namespace f4m_141c39d70 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e21c28[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141c553b0(void* mem);
void FUN_141c54f00(void* self, void* prop, void* arg);
}

struct _141c39d70_Tls {
    uint32_t prev;
    _141c39d70_Tls(uint32_t v) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = v;
    }
    ~_141c39d70_Tls() {
        DAT_146a8c9c0 = prev;
    }
};

struct _141c39d70_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c39d70(void* self, void* arg) {
    _141c39d70_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c39d70_Obj* obj = (_141c39d70_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x60, 0, false);
    if (obj) {
        FUN_141c553b0(obj);
        obj->vtbl = DAT_142e21c28;
    } else {
        obj = 0;
    }
    FUN_141c54f00(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c39d70

// @f4 0x141c39e50
namespace f4m_141c39e50 {
void FUN_141c54f40();

void FUN_141c39e50(void)
{
    FUN_141c54f40();
    return;
}
}   // namespace f4m_141c39e50

// @f4 0x141c39e60
namespace f4m_141c39e60 {
void FUN_141c54f80();

void FUN_141c39e60(void)
{
    FUN_141c54f80();
    return;
}
}   // namespace f4m_141c39e60

// @f4 0x141c39e70
namespace f4m_141c39e70 {
void FUN_141c54f90();

void FUN_141c39e70(void)
{
    FUN_141c54f90();
    return;
}
}   // namespace f4m_141c39e70

// @f4 0x141c39e80
namespace f4m_141c39e80 {
void FUN_141c54fe0();

void FUN_141c39e80(void)
{
    FUN_141c54fe0();
    return;
}
}   // namespace f4m_141c39e80

// @f4 0x141c39e90
namespace f4m_141c39e90 {
void FUN_141c55020();

void FUN_141c39e90(void)
{
    FUN_141c55020();
    return;
}
}   // namespace f4m_141c39e90

// @f4 0x141c39ea0
namespace f4m_141c39ea0 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e21c28[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141c553b0(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_141c39ea0 {
    uint32_t prev;
    AutoTag_141c39ea0(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141c39ea0() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_141c39ea0 {
    void* vtbl;
};

static inline void* GetMemMgr_141c39ea0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiColorExtraDataController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiColorExtraDataController_141c39ea0()
{
    AutoTag_141c39ea0 guard(0x74);
    CreatedObj_141c39ea0* obj = (CreatedObj_141c39ea0*)FUN_141b0efd0(GetMemMgr_141c39ea0(), 0x60, 0, false);
    if (obj) {
        FUN_141c553b0(obj);
        obj->vtbl = DAT_142e21c28;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c39ea0

// @f4 0x141c39f50
namespace f4m_141c39f50 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141c55350(ConstructedObject* object);

extern const char DAT_142e21c28;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141c39f50(ConstructedObject* object)
{
    FUN_141c55350(object);
    object->vtable = &DAT_142e21c28;
    return object;
}
}   // namespace f4m_141c39f50

// @f4 0x141c39f80
namespace f4m_141c39f80 {
struct Color4
{
    float r,g,b,a;
    Color4(float red=0,float green=0,float blue=0,float alpha=0){r=red;g=green;b=blue;a=alpha;}
};

struct ColorInterpolator {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual bool Query(float,void*,Color4*);
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual void slot55();
virtual void slot56();
virtual bool IsReady();
};

struct ColorController
{
    char pad00[0x10];
    uint16_t flags;
    char pad12[0x1e];
    float time;
    char pad34[4];
    void* shape;
    char pad40[8];
    ColorInterpolator* query;
    char pad50[8];
    void* listener;

    void FUN_141c39f80(const float* delta);
    bool IsForced() const { return ((flags >> 5) & 1) != 0; }
};

extern float DAT_142e1cc08;
bool FUN_141c25c70(ColorController* updater, float delta);
void FUN_141bd1150(void* listener, Color4 result);

void ColorController::FUN_141c39f80(const float* delta)
{
    if (IsForced()) {
        time = DAT_142e1cc08;
    } else if (FUN_141c25c70(this, *delta)) {
        
        if (!query || !query->IsReady())
            return;
    }
    
    if (query) {
        Color4 result;
        if (query->Query( time, shape, &result) && listener)
            FUN_141bd1150(listener, result);
    }
}
}   // namespace f4m_141c39f80
