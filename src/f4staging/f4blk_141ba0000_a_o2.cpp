// src/f4staging/f4blk_141ba0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x141baa0d0
namespace f4m_141baa0d0 {
// src: PDB 1.10.155
struct NiExtraData {
    void* vtable;
    uint32_t refCount;
    uint32_t pad0C;
    BSFixedString m_kName;
};

extern const unsigned char DAT_142e15aa8[];

void* FUN_141b965e0(void*);
void* FUN_141b41ca0(void*);
void* FUN_141b41ed0(void*, const void*);

// src: PDB 1.10.155
struct NiStringExtraData : NiExtraData {
    BSFixedString m_kString;

    NiStringExtraData(const BSFixedString* kString);
};

// src: PDB 1.10.155
NiStringExtraData::NiStringExtraData(const BSFixedString* kString)
{
    FUN_141b965e0(this);
    *(const void**)this = DAT_142e15aa8;
    FUN_141b41ca0(&this->m_kString);
    FUN_141b41ed0(&this->m_kString, kString);
}
}   // namespace f4m_141baa0d0

// @f4 0x141baa150
namespace f4m_141baa150 {
// The vtable installed by the string-extra-data constructor.  src: RTTI
extern "C" char DAT_142e15aa8[];   // ??_7NiStringExtraData@@6B@

// The base constructor and the string member constructor.  src: reasoned name
extern "C" void FUN_141b965e0(void* self);
extern "C" void FUN_141b41ca0(void* member);

// A string-valued extra data block.  src: RTTI (class key)
struct NiStringExtraData {
    void* m_vptr;            // 0x00
    uint8_t m_pad08[0x10];   // 0x08
    void* m_pString;         // 0x18
};

// Builds the extra-data block and its string member.  src: reasoned name
NiStringExtraData* NiStringExtraData_ctor(NiStringExtraData* self)
{
    FUN_141b965e0(self);
    self->m_vptr = DAT_142e15aa8;
    FUN_141b41ca0(&self->m_pString);
    return self;
}
}   // namespace f4m_141baa150

// @f4 0x141baa180
namespace f4m_141baa180 {
void FUN_141b41e60(void* string) throw();
void FUN_141b96670(void* extraData) throw();

// BSFixedString as a member destructor sees it.  src: modding community
struct BSFixedString {
    ~BSFixedString() throw() { FUN_141b41e60(this); }

    const char* data;
};

// NiExtraData; its destructor is out of line.  src: RTTI (class), modding community (layout)
class __declspec(novtable) NiExtraData {
public:
    virtual ~NiExtraData() throw() { FUN_141b96670(this); }

    uint32_t refCount;  // 08
    const char* name;   // 10
};

// src: RTTI
class NiStringExtraData : public NiExtraData {
public:
    virtual ~NiStringExtraData() throw();

    BSFixedString value;  // 18
};

// src: RTTI (class); releases the string, then the NiExtraData base
NiStringExtraData::~NiStringExtraData() throw()
{
}
}   // namespace f4m_141baa180

// @f4 0x141baa1b0
namespace f4m_141baa1b0 {
struct MemoryManager141baa1b0;
extern MemoryManager141baa1b0 DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager141baa1b0* pool, int* initFlag);
void FUN_141b0f2e0(MemoryManager141baa1b0* pool, void* block, int flags);
void FUN_141b41e60(void** str);       // BSFixedString destructor
void FUN_141b96670(void* extraData); // NiExtraData destructor

extern const void* const DAT_142e15aa8[]; // NiStringExtraData::`vftable'

// src: RTTI NiStringExtraData
struct NiStringExtraData {
    const void* const* vtable;
    uint32_t refCount;
    void* name;
    void* value;
};

// src: RTTI NiStringExtraData (scalar deleting destructor)
NiStringExtraData* NiStringExtraData_ScalarDelete(NiStringExtraData* data, unsigned int flags)
{
    data->vtable = DAT_142e15aa8;
    FUN_141b41e60(&data->value);
    FUN_141b96670(data);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, data, 0);
    }
    return data;
}
}   // namespace f4m_141baa1b0

// @f4 0x141baa220
namespace f4m_141baa220 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a058;

class NiStringExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiStringExtraData::GetRTTI() const
{
    return &DAT_145c0a058;
}
}   // namespace f4m_141baa220

// @f4 0x141baa230
namespace f4m_141baa230 {
class BSPositionData;

BSPositionData* FUN_141baa230(BSPositionData* self)
{
    return self;
}
}   // namespace f4m_141baa230

// @f4 0x141baa240
namespace f4m_141baa240 {
uint64_t FUN_141b96400();
class DispatchInterface141baa240_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t FUN_141baaa40(uint64_t, uint64_t, uint32_t);

uint64_t FUN_141baa240(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    FUN_141b96400();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    outputValue1 = 0;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141baa240_3a*>(value2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint32_t value7 = outputValue1;
    const uint64_t callResult3 = FUN_141baaa40(arg1, arg2, value7);
    return callResult3;
}
}   // namespace f4m_141baa240

// @f4 0x141baa2b0
namespace f4m_141baa2b0 {
void FUN_141b96440();

void FUN_141baa2b0(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141baa2b0

// @f4 0x141baa2c0
namespace f4m_141baa2c0 {
void FUN_141b96450();

void FUN_141baa2c0(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141baa2c0

// @f4 0x141baa2d0
namespace f4m_141baa2d0 {
struct BinaryOutput {
    virtual ~BinaryOutput();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    void Write(const void* data, size_t size) {
        position += DoWrite(data, size);
    }
};

class NiStream {
public:
    uint8_t unknown00[0x3a0];
    BinaryOutput* output;
};

class NiExtraData {
public:
    uint8_t objectData[0x18];
    void SaveBinary(NiStream& stream);
};

class BSPositionData : public NiExtraData {
public:
    uint16_t* positions;        // 0x18
    uint8_t pad20[8];
    uint32_t count;             // 0x28

    void FUN_141baa2d0(NiStream& stream);
};

void BSPositionData::FUN_141baa2d0(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    stream.output->Write(&count, sizeof(count));
    uint32_t n = count;
    if (n)
    {
        uint32_t bytes = n * sizeof(uint16_t);
        stream.output->Write(positions, bytes);
    }
}
}   // namespace f4m_141baa2d0

// @f4 0x141baa350
namespace f4m_141baa350 {
void FUN_141b964e0();

void FUN_141baa350(void)
{
    FUN_141b964e0();
    return;
}
}   // namespace f4m_141baa350

// @f4 0x141baa360
namespace f4m_141baa360 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_145c0a080;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83[];
extern uint8_t DAT_142b57d10;
extern void* DAT_142e15c48[];

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b96610(void* object, const void* source);
void FUN_142936bcc(void* object);
void FUN_141b966c0(void* object, const void* name);

struct Object_141baa360
{
    uint8_t unk00[8];                  
};

extern Object_141baa360 DAT_1458d4170;

void FUN_141b41d40(Object_141baa360* string, const char* text);

struct PositionData_141baa360
{
    void* vtable;                      
    uint8_t unk08[0x10];               
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint32_t unk30;                    
    uint32_t unk34;                    
};

void* FUN_141baa360()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false);
    PositionData_141baa360* data = (PositionData_141baa360*)memory;

    if (memory)
    {
        FUN_141b96610(memory, &DAT_145c0a080);
        data->unk30 = 1;
        data->vtable = DAT_142e15c48;
        data->unk18 = 0;
        data->unk20 = 0;
        data->unk28 = 0;
    }
    else
    {
        data = 0;
    }

    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0)
    {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }

    FUN_141b966c0(data, &DAT_1458d4170);
    return data;
}
}   // namespace f4m_141baa360

// @f4 0x141baa530
namespace f4m_141baa530 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e15c48[];
void FUN_141b0f450(void*, void*);
void FUN_141b96670(Object*);

void FUN_141baa530(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	apThis->pVtable = DAT_142e15c48;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	unsigned __int64 v1 = apThis->u20;
	if (v1)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	}
	FUN_141b96670(apThis);
}
}   // namespace f4m_141baa530

// @f4 0x141baa5d0
namespace f4m_141baa5d0 {
struct Arg1;
struct Local10;
class Type2_398;
struct Result2;

struct Arg1
{
	char pad00[0x398];
	Type2_398* p398;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

class Type2_398
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned __int64 V5(void*, unsigned int);
	unsigned __int64 u8;
};

struct Result2
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_145c0a080[];
extern void* DAT_142e15c48[];
void FUN_141b0f450(void*, void*);
void FUN_141b96610(Result2*, void*);
void FUN_141baaa40(Result2*, Arg1*, unsigned int);
void FUN_141b978c0(unsigned __int64, Result2*);

Result2* FUN_141baa5d0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Local10 kLocal10;
	Type2_398* v0 = apArg1->p398;
	kLocal10.u0 = 0;
	unsigned __int64 r0 = v0->V5(&kLocal10, 4);
	v0->u8 = v0->u8 + r0;
	Result2* v2;
	if (kLocal10.u0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result2* r2 = static_cast<Result2*>(DAT_1438cc980.Allocate(0x38, 0, false));
	Result2* v1;
	if (r2)
	{
	FUN_141b96610(r2, DAT_145c0a080);
	r2->u18 = 0;
	r2->pVtable = DAT_142e15c48;
	r2->u20 = 0;
	r2->u28 = 0;
	r2->u30 = 1;
	v1 = r2;
	}
	else
	{
	v1 = 0;
	}
	FUN_141baaa40(v1, apArg1, kLocal10.u0);
	FUN_141b978c0(auiArg0, v1);
	v2 = v1;
	}
	else
	{
	v2 = 0;
	}
	return v2;
}
}   // namespace f4m_141baa5d0

// @f4 0x141baa6c0
namespace f4m_141baa6c0 {
// The normalized byte input is finite and nonzero. Its magnitude is always
// representable as a normal half, but the older half converter includes the
// general saturation and denormal branches.
static uint16_t FloatToHalf(float value)
{
  uint32_t bits;
  memcpy(&bits, &value, sizeof(bits));
  const uint32_t sign = (bits >> 16) & 0x8000;
  bits &= 0x7fffffff;
  uint32_t magnitude;
  if (bits > 0x47ffefff) {
    magnitude = 0x7fff;
  } else {
    if (bits < 0x38800000) {
      const unsigned shift = 113 - (bits >> 23);
      bits = (0x800000 | (bits & 0x7fffff)) >> shift;
    } else {
      bits += 0xc8000000;
    }
    magnitude = ((bits + 0xfff + ((bits >> 13) & 1)) >> 13) & 0x7fff;
  }
  return static_cast<uint16_t>(sign | magnitude);
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);

struct HalfPoint {
  unsigned short x, y, z;
};
struct VertexLayout {
  unsigned stride, position, normal, skin;
};
struct SkinVertex {
  unsigned short weights[4];
  unsigned char indices[4];
};
struct NiExtraData {
  virtual ~NiExtraData();
  unsigned refCount;
  const char *name;
};
struct BSPositionData : NiExtraData {
  unsigned short *data;
  SkinVertex *skin;
  unsigned dataLength, skinLength, flags;
};
extern BSPositionData *FUN_141baa430(void *, unsigned, unsigned);

// src: RTTI identifies BSPositionData and its NiExtraData base.
BSPositionData *FUN_141baa6c0(const unsigned char *vertices,
                              const unsigned short *indices,
                              unsigned vertexCount, unsigned indexCount,
                              const VertexLayout &layout, bool copySkin) {
  const unsigned vertexWords = 6 * vertexCount;
  const unsigned totalWords = 6 * vertexCount + indexCount;
  const unsigned skinWords = 12 * vertexCount;
  BSPositionData *result = 0;
  if (vertices && indices) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void *storage =
        FUN_141b0efd0(&DAT_1438cc980, sizeof(BSPositionData), 0, false);
    result = storage ? FUN_141baa430(storage, totalWords + 2, skinWords) : 0;

    unsigned short *data = result->data;
    const unsigned stride = layout.stride;
    for (unsigned i = 0; i < vertexCount; ++i) {
      const unsigned char *source = vertices + i * stride + layout.position;
      memcpy(data + 3u * i, source, sizeof(HalfPoint));
    }
    for (unsigned i = 0; i < vertexCount; ++i) {
      unsigned short *dest = data + vertexCount * 3u + 3u * i;
      const unsigned char *normal = vertices + i * stride + layout.normal;
      dest[0] = FloatToHalf(
          normal[0] * (2.0f / 255.0f) - 1.0f);
      dest[1] = FloatToHalf(
          normal[1] * (2.0f / 255.0f) - 1.0f);
      dest[2] = FloatToHalf(
          normal[2] * (2.0f / 255.0f) - 1.0f);
    }
    memcpy(data + vertexWords, indices, sizeof(*indices) * indexCount);
    if (copySkin) {
      const unsigned char *skin = vertices + layout.skin;
      SkinVertex *output = result->skin;
      for (unsigned i = 0; i < vertexCount; ++i) {
        const unsigned char *source = skin + i * stride;
        memcpy(output + i, source, sizeof(*output));
      }
    }
  }
  return result;
}
}   // namespace f4m_141baa6c0

// @f4 0x141baab20
namespace f4m_141baab20 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<uint16_t>(NiStream& stream, uint16_t* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace f4m_141baab20

// @f4 0x141baab50
namespace f4m_141baab50 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<uint16_t>(NiStream& stream, uint16_t* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace f4m_141baab50

// @f4 0x141baab80
namespace f4m_141baab80 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};

extern char DAT_145c0a080[];
extern void* DAT_142e15c48[];
void FUN_141b96610(Object*, void*);

Object* FUN_141baab80(Object* apThis)
{
	FUN_141b96610(apThis, DAT_145c0a080);
	apThis->u30 = 1;
	apThis->pVtable = DAT_142e15c48;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_141baab80

// @f4 0x141baabc0
namespace f4m_141baabc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPositionData;

void FUN_141baa530(BSPositionData* object);  // BSPositionData's destructor

// src: RTTI (slot 0 of BSPositionData's vtable, .?AVBSPositionData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSPositionData* object, unsigned int flags)
{
    FUN_141baa530(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141baabc0

// @f4 0x141baac20
namespace f4m_141baac20 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a070;

class BSPositionData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPositionData::GetRTTI() const
{
    return &DAT_145c0a070;
}
}   // namespace f4m_141baac20

// @f4 0x141baac30
namespace f4m_141baac30 {
class BSPositionData;

bool FUN_141baac30(const BSPositionData*)
{
    return true;
}
}   // namespace f4m_141baac30

// @f4 0x141baac40
namespace f4m_141baac40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_141baac40(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_141baac40

// @f4 0x141baac50
namespace f4m_141baac50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_141baac50(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_141baac50

// @f4 0x141baac60
namespace f4m_141baac60 {
// src: PC_PDB_2019 0x141baac60
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Point
{
    float x;          // 0x00
    float y;          // 0x04
    float z;          // 0x08
    volatile int w;   // 0x0c

    Point* init();
};

Point* Point::init()
{
    x = DAT_145c08da0;
    y = DAT_145c08da4;
    z = DAT_145c08da8;
    w = 0;
    return this;
}
}   // namespace f4m_141baac60

// @f4 0x141baaca0
namespace f4m_141baaca0 {
struct Vector3 { float x,y,z; }; struct Plane { Vector3 normal; float constant; Plane(const Vector3& n,float c); };
Plane::Plane(const Vector3& n,float c):normal(n),constant(c) {}
}   // namespace f4m_141baaca0

// @f4 0x141baacc0
namespace f4m_141baacc0 {
struct Vec4_141baacc0
{
    float x;
    float y;
    float z;
    float w;
};

Vec4_141baacc0* FUN_141baacc0(Vec4_141baacc0* result, const Vec4_141baacc0* a, const Vec4_141baacc0* b)
{
    result->x = a->x;
    result->y = a->y;
    result->z = a->z;
    result->w = a->x * b->x + a->y * b->y + a->z * b->z;
    return result;
}
}   // namespace f4m_141baacc0

// @f4 0x141baae50
namespace f4m_141baae50 {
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

// A record with a 4-byte field at +0xc.  src: reasoned name
struct Record {
    char unknown000[0xc];
    uint32_t value;

    void FUN_141baae50(File* file);
};

void FUN_141b8f960(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141baae50(File* file)
{
    FUN_141b8f960(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141baae50

// @f4 0x141baaea0
namespace f4m_141baaea0 {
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

// A record with a 4-byte field at +0xc.  src: reasoned name
struct Record {
    char unknown000[0xc];
    uint32_t value;

    void FUN_141baaea0(File* file);
};

void FUN_141b8f9f0(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141baaea0(File* file)
{
    FUN_141b8f9f0(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141baaea0

// @f4 0x141baaee0
namespace f4m_141baaee0 {
void FUN_141b97360();

void FUN_141baaee0(void)
{
    FUN_141b97360();
    return;
}
}   // namespace f4m_141baaee0

// @f4 0x141baaef0
namespace f4m_141baaef0 {
void FUN_141b974b0();

void FUN_141baaef0(void)
{
    FUN_141b974b0();
    return;
}
}   // namespace f4m_141baaef0

// @f4 0x141baaf00
namespace f4m_141baaf00 {
void FUN_141b97500();

void FUN_141baaf00(void)
{
    FUN_141b97500();
    return;
}
}   // namespace f4m_141baaf00

// @f4 0x141baaf10
namespace f4m_141baaf10 {
void FUN_141b975d0();

void FUN_141baaf10(void)
{
    FUN_141b975d0();
    return;
}
}   // namespace f4m_141baaf10

// @f4 0x141baaf20
namespace f4m_141baaf20 {
void FUN_141b97640();

void FUN_141baaf20(void)
{
    FUN_141b97640();
    return;
}
}   // namespace f4m_141baaf20

// @f4 0x141baaf30
namespace f4m_141baaf30 {
void FUN_141b976f0();

void FUN_141baaf30(void)
{
    FUN_141b976f0();
    return;
}
}   // namespace f4m_141baaf30

// @f4 0x141baaf40
namespace f4m_141baaf40 {
struct Node_141baaf40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node_141baaf40* next;
};

struct List_141baaf40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Node_141baaf40* head;
};

extern "C" void FUN_141baaf40(List_141baaf40* self, void* arg)
{
    Node_141baaf40* node = self->head;
    if (node != nullptr) {
        do {
            void** vtable = *reinterpret_cast<void***>(node);
            typedef void (*Func)(Node_141baaf40*, void*);
            Func func = reinterpret_cast<Func>(vtable[0x150 / 8]);
            func(node, arg);
            node = node->next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_141baaf40

// @f4 0x141baaf90
namespace f4m_141baaf90 {
struct MemoryManager;
struct CloneContext;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;


void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, uint32_t size, uint32_t alignment, bool aligned);

class SceneProperty;
void FUN_141b97f10(SceneProperty* property) throw();

class __declspec(novtable) SceneProperty
{
public:
    SceneProperty() throw() { FUN_141b97f10(this); }
    virtual ~SceneProperty() throw() {}
    uint32_t referenceCount;
    const char* name;
    void* controllers;
    void* extraData;
};

struct NiAlphaProperty : SceneProperty
{
    struct BlendFlags
    {
        uint16_t bits;
        BlendFlags() : bits(0xec) {}
    } blendFlags;
    uint8_t alphaThreshold;

    NiAlphaProperty() throw()
    {
        alphaThreshold = 0;
    }

    NiAlphaProperty* FUN_141baaf90(CloneContext* context) const;
};

void FUN_141baaee0(const SceneProperty* property, SceneProperty* copy, CloneContext* context);

inline void* AllocateProperty(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

NiAlphaProperty* NiAlphaProperty::FUN_141baaf90(CloneContext* context) const
{
    NiAlphaProperty* copy = new (AllocateProperty(sizeof(NiAlphaProperty))) NiAlphaProperty;
    FUN_141baaee0(this, copy, context);
    copy->blendFlags.bits = blendFlags.bits;
    copy->alphaThreshold = alphaThreshold;
    return copy;
}
}   // namespace f4m_141baaf90
