// src/f4staging/f4blk_141c50000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x141c5ab70
namespace f4m_141c5ab70 {
extern "C" float FUN_141b12ec0();

// Locates a generated value within a sorted array of floats, returning the
// index of a match or the position at which the value belongs.
int FUN_141c5ab70(float* values, int count)
{
    if (count == 1)
        return 0;

    float value = FUN_141b12ec0();
    int low = 0;
    int high = count - 1;
    if (high < 0)
        return 0;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        float x = values[mid];

        // A gap immediately before this element fixes the insertion point.
        if (x > value && (mid == 0 || value > values[mid - 1]))
            return mid;

        if (!(x >= value))
            low = mid + 1;
        else if (x > value)
            high = mid - 1;
        else
            return mid;
    }
    return 0;
}
}   // namespace f4m_141c5ab70

// @f4 0x141c5aeb0
namespace f4m_141c5aeb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c58de0();

void FUN_141c5aeb0(void)
{
    FUN_141c58de0();
    return;
}
}   // namespace f4m_141c5aeb0

// @f4 0x141c5aec0
namespace f4m_141c5aec0 {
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

void FUN_141c5aec0(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c5aec0

// @f4 0x141c5aee0
namespace f4m_141c5aee0 {
// Data stream with a running position; reads go through its sixth virtual function.
class DataStream
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual uint64_t ReadBytes(void* buffer, uint32_t size);

    uint64_t position;  // 0x08

    void FUN_141c5aee0(uint32_t* value);
};

// Reads a 32-bit value and advances the position by the bytes read.
void DataStream::FUN_141c5aee0(uint32_t* value)
{
    position += ReadBytes(value, sizeof(*value));
}
}   // namespace f4m_141c5aee0

// @f4 0x141c5af00
namespace f4m_141c5af00 {
struct PositionTrackingStream141c5af00 {
    typedef size_t (*Transfer)(PositionTrackingStream141c5af00*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c5af00(PositionTrackingStream141c5af00* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c5af00

// @f4 0x141c5af20
namespace f4m_141c5af20 {
struct PositionTrackingStream141c5af20 {
    typedef size_t (*Transfer)(PositionTrackingStream141c5af20*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c5af20(PositionTrackingStream141c5af20* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c5af20

// @f4 0x141c5af40
namespace f4m_141c5af40 {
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

void FUN_141c5af40(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c5af40

// @f4 0x141c5af70
namespace f4m_141c5af70 {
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

void FUN_141c5af70(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c5af70

// @f4 0x141c5afa0
namespace f4m_141c5afa0 {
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

void FUN_141c5afa0(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c5afa0

// @f4 0x141c5afd0
namespace f4m_141c5afd0 {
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

void FUN_141c5afd0(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c5afd0
