// src/f4staging/f4blk_141bd0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <cstddef>
#include <cstdint>

// @f4 0x141bd1080
namespace f4m_141bd1080 {
// A colour with four floating-point channels.  src: reasoned name
struct NiColor {
    float red;    // 0x00
    float green;  // 0x04
    float blue;   // 0x08
    float alpha;  // 0x0c
};

// The extra-data object carrying a colour.  src: RTTI
struct NiColorExtraData {
    void* vtable;         // 0x00
    uint8_t pad08[0x10];  // 0x08
    NiColor color;        // 0x18
};

// The derived vtable of the colour extra data.  src: RTTI
extern "C" char DAT_142e19d28[];

// Initialises the base extra-data part.  src: traced callee
extern "C" void FUN_141b965e0(void* self);

// Builds the colour extra data from the source colour.
// src: reasoned name
NiColorExtraData* NiColorExtraData_Construct(NiColorExtraData* self, const NiColor* source)
{
    FUN_141b965e0(self);
    self->vtable = DAT_142e19d28;

    memset(&self->color, 0, sizeof(self->color));
    self->color.red = source->red;
    self->color.green = source->green;
    self->color.blue = source->blue;
    self->color.alpha = source->alpha;

    return self;
}
}   // namespace f4m_141bd1080

// @f4 0x141bd10e0
namespace f4m_141bd10e0 {
// src: PC_PDB_2019 0x141bd10e0 (declaration types; members are read and written at byte offsets)
// NiColorExtraData::NiColorExtraData(class NiColor) (symbols file)

// src: RTTI
class NiColor
{
public:
    float r;
    float g;
    float b;
};

// src: RTTI
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f)
        : r(fR), g(fG), b(fB), a(fA)
    {
    }
};

// src: RTTI
class NiExtraData
{
public:
    NiExtraData();
    virtual ~NiExtraData();

    uint32_t unk08;
    void* m_kName;
};

// src: RTTI
class NiColorExtraData : public NiExtraData
{
public:
    NiColorExtraData(NiColor kColor);
    virtual ~NiColorExtraData();

    void SetValue(const NiColor kColor)
    {
        m_kColor.r = kColor.r;
        m_kColor.g = kColor.g;
        m_kColor.b = kColor.b;
        m_kColor.a = 1.0f;
    }

    NiColorA m_kColor;
};

NiColorExtraData::NiColorExtraData(NiColor kColor)
{
    SetValue(kColor);
}
}   // namespace f4m_141bd10e0

// @f4 0x141bd1150
namespace f4m_141bd1150 {
// src: REASONED copies the observed fields in order.
void CopyDword0To18And4To1CAnd8To20AndCTo24(uint32_t* dest, const uint32_t* src) {
    dest[6] = src[0];
    dest[7] = src[1];
    dest[8] = src[2];
    dest[9] = src[3];
}
}   // namespace f4m_141bd1150

// @f4 0x141bd1170
namespace f4m_141bd1170 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void FUN_141bd1170(TargetStruct* dest, SourceStruct* src)
{
    dest->unk18 = src->unk00;
    dest->unk1c = src->unk04;
    dest->unk20 = src->unk08;
}
}   // namespace f4m_141bd1170

// @f4 0x141bd1190
namespace f4m_141bd1190 {
void FUN_141bd0fa0();

void FUN_141bd1190(void)
{
    FUN_141bd0fa0();
    return;
}
}   // namespace f4m_141bd1190

// @f4 0x141bd11a0
namespace f4m_141bd11a0 {
uint64_t FUN_141b965e0();

extern unsigned char DAT_142e19d28[];
extern uint32_t DAT_143848cb0;
extern uint32_t DAT_143848cb4;
extern uint32_t DAT_143848cb8;
extern uint32_t DAT_143848cbc;

uint64_t FUN_141bd11a0(uint64_t arg1)
{
    FUN_141b965e0();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e19d28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint32_t value5 = DAT_143848cb0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value5;
    const uint32_t value7 = DAT_143848cb4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value7;
    const uint32_t value9 = DAT_143848cb8;
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value9;
    const uint32_t value11 = DAT_143848cbc;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value11;
    return arg1;
}
}   // namespace f4m_141bd11a0

// @f4 0x141bd1200
namespace f4m_141bd1200 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b96670(void* object);

// src: RTTI (NiColorExtraData, vtable slot 0 is its scalar deleting destructor)
class NiColorExtraData
{
public:
	virtual ~NiColorExtraData() { FUN_141b96670(this); }

	void* FUN_141bd1200(unsigned int flags);
};

void* NiColorExtraData::FUN_141bd1200(unsigned int flags)
{
	this->NiColorExtraData::~NiColorExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bd1200

// @f4 0x141bd1260
namespace f4m_141bd1260 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a4c0;

class NiColorExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorExtraData::GetRTTI() const
{
    return &DAT_145c0a4c0;
}
}   // namespace f4m_141bd1260

// @f4 0x141bd1350
namespace f4m_141bd1350 {
extern "C" {
    void FUN_141b963c0(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

void FUN_141bd1350(TargetObject* self, SourceObject* source) {
    FUN_141b963c0(self);
    uint32_t val = self->unk_field_24;
    source->unk_field_24 = val;
}
}   // namespace f4m_141bd1350

// @f4 0x141bd1380
namespace f4m_141bd1380 {
// Reads float extra data: its base data, then its float.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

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

// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiFloatExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiFloatExtraData : public NiExtraData
{
public:
    void FUN_141bd1380(NiStream& stream);

    float floatData;
};

void NiFloatExtraData::FUN_141bd1380(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    stream.istr->Read(&floatData, sizeof(floatData));
}
}   // namespace f4m_141bd1380

// @f4 0x141bd13d0
namespace f4m_141bd13d0 {
void FUN_141b96440();

void FUN_141bd13d0(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141bd13d0

// @f4 0x141bd13e0
namespace f4m_141bd13e0 {
void FUN_141b96450();

void FUN_141bd13e0(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141bd13e0

// @f4 0x141bd13f0
namespace f4m_141bd13f0 {
// Writes float extra data: its base data, then its float.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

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

// src: RTTI (NiExtraData); SaveBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void SaveBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiFloatExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiFloatExtraData : public NiExtraData
{
public:
    void FUN_141bd13f0(NiStream& stream);

    float floatData;
};

void NiFloatExtraData::FUN_141bd13f0(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    stream.ostr->Write(&floatData, sizeof(floatData));
}
}   // namespace f4m_141bd13f0

// @f4 0x141bd1520
namespace f4m_141bd1520 {
// The constructor of NiFloatExtraData: builds the base part, sets its own vtable and clears the 32-bit value at +0x18.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141b965e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_141bd1520 {
public:
    Base_141bd1520() { FUN_141b965e0(); }
    virtual ~Base_141bd1520();

    void FUN_141b965e0();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// src: RTTI
class NiFloatExtraData : public Base_141bd1520 {
public:
    NiFloatExtraData();
    virtual ~NiFloatExtraData();

    uint32_t value;  // 18
};

NiFloatExtraData::NiFloatExtraData() : value(0)
{
}
}   // namespace f4m_141bd1520

// @f4 0x141bd1560
namespace f4m_141bd1560 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b96670(void* object);

// src: RTTI (NiFloatExtraData, vtable slot 0 is its scalar deleting destructor)
class NiFloatExtraData
{
public:
	virtual ~NiFloatExtraData() { FUN_141b96670(this); }

	void* FUN_141bd1560(unsigned int flags);
};

void* NiFloatExtraData::FUN_141bd1560(unsigned int flags)
{
	this->NiFloatExtraData::~NiFloatExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bd1560

// @f4 0x141bd15c0
namespace f4m_141bd15c0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a4d0;

class NiFloatExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatExtraData::GetRTTI() const
{
    return &DAT_145c0a4d0;
}
}   // namespace f4m_141bd15c0

// @f4 0x141bd16b0
namespace f4m_141bd16b0 {
// src: PC_PDB_2019 0x141bd16b0
// NiFloatsExtraData::CopyMembers (Gamebryo/CoreLibs/NiMain/NiFloatsExtraData.cpp): clones the float array.

void* NiMalloc(size_t stSizeInBytes);

class NiCloningProcess;

// src: PC_PDB_2019 (NiExtraData, reduced)
class NiExtraData
{
public:
    void CopyMembers(NiExtraData* pDest, NiCloningProcess& kCloning);

    virtual ~NiExtraData();

    volatile long m_uiRefCount;
    const char* m_kName;
};

// src: PC_PDB_2019 (NiFloatsExtraData)
class NiFloatsExtraData : public NiExtraData
{
public:
    void CopyMembers(NiFloatsExtraData* pDest, NiCloningProcess& kCloning);

    unsigned int m_uiSize;
    float* m_pfValue;
};

void NiFloatsExtraData::CopyMembers(NiFloatsExtraData* pDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if (m_pfValue && m_uiSize)
    {
        pDest->m_uiSize = m_uiSize;
        pDest->m_pfValue = (float*)NiMalloc(m_uiSize * sizeof(float));
        for (unsigned int i = 0; i < m_uiSize; i++)
            pDest->m_pfValue[i] = m_pfValue[i];
    }
    else
    {
        pDest->m_pfValue = 0;
        pDest->m_uiSize = 0;
    }
}
}   // namespace f4m_141bd16b0

// @f4 0x141bd1740
namespace f4m_141bd1740 {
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

void* FUN_141b3d6c0(size_t size);  // NiMalloc (engine heap)

// src: RTTI (.?AVNiFloatsExtraData@@); the array this function loads (count and data)
struct NiFloatsExtraDataLoadView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t count;  // 18
    uint32_t unk1C;
    float* data;     // 20
};

void FUN_141b96400(NiFloatsExtraDataLoadView* data, PairStream& stream);  // NiExtraData::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiFloatsExtraData) and RTTI. Loads the base part and
// the element count, then allocates and reads the elements (no block for an empty array).
void LoadBinary(NiFloatsExtraDataLoadView* data, PairStream& stream)
{
    FUN_141b96400(data, stream);
    PairLoadBinary(stream, data->count);
    if (data->count) {
        data->data = static_cast<float*>(FUN_141b3d6c0(data->count * sizeof(float)));
        PairBinaryStream* input = stream.input;
        input->bytesDone += input->Read(data->data, data->count * sizeof(float));
    } else {
        data->data = 0;
    }
}
}   // namespace f4m_141bd1740

// @f4 0x141bd17e0
namespace f4m_141bd17e0 {
void FUN_141b96440();

void FUN_141bd17e0(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141bd17e0

// @f4 0x141bd17f0
namespace f4m_141bd17f0 {
void FUN_141b96450();

void FUN_141bd17f0(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141bd17f0

// @f4 0x141bd1800
namespace f4m_141bd1800 {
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

// src: modding community (NiStreamSaveBinary for an array, inlined: one Write of the whole block)
template <class T>
inline void PairSaveBinaryArray(PairStream& stream, const T* values, uint32_t count)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(values, static_cast<uint32_t>(sizeof(T)) * count);
}

// src: RTTI (.?AVNiFloatsExtraData@@); the array this function saves (count and data)
struct NiFloatsExtraDataArrayView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t count;  // 18
    uint32_t unk1C;
    float* data;     // 20
};

void FUN_141b964a0(NiFloatsExtraDataArrayView* data, PairStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiFloatsExtraData) and RTTI. Saves the base part, the
// element count, then the elements in one block.
void SaveBinary(NiFloatsExtraDataArrayView* data, PairStream& stream)
{
    FUN_141b964a0(data, stream);
    PairSaveBinary(stream, data->count);
    PairSaveBinaryArray(stream, data->data, data->count);
}
}   // namespace f4m_141bd1800

// @f4 0x141bd18f0
namespace f4m_141bd18f0 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The extra-data base part; its constructor is the shared one.  src: RTTI NiExtraData
struct ExtraDataBase {
    void** vtable;
    char unknown008[0x10];
};

void FUN_141b965e0(ExtraDataBase* base) throw();

// src: RTTI NiFloatsExtraData
extern void* DAT_142e1a008[];

// A count and an array of values.  src: RTTI NiFloatsExtraData
struct NiFloatsExtraData : ExtraDataBase {
    NiFloatsExtraData()
    {
        FUN_141b965e0(this);
        vtable = DAT_142e1a008;
        values = 0;
        count = 0;
    }

    uint32_t count;
    void* values;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
};

// Creates a NiFloatsExtraData with the thread context set to 0x3c.
NiFloatsExtraData* FUN_141bd18f0()
{
    ContextScope scope(0x3c);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiFloatsExtraData), 0, false);
    if (memory)
        return new (memory) NiFloatsExtraData();
    return nullptr;
}
}   // namespace f4m_141bd18f0

// @f4 0x141bd19b0
namespace f4m_141bd19b0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 u20;
};

extern void* DAT_142e1a008[];
void FUN_141b965e0();
void FUN_141bd1a10(Object*, unsigned int, unsigned __int64);

Object* FUN_141bd19b0(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	FUN_141b965e0();
	apThis->u20 = 0;
	apThis->pVtable = DAT_142e1a008;
	FUN_141bd1a10(apThis, (unsigned int)auiArg1, auiArg2);
	return apThis;
}
}   // namespace f4m_141bd19b0

// @f4 0x141bd1a10
namespace f4m_141bd1a10 {
// src: PC_PDB_2019 0x141bd1a10

void NiFree(void* pvMem);
void* NiMalloc(size_t stSizeInBytes);

class NiFloatsExtraData {
public:
    uint8_t unk00[0x18];
    uint32_t m_uiSize; // +0x18
    uint32_t unk1c;    // +0x1c
    float* m_pfValue;  // +0x20

    void SetArray(uint32_t uiSize, const float* pfValue);
};

void NiFloatsExtraData::SetArray(uint32_t uiSize, const float* pfValue) {
    NiFree(m_pfValue);
    if (pfValue && uiSize) {
        m_uiSize = uiSize;
        m_pfValue = static_cast<float*>(NiMalloc(static_cast<size_t>(uiSize) << 2));
        for (uint32_t i = 0; i < uiSize; ++i) {
            m_pfValue[i] = pfValue[i];
        }
    } else {
        m_uiSize = 0;
        m_pfValue = nullptr;
    }
}
}   // namespace f4m_141bd1a10

// @f4 0x141bd1b50
namespace f4m_141bd1b50 {
struct Array_141bd1b50 {
    char unk00[0x18];
    unsigned int count;  // 18
    unsigned int unk1c;  // 1c
    float* values;       // 20
};

// src: reasoned; stores value i when it is in range; true on success. Name unknown.
bool FUN_141bd1b50(Array_141bd1b50* array, unsigned int i, float value)
{
    if (i < array->count) {
        array->values[i] = value;
        return true;
    }
    return false;
}
}   // namespace f4m_141bd1b50

// @f4 0x141bd1b70
namespace f4m_141bd1b70 {
struct Array_141bd1b70 {
    char unk00[0x18];
    unsigned int count;  // 18
    unsigned int unk1c;  // 1c
    float* values;       // 20
};

// src: reasoned; value i, or 0 out of range. Name unknown.
float FUN_141bd1b70(const Array_141bd1b70* array, unsigned int i)
{
    if (i < array->count) {
        return array->values[i];
    }
    return 0.0f;
}
}   // namespace f4m_141bd1b70

// @f4 0x141bd1b90
namespace f4m_141bd1b90 {
void FUN_141bd18f0();

void FUN_141bd1b90(void)
{
    FUN_141bd18f0();
    return;
}
}   // namespace f4m_141bd1b90

// @f4 0x141bd1ba0
namespace f4m_141bd1ba0 {
extern void* DAT_142e1a008[];struct Object{void* vtable;void* field8;void* field10;unsigned count;void* data;void FUN_141b965e0();Object* FUN_141bd1ba0();};Object* Object::FUN_141bd1ba0(){FUN_141b965e0();vtable=DAT_142e1a008;data=0;count=0;return this;}
}   // namespace f4m_141bd1ba0

// @f4 0x141bd1bd0
namespace f4m_141bd1bd0 {
uint64_t FUN_141b3d920(uint64_t);
uint64_t FUN_141b96670(uint64_t);

extern unsigned char DAT_142e1a008[];

uint64_t FUN_141bd1bd0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e1a008);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    FUN_141b3d920(value2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    return FUN_141b96670(arg1);
}
}   // namespace f4m_141bd1bd0

// @f4 0x141bd1c10
namespace f4m_141bd1c10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e1a008[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*, int);
void* FUN_141b96670(void*);

void* FUN_141bd1c10(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e1a008;
    FUN_141b3d920(apArg1->m20, apArg2);
    apArg1->m20 = 0;
    FUN_141b96670(apArg1);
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
}   // namespace f4m_141bd1c10

// @f4 0x141bd1c90
namespace f4m_141bd1c90 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a4e0;

class NiFloatsExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatsExtraData::GetRTTI() const
{
    return &DAT_145c0a4e0;
}
}   // namespace f4m_141bd1c90

// @f4 0x141bd1ca0
namespace f4m_141bd1ca0 {
struct MemoryManager;
struct CloningProcess;
struct FogProperty;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
FogProperty* FUN_141bd21b0(void* storage);
void FUN_141baaee0(FogProperty* source, FogProperty* copy, CloningProcess* process);
void FUN_141b949a0(FogProperty* source, FogProperty* copy, CloningProcess* process);

struct FogProperty
{
    void* dispatch;
    uint64_t referenceState;
    const char* name;
    void* controller;
    void* extraData;
    uint16_t flags;
    float depth;
    float nearRed;
    float nearGreen;
    float nearBlue;
    float farRed;
    float farGreen;
    float farBlue;

    FogProperty* FUN_141bd1ca0(CloningProcess* process);
};

inline void* AllocateFogProperty()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, sizeof(FogProperty), 0, false);
}

FogProperty* FogProperty::FUN_141bd1ca0(CloningProcess* process)
{
    if (controller)
    {
        void* storage = AllocateFogProperty();
        FogProperty* copy = storage ? FUN_141bd21b0(storage) : 0;
        FUN_141baaee0(this, copy, process);
        copy->flags = flags;
        copy->depth = depth;
        copy->nearRed = nearRed;
        copy->nearGreen = nearGreen;
        copy->nearBlue = nearBlue;
        copy->farRed = farRed;
        copy->farGreen = farGreen;
        copy->farBlue = farBlue;
        return copy;
    }
    FUN_141b949a0(this, this, process);
    return this;
}
}   // namespace f4m_141bd1ca0

// @f4 0x141bd1d80
namespace f4m_141bd1d80 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x28];
	unsigned short u28;
	char pad2a[0x2];
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
};

struct Arg1
{
	char pad00[0x28];
	unsigned short u28;
	char pad2a[0x2];
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
};

void FUN_141baaee0();

void FUN_141bd1d80(Object* apThis, Arg1* apArg1)
{
	FUN_141baaee0();
	apArg1->u28 = (unsigned short)apThis->u28;
	apArg1->u2c = apThis->u2c;
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	unsigned int v0 = apThis->u44;
	apArg1->u44 = v0;
}
}   // namespace f4m_141bd1d80

// @f4 0x141bd1de0
namespace f4m_141bd1de0 {
// A binary read stream: the virtual read() at vtable slot 5 copies size bytes into dst
// and returns the number of bytes consumed, which is added to the stream position.
class FogStream {
public:
    virtual uint64_t unused0() = 0;
    virtual uint64_t unused1() = 0;
    virtual uint64_t unused2() = 0;
    virtual uint64_t unused3() = 0;
    virtual uint64_t unused4() = 0;
    virtual uint64_t read(void* dst, uint32_t size) = 0;  // src: vtable slot 5

    uint64_t position;
};

// An object that owns the stream used while loading a fog property.
struct FogLoadSource {
    unsigned char inherited[0x398];
    FogStream* stream;
};

// NiFogProperty layout: the fields the loader touches.
struct NiFogProperty {
    unsigned char inherited[0x28];
    uint16_t fogMode;
    uint32_t fogDensity;
    float color[3];
};

// src: FUN_141bd1de0 (name unknown; owner NiFogProperty virtual slot 27).
void FUN_141baaef0(NiFogProperty* self, FogLoadSource* source);
void FUN_141ba9980(void* dst, FogLoadSource* source);

void FUN_141bd1de0(NiFogProperty* self, FogLoadSource* source)
{
    FUN_141baaef0(self, source);
    FogStream* stream = source->stream;
    stream->position += stream->read(&self->fogMode, 2);
    stream = source->stream;
    stream->position += stream->read(&self->fogDensity, 4);
    FUN_141ba9980(&self->color, source);
}
}   // namespace f4m_141bd1de0

// @f4 0x141bd1e60
namespace f4m_141bd1e60 {
void FUN_141baaf00();

void FUN_141bd1e60(void)
{
    FUN_141baaf00();
    return;
}
}   // namespace f4m_141bd1e60

// @f4 0x141bd1e70
namespace f4m_141bd1e70 {
void FUN_141baaf10();

void FUN_141bd1e70(void)
{
    FUN_141baaf10();
    return;
}
}   // namespace f4m_141bd1e70

// @f4 0x141bd1e80
namespace f4m_141bd1e80 {
uint64_t FUN_141baaf20();
class DispatchInterface141bd1e80_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141bd1e80_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t FUN_141ba9a10(uint64_t, uint64_t);

uint64_t FUN_141bd1e80(uint64_t arg1, uint64_t arg2)
{
    FUN_141baaf20();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bd1e80_31*>(value2)->Invoke(arg1 + 0x28, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141bd1e80_4f*>(value6)->Invoke(arg1 + 0x2c, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return FUN_141ba9a10(arg1 + 0x30, arg2);
}
}   // namespace f4m_141bd1e80
