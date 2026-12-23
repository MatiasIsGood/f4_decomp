// src/f4staging/f4blk_141db0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141dba100
namespace f4m_141dba100 {
class DispatchInterface141dba100_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141dba100_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141dba100_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141dba100_82 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141dba100_a0 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141dba100_be {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141dba100_dc {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141dba100_fa {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141dba100_118 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141dba100_136 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141dba100(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141dba100_28*>(value1)->Invoke(arg2, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141dba100_46*>(value5)->Invoke(arg2 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141dba100_64*>(value9)->Invoke(arg2 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141dba100_82*>(value13)->Invoke(arg2 + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141dba100_a0*>(value17)->Invoke(arg2 + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value17 + 0x8) = (*reinterpret_cast<const uint64_t*>(value17 + 0x8) + callResult5);
    const uint64_t value21 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141dba100_be*>(value21)->Invoke(arg2 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value21 + 0x8) = (*reinterpret_cast<const uint64_t*>(value21 + 0x8) + callResult6);
    const uint64_t value25 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141dba100_dc*>(value25)->Invoke(arg2 + 0x1c, 4);
    *reinterpret_cast<uint64_t*>(value25 + 0x8) = (*reinterpret_cast<const uint64_t*>(value25 + 0x8) + callResult7);
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface141dba100_fa*>(value29)->Invoke(arg2 + 0x20, 4);
    *reinterpret_cast<uint64_t*>(value29 + 0x8) = (*reinterpret_cast<const uint64_t*>(value29 + 0x8) + callResult8);
    const uint64_t value33 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult9 = reinterpret_cast<DispatchInterface141dba100_118*>(value33)->Invoke(arg2 + 0x24, 4);
    *reinterpret_cast<uint64_t*>(value33 + 0x8) = (*reinterpret_cast<const uint64_t*>(value33 + 0x8) + callResult9);
    const uint64_t value37 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult10 = reinterpret_cast<DispatchInterface141dba100_136*>(value37)->Invoke(arg2 + 0x28, 4);
    *reinterpret_cast<uint64_t*>(value37 + 0x8) = (*reinterpret_cast<const uint64_t*>(value37 + 0x8) + callResult10);
    return callResult10;
}
}   // namespace f4m_141dba100

// @f4 0x141dba260
namespace f4m_141dba260 {
// src: PC_PDB_2019 0x141dba260
// void bhkStream::LoadBinary(NiStream& arStream, hkQsTransformf& arTransf) (BSHavok/bhkStream.cpp): reads a
// translation, a rotation quaternion and a scale (three, four and three floats) from the stream.

// src: RTTI (NiBinaryStream); virtual function names from Gamebryo
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 aiOffset);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void* apInfo);
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);

    unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    unsigned __int64 uiAbsoluteCurrentPos;   // 08
};

// src: PC_PDB_2019 (NiStream, reduced)
class NiStream {
public:
    char pad000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
};

// src: Gamebryo (NiStreamLoadBinary)
inline void NiStreamLoadBinary(NiStream& arStream, float& afValue)
{
    arStream.m_pkIstr->Read(&afValue, sizeof(float));
}

namespace bhkStream {
    void LoadBinary(NiStream& arStream, hkQsTransformf& arTransf);
}

void bhkStream::LoadBinary(NiStream& arStream, hkQsTransformf& arTransf)
{
    float x, y, z, w;
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    arTransf.m_translation.set(x, y, z, 0.0f);
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    NiStreamLoadBinary(arStream, w);
    arTransf.m_rotation.m_vec.set(x, y, z, w);
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    arTransf.m_scale.set(x, y, z, 0.0f);
}
}   // namespace f4m_141dba260

// @f4 0x141dbac00
namespace f4m_141dbac00 {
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

// class key unknown (no RTTI)
class hkVector4f {
public:
    uint8_t bytes[0x10];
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

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<hkVector4f>(NiBinaryStream& stream, hkVector4f* values, uint32_t count)
{
    uint32_t elementSize = sizeof(hkVector4f);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141dbac00

// @f4 0x141dbac20
namespace f4m_141dbac20 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void FUN_141dbac20(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 16);
    vo->total += value;
}
}   // namespace f4m_141dbac20

// @f4 0x141dbac50
namespace f4m_141dbac50 {
class DispatchInterface141dbac50_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14174c640();
uint64_t FUN_1414ff3b0(uint64_t);
typedef uint64_t (*HelperCallback141dbac50_4e)(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_145b02b90;

void FUN_141dbac50(uint64_t arg1)
{
    const uint64_t value1 = DAT_145b02b90;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141dbac50_1c*>(value1)->Invoke();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = FUN_14174c640();
    const uint64_t callResult3 = FUN_1414ff3b0(callResult2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x48);
    reinterpret_cast<HelperCallback141dbac50_4e>(value7)(arg1, callResult3, callResult1);
    return;
}
}   // namespace f4m_141dbac50

// @f4 0x141dbacf0
namespace f4m_141dbacf0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (anonymous-namespace vtable name); event sink that sets up Havok memory for new threads.
struct HavokThreadMemorySink;

// The sink singleton and its static storage.
extern HavokThreadMemorySink* DAT_1465442f0;
extern char DAT_146544300[];

// Havok base system start-up (runs in its own memory context).
void FUN_141d6fe50() throw();
// HavokThreadMemorySink constructor (also records itself as the singleton); returns the object.
HavokThreadMemorySink* FUN_141dbb7c0(void* where) throw();

// src: reasoned name; starts the Havok base system, then creates the thread memory sink once.
void InitializeHavokSystem()
{
    MemoryContextScope scope(0x32);
    FUN_141d6fe50();
    if (!DAT_1465442f0)
        DAT_1465442f0 = FUN_141dbb7c0(DAT_146544300);
}
}   // namespace f4m_141dbacf0

// @f4 0x141dbad60
namespace f4m_141dbad60 {
struct Instance_141dbad60 {
    virtual void Destroy(uint32_t flags);
};

extern Instance_141dbad60* DAT_1465442f0;  // the current instance

void FUN_141d70240();

// Destroys the current instance DAT_1465442f0 (its first virtual function, flags 0) and clears it, then runs
// FUN_141d70240.
void FUN_141dbad60()
{
    if (DAT_1465442f0) {
        DAT_1465442f0->Destroy(0);
        DAT_1465442f0 = 0;
    }
    FUN_141d70240();
}
}   // namespace f4m_141dbad60
