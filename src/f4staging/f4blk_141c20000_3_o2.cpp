// src/f4staging/f4blk_141c20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <float.h>

// @f4 0x141c232d0
namespace f4m_141c232d0 {
// Computes the object's current value.  src: reasoned name
extern "C" float FUN_141c22060(void* aSelf);

// The object.  src: reasoned name
struct Self
{
    char pad000[0x18];
    unsigned short m_uFlags18;  // 0x18
    char pad01A[0x26];
    float m_f40;                // 0x40
};

// Refreshes the value when the object is dirty.
// src: reasoned name
void FUN_141c232d0(Self* self)
{
    if (self->m_uFlags18 & 1)
    {
        float* pValue = &self->m_f40;
        *pValue = FUN_141c22060(self);
        self->m_uFlags18 &= 0xFFFE;
    }
}
}   // namespace f4m_141c232d0

// @f4 0x141c23490
namespace f4m_141c23490 {
void* FUN_141c2cc80(void* a, uint16_t b, float* c, float* d);
void* FUN_141c23490(void* a, float* b, float* c) { return FUN_141c2cc80(a, 1, b, c); }
}   // namespace f4m_141c23490

// @f4 0x141c234b0
namespace f4m_141c234b0 {
void FUN_141c218b0();

void FUN_141c234b0(void)
{
    FUN_141c218b0();
    return;
}
}   // namespace f4m_141c234b0

// @f4 0x141c234c0
namespace f4m_141c234c0 {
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

void FUN_141c234c0(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace f4m_141c234c0

// @f4 0x141c234e0
namespace f4m_141c234e0 {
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

void FUN_141c234e0(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace f4m_141c234e0

// @f4 0x141c23500
namespace f4m_141c23500 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void FUN_141c23500(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c23500

// @f4 0x141c23520
namespace f4m_141c23520 {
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
void NiBinaryStreamSave<short>(NiBinaryStream& stream, short* values, uint32_t count)
{
    uint32_t elementSize = sizeof(short);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c23520

// @f4 0x141c23540
namespace f4m_141c23540 {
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
class NiPathInterpolator;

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
void NiBinaryStreamSave<NiTFlags<uint16_t, NiPathInterpolator>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiPathInterpolator>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiPathInterpolator>);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c23540

// @f4 0x141c23560
namespace f4m_141c23560 {
struct PositionTrackingStream141c23560 {
    typedef size_t (*Transfer)(PositionTrackingStream141c23560*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c23560(PositionTrackingStream141c23560* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c23560

// @f4 0x141c23580
namespace f4m_141c23580 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void FUN_141c23580(Object* object, uint64_t value)
{
    SubObject* subObject = object->unknown398;
    uint64_t result = subObject->unknown028(value, 2);
    subObject->total += result;
}
}   // namespace f4m_141c23580

// @f4 0x141c235b0
namespace f4m_141c235b0 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void FUN_141c235b0(Object* object, uint64_t value)
{
    SubObject* subObject = object->unknown398;
    uint64_t result = subObject->unknown028(value, 2);
    subObject->total += result;
}
}   // namespace f4m_141c235b0

// @f4 0x141c235e0
namespace f4m_141c235e0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void FUN_141c235e0(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c235e0

// @f4 0x141c23610
namespace f4m_141c23610 {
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

void FUN_141c23610(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace f4m_141c23610

// @f4 0x141c23640
namespace f4m_141c23640 {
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

void FUN_141c23640(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace f4m_141c23640

// @f4 0x141c23670
namespace f4m_141c23670 {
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

void FUN_141c23670(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c23670

// @f4 0x141c236d0
namespace f4m_141c236d0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
};
extern void* DAT_142e1d818[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141c236d0(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e1d818;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace f4m_141c236d0

// @f4 0x141c23720
namespace f4m_141c23720 {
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
RefCell42a* FUN_141c23720(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c23720

// @f4 0x141c23790
namespace f4m_141c23790 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c21b00(void*, int);

void* FUN_141c23790(void* apArg1, int apArg2)
{
    FUN_141c21b00(apArg1, apArg2);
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
}   // namespace f4m_141c23790

// @f4 0x141c237f0
namespace f4m_141c237f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c2fea0(void*, int);

void* FUN_141c237f0(void* apArg1, int apArg2)
{
    FUN_141c2fea0(apArg1, apArg2);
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
}   // namespace f4m_141c237f0

// @f4 0x141c23a50
namespace f4m_141c23a50 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a8e0;

class NiPathInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPathInterpolator::GetRTTI() const
{
    return &DAT_145c0a8e0;
}
}   // namespace f4m_141c23a50

// @f4 0x141c23a60
namespace f4m_141c23a60 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b8b8;

class NiPosData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPosData::GetRTTI() const
{
    return &DAT_145c0b8b8;
}
}   // namespace f4m_141c23a60

// @f4 0x141c23a70
namespace f4m_141c23a70 {
struct Self141c23a70 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
float FUN_141c23a70(Self141c23a70* self)
{
    return self->value;
}
}   // namespace f4m_141c23a70

// @f4 0x141c23a80
namespace f4m_141c23a80 {
// Returns the float stored at the start of the given object.
float FUN_141c23a80(const float* value)
{
    return *value;
}
}   // namespace f4m_141c23a80

// @f4 0x141c23a90
namespace f4m_141c23a90 {
struct Quaternion
{
    float w;
    float x;
    float y;
    float z;
};

struct Point3
{
    float x;
    float y;
    float z;
};

struct AnimationTransform
{
    Quaternion rotation;
    Point3 translation;
    float scale;
};

void FUN_141c23a90(AnimationTransform* transform)
{
    const float invalid = -FLT_MAX;
    transform->rotation.w = invalid;
    transform->translation.x = invalid;
    transform->scale = invalid;
}
}   // namespace f4m_141c23a90

// @f4 0x141c23ab0
namespace f4m_141c23ab0 {
// A reference-counted object: vtable pointer at offset 0, 32-bit refcount at offset 8.
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

// FUN_141c23ab0: release a reference.  When the count reaches zero, dispatch the
// object's virtual cleanup (vtable slot 1) with the object as `this`.
void FUN_141c23ab0(void*, RefCounted* obj)
{
    if (!obj)
        return;
    if (_InterlockedDecrement(&obj->refCount) != 0)
        return;
    typedef void (*DestroyFn)(RefCounted*);
    ((DestroyFn)obj->vtable[1])(obj);
}
}   // namespace f4m_141c23ab0

// @f4 0x141c23ad0
namespace f4m_141c23ad0 {
// FUN_141c23ad0: sets or clears flag 0x4 of the 16-bit flags at +0x18.
// src: reasoned (name unknown)
struct Object_141c23ad0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint16_t flags;  // 18

    void FUN_141c23ad0(bool a_set);
};

void Object_141c23ad0::FUN_141c23ad0(bool a_set)
{
    if (a_set) {
        flags |= 0x4;
    } else {
        flags &= ~0x4;
    }
}
}   // namespace f4m_141c23ad0

// @f4 0x141c23af0
namespace f4m_141c23af0 {
// FUN_141c23af0: sets or clears flag 0x8 of the 16-bit flags at +0x18.
// src: reasoned (name unknown)
struct Object_141c23af0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint16_t flags;  // 18

    void FUN_141c23af0(bool a_set);
};

void Object_141c23af0::FUN_141c23af0(bool a_set)
{
    if (a_set) {
        flags |= 0x8;
    } else {
        flags &= ~0x8;
    }
}
}   // namespace f4m_141c23af0

// @f4 0x141c23b10
namespace f4m_141c23b10 {
struct Object_141c23b10
{
    uint8_t unk00[0x54];
    uint32_t value; // 0x54
};

// Sets the 32-bit field at offset 0x54.
void FUN_141c23b10(Object_141c23b10* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141c23b10

// @f4 0x141c23b20
namespace f4m_141c23b20 {
void FUN_141c23b20(uint16_t* value, bool enable, uint16_t mask)
{
    if (enable)
        *value |= mask;
    else
        *value &= ~mask;
}
}   // namespace f4m_141c23b20

// @f4 0x141c23b40
namespace f4m_141c23b40 {
struct Object
{
    uint8_t unknown000[0x18];
    uint16_t unknown018;
};

void FUN_141c23b40(Object* object, bool set, uint16_t mask)
{
    if (set)
        object->unknown018 |= mask;
    else
        object->unknown018 &= ~mask;
}
}   // namespace f4m_141c23b40

// @f4 0x141c23b60
namespace f4m_141c23b60 {
// FUN_141c23b60: sets or clears flag 0x1 of the 16-bit flags at +0x18.
// src: reasoned (name unknown)
struct Object_141c23b60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint16_t flags;  // 18

    void FUN_141c23b60(bool a_set);
};

void Object_141c23b60::FUN_141c23b60(bool a_set)
{
    if (a_set) {
        flags |= 0x1;
    } else {
        flags &= ~0x1;
    }
}
}   // namespace f4m_141c23b60

// @f4 0x141c23b80
namespace f4m_141c23b80 {
extern "C" float FUN_141c22060(void* self);

struct Self
{
    char pad000[0x18];
    unsigned short m_uFlags;
    char pad01a[0x26];
    float m_f40;
};

void FUN_141c23b80(Self* self, bool a2)
{
    if (a2)
    {
        self->m_uFlags |= 0x10;
        if (self->m_uFlags & 1)
        {
            float& f = self->m_f40;
            f = FUN_141c22060(self);
            self->m_uFlags &= 0xFFFE;
        }
    }
    else
    {
        self->m_uFlags &= 0xFFEF;
    }
}
}   // namespace f4m_141c23b80

// @f4 0x141c23cb0
namespace f4m_141c23cb0 {
void FUN_141c2bd50();

void FUN_141c23cb0(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c23cb0

// @f4 0x141c23cc0
namespace f4m_141c23cc0 {
void FUN_141c2bd80();

void FUN_141c23cc0(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c23cc0

// @f4 0x141c23cd0
namespace f4m_141c23cd0 {
void FUN_141c2bd70();

void FUN_141c23cd0(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c23cd0

// @f4 0x141c23ce0
namespace f4m_141c23ce0 {
void FUN_141c2bd60();

void FUN_141c23ce0(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c23ce0

// @f4 0x141c23cf0
namespace f4m_141c23cf0 {
void FUN_141c2bd40();

void FUN_141c23cf0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c23cf0

// @f4 0x141c23d00
namespace f4m_141c23d00 {
extern int DAT_145c0a8fc;

void FUN_141c23d40();
void FUN_141c24250();
void FUN_141b3fbf0(void (*initialize)(), void (*shutdown)());

// One of the objects that share a reference count over a subsystem's start-up and shut-down routines.
struct SubsystemUser_141c23d00
{
    SubsystemUser_141c23d00* FUN_141c23d00();
};

// Registers the subsystem's routines for the first user only.
SubsystemUser_141c23d00* SubsystemUser_141c23d00::FUN_141c23d00()
{
    if (DAT_145c0a8fc++ == 0)
        FUN_141b3fbf0(FUN_141c23d40, FUN_141c24250);
    return this;
}
}   // namespace f4m_141c23d00

// @f4 0x141c23d40
namespace f4m_141c23d40 {
struct NiStream;
struct NiObject;
typedef NiObject* (*StreamFactory)(NiStream*);

extern bool DAT_145c0a8f8;
extern void FUN_141bba390(const char* typeName, StreamFactory factory);
extern void FUN_141bba3e0(void (*callback)(NiStream*));
extern void FUN_141c30190(NiStream*);

extern NiObject* FUN_141c29680(NiStream*);
extern NiObject* FUN_141c318b0(NiStream*);
extern NiObject* FUN_141c32190(NiStream*);
extern NiObject* FUN_141c256d0(NiStream*);
extern NiObject* FUN_141c32a80(NiStream*);
extern NiObject* FUN_141c33420(NiStream*);
extern NiObject* FUN_141c24f60(NiStream*);
extern NiObject* FUN_141c33ae0(NiStream*);
extern NiObject* FUN_141c345d0(NiStream*);
extern NiObject* FUN_141c34c20(NiStream*);
extern NiObject* FUN_141c35120(NiStream*);
extern NiObject* FUN_141c35c50(NiStream*);
extern NiObject* FUN_141c36930(NiStream*);
extern NiObject* FUN_141c36ff0(NiStream*);
extern NiObject* FUN_141c375b0(NiStream*);
extern NiObject* FUN_141c37bc0(NiStream*);
extern NiObject* FUN_141c38460(NiStream*);
extern NiObject* FUN_141c38af0(NiStream*);
extern NiObject* FUN_141c391b0(NiStream*);
extern NiObject* FUN_141c39ca0(NiStream*);
extern NiObject* FUN_141c1eab0(NiStream*);
extern NiObject* FUN_141c3a1e0(NiStream*);
extern NiObject* FUN_141c1f5f0(NiStream*);
extern NiObject* FUN_141c0fbf0(NiStream*);
extern NiObject* FUN_141c189e0(NiStream*);
extern NiObject* FUN_141c1d810(NiStream*);
extern NiObject* FUN_141c25bf0(NiStream*);
extern NiObject* FUN_141c1e320(NiStream*);
extern NiObject* FUN_141c3a940(NiStream*);
extern NiObject* FUN_141c3b160(NiStream*);
extern NiObject* FUN_141c26880(NiStream*);
extern NiObject* FUN_141c2fa70(NiStream*);
extern NiObject* FUN_141c3b670(NiStream*);
extern NiObject* FUN_141c3c6f0(NiStream*);
extern NiObject* FUN_141c3cca0(NiStream*);
extern NiObject* FUN_141c3d130(NiStream*);
extern NiObject* FUN_141c3dd30(NiStream*);
extern NiObject* FUN_141c3f460(NiStream*);
extern NiObject* FUN_141c40060(NiStream*);
extern NiObject* FUN_141c1d0e0(NiStream*);
extern NiObject* FUN_141c42410(NiStream*);
extern NiObject* FUN_141c234b0(NiStream*);
extern NiObject* FUN_141c43230(NiStream*);
extern NiObject* FUN_141c30140(NiStream*);
extern NiObject* FUN_141c43db0(NiStream*);
extern NiObject* FUN_141c44410(NiStream*);
extern NiObject* FUN_141c44be0(NiStream*);
extern NiObject* FUN_141c45570(NiStream*);
extern NiObject* FUN_141c46330(NiStream*);
extern NiObject* FUN_141c466a0(NiStream*);
extern NiObject* FUN_141c46d50(NiStream*);
extern NiObject* FUN_141c20c00(NiStream*);
extern NiObject* FUN_141c47c00(NiStream*);
extern NiObject* FUN_141c26080(NiStream*);
extern NiObject* FUN_141c482c0(NiStream*);
extern NiObject* FUN_141c489b0(NiStream*);
extern NiObject* FUN_141c49150(NiStream*);
extern NiObject* FUN_141c499b0(NiStream*);
extern NiObject* FUN_141c4a470(NiStream*);
extern NiObject* FUN_141c2bbe0(NiStream*);
extern NiObject* FUN_141c1b450(NiStream*);
extern NiObject* FUN_141c4ab00(NiStream*);

void FUN_141c23d40() {
    if (DAT_145c0a8f8)
        return;
    DAT_145c0a8f8 = true;

    FUN_141bba390("NiBlendAccumTransformInterpolator", FUN_141c29680);
    FUN_141bba390("NiBlendBoolInterpolator", FUN_141c318b0);
    FUN_141bba390("NiBlendColorInterpolator", FUN_141c32190);
    FUN_141bba390("NiBlendFloatInterpolator", FUN_141c256d0);
    FUN_141bba390("NiBlendPoint3Interpolator", FUN_141c32a80);
    FUN_141bba390("NiBlendQuaternionInterpolator", FUN_141c33420);
    FUN_141bba390("NiBlendTransformInterpolator", FUN_141c24f60);
    FUN_141bba390("NiBoolData", FUN_141c33ae0);
    FUN_141bba390("NiBoolInterpolator", FUN_141c345d0);
    FUN_141bba390("NiBoolTimelineInterpolator", FUN_141c34c20);
    FUN_141bba390("NiBSplineBasisData", FUN_141c35120);
    FUN_141bba390("NiBSplineData", FUN_141c35c50);
    FUN_141bba390("NiBSplineColorInterpolator", FUN_141c36930);
    FUN_141bba390("NiBSplineCompColorInterpolator", FUN_141c36ff0);
    FUN_141bba390("NiBSplineCompFloatInterpolator", FUN_141c375b0);
    FUN_141bba390("NiBSplineCompPoint3Interpolator", FUN_141c37bc0);
    FUN_141bba390("NiBSplineCompTransformInterpolator", FUN_141c38460);
    FUN_141bba390("NiBSplineFloatInterpolator", FUN_141c38af0);
    FUN_141bba390("NiBSplinePoint3Interpolator", FUN_141c391b0);
    FUN_141bba390("NiBSplineTransformInterpolator", FUN_141c39ca0);
    FUN_141bba390("NiColorData", FUN_141c1eab0);
    FUN_141bba390("NiColorExtraDataController", FUN_141c3a1e0);
    FUN_141bba390("NiColorInterpolator", FUN_141c1f5f0);
    FUN_141bba390("NiControllerManager", FUN_141c0fbf0);
    FUN_141bba390("NiControllerSequence", FUN_141c189e0);
    FUN_141bba390("NiFloatData", FUN_141c1d810);
    FUN_141bba390("NiFloatExtraDataController", FUN_141c25bf0);
    FUN_141bba390("NiFloatInterpolator", FUN_141c1e320);
    FUN_141bba390("NiFloatsExtraDataController", FUN_141c3a940);
    FUN_141bba390("NiFloatsExtraDataPoint3Controller", FUN_141c3b160);
    FUN_141bba390("NiKeyframeController", FUN_141c26880);
    FUN_141bba390("NiKeyframeData", FUN_141c2fa70);
    FUN_141bba390("NiKeyframeManager", FUN_141c3b670);
    FUN_141bba390("NiLightColorController", FUN_141c3c6f0);
    FUN_141bba390("NiLightDimmerController", FUN_141c3cca0);
    FUN_141bba390("NiLightRadiusController", FUN_141c3d130);
    FUN_141bba390("NiLookAtController", FUN_141c3dd30);
    FUN_141bba390("NiLookAtInterpolator", FUN_141c3f460);
    FUN_141bba390("NiMorphData", FUN_141c40060);
    FUN_141bba390("NiMultiTargetTransformController", FUN_141c1d0e0);
    FUN_141bba390("NiPathController", FUN_141c42410);
    FUN_141bba390("NiPathInterpolator", FUN_141c234b0);
    FUN_141bba390("NiPoint3Interpolator", FUN_141c43230);
    FUN_141bba390("NiPosData", FUN_141c30140);
    FUN_141bba390("NiQuaternionInterpolator", FUN_141c43db0);
    FUN_141bba390("NiRollController", FUN_141c44410);
    FUN_141bba390("NiRotData", FUN_141c44be0);
    FUN_141bba390("NiSequence", FUN_141c45570);
    FUN_141bba390("NiSequenceStreamHelper", FUN_141c46330);
    FUN_141bba390("NiStringPalette", FUN_141c466a0);
    FUN_141bba390("NiTextKeyExtraData", FUN_141c46d50);
    FUN_141bba390("NiTransformController", FUN_141c26880);
    FUN_141bba390("NiTransformData", FUN_141c2fa70);
    FUN_141bba390("NiTransformInterpolator", FUN_141c20c00);
    FUN_141bba390("NiUVData", FUN_141c47c00);
    FUN_141bba390("NiVisController", FUN_141c26080);
    FUN_141bba390("BSAnimNotes", FUN_141c482c0);
    FUN_141bba390("BSGrabIKNote", FUN_141c489b0);
    FUN_141bba390("BSLookIKNote", FUN_141c49150);
    FUN_141bba390("BSRotAccumTransfInterpolator", FUN_141c499b0);
    FUN_141bba390("BSTreadTransfInterpolator", FUN_141c4a470);
    FUN_141bba390("BSBlendTreadTransfInterpolator", FUN_141c2bbe0);
    FUN_141bba390("BSMultiTargetTreadTransfController", FUN_141c1b450);
    FUN_141bba390("BSFrustumFOVController", FUN_141c4ab00);
    FUN_141bba390("NiVisData", FUN_141c33ae0);
    FUN_141bba3e0(FUN_141c30190);
}
}   // namespace f4m_141c23d40
