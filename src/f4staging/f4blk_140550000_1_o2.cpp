// src/f4staging/f4blk_140550000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <algorithm>
#include <stdio.h>
#include <stdarg.h>
#include <xutility>

// @f4 0x140551010
namespace f4m_140551010 {
struct HashMap_140551010
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140545c50(HashMap_140551010* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1405504b0(HashMap_140551010* map);

void FUN_140551010(HashMap_140551010* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140545c50(map, map->entries, keyHash, key, value, &result))
        FUN_1405504b0(map);
}
}   // namespace f4m_140551010

// @f4 0x140551440
namespace f4m_140551440 {
namespace BSScript
{
    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }
    };

    struct Variable
    {
        Variable() : type(0), value(0) {}

        TypeInfo type;      // 0x00
        uint64_t value;     // 0x08
    };
}

void FUN_1426f0960(BSScript::Variable* variable);
bool FUN_141b112d0(void* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11360(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                   uint32_t itemSize);

// Scrap-heap array of script variables.
class BSScript_VariableArrayScrap
{
public:
    bool FUN_140551440(uint32_t newSize);
    void DestructItems(uint32_t index, uint32_t count);
    void ConstructItems(uint32_t index, uint32_t count)
    {
        BSScript::Variable* item = data + index;
        if (count)
        {
            uint64_t i = count;
            do
            {
                new (item) BSScript::Variable();
                ++item;
            } while (--i);
        }
    }
    void* scrapHeap;                // 0x00
    BSScript::Variable* data;       // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    uint32_t size;                  // 0x18
};

bool BSScript_VariableArrayScrap::FUN_140551440(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        if (data)
        {
            BSScript::Variable* item = data;
            uint32_t count = size;
            if (count)
            {
                uint64_t i = count;
                do
                {
                    FUN_1426f0960(item);
                    ++item;
                } while (--i);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t cur = size;
        if (newSize == cur)
        {
            ok = true;
        }
        else if (newSize > capacity)
        {
            if (capacity == 0)
                ok = FUN_141b112d0(this, newSize, sizeof(BSScript::Variable));
            else
                ok = FUN_141b11360(this, newSize, cur, 0, 0, sizeof(BSScript::Variable));
            if (ok)
                ConstructItems(size, newSize - size);
        }
        else if (newSize < cur)
        {
            DestructItems(newSize, cur - newSize);
        }
        else
        {
            ConstructItems(cur, newSize - cur);
        }
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_140551440

// @f4 0x1405515b0
namespace f4m_1405515b0 {
struct RefObject
{
    virtual void Unk00();
    virtual void Release();

    long refCount;   
};

extern RefObject* DAT_145adb4a0;

void FUN_1405515b0(RefObject* object)
{
    RefObject* previous = DAT_145adb4a0;
    if (previous == object)
        return;

    if (object != 0)
        _InterlockedIncrement(&object->refCount);

    DAT_145adb4a0 = object;

    if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
        previous->Release();
}
}   // namespace f4m_1405515b0

// @f4 0x1405515f0
namespace f4m_1405515f0 {
extern unsigned int DAT_14384dcd0;
void FUN_1405515f0(unsigned int value)
{
    DAT_14384dcd0 = value;
}
}   // namespace f4m_1405515f0

// @f4 0x140551600
namespace f4m_140551600 {
extern unsigned char DAT_146723be0;
void FUN_140551600(unsigned char value)
{
    DAT_146723be0 = value;
}
}   // namespace f4m_140551600

// @f4 0x140551610
namespace f4m_140551610 {
struct Obj {
    char m_pad[0x34a4];
    unsigned char m_value;
};

void FUN_140551610(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140551610

// @f4 0x140551620
namespace f4m_140551620 {
struct Obj {
    char m_pad[0x34f0];
    unsigned char m_value;
};

void FUN_140551620(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140551620

// @f4 0x140551630
namespace f4m_140551630 {
// Does nothing (an empty override or callback).
void FUN_140551630()
{
}
}   // namespace f4m_140551630

// @f4 0x140551640
namespace f4m_140551640 {
// Does nothing (an empty override or callback).
void FUN_140551640()
{
}
}   // namespace f4m_140551640

// @f4 0x140551650
namespace f4m_140551650 {
extern uint8_t DAT_1438c79a8;

void FUN_140551650(uint64_t arg1, float arg2)
{
    const uint8_t value1 = DAT_1438c79a8;
    if (!(value1 == 0)) {
        *reinterpret_cast<float*>(arg1 + 0x2f8) = arg2;
        return;
    }
    *reinterpret_cast<float*>(arg1 + 0x2f8) = _mm_cvtss_f32(_mm_setzero_ps());
    return;
}
}   // namespace f4m_140551650

// @f4 0x140551670
namespace f4m_140551670 {
struct Record_140551670
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 value;
};

void FUN_140551670(Record_140551670* destination, const unsigned __int64* source)
{
    destination->value = *source;
}
}   // namespace f4m_140551670

// @f4 0x140551680
namespace f4m_140551680 {
struct Obj {
    char m_pad[0x226];
    unsigned char m_value;
};

void FUN_140551680(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140551680

// @f4 0x140551690
namespace f4m_140551690 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140551690(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140551690

// @f4 0x1405516a0
namespace f4m_1405516a0 {
struct PointerArray {
    void* unk00;
    void** data;
};

void FUN_1405516a0(PointerArray* array, uint32_t firstIndex, uint32_t secondIndex)
{
    void** items = array->data;

    void** firstSlot = &items[firstIndex];
    void** secondSlot = &items[secondIndex];

    void* firstValue = *firstSlot;
    void* secondValue = *secondSlot;

    *firstSlot = secondValue;
    *secondSlot = firstValue;
}
}   // namespace f4m_1405516a0

// @f4 0x1405516c0
namespace f4m_1405516c0 {
struct PointerArray_1405516c0 {
    void* unk00;
    void** data;
};

void FUN_1405516c0(PointerArray_1405516c0* array, uint32_t firstIndex, uint32_t secondIndex)
{
    void** items = array->data;

    void** firstSlot = &items[firstIndex];
    void** secondSlot = &items[secondIndex];

    void* firstValue = *firstSlot;
    void* secondValue = *secondSlot;

    *firstSlot = secondValue;
    *secondSlot = firstValue;
}
}   // namespace f4m_1405516c0

// @f4 0x1405516e0
namespace f4m_1405516e0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	unsigned __int64 u0;
};



void FUN_1405516e0(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	unsigned __int64 v1 = apArg1->u0;
	apThis->u0 = v1;
	apArg1->u0 = v0;
}
}   // namespace f4m_1405516e0

// @f4 0x1405516f0
namespace f4m_1405516f0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	unsigned __int64 u0;
};



void FUN_1405516f0(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	unsigned __int64 v1 = apArg1->u0;
	apThis->u0 = v1;
	apArg1->u0 = v0;
}
}   // namespace f4m_1405516f0

// @f4 0x140551700
namespace f4m_140551700 {
namespace BSScript {
class TypeInfo { public: unsigned __int64 type; };
class Variable { public: TypeInfo VarType; unsigned __int64 uiValue; void Swap(Variable& other); };
// src: PC_PDB_2019 0x140551700
void Variable::Swap(Variable& other) {
 std::swap(other.VarType,VarType);
 std::swap(other.uiValue,uiValue);
}
}
}   // namespace f4m_140551700

// @f4 0x140551720
namespace f4m_140551720 {
extern uint8_t DAT_1437559f0;

bool FUN_140551720()
{
    bool result = DAT_1437559f0 == 0;
    DAT_1437559f0 = result;
    return result;
}
}   // namespace f4m_140551720

// @f4 0x140551740
namespace f4m_140551740 {
// Does nothing (an empty override or callback).
void FUN_140551740()
{
}
}   // namespace f4m_140551740

// @f4 0x140551750
namespace f4m_140551750 {
void FUN_140551750(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x248);
    *reinterpret_cast<uint8_t*>(arg1 + 0x248) = static_cast<uint8_t>(value1 == 0);
}
}   // namespace f4m_140551750

// @f4 0x140551770
namespace f4m_140551770 {
extern bool DAT_146723031;

// src: reasoned - toggles the global Boolean setting.
void ToggleGlobalSetting()
{
    DAT_146723031 = !DAT_146723031;
}
}   // namespace f4m_140551770

// @f4 0x140551780
namespace f4m_140551780 {
void FUN_140551780(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x226);
    *reinterpret_cast<uint8_t*>(arg1 + 0x227) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x226) = static_cast<uint8_t>(value1 == 0);
}
}   // namespace f4m_140551780

// @f4 0x1405517a0
namespace f4m_1405517a0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1405517a0 {
    uint8_t unknown0[48];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_1405517a0(Owner_1405517a0* p, bool value) { p->value = value; }
}   // namespace f4m_1405517a0

// @f4 0x1405517b0
namespace f4m_1405517b0 {
struct Object
{
    uint8_t unknown000[0x600];
    long unknown600;
};

uint32_t FUN_1405517b0(Object* object)
{
    long oldValue;
    do
    {
        oldValue = object->unknown600;
    } while (_InterlockedCompareExchange(&object->unknown600, (oldValue + 1) & 0x3f, oldValue) != oldValue);
    return oldValue;
}
}   // namespace f4m_1405517b0

// @f4 0x1405517e0
namespace f4m_1405517e0 {
struct _1405517e0_BSString {
    uint8_t inlineBuf[0x200];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_1405517e0(char* fmt, va_list args);
};

int _1405517e0_BSString::Format_1405517e0(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x200;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_1405517e0

// @f4 0x140551910
namespace f4m_140551910 {
struct _140551910_BSString {
    uint8_t inlineBuf[0x400];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_140551910(char* fmt, va_list args);
};

int _140551910_BSString::Format_140551910(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x400;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_140551910

// @f4 0x140551a40
namespace f4m_140551a40 {
struct NamedObject {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool Begin(bool flag);
    virtual void End();
    virtual void Slot7();
    virtual bool Run();

    char name[0x104];
};

bool FUN_140551a40(NamedObject* self, const char* text) {
    if (text) {
        if (text != self->name)
            strcpy_s(self->name, 0x104, text);
    } else {
        self->name[0] = 0;
    }
    bool ok = self->Begin(true);
    if (ok) {
        ok = self->Run();
        self->End();
    }
    return ok;
}
}   // namespace f4m_140551a40

// @f4 0x140551ab8
namespace f4m_140551ab8 {
// The stream classes the run-time library supplies, laid out the way the executable uses them (the layout is the one
// the constructor of the string stream at 0x140549340 stores its tables at).
namespace std
{
    template <class E> struct char_traits;
    template <class E> class allocator;

    // flags and settings that every stream shares
    class ios_base
    {
    public:
        virtual ~ios_base();

        unsigned long long _Stdstr;   // 0x08
        int _Mystate;                 // 0x10
        int _Except;                  // 0x14
        int _Fmtfl;                   // 0x18
        unsigned long long _Prec;     // 0x20
        unsigned long long _Wide;     // 0x28
        void* _Arr;                   // 0x30
        void* _Calls;                 // 0x38
        void* _Ploc;                  // 0x40
    };

    // the state an input stream and an output stream share
    template <class E, class T>
    class basic_ios : public ios_base
    {
    public:
        virtual ~basic_ios();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();

        void* _Mystrbuf;   // 0x48
        void* _Tiestr;     // 0x50
        E _Fillch;         // 0x58
    };

    // a stream buffer
    template <class E>
    class basic_streambuf
    {
    public:
        basic_streambuf()
        {
        }

        virtual ~basic_streambuf();

        E* _Gfirst;      // 0x08
        E* _Pfirst;      // 0x10
        E** _IGfirst;    // 0x18
        E** _IPfirst;    // 0x20
        E* _Gnext;       // 0x28
        E* _Pnext;       // 0x30
        E** _IGnext;     // 0x38
        E** _IPnext;     // 0x40
        int _Gcount;     // 0x48
        int _Pcount;     // 0x4c
        int* _IGcount;   // 0x50
        int* _IPcount;   // 0x58
        void* _Plocale;  // 0x60
    };

    // the input half of a stream pair: it replaces the first of the two shared helpers
    template <class E, class T>
    class basic_istream : virtual public basic_ios<E, T>
    {
    public:
        virtual ~basic_istream();
        __declspec(dllimport) virtual void _Add_vtordisp1();

    protected:
        unsigned long long _Chcount;   // 0x08
    };

    // the output half of a stream pair: it replaces the second of the two shared helpers
    template <class E, class T>
    class basic_ostream : virtual public basic_ios<E, T>
    {
    public:
        virtual ~basic_ostream();
        __declspec(dllimport) virtual void _Add_vtordisp2();
    };

    // the stream buffer as the library's stream pair sees it
    namespace FUN_142c17750
    {
        struct streambuf;
    }

    // each half of a pair overrides a different helper of the shared state, so the pair inherits both by dominance
#pragma warning(push)
#pragma warning(disable: 4250)

    // a stream that reads and writes; its constructor is the library's
    template <class E, class T>
    class basic_iostream : public basic_istream<E, T>, public basic_ostream<E, T>
    {
    public:
        __declspec(dllimport) basic_iostream(FUN_142c17750::streambuf* _Strbuf);

        virtual ~basic_iostream();
    };

    // a stream buffer that keeps its characters in a string of its own
    template <class E>
    class basic_stringbuf : public basic_streambuf<E>
    {
    public:
        basic_stringbuf(int)
        {
        }

        virtual ~basic_stringbuf();

        unsigned long long _Seekhigh;   // 0x68
        int _Mystate;                   // 0x70
    };

    // a stream over a string of its own; its table for the shared state holds the input half's and the output half's
    // helper, each reached from the shared state by a compiler-written entry (0x140551aa4 and 0x140551ab8)
    template <class E, class T, class A>
    class basic_stringstream : public basic_iostream<E, T>
    {
    public:
        basic_stringstream(int _Mode)
            : basic_iostream<E, T>((FUN_142c17750::streambuf*)&_Stringbuffer), _Stringbuffer(_Mode)
        {
        }

        virtual ~basic_stringstream();

        basic_stringbuf<E> _Stringbuffer;   // 0x18
    };

#pragma warning(pop)
}

// The table of the string stream is built where its constructor is used.
template std::basic_stringstream<char, std::char_traits<char>, std::allocator<char>>::basic_stringstream(int);
}   // namespace f4m_140551ab8

// @f4 0x140551ad0
namespace f4m_140551ad0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142ca2408[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return FUN_141b13f70(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142ca2408), kCallable(a) {}
};

void* FUN_140551ad0(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_140551ad0

// @f4 0x140551b50
namespace f4m_140551b50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_13e98d26...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2708;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda13e98d26
{
};

struct Lambda13e98d26FuncImpl
{
    template <class Other>
    Lambda13e98d26FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2708), callee(func), allocator(al)
    {
    }
    Lambda13e98d26FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda13e98d26 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda13e98d26FuncImpl* Lambda13e98d26FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda13e98d26FuncImpl(callee);
    return static_cast<Lambda13e98d26FuncImpl*>(where);
}
}   // namespace f4m_140551b50

// @f4 0x140551bc0
namespace f4m_140551bc0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2448;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2d6b8ee094eebaded7bb8a988c4d0739>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_2d6b8ee0_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2448;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140551bc0

// @f4 0x140551c60
namespace f4m_140551c60 {
// vtable of std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool,
// BSScrapArray<BSScript::Variable>&> for this lambda
extern const void* const DAT_142ca2388;

// The stored function object: the vtable followed by the lambda's capture.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct ScriptArrayCallbackImpl {
    const void* vtable;
    void* capture;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<...lambda..., BSTThreadScrapSTLAllocator<void>, ...>::_Copy): copies the stored lambda
// into the given storage, or into a block from the thread's scrap heap
ScriptArrayCallbackImpl* FUN_140551c60(const ScriptArrayCallbackImpl* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl* copy = static_cast<ScriptArrayCallbackImpl*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2388;
        copy->capture = impl->capture;
    }
    return copy;
}
}   // namespace f4m_140551c60

// @f4 0x140551ce0
namespace f4m_140551ce0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_37beb9fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2748;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda37beb9fc
{
};

struct Lambda37beb9fcFuncImpl
{
    template <class Other>
    Lambda37beb9fcFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2748), callee(func), allocator(al)
    {
    }
    Lambda37beb9fcFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda37beb9fc callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda37beb9fcFuncImpl* Lambda37beb9fcFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda37beb9fcFuncImpl(callee);
    return static_cast<Lambda37beb9fcFuncImpl*>(where);
}
}   // namespace f4m_140551ce0

// @f4 0x140551d50
namespace f4m_140551d50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_48efb91e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2788;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda48efb91e
{
};

struct Lambda48efb91eFuncImpl
{
    template <class Other>
    Lambda48efb91eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2788), callee(func), allocator(al)
    {
    }
    Lambda48efb91eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda48efb91e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda48efb91eFuncImpl* Lambda48efb91eFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda48efb91eFuncImpl(callee);
    return static_cast<Lambda48efb91eFuncImpl*>(where);
}
}   // namespace f4m_140551d50

// @f4 0x140551dc0
namespace f4m_140551dc0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2588;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4ebcbf817bc4f7282d9d2977d2448ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_4ebcbf81_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2588;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140551dc0

// @f4 0x140551e60
namespace f4m_140551e60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142ca22c8[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct RenderCallback
{
    const void* dispatch;
    uint8_t callable;
    uint8_t allocator;

    RenderCallback* FUN_140551e60(void* destination) const;
};

RenderCallback* RenderCallback::FUN_140551e60(void* destination) const
{
    if (!destination)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        destination = FUN_141b0efd0(&DAT_1438cc980, sizeof(RenderCallback), 0, false);
        if (!destination)
            std::_Xbad_alloc();
    }
    RenderCallback* copy = static_cast<RenderCallback*>(destination);
    copy->dispatch = DAT_142ca22c8;
    return copy;
}
}   // namespace f4m_140551e60

// @f4 0x140551ec0
namespace f4m_140551ec0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8011a55e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2648;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda8011a55e
{
};

struct Lambda8011a55eFuncImpl
{
    template <class Other>
    Lambda8011a55eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2648), callee(func), allocator(al)
    {
    }
    Lambda8011a55eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda8011a55e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda8011a55eFuncImpl* Lambda8011a55eFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda8011a55eFuncImpl(callee);
    return static_cast<Lambda8011a55eFuncImpl*>(where);
}
}   // namespace f4m_140551ec0

// @f4 0x140551f30
namespace f4m_140551f30 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80b87164...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca26c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda80b87164
{
};

struct Lambda80b87164FuncImpl
{
    template <class Other>
    Lambda80b87164FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca26c8), callee(func), allocator(al)
    {
    }
    Lambda80b87164FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda80b87164 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda80b87164FuncImpl* Lambda80b87164FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda80b87164FuncImpl(callee);
    return static_cast<Lambda80b87164FuncImpl*>(where);
}
}   // namespace f4m_140551f30

// @f4 0x140551fa0
namespace f4m_140551fa0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142ca2548[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return FUN_141b13f70(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142ca2548), kCallable(a) {}
};

void* FUN_140551fa0(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_140551fa0
