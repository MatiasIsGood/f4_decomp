// src/f4staging/f4blk_141b80000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141b8f060
namespace f4m_141b8f060 {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block_145c08d50 {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block_145c08d50* DAT_145c08d50;

// src: reasoned; true when the address lies inside the global block. Name unknown.
bool FUN_141b8f060(const char* address)
{
    Block_145c08d50* block = DAT_145c08d50;
    return address >= block->begin && address < block->end;
}
}   // namespace f4m_141b8f060

// @f4 0x141b8f080
namespace f4m_141b8f080 {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block_145c08d50 {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block_145c08d50* DAT_145c08d50;

// src: reasoned; installs the global block and returns it. Name unknown.
Block_145c08d50* FUN_141b8f080(Block_145c08d50* block)
{
    DAT_145c08d50 = block;
    return block;
}
}   // namespace f4m_141b8f080

// @f4 0x141b8f090
namespace f4m_141b8f090 {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block_145c08d50 {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block_145c08d50* DAT_145c08d50;

// src: reasoned; installs the global block and returns it (a second setter). Name unknown.
Block_145c08d50* FUN_141b8f090(Block_145c08d50* block)
{
    DAT_145c08d50 = block;
    return block;
}
}   // namespace f4m_141b8f090

// @f4 0x141b8f0a0
namespace f4m_141b8f0a0 {
void* FUN_141b8f0a0(void* value)
{
    return value;
}
}   // namespace f4m_141b8f0a0

// @f4 0x141b8f0b0
namespace f4m_141b8f0b0 {
extern "C" {
extern void* DAT_145c08d50;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
}

struct TlsGuard_141b8f0b0 {
    uint32_t prev;
    TlsGuard_141b8f0b0(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~TlsGuard_141b8f0b0() { DAT_146a8c9c0 = prev; }
};

struct Pool_141b8f0b0 {
    uint64_t f00;
    uint8_t* f08;
    uint8_t* f10;
    uint8_t* f18;
    uint64_t f20;
    BSSpinLock lock;

    Pool_141b8f0b0* Init();
};

// Registers and allocates the global 24MB pool under TLS category 9.
// src: reasoned name
Pool_141b8f0b0* Pool_141b8f0b0::Init() {
    DAT_145c08d50 = this;
    f08 = 0;
    f10 = 0;
    f20 = 0;
    lock.owningThread = 0;
    lock.lockCount = 0;
    (void)lock;

    TlsGuard_141b8f0b0 guard(9);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    uint8_t* mem = static_cast<uint8_t*>(FUN_141b0efd0(DAT_1438cc980, 0x1800000, 0x80, true));
    f08 = mem;
    if (mem) {
        f10 = mem;
        f18 = mem + 0x1800000;
    }
    return this;
}
}   // namespace f4m_141b8f0b0

// @f4 0x141b8f1a0
namespace f4m_141b8f1a0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_145c08d50;

extern "C" void FUN_141b8f1a0(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, true);
    }
    DAT_145c08d50 = nullptr;
}
}   // namespace f4m_141b8f1a0

// @f4 0x141b8f1f0
namespace f4m_141b8f1f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145c08d50;
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

Object* FUN_141b8f1f0(Object* apArg1, int apArg2)
{
    void* value3 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        void* value2 = apArg1->m8;
        if (DAT_1438cce00 != 2)
        {
            void* value = apArg1->m8;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value2 = value;
        }
        FUN_141b0f2e0(DAT_1438cc980, value2, 1);
        value3 = value2;
    }
    DAT_145c08d50 = 0;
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
}   // namespace f4m_141b8f1f0

// @f4 0x141b8f330
namespace f4m_141b8f330 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_145c08d50;

extern "C" void FUN_141b8f330(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, true);
    }
    DAT_145c08d50 = nullptr;
}
}   // namespace f4m_141b8f330

// @f4 0x141b8f380
namespace f4m_141b8f380 {
extern unsigned char DAT_145c08d60[];
extern void* DAT_145c08d50;
void* FUN_141b8f0b0(void*);

void FUN_141b8f380()
{
    if (DAT_145c08d50 == 0)
    {
        DAT_145c08d50 = FUN_141b8f0b0(DAT_145c08d60);
    }
}
}   // namespace f4m_141b8f380

// @f4 0x141b8f3b0
namespace f4m_141b8f3b0 {
extern unsigned char DAT_145c08d60[];
extern void* DAT_145c08d50;
void* FUN_141b8f0b0(void*);

void FUN_141b8f3b0()
{
    if (DAT_145c08d50 == 0)
    {
        DAT_145c08d50 = FUN_141b8f0b0(DAT_145c08d60);
    }
}
}   // namespace f4m_141b8f3b0

// @f4 0x141b8f3e0
namespace f4m_141b8f3e0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_145c08d50;

extern "C" void FUN_141b8f3e0()
{
    void* p = DAT_145c08d50;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, true);
        }
        DAT_145c08d50 = nullptr;
    }
}
}   // namespace f4m_141b8f3e0

// @f4 0x141b8f450
namespace f4m_141b8f450 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_145c08d50;

extern "C" void FUN_141b8f450()
{
    void* p = DAT_145c08d50;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, true);
        }
        DAT_145c08d50 = nullptr;
    }
}
}   // namespace f4m_141b8f450

// @f4 0x141b8f500
namespace f4m_141b8f500 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" __declspec(dllimport) int __stdcall GetDiskFreeSpaceExA(const char* path, void* freeBytesAvailable, void* totalBytes, void* totalFreeBytes);
extern "C" void* DAT_142c17320;

extern "C" bool FUN_141b8f500(void* self, uint64_t* out)
{
    void* path = FUN_141b41fe0(reinterpret_cast<uint8_t*>(self) + 0x10);
    uint64_t freeBytesAvailable;
    int result = GetDiskFreeSpaceExA(static_cast<const char*>(path), &freeBytesAvailable, nullptr, nullptr);
    if (result != 0) {
        *out = freeBytesAvailable;
        return true;
    }
    return false;
}
}   // namespace f4m_141b8f500

// @f4 0x141b8f550
namespace f4m_141b8f550 {
extern "C" __declspec(dllimport) int __stdcall GetFileAttributesExA(const char* name, int infoLevel, void* info);

struct WIN32_FILE_ATTRIBUTE_DATA_141b8f550 {
    uint32_t dwFileAttributes;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t nFileSizeLow;
    uint32_t nFileSizeHigh;
};

extern "C" bool FUN_141b8f550(const char* name, uint32_t* outSize)
{
    WIN32_FILE_ATTRIBUTE_DATA_141b8f550 data;
    if (GetFileAttributesExA(name, 0, &data) != 0) {
        if ((data.dwFileAttributes & 0x10U) == 0) {
            *outSize = data.nFileSizeLow;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141b8f550

// @f4 0x141b8f590
namespace f4m_141b8f590 {
bool FUN_141b8f590(LPCSTR fileName)
{
    WIN32_FILE_ATTRIBUTE_DATA data;
    bool isDirectory = false;
    if (GetFileAttributesExA(fileName, GetFileExInfoStandard, &data))
    {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            isDirectory = true;
    }
    return isDirectory;
}
}   // namespace f4m_141b8f590

// @f4 0x141b8f5f0
namespace f4m_141b8f5f0 {
// Does nothing (an empty override or callback).
void FUN_141b8f5f0()
{
}
}   // namespace f4m_141b8f5f0

// @f4 0x141b8f600
namespace f4m_141b8f600 {
namespace BSResource
{
struct Info
{
    uint8_t ModifyTime[8];
    uint8_t CreateTime[8];
    uint64_t uiFileSize;
};

namespace CacheDrive
{
class Task
{
public:
    static bool InfoEqual(const Info& arLhs, const Info& arRhs);
};
}
}

extern "C" __declspec(dllimport) int __stdcall FileTimeToLocalFileTime(const void* lpFileTime, void* lpLocalFileTime);
extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const void* lpFileTime, void* lpSystemTime);

struct CacheDriveLocalSystemTime
{
    uint16_t wYear;
    uint16_t wMonth;
    uint16_t wDayOfWeek;
    uint16_t wDay;
    uint16_t wHour;
    uint16_t wMinute;
    uint16_t wSecond;
    uint16_t wMilliseconds;
};

// src: PC_PDB_2019 0x141b8f600
bool BSResource::CacheDrive::Task::InfoEqual(const BSResource::Info& arLhs, const BSResource::Info& arRhs)
{
    const BSResource::Info* rhs = &arRhs;
    uint8_t localTime[8];
    CacheDriveLocalSystemTime lhsTime;
    CacheDriveLocalSystemTime rhsTime;

    FileTimeToLocalFileTime(&arLhs.ModifyTime, localTime);
    FileTimeToSystemTime(localTime, &lhsTime);
    FileTimeToLocalFileTime(&rhs->ModifyTime, localTime);
    FileTimeToSystemTime(localTime, &rhsTime);

    if (lhsTime.wYear == rhsTime.wYear &&
        lhsTime.wMonth == rhsTime.wMonth &&
        lhsTime.wDay == rhsTime.wDay &&
        lhsTime.wHour == rhsTime.wHour &&
        lhsTime.wMinute == rhsTime.wMinute)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141b8f600

// @f4 0x141b8f6a0
namespace f4m_141b8f6a0 {
// Always false (a trivial override).
bool FUN_141b8f6a0()
{
    return false;
}
}   // namespace f4m_141b8f6a0

// @f4 0x141b8f6b0
namespace f4m_141b8f6b0 {
// Always false (a trivial override).
bool FUN_141b8f6b0()
{
    return false;
}
}   // namespace f4m_141b8f6b0

// @f4 0x141b8f6c0
namespace f4m_141b8f6c0 {
// Does nothing (an empty override or callback).
void FUN_141b8f6c0()
{
}
}   // namespace f4m_141b8f6c0

// @f4 0x141b8f880
namespace f4m_141b8f880 {
// src: PC_PDB_2019 0x141b8f880 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiTransform::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.

class NiTransform;

// src: PDB 1.10.155 (members, constructors, assignment, TransformPoint)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    void TransformPoint(const NiTransform& aTran, NiPoint3& aTransformedPoint) const;

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator*, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};

// src: PDB 1.10.155 (members)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, operator*)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const { return m_Rotate * pt * m_fScale + NiPoint3A(m_Translate); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The point taken through the transform: rotated, scaled, then moved.
void NiPoint3::TransformPoint(const NiTransform& aTran, NiPoint3& aTransformedPoint) const
{
    aTransformedPoint = aTran * *this;
}
}   // namespace f4m_141b8f880

// @f4 0x141b8f960
namespace f4m_141b8f960 {
struct Stream_141b8f960 {
    void** vtable;
    uint64_t unk08;
};

struct Writer_141b8f960 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Context_141b8f960 {
    uint8_t unk00[0x398];
    Stream_141b8f960* stream;
};

extern "C" uint64_t FUN_141b8f960(Writer_141b8f960* self, Context_141b8f960* ctx)
{
    Stream_141b8f960* stream = ctx->stream;
    uint64_t n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, self, 4);
    stream->unk08 += n;

    stream = ctx->stream;
    n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, reinterpret_cast<uint8_t*>(self) + 4, 4);
    stream->unk08 += n;

    stream = ctx->stream;
    n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, reinterpret_cast<uint8_t*>(self) + 8, 4);
    stream->unk08 += n;
    return n;
}
}   // namespace f4m_141b8f960

// @f4 0x141b8f9f0
namespace f4m_141b8f9f0 {
class DispatchInterface141b8f9f0_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141b8f9f0_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141b8f9f0_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141b8f9f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b8f9f0_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141b8f9f0_49*>(value5)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141b8f9f0_67*>(value9)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141b8f9f0

// @f4 0x141b8fd30
namespace f4m_141b8fd30 {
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
void NiBinaryStreamSave<float>(NiBinaryStream& stream, float* values, uint32_t count)
{
    uint32_t elementSize = sizeof(float);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141b8fd30

// @f4 0x141b8fd60
namespace f4m_141b8fd60 {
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

void FUN_141b8fd60(Object* object, uint64_t value)
{
    SubObject* subObject = object->unknown398;
    uint64_t result = subObject->unknown028(value, 4);
    subObject->total += result;
}
}   // namespace f4m_141b8fd60

// @f4 0x141b8fd90
namespace f4m_141b8fd90 {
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

    void FUN_141b8fd90(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::FUN_141b8fd90(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_141b8fd90

// @f4 0x141b8fdd0
namespace f4m_141b8fdd0 {
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x, y, z;
};

extern NiPoint3 DAT_145c08da0;      // NiPoint3::ZERO

class NiPoint4
{
public:
    __m128 m_pt;
};

class NiMatrix3
{
public:
    NiMatrix3(__m128 aRow0, __m128 aRow1, __m128 aRow2)
    {
        m_pEntry[0].m_pt = aRow0;
        m_pEntry[1].m_pt = aRow1;
        m_pEntry[2].m_pt = aRow2;
    }

    NiPoint4 m_pEntry[3];
};

// the identity rows (1,0,0,0) (0,1,0,0) (0,0,1,0)
extern const __m128 DAT_142c5aeb0;
extern const __m128 DAT_142c5aec0;
extern const __m128 DAT_142c5aed0;

class NiTransform
{
public:
    void MakeIdentity();

    NiMatrix3 m_Rotate;         // 0x00
    NiPoint3 m_Translate;       // 0x30
    float m_fScale;             // 0x3c
};

// src: PC_PDB_2019 0x141b8fdd0
void NiTransform::MakeIdentity()
{
    m_Rotate = NiMatrix3(DAT_142c5aeb0, DAT_142c5aec0, DAT_142c5aed0);
    m_Translate = DAT_145c08da0;
    m_fScale = 1.0f;
}
}   // namespace f4m_141b8fdd0

// @f4 0x141b8ff80
namespace f4m_141b8ff80 {
class NiTransform {
public:
    void TransformPoints(unsigned short count, const float* input, float* output) const;

private:
    float m_rotation[3][4];
    NiPoint3 m_translation;
    float m_scale;
};

// src: PC_PDB_2019 0x141b8ff80
void NiTransform::TransformPoints(unsigned short count, const float* input, float* output) const
{
    for (unsigned short i = 0; i < count; ++i, input += 3, output += 3) {
        output[0] = (input[0] * m_rotation[0][0] + input[1] * m_rotation[1][0] +
                     m_rotation[2][0] * input[2]) * m_scale + m_translation.x;
        output[1] = (input[1] * m_rotation[1][1] + m_rotation[0][1] * input[0] +
                     m_rotation[2][1] * input[2]) * m_scale + m_translation.y;
        output[2] = (input[1] * m_rotation[1][2] + input[0] * m_rotation[0][2] +
                     input[2] * m_rotation[2][2]) * m_scale + m_translation.z;
    }
}
}   // namespace f4m_141b8ff80
