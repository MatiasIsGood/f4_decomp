// src/f4staging/f4blk_141ba0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141ba8080
namespace f4m_141ba8080 {
class Stream
{
public:
    virtual void Close();
    virtual void Flush();
    virtual bool Seek(size_t offset);
    virtual size_t Size() const;
    virtual size_t Read(void* destination, size_t byteCount);
    virtual size_t Write(const void* source, size_t byteCount);

    size_t position;
};

void FUN_141ba8080(Stream* stream, const wchar_t* text, uint32_t length)
{
    stream->position += stream->Write(text, size_t(length) * sizeof(wchar_t));
}
}   // namespace f4m_141ba8080

// @f4 0x141ba80a0
namespace f4m_141ba80a0 {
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

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<int>(NiBinaryStream& stream, int* values, uint32_t count)
{
    uint32_t elementSize = sizeof(int);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141ba80a0

// @f4 0x141ba80d0
namespace f4m_141ba80d0 {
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

// src: RTTI (class key)
class NiSwitchNode;

// Bit flags stored in a T, owned by class Owner.  src: modding community (Buffout 4 PDB)
template <class T, class Owner>
class NiTFlags {
public:
    T flags;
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
void NiBinaryStreamSave<NiTFlags<uint16_t, NiSwitchNode>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiSwitchNode>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiSwitchNode>);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141ba80d0

// @f4 0x141ba80f0
namespace f4m_141ba80f0 {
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

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141ba80f0(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::FUN_141ba80f0(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_141ba80f0

// @f4 0x141ba8120
namespace f4m_141ba8120 {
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

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141ba8120(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141ba8120(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141ba8120

// @f4 0x141ba8150
namespace f4m_141ba8150 {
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

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_141ba8150(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::FUN_141ba8150(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_141ba8150

// @f4 0x141ba8180
namespace f4m_141ba8180 {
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

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_141ba8180(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141ba8180(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141ba8180

// @f4 0x141ba81c0
namespace f4m_141ba81c0 {
uint64_t FUN_141b3d920(uint64_t);
uint64_t FUN_141b989c0(uint64_t);

extern unsigned char DAT_142c57b98[];

uint64_t FUN_141ba81c0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x150) = reinterpret_cast<uintptr_t>(DAT_142c57b98);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x158);
    FUN_141b3d920(value2);
    return FUN_141b989c0(arg1);
}
}   // namespace f4m_141ba81c0

// @f4 0x141ba81f0
namespace f4m_141ba81f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x150];
    void* m150; // +0x150
    void* m158; // +0x158
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c57b98[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*, int);
void* FUN_141b989c0(void*);

void* FUN_141ba81f0(Object* apArg1, int apArg2)
{
    apArg1->m150 = DAT_142c57b98;
    FUN_141b3d920(apArg1->m158, apArg2);
    FUN_141b989c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141ba81f0

// @f4 0x141ba82a0
namespace f4m_141ba82a0 {
struct NiRTTI;
extern const NiRTTI DAT_145c09000;

class NiSwitchNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSwitchNode::GetRTTI() const
{
    return &DAT_145c09000;
}
}   // namespace f4m_141ba82a0

// @f4 0x141ba82b0
namespace f4m_141ba82b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int FUN_141ba82b0(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_141ba82b0

// @f4 0x141ba82c0
namespace f4m_141ba82c0 {
// An object with packed flags at +0x140.  src: reasoned name
struct Flags {
    char unknown000[0x140];
    uint16_t bits;

    uint32_t FUN_141ba82c0() const;
};

// The 1-bit field at bit 1.
uint32_t Flags::FUN_141ba82c0() const
{
    return (bits >> 1) & 1;
}
}   // namespace f4m_141ba82c0

// @f4 0x141ba82d0
namespace f4m_141ba82d0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt140By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[160]) & 0x1;
}
}   // namespace f4m_141ba82d0

// @f4 0x141ba82e0
namespace f4m_141ba82e0 {
class NiSwitchNode;

NiSwitchNode* FUN_141ba82e0(NiSwitchNode* self)
{
    return self;
}
}   // namespace f4m_141ba82e0

// @f4 0x141ba82f0
namespace f4m_141ba82f0 {
// src: PC_PDB_2019 0x141ba82f0
template <class T>
class NiTMallocInterface {
};

// src: PC_PDB_2019 0x141ba82f0
template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    T RemoveAt(unsigned int uiIndex);

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T, class TAlloc>
T NiTArray<T, TAlloc>::RemoveAt(unsigned int uiIndex)
{
    if (uiIndex >= m_usSize)
        return T(0);

    T element = m_pBase[uiIndex];
    m_pBase[uiIndex] = T(0);

    if (element != T(0))
        m_usESize--;

    if (uiIndex == (unsigned int)(unsigned short)(m_usSize - 1))
        m_usSize--;

    return element;
}

template unsigned int NiTArray<unsigned int, NiTMallocInterface<unsigned int> >::RemoveAt(unsigned int uiIndex);
}   // namespace f4m_141ba82f0

// @f4 0x141ba8340
namespace f4m_141ba8340 {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateWordBitsAt0(uint16_t* fields, bool enabled, uint16_t mask) {
    if (enabled) {
        fields[0] |= mask;
    } else {
        fields[0] &= ~mask;
    }
}
}   // namespace f4m_141ba8340

// @f4 0x141ba8360
namespace f4m_141ba8360 {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateWordBitsAt140(uint16_t* fields, bool enabled, uint16_t mask) {
    if (enabled) {
        fields[160] |= mask;
    } else {
        fields[160] &= ~mask;
    }
}
}   // namespace f4m_141ba8360

// @f4 0x141ba8380
namespace f4m_141ba8380 {
// An object with 16-bit flags at +0x140.  src: reasoned name
struct Flags {
    char unknown000[0x140];
    uint16_t bits;

    void FUN_141ba8380(bool on);
};

// Turns flag 0x2 on or off.
void Flags::FUN_141ba8380(bool on)
{
    if (on)
        bits |= 0x2;
    else
        bits &= ~0x2;
}
}   // namespace f4m_141ba8380

// @f4 0x141ba83a0
namespace f4m_141ba83a0 {
// An object with 16-bit flags at +0x140.  src: reasoned name
struct Flags {
    char unknown000[0x140];
    uint16_t bits;

    void FUN_141ba83a0(bool on);
};

// Turns flag 0x1 on or off.
void Flags::FUN_141ba83a0(bool on)
{
    if (on)
        bits |= 0x1;
    else
        bits &= ~0x1;
}
}   // namespace f4m_141ba83a0

// @f4 0x141ba84d0
namespace f4m_141ba84d0 {
extern "C" void FUN_141bb57d0(void* self, void* other);

struct Object_141ba84d0 {
    uint8_t unk00[0x170];
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
};

extern "C" void FUN_141ba84d0(Object_141ba84d0* self, Object_141ba84d0* other)
{
    FUN_141bb57d0(self, other);
    other->unk170 = self->unk170;
    other->unk174 = self->unk174;
    other->unk178 = self->unk178;
}
}   // namespace f4m_141ba84d0

// @f4 0x141ba8520
namespace f4m_141ba8520 {
// The scene-side accumulator stored in the lighting context at +0x398.  src: RTTI (vtable, count at +0x08)
struct LightCollector
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual uint64_t Add(const void* value, uint32_t byteSize) = 0;

    uint64_t count;                                  // +0x08
};

// The point-light object; only the three trailing parameters are needed here.  src: RTTI
struct NiPointLight
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint32_t field170;
    uint32_t field174;
    uint32_t field178;
};

// The lighting context passed by the caller.  src: reasoned name (member at +0x398)
struct LightingContext
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    LightCollector* collector;                       // +0x398
};

extern "C" void FUN_141bb58b0(NiPointLight* light, LightingContext* context);

// Appends the point light's parameters to the scene accumulator.  src: reasoned name (NiPointLight vtable slot 27)
void NiPointLight_AppendParameters(NiPointLight* self, LightingContext* context)
{
    FUN_141bb58b0(self, context);
    {
        LightCollector* collector = context->collector;
        collector->count += collector->Add(&self->field170, 4);
    }
    {
        LightCollector* collector = context->collector;
        collector->count += collector->Add(&self->field174, 4);
    }
    {
        LightCollector* collector = context->collector;
        collector->count += collector->Add(&self->field178, 4);
    }
}
}   // namespace f4m_141ba8520

// @f4 0x141ba85c0
namespace f4m_141ba85c0 {
void FUN_141bb5930();

void FUN_141ba85c0(void)
{
    FUN_141bb5930();
    return;
}
}   // namespace f4m_141ba85c0

// @f4 0x141ba85d0
namespace f4m_141ba85d0 {
void FUN_141bb5940();

void FUN_141ba85d0(void)
{
    FUN_141bb5940();
    return;
}
}   // namespace f4m_141ba85d0

// @f4 0x141ba85e0
namespace f4m_141ba85e0 {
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

// src: RTTI (.?AVNiPointLight@@); the fields this function streams
struct NiPointLightStreamView {
    void* vtable;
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
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    uint32_t value170;  // 170
    uint32_t value174;  // 174
    uint32_t value178;  // 178
};

void FUN_141bb5950(NiPointLightStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPointLight) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void SaveBinary(NiPointLightStreamView* object, PairStream& stream)
{
    FUN_141bb5950(object, stream);
    PairSaveBinary(stream, object->value170);
    PairSaveBinary(stream, object->value174);
    PairSaveBinary(stream, object->value178);
}
}   // namespace f4m_141ba85e0

// @f4 0x141ba86f0
namespace f4m_141ba86f0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size, uint32_t alignment) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, alignment, true);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class NiLight_FUN_141bb5ae0 {
public:
    NiLight_FUN_141bb5ae0() throw();
    virtual void Unk00();
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
};

class NiPointLight : public NiLight_FUN_141bb5ae0 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size, 0x10); }
    static void operator delete(void*) {}
    NiPointLight() : unk170(0), unk174(1.0f), unk178(2.0f) {}
    virtual ~NiPointLight() {}
    float unk170;
    float unk174;
    float unk178;
    uint32_t unk17c;
    void* unk180;
    void* unk188;
};

NiPointLight* FUN_141ba86f0()
{
    ContextSave context(0x3b);
    NiPointLight* result = new NiPointLight();
    context.Restore();
    return result;
}
}   // namespace f4m_141ba86f0

// @f4 0x141ba87c0
namespace f4m_141ba87c0 {
struct Object
{
	void** pVtable;
	char pad08[0x168];
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
};
extern void* DAT_142e15878[];
void FUN_141bb5ae0(Object* apThis);

Object* FUN_141ba87c0(Object* apThis)
{
	FUN_141bb5ae0(apThis);
	apThis->pVtable = DAT_142e15878;
	apThis->u170 = 0;
	apThis->u174 = 0x3f800000;
	apThis->u178 = 0x40000000;
	return apThis;
}
}   // namespace f4m_141ba87c0

// @f4 0x141ba8830
namespace f4m_141ba8830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bb5c10(void*, int);

void* FUN_141ba8830(void* apArg1, int apArg2)
{
    FUN_141bb5c10(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141ba8830

// @f4 0x141ba8890
namespace f4m_141ba8890 {
struct NiRTTI;
extern const NiRTTI DAT_145c09018;

class NiPointLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPointLight::GetRTTI() const
{
    return &DAT_145c09018;
}
}   // namespace f4m_141ba8890

// @f4 0x141ba88a0
namespace f4m_141ba88a0 {
// src: PC_PDB_2019
extern const float DAT_143848bf4;

// src: reasoned name, number of samples in one full turn.
enum { SinTableSize = 512 };
extern float DAT_145c09030[SinTableSize];
extern float DAT_145c09830[SinTableSize];

// src: PC_PDB_2019 0x141ba88a0
void CreateSinTable()
{
    const float angleStep = DAT_143848bf4 / SinTableSize;
    float angle = 0.0f;

    for (unsigned int sample = 0; sample < SinTableSize; ++sample)
    {
        DAT_145c09030[sample] = sinf(angle);
        DAT_145c09830[sample] = cosf(angle);
        angle += angleStep;
    }
}
}   // namespace f4m_141ba88a0

// @f4 0x141ba8a70
namespace f4m_141ba8a70 {
struct Type_141ba8a70 { float x,y,z,w; Type_141ba8a70(float a,float b,float c,float d); }; Type_141ba8a70::Type_141ba8a70(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}
}   // namespace f4m_141ba8a70

// @f4 0x141ba8aa0
namespace f4m_141ba8aa0 {
class NiQuaternion
{
public:
    NiQuaternion(float fAngle, const NiPoint3& axis);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 0x141ba8aa0
NiQuaternion::NiQuaternion(float fAngle, const NiPoint3& axis)
{
    float halfAngle = fAngle * 0.5f;
    float s = sinf(halfAngle);
    m_fW = cosf(halfAngle);
    m_fX = s * axis.x;
    m_fY = s * axis.y;
    m_fZ = s * axis.z;
}
}   // namespace f4m_141ba8aa0

// @f4 0x141ba8b20
namespace f4m_141ba8b20 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4 FUN_141ba8b20(const Vector4& right) const;
};

Vector4 Vector4::FUN_141ba8b20(const Vector4& right) const
{
    Vector4 sum = {
        right.x + x,
        right.y + y,
        right.z + z,
        right.w + w
    };
    return sum;
}
}   // namespace f4m_141ba8b20

// @f4 0x141ba8b70
namespace f4m_141ba8b70 {
struct Float4_141ba8b70 { float x, y, z, w; Float4_141ba8b70(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} Float4_141ba8b70 operator-(const Float4_141ba8b70& o) const; };
Float4_141ba8b70 Float4_141ba8b70::operator-(const Float4_141ba8b70& o) const { return Float4_141ba8b70(x - o.x, y - o.y, z - o.z, w - o.w); }
}   // namespace f4m_141ba8b70

// @f4 0x141ba8bc0
namespace f4m_141ba8bc0 {
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}

    NiQuaternion FUN_141ba8bc0() const;

    float w;  // 00
    float x;  // 04
    float y;  // 08
    float z;  // 0C
};

// Returns the quaternion with every component negated.
NiQuaternion NiQuaternion::FUN_141ba8bc0() const
{
    return NiQuaternion(-w, -x, -y, -z);
}
}   // namespace f4m_141ba8bc0

// @f4 0x141ba8dd0
namespace f4m_141ba8dd0 {
struct Quaternion_141ba8dd0 {
    float w;                      
    float x;                      
    float y;                      
    float z;                      
};

struct Axis_141ba8dd0 {
    float x;                      
    float y;                      
    float z;                      
};

void FUN_141ba8dd0(Quaternion_141ba8dd0* out, float angle, const Axis_141ba8dd0* axis)
{
    float half = angle * 0.5f;
    float sinHalf = sinf(half);
    float cosHalf = cosf(half);
    out->w = cosHalf;
    out->x = sinHalf * axis->x;
    out->y = sinHalf * axis->y;
    out->z = sinHalf * axis->z;
}
}   // namespace f4m_141ba8dd0

// @f4 0x141ba8e50
namespace f4m_141ba8e50 {
struct Quaternion { float w,x,y,z; };
// Preserves the scalar component and negates the vector part.
Quaternion FUN_141ba8e50(const Quaternion& value) {
 Quaternion result; result.w=value.w; result.x=-value.x; result.y=-value.y; result.z=-value.z; return result;
}
}   // namespace f4m_141ba8e50
