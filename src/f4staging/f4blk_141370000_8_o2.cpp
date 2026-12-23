// src/f4staging/f4blk_141370000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <new>
#include <ctype.h>
#include <functional>

// @f4 0x1413781c0
namespace f4m_1413781c0 {
struct SpinLock
{
    long ownerThread;
    long depth;

    void Release()
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void FUN_1400244d0(SpinLock* lock, uint32_t spinCount);

struct ScopedLock
{
    SpinLock* lock;

    void Acquire(SpinLock* target)
    {
        lock = target;
        FUN_1400244d0(lock, 0);
    }

    void Release()
    {
        if (lock)
            lock->Release();
    }
};

struct SynchronizedCounter
{
    void* dispatch;
    void* context;
    SpinLock lock;
    uint32_t count;

    void FUN_1413781c0();
};

void SynchronizedCounter::FUN_1413781c0()
{
    ScopedLock guard;
    guard.Acquire(&lock);
    ++count;
    guard.Release();
}
}   // namespace f4m_1413781c0

// @f4 0x141378220
namespace f4m_141378220 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other) throw();
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

// An object waiting on several pending results: when the last one arrives, it is notified with the stored value.  src: reasoned (layout from use)
class PendingResultCounter141378220 {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void OnAllResultsReady(PapyrusVariable* value);

    void ReleasePendingResult_141378220();

    void* unk08;
    BSSpinLock lock;
    uint32_t pending;
    PapyrusVariable result;
};

// src: reasoned name (under the lock, counts one pending result down; when none remain, notifies with a copy of the stored value)
void PendingResultCounter141378220::ReleasePendingResult_141378220()
{
    PapyrusVariable value;
    uint32_t remaining;
    {
        BSAutoLock guard(&lock);
        if (pending)
            --pending;
        remaining = pending;
        if (!remaining)
            FUN_1426f0fb0(&value, &result);
    }
    if (!remaining)
        OnAllResultsReady(&value);
    FUN_1426f0960(&value);
}
}   // namespace f4m_141378220

// @f4 0x1413782d0
namespace f4m_1413782d0 {
// The part of the target's vtable this function uses.  src: reasoned name
struct QueryTarget;

struct QueryTargetVtable
{
    void* m_pUnused[0x10 / 8];
    bool (*m_pQuery)(QueryTarget* aSelf);
};

// The object whose virtual function answers the query.  src: reasoned name
struct QueryTarget
{
    QueryTargetVtable* m_pVtable;  // +0x00
};

// The holder of the target.  src: reasoned name
struct QueryHolder
{
    char pad0[0x30];
    QueryTarget* m_pTarget;  // +0x30
};

// Asks the held target, or answers false when there is none.
// src: reasoned name
bool FUN_1413782d0(QueryHolder* self)
{
    QueryTarget* target = self->m_pTarget;
    if (target != NULL)
        return ((QueryTargetVtable*)target->m_pVtable)->m_pQuery(target);
    return false;
}
}   // namespace f4m_1413782d0

// @f4 0x1413782f0
namespace f4m_1413782f0 {
struct Obj {
    char m_pad_0[0x30];
    char m_arr[1];
};

extern "C" void FUN_1404341e0(unsigned __int64, void*);
void FUN_1413782f0(Obj* self, unsigned __int64 a) { FUN_1404341e0(a, self->m_arr); }
}   // namespace f4m_1413782f0

// @f4 0x141378310
namespace f4m_141378310 {
// FUN_141378310: calls virtual function 1 of the object held at +0x30.
// src: reasoned (name unknown)
class Inner_141378310 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_141378310 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    Inner_141378310* inner;  // 30

    void FUN_141378310();
};

void Object_141378310::FUN_141378310()
{
    inner->Unk01();
}
}   // namespace f4m_141378310

// @f4 0x141378330
namespace f4m_141378330 {
// Write buffer of a save stream: capacity, start of the data, write cursor.
struct SaveBuffer {
    size_t capacity;
    char* start;
    char* cursor;
};

class SaveStorage {
public:
    virtual ~SaveStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int Write(size_t size, const void* data);

    int FUN_140466520(size_t size);

    // Writes one value, through the buffer when buffering is on.
    template <class T>
    int WriteValue(T value) {
        if (buffered && buffer) {
            if (FUN_140466520(sizeof(T)) != 0) return 1;
            SaveBuffer* target = buffer;
            *reinterpret_cast<T*>(target->cursor) = value;
            target->cursor += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &value);
    }

    uint64_t unk08;
    SaveBuffer* buffer;
    bool buffered;
};

class LatentCallback {
public:
    virtual ~LatentCallback();

    bool FUN_141378330(SaveStorage& storage);

    uint8_t unk08[0x30];
    uint32_t unk38;
    uint8_t unk3C;
};

// Saves the callback's id and its flag.
bool LatentCallback::FUN_141378330(SaveStorage& storage) {
    if (storage.WriteValue(unk38) != 0 || storage.WriteValue(unk3C != 0) != 0) return false;
    return true;
}
}   // namespace f4m_141378330

// @f4 0x141378420
namespace f4m_141378420 {
struct Tag {};

struct RefObject_141378420
{
    virtual void Release(uint32_t flags) = 0;              
    long refCount;                                         
};

struct Global_141378420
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
    void* unk50;                                           
    void* unk58;                                           
    void* unk60;                                           
    void* unk68;                                           
    void* unk70;                                           
    void* unk78;                                           
    void* unk80;                                           
    void* unk88;                                           
    void* unk90;                                           
    void* unk98;                                           
    void* unkA0;                                           
    void* unkA8;                                           
    RefObject_141378420* replacement;                      
};

struct Object_141378420
{
    void* unk00;                                           
    void* unk08;                                           
    void* unk10;                                           
    void* unk18;                                           
    void* unk20;                                           
    void* unk28;                                           
    RefObject_141378420* ref;                              
    uint32_t value;                                        
    uint8_t flag;                                          
};

struct Accessor_141378420
{
    virtual void unk00() = 0;                              
    virtual void unk08() = 0;                              
    virtual void unk10() = 0;                              
    virtual void unk18() = 0;                              
    virtual uint32_t getValue(uint32_t kind, void* out) = 0; 
};

extern Global_141378420* DAT_1458d3308;

bool FUN_141378420(Object_141378420* object, Accessor_141378420* accessor, Tag)
{
    Global_141378420* global = DAT_1458d3308;
    RefObject_141378420* previous = object->ref;
    RefObject_141378420* incoming = global->replacement;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        object->ref = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }

    uint32_t firstValue;
    uint32_t firstStatus = accessor->getValue(4, &firstValue);
    if (firstStatus == 0)
        object->value = firstValue;

    uint8_t flag = 0;
    uint8_t secondValue;
    bool result;
    if (firstStatus == 0 && accessor->getValue(1, &secondValue) == 0)
    {
        flag = secondValue;
        result = true;
    }
    else
        result = false;

    object->flag = flag != 0;
    return result;
}
}   // namespace f4m_141378420

// @f4 0x1413784e0
namespace f4m_1413784e0 {
// src: PC_PDB_2019 0x1413784e0
// `anonymous namespace'::LatentCallback::CallImpl (Game/Script/BGSGameVM.cpp): hands a latent native call's result back to the VM.

namespace BSScript
{
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kVar = 6
        };

        TypeInfo() : uiData(0) { eRawType = kNone; }
        TypeInfo(RawType aeType) : uiData(0) { eRawType = aeType; }

        RawType GetRawType() const;

        union {
            uint64_t uiData;
            RawType eRawType;
        };
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}
        Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
        ~Variable() { Cleanup(); }

        void FromVar(const Variable& arVar) throw();

        TypeInfo VarType;        // 00
        uint64_t uiValue;        // 08

    private:
        void Cleanup() throw();
    };

    class IVirtualMachine
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual void VirtualSlot12();
        virtual void VirtualSlot13();
        virtual void VirtualSlot14();
        virtual void VirtualSlot15();
        virtual void VirtualSlot16();
        virtual void VirtualSlot17();
        virtual void VirtualSlot18();
        virtual void VirtualSlot19();
        virtual void VirtualSlot20();
        virtual void VirtualSlot21();
        virtual void VirtualSlot22();
        virtual void VirtualSlot23();
        virtual void VirtualSlot24();
        virtual void VirtualSlot25();
        virtual void VirtualSlot26();
        virtual void VirtualSlot27();
        virtual void VirtualSlot28();
        virtual void VirtualSlot29();
        virtual void VirtualSlot30();
        virtual void VirtualSlot31();
        virtual void VirtualSlot32();
        virtual void VirtualSlot33();
        virtual void VirtualSlot34();
        virtual void VirtualSlot35();
        virtual void VirtualSlot36();
        virtual void VirtualSlot37();
        virtual void VirtualSlot38();
        virtual void VirtualSlot39();
        virtual void VirtualSlot40();
        virtual void VirtualSlot41();
        virtual void VirtualSlot42();
        virtual void VirtualSlot43();
        virtual void VirtualSlot44();
        virtual void VirtualSlot45();
        virtual void VirtualSlot46();
        virtual void VirtualSlot47();
        virtual void VirtualSlot48();
        virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arVal);   // 49
    };
}

extern unsigned int DAT_145a69260;              // guard of noneVar
extern BSScript::Variable DAT_145a69250;        // noneVar
void FUN_142bd23c0();                           // atexit destructor of noneVar
extern "C" int atexit(void (*apFunc)());

namespace
{
    // the shared "none" value returned by latent functions without a result
    inline const BSScript::Variable& GetNoneVar() throw()
    {
        if (!(DAT_145a69260 & 1)) {
            DAT_145a69260 |= 1;
            new (&DAT_145a69250) BSScript::Variable();
            atexit(FUN_142bd23c0);
        }
        return DAT_145a69250;
    }

    class LatentCallback
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void CallImpl(const BSScript::Variable& aRetVal) throw();   // 11

        char cBase[0x30 - 0x08];                 // 08 callback base data
        BSScript::IVirtualMachine* pVM;          // 30
        uint32_t uiStackID;                      // 38
        bool bReturnValue;                       // 3C
    };

    void LatentCallback::CallImpl(const BSScript::Variable& aRetVal) throw()
    {
        if (bReturnValue) {
            if (aRetVal.VarType.GetRawType() == BSScript::TypeInfo::kVar) {
                pVM->ReturnFromLatent(uiStackID, aRetVal);
            } else {
                BSScript::Variable var((BSScript::TypeInfo(BSScript::TypeInfo::kVar)));
                var.FromVar(aRetVal);
                pVM->ReturnFromLatent(uiStackID, var);
            }
        } else {
            BSScript::IVirtualMachine* pMachine = pVM;
            pMachine->ReturnFromLatent(uiStackID, GetNoneVar());
        }
    }
}
}   // namespace f4m_1413784e0

// @f4 0x1413785d0
namespace f4m_1413785d0 {
const char* FUN_141b41fe0(void* self);

bool FUN_1413785d0(void* self)
{
    bool valid = true;
    const char* s = FUN_141b41fe0(self);
    while (*s && valid) {
        char c = *s;
        if (isalnum(c) || c == ' ' || c == '_')
            valid = true;
        else
            valid = false;
        ++s;
    }
    return valid;
}
}   // namespace f4m_1413785d0

// @f4 0x1413787f0
namespace f4m_1413787f0 {
char* FUN_141383a10(char*);
void FUN_1426ed160(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413787f0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = FUN_141383a10(value1);
    if (result2 != 0) {
        *reinterpret_cast<char**>(result2) = arg1;
        if (arg1 != 0) {
            FUN_1426ed160(arg1);
        }
    }
    return 1;
}
}   // namespace f4m_1413787f0

// @f4 0x141378840
namespace f4m_141378840 {
extern "C" void FUN_14131bee0(void* self, void* ptr);

struct FUN_141378840_Inner {
    uint8_t unk00[0x1e0];
    void* vtable;
};

struct FUN_141378840_Outer {
    FUN_141378840_Inner* inner;
};

extern "C" int FUN_141378840(FUN_141378840_Outer* self, void* arg)
{
    if (arg != nullptr) {
        FUN_141378840_Inner* inner = self->inner;
        void* vtable = inner->vtable;
        void* result = (*reinterpret_cast<void*(**)(void*, int, void*)>(reinterpret_cast<uint8_t*>(vtable) + 0x38))(reinterpret_cast<uint8_t*>(inner) + 0x1e0, 0x40, arg);
        FUN_14131bee0(reinterpret_cast<uint8_t*>(self->inner) + 0x288, result);
    }
    return 1;
}
}   // namespace f4m_141378840

// @f4 0x1413788b0
namespace f4m_1413788b0 {
void FUN_141b41ca0(uint64_t*);
char* FUN_141b41fe0(uint64_t*);
void FUN_140550b00(void*, const char*, char*);
void FUN_141b41e70(char*, char*);
void FUN_141b41e60(uint64_t*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1413788b0(char* arg0, char* arg1)
{
    struct Local20 {
        uint64_t f0;
        uint64_t unused8;
        uint64_t unused10;
        uint64_t unused18;
        uint64_t unused20;
        uint64_t unused28;
        uint64_t unused30;
        uint64_t unused38;
        uint64_t unused40;
        uint64_t unused48;
        uint64_t unused50;
        uint64_t unused58;
        uint64_t unused60;
        uint64_t unused68;
        uint64_t unused70;
        uint64_t unused78;
        uint64_t unused80;
        uint64_t unused88;
        uint64_t unused90;
        uint64_t unused98;
        uint64_t unusedA0;
        uint64_t unusedA8;
        uint64_t unusedB0;
        uint64_t unusedB8;
        uint64_t unusedC0;
        uint64_t unusedC8;
        uint64_t unusedD0;
        uint64_t unusedD8;
        uint64_t unusedE0;
        uint64_t unusedE8;
        uint64_t unusedF0;
        uint64_t unusedF8;
        uint64_t unused100;
        uint64_t unused108;
        uint64_t unused110;
        uint64_t unused118;
        uint64_t unused120;
        uint64_t unused128;
        uint64_t unused130;
        uint64_t unused138;
        uint64_t unused140;
        uint64_t unused148;
        uint64_t unused150;
        uint64_t unused158;
        uint64_t unused160;
        uint64_t unused168;
        uint64_t unused170;
        uint64_t unused178;
        uint64_t unused180;
        uint64_t unused188;
        uint64_t unused190;
        uint64_t unused198;
        uint64_t unused1A0;
        uint64_t unused1A8;
        uint64_t unused1B0;
        uint64_t unused1B8;
        uint64_t unused1C0;
        uint64_t unused1C8;
        uint64_t unused1D0;
        uint64_t unused1D8;
        uint64_t unused1E0;
        uint64_t unused1E8;
        uint64_t unused1F0;
        uint64_t unused1F8;
        uint64_t unused200;
        uint64_t unused208;
        uint64_t unused210;
        uint64_t unused218;
        uint64_t unused220;
        uint64_t unused228;
        uint64_t unused230;
        uint64_t unused238;
        uint64_t unused240;
        uint64_t unused248;
        uint64_t unused250;
        uint64_t unused258;
        uint64_t unused260;
        uint64_t unused268;
        uint64_t unused270;
        uint64_t unused278;
        uint64_t unused280;
        uint64_t unused288;
        uint64_t unused290;
        uint64_t unused298;
        uint64_t unused2A0;
        uint64_t unused2A8;
        uint64_t unused2B0;
        uint64_t unused2B8;
        uint64_t unused2C0;
        uint64_t unused2C8;
        uint64_t unused2D0;
        uint64_t unused2D8;
        uint64_t unused2E0;
        uint64_t unused2E8;
        uint64_t unused2F0;
        uint64_t unused2F8;
        uint64_t unused300;
        uint64_t unused308;
        uint64_t unused310;
        uint64_t unused318;
        uint64_t unused320;
        uint64_t unused328;
        uint64_t unused330;
        uint64_t unused338;
        uint64_t unused340;
        uint64_t unused348;
        uint64_t unused350;
        uint64_t unused358;
        uint64_t unused360;
        uint64_t unused368;
        uint64_t unused370;
        uint64_t unused378;
        uint64_t unused380;
        uint64_t unused388;
        uint64_t unused390;
        uint64_t unused398;
        uint64_t unused3A0;
        uint64_t unused3A8;
        uint64_t unused3B0;
        uint64_t unused3B8;
        uint64_t unused3C0;
        uint64_t unused3C8;
        uint64_t unused3D0;
        uint64_t unused3D8;
        uint64_t unused3E0;
        uint64_t unused3E8;
        uint64_t unused3F0;
        uint64_t unused3F8;
        char* f400;
        uint32_t f408;
    };
    Local20 out1;
    uint64_t out2;
    FUN_141b41ca0(&out2);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value3 = *reinterpret_cast<char**>(arg0);
    char* value4 = *reinterpret_cast<char**>((value2 + 0x1E0));
    (*reinterpret_cast<void (***)(char*, char*, uint64_t*)>((value2 + 0x1E0)))[15]((value2 + 0x1E0), value3, &out2);
    out1.f400 = 0;
    out1.f408 = 0;
    char* result6 = FUN_141b41fe0(&out2);
    FUN_140550b00(&out1, "Persistence information for %s:", result6);
    char* value8 = out1.f400;
    char* value9 = value8 != 0 ? value8 : DAT_142c4bb83;
    FUN_141b41e70(arg1, value9);
    out1.f400 = 0;
    FUN_141b41e60(&out2);
}
}   // namespace f4m_1413788b0

// @f4 0x141378970
namespace f4m_141378970 {
void FUN_141b41d70(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_141378970(char* p0, char* p1, void* p2, char* p3)
{
    char* v1 = *reinterpret_cast<char**>(p1);
    *reinterpret_cast<char**>(((p0 + 0x8) - 0x8)) = v1;
    FUN_141b41d70((p0 + 0x8), p2);
    *reinterpret_cast<char**>((p0 + 0x10)) = p3;
    return p0;
}
}   // namespace f4m_141378970

// @f4 0x141378ad0
namespace f4m_141378ad0 {
// Stand-in for an interned string handle: one pointer, assigned from a text pointer.
struct BSFixedString
{
    const char* handle;
};

// Stand-in for the owner: two object pointers, each resolved through the same lookup.
struct Owner
{
    void* first;
    void* second;
};

// Text buffer the formatting helper writes into; its result pointer follows the text.
struct FormatBuffer
{
    char text[0x400];
    const char* result;
    uint32_t length;
    FormatBuffer() : result(0), length(0) {}
};

extern char DAT_142d93000;
extern char DAT_142c4bb83;

void* FUN_141b41fe0(void* object);

void FUN_141b41e70(BSFixedString* target, const char* text);
void FUN_140550b00(FormatBuffer* buffer, const char* format, void* second, void* first);

// Generic: format a name from two looked-up objects, falling back to a fixed text when the result is empty.
void FUN_141378ad0(Owner* owner, BSFixedString* target, void* unusedContext)
{
    FormatBuffer buffer;
    void* first = FUN_141b41fe0(owner->second);
    void* second = FUN_141b41fe0(owner->first);
    FUN_140550b00(&buffer, &DAT_142d93000, second, first);
    const char* text = buffer.result ? buffer.result : &DAT_142c4bb83;
    FUN_141b41e70(target, text);
}
}   // namespace f4m_141378ad0

// @f4 0x141378b80
namespace f4m_141378b80 {
struct BSFixedString {
    uint64_t bits;
};

// Text builder: a character buffer followed by the resulting string pointer and its length.
struct TextBuilder {
    char buffer[0x400];
    const char* value;
    uint32_t length;
};

struct NodeInner {
    void* field_00;
};

struct NodeMiddle {
    NodeInner* inner;
};

struct NodeOuter {
    NodeMiddle* middle;
    void* node;
};

void FUN_141b41e70(BSFixedString* name, const char* text);
void FUN_1426ec040(NodeInner* inner, char* buffer, uint32_t size, uint32_t mode);
void* FUN_141b41fe0(void* node);
void FUN_140550b00(TextBuilder* builder, const char* format, void* value, char* text);

extern char DAT_142d93050;
extern char DAT_142c4bb83;

void FUN_141378b80(NodeOuter* self, BSFixedString* result) {
    char text[0x400];
    FUN_1426ec040(self->middle->inner, text, 0x400, 0);
    TextBuilder builder;
    builder.value = 0;
    builder.length = 0;
    void* node = FUN_141b41fe0(self->node);
    FUN_140550b00(&builder, &DAT_142d93050, node, text);
    const char* value = builder.value;
    FUN_141b41e70(result, value != 0 ? value : &DAT_142c4bb83);
}
}   // namespace f4m_141378b80

// @f4 0x141378c40
namespace f4m_141378c40 {
struct BSFixedString {
    uint64_t bits;
};

// Text builder: a character buffer followed by the resulting string pointer and its length.
struct TextBuilder {
    char buffer[0x400];
    const char* value;
    uint32_t length;
};

struct NodeInner {
    void* field_00;
};

struct NodeMiddle {
    NodeInner* inner;
};

struct NodeOuter {
    NodeMiddle* middle;
    void* node;
};

void FUN_141b41e70(BSFixedString* name, const char* text);
void FUN_1426ec040(NodeInner* inner, char* buffer, uint32_t size, uint32_t mode);
void* FUN_141b41fe0(void* node);
void FUN_140550b00(TextBuilder* builder, const char* format, void* value, char* text);

extern char DAT_142d930c0;
extern char DAT_142c4bb83;

void FUN_141378c40(NodeOuter* self, BSFixedString* result) {
    char text[0x400];
    FUN_1426ec040(self->middle->inner, text, 0x400, 0);
    TextBuilder builder;
    builder.value = 0;
    builder.length = 0;
    void* node = FUN_141b41fe0(self->node);
    FUN_140550b00(&builder, &DAT_142d930c0, node, text);
    const char* value = builder.value;
    FUN_141b41e70(result, value != 0 ? value : &DAT_142c4bb83);
}
}   // namespace f4m_141378c40

// @f4 0x141378d00
namespace f4m_141378d00 {
struct BSFixedString {
    uint64_t bits;
};

// Text builder: a character buffer followed by the resulting string pointer and its length.
struct TextBuilder {
    char buffer[0x400];
    const char* value;
    uint32_t length;
};

struct NodeInner {
    void* field_00;
};

struct NodeMiddle {
    NodeInner* inner;
};

struct NodeOuter {
    NodeMiddle* middle;
    void* node;
};

void FUN_141b41e70(BSFixedString* name, const char* text);
void FUN_1426ec040(NodeInner* inner, char* buffer, uint32_t size, uint32_t mode);
void* FUN_141b41fe0(void* node);
void FUN_140550b00(TextBuilder* builder, const char* format, void* value, char* text);

extern char DAT_142d93130;
extern char DAT_142c4bb83;

void FUN_141378d00(NodeOuter* self, BSFixedString* result) {
    char text[0x400];
    FUN_1426ec040(self->middle->inner, text, 0x400, 0);
    TextBuilder builder;
    builder.value = 0;
    builder.length = 0;
    void* node = FUN_141b41fe0(self->node);
    FUN_140550b00(&builder, &DAT_142d93130, node, text);
    const char* value = builder.value;
    FUN_141b41e70(result, value != 0 ? value : &DAT_142c4bb83);
}
}   // namespace f4m_141378d00

// @f4 0x141378dc0
namespace f4m_141378dc0 {
// src: PC_PDB_2019 0x141378dc0

class BSFixedString {
public:
    const char* pData;
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char*);
    const char* QString() const;
};

template <class T, int N, class Policy>
class BSStringT;

class FixedLengthMemoryManagementPol {
public:
};

template <class T, int N, class Policy>
class BSStringT {
public:
    char m_buffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }
    int SPrintF(const char*, ...);
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> Buffer;

struct Quest {
    void** vtable;
    char pad08[0x0c];
    unsigned int formID;
    const char* GetFormEditorID() const {
        return ((const char* (*)(const Quest*))vtable[0x3a])(this);
    }
};

struct Lambda {
    Quest* quest;
    unsigned short stage;
    const std::function<void(BSFixedString&)>& getSourceName;
};

extern const char DAT_142c4bb83;

void FUN_141378dc0(const Lambda* self, BSFixedString& arError) throw()
{
    BSFixedString sourceName;
    if (self->getSourceName) {
        self->getSourceName(sourceName);
    } else {
        sourceName = "<unknown>";
    }

    Buffer buffer;
    const char* sourceNameText = sourceName.QString();
    Quest* quest = self->quest;
    unsigned int formID = quest->formID;
    unsigned short stage = self->stage;
    const char* questName = quest->GetFormEditorID();
    buffer.SPrintF("%s (%08X): Quest stage %u set by %s",
                   questName, formID, stage, sourceNameText);
    arError = buffer.pString ? buffer.pString : &DAT_142c4bb83;
}
}   // namespace f4m_141378dc0

// @f4 0x141378f00
namespace f4m_141378f00 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    const char* pData;
};

class FixedLengthMemoryManagementPol;

template <class T, unsigned N, class P> class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const T* c_str() const { return pString ? pString : ""; }

    T acBuffer[N];
    T* pString;
    uint32_t uiLength;
};

struct VersionErrorFunctor
{
    const uint16_t* pVersion;

    void operator()(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x141378f00
void VersionErrorFunctor::operator()(BSFixedString& arsError) const
{
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> kMessage;
    kMessage.SPrintF("GameVM save file version number is too new. Expected %u or lower, found %u", 0x11, *pVersion);
    arsError = kMessage.c_str();
}
}   // namespace f4m_141378f00
