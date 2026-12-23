// src/f4staging/f4blk_1422f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x1422fb110
namespace f4m_1422fb110 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Stream.cpp, StreamContext::ReadMatrix
// src: PC_PDB_2019 0x1422fb110

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

namespace Render {

template<class T> class Matrix2x4 {
public:
    T M[2][4];

    T& Sx()  { return M[0][0]; }
    T& Shx() { return M[0][1]; }
    T& Tx()  { return M[0][3]; }
    T& Shy() { return M[1][0]; }
    T& Sy()  { return M[1][1]; }
    T& Ty()  { return M[1][3]; }

    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }
};
typedef Matrix2x4<float> Matrix2F;

}

namespace GFx {

struct StreamContext
{
    const UByte* pData;
    UPInt        DataSize;
    UPInt        CurByteIndex;
    unsigned     CurBitIndex;

    unsigned ReadUInt(unsigned bitcount);
    int      ReadSInt(unsigned bitcount);
    bool     ReadUInt1();
    void     ReadMatrix(Render::Matrix2F* pm);
    void     Align();
};

inline void StreamContext::Align()
{
    if (CurBitIndex != 0)
        ++CurByteIndex;
    CurBitIndex = 0;
}

inline int StreamContext::ReadSInt(unsigned bitcount)
{
    int value = (int)ReadUInt(bitcount);

    if (value & (1 << (bitcount - 1)))
    {
        value |= -1 << bitcount;
    }

    return value;
}

inline bool StreamContext::ReadUInt1()
{
    unsigned v = pData[CurByteIndex] & (1 << (7 - CurBitIndex));
    ++CurBitIndex;
    if (CurBitIndex >= 8)
    {
        CurBitIndex = 0;
        ++CurByteIndex;
    }
    return v != 0;
}

void StreamContext::ReadMatrix(Render::Matrix2F* pm)
{
    Align();
    pm->SetIdentity();

    int hasScale = ReadUInt1();
    if (hasScale)
    {
        unsigned ScaleNbits = ReadUInt(5);
        pm->Sx() = ReadSInt(ScaleNbits) / 65536.0f;
        pm->Sy() = ReadSInt(ScaleNbits) / 65536.0f;
    }
    int hasRotate = ReadUInt1();
    if (hasRotate)
    {
        unsigned rotateNbits = ReadUInt(5);
        pm->Shy() = ReadSInt(rotateNbits) / 65536.0f;
        pm->Shx() = ReadSInt(rotateNbits) / 65536.0f;
    }

    int translateNbits = ReadUInt(5);
    if (translateNbits > 0)
    {
        pm->Tx() = (float)ReadSInt(translateNbits);
        pm->Ty() = (float)ReadSInt(translateNbits);
    }
}

}}
}   // namespace f4m_1422fb110

// @f4 0x1422fb350
namespace f4m_1422fb350 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        template<class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Rect : public RectData<T>
        {
        };
    }

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void ReadRect(Render::Rect<float>* pr);
            unsigned ReadUInt(unsigned bitcount);

            void Align() { UnusedBits = 0; }

            int ReadSInt(unsigned bitcount)
            {
                int value = int(ReadUInt(bitcount));
                if (value & (1 << (bitcount - 1)))
                    value |= -1 << bitcount;
                return value;
            }

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a SWF RECT record: a 5-bit field width, then xmin, xmax, ymin and ymax as signed fields of that width.
// src: PC_PDB_2019 0x1422fb350
void Scaleform::GFx::Stream::ReadRect(Render::Rect<float>* pr)
{
    Align();
    unsigned nbits = ReadUInt(5);
    pr->x1 = float(ReadSInt(nbits));
    pr->x2 = float(ReadSInt(nbits));
    pr->y1 = float(ReadSInt(nbits));
    pr->y2 = float(ReadSInt(nbits));
}
}   // namespace f4m_1422fb350

// @f4 0x1422fb440
namespace f4m_1422fb440 {
extern void FUN_1422fa590(uint64_t, uint64_t);

void FUN_1422fb440(int64_t argument1,uint8_t *argument2)
{
  uint8_t value1;

  *(uint8_t *)(argument1 + 0x29) = 0;
  if (*(int *)(argument1 + 0x50) - *(int *)(argument1 + 0x4c) < 1) {
    FUN_1422fa590((uint64_t)(argument1), (uint64_t)(1));
  }
  value1 = *(uint8_t *)((uint64_t)*(uint32_t *)(argument1 + 0x4c) + *(int64_t *)(argument1 + 0x60));
  *(uint32_t *)(argument1 + 0x4c) = *(uint32_t *)(argument1 + 0x4c) + 1;
  argument2[2] = value1;
  *(uint8_t *)(argument1 + 0x29) = 0;
  if (*(int *)(argument1 + 0x50) - *(int *)(argument1 + 0x4c) < 1) {
    FUN_1422fa590((uint64_t)(argument1), (uint64_t)(1));
  }
  value1 = *(uint8_t *)((uint64_t)*(uint32_t *)(argument1 + 0x4c) + *(int64_t *)(argument1 + 0x60));
  *(uint32_t *)(argument1 + 0x4c) = *(uint32_t *)(argument1 + 0x4c) + 1;
  argument2[1] = value1;
  *(uint8_t *)(argument1 + 0x29) = 0;
  if (*(int *)(argument1 + 0x50) - *(int *)(argument1 + 0x4c) < 1) {
    FUN_1422fa590((uint64_t)(argument1), (uint64_t)(1));
  }
  value1 = *(uint8_t *)((uint64_t)*(uint32_t *)(argument1 + 0x4c) + *(int64_t *)(argument1 + 0x60));
  *(uint32_t *)(argument1 + 0x4c) = *(uint32_t *)(argument1 + 0x4c) + 1;
  *argument2 = value1;
  argument2[3] = 0xff;
  return;
}
}   // namespace f4m_1422fb440

// @f4 0x1422fb4f0
namespace f4m_1422fb4f0 {
extern void FUN_1422fa590(uint64_t, uint64_t);
extern void FUN_1422fb440(void);

void FUN_1422fb4f0(int64_t argument1,int64_t argument2)
{
  uint8_t value1;

  FUN_1422fb440();
  *(uint8_t *)(argument1 + 0x29) = 0;
  if (*(int *)(argument1 + 0x50) - *(int *)(argument1 + 0x4c) < 1) {
    FUN_1422fa590((uint64_t)(argument1), (uint64_t)(1));
  }
  value1 = *(uint8_t *)((uint64_t)*(uint32_t *)(argument1 + 0x4c) + *(int64_t *)(argument1 + 0x60));
  *(uint32_t *)(argument1 + 0x4c) = *(uint32_t *)(argument1 + 0x4c) + 1;
  *(uint8_t *)(argument2 + 3) = value1;
  return;
}
}   // namespace f4m_1422fb4f0

// @f4 0x1422fb540
namespace f4m_1422fb540 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            long ReadS32();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian signed 32-bit value at the byte-aligned position.
// src: PC_PDB_2019 0x1422fb540
long Scaleform::GFx::Stream::ReadS32()
{
    UnusedBits = 0;
    EnsureBufferSize(4);
    UInt32 val = UInt32(pBuffer[Pos]) | (UInt32(pBuffer[Pos + 1]) << 8) | (UInt32(pBuffer[Pos + 2]) << 16) | (UInt32(pBuffer[Pos + 3]) << 24);
    Pos += 4;
    return long(val);
}
}   // namespace f4m_1422fb540

// @f4 0x1422fb5b0
namespace f4m_1422fb5b0 {
uint32_t FUN_1422fbc20();

uint32_t FUN_1422fb5b0(uint32_t unused, uint32_t bit)
{
    uint32_t mask = FUN_1422fbc20();
    uint8_t index = (uint8_t)(bit - 1);
    if (mask & (1u << index))
        mask |= 0xFFFFFFFFu << bit;
    return mask;
}
}   // namespace f4m_1422fb5b0

// @f4 0x1422fb5e0
namespace f4m_1422fb5e0 {
uint32_t FUN_1422fbd00();

uint32_t FUN_1422fb5e0(uint32_t unused, uint32_t bit)
{
    uint32_t mask = FUN_1422fbd00();
    uint8_t index = (uint8_t)(bit - 1);
    if (mask & (1u << index))
        mask |= 0xFFFFFFFFu << bit;
    return mask;
}
}   // namespace f4m_1422fb5e0

// @f4 0x1422fb900
namespace f4m_1422fb900 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    typedef size_t UPInt;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    };

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            char* ReadStringWithLength(MemoryHeap* pheap);

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a string preceded by its one-byte length into a new zero-terminated buffer from the given heap.
// src: PC_PDB_2019 0x1422fb900
char* Scaleform::GFx::Stream::ReadStringWithLength(MemoryHeap* pheap)
{
    int len = ReadU8();
    if (len <= 0)
        return 0;

    char* buffer = static_cast<char*>(pheap->Alloc(len + 1));
    int i;
    for (i = 0; i < len; i++)
        buffer[i] = ReadU8();
    buffer[i] = 0;
    return buffer;
}
}   // namespace f4m_1422fb900

// @f4 0x1422fb9f0
namespace f4m_1422fb9f0 {
extern void* DAT_142ee90a8;

namespace Scaleform
{
class String
{
public:
    struct InitStruct
    {
        void* vftable;
    };

    void Clear();
    void AssignString(const InitStruct& src, uint64_t size);

    uint64_t HeapTypeBits;
};

namespace GFx
{
class Stream
{
public:
    bool ReadStringWithLength(String* pstr);

private:
    bool PopulateBuffer(int size);

    inline uint8_t ReadU8()
    {
        Align();
        if (static_cast<int>(DataSize - Pos) < 1)
        {
            PopulateBuffer(1);
        }
        return pBuffer[Pos++];
    }

    inline void Align()
    {
        UnusedBits = 0;
    }

    uint64_t unk00[5];
    uint8_t CurrentByte;
    uint8_t UnusedBits;
    uint8_t unk2a[0x22];
    uint32_t Pos;
    uint32_t DataSize;
    uint32_t FilePos;
    bool ResyncFile;
    uint8_t* pBuffer;
};

struct StreamStringReader : String::InitStruct
{
    Stream* pStream;

    StreamStringReader(Stream* s)
    {
        vftable = &DAT_142ee90a8;
        pStream = s;
    }
};

// src: PC_PDB_2019 0x1422fb9f0
bool Stream::ReadStringWithLength(String* pstr)
{
    int len = ReadU8();
    if (len <= 0)
    {
        pstr->Clear();
        return false;
    }
    StreamStringReader sreader(this);
    pstr->AssignString(sreader, len);
    return true;
}
}
}
}   // namespace f4m_1422fb9f0

// @f4 0x1422fba80
namespace f4m_1422fba80 {
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace GFx {
class Stream;
}
}
namespace Scaleform {
namespace GFx {
class Stream {
public:
    int ReadToBuffer(unsigned char * pdestBuf, unsigned int sz);
};
}
}

uint8_t * FUN_142936d6e(uint8_t *, uint8_t *, uint64_t);

// src: PC_PDB_2019 0x1422fba80
int Scaleform::GFx::Stream::ReadToBuffer(unsigned char * pdestBuf, unsigned int sz)
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v1;
    uint32_t v2;
    int v3;
    uint32_t v4;

    v4 = 0;
    if (*(int *)(self + 0x50) == 0) {
        v2 = (uint32_t)((*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x20)))(*(int64_t **)(self + 0x20)));
        self[0x58] = (uint8_t)0x0;
        *(uint32_t *)(self + 0x54) = v2;
    }
    v1 = *(uint32_t *)(self + 0x4c);
    if (v1 < *(uint32_t *)(self + 0x50)) {
        v4 = *(uint32_t *)(self + 0x50) - v1;
        if (sz < v4) {
            v4 = sz;
        }
        FUN_142936d6e(pdestBuf,(uint8_t *)((uint64_t)v1 + *(int64_t *)(self + 0x60)),(uint64_t)v4);
        *(uint32_t *)(self + 0x4c) = *(int *)(self + 0x4c) + v4;
        sz = sz - v4;
        pdestBuf = pdestBuf + v4;
    }
    if (*(uint32_t *)(self + 0x4c) >= *(uint32_t *)(self + 0x50)) {
        *(uint64_t *)(self + 0x4c) = 0;
    }
    if (sz != 0) {
        v3 = (int)((**(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x50)) (*(int64_t **)(self + 0x20),pdestBuf,sz));
        *(int *)(self + 0x54) = *(int *)(self + 0x54) + v3;
        v4 = v4 + v3;
        if (v3 < (int)sz) {
            memset(pdestBuf + v3,0,sz - v3);
        }
    }
    return v4;
}
}   // namespace f4m_1422fba80

// @f4 0x1422fbb50
namespace f4m_1422fbb50 {
namespace Scaleform {
namespace GFx {

class Stream {
public:
    unsigned ReadUInt1();

private:
    bool PopulateBuffer(int size);

    void Align() { UnusedBits = 0; }

    uint8_t ReadU8() {
        Align();
        if ((int)DataSize - (int)Pos < 1) {
            PopulateBuffer(1);
        }
        return pBuffer[Pos++];
    }

    uint8_t pad00[0x28];
    uint8_t CurrentByte;
    uint8_t UnusedBits;
    uint8_t pad2a[0x22];
    unsigned Pos;
    unsigned DataSize;
    uint8_t pad54[0xc];
    uint8_t* pBuffer;
};

// src: PC_PDB_2019 0x1422fbb50
unsigned Stream::ReadUInt1() {
    unsigned value;
    if (UnusedBits == 0) {
        CurrentByte = ReadU8();
        UnusedBits = 7;
        value = CurrentByte >> 7;
        CurrentByte &= 0x7f;
    } else {
        UnusedBits--;
        value = CurrentByte >> UnusedBits;
        CurrentByte &= (1 << UnusedBits) - 1;
    }
    return value;
}

}
}
}   // namespace f4m_1422fbb50

// @f4 0x1422fbc20
namespace f4m_1422fbc20 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            unsigned ReadUInt(unsigned bitcount);

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads an unsigned value of the given number of bits, most significant bit first.
// src: PC_PDB_2019 0x1422fbc20
unsigned Scaleform::GFx::Stream::ReadUInt(unsigned bitcount)
{
    unsigned value = 0;
    int bitsNeeded = bitcount;
    while (bitsNeeded > 0)
    {
        if (UnusedBits)
        {
            if (bitsNeeded >= UnusedBits)
            {
                value |= (CurrentByte << (bitsNeeded - UnusedBits));
                bitsNeeded -= UnusedBits;
                UnusedBits = 0;
            }
            else
            {
                int remaining = int(UnusedBits - bitsNeeded);
                value |= CurrentByte >> remaining;
                CurrentByte &= ((1 << remaining) - 1);
                UnusedBits = UByte(remaining);
                bitsNeeded = 0;
            }
        }
        else
        {
            CurrentByte = ReadU8();
            UnusedBits = 8;
        }
    }
    return value;
}
}   // namespace f4m_1422fbc20

// @f4 0x1422fbd00
namespace f4m_1422fbd00 {
// src: PC_PDB_2019 0x1422fbd00

namespace Scaleform {
namespace GFx {

struct StreamContext
{
    const unsigned char* pData;
    unsigned __int64     DataSize;
    unsigned __int64     CurByteIndex;
    unsigned int         CurBitIndex;
    unsigned int ReadUInt(unsigned int bitcount);
};

} // namespace GFx
} // namespace Scaleform

extern const unsigned char DAT_142ee9128[];

unsigned int Scaleform::GFx::StreamContext::ReadUInt(unsigned int bitcount)
{
    unsigned v;
    unsigned mask = ((1 << (8 - CurBitIndex)) - 1);
    unsigned rshift;
    unsigned lastBitIndex = CurBitIndex + bitcount;
    switch (DAT_142ee9128[bitcount])
    {
    case 0: return 0;
    case 1: // 1 octet 1..8 bits
        if (lastBitIndex <= 8) // whole value fits in 1 bytes
        {
            v = pData[CurByteIndex] & mask;
            rshift = (8 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 2 bytes
            // and init rshift accordingly
            v = (unsigned(pData[CurByteIndex] & mask) << 8) |
                 unsigned(pData[CurByteIndex + 1]);
            ++CurByteIndex;
            rshift = (16 - lastBitIndex);
        }
        break;
    case 2: // 2 octets 9..16 bits
        if (lastBitIndex <= 16) // whole value fits in 2 bytes
        {
            v = ((unsigned(pData[CurByteIndex]) & mask) << 8) | unsigned(pData[CurByteIndex + 1]);
            ++CurByteIndex;
            rshift = (16 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 3 bytes
            // and init rshift accordingly
            v = (unsigned(pData[CurByteIndex] & mask) << 16) |
                (unsigned(pData[CurByteIndex + 1]) << 8) |
                 unsigned(pData[CurByteIndex + 2]);
            CurByteIndex += 2;
            rshift = (24 - lastBitIndex);
        }
        break;
    case 3: // 3 octets 17..24 bits
        if (lastBitIndex <= 24) // whole value fits in 3 bytes
        {
            v = (unsigned(pData[CurByteIndex] & mask) << 16) |
                (unsigned(pData[CurByteIndex + 1]) << 8) |
                 unsigned(pData[CurByteIndex + 2]);
            CurByteIndex += 2;
            rshift = (24 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 4 bytes
            // and init rshift accordingly
            v = (unsigned(pData[CurByteIndex] & mask) << 24) |
                (unsigned(pData[CurByteIndex + 1]) << 16) |
                (unsigned(pData[CurByteIndex + 2]) << 8) |
                 unsigned(pData[CurByteIndex + 3]);
            CurByteIndex += 3;
            rshift = (32 - lastBitIndex);
        }
        break;
    case 4: // 4 octets 25..32 bits
        if (lastBitIndex <= 32) // whole value fits in 4 bytes
        {
            v = (unsigned(pData[CurByteIndex] & mask) << 24) |
                (unsigned(pData[CurByteIndex + 1]) << 16) |
                (unsigned(pData[CurByteIndex + 2]) << 8) |
                 unsigned(pData[CurByteIndex + 3]);
            CurByteIndex += 3;
            rshift = (32 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 4 bytes
            v = (unsigned(pData[CurByteIndex] & mask) << 24) |
                (unsigned(pData[CurByteIndex + 1]) << 16) |
                (unsigned(pData[CurByteIndex + 2]) << 8) |
                 unsigned(pData[CurByteIndex + 3]);
            CurByteIndex += 4;

            // need to read 5th byte and take "extraBits" bits from it
            unsigned extraBits = (lastBitIndex - 32);
            v <<= extraBits;
            v |= unsigned(pData[CurByteIndex]) >> (8 - extraBits);

            // value is already shifted correctly.
            // just modify CurBitIndex and return
            CurBitIndex = extraBits;
            return v;
        }
        break;
    default: v = 0; rshift = 0; // only up to 32-bits values supported
    }
    if (rshift)
    {
        v >>= rshift;
        CurBitIndex = 8 - rshift;
    }
    else
    {
        ++CurByteIndex;
        CurBitIndex = 0;
    }
    return v;
}
}   // namespace f4m_1422fbd00

// @f4 0x1422fbf10
namespace f4m_1422fbf10 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            long ReadVS32();

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a variable-length signed value: 7 bits per byte, low bits first, sign-extended from bit 6 of the last byte.
// src: PC_PDB_2019 0x1422fbf10
long Scaleform::GFx::Stream::ReadVS32()
{
    UInt32 result = 0;
    unsigned shift = 0;
    UByte b;
    do
    {
        b = ReadU8();
        result |= UInt32(b & 0x7F) << shift;
        shift += 7;
    } while (shift < 32 && (b & 0x80));
    if (b & 0x40)
        return long(result) - (1L << shift);
    return long(result);
}
}   // namespace f4m_1422fbf10

// @f4 0x1422fbfa0
namespace f4m_1422fbfa0 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            unsigned long ReadVU32();

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a variable-length unsigned value: 7 bits per byte, low bits first, while the top bit is set.
// src: PC_PDB_2019 0x1422fbfa0
unsigned long Scaleform::GFx::Stream::ReadVU32()
{
    UInt32 result = 0;
    unsigned shift = 0;
    UByte b;
    do
    {
        b = ReadU8();
        result |= UInt32(b & 0x7F) << shift;
        shift += 7;
    } while (shift < 32 && (b & 0x80));
    return result;
}
}   // namespace f4m_1422fbfa0
