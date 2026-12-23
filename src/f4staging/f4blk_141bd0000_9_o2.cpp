// src/f4staging/f4blk_141bd0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "NiRefObject.h"
#include <stdint.h>
#include <cstdint>
#include <stddef.h>

// @f4 0x141bd90d0
namespace f4m_141bd90d0 {
// NiAdditionalGeometryData and the records it holds are not in the shared headers yet, so the
// declarations this function needs are repeated here (layout from the class in the game).

class NiObject
{
public:
    virtual ~NiObject();
    virtual bool IsEqual(NiObject* pkObject);

    uint32_t m_uiRefCount;                   // 0x08
    uint32_t m_uiUnk0C;                      // 0x0c
};

// One entry of the additional-geometry stream table, 12 bytes.
struct NiAGDDataStream
{
    uint8_t m_ucUnknown00;                   // 0x00
    uint8_t m_ucUnknown01;                   // 0x01
    uint8_t m_ucUnknown02;                   // 0x02
    uint8_t m_ucUnknown03;                   // 0x03
    uint32_t m_uiUnknown04;                  // 0x04
    uint32_t m_uiUnknown08;                  // 0x08
};

// The bytes the additional geometry carries, with their size.
struct NiAGDDataBlock
{
    uint32_t m_uiSize;                       // 0x00
    void* m_pvData;                          // 0x08
};

class NiAdditionalGeometryData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);    // slot 31

    uint32_t m_uiRevID;                      // 0x10
    uint16_t m_usVertexCount;                // 0x14
    uint8_t m_uiDataStreamCount;             // 0x16
    bool bIsBSPackedAGD;                     // 0x17
    NiAGDDataStream* m_pkDataStreamEntries;  // 0x18
    NiAGDDataBlock DataBlock;                // 0x20
};

// src: PC_PDB_2019 0x141bd90d0
bool NiAdditionalGeometryData::IsEqual(NiObject* pkObject)
{
    NiAdditionalGeometryData* pOther = static_cast<NiAdditionalGeometryData*>(pkObject);

    if (NiObject::IsEqual(pkObject) &&
        m_usVertexCount == pOther->m_usVertexCount &&
        m_uiDataStreamCount == pOther->m_uiDataStreamCount)
    {
        // Every stream record is compared field by field; any difference ends the comparison.
        for (uint32_t i = 0; i < m_uiDataStreamCount; i++)
        {
            const NiAGDDataStream* pkTheirs = &pOther->m_pkDataStreamEntries[i];
            const NiAGDDataStream* pkMine = &m_pkDataStreamEntries[i];

            if (pkMine->m_ucUnknown01 != pkTheirs->m_ucUnknown01 ||
                pkMine->m_ucUnknown02 != pkTheirs->m_ucUnknown02 ||
                pkMine->m_uiUnknown04 != pkTheirs->m_uiUnknown04 ||
                pkMine->m_ucUnknown03 != pkTheirs->m_ucUnknown03 ||
                pkMine->m_uiUnknown08 != pkTheirs->m_uiUnknown08 ||
                pkMine->m_ucUnknown00 != pkTheirs->m_ucUnknown00)
                return false;
        }

        // The data block: a different size, or different bytes, ends the comparison with true.
        if (DataBlock.m_uiSize != pOther->DataBlock.m_uiSize ||
            memcmp(DataBlock.m_pvData, pOther->DataBlock.m_pvData, DataBlock.m_uiSize) != 0)
            return true;
        return false;
    }

    return false;
}
}   // namespace f4m_141bd90d0

// @f4 0x141bd9280
namespace f4m_141bd9280 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern volatile long DAT_145c08e70;   // live NiRefObject count

void FUN_141b0f450(void* manager, int* state) throw();

void NiFree(void* p) throw();

class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&DAT_145c08e70); }
    virtual void DeleteThis() throw();
    unsigned refCount;
};

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject() throw() {}
};

class NiAdditionalGeometryData : public NiObject
{
public:
    struct NiAGDDataStream
    {
        unsigned char b0;
        unsigned char b1;
        unsigned char b2;
        unsigned char b3;
        unsigned int d4;
        unsigned int d8;
    };

    struct NiAGDDataBlock
    {
        unsigned int m_uiSize;
        unsigned char* m_pucData;
        bool m_bOwned;
        unsigned char m_ucA;
        unsigned char m_ucB;

        void Free()
        {
            if (m_pucData && m_bOwned)
                NiFree(m_pucData);
            m_pucData = 0;
            m_uiSize = 0;
            m_ucA = 0;
            m_ucB = 0;
            m_bOwned = false;
        }
    };

    virtual ~NiAdditionalGeometryData() throw();

    void ClearStream(unsigned int i)
    {
        if (i < m_uiDataStreamCount && m_pkDataStreamEntries)
        {
            NiAGDDataStream& s = m_pkDataStreamEntries[i];
            s.b1 = 0;
            s.b2 = 0;
            s.d4 = 0;
            s.d8 = 0;
            s.b3 = 0;
        }
    }

    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned char m_uiDataStreamCount;
    bool bIsBSPackedAGD;
    NiAGDDataStream* m_pkDataStreamEntries;
    NiAGDDataBlock DataBlock;
};

// src: PC_PDB_2019 0x141bd9280
NiAdditionalGeometryData::~NiAdditionalGeometryData() throw()
{
    DataBlock.Free();
    for (unsigned int i = 0; i < m_uiDataStreamCount; i++)
        ClearStream(i);
    NiAGDDataStream* entries = m_pkDataStreamEntries;
    if (entries)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(entries, false);
    }
}
}   // namespace f4m_141bd9280

// @f4 0x141bd9360
namespace f4m_141bd9360 {
void NiFree(void* memory);
void* FUN_141b3d6c0(size_t size);

struct DataBuffer {
    bool FUN_141bd9360(const void* source, uint32_t length, bool copy);

    uint8_t unk00[0x20];
    uint32_t size;
    uint32_t unk24;
    void* data;
    bool owned;
    bool unk31;
    bool unk32;
};

// Points the buffer at source (copying it when asked).
bool DataBuffer::FUN_141bd9360(const void* source, uint32_t length, bool copy) {
    if (size != length) {
        if (data && owned) {
            NiFree(data);
        }
        data = 0;
        size = 0;
        unk31 = false;
        unk32 = false;
        owned = false;
    }
    if (!data) {
        if (copy) {
            unk31 = false;
            void* buffer = FUN_141b3d6c0(length);
            if (source) {
                memcpy(buffer, source, length);
            }
            source = buffer;
        }
        size = length;
        data = const_cast<void*>(source);
    }
    owned = copy;
    return true;
}
}   // namespace f4m_141bd9360

// @f4 0x141bd9440
namespace f4m_141bd9440 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern volatile long DAT_145c08e70;   // live NiRefObject count

void FUN_141b0f450(void* manager, int* state) throw();

void NiFree(void* p) throw();

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject() throw() {}
};

class NiAdditionalGeometryData : public NiObject
{
public:
    struct NiAGDDataStream
    {
        unsigned char b0;
        unsigned char b1;
        unsigned char b2;
        unsigned char b3;
        unsigned int d4;
        unsigned int d8;
    };

    struct NiAGDDataBlock
    {
        unsigned int m_uiSize;
        unsigned char* m_pucData;
        bool m_bOwned;
        unsigned char m_ucA;
        unsigned char m_ucB;

        void Free()
        {
            if (m_pucData && m_bOwned)
                NiFree(m_pucData);
            m_pucData = 0;
            m_uiSize = 0;
            m_ucA = 0;
            m_ucB = 0;
            m_bOwned = false;
        }
    };

    virtual ~NiAdditionalGeometryData() throw();
    bool RemoveDataBlock(bool bRemoveAssociatedStreams);

    void ClearStream(unsigned int i)
    {
        if (i < m_uiDataStreamCount && m_pkDataStreamEntries)
        {
            NiAGDDataStream& s = m_pkDataStreamEntries[i];
            s.b1 = 0;
            s.b2 = 0;
            s.d4 = 0;
            s.d8 = 0;
            s.b3 = 0;
        }
    }

    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned char m_uiDataStreamCount;
    bool bIsBSPackedAGD;
    NiAGDDataStream* m_pkDataStreamEntries;
    NiAGDDataBlock DataBlock;
};

// src: PC_PDB_2019 0x141bd9440
bool NiAdditionalGeometryData::RemoveDataBlock(bool bRemoveAssociatedStreams)
{
    DataBlock.Free();
    if (bRemoveAssociatedStreams)
    {
        for (unsigned int i = 0; i < m_uiDataStreamCount; i++)
            ClearStream(i);
    }
    return true;
}
}   // namespace f4m_141bd9440

// @f4 0x141bd9800
namespace f4m_141bd9800 {
class DispatchInterface141bd9800_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141bd9800_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141bd9800_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141bd9800_99 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141bd9800_c0 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141bd9800_de {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141bd9800_fb {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141bd9800(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141bd9800_2d*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint8_t value5 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x1) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bd9800_54*>(value7)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult2);
    const uint8_t value11 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x2) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141bd9800_7a*>(value13)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult3);
    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141bd9800_99*>(value17)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value17 + 0x8) = (*reinterpret_cast<const uint64_t*>(value17 + 0x8) + callResult4);
    const uint8_t value21 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x3) = static_cast<uint8_t>(static_cast<uint32_t>(value21));
    const uint64_t value23 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141bd9800_c0*>(value23)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value23 + 0x8) = (*reinterpret_cast<const uint64_t*>(value23 + 0x8) + callResult5);
    const uint64_t value27 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141bd9800_de*>(value27)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value27 + 0x8) = (*reinterpret_cast<const uint64_t*>(value27 + 0x8) + callResult6);
    const uint64_t value31 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141bd9800_fb*>(value31)->Invoke(arg1, 1);
    *reinterpret_cast<uint64_t*>(value31 + 0x8) = (*reinterpret_cast<const uint64_t*>(value31 + 0x8) + callResult7);
    return callResult7;
}
}   // namespace f4m_141bd9800

// @f4 0x141bd9920
namespace f4m_141bd9920 {
struct Cls_141bd9920 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint32_t unk04;
    uint32_t unk08;
};

struct Writer_141bd9920 {
    uint8_t unk00[8];
    uint64_t unk08;
};

struct Ctx_141bd9920 {
    uint8_t unk00[0x3a0];
    Writer_141bd9920* writer;
};

extern "C" void FUN_141bd9920(Cls_141bd9920* self, Ctx_141bd9920* ctx)
{
    uint32_t tmp;
    Writer_141bd9920* w;
    void** vtbl;
    uint64_t n;

    tmp = self->unk01;
    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer_141bd9920*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->unk08 += n;

    tmp = self->unk02;
    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer_141bd9920*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->unk08 += n;

    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer_141bd9920*, uint32_t*, uint32_t)>(vtbl[6])(w, &self->unk04, 4);
    w->unk08 += n;

    tmp = self->unk03;
    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer_141bd9920*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->unk08 += n;

    w = ctx->writer;
    tmp = 0;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer_141bd9920*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->unk08 += n;

    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer_141bd9920*, uint32_t*, uint32_t)>(vtbl[6])(w, &self->unk08, 4);
    w->unk08 += n;

    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer_141bd9920*, void*, uint32_t)>(vtbl[6])(w, self, 1);
    w->unk08 += n;
}
}   // namespace f4m_141bd9920

// @f4 0x141bd9a80
namespace f4m_141bd9a80 {
// src: PC_PDB_2019 0x141bd9a80
// src: PC_PDB_2019 0x141bd9a80

struct NiAGDDataStream_141bd9a80 {
    uint8_t m_flags;
    uint8_t m_type;

    void FillInByteSizeArray(uint32_t* sizeArray, uint32_t& index) const;
};

void NiAGDDataStream_141bd9a80::FillInByteSizeArray(uint32_t* sizeArray, uint32_t& index) const {
    switch (m_type) {
        case 4:  sizeArray[index++] = 4;
        case 3:  sizeArray[index++] = 4;
        case 2:  sizeArray[index++] = 4;
        case 1:  sizeArray[index++] = 4; break;
        case 8:  sizeArray[index++] = 4;
        case 7:  sizeArray[index++] = 4;
        case 6:  sizeArray[index++] = 4;
        case 5:  sizeArray[index++] = 4; break;
        case 12: sizeArray[index++] = 4;
        case 11: sizeArray[index++] = 4;
        case 10: sizeArray[index++] = 4;
        case 9:  sizeArray[index++] = 4; break;
        case 16: sizeArray[index++] = 2;
        case 15: sizeArray[index++] = 2;
        case 14: sizeArray[index++] = 2;
        case 13: sizeArray[index++] = 2; break;
        case 20: sizeArray[index++] = 2;
        case 19: sizeArray[index++] = 2;
        case 18: sizeArray[index++] = 2;
        case 17: sizeArray[index++] = 2; break;
        case 24: sizeArray[index++] = 1;
        case 23: sizeArray[index++] = 1;
        case 22: sizeArray[index++] = 1;
        case 21: sizeArray[index++] = 1; break;
        case 28: sizeArray[index++] = 1;
        case 27: sizeArray[index++] = 1;
        case 26: sizeArray[index++] = 1;
        case 25: sizeArray[index++] = 1; break;
        case 32: sizeArray[index++] = 1;
        case 31: sizeArray[index++] = 1;
        case 30: sizeArray[index++] = 1;
        case 29: sizeArray[index++] = 1; break;
        default: break;
    }
}
}   // namespace f4m_141bd9a80

// @f4 0x141bd9bd0
namespace f4m_141bd9bd0 {
// Loads the packed geometry block: the block size and its bytes, then the offsets of
// every block inside it, and for each block the component list the streams use and the
// bytes those components describe for every vertex. The block owns the memory it reads
// into, so it frees it when the data are replaced.


// The stream's underlying byte source. Read fills the buffer and returns how many
// bytes it took; written counts the bytes consumed so far.
class Reader {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual size_t Read(void*, size_t);
    size_t written;
};

class NiStream {
public:
    char pad0[0x398];
    Reader* reader;     // +0x398: the byte source the loader reads through
};

class NiObject {
public:
    virtual void slot0();
    void FUN_141b94a40(NiStream&);
    void* f8;
};

// Reads n bytes into data and accounts for them on the stream.
inline void ReadBytes(NiStream& stream, void* data, size_t n) {
    Reader* reader = stream.reader;
    reader->written += reader->Read(data, n);
}

class NiAdditionalGeometryData : public NiObject {
public:
    // A single-byte set of flags, so the flag byte has its own initialisation.
    class NiTFlagsU8 {
    public:
        unsigned char m_uFlags;
        NiTFlagsU8() : m_uFlags(0) {}
        void SetFlags(unsigned char flags) { m_uFlags = flags; }
    };

    // One geometry stream: how it is read, its size, and where it lands in the block.
    class NiAGDDataStream {
    public:
        NiTFlagsU8 m_uFlags;          // +0
        unsigned char m_uiType;       // +1
        unsigned char m_uiUnitSize;   // +2
        unsigned char m_uiStride;     // +3
        unsigned int m_uiTotalSize;   // +4
        unsigned int m_uiBlockOffset; // +8
        NiAGDDataStream() : m_uiType(0), m_uiUnitSize(0), m_uiStride(0),
                            m_uiTotalSize(0), m_uiBlockOffset(0) {
            m_uFlags.SetFlags(2);
        }
        void LoadBinary(NiStream&);
    };

    // The packed block the streams read from.
    class NiAGDDataBlock {
    public:
        unsigned int m_uiDataBlockSize;   // +0
        char pad4[4];
        unsigned char* m_pucDataBlock;    // +8
        bool m_bOwnData;                  // +0x10
        bool m_bBSHeap;
        bool m_bIsTempData;
        void LoadBinary(NiStream&, NiAGDDataStream*, unsigned int, unsigned short);
    };

    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned char m_uiDataStreamCount;
    bool bIsBSPackedAGD;
    NiAGDDataStream* m_pkDataStreamEntries;
    NiAGDDataBlock DataBlock;

    virtual void LoadBinary(NiStream&);
};

// Allocates the block's memory.
void* NiMalloc(size_t n);

// src: PC_PDB_2019 0x141bd9bd0
void NiAdditionalGeometryData::NiAGDDataBlock::LoadBinary(NiStream& kStream,
        NiAGDDataStream* pkDataStreams, unsigned int uiNumStreams, unsigned short usVertexCount) {
    ReadBytes(kStream, &m_uiDataBlockSize, sizeof(m_uiDataBlockSize));
    m_pucDataBlock = (unsigned char*)NiMalloc(m_uiDataBlockSize);
    m_bOwnData = true;

    // The block starts with the count of blocks and their offsets inside it.
    unsigned int uiNumBlocks;
    ReadBytes(kStream, &uiNumBlocks, sizeof(uiNumBlocks));

    unsigned int auiBlockOffsets[32];
    ReadBytes(kStream, auiBlockOffsets, uiNumBlocks * sizeof(unsigned int));

    for (unsigned int i = 0; i < uiNumBlocks; ++i) {
        unsigned int uiNumComps;
        ReadBytes(kStream, &uiNumComps, sizeof(uiNumComps));

        unsigned int auiCompArray[32];
        ReadBytes(kStream, auiCompArray, uiNumComps * sizeof(unsigned int));

        // This block's bytes start at its offset inside the packed data.
        unsigned char* pucBlockData = m_pucDataBlock + auiBlockOffsets[i];
        Reader* reader = kStream.reader;

        // The components describe one vertex each, so their total gives the stride.
        size_t uiTotalSize = 0;
        for (size_t k = 0; k < uiNumComps; ++k)
            uiTotalSize += auiCompArray[k];

        reader->written += reader->Read(pucBlockData, uiTotalSize * usVertexCount);
    }
}
}   // namespace f4m_141bd9bd0

// @f4 0x141bd9d90
#pragma push_macro("MAX_STREAM_COMP_ARRAY_SIZE")
namespace f4m_141bd9d90 {
// src: Gamebryo 2.6 CoreLibs/NiMain/NiAdditionalGeometryData.cpp + PC_PDB_2019 0x141bd9d90
// NiAdditionalGeometryData::NiAGDDataBlock::SaveBinary (PDB 1.10.155)

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(int iNumBytes);
    virtual size_t GetPosition() const;
    virtual size_t GetSize() const;
    virtual size_t ReadImpl(void* pvBuffer, size_t uiBytes);
    virtual size_t WriteImpl(const void* pvBuffer, size_t uiBytes);

    void Write(const void* pvBuffer, size_t uiBytes)
    {
        m_uiAbsoluteCurrentPos += WriteImpl(pvBuffer, uiBytes);
    }

    size_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char m_aucHeader[0x3a0];
    NiBinaryStream* m_pkOstr;
};

inline void NiStreamSaveBinary(NiStream& kStream, const unsigned int& uiValue)
{
    kStream.m_pkOstr->Write(&uiValue, 4);
}

inline void NiStreamSaveBinary(NiStream& kStream, const unsigned int* puiValues, unsigned int uiNumEls)
{
    kStream.m_pkOstr->Write(puiValues, uiNumEls * 4);
}

inline void NiBinaryStreamSave(NiBinaryStream& kOstr, const void* pvData, unsigned int uiNumEls,
    const unsigned int* puiComponentSizes, unsigned int uiNumComponents)
{
    size_t uiElementSize = 0;
    for (size_t ui = 0; ui < uiNumComponents; ui++)
        uiElementSize += puiComponentSizes[ui];
    kOstr.Write(pvData, uiElementSize * uiNumEls);
}

inline void NiStreamSaveBinary(NiStream& kStream, const void* pvData, unsigned int uiNumEls,
    const unsigned int* puiComponentSizes, unsigned int uiNumComponents)
{
    NiBinaryStreamSave(*kStream.m_pkOstr, pvData, uiNumEls, puiComponentSizes, uiNumComponents);
}

class NiAdditionalGeometryData
{
public:
    class NiAGDDataStream
    {
    public:
        void FillInByteSizeArray(unsigned int* puiArray, unsigned int& uiIndex, unsigned int uiMaxSize);

        unsigned char m_ucType;
        unsigned char m_ucUnitSize;
        unsigned char m_ucFlags;
        unsigned char m_ucStride;
        unsigned int m_uiBlockIndex;
        unsigned int m_uiBlockOffset;
    };

    class NiAGDDataBlock
    {
    public:
        void SaveBinary(NiStream& kStream, NiAGDDataStream* pkDataStreams, unsigned int uiNumStreams,
            unsigned short usVertexCount);

        unsigned int m_uiDataBlockSize;
        unsigned char* m_pucDataBlock;
    };
};

#define MAX_STREAM_COMP_ARRAY_SIZE 32

// src: PC_PDB_2019 0x141bd9d90
void NiAdditionalGeometryData::NiAGDDataBlock::SaveBinary(NiStream& kStream,
    NiAGDDataStream* pkDataStreams, unsigned int uiNumStreams, unsigned short usVertexCount)
{
    NiStreamSaveBinary(kStream, m_uiDataBlockSize);

    unsigned int auiCompArray[MAX_STREAM_COMP_ARRAY_SIZE];
    NiAGDDataStream* apkStreamArray[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int auiBlockOffsetIndices[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int auiBlockOffsets[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int uiEndIdx = 0;

    for (unsigned int ui = 0; ui < uiNumStreams; ui++)
    {
        apkStreamArray[uiEndIdx] = &pkDataStreams[ui];
        uiEndIdx++;
    }

    for (unsigned int uj = 0; uj < uiEndIdx; uj++)
    {
        NiAGDDataStream* pkCurStream = apkStreamArray[uj];
        NiAGDDataStream* pkNextStream;
        for (unsigned int uk = 0; uk < uj; uk++)
        {
            pkNextStream = apkStreamArray[uk];
            if (pkNextStream->m_uiBlockOffset > pkCurStream->m_uiBlockOffset)
            {
                apkStreamArray[uk] = pkCurStream;
                pkCurStream = pkNextStream;
            }
        }
        apkStreamArray[uj] = pkCurStream;
    }

    unsigned int uiNumBlocks = 1;
    if (uiEndIdx != 0)
    {
        auiBlockOffsetIndices[0] = 0;
        auiBlockOffsets[0] = 0;
        NiAGDDataStream* pkLastStreamStart = apkStreamArray[0];
        for (unsigned int ul = 1; ul < uiEndIdx; ul++)
        {
            if (apkStreamArray[ul]->m_uiBlockOffset >
                pkLastStreamStart->m_ucStride * usVertexCount + pkLastStreamStart->m_uiBlockOffset)
            {
                auiBlockOffsetIndices[uiNumBlocks] = ul;
                auiBlockOffsets[uiNumBlocks] = apkStreamArray[ul]->m_uiBlockOffset;
                uiNumBlocks++;
                pkLastStreamStart = apkStreamArray[ul];
            }
        }
    }
    auiBlockOffsetIndices[uiNumBlocks] = uiEndIdx;

    NiStreamSaveBinary(kStream, uiNumBlocks);
    NiStreamSaveBinary(kStream, auiBlockOffsets, uiNumBlocks);

    if (uiNumStreams != 0)
    {
        for (unsigned int um = 0; um < uiNumBlocks; um++)
        {
            unsigned int uiCompIndex = 0;
            unsigned int uiBlockStart = auiBlockOffsetIndices[um];
            unsigned int uiBlockEnd = auiBlockOffsetIndices[um + 1];
            for (unsigned int un = uiBlockStart; un < uiBlockEnd; un++)
            {
                apkStreamArray[un]->FillInByteSizeArray(auiCompArray, uiCompIndex,
                    MAX_STREAM_COMP_ARRAY_SIZE);
            }

            unsigned int uiNumComps = uiCompIndex;
            NiStreamSaveBinary(kStream, uiNumComps);
            NiStreamSaveBinary(kStream, auiCompArray, uiNumComps);

            void* pvBlockStart = m_pucDataBlock + apkStreamArray[uiBlockStart]->m_uiBlockOffset;

            NiStreamSaveBinary(kStream, pvBlockStart, usVertexCount, auiCompArray, uiNumComps);
        }
    }
}
}   // namespace f4m_141bd9d90
#pragma pop_macro("MAX_STREAM_COMP_ARRAY_SIZE")
