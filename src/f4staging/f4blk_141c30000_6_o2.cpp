// src/f4staging/f4blk_141c30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c362f0
namespace f4m_141c362f0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b958;

class NiBSplineData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineData::GetRTTI() const
{
    return &DAT_145c0b958;
}
}   // namespace f4m_141c362f0

// @f4 0x141c36300
namespace f4m_141c36300 {
struct Floats_141c36300
{
    float pad;
    float values[1];

    float FUN_141c36300(int i) const;
};

float Floats_141c36300::FUN_141c36300(int i) const
{
    return values[i];
}
}   // namespace f4m_141c36300

// @f4 0x141c36410
namespace f4m_141c36410 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
};

void FUN_141c558f0();

void FUN_141c36410(Object* apThis, Arg1* apArg1)
{
	FUN_141c558f0();
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	unsigned int v0 = apThis->u40;
	apArg1->u40 = v0;
}
}   // namespace f4m_141c36410

// @f4 0x141c36460
namespace f4m_141c36460 {
// Reads a B-spline color interpolator: its base data, its constant color, then its color channel's handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's base object (only its size matters here).
class NiObject
{
public:
    virtual ~NiObject();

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
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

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

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void FUN_141c559a0(NiStream& stream);   // NiBSplineInterpolator::LoadBinary, the base class's own
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void FUN_141ba9bc0(NiStream& stream);   // reads the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBSplineColorInterpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    void FUN_141c36460(NiStream& stream);

    unsigned char unknown010[0x20];
    NiColorA value;
    uint32_t handle;
};

void NiBSplineColorInterpolator::FUN_141c36460(NiStream& stream)
{
    NiBSplineInterpolator::FUN_141c559a0(stream);
    value.FUN_141ba9bc0(stream);
    stream.istr->Read(&handle, sizeof(handle));
}
}   // namespace f4m_141c36460

// @f4 0x141c364b0
namespace f4m_141c364b0 {
void FUN_141c55a70();

void FUN_141c364b0(void)
{
    FUN_141c55a70();
    return;
}
}   // namespace f4m_141c364b0

// @f4 0x141c364c0
namespace f4m_141c364c0 {
unsigned char FUN_141c55a80();

bool FUN_141c364c0()
{
    unsigned char result = FUN_141c55a80();
    return result != 0;
}
}   // namespace f4m_141c364c0

// @f4 0x141c364e0
namespace f4m_141c364e0 {
// Writes a B-spline color interpolator: its base data, its constant color, then its color channel's handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's base object (only its size matters here).
class NiObject
{
public:
    virtual ~NiObject();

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
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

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

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void FUN_141c55af0(NiStream& stream);   // NiBSplineInterpolator::SaveBinary, the base class's own
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void FUN_141ba9c70(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBSplineColorInterpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    void FUN_141c364e0(NiStream& stream);

    unsigned char unknown010[0x20];
    NiColorA value;
    uint32_t handle;
};

void NiBSplineColorInterpolator::FUN_141c364e0(NiStream& stream)
{
    NiBSplineInterpolator::FUN_141c55af0(stream);
    value.FUN_141ba9c70(stream);
    stream.ostr->Write(&handle, sizeof(handle));
}
}   // namespace f4m_141c364e0

// @f4 0x141c36660
namespace f4m_141c36660 {
extern uint8_t DAT_142e20a08[];
void FUN_141c55eb0(uint64_t, uint64_t, uint64_t);

uint64_t *
FUN_141c36660(uint64_t *argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4)

{
  FUN_141c55eb0((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(argument4));
  *argument1 = (uint64_t)DAT_142e20a08;
  argument1[6] = 0;
  argument1[7] = 0;
  *(uint32_t *)(argument1 + 8) = argument3;
  return argument1;
}
}   // namespace f4m_141c36660

// @f4 0x141c366b0
namespace f4m_141c366b0 {
// Constructor of NiBSplineColorInterpolator from a default color: no spline data or basis yet, the default value
// copied, and the control-point handle invalid.  src: RTTI (class and vtable name)

struct NiColorA
{
	float r;  // 00
	float g;  // 04
	float b;  // 08
	float a;  // 0C
};

class __declspec(novtable) NiBSplineInterpolator
{
public:
	// The NiBSplineInterpolator constructor (data, basis data), by placeholder.
	NiBSplineInterpolator(void* a_data, void* a_basisData) { FUN_141c55eb0(a_data, a_basisData); }

	virtual void Unk00();

	void FUN_141c55eb0(void* a_data, void* a_basisData);

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
};

class NiBSplineColorInterpolator : public NiBSplineInterpolator  // src: RTTI
{
public:
	NiBSplineColorInterpolator(const NiColorA& a_defaultValue);

	virtual void Unk00();

	NiColorA defaultValue;     // 30
	uint32_t colorCPHandle;    // 40
};

NiBSplineColorInterpolator::NiBSplineColorInterpolator(const NiColorA& a_defaultValue) :
	NiBSplineInterpolator(0, 0),
	defaultValue(a_defaultValue),
	colorCPHandle(0xFFFF)
{
}
}   // namespace f4m_141c366b0

// @f4 0x141c36800
namespace f4m_141c36800 {
class NiBSplineColorInterpolator;

bool FUN_141c36800(const NiBSplineColorInterpolator*)
{
    return true;
}
}   // namespace f4m_141c36800

// @f4 0x141c36810
namespace f4m_141c36810 {
// Reference-counted object: the count at +0x08, DeleteThis in vtable slot 1.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// Four 32-bit values copied as a block.
struct Rect141c36810 {
    float left;
    float right;
    float top;
    float bottom;
};

// Stand-in: a cached object at +0x20, a rectangle at +0x30 and an index at +0x40.
struct Stand141c36810 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    NiRefObject* object;
    void* unk28;
    Rect141c36810 rect;
    uint32_t index;

    void FUN_141c36810(const Rect141c36810& value);
};

void Stand141c36810::FUN_141c36810(const Rect141c36810& value)
{
    rect.left = value.left;
    rect.right = value.right;
    rect.top = value.top;
    rect.bottom = value.bottom;
    NiRefObject* current = object;
    if (current) {
        index = 0xFFFF;
        object = 0;
        if (_InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis();
    }
}
}   // namespace f4m_141c36810

// @f4 0x141c36860
namespace f4m_141c36860 {
class NiBSplineColorInterpolator;

unsigned int FUN_141c36860(const NiBSplineColorInterpolator*)
{
    return 1u;
}
}   // namespace f4m_141c36860

// @f4 0x141c36870
namespace f4m_141c36870 {
// The number of values in a key on a channel: 4 for channel 0, the only one; 0 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t FUN_141c36870(uint16_t channel) const;
};

uint32_t NiBSplineColorInterpolator::FUN_141c36870(uint16_t channel) const
{
    if (0 == channel)
        return 4;
    return 0;
}
}   // namespace f4m_141c36870

// @f4 0x141c36890
namespace f4m_141c36890 {
// The curve degree on a channel: cubic (3) for channel 0, the only one; 0 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t FUN_141c36890(uint16_t channel) const;
};

uint32_t NiBSplineColorInterpolator::FUN_141c36890(uint16_t channel) const
{
    if (0 == channel)
        return 3;
    return 0;
}
}   // namespace f4m_141c36890

// @f4 0x141c368b0
namespace f4m_141c368b0 {
// The check slot at 0x1e8.  src: reasoned name
struct CheckVTable {
    void* unknown[0x3d];
    int32_t (*Test)(void* self, uint32_t value);  // 0x1e8
};

// The object carrying the check table.  src: reasoned name
struct CheckObject {
    CheckVTable* vtable;  // 0x00
};

// Tells whether the object reports no match for the zero id.
// src: reasoned name
bool CheckObject_IsEmpty(CheckObject* self, uint16_t id)
{
    for (uint16_t zero = 0; zero == id; ++zero)
        return self->vtable->Test(self, 0) == 0;

    return false;
}
}   // namespace f4m_141c368b0

// @f4 0x141c368f0
namespace f4m_141c368f0 {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator); the handle is named in our own words, as nif.xml names the same field of the float and point3 B-spline
// interpolators
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t FUN_141c368f0(uint16_t channel) const;

    unsigned char unknown008[0x38];
    uint32_t handle;    // 040
};

uint32_t NiBSplineColorInterpolator::FUN_141c368f0(uint16_t channel) const
{
    if (channel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace f4m_141c368f0

// @f4 0x141c36910
namespace f4m_141c36910 {
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator); the handle is named in our own words, as nif.xml names the same field of the float and point3 B-spline
// interpolators
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    void FUN_141c36910(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x38];
    uint32_t handle;    // 040
};

void NiBSplineColorInterpolator::FUN_141c36910(uint32_t newHandle, uint16_t channel)
{
    if (channel == 0)
        handle = newHandle;
}
}   // namespace f4m_141c36910

// @f4 0x141c36930
namespace f4m_141c36930 {
void FUN_141c365a0();

void FUN_141c36930(void)
{
    FUN_141c365a0();
    return;
}
}   // namespace f4m_141c36930

// @f4 0x141c36940
namespace f4m_141c36940 {
void FUN_141c55c40();

void FUN_141c36940(void)
{
    FUN_141c55c40();
    return;
}
}   // namespace f4m_141c36940

// @f4 0x141c36950
namespace f4m_141c36950 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141c36950(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c36950

// @f4 0x141c369c0
namespace f4m_141c369c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c55c40(void*, int);

void* FUN_141c369c0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c369c0

// @f4 0x141c36a30
namespace f4m_141c36a30 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b968;

class NiBSplineColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineColorInterpolator::GetRTTI() const
{
    return &DAT_145c0b968;
}
}   // namespace f4m_141c36a30

// @f4 0x141c36a40
namespace f4m_141c36a40 {
// FUN_141c36a40: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c36a40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c36a40 {
    uint64_t unk00;  // 00

    void FUN_141c36a40(Inner_141c36a40* a_object);
};

void Object_141c36a40::FUN_141c36a40(Inner_141c36a40* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c36a40

// @f4 0x141c36a60
namespace f4m_141c36a60 {
void FUN_141c2bd50();

void FUN_141c36a60(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c36a60

// @f4 0x141c36a70
namespace f4m_141c36a70 {
void FUN_141c2bd70();

void FUN_141c36a70(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c36a70

// @f4 0x141c36a80
namespace f4m_141c36a80 {
void FUN_141c2bd90();

void FUN_141c36a80(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c36a80

// @f4 0x141c36a90
namespace f4m_141c36a90 {
void FUN_141c2bd60();

void FUN_141c36a90(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c36a90

// @f4 0x141c36aa0
namespace f4m_141c36aa0 {
void FUN_141c2bd40();

void FUN_141c36aa0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c36aa0

// @f4 0x141c36ba0
namespace f4m_141c36ba0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
};

void FUN_141c36410();

void FUN_141c36ba0(Object* apThis, Arg1* apArg1)
{
	FUN_141c36410();
	apArg1->u48 = apThis->u48;
	unsigned int v0 = apThis->u4c;
	apArg1->u4c = v0;
}
}   // namespace f4m_141c36ba0

// @f4 0x141c36be0
namespace f4m_141c36be0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 8-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint64_t value;

    void FUN_141c36be0(File* file);
};

void FUN_141c36460(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c36be0(File* file)
{
    FUN_141c36460(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace f4m_141c36be0

// @f4 0x141c36c30
namespace f4m_141c36c30 {
void FUN_141c364b0();

void FUN_141c36c30(void)
{
    FUN_141c364b0();
    return;
}
}   // namespace f4m_141c36c30

// @f4 0x141c36c40
namespace f4m_141c36c40 {
unsigned char FUN_141c364c0();

bool FUN_141c36c40()
{
    unsigned char result = FUN_141c364c0();
    return result != 0;
}
}   // namespace f4m_141c36c40

// @f4 0x141c36c60
namespace f4m_141c36c60 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 8-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint64_t value;

    void FUN_141c36c60(File* file);
};

void FUN_141c364e0(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c36c60(File* file)
{
    FUN_141c364e0(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace f4m_141c36c60

// @f4 0x141c36d10
namespace f4m_141c36d10 {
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
    kBSplineCompColorInterpolator = 0x74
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

class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    __declspec(nothrow) NiBSplineColorInterpolator(NiBSplineData* data, unsigned int handle, NiBSplineBasisData* basis);

private:
    char colorState[24];
};

class NiBSplineCompColorInterpolator : public NiBSplineColorInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineCompColorInterpolator();

private:
    NiBSplineCompColorInterpolator()
        : NiBSplineColorInterpolator(nullptr, 0xffff, nullptr)
    {
        for (int i = 0; i < 2; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    float m_afCompScalars[2];
};

// src: PC_PDB_2019 0x141c36d10
NiObject* NiBSplineCompColorInterpolator::CreateObject()
{
    AutoMemContext context(kBSplineCompColorInterpolator);
    return new NiBSplineCompColorInterpolator;
}
}   // namespace f4m_141c36d10

// @f4 0x141c36dd0
namespace f4m_141c36dd0 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 u48;
};
void FUN_141c36660(Object* apThis);
extern void* DAT_142e20c48[];

Object* FUN_141c36dd0(Object* apThis)
{
	FUN_141c36660(apThis);
	apThis->pVtable = DAT_142e20c48;
	apThis->u48 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c36dd0

// @f4 0x141c36e10
namespace f4m_141c36e10 {
uint64_t FUN_141c366b0();

extern unsigned char DAT_142e20c48[];

uint64_t FUN_141c36e10(uint64_t arg1)
{
    FUN_141c366b0();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e20c48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0x7f7fffff7f7fffffULL;
    return arg1;
}
}   // namespace f4m_141c36e10

// @f4 0x141c36fe0
namespace f4m_141c36fe0 {
class NiBSplineCompColorInterpolator;

bool FUN_141c36fe0(const NiBSplineCompColorInterpolator*)
{
    return true;
}
}   // namespace f4m_141c36fe0

// @f4 0x141c36ff0
namespace f4m_141c36ff0 {
void FUN_141c36d10();

void FUN_141c36ff0(void)
{
    FUN_141c36d10();
    return;
}
}   // namespace f4m_141c36ff0
