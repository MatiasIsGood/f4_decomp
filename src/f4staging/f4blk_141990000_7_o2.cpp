// src/f4staging/f4blk_141990000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141997070
namespace f4m_141997070 {
extern uint32_t DAT_145b02960;

struct ThreadData_141997070
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141997070
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_141997070(void* object)
{
    if (object != 0)
    {
        ThreadData_141997070* threadData = (ThreadData_141997070*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141997070*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141997070

// @f4 0x1419970b0
namespace f4m_1419970b0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void FUN_1419970b0(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_1419970b0

// @f4 0x1419970f0
namespace f4m_1419970f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_1419970f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_1419970f0

// @f4 0x141997170
namespace f4m_141997170 {
class Allocator_141997170 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;
extern uint32_t DAT_145b02960;

struct TlsHolder_141997170 {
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
    void* unk58;
};

class TlsObject_141997170 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, uint32_t size);
};

struct TripleBuffer_141997170 {
    void* data;
    uint32_t field08;
    int32_t count;
};

TripleBuffer_141997170* FUN_141997170(TripleBuffer_141997170* buffer, int freeFlag)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 6;
        Allocator_141997170* allocator = reinterpret_cast<Allocator_141997170*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (freeFlag & 1)
    {
        TlsHolder_141997170* holder = static_cast<TlsHolder_141997170*>(TlsGetValue((*reinterpret_cast<DWORD*>(&DAT_145b02960))));
        TlsObject_141997170* object = static_cast<TlsObject_141997170*>(holder->unk58);
        object->unk10(buffer, 0x30);
    }

    return buffer;
}
}   // namespace f4m_141997170

// @f4 0x1419971f0
namespace f4m_1419971f0 {
// addr: 0x1419971f0
// src: reasoned name

class function;

class Err_1419971f0
{
public:
    Err_1419971f0() : unk08((uint32_t)0xffff0001) // init
    {}
    virtual ~Err_1419971f0();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct Map_1419971f0
{
    Map_1419971f0() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff)
    // init
    {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct Arr_1419971f0
{
    Arr_1419971f0() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000)
    // init
    {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct Msg_1419971f0
{
    Msg_1419971f0() : unk00(0)
    // init
    {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
};

class hkDefaultError : public Err_1419971f0
{
public:
    hkDefaultError(void (__cdecl* errorReportFunction)(char const*,void*), void* errorReportObject)
        : m_disabledAssertIds(), m_sectionIds(), m_errorFunction((function*)errorReportFunction)
    // init
    {
        m_errorObject = errorReportObject;
        m_minimumMessageLevel.unk00 = 0;
    }

    Map_1419971f0 m_disabledAssertIds;   // 10 hkPointerMap<int,int,hkContainerHeapAllocator>
    Arr_1419971f0 m_sectionIds;   // 20 hkArray<int,hkContainerHeapAllocator>
    function* m_errorFunction;   // 30
    void* m_errorObject;   // 38
    Msg_1419971f0 m_minimumMessageLevel;   // 40 hkError::Message
};

hkDefaultError* FUN_1419971f0(hkDefaultError* self, void (__cdecl* f)(char const*,void*), void* o)
{
    self->hkDefaultError::hkDefaultError(f, o);
    return self;
}
}   // namespace f4m_1419971f0

// @f4 0x141997240
namespace f4m_141997240 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_14382a4d0[];
void FUN_1416dca50(void*, void*, __int64, int);
void FUN_1416dcbc0(void*, void*, __int64);

void FUN_141997240(Object* apArg1, int apArg2, unsigned char apArg3)
{
    __int64 tmp;
    if (apArg3 != 0)
    {
        FUN_1416dcbc0(&apArg1->m10, &tmp, (__int64)apArg2);
        return;
    }
    FUN_1416dca50(&apArg1->m10, DAT_14382a4d0, (__int64)apArg2, 1);
}
}   // namespace f4m_141997240

// @f4 0x141997280
namespace f4m_141997280 {
struct hkBool {
    unsigned char value;
};

extern "C" int FUN_1416dc990(void* map, __int64 key, int flags);

// src: PC_PDB_2019 0x141997280
class hkDefaultError {
public:
    virtual hkBool isEnabled(int id);

private:
    void* unk08;
    void* m_disabledAssertIds;
};

hkBool hkDefaultError::isEnabled(int id)
{
    hkBool result;
    result.value = FUN_1416dc990(&m_disabledAssertIds, id, 0) == 0;
    return result;
}
}   // namespace f4m_141997280

// @f4 0x1419972b0
namespace f4m_1419972b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    int m40; // +0x40
};

void FUN_1416dc6e0(void*);

void FUN_1419972b0(Object* apArg1)
{
    apArg1->m40 = 0;
    FUN_1416dc6e0(&apArg1->m10);
}
}   // namespace f4m_1419972b0

// @f4 0x1419972d0
namespace f4m_1419972d0 {
// src: PC_PDB_2019 0x1419972d0  virtual hkError::Message hkDefaultError::getMinimumMessageLevel()
struct FUN_1419972d0
{
    uint8_t pad0[0x40];   // 0x00
    int value;                // 0x40
    void set(int v);
};

void FUN_1419972d0::set(int v)
{
    value = v;
}
}   // namespace f4m_1419972d0

// @f4 0x1419972e0
namespace f4m_1419972e0 {
// src: PC_PDB_2019 0x1419972e0  virtual hkError::Message hkDefaultError::getMinimumMessageLevel()
struct FUN_1419972e0
{
    uint8_t pad0[0x40];   // 0x00
    int value;                // 0x40
    int get() const;
};

int FUN_1419972e0::get() const
{
    return value;
}
}   // namespace f4m_1419972e0

// @f4 0x1419972f0
namespace f4m_1419972f0 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkArrayInt
{
    int getSize() const { return m_size; }
    int& back() { return m_data[m_size - 1]; }
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkError
{
public:
    enum Message
    {
        MESSAGE_REPORT = 0,
        MESSAGE_WARNING = 1,
        MESSAGE_ASSERT = 2,
        MESSAGE_ERROR = 3
    };

    virtual ~hkError();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int message(Message msg, int id, const char* description, const char* file, int line) = 0;
    virtual void v5();
    virtual hkBool isEnabled(int id) = 0;
    virtual void v7();
    virtual Message getMinimumMessageLevel() = 0;

    char reserved[8];
};

class hkDefaultError : public hkError
{
public:
    virtual int message(Message msg, int id, const char* description, const char* file, int line);
    virtual hkBool isEnabled(int id);
    virtual Message getMinimumMessageLevel();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void showMessage(const char* what, int id, const char* description, const char* file, int line, hkBool stackTrace);

    char m_disabledAssertIds[16];       // 0x10
    hkArrayInt m_sectionIds;            // 0x20
};

// src: PC_PDB_2019 0x1419972f0
int hkDefaultError::message(Message msg, int id, const char* description, const char* file, int line)
{
    if (id == -1 && m_sectionIds.getSize())
        id = m_sectionIds.back();
    if (msg < getMinimumMessageLevel())
        return 0;
    if (!isEnabled(id))
        return 0;
    const char* what = "";
    hkBool stackTrace = false;
    switch (msg)
    {
    case MESSAGE_REPORT:
        what = "Report";
        break;
    case MESSAGE_WARNING:
        what = "Warning";
        break;
    case MESSAGE_ASSERT:
        what = "Assert";
        stackTrace = true;
        break;
    case MESSAGE_ERROR:
        what = "Error";
        stackTrace = true;
        break;
    }
    showMessage(what, id, description, file, line, stackTrace);
    return msg == MESSAGE_ASSERT || msg == MESSAGE_ERROR;
}
}   // namespace f4m_1419972f0

// @f4 0x1419973e0
namespace f4m_1419973e0 {
struct IntArray_1419973e0 {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct IntArrayOwner_1419973e0 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
    uint32_t unk1c;     
    IntArray_1419973e0 array;  
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, IntArray_1419973e0* array, uint32_t allocatorTag);

void FUN_1419973e0(IntArrayOwner_1419973e0* owner, int32_t value)
{
    IntArray_1419973e0* array = &owner->array;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_1419973e0

// @f4 0x141997430
namespace f4m_141997430 {
// src: PC_PDB_2019 0x141997430  virtual void hkDefaultError::sectionEnd()
struct FUN_141997430
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    void dec();
};

void FUN_141997430::dec()
{
    --value;
}
}   // namespace f4m_141997430

// @f4 0x1419975a0
namespace f4m_1419975a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void* FUN_1419975a0(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m20, (value & 0x3fffffff) * 4);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    FUN_1416dc710(&apArg1->m10, &DAT_14382a4d0);
    FUN_1416dc570(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419975a0

// @f4 0x141997620
namespace f4m_141997620 {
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

void FUN_141997620(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141997620

// @f4 0x141997670
namespace f4m_141997670 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419975a0(void* self);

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

hkObj* target_141997670(hkObj* self, uint32_t flags) {
    FUN_1419975a0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141997670

// @f4 0x1419976d0
namespace f4m_1419976d0 {
typedef void (*Callback1V)(uint64_t);
extern uint64_t DAT_143839298;

void FUN_1419976d0(uint64_t argument1,uint64_t argument2,uint32_t *argument3)
{
  ((Callback1V)(DAT_143839298))((uint64_t)(argument2));
  *argument3 = 0xffffffff;
  return;
}
}   // namespace f4m_1419976d0

// @f4 0x141997780
namespace f4m_141997780 {
struct Sink_141997780 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual int unk30(void* buffer, int count);
};

struct Stream_141997780 {
    uint64_t unk00;
    uint64_t unk08;
    Sink_141997780* sink;
};

int FUN_141997780(Stream_141997780* stream, void* buffer, int count)
{
    int written = 0;
    if (count > 0) {
        do {
            int result = stream->sink->unk30((char*)buffer + written, count - written);
            written += result;
            if (result == 0)
                return written;
        } while (written < count);
    }
    return count;
}
}   // namespace f4m_141997780

// @f4 0x141997800
namespace f4m_141997800 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* FUN_141997800(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_141997800

// @f4 0x141997830
namespace f4m_141997830 {
struct Reader_141997830 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual int read(void* buffer, int count);
};

struct Stream_141997830 {
    uint64_t unk00;
    uint64_t unk08;
    Reader_141997830* reader;
};

int FUN_141997830(Stream_141997830* stream, char* buffer, int count)
{
    int total = 0;
    if (count > 0) {
        do {
            int read = stream->reader->read(buffer + total, count - total);
            total += read;
            if (read == 0)
                return total;
        } while (total < count);
    }
    return count;
}
}   // namespace f4m_141997830

// @f4 0x1419978b0
namespace f4m_1419978b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* FUN_1419978b0(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_1419978b0

// @f4 0x1419978e0
namespace f4m_1419978e0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141a604e0(uint64_t, uint64_t);

void FUN_1419978e0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value1 == 0) {
    return;
  }
  FUN_141a604e0((uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
  return;
}
}   // namespace f4m_1419978e0

// @f4 0x1419979a0
namespace f4m_1419979a0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1419979a0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419979a0

// @f4 0x1419979d0
namespace f4m_1419979d0 {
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

void FUN_1419979d0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419979d0

// @f4 0x141997a20
namespace f4m_141997a20 {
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

void FUN_141997a20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141997a20

// @f4 0x141997a70
namespace f4m_141997a70 {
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

void FUN_141997a70(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141997a70

// @f4 0x141997ac0
namespace f4m_141997ac0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141997ac0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141997ac0

// @f4 0x141997b20
namespace f4m_141997b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141997b20(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141997b20

// @f4 0x141997b80
namespace f4m_141997b80 {
extern void* DAT_142c4a7c0;
extern uint32_t DAT_145b02960;
extern void* DAT_142c175d0;

struct Object2_141997b80
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadData_141997b80
{
    char pad00[0x58];
    Object2_141997b80* allocator58;
};

struct Object_141997b80
{
    void* vtable00;      
    char pad08[0x2];
    uint16_t size0a;     
    char pad0c[0x4];
    void* vtable10;      
    char pad18[0x10];
    void* vtable28;      
};

Object_141997b80* FUN_141997b80(Object_141997b80* object, uint8_t flags)
{
    void* vtable = &DAT_142c4a7c0;
    object->vtable28 = vtable;
    object->vtable10 = vtable;
    object->vtable00 = vtable;

    if (flags & 1)
    {
        uint32_t size = 0x40;
        if (object->size0a != 0xffff)
            size = object->size0a;

        ThreadData_141997b80* threadData = (ThreadData_141997b80*)((void* (*)(DWORD))DAT_142c175d0)(DAT_145b02960);
        Object2_141997b80* allocator = threadData->allocator58;
        allocator->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_141997b80

// @f4 0x141997bf0
namespace f4m_141997bf0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141997bf0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141997bf0

// @f4 0x141997c00
namespace f4m_141997c00 {
// src: PC_PDB_2019 (hkSocket), 64 bytes
class hkSocket {
public:
    virtual bool canRead();
};

// The base socket cannot be read from.
// src: PC_PDB_2019 0x141997c00
bool hkSocket::canRead()
{
    return false;
}
}   // namespace f4m_141997c00

// @f4 0x141997c10
namespace f4m_141997c10 {
extern __m128 DAT_142db9ea0;
extern __m128 DAT_142db9eb0;

__m128 FUN_141997c10(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(DAT_142db9ea0, he);
    __m128 scaledE = _mm_mul_ps(DAT_142db9eb0, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace f4m_141997c10

// @f4 0x141997c40
namespace f4m_141997c40 {
class hkVector4f_141997c40 { public: __m128 m_quad; };
class hkIntVector_141997c40 { public: __m128i m_quad; };

// addr: 0x141997c40
// src: reasoned from instruction sequence matching
void FUN_141997c40(const hkIntVector_141997c40& v, hkVector4f_141997c40& hi, hkVector4f_141997c40& lo) {
    __m128i t1 = _mm_srli_epi32(v.m_quad, 16);
    __m128i t0 = _mm_slli_epi32(v.m_quad, 16);
    t1 = _mm_slli_epi32(t1, 16);
    lo.m_quad = _mm_castsi128_ps(t0);
    hi.m_quad = _mm_castsi128_ps(t1);
}
}   // namespace f4m_141997c40

// @f4 0x141997c70
namespace f4m_141997c70 {
void FUN_141997c70(const __m128i* src, __m128i* dst)
{
    __m128i value = _mm_load_si128(src);
    value = _mm_srli_epi32(value, 16);
    value = _mm_slli_epi32(value, 16);
    _mm_store_ps((float*)dst, _mm_castsi128_ps(value));
}
}   // namespace f4m_141997c70

// @f4 0x141997c90
namespace f4m_141997c90 {
// src: PC_PDB_2019 0x141997c90

struct hkHalf8Util
{
    // Moves the second half of every packed half pair to the low half of its slot.
    static void unpackSecondInterleaved(const __m128& packedHalf8, __m128& v1);
};

void hkHalf8Util::unpackSecondInterleaved(const __m128& packedHalf8, __m128& v1)
{
    v1 = _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(packedHalf8), 16));
}
}   // namespace f4m_141997c90

// @f4 0x141997cb0
namespace f4m_141997cb0 {
void FUN_141997cb0(int64_t argument1,int argument2)
{
  int64_t value1;

  value1 = (int64_t)argument2;
  *(uint32_t *)(argument1 + 0x70 + value1 * 4) = 0;
  *(uint32_t *)(argument1 + 0x90 + value1 * 4) = 0;
  *(uint32_t *)(argument1 + 0xb0 + value1 * 4) = 0;
  *(uint32_t *)(argument1 + 0xd0 + value1 * 4) = 0;
  *(uint32_t *)(value1 * 0x70 + 0xfc + argument1) = 0;
  return;
}
}   // namespace f4m_141997cb0

// @f4 0x141997ce0
namespace f4m_141997ce0 {
struct FloatArray_141997ce0
{
    uint8_t unk00[0x34];
    float values[1];
};

void FUN_141997ce0(FloatArray_141997ce0* self, int index, float value)
{
    self->values[index] = value;
}
}   // namespace f4m_141997ce0

// @f4 0x141997cf0
namespace f4m_141997cf0 {
struct Object_141997cf0
{
    uint8_t unk00[0xfc];   
    float value;           
};

void FUN_141997cf0(uint8_t* base, int index, float value)
{
    Object_141997cf0* entry = (Object_141997cf0*)(base + (int64_t)index * 0x70);
    entry->value = value;
}
}   // namespace f4m_141997cf0

// @f4 0x141997d10
namespace f4m_141997d10 {
struct FogData {
    char pad[0x70];
    float row0[8];
    float row1[8];
    float row2[8];
    float row3[8];
};

void FUN_141997d10(FogData* __restrict obj, int index, const float* __restrict scale)
{
    obj->row0[index] *= scale[0];
    obj->row1[index] *= scale[1];
    obj->row2[index] *= scale[2];
    obj->row3[index] *= scale[3];
}
}   // namespace f4m_141997d10

// @f4 0x141997d80
namespace f4m_141997d80 {
// src: PC_PDB_2019 0x141997d80

struct hkVector4fComparison { __m128 m_quad; };

struct hkSimdFloat32 {
    __m128 m_quad;
    __forceinline void store(float* p) const { _mm_store_ss(p, m_quad); }
};

class hkVector4f {
public:
    __m128 m_quad;
    __forceinline void set(float x, float y, float z, float w) {
        m_quad = _mm_set_ps(w, z, y, x);
    }
    __forceinline hkVector4fComparison lessZero() const {
        hkVector4fComparison c;
        c.m_quad = _mm_cmplt_ps(m_quad, _mm_setzero_ps());
        return c;
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setSelect(hkVector4fComparison c, const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_or_ps(_mm_and_ps(c.m_quad, a.m_quad), _mm_andnot_ps(c.m_quad, b.m_quad));
    }
    template <int I>
    __forceinline hkSimdFloat32 getComponent() const {
        hkSimdFloat32 r; r.m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I,I,I,I)); return r;
    }
};

template <int N>
struct hknpMxContactJacobianBase {
    char m_pad0[0x74];
    float m_x[8];
    float m_y[8];
    float m_z[8];
    float m_w[8];
};

namespace hknpMxContactJacobianUtil {
void scalePenetrations(hknpMxContactJacobianBase<1>* mxJac, int mxJacIdx, const hkVector4f& scale)
{
    hkVector4f rhs;
    rhs.set(mxJac->m_x[mxJacIdx], mxJac->m_y[mxJacIdx], mxJac->m_z[mxJacIdx], mxJac->m_w[mxJacIdx]);
    hkVector4fComparison isNeg = rhs.lessZero();
    hkVector4f scaledRhs;
    scaledRhs.setMul(scale, rhs);
    rhs.setSelect(isNeg, rhs, scaledRhs);
    rhs.getComponent<0>().store(&mxJac->m_x[mxJacIdx]);
    rhs.getComponent<1>().store(&mxJac->m_y[mxJacIdx]);
    rhs.getComponent<2>().store(&mxJac->m_z[mxJacIdx]);
    rhs.getComponent<3>().store(&mxJac->m_w[mxJacIdx]);
}
}
}   // namespace f4m_141997d80
