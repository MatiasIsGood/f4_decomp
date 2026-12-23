// src/f4staging/f4blk_141330000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1413380f0
namespace f4m_1413380f0 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
void __fastcall FUN_1426f0960(void* var);
void __fastcall FUN_1426ef070(void* var, const void* s);
uint32_t __fastcall FUN_1404de1a0(const void* var);
}

struct MemCtx_1413380f0 {
    uint32_t saved;
    MemCtx_1413380f0(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_1413380f0() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_1413380f0 {
    uint64_t raw;
    TypeInfo_1413380f0() {}
    TypeInfo_1413380f0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_1413380f0 {
    TypeInfo_1413380f0 type;
    uint64_t value;
    Variable_1413380f0() {}
    Variable_1413380f0(TypeInfo_1413380f0 ty) : type(ty), value(0) {}
    ~Variable_1413380f0() { FUN_1426f0960(this); }
    void Swap(Variable_1413380f0& other) {
        TypeInfo_1413380f0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_1413380f0 {
    uint64_t pad;
    Variable_1413380f0* data;
};

struct Src_1413380f0 {
    const void* f00;
    uint64_t f08;
    const bool* f10;
};

// src: PC_PDB_2019 0x1413380f0
bool PackStruct_1413380f0(const Src_1413380f0& src, VarArray_1413380f0& outArr) {
    MemCtx_1413380f0 ctx(0x12);
    FUN_140551440(&outArr, 2);
    {
        Variable_1413380f0 tmp(TypeInfo_1413380f0(2));
        FUN_1426ef070(&tmp, src.f00);
        tmp.Swap(outArr.data[0]);
    }
    {
        bool b1 = *src.f10;
        Variable_1413380f0 tmp(TypeInfo_1413380f0(5));
        if (FUN_1404de1a0(&tmp) == 5) {
            tmp.value = b1 ? 1ull : 0ull;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_1413380f0

// @f4 0x141338390
namespace f4m_141338390 {
// src: PC_PDB_2019 0x141338390

extern "C" unsigned int _tls_index;
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

namespace BSScript {
class TypeInfo {
public:
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    TypeInfo() {}
    TypeInfo(unsigned int t) { raw = 0; type = t; }
};
class Variable {
public:
    TypeInfo m_type;
    unsigned __int64 m_data;
    void FromString(BSFixedString const&);
private:
    void Cleanup();
    friend struct VarAccess;
};
struct VarAccess { static void cleanup(Variable& v) { v.Cleanup(); } };
}
class BSScrapArrayAllocator {};
template<class T, class A>
class BSTArray {
public:
    bool SetSize(unsigned int);
    char pad00[8];
    T* data;
};
extern "C" void FUN_141339590(BSScript::Variable&, void*, void*);
struct Captures { void* string; void* second; void* message; };
struct Saved { unsigned int v; };
struct ArgsRef { BSTArray<BSScript::Variable,BSScrapArrayAllocator>* p; };
struct U64W { unsigned __int64 v; };

static inline void swap64(unsigned __int64& a, unsigned __int64& b)
{
    unsigned __int64 tmp = a;
    a = b;
    b = tmp;
}

extern "C" bool FUN_141338390(Captures* self, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* arArgs)
{
    ArgsRef ar = { arArgs };
    Saved sv = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x12;

    ar.p->SetSize(2);

    BSScript::Variable temp;
    temp.m_type = BSScript::TypeInfo(2);
    temp.m_data = 0;
    temp.FromString(*(BSFixedString*)self->string);

    BSScript::Variable* vars = ar.p->data;
    U64W keep = { temp.m_type.raw };
    temp.m_type.raw = vars[0].m_type.raw;
    vars[0].m_type.raw = keep.v;
    swap64(temp.m_data, vars[0].m_data);
    BSScript::VarAccess::cleanup(temp);

    FUN_141339590(temp, *(void**)self->message, self->second);
    BSScript::Variable* vars2 = ar.p->data;
    U64W keep2 = { temp.m_type.raw };
    temp.m_type.raw = vars2[1].m_type.raw;
    vars2[1].m_type.raw = keep2.v;
    swap64(temp.m_data, vars2[1].m_data);
    BSScript::VarAccess::cleanup(temp);

    DAT_146a8c9c0 = sv.v;
    return true;
}
}   // namespace f4m_141338390

// @f4 0x1413384d0
namespace f4m_1413384d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
};

struct Object2
{
    Object4* m0;
    Object3* m8;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int vf5(int, void*);
    uint8_t pad8[0x8];
    Object5* m10;
    unsigned char m18;
};

struct Object5
{
    uint8_t pad0[0x10];
    Object6* m10;
};

struct Object6
{
    void* m0;
};

extern "C" int FUN_140466520(void*, unsigned __int64);

unsigned int FUN_1413384d0(Object2* apArg1, Object* apArg2)
{
    void* tmp = apArg1->m8->vf8(apArg2->m0);
    Object4* storage = apArg1->m0;
    int result;
    if (storage->m18 != 0 && storage->m10 != 0)
    {
        result = FUN_140466520(storage, 8);
        if (result == 0)
        {
            Object5* buffer = storage->m10;
            Object6* ptr = buffer->m10;
            ptr->m0 = tmp;
            ++buffer->m10;
        }
    }
    else
    {
        result = storage->vf5(8, &tmp);
    }
    return result == 0;
}
}   // namespace f4m_1413384d0

// @f4 0x141338580
namespace f4m_141338580 {
struct Provider141338580 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator141338580 {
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
    virtual void unk50();
    virtual bool check(void* captured, void* arg);
};

struct Context141338580 {
    Provider141338580* provider;
    Validator141338580* validator;
};

struct ErrorCapture141338580 {
    void* vtable;
    void** capturedPtr;
};

struct Message141338580 {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString141338580 {
    void* data;
};

struct ErrorHandler141338580 {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture141338580* capture, uint32_t flags);
    long refCount;
};

struct Global141338580 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler141338580* handler;
};

extern Global141338580* DAT_1458d3308;
extern "C" char DAT_142d90b40[];

void FUN_14270a120(ErrorCapture141338580* capture);
void FUN_141b41ca0(ErrorString141338580* message);
void FUN_141b41e60(ErrorString141338580* message);
void FUN_14270a140(ErrorCapture141338580* capture);

bool FUN_141338580(Context141338580* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler141338580* handler = 0;
        ErrorHandler141338580* candidate = DAT_1458d3308->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message141338580 msg;
        msg.m_captured = &captured;
        FUN_14270a120((ErrorCapture141338580*)&msg.m_vtable);
        msg.m_vtable = DAT_142d90b40;
        msg.m_functor = &msg.m_captured;
        FUN_141b41ca0((ErrorString141338580*)&msg.m_msg);

        handler->report((ErrorCapture141338580*)&msg.m_vtable, 2);

        FUN_141b41e60((ErrorString141338580*)&msg.m_msg);
        FUN_14270a140((ErrorCapture141338580*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace f4m_141338580

// @f4 0x1413386b0
namespace f4m_1413386b0 {
extern "C" {
    extern const char DAT_142d90a50[];
    extern const char DAT_142c4bb83[];
    void FUN_140550b00(void* buf, const char* fmt, void* arg);
    void FUN_141b41e70(void* dst, const char* s);
}

struct _FmtBuf_1413386b0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_1413386b0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_1413386b0(void*** a, void* dst) {
    _FmtBuf_1413386b0 b;
    FUN_140550b00(&b, DAT_142d90a50, **a);
    FUN_141b41e70(dst, b.CStr());
}
}   // namespace f4m_1413386b0

// @f4 0x141338750
namespace f4m_141338750 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    int FUN_141338750(Object* apArg2);
};

struct StackObj30
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142d90b58[];
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);
int FUN_141b42170(void*);
void* FUN_1426ec110(void*);
void FUN_14270a120(void*);
void FUN_14270a140(void*);
void FUN_14270a8f0(void*, void*, unsigned int);
bool FUN_142710cc0(void*, void*);

int Object2::FUN_141338750(Object* apArg2)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    if (apArg2->m0 != 0 && FUN_1426ec110(apArg2->m0) == this->m18)
    {
        if (FUN_141b42170(this->m20) == 0 || FUN_142710cc0(this->m20, apArg2->m0) != 0)
        {
            (&tmp2.m20)[0] = apArg2;
            (&tmp2.m8)[0] = this->m0;
            (&tmp2.m10)[0] = this->m8;
            (&tmp2.m18)[0] = this->m10;
            void* value2 = this->m28;
            FUN_14270a120(&tmp);
            tmp.m0 = DAT_142d90b58;
            tmp.m8 = &tmp2.m8;
            FUN_141b41ca0(&tmp2.m0);
            FUN_14270a8f0(value2, &tmp, 0);
            FUN_141b41e60(&tmp2.m0);
            FUN_14270a140(&tmp);
        }
    }
    return 1;
}
}   // namespace f4m_141338750

// @f4 0x141338850
namespace f4m_141338850 {
class BSFixedString
{
public:
    BSFixedString &operator=(const char *text);
};

struct Source
{
    void *object;
};

struct Registration
{
    const char *prefix;
    const char *name;
    const char *event;
    Source *source;
};

struct TextBuffer
{
    char data[1024];
    const char *text;
    uint32_t length;
};

void FUN_1426ec040(void *object, char *buffer, uint32_t size, int flags);
void FUN_140550b00(TextBuffer *buffer, const char *format, ...);
extern char DAT_142c4bb83;

void FUN_141338850(Registration *registration, BSFixedString *result)
{
    char name[1024];
    FUN_1426ec040(registration->source->object, name, 1024, 0);
    TextBuffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    FUN_140550b00(&buffer, "%s%s is registered for %s \"%s\"", registration->prefix,
                  name, registration->name, registration->event);
    *result = buffer.text ? buffer.text : &DAT_142c4bb83;
}
}   // namespace f4m_141338850

// @f4 0x141338900
namespace f4m_141338900 {
uint64_t FUN_141b41fe0(uint64_t);

int64_t FUN_141338900(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult161 = FUN_141b41fe0(arg3);
    const uint64_t callResult271 = FUN_141b41fe0(arg2);
    const uint32_t callResult381 = static_cast<uint32_t>(_stricmp(reinterpret_cast<const char*>(callResult271), reinterpret_cast<const char*>(callResult161)));
    return static_cast<int64_t>(static_cast<int32_t>(callResult381));
}
}   // namespace f4m_141338900

// @f4 0x141338940
namespace f4m_141338940 {
extern "C" const char* FUN_141b41fe0(void* object);

// src: reasoned name — compares two objects' names case-insensitively.
int64_t FUN_141338940(void* self, void* other)
{
    const char* otherName = FUN_141b41fe0(other);
    const char* ownName = FUN_141b41fe0(self);
    return _stricmp(ownName, otherName);
}
}   // namespace f4m_141338940

// @f4 0x1413389a0
namespace f4m_1413389a0 {
uint64_t FUN_141b41fe0(uint64_t);
uint64_t FUN_140479de0(uint64_t, uint64_t, uint8_t);

bool FUN_1413389a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141b41fe0(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = FUN_140479de0(value2, callResult1, 1);
    return static_cast<uint32_t>(callResult2) == 0;
}
}   // namespace f4m_1413389a0

// @f4 0x141338cb0
namespace f4m_141338cb0 {
uint64_t FUN_140466660(uint64_t, uint64_t, uint8_t);

bool FUN_141338cb0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = FUN_140466660(value1, arg2, 1);
    return static_cast<uint32_t>(callResult1) == 0;
}
}   // namespace f4m_141338cb0

// @f4 0x141338d10
namespace f4m_141338d10 {
struct ScatterTableEntry1412f4d80;

struct ScatterTable1412f4d80 {
    uint8_t reserved[0x10];
    uint8_t buckets[0x20];
    ScatterTableEntry1412f4d80* entry;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& out, uint64_t data, uint32_t len);
}

bool FUN_1412f4d80(ScatterTable1412f4d80* table,
                   ScatterTableEntry1412f4d80* entry,
                   uint32_t crc,
                   const uint64_t* key,
                   uint64_t* scratch);

struct Closure {
    const uint64_t* key;
};

struct Argument {
    ScatterTable1412f4d80* table;
};

bool FUN_141338d10(Closure* self, Argument* arg) {
    const uint64_t* key = self->key;
    ScatterTable1412f4d80* table = arg->table;
    uint32_t crc;
    uint8_t scratch;
    BSCRC32::GenerateCRC(crc, *key, 0);
    return FUN_1412f4d80(
        reinterpret_cast<ScatterTable1412f4d80*>(table->buckets),
        table->entry, crc, key, reinterpret_cast<uint64_t*>(&scratch));
}
}   // namespace f4m_141338d10

// @f4 0x141338f40
namespace f4m_141338f40 {
namespace BSScript {

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo() : uiRawType(0) {}
    explicit TypeInfo(RawType aeType) : uiRawType(0) { eRawType = aeType; }

    RawType GetRawType() const;

    union
    {
        RawType eRawType;
        unsigned __int64 uiRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    Variable() : uiValue(0) {}
    explicit Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetUInt(unsigned int auiValue)
    {
        if (VarType.GetRawType() == TypeInfo::kInt)
            uiValue = auiValue;
    }

    Variable& operator=(Variable&& arRHS)
    {
        TypeInfo type = arRHS.VarType;
        arRHS.VarType = VarType;
        VarType = type;
        unsigned __int64 value = arRHS.uiValue;
        arRHS.uiValue = uiValue;
        uiValue = value;
        return *this;
    }

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08

private:
    void Cleanup();
};

}   // namespace BSScript

// src: PC_PDB_2019 (BSScrapArrayAllocator: scrap heap, block, capacity)
class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;       // 00
    void* pData;            // 08
    uint32_t uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSTArray<T, BSScrapArrayAllocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->pData)[auiIndex]; }
};

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

// The lambda from BGSGameScriptMenuEventHandler.cpp that packs the captured int as the event's only script argument.
struct PackMenuEventIntArgFunctor
{
    const unsigned int& ruiValue;

    bool operator()(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const throw();
};

// src: PC_PDB_2019 0x141338f40
bool PackMenuEventIntArgFunctor::operator()(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const throw()
{
    MemoryContextScope kScope(0x12);
    arArgs.SetSize(1);
    unsigned int uiValue = ruiValue;
    BSScript::TypeInfo kType(BSScript::TypeInfo::kInt);
    BSScript::Variable kArg(kType);
    kArg.SetUInt(uiValue);
    arArgs[0] = static_cast<BSScript::Variable&&>(kArg);
    return true;
}
}   // namespace f4m_141338f40
