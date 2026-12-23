// src/f4staging/f4blk_142190000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <math.h>
#include <intrin.h>

// @f4 0x142196310
namespace f4m_142196310 {
struct ScaleformValue
{
    unsigned long m_flags;  // 0x00
    void* m_bonus;          // 0x08
    void* m_value;          // 0x10
};

struct ScaleformCheckResult
{
    ScaleformCheckResult() : m_bResult(false) {}
    ScaleformCheckResult(bool bResult) : m_bResult(bResult) {}
    ScaleformCheckResult(const ScaleformCheckResult& other) : m_bResult(other.m_bResult) {}

    bool m_bResult; // 0x00
};

class ScaleformXML
{
public:
    // src: PC_PDB_2019 0x142196310
    ScaleformCheckResult InsertChildBefore(const ScaleformValue& arChild1, const ScaleformValue& arChild2);
};

ScaleformCheckResult ScaleformXML::InsertChildBefore(const ScaleformValue& arChild1, const ScaleformValue& arChild2)
{
    return ScaleformCheckResult(false);
}
}   // namespace f4m_142196310

// @f4 0x142196320
namespace f4m_142196320 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r = true) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    unsigned int Flags; // +0x00
    unsigned int pad04;
    void* VWeak; // +0x08
    void* VObj1; // +0x10
    void* VObj2; // +0x18

    bool IsNullOrUndefined() const {
        unsigned int k = Flags & 0x1F;
        return k == 0 || (((k >= 12 && k <= 15) || k == 10) && VObj1 == 0);
    }
};

namespace Instances {
namespace fl {

class XML;

class XMLElement {
public:
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual CheckResult InsertChildAt(unsigned __int64 pos, const Value& value) { return CheckResult(false); } // +0x138

    char pad08[0x80];
    XML** ChildrenData; // +0x88
    unsigned __int64 ChildrenSize; // +0x90

    XML* ToXML(const Value& v) const;

    CheckResult InsertChildBefore_142196320(const Value& child1, const Value& child2);
};

CheckResult XMLElement::InsertChildBefore_142196320(const Value& child1, const Value& child2) {
    bool result = false;
    if (child1.IsNullOrUndefined()) {
        result = InsertChildAt(static_cast<unsigned int>(ChildrenSize), child2);
    } else {
        XML* x = ToXML(child1);
        if (x) {
            unsigned __int64 n = ChildrenSize;
            for (unsigned __int64 i = 0; i < n; ++i) {
                if (ChildrenData[i] == x) {
                    result = InsertChildAt(static_cast<unsigned int>(i), child2);
                    break;
                }
            }
        }
    }
    return CheckResult(result);
}

}
}
}
}
}
}   // namespace f4m_142196320

// @f4 0x1421964f0
namespace f4m_1421964f0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421964f0()
{
    return true;
}
}   // namespace f4m_1421964f0

// @f4 0x142196500
namespace f4m_142196500 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class GlobalObject {
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};

class GlobalObjectScript : public GlobalObject {
public:
    bool Initialized;

    bool IsInitialized() const; // src: PC_PDB_2019 0x142196500
};

bool GlobalObjectScript::IsInitialized() const // src: PC_PDB_2019 0x142196500
{
    return Initialized;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142196500

// @f4 0x142196510
namespace f4m_142196510 {
struct UnkObject_142196510 {
    uint8_t unk00[0x20];
    uint8_t flags;                  
};

uint32_t FUN_142196510(const UnkObject_142196510* obj)
{
    return (obj->flags >> 2) & 1;
}
}   // namespace f4m_142196510

// @f4 0x142196520
namespace f4m_142196520 {
// src: PC_PDB_2019 0x142196520

bool IsLeapYear(int aiYear)
{
    return aiYear % 4 == 0 && (aiYear % 100 != 0 || aiYear % 400 == 0);
}
}   // namespace f4m_142196520

// @f4 0x142196580
namespace f4m_142196580 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_142196580(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 6);
}
}   // namespace f4m_142196580

// @f4 0x142196590
namespace f4m_142196590 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142196590()
{
    return true;
}
}   // namespace f4m_142196590

// @f4 0x1421965a0
namespace f4m_1421965a0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421965a0()
{
    return true;
}
}   // namespace f4m_1421965a0

// @f4 0x1421965b0
namespace f4m_1421965b0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421965b0()
{
    return true;
}
}   // namespace f4m_1421965b0

// @f4 0x1421965c0
namespace f4m_1421965c0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421965c0()
{
    return true;
}
}   // namespace f4m_1421965c0

// @f4 0x1421965d0
namespace f4m_1421965d0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421965d0()
{
    return true;
}
}   // namespace f4m_1421965d0

// @f4 0x1421965e0
namespace f4m_1421965e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

    bool Result;
};

CheckResult IsNameStartChar(int c);

// src: PC_PDB_2019 0x1421965e0
CheckResult IsNCNameChar(int c)
{
    bool part = IsNameStartChar(c) || static_cast<unsigned>(c - '-') <= 1 || static_cast<unsigned>(c - '0') <= 9;
    if (!part)
    {
        if (c == 0xB7)
            part = true;
        else if (static_cast<unsigned>(c - 0x300) <= 0x6F || static_cast<unsigned>(c - 0x203F) <= 1)
            part = true;
    }
    return CheckResult(part && c != ':');
}

}
}
}
}   // namespace f4m_1421965e0

// @f4 0x142196660
namespace f4m_142196660 {
bool* FUN_142196740(int* state);

bool* FUN_142196660(bool* result, int ch)
{
    int state = 0;
    bool* flag = FUN_142196740(&state);
    if (*flag && ch != 0x3a)
        *result = true;
    else
        *result = false;
    return result;
}
}   // namespace f4m_142196660

// @f4 0x1421966d0
namespace f4m_1421966d0 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};

Object* FUN_142196740(void*, int);

void* FUN_1421966d0(Object2* apArg1, int apArg2)
{
    int tmp;
    if (((((FUN_142196740(&tmp, apArg2))->m0 == 0 && ((unsigned int)(apArg2 - 0x2d)) > 1) && ((unsigned int)(apArg2 - 0x30)) > 9) && apArg2 != 0xb7) && ((unsigned int)(apArg2 - 0x300)) > 0x6f)
    {
        if (((unsigned int)(apArg2 - 0x203f)) <= 1)
        {
            apArg1->m0 = 1;
            return apArg1;
        }
        apArg1->m0 = 0;
        return apArg1;
    }
    apArg1->m0 = 1;
    return apArg1;
}
}   // namespace f4m_1421966d0

// @f4 0x142196740
namespace f4m_142196740 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result; // +0x0
};



// src: PC_PDB_2019 0x142196740
CheckResult IsNameStartChar(int c)
{
    if ((((((((((((((c != 0x3a && c != 0x5f) && ((unsigned int)(c - 0x41)) > 0x19) && ((unsigned int)(c - 0x61)) > 0x19) && ((unsigned int)(c - 0xc0)) > 0x16) && ((unsigned int)(c - 0xd8)) > 0x1e) && ((unsigned int)(c - 0xf8)) > 0x207) && ((unsigned int)(c - 0x370)) > 0xd) && ((unsigned int)(c - 0x37f)) > 0x1c80) && ((unsigned int)(c - 0x200c)) > 1) && ((unsigned int)(c - 0x2070)) > 0x11f) && ((unsigned int)(c - 0x2c00)) > 0x3ef) && ((unsigned int)(c - 0x3001)) > 0xa7fe) && ((unsigned int)(c - 0xf900)) > 0x4cf) && ((unsigned int)(c - 0xfdf0)) > 0x20d)
    {
        if (((unsigned int)(c - 0x10000)) <= 0xdffff)
        {
            return CheckResult(true);
        }
        return CheckResult(false);
    }
    return CheckResult(true);
}
}
}
}
}   // namespace f4m_142196740

// @f4 0x142196820
namespace f4m_142196820 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_142196820(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 0xb);
}
}   // namespace f4m_142196820

// @f4 0x142196830
namespace f4m_142196830 {
bool FUN_142196830(uint64_t length, const char* data)
{
    if (length > 4)
    {
        if (data[0] == 'x' && data[1] == 'm' && data[2] == 'l' && data[3] == 'n' && data[4] == 's')
            return true;
    }
    return false;
}
}   // namespace f4m_142196830

// @f4 0x142196860
namespace f4m_142196860 {
struct UnkObject_142196860 {
    uint64_t unk00;
    uint64_t unk08;
    double unk10;
};

bool FUN_142196860(UnkObject_142196860* obj)
{
    double value = obj->unk10;
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits == 0x7ff0000000000000ULL;
}
}   // namespace f4m_142196860

// @f4 0x142196880
namespace f4m_142196880 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

class Instance
{
public:
    enum
    {
        CONSTANT_ClassSealed = 0x01
    };

    bool IsSealed() const;

    char          HasCodeBase[0x20];  // HasCode base
    unsigned char flags;
    long          name_ind;
    long          super_name_ind;
    long          protected_namespace_ind;
};

// src: PC_PDB_2019 0x142196880
// True when the class was declared sealed (no dynamic properties).
bool Instance::IsSealed() const
{
    return (flags & CONSTANT_ClassSealed) != 0;
}

} } } }
}   // namespace f4m_142196880

// @f4 0x142196890
namespace f4m_142196890 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

struct Array
{
    uint8_t unknown000[0x40];
    uint64_t SA;
    uint8_t unknown048[0x38];
    uint64_t unknown080;
};

}
}
}
}
}

bool FUN_142196890(const Scaleform::GFx::AS3::Instances::fl::Array* object)
{
    return object->SA > object->unknown080;
}
}   // namespace f4m_142196890

// @f4 0x1421968a0
namespace f4m_1421968a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
};


bool FUN_1421968a0(Object* apArg1)
{
    return (apArg1->m0 > apArg1->m40);
}
}   // namespace f4m_1421968a0

// @f4 0x1421968b0
namespace f4m_1421968b0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1421968b0(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 5);
}
}   // namespace f4m_1421968b0

// @f4 0x1421968c0
namespace f4m_1421968c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
};


bool FUN_1421968c0(Object* apArg1)
{
    return ((void*)apArg1 == (void*)apArg1->m30->m1a8);
}
}   // namespace f4m_1421968c0

// @f4 0x1421968d0
namespace f4m_1421968d0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1421968d0(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 7);
}
}   // namespace f4m_1421968d0

// @f4 0x1421968e0
namespace f4m_1421968e0 {
namespace Scaleform
{
namespace GFx
{

class ASStringNode
{
public:
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;
    unsigned GetLength() const;
    char operator[](unsigned index) const
    {
        return pNode->pData[index];
    }
};

class ASString : public ASConstString
{
};

namespace AS3
{

class CheckResult
{
public:
    CheckResult(bool r) : Result(r)
    {
    }
    ~CheckResult()
    {
    }
    bool Result;
};

__declspec(noalias) CheckResult IsNameStartChar(int c);

// src: PC_PDB_2019 0x1421968e0
CheckResult IsValidName(const ASString& name)
{
    if (name.GetLength() == 0)
        return CheckResult(false);

    if (!IsNameStartChar(name[0]).Result)
        return CheckResult(false);

    const unsigned nameSize = name.GetLength();
    for (unsigned i = 1; i < nameSize; ++i)
    {
        char ch = name[i];
        if (IsNameStartChar(ch).Result)
            continue;
        if ((unsigned)(ch - '-') <= 1)
            continue;
        if ((unsigned)(ch - '0') <= 9)
            continue;
        if (ch == 0xB7)
            continue;
        if ((unsigned)(ch - 0x300) <= 0x6F)
            continue;
        if ((unsigned)(ch - 0x203F) <= 1)
            continue;
        return CheckResult(false);
    }
    return CheckResult(true);
}

}
}
}
}   // namespace f4m_1421968e0

// @f4 0x1421969c0
namespace f4m_1421969c0 {
bool FUN_1421ae840(int character);

struct StringResult_1421969c0 {
    char* data;
    uint8_t unk08[0x18];
    uint32_t length;
};

struct StringHolder_1421969c0 {
    StringResult_1421969c0* string;
};

bool FUN_1421969c0(StringHolder_1421969c0* holder)
{
    uint32_t index = 0;
    uint32_t length = holder->string->length;
    if (index < length) {
        do {
            char character = holder->string->data[index];
            if (!FUN_1421ae840((int)(signed char)character))
                return false;
            index++;
        } while (index < holder->string->length);
    }
    return true;
}
}   // namespace f4m_1421969c0

// @f4 0x142196a20
namespace f4m_142196a20 {
extern uint64_t FUN_142192b60(void);

double FUN_142196a20(int64_t argument1)
{
  int value1;

  value1 = (int)FUN_142192b60();
  return (double)value1 + *(double *)(argument1 + 0x48);
}
}   // namespace f4m_142196a20

// @f4 0x142196a50
namespace f4m_142196a50 {
struct Source_142196a50
{
    void* unk00;   
};

int FUN_1421ac6b0(Source_142196a50* source);
void FUN_1421ac840(void* self, void* arg, int value, uint8_t flag);

void FUN_142196a50(void* self, Source_142196a50* source, uint8_t flag)
{
    void** innerPtr = *(void***)source;
    void* inner = *innerPtr;
    int value = FUN_1421ac6b0(source);
    FUN_1421ac840(self, inner, value, flag);
}
}   // namespace f4m_142196a50

// @f4 0x142196aa0
namespace f4m_142196aa0 {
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
    void LogWarning(const char* format, ...) const;
};
class LogState : public State, public LogBase<LogState> {
    Log* log;
public:
    Log* GetLog() const { return log; }
};
}}

Scaleform::Log* FUN_1421afab0();

// src: PC_PDB_2019 0x142196aa0
template<> void Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::LogWarning(const char* format, ...) const
{
    va_list args;
    va_start(args, format);
    const LogState* state = static_cast<const LogState*>(this);
    Log* log = state->GetLog() ? state->GetLog() : FUN_1421afab0();
    log->LogMessageVarg(LogMessageId(0x21000), format, args);
    va_end(args);
}
}   // namespace f4m_142196aa0

// @f4 0x142196b00
namespace f4m_142196b00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    unsigned char m38;
    uint8_t pad39[0xf];
    unsigned char m48;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x8];
    unsigned char m48;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x8];
    unsigned char m48;
};

void FUN_142080fd0(void*, void*);
void* FUN_1420b77d0(void*, void*, int, void*, void*);

void* FUN_142196b00(Object3* apArg1, Object* apArg2, Object2* apArg3)
{
    void* result;
    uint64_t i;
    Object5* current;
    void* namespaceValue;

    result = FUN_1420b77d0(apArg2->m30, apArg1, 0, &apArg2->m38, &apArg2->m48);
    if (apArg3 != nullptr)
    {
        uint64_t count = (uint64_t)apArg3->m8;
        i = 0;
        if (count != 0)
        {
            namespaceValue = apArg1->m0->m38;
            current = (Object5*)apArg3->m0;
            do
            {
                Object6* item = current->m0;
                if (item->m38 == namespaceValue)
                {
                    FUN_142080fd0(&apArg1->m0->m48, (uint8_t*)item + 0x48);
                    break;
                }
                ++i;
                current = (Object5*)((uint8_t*)current + 8);
            } while (i < count);
        }
    }
    return apArg1;
}
}   // namespace f4m_142196b00

// @f4 0x142196b90
namespace f4m_142196b90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
    uint8_t pad88[0x50];
    void* md8; // +0xd8
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30; // +0x30
};

struct Object4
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
    virtual Object5* vf10(int, int, void*);
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    void* m50; // +0x50
};

struct Object6
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebf030[];
void FUN_142166240(Object5*, void*);

void* FUN_142196b90(Object* apArg1, Object6* apArg2, void* apArg3, void* apArg4)
{
    void* value = apArg1->m28->md8;
    Object5* result = (Object5*)(apArg1->m28->m80->m30->vf10(0 + 0x58, 0, apArg4));
    if (result != 0)
    {
        FUN_142166240(result, value);
        result->m48 = apArg4;
        result->m0 = DAT_142ebf030;
        result->m50 = apArg3;
        apArg2->m0 = result;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace f4m_142196b90

// @f4 0x142196d30
namespace f4m_142196d30 {
extern void* DAT_142ebde80;

void* FUN_142165a60(void* object, void* key, void* typeInfo);

struct AllocatorHolder_142196d30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* allocator;
};

struct AllocatorVtable_142196d30
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* (*unk50)(void* self, uint32_t size, uint32_t flags);
};

struct AllocatorObject_142196d30
{
    AllocatorVtable_142196d30* vtable;
};

void** FUN_142196d30(void** slot, AllocatorHolder_142196d30* holder)
{
    AllocatorObject_142196d30* allocator = (AllocatorObject_142196d30*)holder->allocator;
    void* object = allocator->vtable->unk50(allocator, 0xf0, 0);

    if (object)
        *slot = FUN_142165a60(object, holder, &DAT_142ebde80);
    else
        *slot = 0;

    return slot;
}
}   // namespace f4m_142196d30

// @f4 0x142196da0
namespace f4m_142196da0 {
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    double POSITIVE_INFINITY();
    inline bool IsNonFinite(double value) {
        const uint64_t exponent = 0x7ff0000000000000ULL;
        return (*reinterpret_cast<const uint64_t*>(&value) & exponent) == exponent;
    }
}
namespace AS3 { namespace Instances { namespace fl {
class Date {
public:
    static double MakeDay(double, double, double);
    struct DateHolder {
        double Entries[3];
        double TimeInDay, TZA;
        double MakeDate() const;
    };
};
// src: PC_PDB_2019 0x142196da0
 double Date::DateHolder::MakeDate() const
{
    double value = MakeDay(Entries[0], Entries[1], Entries[2]) * 86400000.0 + TimeInDay - TZA;
    if (NumberUtil::IsNonFinite(value) || fabs(value) > 8.64e15)
        return NumberUtil::POSITIVE_INFINITY();
    return value > 0.0 ? floor(value) : ceil(value);
}
}}}}}
}   // namespace f4m_142196da0

// @f4 0x142196e30
namespace f4m_142196e30 {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
double POSITIVE_INFINITY();
}

namespace AS3 {
namespace Instances {
namespace fl {

class Date {
public:
    static double MakeTime(double hour, double minute, double second, double milli);
    static double MakeDay(double year, double month, double day);

    class Parser {
    public:
        bool Valid;
        bool HasYear;
        bool HasMonth;
        bool HasDay;
        bool HasTime;
        bool HasTZA;
        int Month;
        int Day;
        int Year;
        int DayOfWeek;
        int TZA;
        int Hour;
        int Minute;
        int Sec;

        double MakeDate(int localTZA) const;
    };
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142196e30
double Scaleform::GFx::AS3::Instances::fl::Date::Parser::MakeDate(int localTZA) const
{
    if (!Valid)
        return Scaleform::GFx::NumberUtil::POSITIVE_INFINITY();

    int tza = localTZA;
    if (HasTZA)
        tza = TZA;

    double time = MakeTime((double)Hour, (double)Minute, (double)Sec, 0.0);
    double day = MakeDay((double)Year, (double)Month, (double)Day);
    double t = day * 86400000.0 + time - (double)tza;

    uint64_t bits;
    memcpy(&bits, &t, sizeof(bits));
    if ((bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL || fabs(t) > 8.64e15)
        return Scaleform::GFx::NumberUtil::POSITIVE_INFINITY();

    if (t > 0)
        return floor(t);
    return ceil(t);
}
}   // namespace f4m_142196e30

// @f4 0x142196f50
namespace f4m_142196f50 {
struct TimeData_142196f50
{
    double unk00; 
    double unk08; 
    double unk10; 
    double unk18; 
    double unk20; 
    double unk28; 
};

extern "C" double DAT_142ec3ad8;
extern "C" double DAT_142ec3af8;

extern "C" double FUN_142198bb0(double a, double b, double c, double d);
extern "C" double FUN_1421ae900();
extern "C" double fabs(double value);
extern "C" double floor(double value);
extern "C" double ceil(double value);

double FUN_142196f50(TimeData_142196f50* data)
{
    double base = FUN_142198bb0(data->unk00, data->unk08, data->unk10, data->unk18);

    __m128d field = _mm_load_sd(&data->unk20);
    __m128d product = _mm_mul_sd(field, _mm_load_sd(&DAT_142ec3ad8));
    double scaled = _mm_cvtsd_f64(product) + base - data->unk28;

    union { double d; uint64_t u; } bits;
    bits.d = scaled;
    if ((bits.u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL || fabs(scaled) > DAT_142ec3af8)
        return FUN_1421ae900();

    return scaled > 0.0 ? floor(scaled) : ceil(scaled);
}
}   // namespace f4m_142196f50

// @f4 0x142196ff0
namespace f4m_142196ff0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142196ff0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
    class MbiInd
    {
    };
}
}}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    GFx::Double __cdecl FUN_1421ae900();
    inline bool __stdcall IsNaNOrInfinity(Double v)
    {
        typedef char assertion_failed___FILE___113[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return ((u.I & 0x7FF0000000000000) == 0x7FF0000000000000);
    }
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
private:
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Date : public Instances::fl::Object
    {
    public:
        static const int   DAT_142ebd610[2][12];
        static bool     IsLeapYear(int year);
        static Double   DayFromYear(Double year);
        static Double   MakeDay(Double year, Double month, Double date);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
// @f4-second-body 0x142196520
    bool Date::IsLeapYear(int y)
    {
        return (0 == (y % 4)) && ((y % 100) || (0 == (y % 400)));
    }
// @f4-second-body 0x142184620
    Double Date::DayFromYear(Double year)
    {
        return 365 * (year - 1970) +
               floor((year - 1969)/4) -
               floor((year - 1901)/100) +
               floor((year - 1601)/400);
    }
    Double Date::MakeDay(Double year, Double month, Double date)
    {
        if (NumberUtil::IsNaNOrInfinity(year + month + date))
            return NumberUtil::FUN_1421ae900();
        year  = (Double)(int)year;
        month = (Double)(int)month;
        date  = (Double)(int)date;
        year += floor(month / 12);
        month = fmod(month, 12);
        if (month < 0)
            month += 12;
        Double daysInYear  = floor(DayFromYear(year));
        int    leapYear    = IsLeapYear((int)year) ? 1 : 0;
        int    monthIndex = (int)month;
        int    daysinMonth = (monthIndex == 0) ? 0 : DAT_142ebd610[leapYear][monthIndex-1];
        return daysInYear + daysinMonth + date - 1;
    }
}}
}}}
}   // namespace f4m_142196ff0
