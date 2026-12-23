// src/f4staging/f4blk_141a00000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141a02100
namespace f4m_141a02100 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141a02100(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_141a02100

// @f4 0x141a02130
namespace f4m_141a02130 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* FUN_141a02130()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141a02130

// @f4 0x141a02160
namespace f4m_141a02160 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* FUN_141a02160()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141a02160

// @f4 0x141a02190
namespace f4m_141a02190 {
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

void FUN_141a02190(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a02190

// @f4 0x141a021c0
namespace f4m_141a021c0 {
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

void FUN_141a021c0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a021c0

// @f4 0x141a021f0
namespace f4m_141a021f0 {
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

void FUN_141a021f0(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141a021f0

// @f4 0x141a02230
namespace f4m_141a02230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141a02230(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a02230

// @f4 0x141a02270
namespace f4m_141a02270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141a02270(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a02270

// @f4 0x141a022b0
namespace f4m_141a022b0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141a022b0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141a022b0
template <>
void hkRefPtr<Obj_141a022b0>::operator=(Obj_141a022b0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141a022b0

// @f4 0x141a02b20
namespace f4m_141a02b20 {
extern "C" void FUN_141a02df0(void* self);
extern "C" void* FUN_141a034c0(void* settings);
extern "C" char DAT_141a43650;

class hkbLuaBase
{
public:
    static void* openLua();
};

struct HksStateSettings
{
    char m_pad[8];
    void* m_callback;
    char m_rest[0x80];
};

// src: PC_PDB_2019 0x141a02b20
void* hkbLuaBase::openLua()
{
    HksStateSettings settings;
    FUN_141a02df0(&settings);
    settings.m_callback = &DAT_141a43650;
    return FUN_141a034c0(&settings);
}
}   // namespace f4m_141a02b20

// @f4 0x141a02b60
namespace f4m_141a02b60 {
class hkbLuaBase
{
public:
    static bool isLuaDebuggerConnected(void* vL);
};

// src: PC_PDB_2019 0x141a02b60
bool hkbLuaBase::isLuaDebuggerConnected(void* vL)
{
    return false;
}
}   // namespace f4m_141a02b60

// @f4 0x141a02b70
namespace f4m_141a02b70 {
// src: PC_PDB_2019 0x141a02b70
struct hkbLuaBase
{
    static void closeLuaDebugger(void* vL);
};

// Closes the debugger session attached to the Lua state vL.
void hkbLuaBase::closeLuaDebugger(void* vL)
{
}
}   // namespace f4m_141a02b70

// @f4 0x141a02b80
namespace f4m_141a02b80 {
bool FUN_141a02b80()
{
    return false;
}
}   // namespace f4m_141a02b80

// @f4 0x141a02b90
namespace f4m_141a02b90 {
struct HksObject_141a02b90
{
    uint32_t type;              
    uint32_t unk04;             
    uint64_t value;             
};

struct LuaState_141a02b90
{
    uint8_t unk00[0x48];        
    HksObject_141a02b90* stack; 
    uint8_t unk50[0x20];        
    HksObject_141a02b90 global; 
};

struct LuaDebug_141a02b90
{
    uint8_t unk00[0x20];        
    const char* source;         
    uint8_t unk28[0x10];        
    int line;                   
    uint8_t unk3c[0x214];       
};

struct StringPtr_141a02b90
{
    void* data;                 
};

struct FileInfo_141a02b90
{
    StringPtr_141a02b90 file; 
    int line;                   
};

LuaState_141a02b90* FUN_141a02c80(void* vL);
void FUN_141a52750(LuaState_141a02b90* state, const char* text, uint64_t length);
HksObject_141a02b90 FUN_141a0b680(LuaState_141a02b90* state, HksObject_141a02b90 object, HksObject_141a02b90 key);
int FUN_141a03550(LuaState_141a02b90* state, const int32_t& level, LuaDebug_141a02b90* debug);
void FUN_1414b01e0(StringPtr_141a02b90* destination, const char* source);

extern int32_t DAT_142df6608;

// src: PC_PDB_2019 0x141a02b90
int FUN_141a02b90(void* vL, const char* functionName, FileInfo_141a02b90* result)
{
    LuaState_141a02b90* state = FUN_141a02c80(vL);
    HksObject_141a02b90 global = state->global;

    if (functionName == 0)
    {
        HksObject_141a02b90* top = state->stack;
        HksObject_141a02b90* newTop = top + 1;
        top->type = (uint32_t)(uintptr_t)functionName;
        state->stack = newTop;
    }
    else
    {
        FUN_141a52750(state, functionName, strlen(functionName));
    }

    HksObject_141a02b90* stack = state->stack;
    HksObject_141a02b90 key = stack[-1];
    HksObject_141a02b90 field = FUN_141a0b680(state, global, key);
    stack = state->stack;
    stack[-1] = field;

    LuaDebug_141a02b90 debug;
    state->stack = stack;
    int status = FUN_141a03550(state, DAT_142df6608, &debug);
    if (status != 0)
    {
        FUN_1414b01e0(&result->file, debug.source);
        result->line = debug.line;
    }
    return status;
}
}   // namespace f4m_141a02b90

// @f4 0x141a02c80
namespace f4m_141a02c80 {
// src: PC_PDB_2019 0x141a02c80  static hkbInternal::lua_State* hkbLuaBase::convertToLuaState(void* luaState)
struct FUN_141a02c80
{
    FUN_141a02c80();
};

FUN_141a02c80::FUN_141a02c80()
{
}
}   // namespace f4m_141a02c80

// @f4 0x141a02c90
namespace f4m_141a02c90 {
namespace hkbInternal {

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

struct lua_State;

namespace hks {
struct cclosure;
struct HksClosure;
struct HksGlobal;
struct HashTable;
struct InternString;
struct Metatable;
struct StructInst;
struct UpValue;
struct UserData;
}

union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* m_next;
};

struct UserData : ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

struct CallStack
{
    struct ActivationRecord;

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const void* m_current_lua_pc;
    const void* m_hook_return_addr;
    int m_hook_level;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
};

void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);
HksObject hks_obj_getfield(lua_State* s, const HksObject object, const HksObject key);
int hksi_lua_error(lua_State* s);

}

namespace hkbLuaBase {

struct LuaOptions
{
    const char* m_functionName;
    const void* m_skeleton;
    const void* m_context;
    const void* m_handleEvent;
    void* m_generatorOutput;
    void* m_spatialQueryInterface;
    float m_timestep;
    int m_functionRef;
    unsigned int m_interpreterMagic;
};

}

static inline int isTopUserdata(hkbInternal::lua_State* s)
{
    const hkbInternal::HksObject* obj = s->m_apistack.top - 1;
    if (obj < s->m_apistack.base)
        return 0;
    unsigned int type = obj->t & 0xf;
    return type == hkbInternal::TUSERDATA || type == hkbInternal::TLIGHTUSERDATA;
}

static inline void* toTopUserdata(hkbInternal::lua_State* s)
{
    const hkbInternal::HksObject* obj = s->m_apistack.top - 1;
    if (obj < s->m_apistack.base)
        return 0;
    unsigned int type = obj->t & 0xf;
    if (type == hkbInternal::TUSERDATA)
        return obj->v.userData->m_data;
    if (type == hkbInternal::TLIGHTUSERDATA)
        return obj->v.ptr;
    return 0;
}

// src: PC_PDB_2019 0x141a02c90
void hkbLuaInterpreterCheck(hkbInternal::lua_State* s)
{
    using namespace hkbInternal;

    // Inlined hksi_lua_getglobal(s, "hkbSelf")
    HksObject globals = s->globals;
    hksi_lua_pushlstring(s, "hkbSelf", sizeof("hkbSelf") - 1);
    HksObject value = hks_obj_getfield(s, globals, *(s->m_apistack.top - 1));

    // Q14: __restrict on the popped stack pointer preserves the pop/push arithmetic in rax
    HksObject* __restrict popped = s->m_apistack.top;
    s->m_apistack.top = popped - 1;
    HksObject* dst = s->m_apistack.top;
    *dst = value;
    s->m_apistack.top = dst + 1;

    if (!isTopUserdata(s) || static_cast<const hkbLuaBase::LuaOptions*>(toTopUserdata(s))->m_interpreterMagic != 0x7344ee80u)
    {
        hksi_lua_pushlstring(s, "Cannot execute Lua here", sizeof("Cannot execute Lua here") - 1);
        hksi_lua_error(s);
    }

    --s->m_apistack.top;
}
}   // namespace f4m_141a02c90

// @f4 0x141a02d80
namespace f4m_141a02d80 {
// src: PC_PDB_2019 0x141a02d80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class function;

extern char DAT_141a43180[];

struct hkbInternal_HksCompilerSettings_BytecodeSharingF_8f57
{
    hkbInternal_HksCompilerSettings_BytecodeSharingF_8f57() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct hkbInternal_HksCompilerSettings_IntLiteralOption_a585
{
    hkbInternal_HksCompilerSettings_IntLiteralOption_a585() : unk00(0) {}

    uint32_t unk00;   // 00
};

namespace hkbInternal {
class HksCompilerSettings
{
public:
    HksCompilerSettings();

    int m_emitStructCode;   // 00
    void* m_stripNames;   // 08 const char**
    int m_emitGlobalMemoization;   // 10
    int _m_isHksGlobalMemoTestingMode;   // 14
    hkbInternal_HksCompilerSettings_BytecodeSharingF_8f57 m_bytecodeSharingFormat;   // 18 hkbInternal::HksCompilerSettings::BytecodeSharingFormat
    hkbInternal_HksCompilerSettings_IntLiteralOption_a585 m_enableIntLiterals;   // 1C hkbInternal::HksCompilerSettings::IntLiteralOptions
    function* m_debugMap;   // 20
};
}


hkbInternal::HksCompilerSettings::HksCompilerSettings()
    : m_emitStructCode((int)0x1), m_stripNames(0), m_emitGlobalMemoization((int)0x1), _m_isHksGlobalMemoTestingMode(0), m_bytecodeSharingFormat(), m_enableIntLiterals(), m_debugMap((function*)DAT_141a43180)
{
}
}   // namespace f4m_141a02d80

// @f4 0x141a02db0
namespace f4m_141a02db0 {
// src: PC_PDB_2019 0x141a02db0
namespace hkbInternal {
class HksCompilerSettings {
public:
    void setStrip(char const * *);
};
}

void hkbInternal::HksCompilerSettings::setStrip(char const * * value)
{
    *reinterpret_cast<char const * **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = value;
}
}   // namespace f4m_141a02db0

// @f4 0x141a02dc0
namespace f4m_141a02dc0 {
int64_t FUN_141a02dc0(int64_t argument1)
{
  int64_t *value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int64_t **)(argument1 + 8);
  if (value1 == (int64_t *)0x0) {
    return 0;
  }
  value3 = 0;
  value2 = *value1;
  while (value2 != 0) {
    value1 = value1 + 1;
    value3 = value3 + 1;
    value2 = *value1;
  }
  return value3;
}
}   // namespace f4m_141a02dc0

// @f4 0x141a02df0
namespace f4m_141a02df0 {
struct Allocator;
void FUN_141a02d80(Allocator* allocator) throw();
const Allocator* FUN_141a02f10() throw();
void FUN_141a175b0();
void FUN_141a42fc0();
// src: reasoned name
extern char DAT_141a42f50[];

// src: reasoned name
struct Allocator {
    void* unknown000[5];
    Allocator() { FUN_141a02d80(this); }
};

// A script state's settings.  src: string "Main State"
struct StateSettings {
    int32_t stackSize;
    int32_t callDepth;
    void (*allocate)();
    void* allocateContext;
    void (*free)();
    void* panic;
    const char* name;
    int32_t unknown030;
    int32_t unknown034;
    int32_t unknown038;
    char unknown03c[4];
    Allocator allocator;
    void* unknown068;
    int32_t unknown070;
    char unknown074[4];
    void* unknown078;
    int32_t unknown080;
    int32_t unknown084;
    int32_t unknown088;

    StateSettings();
};

StateSettings::StateSettings()
{
    allocate = FUN_141a175b0;
    allocateContext = 0;
    free = FUN_141a42fc0;
    stackSize = 100;
    panic = DAT_141a42f50;
    callDepth = 10;
    unknown030 = 8;
    unknown034 = 8;
    unknown038 = 0x80;
    name = "Main State";
    unknown070 = -1;
    unknown068 = 0;
    allocator = *FUN_141a02f10();
    unknown078 = 0;
    unknown080 = 0;
    unknown084 = 1;
    unknown088 = 0x20;
}
}   // namespace f4m_141a02df0

// @f4 0x141a02ed0
namespace f4m_141a02ed0 {
extern uint64_t FUN_141a02f10(void);

void FUN_141a02ed0(uint64_t *argument1)
{
  uint64_t *value1;

  value1 = (uint64_t *)FUN_141a02f10();
  *value1 = *argument1;
  value1[1] = argument1[1];
  value1[2] = argument1[2];
  value1[3] = argument1[3];
  value1[4] = argument1[4];
  return;
}
}   // namespace f4m_141a02ed0

// @f4 0x141a02f10
namespace f4m_141a02f10 {
extern unsigned char DAT_145b0a4b0[];

void* FUN_141a02f10()
{
    return DAT_145b0a4b0;
}
}   // namespace f4m_141a02f10

// @f4 0x141a02f20
namespace f4m_141a02f20 {
extern void* DAT_14383b5c8;

void FUN_141a02f20(void* apArg1)
{
    DAT_14383b5c8 = apArg1;
}
}   // namespace f4m_141a02f20

// @f4 0x141a02f30
namespace f4m_141a02f30 {
extern void* DAT_14383b5c8;

void* FUN_141a02f30()
{
    return DAT_14383b5c8;
}
}   // namespace f4m_141a02f30

// @f4 0x141a02f40
namespace f4m_141a02f40 {
extern void FUN_141a175b0();
extern uint8_t DAT_141a197d0;
extern uint8_t DAT_141a197e0;

struct InitObject_141a02f40
{
    uint64_t unk00;          
    void* unk08;             
    uint64_t unk10;          
    void* unk18;             
    uint32_t unk20;          
    uint32_t unk24;          
    void* unk28;             
};

InitObject_141a02f40* FUN_141a02f40(InitObject_141a02f40* object)
{
    object->unk00 = 0x200000;
    object->unk10 = 0;
    object->unk08 = (void*)&FUN_141a175b0;
    object->unk20 = 0x64;
    object->unk18 = &DAT_141a197d0;
    object->unk28 = &DAT_141a197e0;
    return object;
}
}   // namespace f4m_141a02f40

// @f4 0x141a02f90
namespace f4m_141a02f90 {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141a17f90(uint64_t, uint64_t, uint64_t);

void FUN_141a02f90(uint64_t *argument1)
{
  uint64_t value1;
  uint64_t value2;
  int64_t value3;

  value2 = ((Callback4R)(argument1[1]))((uint64_t)(argument1[2]), (uint64_t)(0), (uint64_t)(0), (uint64_t)(*argument1));
  value3 = FUN_141a17f90((uint64_t)(value2), (uint64_t)(*argument1), (uint64_t)(0));
  *(uint64_t *)(value3 + 0x390) = argument1[1];
  value1 = argument1[2];
  *(uint64_t *)(value3 + 0x3a0) = value2;
  *(uint64_t *)(value3 + 0x398) = value1;
  *(uint64_t *)(value3 + 0x3b8) = argument1[3];
  *(uint32_t *)(value3 + 0x3c0) = *(uint32_t *)(argument1 + 4);
  *(uint64_t *)(value3 + 0x3c8) = argument1[5];
  return;
}
}   // namespace f4m_141a02f90
