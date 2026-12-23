// src/f4staging/f4blk_141480000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <memory>
#include <string>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <map>
#include <new>

// @f4 0x1414850e0
namespace f4m_1414850e0 {
struct Tag_1414850e0
{
};

void* FUN_1414853d0(void* first, void* second, void* third, Tag_1414850e0* tagAddress, void* extra, Tag_1414850e0 tag);

// Forwards the three arguments to FUN_1414853d0 with an empty tag object.
void* FUN_1414850e0(void* self, void* first, void* second, void* third)
{
    Tag_1414850e0 tag;
    return FUN_1414853d0(first, second, third, &tag, 0, tag);
}
}   // namespace f4m_1414850e0

// @f4 0x141485120
namespace f4m_141485120 {
struct Tag
{
};
void FUN_141485460(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_141485120(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_141485460(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_141485120

// @f4 0x141485160
namespace f4m_141485160 {
struct Tag
{
};
void FUN_1414854f0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_141485160(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1414854f0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_141485160

// @f4 0x1414851a0
namespace f4m_1414851a0 {
struct Tag
{
};
void FUN_1414855b0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1414851a0(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1414855b0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1414851a0

// @f4 0x1414851f0
namespace f4m_1414851f0 {
uint64_t* FUN_1414851f0(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_1414851f0

// @f4 0x141485220
namespace f4m_141485220 {
uint64_t* FUN_141485220(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_141485220

// @f4 0x141485250
namespace f4m_141485250 {
uint64_t* FUN_141485250(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_141485250

// @f4 0x141485280
namespace f4m_141485280 {
void FUN_141485280(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_141485280

// @f4 0x141485310
namespace f4m_141485310 {
void FUN_141485310(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_141485310

// @f4 0x141485340
namespace f4m_141485340 {
namespace Json {
namespace Reader {

class ErrorInfo
{
public:
    int token_;
    unsigned char pad_[20];
    std::string message_;
    const char* extra_;

    ErrorInfo() {}
};

}
}

void FUN_1401d0fe0(void*, Json::Reader::ErrorInfo*);

struct Allocator_141485340 {
    void construct(Json::Reader::ErrorInfo* p) { ::new ((void*)p) Json::Reader::ErrorInfo(); }
    void destroy(Json::Reader::ErrorInfo* p) { FUN_1401d0fe0(this, p); }
};

void FUN_141485340(Json::Reader::ErrorInfo* first, int count,
                   Allocator_141485340& alloc, Json::Reader::ErrorInfo*,
                   std::_Nonscalar_ptr_iterator_tag)
{
    Json::Reader::ErrorInfo* next = first;
    try {
        for (; 0 < count; --count, ++first)
            alloc.construct(first);
    } catch (...) {
        for (; next != first; ++next)
            alloc.destroy(next);
        throw;
    }
}
}   // namespace f4m_141485340

// @f4 0x1414853a0
namespace f4m_1414853a0 {
void FUN_1414853a0(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_1414853a0

// @f4 0x1414853d0
namespace f4m_1414853d0 {
namespace Json { namespace OurReader {
struct StructuredError {
    unsigned __int64 a;
    unsigned __int64 b;
    std::string s;
    StructuredError() {}
    StructuredError(const StructuredError& o) : a(o.a), b(o.b) { s.assign(o.s, 0, (unsigned __int64)-1); }
    StructuredError(StructuredError&& o) : a(o.a), b(o.b) { s.assign(o.s, 0, (unsigned __int64)-1); }
};
}}
// src: PC_PDB_2019 0x1414853d0
template Json::OurReader::StructuredError* std::_Uninit_move<Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, std::allocator<Json::OurReader::StructuredError>, Json::OurReader::StructuredError>(Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, std::_Wrap_alloc<std::allocator<Json::OurReader::StructuredError> >&, Json::OurReader::StructuredError*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_1414853d0

// @f4 0x141485460
namespace f4m_141485460 {
namespace Json { namespace Reader {
struct StructuredError {
    unsigned __int64 a;
    unsigned __int64 b;
    std::string s;
    StructuredError() {}
    StructuredError(const StructuredError& o) : a(o.a), b(o.b) { s.assign(o.s, 0, (unsigned __int64)-1); }
    StructuredError(StructuredError&& o) : a(o.a), b(o.b) { s.assign(o.s, 0, (unsigned __int64)-1); }
};
}}
// src: PC_PDB_2019 0x141485460
template Json::Reader::StructuredError* std::_Uninit_move<Json::Reader::StructuredError*, Json::Reader::StructuredError*, std::allocator<Json::Reader::StructuredError>, Json::Reader::StructuredError>(Json::Reader::StructuredError*, Json::Reader::StructuredError*, Json::Reader::StructuredError*, std::_Wrap_alloc<std::allocator<Json::Reader::StructuredError> >&, Json::Reader::StructuredError*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_141485460

// @f4 0x1414855b0
namespace f4m_1414855b0 {
namespace Json {
class PathArgument {
public:
    std::string key;
    unsigned int line;
    unsigned int column;
    PathArgument() {}
    PathArgument(const PathArgument& o) : key(o.key), line(o.line), column(o.column) {}
};
}
// src: PC_PDB_2019 0x1414855b0
template Json::PathArgument* std::_Uninit_move<Json::PathArgument*, Json::PathArgument*, std::allocator<Json::PathArgument>, Json::PathArgument>(Json::PathArgument*, Json::PathArgument*, Json::PathArgument*, std::_Wrap_alloc<std::allocator<Json::PathArgument> >&, Json::PathArgument*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_1414855b0

// @f4 0x141485640
namespace f4m_141485640 {
uint64_t* FUN_141485640(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_141485640

// @f4 0x141485670
namespace f4m_141485670 {
uint64_t* FUN_141485670(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_141485670

// @f4 0x1414856a0
namespace f4m_1414856a0 {
uint64_t* FUN_1414856a0(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_1414856a0

// @f4 0x1414856d0
namespace f4m_1414856d0 {
uint64_t* FUN_1414856d0(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_1414856d0

// @f4 0x141485700
namespace f4m_141485700 {
void FUN_141485700(uint64_t* dest, uint64_t count)
{
    while (count != 0) {
        *dest = 0;
        ++dest;
        --count;
    }
}
}   // namespace f4m_141485700

// @f4 0x141485730
namespace f4m_141485730 {
void FUN_141485730(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_141485730

// @f4 0x141485760
namespace f4m_141485760 {
void FUN_141485760(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_141485760

// @f4 0x141485790
namespace f4m_141485790 {
struct Tag
{
};
void FUN_1414852b0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_141485790(void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1414852b0(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_141485790

// @f4 0x1414857b0
namespace f4m_1414857b0 {
struct Tag
{
};
void FUN_141485340(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1414857b0(void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_141485340(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_1414857b0

// @f4 0x1414857d0
namespace f4m_1414857d0 {
uint64_t* FUN_1414857d0(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_1414857d0

// @f4 0x141485800
namespace f4m_141485800 {
struct Tag
{
};
void FUN_1414853d0(void* apA, void* apB, void* apC, void* apD, void* apE, Tag aTag);

void FUN_141485800(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1414853d0(apA, apB, apC, apD, 0, kTag);
}
}   // namespace f4m_141485800

// @f4 0x141485820
namespace f4m_141485820 {
// FUN_141485820: passes its four arguments on to FUN_141485460 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_141485820 {
};

void FUN_141485460(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_141485820 a_tag);

void FUN_141485820(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_141485820 tag;
    FUN_141485460(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_141485820

// @f4 0x141485840
namespace f4m_141485840 {
// FUN_141485840: passes its four arguments on to FUN_1414854f0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_141485840 {
};

void FUN_1414854f0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_141485840 a_tag);

void FUN_141485840(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_141485840 tag;
    FUN_1414854f0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_141485840

// @f4 0x141485860
namespace f4m_141485860 {
// FUN_141485860: passes its four arguments on to FUN_1414855b0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_141485860 {
};

void FUN_1414855b0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_141485860 a_tag);

void FUN_141485860(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_141485860 tag;
    FUN_1414855b0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_141485860

// @f4 0x141485a80
namespace f4m_141485a80 {
namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            CZString(const CZString& other);
            ~CZString();

            bool operator<(const CZString& other) const;

            const char* cstr_;
            int index_;
        };

        Value(const Value& other);
        ~Value();

        void* value_;
        int type_;
    };
}

typedef std::pair<const Json::Value::CZString, Json::Value> JsonPair;

// src: PC_PDB_2019 0x141485a80 (std::_Wrap_alloc<...>::construct).
// Placement-constructs a JSON map node's key and value from an existing pair.
void FUN_141485a80(void* /*this*/, JsonPair* _Ptr, JsonPair& _V0)
{
    ::new ((void*)_Ptr) JsonPair(_V0);
}
}   // namespace f4m_141485a80

// @f4 0x141485b20
namespace f4m_141485b20 {
namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            CZString(const CZString& other);
            ~CZString();

            bool operator<(const CZString& other) const;

            const char* cstr_;
            int index_;
        };

        Value(const Value& other);
        ~Value();

        void* value_;
        int type_;
    };
}

typedef std::pair<const Json::Value::CZString, Json::Value> JsonPair;

// Placement-constructs a JSON map node's key and value from an existing pair.
// src: PC_PDB_2019 0x141485b20
void FUN_141485b20(void* /*allocator*/, JsonPair* _Ptr, JsonPair& _V0)
{
    ::new ((void*)_Ptr) JsonPair(_V0);
}
}   // namespace f4m_141485b20

// @f4 0x141485c10
namespace f4m_141485c10 {
namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            CZString(const CZString& other);
            ~CZString();
            const char* cstr_;
            int index_;
        };
        Value(const Value& other);
        char data[0x28];
    };
}

typedef std::pair<const Json::Value::CZString, Json::Value> ObjectPair;
typedef std::pair<Json::Value::CZString, Json::Value> ObjectPairMovable;
typedef std::allocator<std::_Tree_node<ObjectPair, void*> > NodeAlloc;

namespace std
{
    template <class Allocator>
    struct allocator_traits;

    template <>
    struct allocator_traits<NodeAlloc>
    {
        template <class U, class V>
        static void construct(NodeAlloc& _Al, ObjectPair* _Ptr, V&& _V0);
    };

    // src: PC_PDB_2019 0x141485c10
    template <>
    void allocator_traits<NodeAlloc>::construct<ObjectPair, ObjectPairMovable>(NodeAlloc& _Al, ObjectPair* _Ptr, ObjectPairMovable&& _V0)
    {
        ::new ((void*)_Ptr) ObjectPair(_V0.first, _V0.second);
    }
}
}   // namespace f4m_141485c10

// @f4 0x141485c60
namespace f4m_141485c60 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485c60 (std::_Wrap_alloc<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void FUN_141485c60(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485c60

// @f4 0x141485cc0
namespace f4m_141485cc0 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485cc0 (allocator<Json::OurReader::StructuredError>::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void FUN_141485cc0(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485cc0

// @f4 0x141485d20
namespace f4m_141485d20 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485d20 (std::allocator_traits<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void FUN_141485d20(void* _Al, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485d20

// @f4 0x141485d80
namespace f4m_141485d80 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485d80 (std::_Wrap_alloc<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError const & __ptr64>)
// Copy-constructs the error in place (placement new).
void FUN_141485d80(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485d80

// @f4 0x141485de0
namespace f4m_141485de0 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485de0 (std::allocator_traits<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError const & __ptr64>)
// Copy-constructs the error in place (placement new).
void FUN_141485de0(void* _Al, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485de0

// @f4 0x141485e40
namespace f4m_141485e40 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485e40 (std::_Wrap_alloc<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>)
// Copy-constructs the error in place (placement new).
void FUN_141485e40(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485e40

// @f4 0x141485ea0
namespace f4m_141485ea0 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485ea0 (allocator<Json::OurReader::StructuredError>::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>)
// Copy-constructs the error in place (placement new).
void FUN_141485ea0(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485ea0

// @f4 0x141485f00
namespace f4m_141485f00 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485f00 (std::allocator_traits<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>)
// Copy-constructs the error in place (placement new).
void FUN_141485f00(void* _Al, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485f00

// @f4 0x141485f60
namespace f4m_141485f60 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485f60 (std::_Wrap_alloc<allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError,Json::Reader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void FUN_141485f60(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485f60
