// src/f4staging/f4blk_142670000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <stdarg.h>
#include <cstdarg>
#include <stdint.h>

// @f4 0x142677000
namespace f4m_142677000 {
void FUN_142676f70(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142677000(void* apArg1, int apArg2)
{
    FUN_142676f70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142677000

// @f4 0x142677030
namespace f4m_142677030 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void FUN_14260f250(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t FUN_142682670(Input* input);
void* FUN_142679c70(uint32_t first, uint32_t second);
char FUN_142682e30(Input* input);
void FUN_1425fbba0(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_142677030(Owner* owner, void* output, Input* input, void* extra)
{
    FUN_14260f250(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = FUN_142682670(input);
    void* value = FUN_142679c70(first, second);
    if (FUN_142682e30(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        FUN_1425fbba0(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_142677030

// @f4 0x142677110
namespace f4m_142677110 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace EventLog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CollectLogDataFile
{
// src: PDB 1.10.155 0x142677110
Url BuildUrl(const char* signatureHash, const char* productId)
{
    Url url("/log/v3/collect_logdata");
    FUN_1426848d0(&url, "signature_hash", signatureHash);
    if (productId && *productId)
        FUN_1426848d0(&url, "product_id", productId);
    return url;
}
}
}
}
}   // namespace f4m_142677110

// @f4 0x142677360
namespace f4m_142677360 {
struct WideStringStorage
{
    wchar_t* begin;
    wchar_t* end;
    wchar_t* limit;
    size_t unk18;
    wchar_t inlineBuffer[1];

    ptrdiff_t capacity() const { return limit - begin; }
};

struct RequestStorage
{
    unsigned char unk00[0x22668];
    WideStringStorage text;
};

// src: inferred from the wide-character buffer and its capacity
const wchar_t* FUN_142677360(const RequestStorage* request)
{
    const WideStringStorage& text = request->text;
    return static_cast<size_t>(text.capacity()) > 0 ? text.begin : text.inlineBuffer;
}
}   // namespace f4m_142677360

// @f4 0x142677380
namespace f4m_142677380 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142677380() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142677380() const
{
    return current - start != 0;
}
}   // namespace f4m_142677380

// @f4 0x142677390
namespace f4m_142677390 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_142677390(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_142677390

// @f4 0x1426773b0
namespace f4m_1426773b0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_1426773b0(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1426773b0

// @f4 0x1426773c0
namespace f4m_1426773c0 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr13(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x13;
}
}   // namespace f4m_1426773c0

// @f4 0x1426773e0
namespace f4m_1426773e0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_1426773e0(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1426773e0

// @f4 0x1426773f0
namespace f4m_1426773f0 {
void FUN_1426774b0(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_1426773f0(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1426774b0(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426773f0

// @f4 0x142677420
namespace f4m_142677420 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_142683cf0 {
    char* first;
    char* last;
    char* end;
};
void FUN_142577820(int level, const char* file, const char* message);
void FUN_142598ad0(Bytes_142683cf0* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x14.
void FUN_142677420(Bytes_142683cf0* bytes, size_t count)
{
    if (count > 0x14) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142598ad0(bytes, count);
        }
    }
}
}   // namespace f4m_142677420

// @f4 0x1426774b0
namespace f4m_1426774b0 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426774b0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x14];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x13);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_142677420(DynFixedString_1426774b0* self, size_t needed);

int DynFixedString_1426774b0::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_142677420(this, neededSize + 1);
        }
        int written = FUN_14259bb30(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1426774b0

// @f4 0x142677590
namespace f4m_142677590 {
enum ResultClass {
    Success,
    TransportFailure,
    RequestFailure,
    HttpFailure
};

enum HttpErrorGroup {
    General,
    ClientError,
    ServerError
};

static inline unsigned __int64 makeResult(ResultClass category, HttpErrorGroup group, unsigned detail) {
    return (static_cast<unsigned __int64>(category) << 48) |
           (static_cast<unsigned>(group) << 16) | detail;
}

// src: REASONED from HTTP status codes and their encoded return categories
unsigned __int64 ClassifyHttpResult(int status, int transportResult) {
    switch (transportResult) {
    case -102: return makeResult(TransportFailure, General, 10);
    case -101: return makeResult(TransportFailure, General, 9);
    }

    switch (status) {
    case 400: return makeResult(HttpFailure, ClientError, 0);
    case 401: return makeResult(HttpFailure, ClientError, 1);
    case 403: return makeResult(HttpFailure, ClientError, 3);
    case 404: return makeResult(RequestFailure, General, 5);
    case 405: return makeResult(HttpFailure, ClientError, 5);
    case 406: return makeResult(HttpFailure, ClientError, 6);
    case 407: return makeResult(HttpFailure, ClientError, 7);
    case 408: return makeResult(HttpFailure, ClientError, 8);
    case 409: return makeResult(HttpFailure, ClientError, 9);
    case 429: return makeResult(HttpFailure, ClientError, 29);
    case 431: return makeResult(HttpFailure, ClientError, 31);
    case 500: return makeResult(HttpFailure, ServerError, 0);
    case 501: return makeResult(HttpFailure, ServerError, 1);
    case 502: return makeResult(HttpFailure, ServerError, 2);
    case 503: return makeResult(HttpFailure, ServerError, 3);
    case 504: return makeResult(HttpFailure, ServerError, 4);
    case 599: return makeResult(HttpFailure, ServerError, 99);
    }
    switch (status / 100) {
    case 2: return makeResult(Success, General, 0);
    case 4: return makeResult(RequestFailure, General, 0);
    case 5: return makeResult(RequestFailure, General, 1);
    default: return makeResult(TransportFailure, General, 0);
    }
}
}   // namespace f4m_142677590

// @f4 0x142677800
namespace f4m_142677800 {
bool FUN_142677800(uint64_t arg1)
{
    return (0xfff7000000000000ULL + arg1) <= 0xffffffffffffULL;
}
}   // namespace f4m_142677800

// @f4 0x142677820
namespace f4m_142677820 {
// Reports whether the value lies in one small tag range.  src: reasoned name
bool FUN_142677820(uint64_t value)
{
    return value - 1 > 0x9fffffffffffeull && value < 0xa000000000007ull;
}
}   // namespace f4m_142677820

// @f4 0x142677850
namespace f4m_142677850 {
extern "C" uint64_t FUN_1426779b0(uint32_t a);
extern "C" uint64_t FUN_142677590(uint32_t a, uint32_t b);

extern "C" uint64_t FUN_142677850(uint32_t a, uint32_t b)
{
    uint64_t r = FUN_1426779b0(a);
    if (r == 0x1000000000000ULL) {
        if (a == 0xcb) {
            return r;
        }
        return FUN_142677590(a, b);
    }
    return r;
}
}   // namespace f4m_142677850

// @f4 0x1426778a0
namespace f4m_1426778a0 {
// src: reasoned name (HttpStatusToResult). Battle.net HTTP layer: maps an HTTP status (203, 400, 401, 403, 404) and the request kind to a
// result code (category 0xC in the top bits); every other combination is handed to the generic mapper.

unsigned __int64 FUN_142677590(int aHttpStatus, int aContext);

unsigned __int64 HttpStatusToResult(int aHttpStatus, int aContext, int aRequestKind)
{
    switch (aHttpStatus)
    {
    case 203:
        switch (aRequestKind)
        {
        case 0:
        case 2:
        case 3:
            return 0x2000000000000ULL;
        case 1:
            return 0xC000000000007ULL;
        }
        break;
    case 400:
        switch (aRequestKind)
        {
        case 0:
            return 0xC000000000000ULL;
        case 1:
            return 0xC000000000004ULL;
        case 2:
            return 0xC000000000008ULL;
        case 3:
            return 0xC000000000009ULL;
        }
        break;
    case 401:
        switch (aRequestKind)
        {
        case 0:
        case 2:
        case 3:
            return 0xC000000000001ULL;
        case 1:
            return 0xC000000000005ULL;
        }
        break;
    case 403:
        switch (aRequestKind)
        {
        case 0:
        case 2:
        case 3:
            return 0xC000000000002ULL;
        case 1:
            return 0xC000000000006ULL;
        }
        break;
    case 404:
        return 0xC000000000003ULL;
    }
    return FUN_142677590(aHttpStatus, aContext);
}
}   // namespace f4m_1426778a0

// @f4 0x1426779a0
namespace f4m_1426779a0 {
unsigned __int64 __cdecl ClassifyHttpResult(int result, int code);

// src: reasoned tail-call wrapper for ClassifyHttpResult at 0x142677590
unsigned __int64 __cdecl ClassifyHttpResultThunk(int result, int code)
{
    return ClassifyHttpResult(result, code);
}
}   // namespace f4m_1426779a0

// @f4 0x1426779b0
namespace f4m_1426779b0 {
struct ServiceErrorMapper {
    uint64_t FUN_1426779b0(int error);
};

uint64_t ServiceErrorMapper::FUN_1426779b0(int error) {
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 200:
        case 20000:
        case 20100: result = 0; break;
        case 6001: result = (uint64_t(4) << 48) | 49; break;
        case 20302: result = (uint64_t(4) << 48) | 2; break;
        case 20301: result = (uint64_t(4) << 48) | 1; break;
        case 20300: result = (uint64_t(4) << 48) | 0; break;
        case 40000: result = (uint64_t(4) << 48) | 3; break;
        case 40001: result = (uint64_t(4) << 48) | 4; break;
        case 40002: result = (uint64_t(4) << 48) | 5; break;
        case 40003: result = (uint64_t(4) << 48) | 6; break;
        case 40004: result = (uint64_t(4) << 48) | 7; break;
        case 40005: result = (uint64_t(4) << 48) | 8; break;
        case 40100: result = (uint64_t(4) << 48) | 9; break;
        case 40101: result = (uint64_t(4) << 48) | 10; break;
        case 40103: result = (uint64_t(4) << 48) | 11; break;
        case 40104: result = (uint64_t(4) << 48) | 12; break;
        case 40105: result = (uint64_t(4) << 48) | 13; break;
        case 40106: result = (uint64_t(4) << 48) | 14; break;
        case 40107: result = (uint64_t(4) << 48) | 15; break;
        case 40108: result = (uint64_t(4) << 48) | 16; break;
        case 40109: result = (uint64_t(4) << 48) | 17; break;
        case 40110: result = (uint64_t(4) << 48) | 18; break;
        case 40111: result = (uint64_t(4) << 48) | 19; break;
        case 40112: result = (uint64_t(4) << 48) | 20; break;
        case 40113: result = (uint64_t(4) << 48) | 21; break;
        case 40114: result = (uint64_t(4) << 48) | 22; break;
        case 40300: result = (uint64_t(4) << 48) | 23; break;
        case 40500: result = (uint64_t(4) << 48) | 28; break;
        case 40402: result = (uint64_t(4) << 48) | 27; break;
        case 404:
        case 40401: result = (uint64_t(4) << 48) | 26; break;
        case 40400: result = (uint64_t(4) << 48) | 25; break;
        case 40301: result = (uint64_t(4) << 48) | 24; break;
        case 40900: result = (uint64_t(4) << 48) | 29; break;
        case 40929: result = (uint64_t(5) << 48) | 21; break;
        case 40901: result = (uint64_t(4) << 48) | 30; break;
        case 40910: result = (uint64_t(4) << 48) | 31; break;
        case 40911: result = (uint64_t(4) << 48) | 32; break;
        case 40912: result = (uint64_t(4) << 48) | 33; break;
        case 40913: result = (uint64_t(4) << 48) | 34; break;
        case 40914: result = (uint64_t(4) << 48) | 35; break;
        case 40915: result = (uint64_t(4) << 48) | 36; break;
        case 40916: result = (uint64_t(4) << 48) | 37; break;
        case 40917: result = (uint64_t(4) << 48) | 38; break;
        case 40918: result = (uint64_t(4) << 48) | 39; break;
        case 40919: result = (uint64_t(4) << 48) | 40; break;
        case 40920: result = (uint64_t(4) << 48) | 41; break;
        case 41200: result = (uint64_t(4) << 48) | 42; break;
        case 50001: result = (uint64_t(4) << 48) | 47; break;
        case 50000: result = (uint64_t(4) << 48) | 46; break;
        case 42900: result = (uint64_t(4) << 48) | 45; break;
        case 42202: result = (uint64_t(4) << 48) | 44; break;
        case 42201: result = (uint64_t(4) << 48) | 43; break;
        }
    }
    return result;
}
}   // namespace f4m_1426779b0

// @f4 0x142677ee0
namespace f4m_142677ee0 {
uint64_t FUN_142677ee0(void* unusedContext, int32_t code) {
    uint64_t result = 0x0001000000000000ULL;
    if (code != 0) {
        switch (code) {
        case 0x4269:
            result = 0x000b000000000001ULL;
            break;
        case 0x426a:
            result = 0x000b000000000002ULL;
            break;
        case 0x426b:
            result = 0x000b000000000003ULL;
            break;
        case 0x42cd:
            result = 0x000b000000000004ULL;
            break;
        case 0x42ce:
        case 0x4334:
        case 0x4397:
            result = 0x000b000000000005ULL;
            break;
        case 0x42cf:
            result = 0x000b000000000006ULL;
            break;
        case 0x42d0:
            result = 0x000b000000000007ULL;
            break;
        case 0x42d1:
        case 0x4332:
        case 0x4396:
            result = 0x000b000000000008ULL;
            break;
        case 0x42d2:
        case 0x4331:
        case 0x4395:
            result = 0x000b000000000009ULL;
            break;
        case 0x4333:
            result = 0x000b00000000000aULL;
            break;
        default:
            break;
        }
    }
    return result;
}
}   // namespace f4m_142677ee0
