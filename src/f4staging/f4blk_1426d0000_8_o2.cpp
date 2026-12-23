// src/f4staging/f4blk_1426d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <algorithm>

// @f4 0x1426d8080
namespace f4m_1426d8080 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426d8080

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142691140(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426d8080(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_142691140(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142691140(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142691140(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142691140(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426d8080

// @f4 0x1426d8290
namespace f4m_1426d8290 {
struct CallContext_1426d8290 {
    const char* name;         
    void* object;             
    uint64_t* errorCode;      
    void* errorContext;       
};

struct JsonValue_1426d8290 {
    uint64_t unk00;           
    uint64_t unk08;           
};

struct MediaResult_1426d8290 {
    int32_t mediaId;          
    uint8_t unk04[4];         
    uint64_t unk08;           
    uint8_t unk10[0xe0];      
    uint64_t unkF0;           
};

extern const char DAT_1430782b0[];
extern const char DAT_143053828[];
extern const char DAT_1430782c8[];
extern const char DAT_143078304[];
extern const char DAT_14306a278[];
extern const char DAT_142ec6cc8[];

bool FUN_1426de890(CallContext_1426d8290* context, const char* key, int64_t* value, int flags);
void FUN_142694bc0(void* errorContext, const char* format, ...);
int FUN_1426a0030(void* object, const char* key, JsonValue_1426d8290* value);
void FUN_1426c97c0(JsonValue_1426d8290* value, uint64_t* out);
void FUN_1426d7e50(JsonValue_1426d8290* value, uint64_t* out);

void FUN_1426d8290(void* object, MediaResult_1426d8290* result, uint64_t* errorCode, void* errorContext)
{
    CallContext_1426d8290 context = { DAT_1430782b0, object, errorCode, errorContext };
    *errorCode = 0;

    int64_t value = 0;
    if (!FUN_1426de890(&context, DAT_143053828, &value, 0))
        return;

    if (value < 0) {
        *errorCode = 0x2000000000006ULL;
        FUN_142694bc0(errorContext, DAT_1430782c8, value);
        return;
    }

    result->mediaId = (int32_t)value;

    JsonValue_1426d8290 parsed = { 0, 0 };
    if (FUN_1426a0030(object, DAT_143078304, &parsed) == 0) {
        FUN_1426c97c0(&parsed, &result->unk08);
    } else {
        FUN_142694bc0(errorContext, DAT_14306a278, DAT_1430782b0, DAT_143078304);
        *errorCode = 0x2000000000005ULL;
        return;
    }

    parsed.unk00 = 0;
    parsed.unk08 = 0;
    if (FUN_1426a0030(object, DAT_142ec6cc8, &parsed) == 0) {
        FUN_1426d7e50(&parsed, &result->unkF0);
    } else {
        FUN_142694bc0(errorContext, DAT_14306a278, DAT_1430782b0, DAT_142ec6cc8);
        *errorCode = 0x2000000000005ULL;
        return;
    }
}
}   // namespace f4m_1426d8290

// @f4 0x1426d83e0
namespace f4m_1426d83e0 {
struct Result_1426d83e0
{
    uint64_t status;
};

struct ConvertInfo_1426d83e0
{
    uint8_t name[0x30];
    uint8_t type[0x30];
    uint32_t currencyId;
    uint8_t pad64[4];
    uint8_t externalId[0x30];
};

struct JsonContext_1426d83e0
{
    const char* objectName;
    void* json;
    Result_1426d83e0* result;
    void* reporter;
};

struct JsonValue_1426d83e0
{
    uint64_t data0;
    uint64_t data1;
    JsonContext_1426d83e0 context;
};

extern const char DAT_143078388[1];
extern const char DAT_1430783a0[1];
extern const char DAT_1430783b0[1];
extern const char DAT_143067f18[1];
extern const char DAT_1430783c0[1];
extern const char DAT_143067f28[1];
extern const char DAT_14306a278[1];

extern "C" void FUN_142694bc0(void* reporter, const char* format, ...);
extern "C" int FUN_1426a0030(void* json, const char* key, JsonValue_1426d83e0* value);
extern "C" void FUN_1426d7da0(JsonValue_1426d83e0* value, void* target);
extern "C" bool FUN_1426de890(JsonContext_1426d83e0* context, const char* key, uint64_t* out, int defaultValue);
extern "C" void FUN_1426c9710(JsonValue_1426d83e0* value, void* target);

void FUN_1426d83e0(void* json, ConvertInfo_1426d83e0* info, Result_1426d83e0* result, void* reporter)
{
    JsonValue_1426d83e0 value;
    value.context.objectName = DAT_143078388;
    value.context.json = json;
    value.context.result = result;
    value.context.reporter = reporter;
    value.data0 = 0;
    value.data1 = 0;

    if (FUN_1426a0030(json, DAT_1430783a0, &value) == 0)
    {
        FUN_1426d7da0(&value, info->name);

        value.data0 = 0;
        value.data1 = 0;
        if (FUN_1426a0030(json, DAT_1430783b0, &value) == 0)
        {
            FUN_1426d7da0(&value, (uint8_t*)info + 0x30);

            uint64_t currencyId = 0;
            if (FUN_1426de890(&value.context, DAT_143067f18, &currencyId, 0))
            {
                if ((int64_t)currencyId < 0)
                {
                    result->status = 0x2000000000006ULL;
                    FUN_142694bc0(reporter, DAT_1430783c0, (int64_t)currencyId);
                }
                else
                {
                    info->currencyId = (uint32_t)currencyId;

                    value.data0 = 0;
                    value.data1 = 0;
                    if (FUN_1426a0030(json, DAT_143067f28, &value) == 0)
                    {
                        FUN_1426c9710(&value, (uint8_t*)info + 0x68);
                        result->status = 0;
                        return;
                    }
                    FUN_142694bc0(reporter, DAT_14306a278, DAT_143078388, DAT_143067f28);
                    result->status = 0x2000000000005ULL;
                    return;
                }
                return;
            }
            return;
        }
        FUN_142694bc0(reporter, DAT_14306a278, DAT_143078388, DAT_1430783b0);
        result->status = 0x2000000000005ULL;
        return;
    }
    FUN_142694bc0(reporter, DAT_14306a278, DAT_143078388, DAT_1430783a0);
    result->status = 0x2000000000005ULL;
}
}   // namespace f4m_1426d83e0

// @f4 0x1426d8830
namespace f4m_1426d8830 {
void FUN_1426123e0(void* apThis);

void* FUN_1426d8830(void* apThis)
{
	FUN_1426123e0(apThis);
	return apThis;
}
}   // namespace f4m_1426d8830

// @f4 0x1426d8850
namespace f4m_1426d8850 {
void FUN_142691140(void* apThis);

void* FUN_1426d8850(void* apThis)
{
	FUN_142691140(apThis);
	return apThis;
}
}   // namespace f4m_1426d8850

// @f4 0x1426d8880
namespace f4m_1426d8880 {
struct BnetBuffer_1426d8880;
void FUN_1426d8a20(BnetBuffer_1426d8880* self, const char* data, size_t size);
struct BnetBuffer_1426d8880 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_1426d8880& Append(const BnetBuffer_1426d8880& o);
};
BnetBuffer_1426d8880& BnetBuffer_1426d8880::Append(const BnetBuffer_1426d8880& o) { size_t n = o.size; FUN_1426d8a20(this, o.Data(), n); return *this; }
}   // namespace f4m_1426d8880

// @f4 0x1426d88b0
namespace f4m_1426d88b0 {
struct Source_1426d88b0 {
    char pad00[8];
    void* value;      // 08
    char member[1];   // 10
};
void FUN_1426d8a20(void* result, void* member, void* value);

// Builds the result from the source's member at +0x10 and value at +8.
void* FUN_1426d88b0(void* result, Source_1426d88b0* source)
{
    FUN_1426d8a20(result, source->member, source->value);
    return result;
}
}   // namespace f4m_1426d88b0

// @f4 0x1426d88d0
namespace f4m_1426d88d0 {
struct BnetBuffer_1426d88d0;
void FUN_1426d8a20(BnetBuffer_1426d88d0* self, const char* data, size_t size);
struct BnetBuffer_1426d88d0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_1426d88d0& Append(const BnetBuffer_1426d88d0& o);
};
BnetBuffer_1426d88d0& BnetBuffer_1426d88d0::Append(const BnetBuffer_1426d88d0& o) { size_t n = o.size; FUN_1426d8a20(this, o.Data(), n); return *this; }
}   // namespace f4m_1426d88d0

// @f4 0x1426d8940
namespace f4m_1426d8940 {
// Compares a 16-bit character string, terminator included, with the text this buffer holds
// (heap storage when it has any, otherwise the inline buffer). Returns true when they are equal.
size_t FUN_14259b760(const uint16_t* text);
int FUN_14259b7b0(const uint16_t* left, const uint16_t* right, size_t count);

struct WideTextBuffer
{
    uint16_t* first;
    uint16_t* unk08;
    uint16_t* last;
    size_t length;
    uint16_t local[1];

    size_t Size() const { return last - first; }
    const uint16_t* GetText() const { return Size() > 0 ? first : local; }
    bool FUN_1426d8940(const uint16_t* text) const;
};

bool WideTextBuffer::FUN_1426d8940(const uint16_t* text) const
{
    return FUN_14259b7b0(GetText(), text, std::min(length + 1, FUN_14259b760(text) + 1)) == 0;
}
}   // namespace f4m_1426d8940

// @f4 0x1426d89b0
namespace f4m_1426d89b0 {
// Compares a 16-bit character string, terminator included, with the text this buffer holds
// (heap storage when it has any, otherwise the inline buffer). Returns true when they are equal.
size_t FUN_14259b760(const uint16_t* text);
int FUN_14259b7b0(const uint16_t* left, const uint16_t* right, size_t count);

struct WideTextBuffer
{
    uint16_t* first;
    uint16_t* unk08;
    uint16_t* last;
    size_t length;
    uint16_t local[1];

    size_t Size() const { return last - first; }
    const uint16_t* GetText() const { return Size() > 0 ? first : local; }
    bool FUN_1426d89b0(const uint16_t* text) const;
};

bool WideTextBuffer::FUN_1426d89b0(const uint16_t* text) const
{
    return FUN_14259b7b0(GetText(), text, std::min(length + 1, FUN_14259b760(text) + 1)) == 0;
}
}   // namespace f4m_1426d89b0

// @f4 0x1426d8a20
namespace f4m_1426d8a20 {
extern uint64_t DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];

void FUN_142577820(int32_t level, const char* category, const char* message);

struct String_1426d8a20
{
    uint64_t unk00;         
    uint64_t length;        
    char buffer[0x1000];    
};

static inline const uint64_t& MinValue_1426d8a20(const uint64_t& left, const uint64_t& right)
{
    return (left < right) ? left : right;
}

void FUN_1426d8a20(String_1426d8a20* str, const char* source, uint64_t length)
{
    if (source)
    {
        if (length == 0)
            return;

        uint64_t count = MinValue_1426d8a20(length, 0xfff - str->length);
        memcpy(str->buffer + str->length, source, count);
        str->length += count;
        str->buffer[str->length] = 0;
        return;
    }

    if (length != 0 && DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
        FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
}
}   // namespace f4m_1426d8a20

// @f4 0x1426d8b50
namespace f4m_1426d8b50 {
class Object_1426d8b50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Set(uint64_t value);  // slot 4
};

// Calls slot 4 of the object 0x18 bytes before this member with the constant 0x3000000000008.
void FUN_1426d8b50(char* member)
{
    reinterpret_cast<Object_1426d8b50*>(member - 0x18)->Set(0x3000000000008ull);
}
}   // namespace f4m_1426d8b50

// @f4 0x1426d8b70
namespace f4m_1426d8b70 {
// src: reasoned layout for a wide string with inline storage
struct WideStringBuffer {
    wchar_t* begin;
    wchar_t* end;
    wchar_t* storageEnd;
    size_t capacity;
    wchar_t inlineBuffer[1];

    size_t allocatedCapacity() const
    {
        return static_cast<size_t>(storageEnd - begin);
    }

    wchar_t* data()
    {
        if (allocatedCapacity() > 0) {
            return begin;
        }
        return inlineBuffer;
    }
};

size_t FUN_14259b760(const wchar_t* source);
void FUN_14259b7b0(wchar_t* destination, const wchar_t* source, size_t count);

void FUN_1426d8b70(WideStringBuffer* buffer, const wchar_t* source)
{
    return FUN_14259b7b0(buffer->data(), source, std::min(buffer->capacity + 1, FUN_14259b760(source) + 1));
}
}   // namespace f4m_1426d8b70

// @f4 0x1426d8be0
namespace f4m_1426d8be0 {
// src: reasoned layout for a wide string with inline storage
struct WideStringBuffer {
    wchar_t* begin;
    wchar_t* end;
    wchar_t* storageEnd;
    size_t capacity;
    wchar_t inlineBuffer[1];

    size_t allocatedCapacity() const
    {
        return static_cast<size_t>(storageEnd - begin);
    }

    wchar_t* data()
    {
        if (allocatedCapacity() > 0) {
            return begin;
        }
        return inlineBuffer;
    }
};

size_t FUN_14259b760(const wchar_t* source);
void FUN_14259b7b0(wchar_t* destination, const wchar_t* source, size_t count);

void FUN_1426d8be0(WideStringBuffer* buffer, const wchar_t* source)
{
    return FUN_14259b7b0(buffer->data(), source, std::min(buffer->capacity + 1, FUN_14259b760(source) + 1));
}
}   // namespace f4m_1426d8be0

// @f4 0x1426d8c50
namespace f4m_1426d8c50 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);

void FUN_1426d8c50(int64_t *argument1)



{

  int64_t *value1;

  int64_t value2;

  

  value1 = (int64_t *)argument1[9];

  if ((char)value1[0x42b9] != '\0') {

                    

                    

    (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x20)))((uint64_t)(argument1), (uint64_t)(0x2000000000001));

    return;

  }

  (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x10)))((uint64_t)(value1));

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 8)))((uint64_t)(value1));

  if (value2 != 0) {

    (*reinterpret_cast<const StoredCallback4*>((*argument1 + 0x20)))((uint64_t)(argument1), (uint64_t)(value2));

  }

  return;

}
}   // namespace f4m_1426d8c50

// @f4 0x1426d8cc0
namespace f4m_1426d8cc0 {
extern char* DAT_1466a3978;

// Address of the member at +0x1a670 of the object the global at 0x1466a3978 points to.
void* FUN_1426d8cc0()
{
    return DAT_1466a3978 + 0x1A670;
}
}   // namespace f4m_1426d8cc0

// @f4 0x1426d8cd0
namespace f4m_1426d8cd0 {
class Object_1426d8cd0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsSet();  // slot 5
};
extern float DAT_142c48d60;

// 1 (the constant at 0x142c48d60) when the object 0x18 bytes before is set, otherwise 0.
float FUN_1426d8cd0(char* member)
{
    Object_1426d8cd0* object = reinterpret_cast<Object_1426d8cd0*>(member - 0x18);
    return object->IsSet() ? DAT_142c48d60 : 0.0f;
}
}   // namespace f4m_1426d8cd0

// @f4 0x1426d8d10
namespace f4m_1426d8d10 {
extern "C" __declspec(dllimport) uint64_t __stdcall _Xtime_get_ticks();
extern "C" void* DAT_1466a3978;

struct Cls_1426d8d10 {
    uint8_t unk00[0x48];
    uint8_t* ptr48;
};

struct Cls_1426d8d10_b {
    uint8_t unk00[0x215c9];
    uint8_t flag215c9;
    uint8_t unk215ca[6];
    uint64_t val215d0;
};

extern "C" bool FUN_1426d8d10(Cls_1426d8d10* self)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(&DAT_1466a3978);
    if (base[0x1a7f8] == 0) {
        return true;
    }
    Cls_1426d8d10_b* b = reinterpret_cast<Cls_1426d8d10_b*>(self->ptr48);
    if (b->flag215c9 == 0) {
        return true;
    }
    uint64_t val = b->val215d0;
    uint64_t ticks = _Xtime_get_ticks();
    return static_cast<int64_t>(ticks) >= static_cast<int64_t>(val);
}
}   // namespace f4m_1426d8d10
