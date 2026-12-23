// src/f4staging/f4blk_141c10000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c189e0
namespace f4m_141c189e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c12c70();

void FUN_141c189e0(void)
{
    FUN_141c12c70();
    return;
}
}   // namespace f4m_141c189e0

// @f4 0x141c189f0
namespace f4m_141c189f0 {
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

void FUN_141c189f0(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c189f0

// @f4 0x141c18a10
namespace f4m_141c18a10 {
struct PositionTrackingStream141c18a10 {
    typedef size_t (*Transfer)(PositionTrackingStream141c18a10*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c18a10(PositionTrackingStream141c18a10* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c18a10

// @f4 0x141c18a30
namespace f4m_141c18a30 {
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

void FUN_141c18a30(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c18a30

// @f4 0x141c18a60
namespace f4m_141c18a60 {
struct Virtual7
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 F6(void* apArg, int aiSize);
};

void FUN_141c18a60(char* apThis, void* apArg)
{
	Virtual7* pStream = *reinterpret_cast<Virtual7**>(apThis + 0x3a0);
	*reinterpret_cast<__int64*>(reinterpret_cast<char*>(pStream) + 8) += pStream->F6(apArg, 4);
}
}   // namespace f4m_141c18a60

// @f4 0x141c18bb0
namespace f4m_141c18bb0 {
void* FUN_141b3d6c0(uint64_t size);

struct AllocatedData
{
    void* data;
    uint32_t count;
    uint32_t unknown00c;
};

AllocatedData* FUN_141c18bb0(AllocatedData* object, uint32_t count)
{
    if (count != 0)
        object->data = FUN_141b3d6c0(static_cast<uint64_t>(count) << 2);
    else
        object->data = NULL;
    object->count = count;
    object->unknown00c = 0;
    return object;
}
}   // namespace f4m_141c18bb0

// @f4 0x141c18c00
namespace f4m_141c18c00 {
struct IndexStorage
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t count;
};

void* FUN_141b3d6c0(size_t size);

IndexStorage* FUN_141c18c00(IndexStorage* storage, uint32_t capacity)
{
    if (capacity)
        storage->entries = static_cast<uint32_t*>(FUN_141b3d6c0(static_cast<size_t>(capacity) * sizeof(uint32_t)));
    else
        storage->entries = 0;
    storage->capacity = capacity;
    storage->count = 0;
    return storage;
}
}   // namespace f4m_141c18c00

// @f4 0x141c18c50
namespace f4m_141c18c50 {
struct Slot_141c18c50
{
    uint64_t unk00;
};

struct Bundle_141c18c50
{
    Slot_141c18c50 slots[5];
};

void FUN_141b41ca0(Slot_141c18c50* slot);
void FUN_141b41ed0(Slot_141c18c50* dst, const Slot_141c18c50* src);

Bundle_141c18c50* FUN_141c18c50(Bundle_141c18c50* dst, const Bundle_141c18c50* src)
{
    FUN_141b41ca0(&dst->slots[0]);
    FUN_141b41ca0(&dst->slots[1]);
    FUN_141b41ca0(&dst->slots[2]);
    FUN_141b41ca0(&dst->slots[3]);
    FUN_141b41ca0(&dst->slots[4]);
    FUN_141b41ed0(&dst->slots[0], &src->slots[0]);
    FUN_141b41ed0(&dst->slots[1], &src->slots[1]);
    FUN_141b41ed0(&dst->slots[2], &src->slots[2]);
    FUN_141b41ed0(&dst->slots[3], &src->slots[3]);
    FUN_141b41ed0(&dst->slots[4], &src->slots[4]);
    return dst;
}
}   // namespace f4m_141c18c50

// @f4 0x141c18d00
namespace f4m_141c18d00 {
struct Slot_141c18c50;

struct Slot_141c18d00 {
    uint64_t unk00;
};

struct Object_141c18d00 {
    Slot_141c18d00 slots[5];
};
void FUN_141b41ca0(Slot_141c18c50*);
void FUN_141c19eb0(Object_141c18d00* object);
void FUN_141b41ed0(Slot_141c18c50*,const Slot_141c18c50*);

Object_141c18d00* FUN_141c18d00(Object_141c18d00* object, void* a, void* b, void* c, void* d, void* e)
{
    FUN_141b41ca0((Slot_141c18c50*)(&object->slots[0]));
    FUN_141b41ca0((Slot_141c18c50*)(&object->slots[1]));
    FUN_141b41ca0((Slot_141c18c50*)(&object->slots[2]));
    FUN_141b41ca0((Slot_141c18c50*)(&object->slots[3]));
    FUN_141b41ca0((Slot_141c18c50*)(&object->slots[4]));
    FUN_141c19eb0(object);
    FUN_141b41ed0((Slot_141c18c50*)(&object->slots[0]), (const Slot_141c18c50*)a);
    FUN_141b41ed0((Slot_141c18c50*)(&object->slots[1]), (const Slot_141c18c50*)b);
    FUN_141b41ed0((Slot_141c18c50*)(&object->slots[2]), (const Slot_141c18c50*)c);
    FUN_141b41ed0((Slot_141c18c50*)(&object->slots[3]), (const Slot_141c18c50*)d);
    FUN_141b41ed0((Slot_141c18c50*)(&object->slots[4]), (const Slot_141c18c50*)e);
    return object;
}
}   // namespace f4m_141c18d00

// @f4 0x141c18e30
namespace f4m_141c18e30 {
struct Object2_141c18e30;

void FUN_141c1b820(Object2_141c18e30* controller);
void FUN_141c1cfa0(Object2_141c18e30* controller, uint16_t value);

extern const char DAT_142e1c758;

struct Object2_141c18e30 {
    const void* vtable;
    uint8_t unk08[0x48 - 0x08];
    uint64_t unk48;
    uint64_t unk50;
    uint16_t unk58;
};

Object2_141c18e30* FUN_141c18e30(Object2_141c18e30* controller, uint16_t value)
{
    FUN_141c1b820(controller);
    controller->vtable = &DAT_142e1c758;
    controller->unk48 = 0;
    controller->unk50 = 0;
    controller->unk58 = 0;
    FUN_141c1cfa0(controller, value);
    return controller;
}
}   // namespace f4m_141c18e30

// @f4 0x141c18e80
namespace f4m_141c18e80 {
uint64_t FUN_141b41ca0(uint64_t);
uint64_t FUN_141b41ed0(uint64_t, uint64_t);

extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;
extern unsigned char DAT_142e1c958[];

uint64_t FUN_141c18e80(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e1c958);
    FUN_141b41ca0((arg1 + 16));
    FUN_141b41ca0(arg1 + 0x18);
    FUN_141b41ed0(arg1 + 0x18, arg2);
    return arg1;
}
}   // namespace f4m_141c18e80

// @f4 0x141c18ff0
namespace f4m_141c18ff0 {
uint64_t FUN_141b41e60(uint64_t);

uint64_t FUN_141c18ff0(uint64_t arg1)
{
    FUN_141b41e60((arg1 + 0x20));
    FUN_141b41e60(arg1 + 0x18);
    FUN_141b41e60(arg1 + 0x10);
    FUN_141b41e60(arg1 + 0x8);
    return FUN_141b41e60(arg1);
}
}   // namespace f4m_141c18ff0
