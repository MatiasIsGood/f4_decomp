// src/f4staging/f4blk_141480000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string>
#include <memory>
#include <cstdlib>
#include <utility>

// @f4 0x141486020
namespace f4m_141486020 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141486020 (std::allocator_traits<allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError,Json::Reader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void FUN_141486020(void* _Al, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141486020

// @f4 0x141486080
namespace f4m_141486080 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141486080 (std::_Wrap_alloc<allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError,Json::Reader::StructuredError const & __ptr64>)
// Copy-constructs the error in place (placement new).
void FUN_141486080(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141486080

// @f4 0x141486200
namespace f4m_141486200 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141486200 (std::allocator_traits<allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError,Json::Reader::StructuredError>)
// Copy-constructs the error in place (placement new).
void FUN_141486200(void* _Al, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141486200

// @f4 0x141486360
namespace f4m_141486360 {
// src: PC_PDB_2019 0x141486360 (std::allocator_traits<std::allocator<std::string> >::construct<std::string, std::string&>)
// Copy-constructs a string in place (placement new).
void FUN_141486360(void* _Al, std::string* _Ptr, std::string& _V0)
{
    ::new ((void*)_Ptr) std::string(_V0);
}
}   // namespace f4m_141486360

// @f4 0x1414863b0
namespace f4m_1414863b0 {
// src: PC_PDB_2019 0x1414863b0 (std::_Wrap_alloc<std::allocator<std::string> >::construct<std::string, std::string const&>)
// Copy-constructs a string in place (placement new).
void FUN_1414863b0(void* allocator, std::string* _Ptr, const std::string& _V0)
{
    ::new ((void*)_Ptr) std::string(_V0);
}
}   // namespace f4m_1414863b0

// @f4 0x141486450
namespace f4m_141486450 {
struct StringBuffer141486450 {
    union {
        char buf[16];
        char* ptr;
    };
    size_t size;
    size_t capacity;
};

struct StringAllocator141486450 {
    void Construct_141486450(StringBuffer141486450* dst, StringBuffer141486450* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator141486450::Construct_141486450(StringBuffer141486450* dst, StringBuffer141486450* src)
{
    if (dst) {
        dst->capacity = 15;
        dst->size = 0;
        dst->buf[0] = 0;
        if (src->capacity < 16) {
            if (src->size + 1)
                memmove(dst->buf, src->buf, src->size + 1);
        } else {
            dst->ptr = src->ptr;
            src->ptr = 0;
        }
        dst->size = src->size;
        dst->capacity = src->capacity;
        src->capacity = 15;
        src->size = 0;
        src->buf[0] = 0;
    }
}
}   // namespace f4m_141486450

// @f4 0x1414864e0
namespace f4m_1414864e0 {
struct StringBuffer1414864e0 {
    union {
        char buf[16];
        char* ptr;
    };
    size_t size;
    size_t capacity;
};

struct StringAllocator1414864e0 {
    void Construct_1414864e0(StringBuffer1414864e0* dst, StringBuffer1414864e0* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator1414864e0::Construct_1414864e0(StringBuffer1414864e0* dst, StringBuffer1414864e0* src)
{
    if (dst) {
        dst->capacity = 15;
        dst->size = 0;
        dst->buf[0] = 0;
        if (src->capacity < 16) {
            if (src->size + 1)
                memmove(dst->buf, src->buf, src->size + 1);
        } else {
            dst->ptr = src->ptr;
            src->ptr = 0;
        }
        dst->size = src->size;
        dst->capacity = src->capacity;
        src->capacity = 15;
        src->size = 0;
        src->buf[0] = 0;
    }
}
}   // namespace f4m_1414864e0

// @f4 0x141486570
namespace f4m_141486570 {
struct StringBuffer141486570 {
    union {
        char buf[16];
        char* ptr;
    };
    size_t size;
    size_t capacity;
};

struct StringAllocator141486570 {
    void Construct(StringBuffer141486570* dst, StringBuffer141486570* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator141486570::Construct(StringBuffer141486570* dst, StringBuffer141486570* src)
{
    if (dst) {
        dst->capacity = 15;
        dst->size = 0;
        dst->buf[0] = 0;
        if (src->capacity < 16) {
            if (src->size + 1)
                memmove(dst->buf, src->buf, src->size + 1);
        } else {
            dst->ptr = src->ptr;
            src->ptr = 0;
        }
        dst->size = src->size;
        dst->capacity = src->capacity;
        src->capacity = 15;
        src->size = 0;
        src->buf[0] = 0;
    }
}
}   // namespace f4m_141486570

// @f4 0x141486600
namespace f4m_141486600 {
struct StringBuffer141486600 {
    union {
        char buf[16];
        char* ptr;
    };
    size_t size;
    size_t capacity;
};

struct StringAllocator141486600 {
    void Construct_141486600(StringBuffer141486600* dst, StringBuffer141486600* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator141486600::Construct_141486600(StringBuffer141486600* dst, StringBuffer141486600* src)
{
    if (dst) {
        dst->capacity = 15;
        dst->size = 0;
        dst->buf[0] = 0;
        if (src->capacity < 16) {
            if (src->size + 1)
                memmove(dst->buf, src->buf, src->size + 1);
        } else {
            dst->ptr = src->ptr;
            src->ptr = 0;
        }
        dst->size = src->size;
        dst->capacity = src->capacity;
        src->capacity = 15;
        src->size = 0;
        src->buf[0] = 0;
    }
}
}   // namespace f4m_141486600

// @f4 0x141486690
namespace f4m_141486690 {
struct StringBuffer141486690 {
    union {
        char buf[16];
        char* ptr;
    };
    size_t size;
    size_t capacity;
};

struct StringAllocator141486690 {
    void Construct_141486690(StringBuffer141486690* dst, StringBuffer141486690* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator141486690::Construct_141486690(StringBuffer141486690* dst, StringBuffer141486690* src)
{
    if (dst) {
        dst->capacity = 15;
        dst->size = 0;
        dst->buf[0] = 0;
        if (src->capacity < 16) {
            if (src->size + 1)
                memmove(dst->buf, src->buf, src->size + 1);
        } else {
            dst->ptr = src->ptr;
            src->ptr = 0;
        }
        dst->size = src->size;
        dst->capacity = src->capacity;
        src->capacity = 15;
        src->size = 0;
        src->buf[0] = 0;
    }
}
}   // namespace f4m_141486690

// @f4 0x141486720
namespace f4m_141486720 {
struct StringBuffer141486720 {
    union {
        char buf[16];
        char* ptr;
    };
    size_t size;
    size_t capacity;
};

struct StringAllocator141486720 {
    void Construct_141486720(StringBuffer141486720* dst, StringBuffer141486720* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator141486720::Construct_141486720(StringBuffer141486720* dst, StringBuffer141486720* src)
{
    if (dst) {
        dst->capacity = 15;
        dst->size = 0;
        dst->buf[0] = 0;
        if (src->capacity < 16) {
            if (src->size + 1)
                memmove(dst->buf, src->buf, src->size + 1);
        } else {
            dst->ptr = src->ptr;
            src->ptr = 0;
        }
        dst->size = src->size;
        dst->capacity = src->capacity;
        src->capacity = 15;
        src->size = 0;
        src->buf[0] = 0;
    }
}
}   // namespace f4m_141486720

// @f4 0x1414867d0
namespace f4m_1414867d0 {
// src: PC_PDB_2019 0x1414867d0

namespace Json { namespace OurReader {
class ErrorInfo { public: ErrorInfo(const ErrorInfo& other); };
} }

typedef Json::OurReader::ErrorInfo ErrorInfo;

void FUN_1414867d0(std::allocator<ErrorInfo>& alloc, ErrorInfo* dest, const ErrorInfo& src) {
    std::allocator_traits<std::allocator<ErrorInfo> >::construct<ErrorInfo, const ErrorInfo&>(alloc, dest, src);
}
}   // namespace f4m_1414867d0

// @f4 0x141486800
namespace f4m_141486800 {
// src: PC_PDB_2019 0x141486800

namespace Json { namespace OurReader {
class ErrorInfo { public: ErrorInfo(const ErrorInfo& other); };
} }

typedef Json::OurReader::ErrorInfo ErrorInfo;

void FUN_141486800(std::allocator<ErrorInfo>& alloc, ErrorInfo* dest, const ErrorInfo& src) {
    std::allocator_traits<std::allocator<ErrorInfo> >::construct<ErrorInfo, const ErrorInfo&>(alloc, dest, src);
}
}   // namespace f4m_141486800

// @f4 0x141486850
namespace f4m_141486850 {
// src: PC_PDB_2019 0x141486850

namespace Json { namespace Reader {
class ErrorInfo { public: ErrorInfo(const ErrorInfo& other); };
} }

typedef Json::Reader::ErrorInfo ErrorInfo;

void FUN_141486850(std::allocator<ErrorInfo>& alloc, ErrorInfo* dest, const ErrorInfo& src) {
    std::allocator_traits<std::allocator<ErrorInfo> >::construct<ErrorInfo, const ErrorInfo&>(alloc, dest, src);
}
}   // namespace f4m_141486850

// @f4 0x141486880
namespace f4m_141486880 {
// src: PC_PDB_2019 0x141486880

namespace Json { namespace Reader {
class ErrorInfo { public: ErrorInfo(const ErrorInfo& other); };
} }

typedef Json::Reader::ErrorInfo ErrorInfo;

void FUN_141486880(std::allocator<ErrorInfo>& alloc, ErrorInfo* dest, const ErrorInfo& src) {
    std::allocator_traits<std::allocator<ErrorInfo> >::construct<ErrorInfo, const ErrorInfo&>(alloc, dest, src);
}
}   // namespace f4m_141486880

// @f4 0x141486cc0
namespace f4m_141486cc0 {
namespace Json {
class Value {
public:
    class CZString {
    public:
        const char* ptr;
        unsigned int flags;
        ~CZString() { if (ptr && (flags & 3) == 1) std::free((void*)ptr); }
    };
    ~Value();
};
}
typedef std::pair<const Json::Value::CZString, Json::Value> JP;
// src: PC_PDB_2019 0x141486cc0
void FUN_141486cc0(void* al, JP* p)
{
    (void)al;
    p->~JP();
}
}   // namespace f4m_141486cc0

// @f4 0x141486d10
namespace f4m_141486d10 {
namespace Json {
class Value {
public:
    class CZString {
    public:
        const char* ptr;
        unsigned int flags;
        ~CZString() { if (ptr && (flags & 3) == 1) std::free((void*)ptr); }
    };
    ~Value();
};
}
typedef std::pair<const Json::Value::CZString, Json::Value> JP;
// src: PC_PDB_2019 0x141486d10
void FUN_141486d10(void* al, JP* p)
{
    (void)al;
    p->~JP();
}
}   // namespace f4m_141486d10

// @f4 0x141486d60
namespace f4m_141486d60 {
namespace Json {
class Value {
public:
    class CZString {
    public:
        const char* ptr;
        unsigned int flags;
        ~CZString() { if (ptr && (flags & 3) == 1) std::free((void*)ptr); }
    };
    ~Value();
};
}
typedef std::pair<const Json::Value::CZString, Json::Value> JP;
// src: PC_PDB_2019 0x141486d60
void FUN_141486d60(void* al, JP* p)
{
    (void)al;
    p->~JP();
}
}   // namespace f4m_141486d60

// @f4 0x141486db0
namespace f4m_141486db0 {
extern "C" void FUN_140003110(void* ptr);

struct String_141486db0 {
    uint64_t unk00;
    uint64_t unk08;
    char* data;
    uint64_t unk18;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void FUN_141486db0(void* unused, String_141486db0* self)
{
    if (self->capacity >= 0x10) {
        FUN_140003110(self->data);
    }
    self->capacity = 0xF;
    self->size = 0;
    *reinterpret_cast<char*>(&self->data) = 0;
}
}   // namespace f4m_141486db0

// @f4 0x141486df0
namespace f4m_141486df0 {
extern void FreeDefaultAlignedAllocation(void*);

// src: REASONED frees heap-backed string storage and restores the inline empty-string state.
void ClearInlineStringAt10(void*, uintptr_t* fields) {
    if (fields[5] >= 16) {
        FreeDefaultAlignedAllocation(reinterpret_cast<void*>(fields[2]));
    }
    fields[5] = 15;
    fields[4] = 0;
    reinterpret_cast<char*>(fields)[0x10] = 0;
}
}   // namespace f4m_141486df0

// @f4 0x141486e30
namespace f4m_141486e30 {
extern "C" void FUN_140003110(void* ptr);

struct String_141486db0 {
    uint64_t unk00;
    uint64_t unk08;
    char* data;
    uint64_t unk18;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void FUN_141486e30(void* unused, String_141486db0* self)
{
    if (self->capacity >= 0x10) {
        FUN_140003110(self->data);
    }
    self->capacity = 0xF;
    self->size = 0;
    *reinterpret_cast<char*>(&self->data) = 0;
}
}   // namespace f4m_141486e30

// @f4 0x141486e70
namespace f4m_141486e70 {
extern "C" void FUN_140003110(void* ptr);

struct String_141486db0 {
    uint64_t unk00;
    uint64_t unk08;
    char* data;
    uint64_t unk18;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void FUN_141486e70(void* unused, String_141486db0* self)
{
    if (self->capacity >= 0x10) {
        FUN_140003110(self->data);
    }
    self->capacity = 0xF;
    self->size = 0;
    *reinterpret_cast<char*>(&self->data) = 0;
}
}   // namespace f4m_141486e70

// @f4 0x141486eb0
namespace f4m_141486eb0 {
extern "C" void FUN_140003110(void* ptr);

struct String_141486db0 {
    uint64_t unk00;
    uint64_t unk08;
    char* data;
    uint64_t unk18;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void FUN_141486eb0(void* unused, String_141486db0* self)
{
    if (self->capacity >= 0x10) {
        FUN_140003110(self->data);
    }
    self->capacity = 0xF;
    self->size = 0;
    *reinterpret_cast<char*>(&self->data) = 0;
}
}   // namespace f4m_141486eb0

// @f4 0x141486ef0
namespace f4m_141486ef0 {
extern "C" void FUN_140003110(void* ptr);

struct String_141486db0 {
    uint64_t unk00;
    uint64_t unk08;
    char* data;
    uint64_t unk18;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void FUN_141486ef0(void* unused, String_141486db0* self)
{
    if (self->capacity >= 0x10) {
        FUN_140003110(self->data);
    }
    self->capacity = 0xF;
    self->size = 0;
    *reinterpret_cast<char*>(&self->data) = 0;
}
}   // namespace f4m_141486ef0

// @f4 0x141486f30
namespace f4m_141486f30 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void FUN_141486f30(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_141486f30

// @f4 0x141486f70
namespace f4m_141486f70 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void FUN_141486f70(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_141486f70

// @f4 0x141486fb0
namespace f4m_141486fb0 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void FUN_141486fb0(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_141486fb0

// @f4 0x141486ff0
namespace f4m_141486ff0 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void FUN_141486ff0(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_141486ff0
