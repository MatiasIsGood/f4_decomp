// src/f4staging/f4blk_141940000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141943000
namespace f4m_141943000 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141943000(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141943000

// @f4 0x141943080
namespace f4m_141943080 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1417f0000(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141943080(hkObj* self, uint32_t flags) {
    FUN_1417f0000(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141943080

// @f4 0x1419430e0
namespace f4m_1419430e0 {
// src: PC_PDB_2019 0x1419430e0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkXmlStreamParser
{
	struct SubString
	{
		char m_pad[8];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419430e0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkXmlStreamParser::SubString>;
}   // namespace f4m_1419430e0

// @f4 0x141943140
namespace f4m_141943140 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    T& expandOne();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkXmlStreamParser { public: struct SubString { int m_start; int m_end; }; };

// src: PC_PDB_2019 0x141943140
template <>
hkXmlStreamParser::SubString& hkArray<hkXmlStreamParser::SubString, hkContainerHeapAllocator>::expandOne() {
    if (this->m_size == this->getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hkXmlStreamParser::SubString));
    return this->m_data[this->m_size++];
}
}   // namespace f4m_141943140

// @f4 0x1419432b0
namespace f4m_1419432b0 {
int FUN_1419432b0(float value)
{
    uint32_t bits = *(uint32_t*)&value;

    if ((bits & 0x7f800000) != 0x7f800000)
        return 5;

    if (bits == 0x7f800000)
        return 1;

    if (bits == 0xff800000)
        return 0;

    if (bits == 0xffc00000)
        return 4;

    return ((~(bits >> 31)) & 1) | 2;
}
}   // namespace f4m_1419432b0

// @f4 0x141943310
namespace f4m_141943310 {
class hkFloatParseUtil
{
public:
    enum Type
    {
        TYPE_INFINITY_NEGATIVE = 0,
        TYPE_INFINITY_POSITIVE = 1,
        TYPE_NAN_NEGATIVE     = 2,
        TYPE_NAN_POSITIVE     = 3,
        TYPE_NAN_CANONICAL    = 4,
        TYPE_NUMBER           = 5
    };

    static Type getFloatType(double f);
};

// src: PC_PDB_2019 0x141943310
hkFloatParseUtil::Type hkFloatParseUtil::getFloatType(double f)
{
    const unsigned long long bits = *reinterpret_cast<const unsigned long long *>(&f);

    if ((bits & 0x7ff0000000000000ULL) != 0x7ff0000000000000ULL)
    {
        return TYPE_NUMBER;
    }
    if (bits == 0x7ff0000000000000ULL)
    {
        return TYPE_INFINITY_POSITIVE;
    }
    if (bits == 0xfff0000000000000ULL)
    {
        return TYPE_INFINITY_NEGATIVE;
    }
    if (bits == 0xfff8000000000000ULL)
    {
        return TYPE_NAN_CANONICAL;
    }
    if ((bits & 0x8000000000000000ULL) != 0)
    {
        return TYPE_NAN_NEGATIVE;
    }
    return TYPE_NAN_POSITIVE;
}
}   // namespace f4m_141943310

// @f4 0x141943490
namespace f4m_141943490 {
extern const char* const DAT_142de08d8[];
const char* FUN_14175bb70(hkStringBuf& buf, const char* text);
void FUN_14175c1a0(hkStringBuf& buf, const char* format, ...);

enum FloatType
{
    FLT_FINITE = 5
};

FloatType FUN_1419432b0(float value);

static inline void CalcFloatText(float a, hkStringBuf& buf)
{
    FloatType type = FUN_1419432b0(a);
    if (type == FLT_FINITE)
        FUN_14175c1a0(buf, "%g", a);
    else
        FUN_14175bb70(buf, DAT_142de08d8[type]);
}

void FUN_141943490(float a, hkStringBuf& buf)
{
    CalcFloatText(a, buf);
}
}   // namespace f4m_141943490

// @f4 0x141943500
namespace f4m_141943500 {
// Havok's growable string (layout from the pack: an in-place array of 128 chars).
class hkStringBuf {
public:
    hkStringBuf& operator=(const char* s);
    void printf(const char* fmt, ...);

    char m_string[144];   // hkInplaceArray<char,128,hkContainerTempAllocator>
};

// src: PC_PDB_2019
class hkFloatParseUtil {
public:
    enum Type { TYPE_NORMAL = 5 };   // type name from the callee symbol; enumerator named here, value from the compare

    static Type getFloatType(double a);
    static void calcFloatText(double a, hkStringBuf& buf);
};

extern const char* const DAT_142de08d8[];   // the text of each special (non-normal) float type

// Writes a double as text: "%g" for ordinary values, the fixed text of its type otherwise.
// src: PC_PDB_2019 0x141943500
void hkFloatParseUtil::calcFloatText(double a, hkStringBuf& buf)
{
    Type type = getFloatType(a);
    if (type == TYPE_NORMAL) {
        buf.printf("%g", a);
        return;
    }
    buf = DAT_142de08d8[type];
}
}   // namespace f4m_141943500

// @f4 0x141943560
namespace f4m_141943560 {
class hkStringBuf
{
public:
    hkStringBuf& operator=(const char* s);
    hkStringBuf& operator+=(const char* s);
    int indexOf(char c, int startIndex, int endIndex) const;
    void printf(const char* fmt, ...);

    char* m_data;
    char pad08[0x88];
};

class hkFloatParseUtil
{
public:
    enum Type { T0, T1, T2, T3, T4, T5, T6 };
    static Type getFloatType(float a);
    static void calcFloatTextWithPoint(float a, hkStringBuf& buf);
};

extern const char* DAT_142de08d8[];

// src: PC_PDB_2019 0x141943560
void hkFloatParseUtil::calcFloatTextWithPoint(float a, hkStringBuf& buf)
{
    Type t = getFloatType(a);
    if (t == 5)
    {
        buf.printf("%g", (double)a);
        if (buf.indexOf('.', 0, 0x7fffffff) == -1)
            buf += ".0";
    }
    else
    {
        buf = DAT_142de08d8[t];
    }
}
}   // namespace f4m_141943560

// @f4 0x1419435f0
namespace f4m_1419435f0 {
class hkStringBuf
{
public:
    hkStringBuf& operator=(const char* s);
    hkStringBuf& operator+=(const char* s);
    int indexOf(char c, int start, int end) const;
    void printf(const char* fmt, ...);

    char m_string[144];
};

class hkFloatParseUtil
{
public:
    enum Type { T0, T1, T2, T3, T4, TYPE_NORMAL };
    static Type getFloatType(double a);
    static void calcFloatTextWithPoint(double a, hkStringBuf& buf);
};

extern const char* DAT_142de08d8[];

// src: PC_PDB_2019 0x1419435f0
void hkFloatParseUtil::calcFloatTextWithPoint(double a, hkStringBuf& buf)
{
    Type type = getFloatType(a);
    if (type == TYPE_NORMAL)
    {
        buf.printf("%g", a);
        if (buf.indexOf('.', 0, 0x7fffffff) == -1)
            buf += ".0";
    }
    else
        buf = DAT_142de08d8[type];
}
}   // namespace f4m_1419435f0

// @f4 0x141943680
namespace f4m_141943680 {
// src: PC_PDB_2019 0x141943680
// Havok/Common/Serialize/Util/Xml/hkFloatParseUtil.cpp

struct hkSubString
{
    const char* m_start;
    const char* m_end;
    hkBool operator==(const char* rhs) const;
};

extern const char* const DAT_142de08d8[];
extern const int DAT_142de08c0[];

class hkFloatParseUtil
{
public:
    static hkResult parseFloat(const hkSubString& str, float& valueOut);
};

hkResult hkFloatParseUtil::parseFloat(const hkSubString& str, float& valueOut)
{
    if ((int)(str.m_end - str.m_start) > 0x40)
        return HK_FAILURE;

    const char* start = str.m_start;
    const char* end = str.m_end;
    char buffer[0x50];
    const char* p = start;
    for (; p < end; ++p)
    {
        if (*p == '#')
            goto special;
    }
    hkString::strNcpy(buffer, start, (int)(end - start));
    buffer[end - start] = 0;
    valueOut = hkString::atof(buffer);
    return HK_SUCCESS;

special:
    int i = 0;
    const char* const* text = DAT_142de08d8;
    do
    {
        if ((str == *text))
        {
            *(unsigned int*)&valueOut = DAT_142de08c0[i];
            return HK_SUCCESS;
        }
        ++text;
        ++i;
    } while ((intptr_t)text < (intptr_t)"-1.#INF00");
    return HK_FAILURE;
}
}   // namespace f4m_141943680

// @f4 0x141943830
namespace f4m_141943830 {
void FUN_1419438b0(void*, void*, int, void (*)());
void FUN_1419439c0();
void FUN_1419439e0(void*, void*, int);
void FUN_141943b30(void*, void*);
void FUN_141943bc0();

void FUN_141943830(void* apArg1, void* apArg2, int apArg3)
{
    if (apArg3 == 1)
    {
        FUN_1419439e0(apArg1, apArg2, apArg3);
        FUN_141943b30(apArg1, apArg2);
    }
    else
    {
        if (apArg3 >= 4)
        {
            goto L_4d;
        }
    }
    FUN_1419438b0(apArg1, apArg2, 2, FUN_1419439c0);
    L_4d: ;
    if (apArg3 < 5)
    {
        FUN_1419438b0(apArg1, apArg2, 8, FUN_141943bc0);
    }
}
}   // namespace f4m_141943830

// @f4 0x1419438b0
namespace f4m_1419438b0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_14382a4d0[];
extern uint64_t FUN_1414ff430(uint64_t);
extern uint64_t FUN_1414ff950(uint64_t, uint32_t);
extern uint64_t FUN_1414ffa70(uint64_t);
extern uint64_t FUN_1416dc990(uint64_t, uint64_t, uint64_t);
extern void FUN_1416dca50(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1417c4cc0(uint64_t);

void FUN_1419438b0(uint64_t argument1,uint64_t argument2,uint32_t argument3,Callback1V argument4)
{
  uint32_t value1;
  int value2;
  uint64_t value3;
  int64_t value4;
  int value5;

  value1 = (uint32_t)FUN_1416dc990((uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(0));
  if ((argument3 & value1) == 0) {
    do {
      FUN_1416dca50((uint64_t)(argument2), (uint64_t)(DAT_14382a4d0), (uint64_t)(argument1), (uint64_t)((int64_t)(int)(value1 | argument3)));
      value5 = 0;
      value2 = (int)FUN_1414ffa70((uint64_t)(argument1));
      if (0 < value2) {
        do {
          value3 = FUN_1414ff950((uint64_t)(argument1), (uint32_t)(value5));
          value4 = FUN_1417c4cc0((uint64_t)(value3));
          if (value4 != 0) {
            FUN_1419438b0(value4,argument2,argument3,argument4);
          }
          (*argument4)((uint64_t)(value3));
          value5 = value5 + 1;
          value2 = (int)FUN_1414ffa70((uint64_t)(argument1));
        } while (value5 < value2);
      }
      value4 = FUN_1414ff430((uint64_t)(argument1));
      if (value4 == 0) {
        return;
      }
      argument1 = FUN_1414ff430((uint64_t)(argument1));
      value1 = (uint32_t)FUN_1416dc990((uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(0));
    } while ((argument3 & value1) == 0);
  }
  return;
}
}   // namespace f4m_1419438b0

// @f4 0x1419439c0
namespace f4m_1419439c0 {
struct Record_1419439c0 { unsigned char unknown[0x18]; unsigned char kind, version; };

void FUN_1419439c0(Record_1419439c0* self)
{
    if (self->kind == 20 && self->version == 2)
    {
        self->kind = 29;
        self->version = 0;
    };
}
}   // namespace f4m_1419439c0

// @f4 0x1419439e0
namespace f4m_1419439e0 {
// src: PC_PDB_2019 0x1419439e0
// `anonymous namespace'::updateClassVersion1Inplace

extern "C" char DAT_14382a4d0[];             // hkContainerHeapAllocator::s_alloc
extern const class hkClass DAT_145b0a250;    // hkClass::staticClass()
extern "C" const char DAT_142de0960[];       // DAT_142de0960
extern "C" const char DAT_142dd7eb8[];       // DAT_142dd7eb8

extern "C" hkUint64 FUN_1416dc990(const void* map, hkUint64 key, hkUint64 defaultValue);
extern "C" void FUN_1416dca50(void* map, void* allocator, hkUint64 key, hkUint64 value);
extern "C" const hkClassMember* FUN_1414ff7a0(const hkClass* cls, const char* name);
extern "C" const hkClass* FUN_1414ff430(const hkClass* cls);
extern "C" int FUN_1414ffa70(const hkClass* cls);
extern "C" const hkClassMember& FUN_1414ff950(const hkClass* cls, int index);
extern "C" void* FUN_1417c4cb0(const hkClassMember* member);

namespace
{
void updateClassVersion1Inplace(const hkClass* classInOut, void* updateFlagFromClass)
{
    int status = (int)FUN_1416dc990(updateFlagFromClass, (hkUint64)classInOut, 0);
    if ((status & 1) != 0)
        return;

    do
    {
        FUN_1416dca50(updateFlagFromClass, DAT_14382a4d0, (hkUint64)classInOut, (hkUint64)(hkLong)status | 1);

        int offset = FUN_1414ff7a0(&DAT_145b0a250, DAT_142de0960)->getOffset();

        const hkClass* cur = classInOut;
        while (FUN_1414ff430(cur))
        {
            *(void**)((char*)cur + offset) = 0;
            cur = FUN_1414ff430(cur);
        }

        if (*(const char*)((const char*)cur + offset))
        {
            int ifaceOffset = FUN_1414ff7a0(&DAT_145b0a250, DAT_142dd7eb8)->getOffset();
            ++*(int*)((char*)cur + ifaceOffset);
        }
        *(void**)((char*)cur + offset) = 0;

        for (int i = 0; i < FUN_1414ffa70(classInOut); ++i)
        {
            const hkClassMember& member = FUN_1414ff950(classInOut, i);
            if (member.hasClass())
                updateClassVersion1Inplace((const hkClass*)FUN_1417c4cb0(&member), updateFlagFromClass);
        }

        if (FUN_1414ff430(classInOut) == 0)
            break;

        classInOut = FUN_1414ff430(classInOut);
        status = (int)FUN_1416dc990(updateFlagFromClass, (hkUint64)classInOut, 0);
    } while ((status & 1) == 0);
}
}
}   // namespace f4m_1419439e0

// @f4 0x141943b30
namespace f4m_141943b30 {
extern uint8_t DAT_14382a4d0[];
extern uint8_t DAT_145b07c80[];
extern uint64_t FUN_1414ff3b0(uint64_t);
extern uint64_t FUN_1414ff720(uint64_t, uint64_t);
extern uint64_t FUN_1414ff950(uint64_t, uint64_t);
extern uint64_t FUN_141654840(uint64_t, uint64_t);
extern uint64_t FUN_1416dc990(uint64_t, uint64_t, uint64_t);
extern void FUN_1416dca50(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141943b30(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  int64_t value2;
  int64_t value3;
  uint32_t value4;
  int value5;

  value4 = (uint32_t)FUN_1416dc990((uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(0));
  if ((value4 & 4) == 0) {
    FUN_1416dca50((uint64_t)(argument2), (uint64_t)(DAT_14382a4d0), (uint64_t)(argument1), (uint64_t)((int64_t)(int)value4 | 4));
    value1 = FUN_1414ff3b0((uint64_t)(argument1));
    value5 = (int)FUN_141654840((uint64_t)(value1), (uint64_t)("hkpConstraintInstance"));
    if (value5 == 0) {
      value2 = FUN_1414ff950((uint64_t)(argument1), (uint64_t)(2));
      value3 = FUN_1414ff720((uint64_t)(DAT_145b07c80), (uint64_t)(4));
      *(uint8_t *)((uint64_t)*(uint16_t *)(value3 + 0x1e) + value2) = 0x19;
    }
  }
  return;
}
}   // namespace f4m_141943b30

// @f4 0x141943bc0
namespace f4m_141943bc0 {
// Values of hkClassMember::Type that take part here.
enum MemberType
{
    TYPE_UINT8 = 4,
    TYPE_UINT16 = 6,
    TYPE_UINT32 = 8,
    TYPE_ZERO = 19,
    TYPE_ENUM = 24,
    TYPE_FLAGS = 31
};

// Values of hkClassMember::FlagValues that take part here.
enum MemberFlags
{
    ENUM_8 = 8,
    ENUM_16 = 16,
    ENUM_32 = 32,
    SERIALIZE_IGNORED = 0x400
};

struct ClassMemberData
{
    uint64_t unk00, unk08, unk10;
    unsigned char type;         // 0x18: hkClassMember::Type
    unsigned char subType;      // 0x19
    uint16_t unk1a;
    unsigned short flags;       // 0x1c
};

// Update step of hkClass::updateMetadataInplace: replaces the old zero type and the old size flags of enumerations.
void FUN_141943bc0(ClassMemberData& member)
{
    if (member.type == TYPE_ZERO)
    {
        member.type = member.subType;
        member.subType = 0;
        member.flags |= SERIALIZE_IGNORED;
    }
    if (member.type == TYPE_ENUM || member.type == TYPE_FLAGS)
    {
        if (member.flags & ENUM_8)
        {
            member.subType = TYPE_UINT8;
            member.flags &= ~ENUM_8;
        }
        if (member.flags & ENUM_16)
        {
            member.subType = TYPE_UINT16;
            member.flags &= ~ENUM_16;
        }
        if (member.flags & ENUM_32)
        {
            member.subType = TYPE_UINT32;
            member.flags &= ~ENUM_32;
        }
    }
}
}   // namespace f4m_141943bc0

// @f4 0x141943cb0
namespace f4m_141943cb0 {
struct Slot_141943cb0 {
    uint64_t key;   
    uint64_t value; 
};

struct SlotArray_141943cb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Slot_141943cb0* items; 
    int32_t unk28;        
    uint32_t unk2c;
};

int FUN_141654840(uint64_t key, void* context);

void* FUN_141943cb0(SlotArray_141943cb0* array, void* context, void* defaultValue)
{
    for (int index = 0; index < array->unk28; ++index)
    {
        uint64_t key = array->items[index].key & ~(uint64_t)1;
        int result;
        if (key != 0)
        {
            if (context == 0)
                continue;
            result = FUN_141654840(key, context);
        }
        else
        {
            result = context ? -1 : 0;
        }
        if (result == 0)
            return (void*)(array->items[index].value & ~(uint64_t)1);
    }
    return defaultValue;
}
}   // namespace f4m_141943cb0

// @f4 0x141943e40
namespace f4m_141943e40 {
extern const char DAT_142de0a18;

struct XmlParserSubObject_141943e40 {
    uint8_t unk00;                            
};

struct XmlParserObject_141943e40 {
    const void* vtable;                       
    uint32_t flags;                           
    uint8_t unk0c[4];                         
    uint64_t* pointer10;                      
    uint32_t words[2];                        
    XmlParserSubObject_141943e40 subObject;   
};

void FUN_1414b0100(XmlParserSubObject_141943e40* subObject);

static inline void ClearWord_141943e40(uint32_t* word, uint32_t value)
{
    *word = value;
}

XmlParserObject_141943e40* FUN_141943e40(XmlParserObject_141943e40* object)
{
    object->flags = 0xffff0001u;
    const void** vtableSlot = &object->vtable;
    *vtableSlot = (const void*)&DAT_142de0a18;
    ClearWord_141943e40(&object->words[1], 0x80000000u);
    object->pointer10 = 0;
    ClearWord_141943e40(&object->words[0], 0);
    FUN_1414b0100(&object->subObject);
    return object;
}
}   // namespace f4m_141943e40
