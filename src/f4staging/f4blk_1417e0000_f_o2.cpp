// src/f4staging/f4blk_1417e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x1417ef170
namespace f4m_1417ef170 {
struct Context_1417ef170
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint32_t mode;  
};

struct Target_1417ef170
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0(int index, void* value);
};

struct TempValue_1417ef170
{
    uint64_t unk00; 
    uint64_t unk08; 
};
int FUN_1417edaf0(void*);
void FUN_1417ee5e0(Context_1417ef170* self, int* status, void* tag, void** value);
void FUN_141942230(void*,uint64_t*);
void FUN_141942780(int* status, TempValue_1417ef170* tmp, void** value);
void FUN_141941f10(void*);

int* FUN_1417ef170(Context_1417ef170* self, int* result, void* tag, Target_1417ef170** target)
{
    int count = (*target)->unk28();
    int status;
    int status2;
    void* out;
    void* out2;
    TempValue_1417ef170 tmp;

    for (int index = 0; index < count; ++index)
    {
        FUN_1417edaf0((void*)self);
        if (self->mode == 1)
        {
            FUN_1417ee5e0(self, &status, tag, &out);
            if (status != 0)
            {
                *result = status;
                return result;
            }
            (*target)->unka0(index, out);
        }
        else if (self->mode == 4)
        {
            FUN_141942230((void*)self, (uint64_t*)&tmp);
            FUN_141942780(&status2, &tmp, &out2);
            if (status2 != 0)
            {
                *result = status2;
                return result;
            }
            (*target)->unka0(index, out2);
            FUN_141941f10((void*)self);
        }
        else
        {
            *result = 1;
            return result;
        }
    }

    *result = 0;
    return result;
}
}   // namespace f4m_1417ef170

// @f4 0x1417ef290
namespace f4m_1417ef290 {
// Havok result code. The copy constructor keeps the type out of registers, as in the tagfile reader.
struct hkResult {
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Enum m_enum;
    hkResult(Enum value = HK_FAILURE) : m_enum(value) {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};

struct hkSubString {
    const char* m_text;
    int m_length;
    hkSubString() : m_text(0), m_length(0) {}
    hkSubString(const hkSubString& other) : m_text(other.m_text), m_length(other.m_length) {}
};

struct hkXmlStreamParser {
    enum Token { TOKEN_END = 0, TOKEN_REAL = 1, TOKEN_STRING = 4 };
    Token _skipWhiteSpace();
    Token advance();
    hkSubString getLexeme() const;
    static hkResult parseReal(const hkSubString& text, float& value);

    char m_state[0xb0];
    Token m_token;
};

struct hkDataArrayImpl {
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual int getSize() const = 0;
    virtual void reserved6() = 0;
    virtual void reserved7() = 0;
    virtual void reserved8() = 0;
    virtual void reserved9() = 0;
    virtual void reserved10() = 0;
    virtual void reserved11() = 0;
    virtual void reserved12() = 0;
    virtual void reserved13() = 0;
    virtual void reserved14() = 0;
    virtual void reserved15() = 0;
    virtual void setReal(int index, float value) = 0;
};

struct hkDataArray {
    hkDataArrayImpl* m_impl;
};

namespace {

class Reader : public hkXmlStreamParser {
public:
    hkResult _parseRealArray(const char* blockName, hkDataArray& arr);
    hkResult FUN_1417ee6b0(const char* blockName, float& value);
};

// src: PC_PDB_2019 0x1417ef290
hkResult Reader::_parseRealArray(const char* blockName, hkDataArray& arr) {
    const int count = arr.m_impl->getSize();
    for (int i = 0; i < count; ++i) {
        _skipWhiteSpace();
        if (m_token == TOKEN_REAL) {
            float value;
            hkResult res = FUN_1417ee6b0(blockName, value);
            if (res.m_enum != hkResult::HK_SUCCESS)
                return res;
            arr.m_impl->setReal(i, value);
        } else if (m_token == TOKEN_STRING) {
            float value;
            hkResult res = hkXmlStreamParser::parseReal(getLexeme(), value);
            if (res.m_enum != hkResult::HK_SUCCESS)
                return res;
            arr.m_impl->setReal(i, value);
            advance();
        } else {
            return hkResult(hkResult::HK_FAILURE);
        }
    }
    return hkResult(hkResult::HK_SUCCESS);
}

}  // namespace
}   // namespace f4m_1417ef290

// @f4 0x1417ef3c0
namespace f4m_1417ef3c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

Object* FUN_1417ef420(void*, void*, void*, void*);

void* FUN_1417ef3c0(void* apArg1, Object2* apArg2, void* apArg3, Object3* apArg4)
{
    Object* result = FUN_1417ef420(apArg1, apArg3, apArg3, apArg4);
    if (result->m0 != 0)
    {
        apArg2->m0 = 1;
        return apArg2;
    }
    void* value2 = apArg4->m0;
    apArg2->m0 = 0;
    result->m0 = value2;
    return apArg2;
}
}   // namespace f4m_1417ef3c0

// @f4 0x1417ef420
namespace f4m_1417ef420 {
struct A0xfc38c227__ReferenceInfo
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t field14;
    uint64_t field18;
    uint32_t field20;
    uint32_t field24;
};

struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
    uint8_t pad0[0x110];
};

struct hkContainerHeapAllocatorVTable
{
    uint8_t pad0[8];
    void* allocate;
};

struct hkContainerHeapAllocatorHolder
{
    hkContainerHeapAllocatorVTable* vtable;
};

struct ThreadHeap
{
    uint8_t pad0[0x58];
    hkContainerHeapAllocatorHolder* allocator;
};

extern unsigned long DAT_145b02960;
extern void* DAT_142c175d0;

extern "C" uint64_t FUN_1417c8e30(const hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, uint64_t key, uint64_t defaultValue);
extern "C" void FUN_1417c8ee0(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, uint64_t key, A0xfc38c227__ReferenceInfo* value);

namespace
{
struct Reader
{
    A0xfc38c227__ReferenceInfo* _requireReferenceInfo(const char* key);
};
}

// src: PC_PDB_2019 0x1417ef420
A0xfc38c227__ReferenceInfo* Reader::_requireReferenceInfo(const char* key)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map = (hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator*)((uint8_t*)this + 0x110);
    uint64_t hashedKey = (uint64_t)key;
    A0xfc38c227__ReferenceInfo* info = (A0xfc38c227__ReferenceInfo*)FUN_1417c8e30(map, hashedKey, 0);
    if (info != 0)
        return info;

    ThreadHeap* heap = (ThreadHeap*)((void* (__stdcall*)(unsigned long))DAT_142c175d0)(DAT_145b02960);
    info = (A0xfc38c227__ReferenceInfo*)((void* (__stdcall*)(void*, size_t))heap->allocator->vtable->allocate)(heap->allocator, 0x28);
    if (info != 0)
    {
        info->field00 = 0;
        (&info->field08)[0] = 0;
        info->field10 = 0;
        info->field14 = 0x80000000;
        info->field18 = 0;
        info->field20 = 0;
        info->field24 = 0x80000000;
    }
    else
    {
        info = 0;
    }
    FUN_1417c8ee0(map, hashedKey, info);
    return info;
}
}   // namespace f4m_1417ef420

// @f4 0x1417ef610
namespace f4m_1417ef610 {
// src: PC_PDB_2019 (hkSubString)
struct hkSubString
{
    hkBool operator==(const char* rhs) const;
    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 (hkXmlStreamParser)
class hkXmlStreamParser
{
public:
    enum Token
    {
        TOKEN_ERROR,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT
    };

    Token advance();
    Token _skipWhiteSpace();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    Token getToken() const { return *(const Token*)((const char*)this + 0xb0); }
};

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void setObject(int index, void* obj);
};

// src: PC_PDB_2019 (hkDataArray_Value)
struct hkDataArray_Value
{
    hkDataArrayImpl* m_impl;
    int m_index;

    void setNull() { m_impl->setObject(m_index, 0); }
};

struct ReferenceInfo
{
    void* m_object;
    hkArray<hkDataArray_Value> m_arrayRefs;
};

extern const char DAT_142ca3804[16];
extern const char DAT_142db9538[16];

// The tagfile XML reader.  src: PC_PDB_2019 (`anonymous namespace'::Reader)
class Reader
{
public:
    hkResult _parseObjectReferenceImpl(hkDataArray_Value& valueOut);

    void FUN_1417ed800();
    hkResult FUN_1417ed870();
    const char* FUN_1417ed900(const hkSubString& str);
    ReferenceInfo& FUN_1417ef420(const char* id);
    const char* GetNullId() const { return *(const char* const*)((const char*)this + 0x138); }

    hkXmlStreamParser m_parser;
};

// src: PC_PDB_2019 0x1417ef610
hkResult Reader::_parseObjectReferenceImpl(hkDataArray_Value& valueOut)
{
    m_parser._skipWhiteSpace();
    hkXmlStreamParser::Token tok = m_parser.getToken();
    if (tok == hkXmlStreamParser::TOKEN_BLOCK_START)
    {
        if (m_parser.getBlockName() == DAT_142ca3804 + 0x10)
        {
            FUN_1417ed800();
            m_parser.advance();
            if (m_parser._skipWhiteSpace() == hkXmlStreamParser::TOKEN_TEXT)
            {
                const char* id = FUN_1417ed900(m_parser.getLexeme());
                if (id == GetNullId())
                    valueOut.setNull();
                else
                {
                    ReferenceInfo& info = FUN_1417ef420(id);
                    union { hkDataArray_Value v; __m128 m; } copy;
                    copy.v = valueOut;
                    info.m_arrayRefs.pushBack(copy.v);
                }
                m_parser.advance();
                m_parser._skipWhiteSpace();
                return FUN_1417ed870();
            }
        }
    }
    else if (tok == hkXmlStreamParser::TOKEN_BLOCK_START_END)
    {
        if (m_parser.getBlockName() == DAT_142db9538 + 0x10)
        {
            valueOut.setNull();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace f4m_1417ef610

// @f4 0x1417ef7b0
namespace f4m_1417ef7b0 {
// src: PC_PDB_2019 (hkSubString)
struct hkSubString
{
    hkBool operator==(const char* rhs) const;
    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 (hkXmlStreamParser)
class hkXmlStreamParser
{
public:
    enum Token
    {
        TOKEN_ERROR,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT
    };

    Token advance();
    Token _skipWhiteSpace();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    Token getToken() const { return *(const Token*)((const char*)this + 0xb0); }
};

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void setHandle(const void* handle, void* obj);
};

// src: PC_PDB_2019 (hkDataObject_Value)
struct hkDataObject_Value
{
    hkDataArrayImpl* m_impl;
    const void* m_handle;

    void setNull() { m_impl->setHandle(m_handle, 0); }
};

struct ReferenceInfo
{
    char m_padding[0x18];
    hkArray<hkDataObject_Value> m_arrayRefs;
};

extern const char DAT_142ca3804[16];
extern const char DAT_142db9538[16];

// The tagfile XML reader.  src: PC_PDB_2019 (`anonymous namespace'::Reader)
class Reader
{
public:
    hkResult _parseObjectReferenceImpl(hkDataObject_Value& valueOut);

    void FUN_1417ed800();
    hkResult FUN_1417ed870();
    const char* FUN_1417ed900(const hkSubString& str);
    ReferenceInfo& FUN_1417ef420(const char* id);
    const char* GetNullId() const { return *(const char* const*)((const char*)this + 0x138); }

    hkXmlStreamParser m_parser;
};

// src: PC_PDB_2019 0x1417ef7b0
hkResult Reader::_parseObjectReferenceImpl(hkDataObject_Value& valueOut)
{
    m_parser._skipWhiteSpace();
    hkXmlStreamParser::Token tok = m_parser.getToken();
    if (tok == hkXmlStreamParser::TOKEN_BLOCK_START)
    {
        if (m_parser.getBlockName() == DAT_142ca3804 + 0x10)
        {
            FUN_1417ed800();
            m_parser.advance();
            if (m_parser._skipWhiteSpace() == hkXmlStreamParser::TOKEN_TEXT)
            {
                const char* id = FUN_1417ed900(m_parser.getLexeme());
                if (id == GetNullId())
                    valueOut.setNull();
                else
                {
                    ReferenceInfo& info = FUN_1417ef420(id);
                    union { hkDataObject_Value v; __m128 m; } copy;
                    copy.v = valueOut;
                    info.m_arrayRefs.pushBack(copy.v);
                }
                m_parser.advance();
                m_parser._skipWhiteSpace();
                return FUN_1417ed870();
            }
        }
    }
    else if (tok == hkXmlStreamParser::TOKEN_BLOCK_START_END)
    {
        if (m_parser.getBlockName() == DAT_142db9538 + 0x10)
        {
            valueOut.setNull();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace f4m_1417ef7b0

// @f4 0x1417ef990
namespace f4m_1417ef990 {
struct RefCounted_1417ef990
{
    virtual void unk00(int flags) = 0;

    uint16_t counter;         
    int32_t refCount;         
};

void FUN_1417ef990(RefCounted_1417ef990** items, uint32_t count)
{
    int64_t index = (int64_t)((int32_t)count - 1);
    if (index >= 0) {
        for (;;) {
            RefCounted_1417ef990* item = items[index];
            if (item != 0) {
                item->counter = (uint16_t)(item->counter - 1);
                int32_t remaining = item->refCount - 1;
                item->refCount = remaining;
                if (remaining == 0)
                    item->unk00(1);
            }
            --index;
            if (index < 0)
                break;
        }
    }
}
}   // namespace f4m_1417ef990

// @f4 0x1417ef9f0
namespace f4m_1417ef9f0 {
struct hkSubString {
    const char* m_start;
    const char* m_end;
};

class hkXmlStreamParser {
public:
    hkResult getValue(const char* name, hkSubString& out) const;
    static hkResult parseInt(const hkSubString& s, hkInt64& out);

    hkResult FUN_1417ef9f0(const char* name, hkArray<hkUint16>& out) const;
};

hkResult hkXmlStreamParser::FUN_1417ef9f0(const char* name, hkArray<hkUint16>& out) const {
    hkSubString sub;
    sub.m_start = 0;
    sub.m_end = 0;
    if (getValue(name, sub) != HK_SUCCESS) {
        return HK_FAILURE;
    }
    if (*sub.m_start != '"' || *(sub.m_end - 1) != '"') {
        return HK_FAILURE;
    }
    sub.m_start++;
    sub.m_end--;
    const char* cur = sub.m_start;
    while (cur < sub.m_end) {
        const char* end = cur;
        while (end != sub.m_end && *end != ',') {
            ++end;
        }
        hkSubString tok;
        tok.m_start = cur;
        tok.m_end = end;
        hkInt64 val;
        if (parseInt(tok, val) == HK_FAILURE) {
            return HK_FAILURE;
        }
        out.pushBack((hkUint16)val);
        cur = end + 1;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1417ef9f0

// @f4 0x1417efbd0
namespace f4m_1417efbd0 {
// src: REASONED - default constructor of hkStringMap<ReferenceInfo*, hkContainerHeapAllocator>,
// whose element type lives in an anonymous namespace and therefore has no shareable name.

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkReferenceInfo
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkReferenceInfo *, hkContainerHeapAllocator>;
}   // namespace f4m_1417efbd0

// @f4 0x1417efbf0
namespace f4m_1417efbf0 {
class hkStringMapOperations
{
};

void FUN_1417c88c0(void* pThis, hkStringMapOperations operations);

void* FUN_1417efbf0(void* pThis)
{
    FUN_1417c88c0(pThis, hkStringMapOperations());
    return pThis;
}
}   // namespace f4m_1417efbf0

// @f4 0x1417efc60
namespace f4m_1417efc60 {
struct Range_1417efc60 {
    const uint8_t* begin;
    const uint8_t* end;
};

int FUN_1416549e0(const uint8_t* data);

Range_1417efc60* FUN_1417efc60(Range_1417efc60* range, const uint8_t* data)
{
    range->begin = data;
    int length = FUN_1416549e0(data);
    range->end = data + length;
    return range;
}
}   // namespace f4m_1417efc60

// @f4 0x1417efcd0
namespace f4m_1417efcd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efcd0)

struct hkMemoryAllocator_1417efcd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417efcd0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417efcd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417efcd0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417efcd0<Elem_1417efcd0>;
}   // namespace f4m_1417efcd0

// @f4 0x1417efd30
namespace f4m_1417efd30 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efd30)

struct hkMemoryAllocator_1417efd30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417efd30 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417efd30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417efd30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417efd30<Elem_1417efd30>;
}   // namespace f4m_1417efd30

// @f4 0x1417efd90
namespace f4m_1417efd90 {
// src: PC_PDB_2019 0x1417efd90
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class DataObject
{
public:
	virtual void DeleteThis(int aFlags);

	unsigned short m_refCount;
	unsigned short m_refPad;
	int m_uiCount;
};

class RefPtr_1417efd90
{
public:
	DataObject* m_p;

	~RefPtr_1417efd90()
	{
		DataObject* p = m_p;
		if (p != 0)
		{
			--p->m_refCount;
			if (--p->m_uiCount == 0)
				p->DeleteThis(1);
		}
	}
};

template <typename T, typename A>
class hkArrayOut_1417efd90
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_1417efd90();
};

// src: PC_PDB_2019 0x1417efd90
template <typename T, typename A>
hkArrayOut_1417efd90<T, A>::~hkArrayOut_1417efd90()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_1417efd90<RefPtr_1417efd90, hkContainerHeapAllocator>::~hkArrayOut_1417efd90();
}   // namespace f4m_1417efd90

// @f4 0x1417efe50
namespace f4m_1417efe50 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4d0;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1417efe50(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417efe50

// @f4 0x1417efeb0
namespace f4m_1417efeb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efeb0)

struct hkMemoryAllocator_1417efeb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417efeb0 {
    uint32_t f;
};

template <typename T>
struct hkArray_1417efeb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417efeb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417efeb0<Elem_1417efeb0>;
}   // namespace f4m_1417efeb0

// @f4 0x1417eff10
namespace f4m_1417eff10 {
void FUN_1417c8910(void*);
void FUN_1417f0620(void*);

void FUN_1417eff10(void* apArg1)
{
    FUN_1417f0620(apArg1);
    FUN_1417c8910(apArg1);
}
}   // namespace f4m_1417eff10

// @f4 0x1417eff40
namespace f4m_1417eff40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];

void FUN_1417eff40(Object* apArg1)
{
    int value = apArg1->m24;
    apArg1->m20 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m18, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m18 = 0;
    apArg1->m24 = 0x80000000;
    int value2 = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m8, (value2 & 0x3fffffff) * 0x10);
    }
    (&apArg1->m14)[0] = 0x80000000;
    apArg1->m8 = 0;
}
}   // namespace f4m_1417eff40

// @f4 0x1417effd0
namespace f4m_1417effd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1419419e0(void*);

void* FUN_1417effd0(Object* apArg1)
{
    FUN_1419419e0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1417effd0
