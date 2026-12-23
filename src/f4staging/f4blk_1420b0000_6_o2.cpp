// src/f4staging/f4blk_1420b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>

// @f4 0x1420b6010
namespace f4m_1420b6010 {
void FUN_142080fd0(void*, void*, void*);

void FUN_1420b6010(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_142080fd0(apArg2, apArg3, apArg3);
}
}   // namespace f4m_1420b6010

// @f4 0x1420b6020
namespace f4m_1420b6020 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b6020() {
}
}   // namespace f4m_1420b6020

// @f4 0x1420b6250
namespace f4m_1420b6250 {
typedef uint64_t (*Callback0R)(void);

int64_t FUN_1420b6250(int64_t *argument1)
{
  int value1;

  value1 = (int32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 0x70)))());
  return (int64_t)value1;
}
}   // namespace f4m_1420b6250

// @f4 0x1420b6280
namespace f4m_1420b6280 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    char unk04[4];
    void* Bonus;
    void* value;
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& o) : Result(o.Result) {}
    bool Result;
};

enum Boolean3 { Boolean3_False = 0, Boolean3_True = 1, Boolean3_Undefined = 2 };

CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r);

// src: PC_PDB_2019 0x1420b6280
CheckResult LessThan(bool& result, const Value& l, const Value& r)
{
    Boolean3 b3 = Boolean3_False;
    bool ok = AbstractLessThan(b3, l, r).Result;
    result = (b3 == Boolean3_True);
    return CheckResult(ok);
}

}}}
}   // namespace f4m_1420b6280

// @f4 0x1420b62d0
namespace f4m_1420b62d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    char unk04[4];
    void* Bonus;
    void* value;
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& o) : Result(o.Result) {}
    bool Result;
};

enum Boolean3 { Boolean3_False = 0, Boolean3_True = 1, Boolean3_Undefined = 2 };

CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r);

// src: PC_PDB_2019 0x1420b62d0
CheckResult LessThanOrEqual(bool& result, const Value& l, const Value& r)
{
    Boolean3 b3 = Boolean3_False;
    bool ok = AbstractLessThan(b3, r, l).Result;
    result = (b3 == Boolean3_Undefined);
    return CheckResult(ok);
}

}}}
}   // namespace f4m_1420b62d0

// @f4 0x1420b6320
namespace f4m_1420b6320 {
// src: PC_PDB_2019 0x1420b6320
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::LineTo

extern "C" {
void FUN_1420c1c20(void* array, const unsigned char& value);
void FUN_1420c7c80(void* array, const void* oldData, uint64_t newCapacity);
}

struct ShapeByteArray {
    unsigned char* Data;      // +0x00
    uint64_t Size;            // +0x08
    uint64_t Capacity;        // +0x10
};

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int N>
struct AllocatorGH {};
template <class T, int N, class P>
class Array;
} // namespace Scaleform

namespace Scaleform {
namespace Render {

template <class D>
class ShapeDataFloatTempl;

template <>
class ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy> > {
public:
    uint64_t Unused00;        // +0x00
    uint64_t Unused08;        // +0x08
    uint32_t Status;          // +0x10
    uint32_t Unused14;        // +0x14
    uint64_t FillsData;       // +0x18
    uint64_t FillsSize;       // +0x20
    uint64_t FillsCapacity;   // +0x28
    uint64_t StrokesData;     // +0x30
    uint64_t StrokesSize;     // +0x38
    uint64_t StrokesCapacity; // +0x40
    Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* Data; // +0x48
    uint32_t StartingPos;     // +0x50
    float StartX;             // +0x54
    float StartY;             // +0x58
    float LastX;              // +0x5c
    float LastY;              // +0x60

    void LineTo(float x, float y);
};

} // namespace Render
} // namespace Scaleform

static inline void WriteFloat(ShapeByteArray* data, float value)
{
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&value);
    FUN_1420c1c20(data, bytes[0]);
    FUN_1420c1c20(data, bytes[1]);
    FUN_1420c1c20(data, bytes[2]);
    FUN_1420c1c20(data, bytes[3]);
}

void Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::LineTo(float x, float y)
{
    ShapeByteArray* data = reinterpret_cast<ShapeByteArray*>(this->Data);
    const uint64_t newSize = data->Size + 1;
    if (newSize < data->Size) {
        if (newSize < (data->Capacity >> 1))
            FUN_1420c7c80(data, data, newSize);
    } else if (newSize > data->Capacity) {
        FUN_1420c7c80(data, data, newSize + (newSize >> 2));
    }

    unsigned char* slot = data->Data + (newSize - 1);
    data->Size = newSize;
    if (slot)
        *slot = 3;

    WriteFloat(data, x);
    WriteFloat(data, y);

    this->Status = 4;
    this->LastX = x;
    this->LastY = y;
}
}   // namespace f4m_1420b6320

// @f4 0x1420b6430
namespace f4m_1420b6430 {
bool FUN_1420c52a0(void *object);
bool FUN_1420c4ff0(void *object, uint8_t flag);

bool *FUN_1420b6430(void *object, bool *result, uint8_t flag)
{
    if (FUN_1420c52a0(object) && FUN_1420c4ff0(object, flag))
        *result = true;
    else
        *result = false;
    return result;
}
}   // namespace f4m_1420b6430

// @f4 0x1420b6490
namespace f4m_1420b6490 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xa];
    unsigned char ma;
    uint8_t padb[0x25];
    Object2* m30;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20;
};

void FUN_1420c6790(void*);
void* FUN_1420655d0(void*, Object*, void*, void*);
unsigned char FUN_1420c52a0(Object3*);
unsigned char FUN_1420c4ff0(Object3*, unsigned char);

void* FUN_1420b6490(Object* apThis, void* apResult, void* apArg3, void* apArg4, unsigned char apArg5)
{
    apThis->ma = 1;
    void* result = apThis->m30->vf10(0xe8, 0);
    Object3* value;
    if (result != 0)
    {
        value = (Object3*)(FUN_1420655d0(result, apThis, apArg3, apArg4));
    }
    else
    {
        value = 0;
    }
    unsigned char result2 = FUN_1420c52a0(value);
    if (result2 != 0)
    {
        unsigned char result3 = FUN_1420c4ff0(value, apArg5);
        if (result3 != 0)
        {
            apThis->ma = 0;
            *(void**)apResult = value;
            if (value != 0)
            {
                int value4 = value->m20;
                value4 = value4 + 1;
                value4 = value4 & (int)0x8fbfffff;
                value->m20 = value4;
                if ((((uint8_t)(uintptr_t)value) & 1) == 0)
                {
                    if ((value4 & 0x3fffff) != 0)
                    {
                        value4 = value4 - 1;
                        value->m20 = value4;
                        FUN_1420c6790(value);
                    }
                }
            }
            return apResult;
        }
    }
    if (value != 0)
    {
        if ((((uint8_t)(uintptr_t)value) & 1) == 0)
        {
            int value5 = value->m20;
            if ((value5 & 0x3fffff) != 0)
            {
                value5 = value5 - 1;
                value->m20 = value5;
                FUN_1420c6790(value);
            }
        }
    }
    apThis->ma = 0;
    *(void**)apResult = 0;
    return apResult;
}
}   // namespace f4m_1420b6490

// @f4 0x1420b6bf0
namespace f4m_1420b6bf0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct LogSink
{
    virtual void unknown000();
    virtual void unknown008(const uint32_t& level, const char* format, va_list args);
};

struct LogContextBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
};

struct LogContext : LogContextBase
{
    virtual LogSink* unknown260();
    uint8_t unknown008[0x10];
};

struct LogBase
{
    uint8_t unknown000[8];
};

struct DisplayObjectBase : LogContext, LogBase
{
};

void FUN_1420b6bf0(LogBase* object, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    DisplayObjectBase* owner = static_cast<DisplayObjectBase*>(object);
    LogSink* sink = owner->unknown260();
    if (sink)
    {
        sink->unknown008(0x31000, format, args);
    }
}
}   // namespace f4m_1420b6bf0

// @f4 0x1420b6c50
namespace f4m_1420b6c50 {
namespace Scaleform {
class LogMessageId {
    unsigned int value;
public:
    LogMessageId(unsigned int id) : value(id) {}
    LogMessageId(const LogMessageId& other) : value(other.value) {}
};
class Log {
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId id, const char* format, va_list args);
};
namespace GFx {
class State {
    uintptr_t stateData[2];
public:
    virtual ~State();
};
template<class T> class LogBase {
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
    bool VerboseErrors() const { return static_cast<const T*>(this)->IsVerboseActionErrors(); }
    void LogScriptError(const char* format, ...) const;
};
class LogState : public State, public LogBase<LogState> {
    Log* log;
public:
    Log* GetLog() const { return log; }
};
}}

Scaleform::Log* FUN_1421afab0();

// src: PC_PDB_2019 0x1420b6c50
template<> void Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::LogScriptError(const char* format, ...) const
{
    va_list args;
    va_start(args, format);
    const LogState* state = static_cast<const LogState*>(this);
    if (state->VerboseErrors()) {
    Log* log = state->GetLog() ? state->GetLog() : FUN_1421afab0();
    log->LogMessageVarg(LogMessageId(0x34000), format, args);
    }
    va_end(args);
}
}   // namespace f4m_1420b6c50

// @f4 0x1420b6cd0
namespace f4m_1420b6cd0 {
namespace Scaleform {
namespace GFx {

class LogMessageId
{
public:
    LogMessageId(int id) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}

    int Id;
};

class Log
{
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId messageId, const char* pfmt, va_list argList);
};

enum
{
    Log_ScriptWarning = 0x24000
};

template <class Derived>
class LogBase
{
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;

    bool CheckVerboseActionErrors() const { return static_cast<const Derived*>(this)->IsVerboseActionErrors(); }

    void FUN_1420b6cd0(const char* pfmt, ...) const;
};

class RefCountedDisplayObject
{
public:
    virtual ~RefCountedDisplayObject();
    virtual void UnusedSlot01();
    virtual void UnusedSlot02();
    virtual void UnusedSlot03();
    virtual void UnusedSlot04();
    virtual void UnusedSlot05();
    virtual void UnusedSlot06();
    virtual void UnusedSlot07();
    virtual void UnusedSlot08();
    virtual void UnusedSlot09();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual void UnusedSlot31();
    virtual void UnusedSlot32();
    virtual void UnusedSlot33();
    virtual void UnusedSlot34();
    virtual void UnusedSlot35();
    virtual void UnusedSlot36();
    virtual void UnusedSlot37();
    virtual void UnusedSlot38();
    virtual void UnusedSlot39();
    virtual void UnusedSlot40();
    virtual void UnusedSlot41();
    virtual void UnusedSlot42();
    virtual void UnusedSlot43();
    virtual void UnusedSlot44();
    virtual void UnusedSlot45();
    virtual void UnusedSlot46();
    virtual void UnusedSlot47();
    virtual void UnusedSlot48();
    virtual void UnusedSlot49();
    virtual void UnusedSlot50();
    virtual void UnusedSlot51();
    virtual void UnusedSlot52();
    virtual void UnusedSlot53();
    virtual void UnusedSlot54();
    virtual void UnusedSlot55();
    virtual void UnusedSlot56();
    virtual void UnusedSlot57();
    virtual void UnusedSlot58();
    virtual void UnusedSlot59();
    virtual void UnusedSlot60();
    virtual void UnusedSlot61();
    virtual void UnusedSlot62();
    virtual void UnusedSlot63();
    virtual void UnusedSlot64();
    virtual void UnusedSlot65();
    virtual void UnusedSlot66();
    virtual void UnusedSlot67();
    virtual void UnusedSlot68();
    virtual void UnusedSlot69();
    virtual void UnusedSlot70();
    virtual void UnusedSlot71();
    virtual void UnusedSlot72();
    virtual void UnusedSlot73();
    virtual void UnusedSlot74();
    virtual void UnusedSlot75();
    virtual Log* GetLog() const;

    void* fields[2];
};

class DisplayObjectBase : public RefCountedDisplayObject, public LogBase<DisplayObjectBase>
{
};

// src: PC_PDB_2019 0x1420b6cd0
template <class Derived>
void LogBase<Derived>::FUN_1420b6cd0(const char* pfmt, ...) const
{
    va_list argList;
    va_start(argList, pfmt);
    const Derived* self = static_cast<const Derived*>(this);
    if (self->CheckVerboseActionErrors())
    {
        Log* plog = self->GetLog();
        if (plog)
        {
            plog->LogMessageVarg(Log_ScriptWarning, pfmt, argList);
        }
    }
    va_end(argList);
}

template void LogBase<DisplayObjectBase>::FUN_1420b6cd0(const char* pfmt, ...) const;

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1420b6cd0

// @f4 0x1420b6d50
namespace f4m_1420b6d50 {
namespace Scaleform {
class LogMessageId {
    unsigned int value;
public:
    LogMessageId(unsigned int id) : value(id) {}
    LogMessageId(const LogMessageId& other) : value(other.value) {}
};
class Log {
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId id, const char* format, va_list args);
};
namespace GFx {
class State {
    uintptr_t stateData[2];
public:
    virtual ~State();
};
template<class T> class LogBase {
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
    bool VerboseErrors() const { return static_cast<const T*>(this)->IsVerboseActionErrors(); }
    void LogScriptWarning(const char* format, ...) const;
};
class LogState : public State, public LogBase<LogState> {
    Log* log;
public:
    Log* GetLog() const { return log; }
};
}}

Scaleform::Log* FUN_1421afab0();

// src: PC_PDB_2019 0x1420b6d50
template<> void Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::LogScriptWarning(const char* format, ...) const
{
    va_list args;
    va_start(args, format);
    const LogState* state = static_cast<const LogState*>(this);
    if (state->VerboseErrors()) {
        Log* log = state->GetLog() ? state->GetLog() : FUN_1421afab0();
        log->LogMessageVarg(LogMessageId(0x24000), format, args);
    }
    va_end(args);
}
}   // namespace f4m_1420b6d50

// @f4 0x1420b6dd0
namespace f4m_1420b6dd0 {
struct Allocator_1420b6dd0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* allocate(uint32_t size, uint32_t flags);
};

struct Context_1420b6dd0 {
    uint8_t unk00[0x30];
    Allocator_1420b6dd0* allocator;
};

struct Table_1420b6dd0 {
    uint8_t unk00[0x158];
    void** entries;
};

struct Object_1420b6dd0 {
    uint8_t unk00[0x28];
    Context_1420b6dd0* context;
    uint8_t unk30[0x68];
    Table_1420b6dd0* table;
};

extern "C" void* FUN_142164d40(void* object, Object_1420b6dd0* self, Context_1420b6dd0* context, void* source);

void* FUN_1420b6dd0(Object_1420b6dd0* self, void** result, int index)
{
    Table_1420b6dd0* table = self->table;
    Context_1420b6dd0* context = self->context;
    void** entries = table->entries;
    void* source = entries[(uint64_t)index];
    Allocator_1420b6dd0* allocator = context->allocator;
    void* object = allocator->allocate(0xd8, 0);
    *result = object ? FUN_142164d40(object, self, context, source) : 0;
    return result;
}
}   // namespace f4m_1420b6dd0

// @f4 0x1420b6e50
namespace f4m_1420b6e50 {
namespace Scaleform { namespace GFx { namespace AS3
{
    typedef size_t UPInt;
    typedef intptr_t SPInt;

    class GASRefCountBase;

    class Value
    {
    public:
        enum KindType
        {
            kString = 11,
            kObject = 12,
            kClass = 13,
            kFunction = 14,
            kNamespace = 15
        };

        enum { kKindMask = 0x1F };

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsObjectStrict() const { return GetKind() >= kObject && GetKind() <= kNamespace; }

        GASRefCountBase* GetGASRefCountBase() const { return value.VObj; }

        unsigned long Flags;
        void*         Bonus;
        struct VU
        {
            GASRefCountBase* VObj;
            void*            VS2;
        } value;
    };

    class STPtr
    {
    private:
        static GASRefCountBase* MakeAddr(const Value& v);

        GASRefCountBase* pObject;
    };

    // The pointer's low bits tag the kind of reference it is.
    // src: PC_PDB_2019 0x1420b6e50
    GASRefCountBase* STPtr::MakeAddr(const Value& v)
    {
        GASRefCountBase* result = 0;
        const Value::KindType kind = v.GetKind();
        if (v.IsObjectStrict() || kind == Value::kString)
        {
            GASRefCountBase* p = v.GetGASRefCountBase();
            if (p)
            {
                int tag;
                switch (kind)
                {
                case Value::kString:
                    tag = 6;
                    break;
                case Value::kObject:
                    tag = 0;
                    break;
                case Value::kClass:
                    tag = 2;
                    break;
                case Value::kFunction:
                    tag = 4;
                    break;
                default:
                    tag = -1;
                    break;
                }
                result = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<UPInt>(p) | static_cast<SPInt>(tag));
            }
        }
        return result;
    }
} } }
}   // namespace f4m_1420b6e50

// @f4 0x1420b6ec0
namespace f4m_1420b6ec0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x218];
    Object2* m218; // +0x218
};

struct Object2
{
    uint8_t pad0[0xc8];
    Object3* mc8; // +0xc8
};

struct Object3
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    uint8_t pad6c[0x14];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0x30];
    Object5* m30; // +0x30
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, void*);
};

struct Object6
{
    void* m0; // +0x0
};

void* FUN_142164f00(void*, void*);

void* FUN_1420b6ec0(Object* apArg1, Object6* apArg2)
{
    int tmp;
    Object2* value = apArg1->m218;
    tmp = 0x151;
    void* value2 = value->mc8;
    void* result = value->mc8->m80->m30->vf10(value->mc8->m68, &tmp);
    if (result != 0)
    {
        void* result2 = FUN_142164f00(result, value2);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1420b6ec0

// @f4 0x1420b6f40
namespace f4m_1420b6f40 {
struct Manager_1420b6f40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint32_t id, uint32_t* type);
};

struct Owner_1420b6f40 {
    uint8_t unk00[0x30];
    Manager_1420b6f40* manager;   
};

struct Context_1420b6f40 {
    uint8_t unk00[0x68];
    uint32_t id;                  
    uint8_t unk6c[0x14];
    Owner_1420b6f40* owner;       
};

void* FUN_142164f00(void* object, Context_1420b6f40* context);

void** FUN_1420b6f40(void** slot, Context_1420b6f40* context)
{
    uint32_t type = 0x151;
    void* found = context->owner->manager->unk50(context->id, &type);
    if (found)
        *slot = FUN_142164f00(found, context);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1420b6f40
