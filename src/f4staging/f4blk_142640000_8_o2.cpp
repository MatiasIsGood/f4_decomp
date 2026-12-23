// src/f4staging/f4blk_142640000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <algorithm>

// @f4 0x142648020
namespace f4m_142648020 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (FUN_142648820) is not in the symbol map, so the buffer size is unknown.
class FixedWString_142648020
{
public:
    FixedWString_142648020(const FixedWString_142648020& that);

private:
    void FUN_142648820(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[1];            // 0x20
};

FixedWString_142648020::FixedWString_142648020(const FixedWString_142648020& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    FUN_142648820(that.c_str(), that.length());
}
}   // namespace f4m_142648020

// @f4 0x1426480b0
namespace f4m_1426480b0 {
// src: PDB 1.10.155 0x1426480b0
// Constructor: zero the fixed header, point the write cursor at the start,
// then append the initial text.


extern void FUN_1426487b0(void* self, const wchar_t* text);

template <typename T>
class StdAllocator {
public:
    ~StdAllocator() { m_empty = 0; }

private:
    int m_empty;
};

class FUN_1426480b0 {
public:
    FUN_1426480b0(const wchar_t* text);

private:
    wchar_t* m_data;                   // 0x00
    wchar_t* m_end;                    // 0x08
    wchar_t* m_limit;                  // 0x10
    wchar_t* m_capacity;               // 0x18
    unsigned short m_length;           // 0x20
    StdAllocator<wchar_t> m_allocator; // 0x22
};

FUN_1426480b0::FUN_1426480b0(const wchar_t* text)
{
    memset(this, 0, 0x22);
    m_end = m_data;
    FUN_1426487b0(this, text);
}
}   // namespace f4m_1426480b0

// @f4 0x142648100
namespace f4m_142648100 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (FUN_142648820) is not in the symbol map, so the buffer size is unknown.
class FixedWString_142648100
{
public:
    FixedWString_142648100(const FixedWString_142648100& that);

private:
    void FUN_142648820(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[1];            // 0x20
};

FixedWString_142648100::FixedWString_142648100(const FixedWString_142648100& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    FUN_142648820(that.c_str(), that.length());
}
}   // namespace f4m_142648100

// @f4 0x142648190
namespace f4m_142648190 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (FUN_142648820) is not in the symbol map, so the buffer size is unknown.
class FixedWString_142648190
{
public:
    FixedWString_142648190(const FixedWString_142648190& that);

private:
    void FUN_142648820(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[1];            // 0x20
};

FixedWString_142648190::FixedWString_142648190(const FixedWString_142648190& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    FUN_142648820(that.c_str(), that.length());
}
}   // namespace f4m_142648190

// @f4 0x142648220
namespace f4m_142648220 {
struct FieldRegion
{
    volatile uint64_t f0; // +0x00
    volatile uint64_t f8; // +0x08
    volatile uint64_t f10; // +0x10
    volatile uint64_t f18; // +0x18
    volatile uint16_t f20; // +0x20
};

void FUN_1425e6d40(__int64);
void FUN_142648820(__int64, __int64, __int64);

__int64 FUN_142648220(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 dest = a0;
    __int64 source = a1;
    FieldRegion* field;
    try
    {
        try
        {
            FUN_1425e6d40(a0);
        }
        catch (...)
        {
            throw;
        }
        *(uint64_t*)((uint8_t*)dest + 8) = 0;
        *(uint64_t*)((uint8_t*)dest + 0x10) = 0;
        *((uint8_t*)dest + 0x18) = 0;
        field = (FieldRegion*)((uint8_t*)dest + 0x20);
        field->f0 = 0;
        field->f8 = 0;
        field->f10 = 0;
        field->f18 = 0;
        field->f20 = 0;
        field->f8 = field->f0;
        uint64_t third = *(uint64_t*)((uint8_t*)source + 0x38);
        uint64_t begin = *(uint64_t*)((uint8_t*)source + 0x20);
        int64_t end = *(int64_t*)((uint8_t*)source + 0x30);
        int64_t half = (end - (int64_t)begin) >> 1;
        uint64_t data = (half != 0) ? begin : (uint64_t)((uint8_t*)source + 0x40);
        FUN_142648820((__int64)field, (__int64)data, (__int64)third);
    }
    catch (...)
    {
        FUN_1425e6d40((__int64)dest);
        field->f0 = 0;
        (void)a2;
        throw;
    }
    return dest;
}
}   // namespace f4m_142648220

// @f4 0x142648370
namespace f4m_142648370 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void FUN_142648370(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_142648370

// @f4 0x1426483a0
namespace f4m_1426483a0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426483a0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426483a0

// @f4 0x1426483d0
namespace f4m_1426483d0 {
// A wide string with a small inline buffer: heap storage when capacity is non-zero.  src: reasoned name
struct WideText {
    wchar_t* begin;
    char unknown008[0x8];
    wchar_t* capacityEnd;
    size_t length;
    wchar_t inlineBuffer[1];

    const wchar_t* Data() const { return (size_t)(capacityEnd - begin) > 0 ? begin : inlineBuffer; }
};

// A buffer that text is written into.  src: reasoned name
struct TextWriter {
    wchar_t* base;
    wchar_t* cursor;
    char unknown010[0x8];
    size_t written;
    uint16_t pending;

    TextWriter& FUN_1426483d0(const WideText& text);
};

void FUN_142648820(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::FUN_1426483d0(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    FUN_142648820(this, text.Data(), length);
    return *this;
}
}   // namespace f4m_1426483d0

// @f4 0x142648420
namespace f4m_142648420 {
// A wide string with a small inline buffer: heap storage when capacity is non-zero.  src: reasoned name
struct WideText {
    wchar_t* begin;
    char unknown008[0x8];
    wchar_t* capacityEnd;
    size_t length;
    wchar_t inlineBuffer[1];

    const wchar_t* Data() const { return (size_t)(capacityEnd - begin) > 0 ? begin : inlineBuffer; }
};

// A buffer that text is written into.  src: reasoned name
struct TextWriter {
    wchar_t* base;
    wchar_t* cursor;
    char unknown010[0x8];
    size_t written;
    uint16_t pending;

    TextWriter& FUN_142648420(const WideText& text);
};

void FUN_142648820(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::FUN_142648420(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    FUN_142648820(this, text.Data(), length);
    return *this;
}
}   // namespace f4m_142648420

// @f4 0x142648470
namespace f4m_142648470 {
__int64 FUN_14259b740(const void* apString);
void FUN_142648b60(void* apThis, const void* apString, __int64 aiLength);

void* FUN_142648470(void* apThis, const void* apString)
{
	FUN_142648b60(apThis, apString, FUN_14259b740(apString) + 1);
	return apThis;
}
}   // namespace f4m_142648470

// @f4 0x1426484b0
namespace f4m_1426484b0 {
// A wide string with a small inline buffer: heap storage when capacity is non-zero.  src: reasoned name
struct WideText {
    wchar_t* begin;
    char unknown008[0x8];
    wchar_t* capacityEnd;
    size_t length;
    wchar_t inlineBuffer[1];

    const wchar_t* Data() const { return (size_t)(capacityEnd - begin) > 0 ? begin : inlineBuffer; }
};

// A buffer that text is written into.  src: reasoned name
struct TextWriter {
    wchar_t* base;
    wchar_t* cursor;
    char unknown010[0x8];
    size_t written;
    uint16_t pending;

    TextWriter& FUN_1426484b0(const WideText& text);
};

void FUN_142648820(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::FUN_1426484b0(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    FUN_142648820(this, text.Data(), length);
    return *this;
}
}   // namespace f4m_1426484b0

// @f4 0x142648500
namespace f4m_142648500 {
// Returns the length of a zero-terminated string.  src: reasoned name
extern "C" size_t FUN_14259b740(const char* text);
// Assigns a character range to the string object.  src: reasoned name
extern "C" void FUN_142648b60(void* self, const char* text, size_t size);

// Assigns a zero-terminated string to the object and returns the object.
// src: reasoned name
void* FUN_142648500(void* self, const char* text)
{
    size_t length = FUN_14259b740(text);
    FUN_142648b60(self, text, length + 1);
    return self;
}
}   // namespace f4m_142648500

// @f4 0x142648540
namespace f4m_142648540 {
// A UTF-16 string with a small inline buffer: it uses its heap range when one is set, the inline buffer otherwise.
struct InlineWString {
    // copies the other string: starts empty on the inline buffer, then appends its characters

    unsigned __int64 Capacity() const { unsigned __int64 uiCap = pEnd - pBegin; return uiCap; }
    bool IsHeap() const { return Capacity() > 0; }
    const unsigned short* Data() const
    {
        if (IsHeap()) {
            return pBegin;
        }
        return Buffer;
    }
    InlineWString(const InlineWString& arOther) : uiLength(0)
    {
        Buffer[0] = 0;
        pCurrent = pBegin;
        const unsigned __int64 uiCount = arOther.uiLength;
        FUN_142648820(arOther.Data(), uiCount);
    }
    void FUN_142648820(const unsigned short* apData, unsigned __int64 auiCount);

    unsigned short* pBegin;
    unsigned short* pCurrent;
    unsigned short* pEnd;
    unsigned __int64 uiLength;
    unsigned short Buffer[0x30];
};

struct FUN_142648540_Owner {
    FUN_142648540_Owner(const FUN_142648540_Owner& arOther);

    void* pFirst;
    void* pSecond;
    void* pThird;
    bool bFlag;
    InlineWString Text;
};

// FUN_142648540: the copy constructor of the owner.
FUN_142648540_Owner::FUN_142648540_Owner(const FUN_142648540_Owner& arOther)
    : pSecond(0), pThird(0), bFlag(false), Text(arOther.Text)
{
}
}   // namespace f4m_142648540

// @f4 0x1426485a0
namespace f4m_1426485a0 {
void FUN_1426487b0(void* apThis);

void* FUN_1426485a0(void* apThis)
{
	FUN_1426487b0(apThis);
	return apThis;
}
}   // namespace f4m_1426485a0

// @f4 0x1426485c0
namespace f4m_1426485c0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 48;
    }

    void FUN_1426485c0(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[49];
};

void FixedString::FUN_1426485c0(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426485c0

// @f4 0x1426487b0
namespace f4m_1426487b0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b760(const char* str);
void FUN_14261f610(void* self, const char* src, size_t count);
}

void FUN_1426487b0(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b760(src);
    FUN_14261f610(self, src, len);
}
}   // namespace f4m_1426487b0

// @f4 0x142648820
namespace f4m_142648820 {
// Logging switches and the category tag the string code reports under.
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const uint8_t DAT_1430383c0;
extern const char DAT_14303b180[];

void FUN_142577820(int level, const void* category, const char* message, ...);

// A wide string with room for 49 characters in place; longer contents move to a heap block.
struct FixedString49
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x31];

    // Whether messages of this level are written.
    static bool ShouldLog(int level)
    {
        return DAT_1465a22c8 != 0 && DAT_1438b09d4 <= level && DAT_1438b09d8 >= 0;
    }

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x31 - 1;
    }
};

// The heap-growth routine is shared by every string size; it is declared on the FixedString128 layout, whose header
// fields this string shares.
struct FixedString128;
void FUN_142610b40(FixedString128* string, size_t capacity);

// Appends count characters from source.
void FUN_142648820(FixedString49* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && FixedString49::ShouldLog(4))
                    FUN_142577820(4, &DAT_1430383c0, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                FUN_142610b40(reinterpret_cast<FixedString128*>(string), newLength + 1);
                if (!onHeap)
                {
                    if (FixedString49::ShouldLog(4))
                        FUN_142577820(4, &DAT_1430383c0, DAT_14303b180);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && FixedString49::ShouldLog(4))
    {
        return FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142648820

// @f4 0x142648b20
namespace f4m_142648b20 {
uint64_t FUN_14259b740(void* source);
uint64_t FUN_142648b60(void* object, void* source, uint64_t count);

uint64_t FUN_142648b20(void* object, void* source)
{
    uint64_t count = FUN_14259b740(source);
    return FUN_142648b60(object, source, count + 1);
}
}   // namespace f4m_142648b20

// @f4 0x142648d00
namespace f4m_142648d00 {
extern "C" void* (*DAT_1465a34b8)(unsigned __int64 auiSize);

// Allocates a length-prefixed copy of a UTF-16 string: a byte count header, the characters and a terminator.
struct FUN_142648d00_Owner {
    wchar_t* FUN_142648d00(const wchar_t* apString);
};

wchar_t* FUN_142648d00_Owner::FUN_142648d00(const wchar_t* apString)
{
    const unsigned __int64 uiLength = wcslen(apString);
    unsigned short* pBlock = (unsigned short*)DAT_1465a34b8(uiLength * 2 + 6);
    const unsigned short uiBytes = (unsigned short)(uiLength * 2);
    pBlock[0] = uiBytes;
    pBlock[1] = uiBytes >> 8;
    for (unsigned __int64 i = 0; i < uiLength; ++i) {
        pBlock[2 + i] = apString[i];
    }
    pBlock[2 + uiLength] = 0;
    return (wchar_t*)(pBlock + 2);
}
}   // namespace f4m_142648d00

// @f4 0x142648db0
namespace f4m_142648db0 {
struct WideTextBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    std::vector<wchar_t> heap;
    size_t length;
    wchar_t buffer[32];

    const wchar_t* GetText() const;
};

// src: PC_PDB_2019 0x142648db0
const wchar_t* WideTextBuffer::GetText() const
{
    if (heap.capacity() > 0)
        return &heap[0];
    return buffer;
}
}   // namespace f4m_142648db0

// @f4 0x142648dd0
namespace f4m_142648dd0 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr30(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x30;
}
}   // namespace f4m_142648dd0

// @f4 0x142648df0
namespace f4m_142648df0 {
// Reasoned: the last index of a 16-bit array (begin at 0x00, end at 0x10), or 0x30 when empty.
struct FUN_142648df0_Array
{
    int64_t FUN_142648df0() const;

    uint16_t* begin; // 0x00
    uint64_t  unk08;
    uint16_t* end;   // 0x10
};

int64_t FUN_142648df0_Array::FUN_142648df0() const
{
    int64_t count = end - begin;
    if (count)
        return count - 1;
    return 0x30;
}
}   // namespace f4m_142648df0

// @f4 0x142648e70
namespace f4m_142648e70 {
struct GUID
{
    uint32_t data1;
    uint16_t data2;
    uint16_t data3;
    uint8_t data4[8];
};

extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const GUID& clsid, void* outer, unsigned long context,
                                                                 const GUID& iid, void** object);
extern "C" __declspec(dllimport) long __stdcall CoSetProxyBlanket(void* proxy, unsigned long authnService,
                                                                  unsigned long authzService, wchar_t* serverName,
                                                                  unsigned long authnLevel, unsigned long impLevel,
                                                                  void* authInfo, unsigned long capabilities);

struct IWbemServices;

struct IWbemLocator
{
    virtual long QueryInterface(const GUID& iid, void** object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long ConnectServer(wchar_t* networkResource, wchar_t* user, wchar_t* password, wchar_t* locale,
                               long securityFlags, wchar_t* authority, void* context, IWbemServices** services);
};

struct WmiQuery
{
    void* unk00;
    IWbemLocator* locator;
    IWbemServices* services;
};

extern const GUID DAT_14306ecf0;
extern const GUID DAT_14306ed50;
extern const wchar_t DAT_143058718[];
extern void (*DAT_1465a34c0)(void* memory);

wchar_t* FUN_142648d00(WmiQuery* query, const wchar_t* text);

unsigned char FUN_142648e70(WmiQuery* query)
{
    if (CoCreateInstance(DAT_14306ecf0, 0, 1, DAT_14306ed50, (void**)&query->locator) < 0 || !query->locator)
        return false;

    wchar_t* path = FUN_142648d00(query, DAT_143058718);
    long result = query->locator->ConnectServer(path, 0, 0, 0, 0, 0, 0, &query->services);
    DAT_1465a34c0(path - 2);
    if (result < 0 || !query->services)
        return false;

    return CoSetProxyBlanket(query->services, 10, 0, 0, 3, 3, 0, 0) >= 0;
}
}   // namespace f4m_142648e70

// @f4 0x142648fb0
namespace f4m_142648fb0 {
extern "C" __declspec(dllimport) int __stdcall lstrlenW(const wchar_t* apString);

struct VariantValue
{
    uint16_t vt;
    uint16_t reserved[3];
    union
    {
        int32_t lVal;
        wchar_t* bstrVal;
    };
};

struct VariantReader
{
    bool FUN_142648fb0(const VariantValue& arValue, const void*& arpData, uint32_t& arSize) const;
};

bool VariantReader::FUN_142648fb0(const VariantValue& arValue, const void*& arpData, uint32_t& arSize) const
{
    switch (arValue.vt)
    {
    case 0:
    case 1:
        return false;
    case 3:
        arpData = &arValue.lVal;
        arSize = 4;
        return true;
    case 8:
        arpData = arValue.bstrVal;
        arSize = lstrlenW(arValue.bstrVal) * 2;
        return true;
    }
    return false;
}
}   // namespace f4m_142648fb0
