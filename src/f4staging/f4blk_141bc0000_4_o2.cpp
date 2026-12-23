// src/f4staging/f4blk_141bc0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141bc4050
namespace f4m_141bc4050 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a298;

class BSDynamicTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDynamicTriShape::GetRTTI() const
{
    return &DAT_145c0a298;
}
}   // namespace f4m_141bc4050

// @f4 0x141bc4060
namespace f4m_141bc4060 {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* FUN_141bc4060(Obj* self) { return self->m_value; }
}   // namespace f4m_141bc4060

// @f4 0x141bc4070
namespace f4m_141bc4070 {
class BSDynamicTriShape;

BSDynamicTriShape* FUN_141bc4070(BSDynamicTriShape* self)
{
    return self;
}
}   // namespace f4m_141bc4070

// @f4 0x141bc4080
namespace f4m_141bc4080 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x188.  src: reasoned name
struct Holder {
    char unknown000[0x188];
    RefObject* object;

    void FUN_141bc4080(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_141bc4080(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141bc4080

// @f4 0x141bc40c0
namespace f4m_141bc40c0 {
namespace DirectX {
namespace PackedVector {

static inline uint16_t XMConvertFloatToHalf(float Value) {
    uint32_t Result;
    uint32_t IValue = reinterpret_cast<const uint32_t*>(&Value)[0];
    uint32_t Sign = (IValue & 0x80000000U) >> 16U;
    IValue = IValue & 0x7FFFFFFFU;

    if (IValue > 0x47FFEFFFU) {
        Result = 0x7FFFU;
    } else {
        if (IValue < 0x38800000U) {
            uint32_t Shift = 113U - (IValue >> 23U);
            IValue = (0x800000U | (IValue & 0x7FFFFFU)) >> Shift;
        } else {
            IValue += 0xC8000000U;
        }

        Result = ((IValue + 0x0FFFU + ((IValue >> 13U) & 1U)) >> 13U) & 0x7FFFU;
    }
    return static_cast<uint16_t>(Result | Sign);
}

// src: PC_PDB_2019 0x141bc40c0
uint16_t* XMConvertFloatToHalfStream(uint16_t* pOutputStream, size_t OutputStride, const float* pInputStream, size_t InputStride, size_t FloatCount) {
    const uint8_t* pInputVector = reinterpret_cast<const uint8_t*>(pInputStream);
    uint8_t* pOutputVector = reinterpret_cast<uint8_t*>(pOutputStream);

    for (size_t i = 0; i < FloatCount; ++i) {
        *reinterpret_cast<uint16_t*>(pOutputVector) = XMConvertFloatToHalf(*reinterpret_cast<const float*>(pInputVector));
        pInputVector += InputStride;
        pOutputVector += OutputStride;
    }

    return pOutputStream;
}

} // namespace PackedVector
} // namespace DirectX
}   // namespace f4m_141bc40c0

// @f4 0x141bc44a0
namespace f4m_141bc44a0 {
void* FUN_141b3d6c0(size_t size);

struct IndexedData {
    void FUN_141bc44a0(IndexedData* copy);

    uint8_t unk00[0x18];
    uint32_t count;
    uint32_t unk1c;
    uint32_t* indices;
};

void FUN_141b963c0(IndexedData* data, IndexedData* copy);

// Copies the base part, then duplicates the index array into copy.
void IndexedData::FUN_141bc44a0(IndexedData* copy) {
    FUN_141b963c0(this, copy);
    if (indices && count) {
        copy->count = count;
        copy->indices = static_cast<uint32_t*>(FUN_141b3d6c0(static_cast<size_t>(count) * sizeof(uint32_t)));
        for (uint32_t i = 0; i < count; ++i) {
            copy->indices[i] = indices[i];
        }
    } else {
        copy->indices = 0;
        copy->count = 0;
    }
}
}   // namespace f4m_141bc44a0

// @f4 0x141bc4530
namespace f4m_141bc4530 {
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

// src: RTTI (.?AVNiIntegersExtraData@@); the array this function loads (count and data)
struct NiIntegersExtraDataLoadView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t count;  // 18
    uint32_t unk1C;
    int32_t* data;   // 20
};

void FUN_141b96400(NiIntegersExtraDataLoadView* data, PairStream& stream);  // NiExtraData::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiIntegersExtraData) and RTTI. Loads the base part and
// the element count, then allocates and reads the elements (no block for an empty array).
void LoadBinary(NiIntegersExtraDataLoadView* data, PairStream& stream)
{
    FUN_141b96400(data, stream);
    PairLoadBinary(stream, data->count);
    if (data->count) {
        data->data = static_cast<int32_t*>(FUN_141b3d6c0(data->count * sizeof(int32_t)));
        PairBinaryStream* input = stream.input;
        input->bytesDone += input->Read(data->data, data->count * sizeof(int32_t));
    } else {
        data->data = 0;
    }
}
}   // namespace f4m_141bc4530

// @f4 0x141bc45d0
namespace f4m_141bc45d0 {
void FUN_141b96440();

void FUN_141bc45d0(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141bc45d0

// @f4 0x141bc45e0
namespace f4m_141bc45e0 {
void FUN_141b96450();

void FUN_141bc45e0(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141bc45e0

// @f4 0x141bc45f0
namespace f4m_141bc45f0 {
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

// src: RTTI (.?AVNiIntegersExtraData@@); the array this function saves (count and data)
struct NiIntegersExtraDataArrayView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t count;  // 18
    uint32_t unk1C;
    int32_t* data;   // 20
};

void FUN_141b964a0(NiIntegersExtraDataArrayView* data, PairStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiIntegersExtraData) and RTTI. Saves the base part, the
// element count, then the elements in one block.
void SaveBinary(NiIntegersExtraDataArrayView* data, PairStream& stream)
{
    FUN_141b964a0(data, stream);
    PairSaveBinary(stream, data->count);
    PairSaveBinaryArray(stream, data->data, data->count);
}
}   // namespace f4m_141bc45f0

// @f4 0x141bc4670
namespace f4m_141bc4670 {
// src: RTTI (NiIntegersExtraData) and Gamebryo's NiIntegersExtraData::IsEqual: equal when the other object exists,
// has the same number of integers, and both arrays are missing or hold the same values.

class NiObject141bc4670
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool IsEqual(NiObject141bc4670* pObject);   // slot 31
};

// src: RTTI (NiIntegersExtraData)
class NiIntegersExtraData : public NiObject141bc4670
{
public:
    virtual bool IsEqual(NiObject141bc4670* pObject);

    char unk08[0x18 - 0x08];
    uint32_t m_uiSize;   // 18
    int32_t* m_piValue;  // 20
};

bool NiIntegersExtraData::IsEqual(NiObject141bc4670* pObject)
{
    if (!pObject)
        return false;

    NiIntegersExtraData* pExtra = (NiIntegersExtraData*)pObject;

    if (m_uiSize != pExtra->m_uiSize)
        return false;

    if ((m_piValue && !pExtra->m_piValue) || (!m_piValue && pExtra->m_piValue))
        return false;

    if (m_piValue) {
        for (uint32_t i = 0; i < m_uiSize; i++) {
            if (m_piValue[i] != pExtra->m_piValue[i])
                return false;
        }
    }

    return true;
}
}   // namespace f4m_141bc4670

// @f4 0x141bc46d0
namespace f4m_141bc46d0 {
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

// src: RTTI NiIntegersExtraData
extern void* DAT_142e17dd8[];

// A count and an array of values.  src: RTTI NiIntegersExtraData
struct NiIntegersExtraData : ExtraDataBase {
    NiIntegersExtraData()
    {
        FUN_141b965e0(this);
        vtable = DAT_142e17dd8;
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

// Creates a NiIntegersExtraData with the thread context set to 0x3c.
NiIntegersExtraData* FUN_141bc46d0()
{
    ContextScope scope(0x3c);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiIntegersExtraData), 0, false);
    if (memory)
        return new (memory) NiIntegersExtraData();
    return nullptr;
}
}   // namespace f4m_141bc46d0

// @f4 0x141bc4790
namespace f4m_141bc4790 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 u20;
};

extern void* DAT_142e17dd8[];
void FUN_141b965e0();
void FUN_141bc47f0(Object*, unsigned int, unsigned __int64);

Object* FUN_141bc4790(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	FUN_141b965e0();
	apThis->u20 = 0;
	apThis->pVtable = DAT_142e17dd8;
	FUN_141bc47f0(apThis, (unsigned int)auiArg1, auiArg2);
	return apThis;
}
}   // namespace f4m_141bc4790

// @f4 0x141bc47f0
namespace f4m_141bc47f0 {
void NiFree(void* ptr);
void* FUN_141b3d6c0(size_t bytes);

struct TargetArray {
    char reserved0[0x18];
    uint32_t count;      // +0x18
    char reserved1[4];
    void* data;          // +0x20
};

void FUN_141bc47f0(TargetArray* self, uint32_t count, const int* src)
{
    NiFree(self->data);
    if (src != 0 && count != 0) {
        uint32_t n = count;
        self->count = count;
        self->data = FUN_141b3d6c0((size_t)count * 4);
        if (n != 0) {
            for (uint32_t i = 0; i < n; ++i)
                ((int*)self->data)[i] = src[i];
        }
    } else {
        self->count = 0;
        self->data = 0;
    }
}
}   // namespace f4m_141bc47f0

// @f4 0x141bc48e0
namespace f4m_141bc48e0 {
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
void NiStreamLoadBinary<int>(NiStream& stream, int* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace f4m_141bc48e0

// @f4 0x141bc4910
namespace f4m_141bc4910 {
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
void NiStreamSaveBinary<int>(NiStream& stream, int* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace f4m_141bc4910

// @f4 0x141bc4940
namespace f4m_141bc4940 {
extern void* DAT_142e17dd8[];struct Object{void* vtable;void* field8;void* field10;unsigned count;void* data;void FUN_141b965e0();Object* FUN_141bc4940();};Object* Object::FUN_141bc4940(){FUN_141b965e0();vtable=DAT_142e17dd8;data=0;count=0;return this;}
}   // namespace f4m_141bc4940

// @f4 0x141bc4970
namespace f4m_141bc4970 {
extern "C" void* DAT_142e17dd8;
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void FUN_141b96670(void* self);

struct NiIntegersExtraData_141bc4970 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_141bc4970(NiIntegersExtraData_141bc4970* self)
{
    self->vtable = &DAT_142e17dd8;
    FUN_141b3d920(self->unk20);
    self->unk20 = nullptr;
    FUN_141b96670(self);
}
}   // namespace f4m_141bc4970

// @f4 0x141bc49b0
namespace f4m_141bc49b0 {
extern "C" void* DAT_142e17dd8;
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void FUN_141b96670(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct NiIntegersExtraData_141bc49b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" NiIntegersExtraData_141bc49b0* FUN_141bc49b0(NiIntegersExtraData_141bc49b0* self, uint32_t flags)
{
    self->vtable = &DAT_142e17dd8;
    FUN_141b3d920(self->unk20);
    self->unk20 = nullptr;
    FUN_141b96670(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141bc49b0

// @f4 0x141bc4a30
namespace f4m_141bc4a30 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a2a8;

class NiIntegersExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiIntegersExtraData::GetRTTI() const
{
    return &DAT_145c0a2a8;
}
}   // namespace f4m_141bc4a30

// @f4 0x141bc4a40
namespace f4m_141bc4a40 {
// src: RTTI
class NiCullingProcess
{
public:
    NiCullingProcess() {}
    virtual ~NiCullingProcess();

    void FUN_141bc4a40();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiCullingProcess::FUN_141bc4a40()
{
    this->NiCullingProcess::NiCullingProcess();
}
}   // namespace f4m_141bc4a40

// @f4 0x141bc4a60
namespace f4m_141bc4a60 {
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
    NiPlane();
};
class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
    NiFrustum(float,float,float,float,float,float,bool);
};
class NiFrustumPlanes {
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes, m_uiBasePlaneStates;
    unsigned int m_Pad[2];
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
};
class NiVisibleArray;
class NiCamera;
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
    NiFrustumPlanes kCustomCullPlanes;
    bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess, bCustomCullPlanes;
    NiCullingProcess(NiVisibleArray* pkVisibleSet);
};
// src: PC_PDB_2019 0x141bc4a60
NiCullingProcess::NiCullingProcess(NiVisibleArray* pkVisibleSet)
    : m_bUseVirtualAppend(false), m_pkVisibleSet(pkVisibleSet), m_pkCamera(0),
      m_kFrustum(0,0,0,0,0,0,false),
      m_bCameraRelatedUpdates(true), bUpdateAccumulateFlag(false), bIgnorePreprocess(false), bCustomCullPlanes(false)
{}
}   // namespace f4m_141bc4a60

// @f4 0x141bc4b60
namespace f4m_141bc4b60 {
class NiCullingProcess;

void FUN_141bc4b60(NiCullingProcess*)
{
}
}   // namespace f4m_141bc4b60

// @f4 0x141bc4b70
namespace f4m_141bc4b70 {
// A seven-word block copied into the owner before the sub-object is updated.
struct Block7 {
    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
    int a5;
    int a6;
};

// The payload reached through the owner's data pointer.
struct HolderBlock {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
    uint64_t q6;
    uint64_t q7;
    uint64_t q8;
    uint64_t q9;
    uint64_t q10;
    uint64_t q11;
    uint64_t q12;
    uint64_t q13;
    uint32_t transform;
};

// The sub-object following the copied block.
struct SubObject {
    uint32_t d0;
    uint32_t d1;
    uint32_t d2;
    uint32_t d3;
    uint32_t d4;
    uint32_t d5;
    uint32_t d6;
    uint32_t d7;
    uint32_t d8;
    uint32_t d9;
    uint32_t d10;
    uint32_t d11;
    uint32_t d12;
    uint32_t d13;
    uint32_t d14;
    uint32_t d15;
    uint32_t d16;
    uint32_t d17;
    uint32_t d18;
    uint32_t d19;
    uint32_t d20;
    uint32_t d21;
    uint32_t d22;
    uint32_t d23;
};

void FUN_141bab570(void* out, const Block7* block, const uint32_t* transform);

struct Owner {
    void* unk00;
    void* unk08;
    void* unk10;
    HolderBlock* holder;
    Block7 block;
    SubObject sub;
    uint32_t state;
};

// FUN_141bc4b70: copies the incoming block, updates the sub-object, then marks the owner ready.
void FUN_141bc4b70(Owner* owner, const Block7& in) {
    HolderBlock* holder = owner->holder;
    if (holder) {
        owner->block = in;
        FUN_141bab570(&owner->sub, &owner->block, &holder->transform);
        owner->state = 0x3f;
    }
}
}   // namespace f4m_141bc4b70

// @f4 0x141bc4be0
namespace f4m_141bc4be0 {
// src: PC_PDB_2019 0x141bc4be0
struct NiPlane { float v[4]; NiPlane(); };
struct NiFrustum {
    float l, r, t, b, n, f; bool o;
    NiFrustum(float l_, float r_, float t_, float b_, float n_, float f_, bool o_);
};
struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBaseActive;
    unsigned int pad[2];
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBaseActive(0x3f) {}
};
struct NiVisibleArray;
struct NiCamera;
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
    NiFrustumPlanes kCustomCullPlanes;
    bool m_bCameraRelatedUpdates;
    bool bUpdateAccumulateFlag;
    bool bIgnorePreprocess;
    bool bCustomCullPlanes;
protected:
    NiCullingProcess(NiVisibleArray* pkVisibleSet, bool bUseVirtualAppend);
};

NiCullingProcess::NiCullingProcess(NiVisibleArray* pkVisibleSet, bool bUseVirtualAppend)
    : m_bUseVirtualAppend(bUseVirtualAppend), m_pkVisibleSet(pkVisibleSet), m_pkCamera(0),
      m_kFrustum(0, 0, 0, 0, 0, 0, false),
      m_bCameraRelatedUpdates(true), bUpdateAccumulateFlag(false), bIgnorePreprocess(false), bCustomCullPlanes(false)
{
    m_pkVisibleSet = pkVisibleSet;
    m_pkCamera = 0;
}
}   // namespace f4m_141bc4be0

// @f4 0x141bc4e00
namespace f4m_141bc4e00 {
struct NiCullingProcess {
    uint8_t unknownPrefix[0x9c];
    int32_t field_9c;
    uint8_t unknownMiddle[0x7e];
    uint8_t field_11e;
};

struct NiAVObject {
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57(NiCullingProcess* cullingProcess);
    uint8_t unknownPrefix[0x100];
    uint64_t flags;
};

void FUN_141bc4ce0(NiCullingProcess* cullingProcess, NiAVObject* object);

void FUN_141bc4e00(NiCullingProcess* cullingProcess, NiAVObject* object)
{
    uint64_t flags = object->flags;
    const bool hasBit26 = ((flags >> 26) & 1) != 0;
    if (hasBit26 && cullingProcess->field_11e == 0) {
        const bool hasBit39 = ((flags >> 39) & 1) != 0;
        if (hasBit39) {
            return;
        }
    } else {
        const bool hasBit11 = ((flags >> 11) & 1) != 0;
        if (!hasBit11 && cullingProcess->field_9c != 0) {
            return FUN_141bc4ce0(cullingProcess, object);
        }
    }
    object->VirtualSlot57(cullingProcess);
}
}   // namespace f4m_141bc4e00

// @f4 0x141bc4e60
namespace f4m_141bc4e60 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Scene-graph culling pass.
class NiCullingProcess
{
public:
    virtual ~NiCullingProcess() {}

    NiCullingProcess* FUN_141bc4e60(uint32_t flags);
};

// Deleting destructor: destroys the process and frees it when asked to.
NiCullingProcess* NiCullingProcess::FUN_141bc4e60(uint32_t flags)
{
    this->NiCullingProcess::~NiCullingProcess();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141bc4e60

// @f4 0x141bc4eb0
namespace f4m_141bc4eb0 {
// NiPlane  // src: PDB 1.10.155
struct NiPlane
{
    float a[4];
};

// NiFrustumPlanes  // src: PDB 1.10.155
struct NiFrustumPlanes
{
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];
};

// NiFrustumPlanes::DisablePlane  // src: PDB 1.10.155
void FUN_141bc4eb0(NiFrustumPlanes* this_, int ePlane)
{
    this_->m_uiActivePlanes &= ~(1 << ePlane);
}
}   // namespace f4m_141bc4eb0

// @f4 0x141bc4ed0
namespace f4m_141bc4ed0 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt60To3F(uint32_t* fields) {
    fields[24] = 0x3f;
}
}   // namespace f4m_141bc4ed0

// @f4 0x141bc4ee0
namespace f4m_141bc4ee0 {
extern char DAT_145c0a2c0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141bc4ee0() const;
};

const void* BGSProcedureRangeExecState::FUN_141bc4ee0() const
{
    return &DAT_145c0a2c0;
}
}   // namespace f4m_141bc4ee0

// @f4 0x141bc4ef0
namespace f4m_141bc4ef0 {
struct Object_141bc4ef0
{
    bool FUN_141bc4ef0() const;

    uint8_t unk00[0x60];
    uint32_t value; // 0x60
};

// Whether the field is set.
bool Object_141bc4ef0::FUN_141bc4ef0() const
{
    return value ? true : false;
}
}   // namespace f4m_141bc4ef0

// @f4 0x141bc4f00
namespace f4m_141bc4f00 {
// The object only exposes one word to this function: a 32-bit flag word at offset 0x60.
// The 96 bytes before it are never touched and are not modelled.
struct FlagWordObject
{
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    uint64_t pad20;
    uint64_t pad28;
    uint64_t pad30;
    uint64_t pad38;
    uint64_t pad40;
    uint64_t pad48;
    uint64_t pad50;
    uint64_t pad58;
    uint32_t flags;
};

static_assert(offsetof(FlagWordObject, flags) == 0x60, "");

// FUN_141bc4f00  src: unknown
// Whether the bit at the given index of the object's flag word is set.
unsigned char FUN_141bc4f00(const FlagWordObject* obj, unsigned int index)
{
    unsigned int word = obj->flags;
    return (word & (1u << index)) != 0;
}
}   // namespace f4m_141bc4f00

// @f4 0x141bc4f10
namespace f4m_141bc4f10 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t FUN_141bc4f10() const;
};

// The 1-bit field at bit 26.
uint32_t Flags::FUN_141bc4f10() const
{
    return (bits >> 26) & 1;
}
}   // namespace f4m_141bc4f10

// @f4 0x141bc4f20
namespace f4m_141bc4f20 {
uint64_t FUN_141bc4f20(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x108) | 0x40000000000ULL);
        return 0x40000000000ULL;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x108) & 0xfffffbffffffffffULL);
    return 0xfffffbffffffffffULL;
}
}   // namespace f4m_141bc4f20

// @f4 0x141bc4f50
namespace f4m_141bc4f50 {
struct FlagSource_141bc4f50
{
    uint8_t unk00[0x11d];
    uint8_t enabled;   
};

struct FlagTarget_141bc4f50
{
    uint8_t unk00[0x108];
    uint64_t flags;    
};

void FUN_141bc4f50(FlagSource_141bc4f50* source, FlagTarget_141bc4f50* target, bool set)
{
    if (!source->enabled)
        return;

    if (set)
        target->flags |= 0x40000000000ULL;
    else
        target->flags &= 0xfffffbffffffffffULL;
}
}   // namespace f4m_141bc4f50
