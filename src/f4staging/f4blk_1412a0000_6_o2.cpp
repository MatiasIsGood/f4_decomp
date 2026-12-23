// src/f4staging/f4blk_1412a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <functional>

// @f4 0x1412a61b0
namespace f4m_1412a61b0 {
extern "C" void __fastcall FUN_1420b9c30(void* p, void* dst, uint64_t f10);

struct _1412a61b0_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a61b0_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a61b0_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a61b0_Obj(const _1412a61b0_Obj& o);
};

_1412a61b0_Obj::_1412a61b0_Obj(const _1412a61b0_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        FUN_1420b9c30(p, this, a3);
    }
}
}   // namespace f4m_1412a61b0

// @f4 0x1412a6200
namespace f4m_1412a6200 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_1412a6bc0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the MainMenu creator with the UI, creating the UI on first use.  src: STRING "MainMenu"
Registration* FUN_1412a6200(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "MainMenu", FUN_1412a6bc0, argument);
    return registration;
}
}   // namespace f4m_1412a6200

// @f4 0x1412a6280
namespace f4m_1412a6280 {
extern "C" void __fastcall FUN_1420b9c30(void* p, void* dst, uint64_t f10);

struct _1412a6280_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a6280_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a6280_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a6280_Obj(const _1412a6280_Obj& o);
};

_1412a6280_Obj::_1412a6280_Obj(const _1412a6280_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        FUN_1420b9c30(p, this, a3);
    }
}
}   // namespace f4m_1412a6280

// @f4 0x1412a62d0
namespace f4m_1412a62d0 {
extern "C" void __fastcall FUN_1420b9c30(void* p, void* dst, uint64_t f10);

struct _1412a62d0_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a62d0_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a62d0_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a62d0_Obj(const _1412a62d0_Obj& o);
};

_1412a62d0_Obj::_1412a62d0_Obj(const _1412a62d0_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        FUN_1420b9c30(p, this, a3);
    }
}
}   // namespace f4m_1412a62d0

// @f4 0x1412a6390
namespace f4m_1412a6390 {
extern "C" uint8_t DAT_142d8b718;
extern "C" void FUN_1420b9c30(void* boundObject, void* closure, void* extra);

struct Closure_1412a6390
{
    void* boundObject;                  
    uint32_t flags;                     
    uint32_t unk0c;                     
    void* unk10;                        
    void* unk18;                        
};

struct Source_1412a6390
{
    void* boundObject;                  
    uint32_t flags;                     
    uint32_t unk0c;                     
    void* unk10;                        
    void* unk18;                        
};

struct FunctionObject_1412a6390
{
    void* vtable;                        
    Closure_1412a6390 closure;           
};

FunctionObject_1412a6390* FUN_1412a6390(FunctionObject_1412a6390* function, Source_1412a6390* source)
{
    Closure_1412a6390* closure = &function->closure;
    function->vtable = &DAT_142d8b718;
    closure->boundObject = 0;
    closure->flags = source->flags;
    (&closure->unk10)[0] = source->unk10;
    closure->unk18 = source->unk18;

    bool enabled = (source->flags >> 6) & 1;
    if (enabled)
    {
        void* obj = source->boundObject;
        closure->boundObject = obj;
        FUN_1420b9c30(obj, closure, closure->unk10);
    }

    return function;
}
}   // namespace f4m_1412a6390

// @f4 0x1412a6570
namespace f4m_1412a6570 {
extern "C" void FUN_1420b9c80(void* ptr, void* self, void* arg);

struct FUN_140b09010_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void FUN_1412a6570(FUN_140b09010_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        FUN_1420b9c80(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace f4m_1412a6570

// @f4 0x1412a65b0
namespace f4m_1412a65b0 {
extern "C" void FUN_1420b9c80(void* ptr, void* self, void* arg);

struct FUN_140b09010_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void FUN_1412a65b0(FUN_140b09010_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        FUN_1420b9c80(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace f4m_1412a65b0

// @f4 0x1412a65f0
namespace f4m_1412a65f0 {
extern "C" void FUN_1420b9c80(void* ptr, void* self, void* arg);

struct FUN_140b09010_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void FUN_1412a65f0(FUN_140b09010_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        FUN_1420b9c80(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace f4m_1412a65f0

// @f4 0x1412a6640
namespace f4m_1412a6640 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1412a6640(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1412a6640

// @f4 0x1412a6710
namespace f4m_1412a6710 {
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
    void FUN_1412a6710();
};

void ObjectStub::FUN_1412a6710()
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
}   // namespace f4m_1412a6710

// @f4 0x1412a6800
namespace f4m_1412a6800 {
struct FUN_1412a6800_Settings
{
    uint8_t unk00[0x25];
    bool    a; // 0x25
    bool    b; // 0x26
};

extern FUN_1412a6800_Settings* DAT_145aa4278;
struct FUN_1412a6800_Part;
void FUN_1412a1f20(FUN_1412a6800_Part* part, void* arg);

// Reasoned: unless skipped, refreshes the part (0x10) and turns both settings on.
struct FUN_1412a6800_Object
{
    void FUN_1412a6800(bool skip);

    uint8_t             unk00[0x10];
    FUN_1412a6800_Part* part; // 0x10
};

void FUN_1412a6800_Object::FUN_1412a6800(bool skip)
{
    if (!skip)
    {
        FUN_1412a1f20(part, NULL);
        FUN_1412a6800_Settings* settings = DAT_145aa4278;
        settings->a = true;
        settings->b = true;
    }
}
}   // namespace f4m_1412a6800

// @f4 0x1412a6830
namespace f4m_1412a6830 {
// Does nothing (an empty override or callback).
void FUN_1412a6830()
{
}
}   // namespace f4m_1412a6830

// @f4 0x1412a6840
namespace f4m_1412a6840 {
// Does nothing (an empty override or callback).
void FUN_1412a6840()
{
}
}   // namespace f4m_1412a6840

// @f4 0x1412a6860
namespace f4m_1412a6860 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d8b618[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1412a6860 {
    const void* const* vftable;

    EventSink1412a6860* FUN_1412a6860(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1412a6860* EventSink1412a6860::FUN_1412a6860(uint32_t flags)
{
    vftable = DAT_142d8b618;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412a6860

// @f4 0x1412a68b0
namespace f4m_1412a68b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8b618[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1412a68b0(void** self, uint32_t flags) {
    *self = DAT_142d8b618;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412a68b0

// @f4 0x1412a6900
namespace f4m_1412a6900 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142d8b718[];
extern const void* const DAT_142d1ff08[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct SavedMenuValueCallback
{
    const void* const* callableVtable;
    Scaleform::GFx::Value capturedValue;

    void* Destroy(unsigned int flags);
};

// src: PC_PDB_2019 0x1412a6900 (scalar deleting destructor of a MainMenu lambda wrapper)
void* SavedMenuValueCallback::Destroy(unsigned int flags)
{
    callableVtable = DAT_142d8b718;
    capturedValue.Reset();
    callableVtable = DAT_142d1ff08;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_1412a6900

// @f4 0x1412a69a0
namespace f4m_1412a69a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d1ff08[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct PlatformResultCallback
{
    const void* dispatch;
};

PlatformResultCallback* FUN_1412a69a0(PlatformResultCallback* callback, uint32_t flags)
{
    callback->dispatch = DAT_142d1ff08;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, callback, false);
    }
    return callback;
}
}   // namespace f4m_1412a69a0

// @f4 0x1412a69f0
namespace f4m_1412a69f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9c048[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1412a69f0(void** self, uint32_t flags) {
    *self = DAT_142c9c048;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412a69f0

// @f4 0x1412a6a40
namespace f4m_1412a6a40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ffc8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1412a6a40(void** self, uint32_t flags) {
    *self = DAT_142d1ffc8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412a6a40

// @f4 0x1412a6a90
namespace f4m_1412a6a90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* FUN_1412a6a90(unsigned int flags);
};

void* IMessageBoxCallback::FUN_1412a6a90(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412a6a90

// @f4 0x1412a6ae0
namespace f4m_1412a6ae0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* FUN_1412a6ae0(unsigned int flags);
};

void* IMessageBoxCallback::FUN_1412a6ae0(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412a6ae0

// @f4 0x1412a6b30
namespace f4m_1412a6b30 {
extern "C" void FUN_1412a05c0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1412a6b30(unsigned int flag);
};

void *ObjectStub::FUN_1412a6b30(unsigned int flag)
{
    FUN_1412a05c0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1412a6b30

// @f4 0x1412a6b70
namespace f4m_1412a6b70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* FUN_1412a6b70(unsigned int flags);
};

void* IMessageBoxCallback::FUN_1412a6b70(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412a6b70

// @f4 0x1412a6c80
namespace f4m_1412a6c80 {
void FUN_1412a6790(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412a6c80(char* arg0, char* arg1)
{
    FUN_1412a6790((arg0 + 0xC0));
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value2 != 0) {
        char* value3 = *reinterpret_cast<char**>(value2);
        bool value4 = value2 != arg1;
        (*reinterpret_cast<void (***)(char*, bool)>(value2))[4](value2, value4);
        *reinterpret_cast<char**>((arg1 + 0x18)) = 0;
    }
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value7 != 0) {
        char* value8 = *reinterpret_cast<char**>(value7);
        bool value9 = value7 != arg1;
        (*reinterpret_cast<void (***)(char*, bool)>(value7))[4](value7, value9);
        *reinterpret_cast<char**>((arg1 + 0x18)) = 0;
    }
}
}   // namespace f4m_1412a6c80

// @f4 0x1412a6ce0
namespace f4m_1412a6ce0 {
extern const char DAT_142c4bb83[];
extern char* DAT_145adc0f8;
extern uint16_t DAT_145adbf98;
extern bool DAT_145adbf96;

struct MusicPath {
    char buffer[0x104];
    char* path;
};

struct SoundKey {
    uint64_t unk00;
    uint64_t unk08;
};

struct AudioManager;
struct MusicCache;
extern MusicCache DAT_143808b48;

char* FUN_141b7cd40(char* buffer, uint32_t size, const char* base, const char* folder);
void FUN_141b6f0e0(SoundKey* key, const char* path);
AudioManager* FUN_141ac9a70();
void FUN_141aca3d0(AudioManager* manager, MusicCache* cache, SoundKey* key, uint32_t type, uint8_t flags, const char* base);
void FUN_141ac85b0(MusicCache* cache, uint16_t volume);
void FUN_141ac8040(MusicCache* cache);

// Points the music cache at the data folder's music directory.
void FUN_1412a6ce0() {
    MusicPath music;
    music.path = FUN_141b7cd40(music.buffer, sizeof(music.buffer), DAT_145adc0f8 ? DAT_145adc0f8 : DAT_142c4bb83, "music\\");
    SoundKey key;
    FUN_141b6f0e0(&key, music.path);
    FUN_141aca3d0(FUN_141ac9a70(), &DAT_143808b48, &key, 0x30, 0x80, DAT_145adc0f8 ? DAT_145adc0f8 : DAT_142c4bb83);
    FUN_141ac85b0(&DAT_143808b48, DAT_145adbf98);
    FUN_141ac8040(&DAT_143808b48);
    DAT_145adbf96 = false;
}
}   // namespace f4m_1412a6ce0

// @f4 0x1412a6da0
namespace f4m_1412a6da0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d8b658;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1412a6da0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d8b658;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1412a6da0

// @f4 0x1412a6e10
namespace f4m_1412a6e10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The lambda wrapper's vtable.  src: RTTI (??_7?$_Func_impl@U?$_Callable_obj@V<lambda_...)
extern "C" unsigned char DAT_142d8b718[];

// Memory-manager state and the "manager ready" notifier.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);

// Takes a second reference to a captured handle.  src: reasoned name
extern "C" void FUN_1420b9c30(void* src, void** dst, void* type);

// The capture's flag word; bit 6 marks a reference the copy has to own.
// src: reasoned name
typedef union
{
    uint32_t raw;
    struct
    {
        uint32_t low : 6;
        uint32_t owned : 1;
        uint32_t high : 25;
    } f;
} CaptureFlags;

// The two-pointer tail of the capture.  src: reasoned name
typedef struct
{
    void* value;   // 0x00
    void* extra;   // 0x08
} CaptureTail;

// The captured state of the lambda: a handle, its flags and the tail.
// src: reasoned name
struct Capture
{
    void* handle;        // 0x00
    CaptureFlags flags;  // 0x08
    CaptureTail tail;    // 0x10

    Capture() : handle(0), flags(), tail() {}

    // Copies the capture; an owned handle is re-referenced through the helper.
    // src: reasoned name
    __forceinline Capture(const Capture& other)
        : handle(0), flags(other.flags), tail(other.tail)
    {
        bool owned = other.flags.f.owned != 0;
        if (owned)
            FUN_1420b9c30(handle = other.handle, &handle, tail.value);
    }
};

// The callable the table stores: a vtable and the captured state.
// src: reasoned name
struct FuncImpl
{
    void* vtbl;      // 0x00
    Capture cap;     // 0x08

    __forceinline FuncImpl(const FuncImpl& other) : vtbl(DAT_142d8b718), cap(other.cap) {}
};

// Allocates (if needed) and copy-constructs one callable wrapper.
// src: reasoned name
FuncImpl* CopyFunc_1412a6e10(FuncImpl* src, FuncImpl* where)
{
    if (!where)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        where = (FuncImpl*)((MemoryManager*)DAT_1438cc980)->Allocate(0x30, 0, false);
        if (!where)
            std::_Xbad_alloc();
    }
    ::new ((void*)where) FuncImpl(*src);
    return where;
}
}   // namespace f4m_1412a6e10

// @f4 0x1412a6ec0
namespace f4m_1412a6ec0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
};
extern void* DAT_142d8b6d8[];

Object* FUN_1412a6ec0(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d8b6d8;
	pObject->u8 = apThis->u8;
	return pObject;
}
}   // namespace f4m_1412a6ec0

// @f4 0x1412a6f30
namespace f4m_1412a6f30 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d8b758[];

Object* FUN_1412a6f30(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d8b758;
	return pObject;
}
}   // namespace f4m_1412a6f30

// @f4 0x1412a6f90
namespace f4m_1412a6f90 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d8b698[];

Object* FUN_1412a6f90(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d8b698;
	return pObject;
}
}   // namespace f4m_1412a6f90

// @f4 0x1412a6ff0
namespace f4m_1412a6ff0 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct BNetServerStatusCallbackFuncImpl
{
    virtual BNetServerStatusCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetServerStatusCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* info) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetServerStatusCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetServerStatusCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412a6ff0
