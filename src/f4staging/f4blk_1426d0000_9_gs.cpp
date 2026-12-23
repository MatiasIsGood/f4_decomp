// src/f4staging/f4blk_1426d0000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <type_traits>
#include <utility>

// @f4 0x1426d94c0
namespace f4m_1426d94c0 {
namespace bnet
{
    // src: reasoned names based on HTTP response logging
    struct Request
    {
        virtual void Reserved0() = 0;
        virtual void Reserved1() = 0;
        virtual void Reserved2() = 0;
        virtual void Reserved3() = 0;
        virtual void Reserved4() = 0;
        virtual void Reserved5() = 0;
        virtual void Reserved6() = 0;
        virtual uint64_t GetRequestId() const = 0;

        std::aligned_storage<0x215c0, 8>::type requestState;
        unsigned char failed;
    };

    struct ResponseInfo
    {
        int result;
        int status;
    };

    struct ResponseBody
    {
        const char* text;
        size_t length;
    };

    struct ResponseLogger
    {
        std::aligned_storage<0x48, 8>::type loggerState;
        const Request* request;

        void FUN_1426d94c0(const ResponseInfo& response, const char* headers, const ResponseBody& body);
    };

    // src: reasoned name based on inline storage for header text
    struct HeaderText
    {
        char* heapData;
        const char* heapEnd;
        const char* heapCapacityEnd;
        size_t inlineLength;
        char inlineText[128];
    };

    struct HeaderValue
    {
        const char* text;
        size_t length;
    };
}

extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern void (*DAT_1465a34c0)(void*);
extern const char DAT_143078530[];
extern const char DAT_143078560[];

size_t FUN_14259b740(const char* text);
int FUN_14259b790(const char* left, const char* right, size_t length);
void FUN_1425ee650(int level, const char* format, ...);
const bnet::HeaderValue* FUN_142682c10(const bnet::ResponseInfo& response, const char* name);
const bnet::HeaderText* FUN_142697170(const bnet::HeaderValue& value, bnet::HeaderText& text);

// src: reasoned identification as the HTTP response logger
void bnet::ResponseLogger::FUN_1426d94c0(const ResponseInfo& response, const char* headers,
                                        const ResponseBody& body)
{
    const Request* activeRequest = request;
    uint64_t requestId = static_cast<uint64_t>(-1);
    if (activeRequest) {
        requestId = activeRequest->GetRequestId();
    }

    int status = response.status;
    if (status == 0 && activeRequest) {
        if (activeRequest->failed) {
            status = 500;
        }
    }

    if (DAT_1465a22c8) {
        int logLevel = DAT_1438b09d4;
        if (logLevel <= 2 && DAT_1438b09d8 >= 0) {
            FUN_1425ee650(2, "Response received (%I64u): HTTP %d", requestId, status);
            logLevel = DAT_1438b09d4;
        }
        if (DAT_1465a22c8 && logLevel <= 1 && DAT_1438b09d8 >= 1) {
            FUN_1425ee650(1, DAT_143078530, headers);
        }
    }

    const HeaderValue* contentType = FUN_142682c10(response, "Content-Type");
    if (!contentType) {
        contentType = FUN_142682c10(response, "content-type");
    }
    if (contentType) {
        HeaderValue value = *contentType;
        const size_t headerLength = value.length;
        const char* const jsonType = "application/json";
        const size_t jsonLength = FUN_14259b740(jsonType);
        HeaderText text;
        const size_t valueLength = headerLength;
        const HeaderText* converted = FUN_142697170(value, text);
        const char* data = converted->heapData;
        char* const allocation = text.heapData;
        const size_t& comparisonLength = std::min(valueLength, jsonLength);
        if (converted->heapCapacityEnd == data) {
            data = converted->inlineText;
        }
        size_t compareLength;
        if (allocation) {
            compareLength = comparisonLength;
            DAT_1465a34c0(allocation);
        } else {
            compareLength = comparisonLength;
        }
        if (compareLength == jsonLength && FUN_14259b790(data, jsonType, compareLength) == 0) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 2 && DAT_1438b09d8 >= 1) {
                FUN_1425ee650(2, DAT_143078560, requestId, static_cast<int>(body.length), body.text);
            }
            return;
        }
    }

    if (DAT_1465a22c8 && DAT_1438b09d4 <= 2 && DAT_1438b09d8 >= 1) {
        const int maxLength = 1024;
        const int bodyLength = static_cast<int>(body.length);
        FUN_1425ee650(2, DAT_143078560, requestId, std::min(bodyLength, maxLength), body.text);
    }
}
}   // namespace f4m_1426d94c0

// @f4 0x1426d9d30
namespace f4m_1426d9d30 {
struct Block_1425fed30;
struct Record_1425febf0;
struct FixedString_1426a90a0;
void FUN_1425df600(Block_1425fed30*);
void FUN_1425a90e0(FixedString_1426a90a0*);
void FUN_1425fed30(Block_1425fed30*, const Block_1425fed30*);
void FUN_1425febf0(Record_1425febf0*, const Record_1425febf0*);
void FUN_1425df560(Record_1425febf0*);

struct Block_1425fed30 {
    unsigned __int64 storage[0x100];
    Block_1425fed30(const Block_1425fed30& other) { FUN_1425fed30(this, &other); }
    ~Block_1425fed30() { FUN_1425df600(this); }
};
struct Record_1425febf0 {
    unsigned __int64 storage[0x26];
    Record_1425febf0(const Record_1425febf0& other) { FUN_1425febf0(this, &other); }
    ~Record_1425febf0() { FUN_1425df560(this); }
};

struct OptionalUInt_1425fee50 {
    unsigned int value;
    bool present;
    OptionalUInt_1425fee50(const OptionalUInt_1425fee50& other) : present(other.present) {
        if (other.present) value = other.value;
    }
    ~OptionalUInt_1425fee50() { if (present) present = false; }
};

struct FixedString_1426a90a0 {
    unsigned __int64 storage[9];
    FixedString_1426a90a0(FixedString_1426a90a0&&);
    ~FixedString_1426a90a0() { FUN_1425a90e0(this); }
};
namespace bnet { namespace _impl {
    template<class T> class StdAllocator;
    namespace _detail {
        template<class T, int N, int A, int B, class Alloc>
        class FixedString {
        public:
            FixedString(FixedString&&);
            ~FixedString();
        private:
            T* begin;
            T* end;
            T* capacityEnd;
            size_t length;
            T inlineData[N];
        };
    }
}}
typedef bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> > LastString;

struct CompositeRecord_1426d9d30 {
    CompositeRecord_1426d9d30(const Block_1425fed30& src, OptionalUInt_1425fee50 opt, Record_1425febf0 rec,
        FixedString_1426a90a0&& a, FixedString_1426a90a0&& b, LastString&& c);
    Block_1425fed30 block;
    Record_1425febf0 record;
    OptionalUInt_1425fee50 option;
    FixedString_1426a90a0 first, second;
    LastString last;
};

CompositeRecord_1426d9d30::CompositeRecord_1426d9d30(const Block_1425fed30& src, OptionalUInt_1425fee50 opt, Record_1425febf0 rec,
    FixedString_1426a90a0&& a, FixedString_1426a90a0&& b, LastString&& c)
    : block(src), record(rec), option(opt), first(std::move(a)),
      second(std::move(b)), last(std::move(c))
{}
}   // namespace f4m_1426d9d30
