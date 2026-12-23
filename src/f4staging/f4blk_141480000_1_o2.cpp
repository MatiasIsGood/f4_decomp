// src/f4staging/f4blk_141480000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x141481030
namespace f4m_141481030 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4c3a9600...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda4c3a9600FuncImpl
{
    virtual Lambda4c3a9600FuncImpl* _Copy(void* where) = 0;
    virtual Lambda4c3a9600FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4c3a9600FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda4c3a9600FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141481030

// @f4 0x141481090
namespace f4m_141481090 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4d6e63e2...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda4d6e63e2FuncImpl
{
    virtual Lambda4d6e63e2FuncImpl* _Copy(void* where) = 0;
    virtual Lambda4d6e63e2FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4d6e63e2FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda4d6e63e2FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141481090

// @f4 0x1414810f0
namespace f4m_1414810f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14147fea0(void*);

void FUN_1414810f0(Object* apArg1)
{
    FUN_14147fea0(&apArg1->m8);
}
}   // namespace f4m_1414810f0

// @f4 0x141481100
namespace f4m_141481100 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14147fd60(void*);

void FUN_141481100(Object* apArg1)
{
    FUN_14147fd60(&apArg1->m8);
}
}   // namespace f4m_141481100

// @f4 0x141481110
namespace f4m_141481110 {
void* FUN_141481110(void* value)
{
    return value;
}
}   // namespace f4m_141481110

// @f4 0x141481120
namespace f4m_141481120 {
void* FUN_141481120(void* value)
{
    return value;
}
}   // namespace f4m_141481120

// @f4 0x141481130
namespace f4m_141481130 {
void* FUN_141481130(void* value)
{
    return value;
}
}   // namespace f4m_141481130

// @f4 0x141481140
namespace f4m_141481140 {
void* FUN_141481140(void* value)
{
    return value;
}
}   // namespace f4m_141481140

// @f4 0x141481150
namespace f4m_141481150 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141481150(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141481150

// @f4 0x141481160
namespace f4m_141481160 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141481160(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141481160

// @f4 0x141481170
namespace f4m_141481170 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db61f8;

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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4c3a9600039c37368088ffe3a15909dc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4c3a9600_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db61f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141481170

// @f4 0x1414811f0
namespace f4m_1414811f0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db61b8;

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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4d6e63e22afb2d37e36510106c6a6393>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4d6e63e2_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db61b8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1414811f0

// @f4 0x141481270
namespace f4m_141481270 {
// src: reasoned name

extern unsigned char DAT_143827210[];

void* FUN_141481270()
{
    return DAT_143827210;
}
}   // namespace f4m_141481270

// @f4 0x141481280
namespace f4m_141481280 {
// src: reasoned name

extern unsigned char DAT_1438271d0[];

void* FUN_141481280()
{
    return DAT_1438271d0;
}
}   // namespace f4m_141481280

// @f4 0x141481290
namespace f4m_141481290 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141481290(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141481290

// @f4 0x1414812e0
namespace f4m_1414812e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1414812e0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1414812e0

// @f4 0x141481330
namespace f4m_141481330 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141481330(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141481330

// @f4 0x141481380
namespace f4m_141481380 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141481380(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141481380

// @f4 0x1414813f0
namespace f4m_1414813f0 {
extern int DAT_145adf908;
extern unsigned char DAT_145adf7b0[];
void FUN_1414816b0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbde0();

void* FUN_1414813f0()
{
    if ((DAT_145adf908 & 1) == 0)
    {
        DAT_145adf908 = DAT_145adf908 | 1;
        FUN_1414816b0(DAT_145adf7b0);
        FUN_142936bcc(FUN_142bfbde0);
    }
    return DAT_145adf7b0;
}
}   // namespace f4m_1414813f0

// @f4 0x141481440
namespace f4m_141481440 {
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallResult(void* callback, uint64_t handle);

class BSSteamSystemUtility;
struct EncryptedAppTicketResponse_t;

template <class T, class U>
struct CCallResult
{
    uint8_t  m_auGap08[8];
    uint64_t m_uHandle10;  // 0x10

    ~CCallResult();

    virtual void Run();
};

template <class T, class U>
CCallResult<T, U>::~CCallResult()
{
    uint64_t handle = m_uHandle10;
    if (handle)
    {
        SteamAPI_UnregisterCallResult(this, handle);
        m_uHandle10 = 0;
    }
}

template <class T, class U>
void CCallResult<T, U>::Run()
{
}

template struct CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>;
}   // namespace f4m_141481440

// @f4 0x1414814b0
namespace f4m_1414814b0 {
typedef uint64_t SteamAPICall_t;
struct EncryptedAppTicketResponse_t { int m_eResult; };
struct DlcInstalled_t { uint32_t m_nAppID; };
struct GameOverlayActivated_t { uint8_t m_bActive; };

extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallResult(void* pCallback, SteamAPICall_t hAPICall);

class CCallbackBase
{
public:
    CCallbackBase() { m_nCallbackFlags = 0; m_iCallback = 0; }
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, SteamAPICall_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

    uint8_t m_nCallbackFlags;
    int m_iCallback;
};

class BSSteamSystemUtility;

template <class T, class P, bool bGameServer>
class CCallback : protected CCallbackBase
{
public:
    virtual ~CCallback() throw() { if (m_nCallbackFlags & 0x01) SteamAPI_UnregisterCallback(this); }
    virtual void Run(void* pvParam);
    virtual void Run(void* pvParam, bool bIOFailure, SteamAPICall_t hSteamAPICall);
    virtual int GetCallbackSizeBytes();

    T* m_pObj;
    void (T::*m_Func)(P*);
};

template <class T, class P>
class CCallResult : protected CCallbackBase
{
public:
    virtual ~CCallResult() throw() { Cancel(); }
    void Cancel()
    {
        if (m_hAPICall) {
            SteamAPI_UnregisterCallResult(this, m_hAPICall);
            m_hAPICall = 0;
        }
    }
    virtual void Run(void* pvParam);
    virtual void Run(void* pvParam, bool bIOFailure, SteamAPICall_t hSteamAPICall);
    virtual int GetCallbackSizeBytes();

    SteamAPICall_t m_hAPICall;
    T* m_pObj;
    void (T::*m_Func)(P*, bool);
};

class BSSystemUtility
{
public:
    virtual ~BSSystemUtility() throw();
    uint8_t pad[0xe0];
};

class __declspec(novtable) BSSteamSystemUtility : public BSSystemUtility
{
public:
    virtual ~BSSteamSystemUtility() throw();

    CCallback<BSSteamSystemUtility, GameOverlayActivated_t, false> OverlayActivatedCallback;   // 0xe8
    CCallback<BSSteamSystemUtility, DlcInstalled_t, false> DlcInstalledCallback;               // 0x108
    bool bSteamInitialized;
    CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t> UserAuthenticatedCallback;  // 0x130
};

// src: PC_PDB_2019 0x1414814b0
BSSteamSystemUtility::~BSSteamSystemUtility() throw()
{
}
}   // namespace f4m_1414814b0

// @f4 0x141481540
namespace f4m_141481540 {
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallResult(void* callback, uint64_t call);

struct CallResultHolder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_141481540(CallResultHolder* object)
{
    uint64_t callResult = object->unknown010;
    if (callResult)
    {
        SteamAPI_UnregisterCallResult(object, callResult);
        object->unknown010 = 0;
    }
}
}   // namespace f4m_141481540

// @f4 0x141481570
namespace f4m_141481570 {
// Returns the fixed value 0x4; what the value means is not known yet.
int FUN_141481570()
{
    return 0x4;
}
}   // namespace f4m_141481570

// @f4 0x141481580
namespace f4m_141481580 {
// Returns the fixed value 0x4; what the value means is not known yet.
int FUN_141481580()
{
    return 0x4;
}
}   // namespace f4m_141481580

// @f4 0x141481590
namespace f4m_141481590 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_141481590()
{
    return 0x1;
}
}   // namespace f4m_141481590

// @f4 0x1414815a0
namespace f4m_1414815a0 {
// src: RTTI (CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>); Steamworks SDK layout
class BSSteamSystemUtility_1414815a0 {
};

typedef void (BSSteamSystemUtility_1414815a0::*CallResultFunc_1414815a0)(void* result, bool ioFailure);

struct CCallResultView_1414815a0 {
    void* vtable;                           // 00
    unsigned char callbackFlags;            // 08
    int callback;                           // 0c
    unsigned long long apiCall;             // 10
    BSSteamSystemUtility_1414815a0* object; // 18
    CallResultFunc_1414815a0 func;          // 20
};

// src: RTTI (slot 1 of CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>; Steamworks CCallResult::Run(void*))
void FUN_1414815a0(CCallResultView_1414815a0* call, void* result)
{
    call->apiCall = 0;
    (call->object->*call->func)(result, false);
}
}   // namespace f4m_1414815a0

// @f4 0x1414815c0
namespace f4m_1414815c0 {
// src: RTTI (CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>); Steamworks SDK layout
class BSSteamSystemUtility_1414815c0 {
};

typedef void (BSSteamSystemUtility_1414815c0::*CallResultFunc_1414815c0)(void* result, bool ioFailure);

struct CCallResultView_1414815c0 {
    void* vtable;                           // 00
    unsigned char callbackFlags;            // 08
    int callback;                           // 0c
    unsigned long long apiCall;             // 10
    BSSteamSystemUtility_1414815c0* object; // 18
    CallResultFunc_1414815c0 func;          // 20
};

// src: RTTI (slot 0 of CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>; Steamworks CCallResult::Run(void*, bool, SteamAPICall_t))
void FUN_1414815c0(CCallResultView_1414815c0* call, void* result, bool ioFailure, unsigned long long apiCall)
{
    if (apiCall == call->apiCall) {
        call->apiCall = 0;
        (call->object->*call->func)(result, ioFailure);
    }
}
}   // namespace f4m_1414815c0

// @f4 0x1414815e0
namespace f4m_1414815e0 {
struct Object_1414815e0
{
    void FUN_1414815e0();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_1414815e0::FUN_1414815e0()
{
    callback(context);
}
}   // namespace f4m_1414815e0

// @f4 0x1414815f0
namespace f4m_1414815f0 {
struct Object_1414815f0
{
    void FUN_1414815f0();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_1414815f0::FUN_1414815f0()
{
    callback(context);
}
}   // namespace f4m_1414815f0

// @f4 0x141481600
namespace f4m_141481600 {
struct Object_141481600
{
    void FUN_141481600();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141481600::FUN_141481600()
{
    callback(context);
}
}   // namespace f4m_141481600

// @f4 0x141481610
namespace f4m_141481610 {
struct Object_141481610
{
    void FUN_141481610();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141481610::FUN_141481610()
{
    callback(context);
}
}   // namespace f4m_141481610

// @f4 0x141481620
namespace f4m_141481620 {
extern void (*DAT_142c18658)(void);

void FUN_141481620(void)
{
    DAT_142c18658();
    return;
}
}   // namespace f4m_141481620

// @f4 0x141481630
namespace f4m_141481630 {
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* callback); // src: steam_api import

// Reasoned: the Steam callback's unregister call.
void FUN_141481630(void* callback)
{
    SteamAPI_UnregisterCallback(callback);
}
}   // namespace f4m_141481630

// @f4 0x141481640
namespace f4m_141481640 {
extern int DAT_145adf918;
extern unsigned char DAT_145adf910[];
void FUN_141482080(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfbe70();

void* FUN_141481640()
{
    if ((DAT_145adf918 & 1) == 0)
    {
        DAT_145adf918 = DAT_145adf918 | 1;
        FUN_141482080(DAT_145adf910);
        FUN_142936bcc(FUN_142bfbe70);
    }
    return DAT_145adf910;
}
}   // namespace f4m_141481640

// @f4 0x1414816b0
namespace f4m_1414816b0 {
extern "C" {
extern const void* const DAT_142db6238[];
extern const void* const DAT_142db6258[];
extern const void* const DAT_142db6278[];
extern const void* const DAT_142db62d8[];
extern unsigned char DAT_145adf980[];
extern void DAT_1414817b0();
extern void DAT_1414817e0();
void FUN_14292c860(void* object);
void FUN_142936d38(__int64 destination, int value, unsigned __int64 count);
__declspec(dllimport) void SteamAPI_RegisterCallback(void* callback, int id);
}

// Steam callback object layout (PDB 1.10.155).
struct SteamCallback
{
    const void* vftable;        // 0x00
    uint8_t flags;              // 0x08
    uint8_t pad09[3];           // 0x09
    uint32_t callbackId;        // 0x0c
    void* obj;                  // 0x10
    void (*func)();             // 0x18
};

// Steam call-result object layout (PDB 1.10.155).
struct SteamCallResult
{
    const void* vftable;        // 0x00
    uint8_t flags;              // 0x08
    uint8_t pad09[3];           // 0x09
    uint32_t callbackId;        // 0x0c
    __int64 apiCall;            // 0x10
    void* obj;                  // 0x18
    void (*func)();             // 0x20
};

struct BSSteamSystemUtility
{
    const void* vftable;        // 0x000
    uint8_t basePad[0xe8 - 8];  // 0x008
    SteamCallback overlay;      // 0x0e8
    SteamCallback dlc;          // 0x108
    bool initialized;           // 0x128
    uint8_t pad129[7];          // 0x129
    SteamCallResult auth;       // 0x130

    // src: PC_PDB_2019 0x1414816b0
    BSSteamSystemUtility();
};

BSSteamSystemUtility::BSSteamSystemUtility()
{
    FUN_14292c860(this);

    SteamCallback* overlay = &this->overlay;
    this->vftable = DAT_142db62d8;
    uint32_t zero = 0;
    overlay->flags = 0;
    overlay->vftable = DAT_142db6238;
    overlay->callbackId = zero;
    overlay->obj = this;
    overlay->func = DAT_1414817b0;
    if (DAT_1414817b0 != nullptr)
    {
        overlay->obj = this;
        overlay->func = DAT_1414817b0;
        SteamAPI_RegisterCallback(overlay, 331);
    }

    SteamCallback* dlc = &this->dlc;
    dlc->vftable = DAT_142db6258;
    dlc->flags = static_cast<uint8_t>(zero);
    dlc->callbackId = zero;
    dlc->obj = this;
    dlc->func = DAT_1414817e0;
    if (DAT_1414817e0 != nullptr)
    {
        dlc->obj = this;
        dlc->func = DAT_1414817e0;
        SteamAPI_RegisterCallback(dlc, 1005);
    }

    bool* initField = &this->initialized;
    *initField = false;
    this->auth.flags = static_cast<uint8_t>(zero);
    this->auth.vftable = DAT_142db6278;
    this->auth.apiCall = zero;
    this->auth.obj = nullptr;
    this->auth.func = nullptr;
    this->auth.callbackId = 154;
    FUN_142936d38(reinterpret_cast<__int64>(DAT_145adf980), 0, 0x104);
}
}   // namespace f4m_1414816b0

// @f4 0x1414817b0
namespace f4m_1414817b0 {
struct GameOverlayActivated_t
{
    unsigned char m_bActive;   // not zero while the overlay is open
};

class BSSystemUtility
{
public:
    enum EVENT_NOTIFICATION
    {
        EVENT_OVERLAY_OPENED = 5,
        EVENT_OVERLAY_CLOSED = 6
    };
    typedef void (*EventNotificationCallback)(EVENT_NOTIFICATION aeEvent);

    virtual ~BSSystemUtility();
    void NotifyEvent(EVENT_NOTIFICATION aeEvent) { if (pEventCallback) pEventCallback(aeEvent); }

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90;
    EventNotificationCallback pEventCallback;   // 0x98: told about system events
};

class BSSteamSystemUtility : public BSSystemUtility
{
public:
    void OnGameOverlayActivated(GameOverlayActivated_t* apParam);
};

// src: reasoned name (the handler the constructor registers for the Steam callback GameOverlayActivated_t)
void BSSteamSystemUtility::OnGameOverlayActivated(GameOverlayActivated_t* apParam)
{
    EVENT_NOTIFICATION event;
    if (apParam->m_bActive)
        event = EVENT_OVERLAY_OPENED;
    else
        event = EVENT_OVERLAY_CLOSED;
    NotifyEvent(event);
}
}   // namespace f4m_1414817b0

// @f4 0x1414817e0
namespace f4m_1414817e0 {
struct Record_1414817e0
{
    unsigned char unknown[0xe5];
    unsigned char value;
};

void FUN_1414817e0(Record_1414817e0* self)
{
    self->value = 1;
}
}   // namespace f4m_1414817e0

// @f4 0x1414817f0
namespace f4m_1414817f0 {
class ISteamUser
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual bool GetEncryptedAppTicket(void* pTicket, int cbMaxTicket, uint32_t* pcbTicket);
};

extern "C" __declspec(dllimport) ISteamUser* SteamUser();

struct EncryptedAppTicketResponse_t
{
    int m_eResult;
};

extern unsigned char DAT_145adf980[0x104];      // _UserAuthID
extern uint32_t DAT_145adfa84;                  // _UserAuthIDSize

class BSSystemUtility
{
public:
    char pad00[0xa8];
    void (*pAuthCallback)(void*);   // 0xa8
};

class BSSteamSystemUtility : public BSSystemUtility
{
public:
    void OnUserAuthenticated(EncryptedAppTicketResponse_t* pParam, bool aIOFailure);

    char pad00b[0x128 - 0xb0];
    bool bSteamInitialized;         // 0x128
};

// src: PC_PDB_2019 0x1414817f0
void BSSteamSystemUtility::OnUserAuthenticated(EncryptedAppTicketResponse_t* pParam, bool aIOFailure)
{
    if (bSteamInitialized && SteamUser())
    {
        if (!aIOFailure && pParam && pParam->m_eResult == 1)
            SteamUser()->GetEncryptedAppTicket(DAT_145adf980, 0x104, &DAT_145adfa84);
        if (pAuthCallback)
            pAuthCallback(0);
    }
}
}   // namespace f4m_1414817f0

// @f4 0x141481880
namespace f4m_141481880 {
extern char DAT_145adf980;
extern unsigned int DAT_145adfa84;

// src: reasoned; hands out a global buffer and its 32-bit length through two out parameters. Name unknown.
void FUN_141481880(void* unused, void** buffer, unsigned long long* length)
{
    *buffer = &DAT_145adf980;
    *length = DAT_145adfa84;
}
}   // namespace f4m_141481880

// @f4 0x1414818a0
namespace f4m_1414818a0 {
extern "C" __declspec(dllimport) bool SteamAPI_Init();

// src: reasoned layout: the Steam wrapper keeps the SteamAPI_Init result at +0x128
struct SteamWrapperView_1414818a0 {
    char unk000[0x128];
    bool initialized;  // 128
};

// src: Steamworks import (SteamAPI_Init); stores whether Steam started. Name unknown.
void FUN_1414818a0(SteamWrapperView_1414818a0* wrapper)
{
    wrapper->initialized = SteamAPI_Init();
}
}   // namespace f4m_1414818a0

// @f4 0x1414818d0
namespace f4m_1414818d0 {
class BSSteamSystemUtility;

void FUN_1414818d0(BSSteamSystemUtility*)
{
}
}   // namespace f4m_1414818d0

// @f4 0x1414818e0
namespace f4m_1414818e0 {
extern "C" __declspec(dllimport) void SteamAPI_RunCallbacks();

// src: reasoned layout: the Steam wrapper keeps the SteamAPI_Init result at +0x128
struct SteamWrapperView_1414818e0 {
    char unk000[0x128];
    bool initialized;  // 128
};

// src: Steamworks import (SteamAPI_RunCallbacks); pumps Steam callbacks once Steam started. Name unknown.
void FUN_1414818e0(SteamWrapperView_1414818e0* wrapper)
{
    if (wrapper->initialized) {
        SteamAPI_RunCallbacks();
    }
}
}   // namespace f4m_1414818e0

// @f4 0x141481900
namespace f4m_141481900 {
extern "C" __declspec(dllimport) void* __cdecl SteamUser();
extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallResult(void* callback, uint64_t apiCall);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallResult(void* callback, uint64_t apiCall);

extern uint8_t DAT_145adf980;
void FUN_1414817f0();

// Steam call-result record: registration state plus the owner and handler.
struct SteamCallResult_141481900 {
    uint8_t unk00[0x10];
    uint64_t apiCall;
    void* owner;
    void* handler;
};

// src: RTTI
class BSSteamSystemUtility {
public:
    void FUN_141481900();

    uint8_t unk00[0xa8];
    void (*notifyCallback)(int);
    uint8_t unkB0[0x78];
    bool steamInitialized;
    uint8_t unk129[7];
    SteamCallResult_141481900 authResult;
};

void BSSteamSystemUtility::FUN_141481900()
{
    if (steamInitialized && SteamUser() && !DAT_145adf980) {
        uint32_t includedData = 0;
        void* user = SteamUser();
        typedef uint64_t (*RequestTicketFn)(void*, uint32_t*, int);
        uint64_t apiCall = (*(RequestTicketFn**)user)[20](user, &includedData, 4);

        SteamCallResult_141481900* result = &authResult;
        if (result->apiCall)
            SteamAPI_UnregisterCallResult(result, result->apiCall);
        result->apiCall = apiCall;
        result->owner = this;
        result->handler = (void*)FUN_1414817f0;
        if (apiCall)
            SteamAPI_RegisterCallResult(result, apiCall);
    } else if (notifyCallback) {
        notifyCallback(0);
    }
}
}   // namespace f4m_141481900

// @f4 0x1414819d0
namespace f4m_1414819d0 {
// src: Steamworks SDK (ISteamApps: slot 6 BIsDlcInstalled, slot 11 BGetDLCDataByIndex)
class ISteamApps {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual bool BIsDlcInstalled(uint32_t appID);
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual bool BGetDLCDataByIndex(int32_t index, uint32_t* appID, bool* available, char* name, int32_t nameSize);
};

extern "C" __declspec(dllimport) ISteamApps* __cdecl SteamApps();   // Steamworks SDK

// src: Steamworks SDK (ISteamFriends: slot 31 ActivateGameOverlayToStore)
class ISteamFriends {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void ActivateGameOverlayToStore(uint32_t appID, int32_t flag);
};

extern "C" __declspec(dllimport) ISteamFriends* __cdecl SteamFriends();   // Steamworks SDK

class BSSteamSystemUtility;

// src: RTTI (slot 12 of BSSteamSystemUtility's vtable); the function's name is not known. Opens the Steam overlay's
// store page for the DLC at the index (its app ID from Steam; the base store page without one).
void FUN_1414819d0(BSSteamSystemUtility* utility, uint32_t index)
{
    ISteamFriends* friends = SteamFriends();
    if (friends) {
        uint32_t appID = 0;
        if (index < 0xFFFFFFFF && SteamApps()) {
            bool available = false;
            char name[0x104];
            memset(name, 0, sizeof(name));
            SteamApps()->BGetDLCDataByIndex(index, &appID, &available, name, sizeof(name));
        }
        friends->ActivateGameOverlayToStore(appID, 0);
    }
}
}   // namespace f4m_1414819d0

// @f4 0x141481a90
namespace f4m_141481a90 {
// Minimal Steam API surface used by this function (steam_api interface layout).
class ISteamApps {
public:
    virtual bool BIsSubscribed() = 0;
    virtual bool BIsLowViolence() = 0;
    virtual bool BIsCybercafe() = 0;
    virtual bool BIsVACBanned() = 0;
    virtual const char* GetCurrentGameLanguage() = 0;
    virtual const char* GetAvailableGameLanguages() = 0;
    virtual bool BIsDlcInstalled(unsigned int appID) = 0;
    virtual unsigned int GetEarliestPurchaseUnixTime(unsigned int appID) = 0;
    virtual bool BIsSubscribedFromFreeWeekend() = 0;
    virtual int GetDLCCount() = 0;
    virtual bool BIsAppInstalledReserved() = 0;
    virtual bool BGetDLCDataByIndex(int iDLC, unsigned int* pAppID, bool* pbAvailable, char* pchName, int cchNameBufferSize) = 0;
};
class ISteamUser;
extern "C" {
__declspec(dllimport) ISteamApps* SteamApps();
__declspec(dllimport) ISteamUser* SteamUser();
}

class BSSystemUtility {
public:
    virtual ~BSSystemUtility();
};

class BSSteamSystemUtility : public BSSystemUtility {
public:
    virtual bool DoGetAdditionalContentIsOwned(unsigned int aDLCIndex) const;
};

// src: PC_PDB_2019 0x141481a90
bool BSSteamSystemUtility::DoGetAdditionalContentIsOwned(unsigned int aDLCIndex) const
{
    bool owned = (aDLCIndex == 0);
    ISteamApps* apps = SteamApps();
    ISteamUser* user = SteamUser();
    if (apps != 0 && user != 0 && aDLCIndex != 0) {
        unsigned int appID = 0;
        bool available = false;
        char szname[260];
        memset(szname, 0, sizeof(szname));
        apps->BGetDLCDataByIndex(aDLCIndex, &appID, &available, szname, sizeof(szname));
        owned = apps->BIsDlcInstalled(appID);
    }
    return owned;
}
}   // namespace f4m_141481a90

// @f4 0x141481b50
namespace f4m_141481b50 {
// src: PC_PDB_2019 0x141481b50

typedef uint32_t AppId_t;

class ISteamApps
{
public:
    virtual bool BIsSubscribed() = 0;
    virtual bool BIsLowViolence() = 0;
    virtual bool BIsCybercafe() = 0;
    virtual bool BIsVACBanned() = 0;
    virtual const char* GetCurrentGameLanguage() = 0;
    virtual const char* GetAvailableGameLanguages() = 0;
    virtual bool BIsSubscribedApp(AppId_t appID) = 0;
    virtual bool BIsDlcInstalled(AppId_t appID) = 0;
    virtual uint32_t GetEarliestPurchaseUnixTime(AppId_t nAppID) = 0;
    virtual bool BIsSubscribedFromFreeWeekend() = 0;
    virtual int GetDLCCount() = 0;
    virtual bool BGetDLCDataByIndex(int iDLC, AppId_t* pAppID, bool* pbAvailable, char* pchName, int cchNameBufferSize) = 0;
};

class ISteamUser;

extern "C" __declspec(dllimport) ISteamApps* SteamApps();
extern "C" __declspec(dllimport) ISteamUser* SteamUser();

class BSSteamSystemUtility
{
public:
    virtual bool DoGetAdditionalContentIsInstalled(unsigned int aDLCIndex) const;
};

bool BSSteamSystemUtility::DoGetAdditionalContentIsInstalled(unsigned int aDLCIndex) const
{
    bool bResult = aDLCIndex == 0;
    ISteamApps* pApps = SteamApps();
    ISteamUser* pUser = SteamUser();
    if (pApps && pUser && aDLCIndex)
    {
        AppId_t appID = 0;
        bool available = false;
        char szname[260];
        memset(szname, 0, sizeof(szname));
        pApps->BGetDLCDataByIndex(aDLCIndex, &appID, &available, szname, sizeof(szname));
        bResult = pApps->BIsDlcInstalled(appID);
    }
    return bResult;
}
}   // namespace f4m_141481b50

// @f4 0x141481c10
namespace f4m_141481c10 {
// src: Steamworks SDK (ISteamApps: slot 6 BIsDlcInstalled, slot 11 BGetDLCDataByIndex)
class ISteamApps {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual bool BIsDlcInstalled(uint32_t appID);
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual bool BGetDLCDataByIndex(int32_t index, uint32_t* appID, bool* available, char* name, int32_t nameSize);
};

extern "C" __declspec(dllimport) ISteamApps* __cdecl SteamApps();   // Steamworks SDK

class BSSteamSystemUtility;

// src: RTTI (slot 15 of BSSteamSystemUtility's vtable); the function's name is not known. Says whether the DLC at the
// index is available (index 0, the base game, always is) through Steam.
bool FUN_141481c10(BSSteamSystemUtility* utility, uint32_t index)
{
    bool available = index == 0;
    ISteamApps* apps = SteamApps();
    if (apps && index) {
        uint32_t appID = 0;
        char name[0x104];
        memset(name, 0, sizeof(name));
        apps->BGetDLCDataByIndex(index, &appID, &available, name, sizeof(name));
    }
    return available;
}
}   // namespace f4m_141481c10

// @f4 0x141481cb0
namespace f4m_141481cb0 {
struct _iobuf;
extern "C" __declspec(dllimport) _iobuf* __cdecl fopen(const char* name, const char* mode);
extern "C" __declspec(dllimport) int __cdecl fclose(_iobuf* file);

int32_t FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);  // formats into the buffer
const char* FUN_14292bca0(uint32_t index);                                    // the content file's name

class BSSteamSystemUtility;

// src: RTTI (slot 16 of BSSteamSystemUtility's vtable); the function's name is not known. Says whether the content
// file for the index is present (index 0, the base game, always is) by opening Data\<name>.
bool FUN_141481cb0(BSSteamSystemUtility* utility, uint32_t index)
{
    bool result = index == 0;
    if (index != 0) {
        char path[0x104];
        FUN_1400431d0(path, sizeof(path), "Data\\%s", FUN_14292bca0(index - 1));
        _iobuf* file = fopen(path, "r");
        result = file != 0;
        if (file) {
            fclose(file);
        }
    }
    return result;
}
}   // namespace f4m_141481cb0

// @f4 0x141481d60
namespace f4m_141481d60 {
extern "C" void* DAT_142db6258;
extern "C" void* DAT_142c18638;

struct CCallback_141481d60 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk_field_1[3];
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

extern "C" CCallback_141481d60* FUN_141481d60(CCallback_141481d60* self, void* a, void* b)
{
    self->vtable = &DAT_142db6258;
    self->unk08 = 0;
    self->unk0c = 0;
    self->unk10 = a;
    self->unk18 = b;
    if (a != nullptr && b != nullptr) {
        self->unk10 = a;
        self->unk18 = b;
        reinterpret_cast<void(__fastcall*)(void*, int)>(DAT_142c18638)(self, 0x3ed);
    }
    return self;
}
}   // namespace f4m_141481d60

// @f4 0x141481db0
namespace f4m_141481db0 {
class CCallbackBase
{
public:
    CCallbackBase() : m_nCallbackFlags(0), m_iCallback(0) {}
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

    uint8_t m_nCallbackFlags;
    int m_iCallback;
};

extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallback(CCallbackBase* pCallback, int iCallback);

class BSSteamSystemUtility;
struct GameOverlayActivated_t
{
    enum { k_iCallback = 331 };
};

template <class T, class P, bool bGameServer = false>
class CCallback : public CCallbackBase
{
public:
    typedef void (T::*func_t)(P*);

    CCallback(T* pObj, func_t func) : m_pObj(pObj), m_Func(func)
    {
        if (pObj && func)
            Register(pObj, func);
    }

    void Register(T* pObj, func_t func)
    {
        m_pObj = pObj;
        m_Func = func;
        SteamAPI_RegisterCallback(this, P::k_iCallback);
    }

    virtual void Run(void* pvParam);
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall);
    virtual int GetCallbackSizeBytes();

    T* m_pObj;
    func_t m_Func;
};

class BSSteamSystemUtility {};

typedef CCallback<BSSteamSystemUtility, GameOverlayActivated_t, false> OverlayCallback_141481db0;

OverlayCallback_141481db0* FUN_141481db0(OverlayCallback_141481db0* self, BSSteamSystemUtility* pObj, void (BSSteamSystemUtility::*func)(GameOverlayActivated_t*))
{
    self->OverlayCallback_141481db0::CCallback(pObj, func);
    return self;
}
}   // namespace f4m_141481db0

// @f4 0x141481e20
namespace f4m_141481e20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1414814b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141481e20(void* apArg1, int apArg2)
{
    FUN_1414814b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141481e20

// @f4 0x141481e80
namespace f4m_141481e80 {
class BSSteamSystemUtility;

bool FUN_141481e80(const BSSteamSystemUtility*)
{
    return false;
}
}   // namespace f4m_141481e80

// @f4 0x141481e90
namespace f4m_141481e90 {
class BSSteamSystemUtility;

void FUN_141481e90(BSSteamSystemUtility*)
{
}
}   // namespace f4m_141481e90

// @f4 0x141481ea0
namespace f4m_141481ea0 {
class BSSteamSystemUtility;

void FUN_141481ea0(BSSteamSystemUtility*)
{
}
}   // namespace f4m_141481ea0

// @f4 0x141481eb0
namespace f4m_141481eb0 {
// src: reasoned layout: a one-shot flag at +0xe4
struct OnceView_141481eb0 {
    char unk000[0xe4];
    bool done;  // e4
};

// src: reasoned; marks the flag set and calls the callback with its previous value. Name unknown.
void FUN_141481eb0(OnceView_141481eb0* object, void (*callback)(bool wasDone))
{
    bool wasDone = object->done;
    object->done = true;
    callback(wasDone);
}
}   // namespace f4m_141481eb0

// @f4 0x141481ed0
namespace f4m_141481ed0 {
extern char DAT_142c4bb83;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141481ed0() const;
};

const void* BGSProcedureRangeExecState::FUN_141481ed0() const
{
    return &DAT_142c4bb83;
}
}   // namespace f4m_141481ed0

// @f4 0x141481ee0
namespace f4m_141481ee0 {
class BSSteamSystemUtility;

bool FUN_141481ee0(const BSSteamSystemUtility*)
{
    return false;
}
}   // namespace f4m_141481ee0

// @f4 0x141481ef0
namespace f4m_141481ef0 {
// src: reasoned; clears *result when both pointers are given. Name unknown.
void FUN_141481ef0(void* unused, bool* result, void* other)
{
    if (result && other) {
        *result = false;
    }
}
}   // namespace f4m_141481ef0

// @f4 0x141481f00
namespace f4m_141481f00 {
class BSSteamSystemUtility;

bool FUN_141481f00(const BSSteamSystemUtility*)
{
    return true;
}
}   // namespace f4m_141481f00

// @f4 0x141481f10
namespace f4m_141481f10 {
class BSSteamSystemUtility;

void FUN_141481f10(BSSteamSystemUtility*)
{
}
}   // namespace f4m_141481f10

// @f4 0x141481f20
namespace f4m_141481f20 {
class BSSteamSystemUtility;

void FUN_141481f20(BSSteamSystemUtility*)
{
}
}   // namespace f4m_141481f20

// @f4 0x141481f30
namespace f4m_141481f30 {
class BSSteamSystemUtility;

bool FUN_141481f30(const BSSteamSystemUtility*)
{
    return false;
}
}   // namespace f4m_141481f30

// @f4 0x141481f40
namespace f4m_141481f40 {
class BSSteamSystemUtility;

bool FUN_141481f40(const BSSteamSystemUtility*)
{
    return false;
}
}   // namespace f4m_141481f40

// @f4 0x141481f50
namespace f4m_141481f50 {
extern "C" void* DAT_142c18658;
extern "C" void* DAT_142c18638;

struct Cls_141481f50 {
    uint8_t unk00[8];
    uint8_t flags08;
    uint8_t unk09[7];
    void* callback10;
    void* userData18;
};

extern "C" void FUN_141481f50(Cls_141481f50* self, void* callback, void* userData)
{
    if (callback == nullptr) {
        return;
    }
    if (userData != nullptr) {
        if (self->flags08 & 1) {
            reinterpret_cast<void(__cdecl*)(Cls_141481f50*)>(DAT_142c18658)(self);
        }
        self->callback10 = callback;
        self->userData18 = userData;
        reinterpret_cast<void(__cdecl*)(Cls_141481f50*, int)>(DAT_142c18638)(self, 0x3ed);
    }
}
}   // namespace f4m_141481f50

// @f4 0x141481fb0
namespace f4m_141481fb0 {
// A Steam callback registration node.  src: reasoned name
struct CallbackNode {
    char pad00[0x08];
    uint8_t flags;    // +0x08
    char pad09[0x07];
    void* field10;    // +0x10
    void* field18;    // +0x18
};

// Steamworks callback API.  src: import name
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(CallbackNode* node);
extern "C" __declspec(dllimport) void SteamAPI_RegisterCallback(CallbackNode* node, int id);

// Registers the callback unless it is already registered.  src: reasoned name
void FUN_141481fb0(CallbackNode* self, void* field10, void* field18)
{
    if (field10 == NULL)
        return;

    if (field18 != NULL) {
        if ((self->flags & 1) != 0)
            SteamAPI_UnregisterCallback(self);

        self->field10 = field10;
        self->field18 = field18;

        SteamAPI_RegisterCallback(self, 0x14b);
    }
}
}   // namespace f4m_141481fb0
