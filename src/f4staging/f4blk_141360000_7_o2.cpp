// src/f4staging/f4blk_141360000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141367710
namespace f4m_141367710 {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* FUN_14038ad70(Result* result, uint32_t value, const Source* source);
uint32_t FUN_1407ed300(void* object, uint32_t value, int32_t combined);

Result* FUN_141367710(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = FUN_14038ad70(result, value, source);
    result->unknown000 = FUN_1407ed300(object, value, combined);
    return result;
}
}   // namespace f4m_141367710

// @f4 0x141367790
namespace f4m_141367790 {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* FUN_14038ad70(Result* result, uint32_t value, const Source* source);
uint32_t FUN_1407ed300(void* object, uint32_t value, int32_t combined);

Result* FUN_141367790(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = FUN_14038ad70(result, value, source);
    result->unknown000 = FUN_1407ed300(object, value, combined);
    return result;
}
}   // namespace f4m_141367790

// @f4 0x1413677f0
namespace f4m_1413677f0 {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* FUN_14038ad70(Result* result, uint32_t value, const Source* source);
uint32_t FUN_1407ed300(void* object, uint32_t value, int32_t combined);

Result* FUN_1413677f0(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = FUN_14038ad70(result, value, source);
    result->unknown000 = FUN_1407ed300(object, value, combined);
    return result;
}
}   // namespace f4m_1413677f0

// @f4 0x141367850
namespace f4m_141367850 {
struct LookupTable;

LookupTable* FUN_14038ad70();
int32_t FUN_1407ed300(LookupTable* table, uint32_t category, int32_t key);

struct LookupResult
{
    int32_t index;
};

LookupResult* FUN_141367850(LookupResult* result, uint32_t category, const int8_t* encodedKey)
{
    int32_t key = encodedKey[1] * 256 + encodedKey[0];
    LookupTable* table = FUN_14038ad70();
    result->index = FUN_1407ed300(table, category, key);
    return result;
}
}   // namespace f4m_141367850

// @f4 0x1413678b0
namespace f4m_1413678b0 {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* FUN_14038ad70(Result* result, uint32_t value, const Source* source);
uint32_t FUN_1407ed300(void* object, uint32_t value, int32_t combined);

Result* FUN_1413678b0(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = FUN_14038ad70(result, value, source);
    result->unknown000 = FUN_1407ed300(object, value, combined);
    return result;
}
}   // namespace f4m_1413678b0

// @f4 0x141367920
namespace f4m_141367920 {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* FUN_14038ad70(Result* result, uint32_t value, const Source* source);
uint32_t FUN_1407ed300(void* object, uint32_t value, int32_t combined);

Result* FUN_141367920(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = FUN_14038ad70(result, value, source);
    result->unknown000 = FUN_1407ed300(object, value, combined);
    return result;
}
}   // namespace f4m_141367920

// @f4 0x141367990
namespace f4m_141367990 {
struct Table141367990;

struct Handle141367990 {
    Handle141367990(uint32_t handleValue) : value(handleValue) {}

    uint32_t value;
};

Table141367990* FUN_14038ad70();
uint32_t FUN_1407ed300(Table141367990* table, uint32_t id, int32_t code);

// Looks up the entry for an id and a two-letter code.
Handle141367990 FUN_141367990(uint32_t id, const char* code)
{
    int32_t packed = (code[1] << 8) + code[0];
    return Handle141367990(FUN_1407ed300(FUN_14038ad70(), id, packed));
}
}   // namespace f4m_141367990

// @f4 0x141367bd0
namespace f4m_141367bd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141367bd0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141367bd0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141367bd0

// @f4 0x141367bf0
namespace f4m_141367bf0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141367bf0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141367bf0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141367bf0

// @f4 0x141367c10
namespace f4m_141367c10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141367c10();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141367c10()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141367c10

// @f4 0x141367c30
namespace f4m_141367c30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141367c30();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141367c30()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141367c30

// @f4 0x141367c50
namespace f4m_141367c50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141367c50();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141367c50()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141367c50

// @f4 0x141367c70
namespace f4m_141367c70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141367c70();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141367c70()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141367c70

// @f4 0x141367c90
namespace f4m_141367c90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141367c90();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141367c90()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141367c90
