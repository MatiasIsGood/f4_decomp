// src/f4staging/f4blk_141c20000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c2b1f0
namespace f4m_141c2b1f0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141c2b1f0(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_141c2b1f0

// @f4 0x141c2b210
namespace f4m_141c2b210 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141c2b210(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_141c2b210

// @f4 0x141c2b230
namespace f4m_141c2b230 {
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

// Reads one value from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<char>(NiStream& stream, char& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}
}   // namespace f4m_141c2b230

// @f4 0x141c2b260
namespace f4m_141c2b260 {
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
class NiBlendInterpolator;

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

// Reads one value from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<NiTFlags<uint8_t, NiBlendInterpolator>>(NiStream& stream, NiTFlags<uint8_t, NiBlendInterpolator>& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}
}   // namespace f4m_141c2b260

// @f4 0x141c2b290
namespace f4m_141c2b290 {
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

// Writes one value to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<char>(NiStream& stream, char& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}
}   // namespace f4m_141c2b290

// @f4 0x141c2b2c0
namespace f4m_141c2b2c0 {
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
class NiBlendInterpolator;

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

// Writes one value to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<NiTFlags<uint8_t, NiBlendInterpolator>>(NiStream& stream, NiTFlags<uint8_t, NiBlendInterpolator>& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}
}   // namespace f4m_141c2b2c0

// @f4 0x141c2b340
namespace f4m_141c2b340 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c2b340_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c2b340(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value161 == value101)) {
        if (!(value101 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value101)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1) = value101;
        if (!(value161 == 0)) {
            const uint32_t atomicValue441 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value161)->value));
            if (!(atomicValue441 != 0)) {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value161);
                reinterpret_cast<DispatchInterface141c2b340_35*>(value161)->Invoke();
            }
        }
    }
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value561;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value621;
    const uint8_t value681 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value681));
    const uint32_t value751 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value751;
    const uint32_t value811 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value811;
    return arg1;
}
}   // namespace f4m_141c2b340

// @f4 0x141c2b3c0
namespace f4m_141c2b3c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

struct RefCounted {
    virtual void slot0() = 0;
    virtual void release() = 0;
    volatile long refCount;
};

struct InterpArrayItem {
    RefCounted* m_spInterpolator;
    float m_fWeight;
    float m_fNormalizedWeight;
    char m_cPriority;
    uint8_t pad11[0x3];
    float m_fEaseSpinner;
    float m_fUpdateTime;
};

static inline void FreeBlock(void* p)
{
    unsigned char* buf = DAT_1438cc980;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(buf, &DAT_1438cce00);
    FUN_141b0f2e0(buf, p, 0);
}

void* FUN_141c2b3c0(InterpArrayItem* self, unsigned int flags)
{
    if ((flags & 2) != 0)
    {
        int index = ((int*)self)[-2];
        InterpArrayItem* item = self + index;
        void* mem = (char*)self - 8;
        while (--index >= 0)
        {
            item = item - 1;
            RefCounted* sp = (&item->m_spInterpolator)[0];
            if (sp != 0)
            {
                long n = _InterlockedDecrement(&sp->refCount);
                if (n == 0)
                    sp->release();
            }
        }
        if ((flags & 1) != 0)
            FreeBlock(mem);
        return mem;
    }
    RefCounted* sp = (&self->m_spInterpolator)[0];
    if (sp != 0)
    {
        long n = _InterlockedDecrement(&sp->refCount);
        if (n == 0)
            sp->release();
    }
    if ((flags & 1) != 0)
        FreeBlock(self);
    return self;
}
}   // namespace f4m_141c2b3c0

// @f4 0x141c2b4d0
namespace f4m_141c2b4d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c2a070(void*, int);

void* FUN_141c2b4d0(void* apArg1, int apArg2)
{
    FUN_141c2a070(apArg1, apArg2);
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
}   // namespace f4m_141c2b4d0

// @f4 0x141c2b590
namespace f4m_141c2b590 {
struct NiRTTI;
extern const NiRTTI DAT_145c0aa08;

class NiBlendInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendInterpolator::GetRTTI() const
{
    return &DAT_145c0aa08;
}
}   // namespace f4m_141c2b590

// @f4 0x141c2b5a0
namespace f4m_141c2b5a0 {
float FUN_141c2b5a0()
{
    return -3.402823466e+38f;
}
}   // namespace f4m_141c2b5a0

// @f4 0x141c2b5b0
namespace f4m_141c2b5b0 {
float FUN_141c2b5b0()
{
    return 3.402823466e+38f;
}
}   // namespace f4m_141c2b5b0

// @f4 0x141c2b5c0
namespace f4m_141c2b5c0 {
void FUN_141c29a90();

void FUN_141c2b5c0(void)
{
    FUN_141c29a90();
    return;
}
}   // namespace f4m_141c2b5c0

// @f4 0x141c2b5d0
namespace f4m_141c2b5d0 {
void FUN_141c29d10();

void FUN_141c2b5d0(void)
{
    FUN_141c29d10();
    return;
}
}   // namespace f4m_141c2b5d0

// @f4 0x141c2b5e0
namespace f4m_141c2b5e0 {
void FUN_141c29d20();

void FUN_141c2b5e0(void)
{
    FUN_141c29d20();
    return;
}
}   // namespace f4m_141c2b5e0

// @f4 0x141c2b5f0
namespace f4m_141c2b5f0 {
void FUN_141c29da0();

void FUN_141c2b5f0(void)
{
    FUN_141c29da0();
    return;
}
}   // namespace f4m_141c2b5f0

// @f4 0x141c2b600
namespace f4m_141c2b600 {
void FUN_141c29f70();

void FUN_141c2b600(void)
{
    FUN_141c29f70();
    return;
}
}   // namespace f4m_141c2b600

// @f4 0x141c2b7a0
namespace f4m_141c2b7a0 {
struct Object
{
    uint8_t unknown000[0x48];
    uint32_t unknown048;
};

void FUN_141c298c0(Object* object, Object* source);

void FUN_141c2b7a0(Object* object, Object* source)
{
    FUN_141c298c0(object, source);
    source->unknown048 = object->unknown048;
}
}   // namespace f4m_141c2b7a0

// @f4 0x141c2b7d0
namespace f4m_141c2b7d0 {
// The constructor of BSBlendTreadTransfInterpolator: builds the base part, sets its own vtable and clears the 32-bit value at +0x48.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c2aaa0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_141c2b7d0 {
public:
    Base_141c2b7d0() { FUN_141c2aaa0(); }
    virtual ~Base_141c2b7d0();

    void FUN_141c2aaa0();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// src: RTTI
class BSBlendTreadTransfInterpolator : public Base_141c2b7d0 {
public:
    BSBlendTreadTransfInterpolator();
    virtual ~BSBlendTreadTransfInterpolator();

    uint32_t value;  // 48
};

BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator() : value(0)
{
}
}   // namespace f4m_141c2b7d0

// @f4 0x141c2b800
namespace f4m_141c2b800 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142e1f0e8;
extern "C" void FUN_141c2a070(Obj*);
void FUN_141c2b800(Obj* self) { self->m_value = &DAT_142e1f0e8; FUN_141c2a070(self); }
}   // namespace f4m_141c2b800

// @f4 0x141c2b820
namespace f4m_141c2b820 {
class NiObjectNET;
struct NiQuatTransform;

// src: RTTI (.?AVBSBlendTreadTransfInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct BSBlendTreadTransfInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool FUN_141c2b8c0(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // StoreSingleValue
void FUN_141c2a4c0(BSBlendTreadTransfInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool FUN_141c2ba20(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 40, overridden by BSBlendTreadTransfInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = FUN_141c2b8c0(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        FUN_141c2a4c0(interpolator);
        result = FUN_141c2ba20(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c2b820

// @f4 0x141c2b8a0
namespace f4m_141c2b8a0 {
// FUN_141c2b8a0: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c2b8a0 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();  // 198
};

struct Object_141c2b8a0 {
    uint64_t unk00;  // 00

    void FUN_141c2b8a0(Inner_141c2b8a0* a_object);
};

void Object_141c2b8a0::FUN_141c2b8a0(Inner_141c2b8a0* a_object)
{
    a_object->Unk33();
}
}   // namespace f4m_141c2b8a0

// @f4 0x141c2bbe0
namespace f4m_141c2bbe0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2b610();

void FUN_141c2bbe0(void)
{
    FUN_141c2b610();
    return;
}
}   // namespace f4m_141c2bbe0

// @f4 0x141c2bbf0
namespace f4m_141c2bbf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141c2a070(void* object);

// src: RTTI (BSBlendTreadTransfInterpolator, vtable slot 0 is its scalar deleting destructor)
class BSBlendTreadTransfInterpolator
{
public:
	virtual ~BSBlendTreadTransfInterpolator() { FUN_141c2a070(this); }

	void* FUN_141c2bbf0(unsigned int flags);
};

void* BSBlendTreadTransfInterpolator::FUN_141c2bbf0(unsigned int flags)
{
	this->BSBlendTreadTransfInterpolator::~BSBlendTreadTransfInterpolator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141c2bbf0

// @f4 0x141c2bc50
namespace f4m_141c2bc50 {
struct NiRTTI;
extern const NiRTTI DAT_145c0aa20;

class BSBlendTreadTransfInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBlendTreadTransfInterpolator::GetRTTI() const
{
    return &DAT_145c0aa20;
}
}   // namespace f4m_141c2bc50

// @f4 0x141c2bc60
namespace f4m_141c2bc60 {
struct Self141c2bc60 {
    void* f000; void* f008; void* f010; void* f018; void* f020;
    float value;
};

// src: reasoned - float accessor at offset 0x28
float FUN_141c2bc60(Self141c2bc60* self)
{
    return self->value;
}
}   // namespace f4m_141c2bc60

// @f4 0x141c2bc70
namespace f4m_141c2bc70 {
void FUN_141c2bd50();

void FUN_141c2bc70(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c2bc70

// @f4 0x141c2bc80
namespace f4m_141c2bc80 {
void FUN_141c2bd80();

void FUN_141c2bc80(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c2bc80

// @f4 0x141c2bc90
namespace f4m_141c2bc90 {
void FUN_141c2bd70();

void FUN_141c2bc90(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c2bc90

// @f4 0x141c2bca0
namespace f4m_141c2bca0 {
void FUN_141c2bd60();

void FUN_141c2bca0(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c2bca0

// @f4 0x141c2bcb0
namespace f4m_141c2bcb0 {
void FUN_141c2bd40();

void FUN_141c2bcb0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c2bcb0

// @f4 0x141c2bcc0
namespace f4m_141c2bcc0 {
void FUN_141b949a0();

void FUN_141c2bcc0(void)
{
    FUN_141b949a0();
    return;
}
}   // namespace f4m_141c2bcc0

// @f4 0x141c2bcd0
namespace f4m_141c2bcd0 {
void FUN_141b94a40();

void FUN_141c2bcd0(void)
{
    FUN_141b94a40();
    return;
}
}   // namespace f4m_141c2bcd0

// @f4 0x141c2bce0
namespace f4m_141c2bce0 {
void FUN_141b94a50();

void FUN_141c2bce0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c2bce0

// @f4 0x141c2bcf0
namespace f4m_141c2bcf0 {
void FUN_141b94a60();

void FUN_141c2bcf0(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141c2bcf0

// @f4 0x141c2bd00
namespace f4m_141c2bd00 {
void FUN_141b94a80();

void FUN_141c2bd00(void)
{
    FUN_141b94a80();
    return;
}
}   // namespace f4m_141c2bd00

// @f4 0x141c2bd10
namespace f4m_141c2bd10 {
void FUN_141b94a90();

void FUN_141c2bd10(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141c2bd10

// @f4 0x141c2bd20
namespace f4m_141c2bd20 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long DAT_145c08e70;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void FUN_141c2bd20(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&DAT_145c08e70); }
}   // namespace f4m_141c2bd20

// @f4 0x141c2bd40
namespace f4m_141c2bd40 {
class NiBlendInterpolator;

bool FUN_141c2bd40(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bd40

// @f4 0x141c2bd50
namespace f4m_141c2bd50 {
class NiBlendInterpolator;

bool FUN_141c2bd50(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bd50

// @f4 0x141c2bd60
namespace f4m_141c2bd60 {
class NiBlendInterpolator;

bool FUN_141c2bd60(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bd60

// @f4 0x141c2bd70
namespace f4m_141c2bd70 {
class NiBlendInterpolator;

bool FUN_141c2bd70(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bd70

// @f4 0x141c2bd80
namespace f4m_141c2bd80 {
class NiBlendInterpolator;

bool FUN_141c2bd80(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bd80

// @f4 0x141c2bd90
namespace f4m_141c2bd90 {
class NiBlendInterpolator;

bool FUN_141c2bd90(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bd90

// @f4 0x141c2bda0
namespace f4m_141c2bda0 {
class NiFloatInterpolator;

bool FUN_141c2bda0(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bda0

// @f4 0x141c2bdb0
namespace f4m_141c2bdb0 {
class NiColorInterpolator;

bool FUN_141c2bdb0(const NiColorInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bdb0

// @f4 0x141c2bdc0
namespace f4m_141c2bdc0 {
class NiFloatInterpolator;

bool FUN_141c2bdc0(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bdc0

// @f4 0x141c2bdd0
namespace f4m_141c2bdd0 {
class NiFloatInterpolator;

bool FUN_141c2bdd0(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bdd0

// @f4 0x141c2bde0
namespace f4m_141c2bde0 {
class NiFloatInterpolator;

bool FUN_141c2bde0(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bde0

// @f4 0x141c2bdf0
namespace f4m_141c2bdf0 {
class NiFloatInterpolator;

bool FUN_141c2bdf0(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bdf0

// @f4 0x141c2be00
namespace f4m_141c2be00 {
class NiPathInterpolator;

void FUN_141c2be00(NiPathInterpolator*)
{
}
}   // namespace f4m_141c2be00

// @f4 0x141c2be70
namespace f4m_141c2be70 {
class NiInterpolator;

void FUN_141c2be70(NiInterpolator*)
{
}
}   // namespace f4m_141c2be70

// @f4 0x141c2be80
namespace f4m_141c2be80 {
// The interpolator for a sequence: a clone of this one, with the clone's virtual at +0x1C0 run on it.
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
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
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
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    NiObject* FUN_141b94b00();   // a clone of this object

    uint32_t refCount;   // 008
};

// src: RTTI (NiInterpolator); slots after NiObject's by their vtable offset
class NiInterpolator : public NiObject
{
public:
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
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual NiInterpolator* FUN_141c2be80(float start, float end);
    virtual void unknown1B8();
    virtual void unknown1C0();
};

NiInterpolator* NiInterpolator::FUN_141c2be80(float start, float end)
{
    NiInterpolator* clone = static_cast<NiInterpolator*>(FUN_141b94b00());
    clone->unknown1C0();
    return clone;
}
}   // namespace f4m_141c2be80

// @f4 0x141c2beb0
namespace f4m_141c2beb0 {
class NiFloatInterpolator;

bool FUN_141c2beb0(const NiFloatInterpolator*)
{
    return true;
}
}   // namespace f4m_141c2beb0

// @f4 0x141c2bec0
namespace f4m_141c2bec0 {
class NiFloatInterpolator;

bool FUN_141c2bec0(const NiFloatInterpolator*)
{
    return true;
}
}   // namespace f4m_141c2bec0

// @f4 0x141c2bed0
namespace f4m_141c2bed0 {
class NiFloatInterpolator;

bool FUN_141c2bed0(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace f4m_141c2bed0

// @f4 0x141c2bee0
namespace f4m_141c2bee0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int uiValue;
};
extern void* DAT_142e1f318[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141c2bee0(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e1f318;
	apThis->uiValue = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_141c2bee0

// @f4 0x141c2bf10
namespace f4m_141c2bf10 {
// FUN_141c2bf10: NiInterpolator, virtual function slot 0 (deleting destructor): the
// NiRefObject teardown (drops the global object count), then returns the object to the
// small-block pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;
extern long DAT_145c08e70;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class NiRefObject
{
public:
    virtual ~NiRefObject() {}

    NiRefObject* FUN_141c2bf10(unsigned int a_flags);
};

NiRefObject* NiRefObject::FUN_141c2bf10(unsigned int a_flags)
{
    this->NiRefObject::~NiRefObject();
    _InterlockedDecrement(&DAT_145c08e70);
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141c2bf10

// @f4 0x141c2bf70
namespace f4m_141c2bf70 {
struct NiRTTI;
extern const NiRTTI DAT_145c0aa38;

class NiInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiInterpolator::GetRTTI() const
{
    return &DAT_145c0aa38;
}
}   // namespace f4m_141c2bf70

// @f4 0x141c2bf80
namespace f4m_141c2bf80 {
int FUN_141c2bf80()
{
    return 0;
}
}   // namespace f4m_141c2bf80

// @f4 0x141c2bf90
namespace f4m_141c2bf90 {
// The object reached through the owner has a vtable; its sixth virtual method
// accumulates a value derived from the two arguments and returns the delta.
struct AccumTarget {
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual uint64_t accum(uint64_t value, uint32_t kind) = 0;

    uint64_t total;
};

void FUN_141c2bf90(uint64_t value, void* owner)
{
    AccumTarget* target = *(AccumTarget**)((char*)owner + 0x398);
    uint64_t delta = target->accum(value, 4);
    target->total += delta;
}
}   // namespace f4m_141c2bf90

// @f4 0x141c2bfd0
namespace f4m_141c2bfd0 {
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

void FUN_141c2bfd0(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c2bfd0
