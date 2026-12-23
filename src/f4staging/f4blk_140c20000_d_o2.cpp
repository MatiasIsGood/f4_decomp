// src/f4staging/f4blk_140c20000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140c2d030
namespace f4m_140c2d030 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140c2d030();
};

void ObjectStub::FUN_140c2d030()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140c2d030

// @f4 0x140c2d080
namespace f4m_140c2d080 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140c2d080();
};

void ObjectStub::FUN_140c2d080()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140c2d080

// @f4 0x140c2d0e0
namespace f4m_140c2d0e0 {
typedef std::function<void()> Callback;

// Object holding four callbacks from +0x38.
class CallbackSet {
public:
    void FUN_140c2d0e0();

    uint8_t unk00[0x38];
    Callback first;   // 38
    uint64_t unk58;
    Callback second;  // 60
    uint64_t unk80;
    Callback third;   // 88
    uint64_t unka8;
    Callback fourth;  // b0
};

// Destroys the four callbacks, last member first (the member-destruction part of the owner's destructor).
void CallbackSet::FUN_140c2d0e0()
{
    fourth.~Callback();
    third.~Callback();
    second.~Callback();
    first.~Callback();
}
}   // namespace f4m_140c2d0e0

// @f4 0x140c2d210
namespace f4m_140c2d210 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c2d210(char* arg0, uint8_t arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x18));
    if (value1 != arg1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    return arg0;
}
}   // namespace f4m_140c2d210

// @f4 0x140c2d230
namespace f4m_140c2d230 {
// src: PC_PDB_2019 0x140c2d230 (Game/Interface/PipboyMapData.cpp)

extern char DAT_1438cc980[];           // MemoryManager singleton storage (cbuffer)
extern unsigned int DAT_1438cce00;     // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

template <class CharT, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class CharT, int N, template <class, int> class Pol>
class BSStringT : public Pol<CharT, N>
{
public:
    ~BSStringT()
    {
        CharT* p = pString;
        if (p)
        {
            MemoryManager::GetSingleton().Deallocate(p, false);
            pString = 0;
        }
    }

    const CharT* c_str() const { return pString ? pString : ""; }

    bool Set(const CharT* apString, unsigned __int64 auiMaxLen) throw();

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.c_str(), 0);
        return *this;
    }

    bool operator!=(const BSStringT& arString) const
    {
        const CharT* pOther = arString.c_str();
        const CharT* pMine = c_str();
        if (pOther)
        {
            if (_stricmp(pMine, pOther) == 0)
                return false;
        }
        else if (!pString)
            return false;
        return true;
    }

    CharT* pString;            // 00
    unsigned short sLen;       // 08
    unsigned short sMaxLen;    // 0A
};

// src: RTTI (PipboyValue)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty() throw();   // slot 5: marks the value changed for the next Pipboy update

    PipboyValue* pParent;      // 08
    unsigned int uiID;         // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue& operator=(T aValue) throw();

    T Value;   // 18
};

template <>
PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol> >&
PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol> >::operator=(BSStringT<char, -1, DynamicMemoryManagementPol> aValue) throw()
{
    if (Value != aValue)
    {
        Value = aValue;
        SetDirty();
    }
    return *this;
}
}   // namespace f4m_140c2d230

// @f4 0x140c2d300
namespace f4m_140c2d300 {
// The real std::function type lets the library's own operator=(nullptr_t) supply the body.
typedef bool (*Pred)(float, float);

std::function<bool(float, float)>& FUN_140c2d300(std::function<bool(float, float)>* self)
{
	return self->operator=(nullptr);
}
}   // namespace f4m_140c2d300

// @f4 0x140c2d330
namespace f4m_140c2d330 {
// The part of the held object's virtual table this routine reaches.  src: reasoned name
struct HeldVtbl
{
    char pad000[0x20];
    void (*m_pfn20)(void* aSelf, bool aFlag);  // 0x20
};

// The held object.  src: reasoned name
struct Held
{
    HeldVtbl* m_pVtbl;  // 0x00
};

// The object holding it.  src: reasoned name
struct Self : Held
{
    char pad008[0x10];
    Held* m_p18;  // 0x18
};

// Releases the held object and clears it.
// src: reasoned name
Self* FUN_140c2d330(Self* self)
{
    if (self->m_p18 != NULL)
        self->m_p18->m_pVtbl->m_pfn20(self->m_p18, self->m_p18 != self);
    memset(&self->m_p18, 0, sizeof(self->m_p18));
    return self;
}
}   // namespace f4m_140c2d330

// @f4 0x140c2d360
namespace f4m_140c2d360 {
int64_t * FUN_140c2d360(int64_t *argument1)
{
  std::function<bool(bool, bool)> *self;

  self = (std::function<bool(bool, bool)> *)argument1;
  *self = nullptr;
  return argument1;
}
}   // namespace f4m_140c2d360

// @f4 0x140c2d4b0
namespace f4m_140c2d4b0 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

struct Impl
{
    virtual void V0();
    virtual void V1();
    virtual void DoCall(char& a2, char& a3);
};

struct Func
{
    uint8_t m_auGap00[0x18];
    Impl*   m_pImpl;   // 0x18
};

void FUN_140c2d4b0(Func* self, char a2, char a3)
{
    Impl* p = self->m_pImpl;
    if (!p)
        std::_Xbad_function_call();
    p->DoCall(a2, a3);
}
}   // namespace f4m_140c2d4b0

// @f4 0x140c2d4f0
namespace f4m_140c2d4f0 {
// The standard library's bad-call handler.  src: shared symbol map
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

// The part of the callable's virtual table this routine reaches.  src: reasoned name
struct CallableVtbl
{
    char pad000[0x10];
    void (*m_pfn10)(void* aSelf, float* a1, float* a2);  // 0x10
};

// The callable object.  src: reasoned name
struct Callable
{
    CallableVtbl* m_pVtbl;  // 0x00
};

// The object that holds the callable.  src: reasoned name
struct Self
{
    char pad000[0x18];
    Callable* m_p18;  // 0x18
};

// Invokes the held callable with the two values.
// src: reasoned name
void FUN_140c2d4f0(Self* self, float a1, float a2)
{
    Callable* callable = self->m_p18;
    if (callable == NULL)
        std::_Xbad_function_call();

    callable->m_pVtbl->m_pfn10(callable, &a1, &a2);
}
}   // namespace f4m_140c2d4f0

// @f4 0x140c2d530
namespace f4m_140c2d530 {
// A std::function-style holder keeps its inline words first and the target at 0x18.
// src: reasoned name — the layout and the bad_function_call check identify a stored callable.
struct ByteCallbackTarget {
    virtual void* Clone(void*) = 0;
    virtual void* Relocate(void*) = 0;
    virtual void Invoke(uint8_t&, uint8_t&) = 0;
};

class ByteEventCallback {
    void* inlineStorage[3];
    ByteCallbackTarget* target;

public:
    // src: reasoned name — forwards two byte values by reference to the stored target.
    void Dispatch(uint8_t first, uint8_t second) const;
};

void ByteEventCallback::Dispatch(uint8_t first, uint8_t second) const
{
    if (!target)
        std::_Xbad_function_call();
    target->Invoke(first, second);
}
}   // namespace f4m_140c2d530

// @f4 0x140c2d5e0
namespace f4m_140c2d5e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140c2d5e0(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d5e0

// @f4 0x140c2d630
namespace f4m_140c2d630 {
extern void* DAT_145a697b0;
extern const void* const DAT_142c4b900[];
void FUN_140c2c8b0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerUpdateEvent(void* object, uint32_t flags) {
    FUN_140c2c8b0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a697b0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c2d630

// @f4 0x140c2d6a0
namespace f4m_140c2d6a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class T> class PipboyPrimitiveThrottledValue;

void FUN_140c2cb60(PipboyPrimitiveThrottledValue<unsigned char>* object);  // PipboyPrimitiveThrottledValue<unsigned char>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveThrottledValue<unsigned char>'s vtable, .?AV?$PipboyPrimitiveThrottledValue@E@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveThrottledValue<unsigned char>* object, unsigned int flags)
{
    FUN_140c2cb60(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c2d6a0

// @f4 0x140c2d700
namespace f4m_140c2d700 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class T> class PipboyPrimitiveThrottledValue;

void FUN_140c2cc00(PipboyPrimitiveThrottledValue<float>* object);  // PipboyPrimitiveThrottledValue<float>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveThrottledValue<float>'s vtable, .?AV?$PipboyPrimitiveThrottledValue@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveThrottledValue<float>* object, unsigned int flags)
{
    FUN_140c2cc00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c2d700

// @f4 0x140c2d760
namespace f4m_140c2d760 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class T> class PipboyPrimitiveThrottledValue;

void FUN_140c2cca0(PipboyPrimitiveThrottledValue<bool>* object);  // PipboyPrimitiveThrottledValue<bool>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveThrottledValue<bool>'s vtable, .?AV?$PipboyPrimitiveThrottledValue@_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveThrottledValue<bool>* object, unsigned int flags)
{
    FUN_140c2cca0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c2d760

// @f4 0x140c2d7c0
namespace f4m_140c2d7c0 {
extern const void* const DAT_142d2b650[];
void FUN_140c47af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueUnsignedChar; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueUnsignedChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d2b650;
    FUN_140c47af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c2d7c0

// @f4 0x140c2d820
namespace f4m_140c2d820 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DynamicMemoryManagementPol;

template <class T0, int T1, class T2> class BSStringT;

template <class T> class PipboyPrimitiveValue;

void FUN_140c2cd50(PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>* object);  // PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>'s vtable, .?AV?$PipboyPrimitiveValue@V?$BSStringT@D$0?0VDynamicMemoryManagementPol@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>* object, unsigned int flags)
{
    FUN_140c2cd50(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c2d820

// @f4 0x140c2d880
namespace f4m_140c2d880 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b618[];
void FUN_141b427e0(void* ptr);
void FUN_140c47af0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140c2d880(void** self, uint32_t flags) {
    self[0] = DAT_142d2b618;
    FUN_141b427e0(reinterpret_cast<uint8_t*>(self) + 24);
    FUN_140c47af0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d880

// @f4 0x140c2d8f0
namespace f4m_140c2d8f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b8d8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140c2d8f0(void** self, uint32_t flags) {
    *self = DAT_142d2b8d8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d8f0

// @f4 0x140c2d940
namespace f4m_140c2d940 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b918[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140c2d940(void** self, uint32_t flags) {
    *self = DAT_142d2b918;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d940

// @f4 0x140c2d990
namespace f4m_140c2d990 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b918[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140c2d990(void** self, uint32_t flags) {
    *self = DAT_142d2b918;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d990

// @f4 0x140c2d9e0
namespace f4m_140c2d9e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b8d8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140c2d9e0(void** self, uint32_t flags) {
    *self = DAT_142d2b8d8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d9e0

// @f4 0x140c2da30
namespace f4m_140c2da30 {
extern const unsigned char DAT_142d2b8d8[];
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(char* bInitialized, unsigned int* uiinitFence);
void FUN_141b0f2e0(unsigned char* buffer, void* pObject, bool freeMemory);

void* __fastcall FUN_140c2da30(void* arg_1, int a2)
{
    void** thisPtr = (void**)arg_1;
    *thisPtr = (void*)DAT_142d2b8d8;
    if (a2 & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, arg_1, false);
    }
    return arg_1;
}
}   // namespace f4m_140c2da30

// @f4 0x140c2da80
namespace f4m_140c2da80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b8d8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140c2da80(void** self, uint32_t flags) {
    *self = DAT_142d2b8d8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2da80

// @f4 0x140c2dad0
namespace f4m_140c2dad0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b8d8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140c2dad0(void** self, uint32_t flags) {
    *self = DAT_142d2b8d8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2dad0

// @f4 0x140c2db20
namespace f4m_140c2db20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyMapData;

void FUN_140c08860(PipboyMapData* object);  // PipboyMapData's destructor

// src: RTTI (slot 0 of PipboyMapData's vtable, .?AVPipboyMapData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyMapData* object, unsigned int flags)
{
    FUN_140c08860(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c2db20

// @f4 0x140c2db80
namespace f4m_140c2db80 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140c2db80(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c2db80

// @f4 0x140c2dbe0
namespace f4m_140c2dbe0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140c2dbe0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c2dbe0

// @f4 0x140c2dc40
namespace f4m_140c2dc40 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_140c2dc40(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140c2dc40

// @f4 0x140c2dcb0
namespace f4m_140c2dcb0 {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSActorCellEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSActorCellEvent*));
}
}   // namespace f4m_140c2dcb0

// @f4 0x140c2dcf0
namespace f4m_140c2dcf0 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerUpdateEvent*));
}
}   // namespace f4m_140c2dcf0

// @f4 0x140c2dd30
namespace f4m_140c2dd30 {
struct PipboyObject;  // PipboyObject

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>
struct PipboyObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PipboyObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PipboyObject*));
}
}   // namespace f4m_140c2dd30

// @f4 0x140c2dd70
namespace f4m_140c2dd70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c2dd70(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c2dd70

// @f4 0x140c2ddc0
namespace f4m_140c2ddc0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c2ddc0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c2ddc0

// @f4 0x140c2de10
namespace f4m_140c2de10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c2de10(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c2de10

// @f4 0x140c2df10
namespace f4m_140c2df10 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c2df10
