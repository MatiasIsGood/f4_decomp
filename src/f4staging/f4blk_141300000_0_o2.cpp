// src/f4staging/f4blk_141300000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141300020
namespace f4m_141300020 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t FUN_1413033c0;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_1412f9d00(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_141300020(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1412f9d00(previous->payload, &FUN_1413033c0, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_141300020

// @f4 0x1413000a0
namespace f4m_1413000a0 {
// FUN_1413000a0: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to FUN_1413033c0 and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

typedef void (*EntryCallback)(void* key, void* value);

void FUN_1413033c0(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void FUN_1412f9d00(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.FUN_1412f9d00(FUN_1413033c0, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& FUN_1413000a0(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::FUN_1413000a0(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_1413000a0

// @f4 0x141300120
namespace f4m_141300120 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t FUN_1413033a0;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_1412f9a60(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_141300120(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1412f9a60(previous->payload, &FUN_1413033a0, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_141300120

// @f4 0x1413001a0
namespace f4m_1413001a0 {
// FUN_1413001a0: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to FUN_1413033a0 and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

typedef void (*EntryCallback)(void* key, void* value);

void FUN_1413033a0(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void FUN_1412f9a60(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.FUN_1412f9a60(FUN_1413033a0, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& FUN_1413001a0(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::FUN_1413001a0(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_1413001a0

// @f4 0x141300780
namespace f4m_141300780 {
extern "C" const char* DAT_1458e29a8;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSFixedString {
    const char* pData;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual const BSFixedString& GetAliasType() const;
};

class BGSRefAlias : public BGSBaseAlias {};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual uint64_t GetInvalidHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

namespace GameScript {
    namespace Internal { class HitRegistrationList; }
    struct RegistrationMap;
    struct RegistrationCallback;
}

extern "C" void FUN_1412f8b50(GameScript::RegistrationMap& arMap, const uint64_t& arHandle, const GameScript::RegistrationCallback& arCallback);

namespace GameScript {
    template <typename T>
    class DispatchAndClean {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
        IObjectHandlePolicy* pHandlePolicy;
        RegistrationMap* pMap;
        uint8_t kCallback[0x28];
    };

    // src: PC_PDB_2019 0x141300780
    template <>
    BSContainer::ForEachResult DispatchAndClean<Internal::HitRegistrationList>::operator()(const BGSRefAlias& arRefAlias) {
        pHandlePolicy->GetInvalidHandle();
        uint64_t uiHandle;
        if (&arRefAlias && arRefAlias.GetAliasType().pData == DAT_1458e29a8)
            uiHandle = pHandlePolicy->GetHandleForObject(0xA5, &arRefAlias);
        else
            uiHandle = pHandlePolicy->GetHandleForObject(0xA1, &arRefAlias);
        FUN_1412f8b50(*pMap, uiHandle, *reinterpret_cast<const RegistrationCallback*>(kCallback));
        return BSContainer::kContinue;
    }
}
}   // namespace f4m_141300780

// @f4 0x141300800
namespace f4m_141300800 {
extern "C" const char* DAT_1458e29a8;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSFixedString {
    const char* pData;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual const BSFixedString& GetAliasType() const;
};

class BGSRefAlias : public BGSBaseAlias {};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual uint64_t GetInvalidHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

namespace GameScript {
    namespace Internal { class MagicEffectApplyRegistrationList; }
    struct RegistrationMap;
    struct RegistrationCallback;
}

extern "C" void FUN_1412f9060(GameScript::RegistrationMap& arMap, const uint64_t& arHandle, const GameScript::RegistrationCallback& arCallback);

namespace GameScript {
    template <typename T>
    class DispatchAndClean {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
        IObjectHandlePolicy* pHandlePolicy;
        RegistrationMap* pMap;
        uint8_t kCallback[0x28];
    };

    // src: PC_PDB_2019 0x141300800
    template <>
    BSContainer::ForEachResult DispatchAndClean<Internal::MagicEffectApplyRegistrationList>::operator()(const BGSRefAlias& arRefAlias) {
        pHandlePolicy->GetInvalidHandle();
        uint64_t uiHandle;
        if (&arRefAlias && arRefAlias.GetAliasType().pData == DAT_1458e29a8)
            uiHandle = pHandlePolicy->GetHandleForObject(0xA5, &arRefAlias);
        else
            uiHandle = pHandlePolicy->GetHandleForObject(0xA1, &arRefAlias);
        FUN_1412f9060(*pMap, uiHandle, *reinterpret_cast<const RegistrationCallback*>(kCallback));
        return BSContainer::kContinue;
    }
}
}   // namespace f4m_141300800

// @f4 0x141300880
namespace f4m_141300880 {
extern "C" const char* DAT_1458e29a8;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSFixedString {
    const char* pData;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual const BSFixedString& GetAliasType() const;
};

class BGSRefAlias : public BGSBaseAlias {};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual uint64_t GetInvalidHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

namespace GameScript {
    namespace Internal { class RadiationDamageRegistrationList; }
    struct RegistrationMap;
    struct RegistrationCallback;
}

extern "C" void FUN_1412f94e0(GameScript::RegistrationMap& arMap, const uint64_t& arHandle, const GameScript::RegistrationCallback& arCallback);

namespace GameScript {
    template <typename T>
    class DispatchAndClean {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
        IObjectHandlePolicy* pHandlePolicy;
        RegistrationMap* pMap;
        uint8_t kCallback[0x28];
    };

    // src: PC_PDB_2019 0x141300880
    template <>
    BSContainer::ForEachResult DispatchAndClean<Internal::RadiationDamageRegistrationList>::operator()(const BGSRefAlias& arRefAlias) {
        pHandlePolicy->GetInvalidHandle();
        uint64_t uiHandle;
        if (&arRefAlias && arRefAlias.GetAliasType().pData == DAT_1458e29a8)
            uiHandle = pHandlePolicy->GetHandleForObject(0xA5, &arRefAlias);
        else
            uiHandle = pHandlePolicy->GetHandleForObject(0xA1, &arRefAlias);
        FUN_1412f94e0(*pMap, uiHandle, *reinterpret_cast<const RegistrationCallback*>(kCallback));
        return BSContainer::kContinue;
    }
}
}   // namespace f4m_141300880

// @f4 0x141300930
namespace f4m_141300930 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141300930(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_141300930

// @f4 0x141300950
namespace f4m_141300950 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141300950(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_141300950

// @f4 0x141300970
namespace f4m_141300970 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141300970(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_141300970

// @f4 0x141300a00
namespace f4m_141300a00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BGSRadiationDamageEvent;

// src: RTTI (BSTEventSink<BGSRadiationDamageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_141300a00(unsigned int flags);
};

template <>
void* BSTEventSink<BGSRadiationDamageEvent>::FUN_141300a00(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141300a00

// @f4 0x141300a50
namespace f4m_141300a50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESMagicEffectApplyEvent;

// src: RTTI (BSTEventSink<TESMagicEffectApplyEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_141300a50(unsigned int flags);
};

template <>
void* BSTEventSink<TESMagicEffectApplyEvent>::FUN_141300a50(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141300a50

// @f4 0x141300aa0
namespace f4m_141300aa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1426ebfa0(void*);
int FUN_1426ed210(void*, int);

Object* FUN_141300aa0(Object* apArg1, int apArg2)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    if (value != 0)
    {
        int result = FUN_1426ed210(value, apArg2);
        if (result == 0)
        {
            FUN_1426ebfa0(value);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
    }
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
}   // namespace f4m_141300aa0

// @f4 0x141300b50
namespace f4m_141300b50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1412feeb0(void*, int);

void* FUN_141300b50(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_1412feeb0(apArg1, apArg2);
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
}   // namespace f4m_141300b50

// @f4 0x141300bb0
namespace f4m_141300bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1412fef30(void*, int);

void* FUN_141300bb0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_1412fef30(apArg1, apArg2);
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
}   // namespace f4m_141300bb0

// @f4 0x141300c10
namespace f4m_141300c10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412ff160(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141300c10(void* apArg1, int apArg2)
{
    FUN_1412ff160(apArg1, apArg2);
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
}   // namespace f4m_141300c10

// @f4 0x141300c70
namespace f4m_141300c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412ff1d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141300c70(void* apArg1, int apArg2)
{
    FUN_1412ff1d0(apArg1, apArg2);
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
}   // namespace f4m_141300c70

// @f4 0x141300cd0
namespace f4m_141300cd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412ff240(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141300cd0(void* apArg1, int apArg2)
{
    FUN_1412ff240(apArg1, apArg2);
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
}   // namespace f4m_141300cd0

// @f4 0x141300d30
namespace f4m_141300d30 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141300d30 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141300d30* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141300d30* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141300d30* CachedErrorMessageImpl141300d30::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141300d30

// @f4 0x141300da0
namespace f4m_141300da0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141300da0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141300da0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141300da0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141300da0* CachedErrorMessageImpl141300da0::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141300da0

// @f4 0x141300e10
namespace f4m_141300e10 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141300e10 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141300e10* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141300e10* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141300e10* CachedErrorMessageImpl141300e10::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141300e10

// @f4 0x141300e80
namespace f4m_141300e80 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141300e80 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141300e80* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141300e80* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141300e80* CachedErrorMessageImpl141300e80::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141300e80

// @f4 0x141300ef0
namespace f4m_141300ef0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141300ef0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141300ef0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141300ef0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141300ef0* CachedErrorMessageImpl141300ef0::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141300ef0

// @f4 0x141300f60
namespace f4m_141300f60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412ff790(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141300f60(void* apArg1, int apArg2)
{
    FUN_1412ff790(apArg1, apArg2);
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
}   // namespace f4m_141300f60

// @f4 0x141300fc0
namespace f4m_141300fc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412ff800(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141300fc0(void* apArg1, int apArg2)
{
    FUN_1412ff800(apArg1, apArg2);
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
}   // namespace f4m_141300fc0
