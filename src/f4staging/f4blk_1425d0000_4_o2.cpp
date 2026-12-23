// src/f4staging/f4blk_1425d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <functional>

// @f4 0x1425d4000
namespace f4m_1425d4000 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14303b8b8[];
}

void FUN_1425d4000(void* self)
{
    *(void**)self = DAT_14303b8b8;
}
}   // namespace f4m_1425d4000

// @f4 0x1425d4010
namespace f4m_1425d4010 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14303b8b8[];
}

void FUN_1425d4010(void* self)
{
    *(void**)self = DAT_14303b8b8;
}
}   // namespace f4m_1425d4010

// @f4 0x1425d4020
namespace f4m_1425d4020 {
extern "C" void* DAT_143048cf8;
extern "C" void* DAT_1430488b8;

struct Cls_1425d4020 {
    void* vtable;
    uint8_t unk08[0x18];
    void* unk20;
};

extern "C" void FUN_1425d4020(Cls_1425d4020* self)
{
    void** rbx = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &DAT_143048cf8;
    void* rcx = rbx[3];
    if (rcx != nullptr) {
        void** rax = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(__fastcall*)(void*, bool)>(rax[4])(rcx, dl);
        rbx[3] = nullptr;
    }
    rcx = rbx[3];
    if (rcx != nullptr) {
        void** rax = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(__fastcall*)(void*, bool)>(rax[4])(rcx, dl);
        rbx[3] = nullptr;
    }
    self->vtable = &DAT_1430488b8;
}
}   // namespace f4m_1425d4020

// @f4 0x1425d4170
namespace f4m_1425d4170 {
extern "C" void* DAT_143048cb8;
extern "C" void* DAT_1430488f8;

struct Cls_1425d4170 {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
};

extern "C" void FUN_1425d4170(Cls_1425d4170* self)
{
    void* rbx = reinterpret_cast<uint8_t*>(self) + 0x10;
    self->vtable = &DAT_143048cb8;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(rcx, dl);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18) = nullptr;
    }
    rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(rcx, dl);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18) = nullptr;
    }
    self->vtable = &DAT_1430488f8;
}
}   // namespace f4m_1425d4170

// @f4 0x1425d41f0
namespace f4m_1425d41f0 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_1425d41f0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_1425d41f0& FUN_1425d41f0(const char* a_string);
	void FUN_1425bfc00(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (FUN_1425bfc00); returns
// *this.
ByteBuffer_1425d41f0& ByteBuffer_1425d41f0::FUN_1425d41f0(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	FUN_1425bfc00(a_string);
	return *this;
}
}   // namespace f4m_1425d41f0

// @f4 0x1425d4240
namespace f4m_1425d4240 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_1425d4240
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_1425d4240& FUN_1425d4240(const char* a_string);
	void FUN_1425bfc00(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (FUN_1425bfc00); returns
// *this.
ByteBuffer_1425d4240& ByteBuffer_1425d4240::FUN_1425d4240(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	FUN_1425bfc00(a_string);
	return *this;
}
}   // namespace f4m_1425d4240

// @f4 0x1425d4290
namespace f4m_1425d4290 {
struct CallbackOwnedPointer1425d4290 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425d4290* MoveCallbackOwnedPointer_1425d4290(CallbackOwnedPointer1425d4290* destination, CallbackOwnedPointer1425d4290* source)
{
    const CallbackOwnedPointer1425d4290::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425d4290::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425d4290::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425d4290

// @f4 0x1425d4300
namespace f4m_1425d4300 {
struct Resource;
typedef void (*ResourceRelease)(Resource*);

struct OwnedResource
{
    Resource* resource;
    ResourceRelease release;

    OwnedResource& FUN_1425d4300(OwnedResource&& replacement);
};

OwnedResource& OwnedResource::FUN_1425d4300(OwnedResource&& replacement)
{
    ResourceRelease incomingRelease = replacement.release;
    ResourceRelease oldRelease = release;
    release = incomingRelease;
    replacement.release = oldRelease;

    Resource* incomingResource = replacement.resource;
    Resource* previous = resource;
    resource = incomingResource;
    ResourceRelease releasePrevious = replacement.release;
    replacement.resource = previous;
    if (releasePrevious)
        releasePrevious(previous);
    replacement.resource = 0;
    return *this;
}
}   // namespace f4m_1425d4300

// @f4 0x1425d4370
namespace f4m_1425d4370 {
struct CallbackOwnedPointer1425d4370 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425d4370* MoveCallbackOwnedPointer_1425d4370(CallbackOwnedPointer1425d4370* destination, CallbackOwnedPointer1425d4370* source)
{
    const CallbackOwnedPointer1425d4370::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425d4370::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425d4370::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425d4370

// @f4 0x1425d4470
namespace f4m_1425d4470 {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call(); }

struct FuncImpl_1425d4470 {
    virtual void dummy0();
    virtual void dummy1();
    virtual void Invoke(uint32_t* a, void** b);
};

struct Holder_1425d4470 {
    char pad[0x18];
    FuncImpl_1425d4470* impl;
};

void FUN_1425d4470(Holder_1425d4470* self, uint32_t a, void* b) {
    if (!self->impl)
        std::_Xbad_function_call();
    self->impl->Invoke(&a, &b);
}
}   // namespace f4m_1425d4470

// @f4 0x1425d44b0
namespace f4m_1425d44b0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void FUN_1425d44b0(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_1425d44b0

// @f4 0x1425d44f0
namespace f4m_1425d44f0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void FUN_1425d44f0(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_1425d44f0

// @f4 0x1425d4530
namespace f4m_1425d4530 {
// The callable behind a std::function: slot 2 invokes it with each argument by reference.
struct Callable_1425d4530
{
    virtual void unk00();
    virtual void unk01();
    virtual void Invoke(uint32_t& a, void*& b, uint32_t& c); // slot 2
};

struct Function_1425d4530
{
    void FUN_1425d4530(uint32_t a, void* b, uint32_t c);

    uint8_t             unk00[0x18];
    Callable_1425d4530* impl; // 0x18
};

// std::function call operator: throws bad_function_call when empty.
void Function_1425d4530::FUN_1425d4530(uint32_t a, void* b, uint32_t c)
{
    if (!impl)
    {
        std::_Xbad_function_call();
    }
    impl->Invoke(a, b, c);
}
}   // namespace f4m_1425d4530

// @f4 0x1425d4570
namespace f4m_1425d4570 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ManagedObject;
void FUN_1425d34f0(ManagedObject* function);

struct ManagedObject
{
    ManagedObject* FUN_1425d4570(uint32_t deletionFlags);
};

ManagedObject* ManagedObject::FUN_1425d4570(uint32_t deletionFlags)
{
    FUN_1425d34f0(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1425d4570

// @f4 0x1425d45d0
namespace f4m_1425d45d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425d3570(void*, int);

void* FUN_1425d45d0(void* apArg1, int apArg2)
{
    FUN_1425d3570(apArg1, apArg2);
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
}   // namespace f4m_1425d45d0

// @f4 0x1425d4630
namespace f4m_1425d4630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425d35f0(void*, int);

void* FUN_1425d4630(void* apArg1, int apArg2)
{
    FUN_1425d35f0(apArg1, apArg2);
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
}   // namespace f4m_1425d4630

// @f4 0x1425d4690
namespace f4m_1425d4690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425d3670(void*, int);

void* FUN_1425d4690(void* apArg1, int apArg2)
{
    FUN_1425d3670(apArg1, apArg2);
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
}   // namespace f4m_1425d4690

// @f4 0x1425d46f0
namespace f4m_1425d46f0 {
// src: PC_PDB_2019 0x1425d46f0

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);
extern "C" void FUN_141b0f2e0(void* cbuffer, void* ptr, bool flag);

// src: modding community (bnet callback layout)
struct Callback {
    void* vtable;
    uint8_t pad[0x10];
    void* result;
    void* destructor;
};

extern "C" uint8_t DAT_1430484f0[];
extern "C" uint8_t DAT_143038348[];

Callback* Destroy(Callback* self, uint32_t doDelete) try {
        self->vtable = DAT_1430484f0;
        void (*dtor)(void*) = (void (*)(void*))self->destructor;
        if (dtor) dtor(self->result);
        self->result = 0;
        self->vtable = DAT_143038348;
        if (doDelete & 1) {
            if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, self, false);
        }
    return self;
} catch (...) { self->result = 0; throw; }
}   // namespace f4m_1425d46f0

// @f4 0x1425d4780
namespace f4m_1425d4780 {
// src: PC_PDB_2019 0x1425d4780

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);
extern "C" void FUN_141b0f2e0(void* cbuffer, void* ptr, bool flag);

// src: modding community (bnet callback layout)
struct Callback {
    void* vtable;
    uint8_t pad[0x10];
    void* result;
    void* destructor;
};

extern "C" uint8_t DAT_143048758[];
extern "C" uint8_t DAT_143038348[];

Callback* FUN_1425d4780(Callback* self, uint32_t doDelete) try {
        self->vtable = DAT_143048758;
        void (*dtor)(void*) = (void (*)(void*))self->destructor;
        if (dtor) dtor(self->result);
        self->result = 0;
        self->vtable = DAT_143038348;
        if (doDelete & 1) {
            if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, self, false);
        }
    return self;
} catch (...) { self->result = 0; throw; }
}   // namespace f4m_1425d4780

// @f4 0x1425d4810
namespace f4m_1425d4810 {
// src: PC_PDB_2019 0x1425d4810

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);
extern "C" void FUN_141b0f2e0(void* cbuffer, void* ptr, bool flag);

// src: modding community (bnet callback layout)
struct Callback {
    void* vtable;
    uint8_t pad[0x10];
    void* result;
    void* destructor;
};

extern "C" uint8_t DAT_143048460[];
extern "C" uint8_t DAT_143038348[];

Callback* FUN_1425d4810(Callback* self, uint32_t doDelete) try {
        self->vtable = DAT_143048460;
        void (*dtor)(void*) = (void (*)(void*))self->destructor;
        if (dtor) dtor(self->result);
        self->result = 0;
        self->vtable = DAT_143038348;
        if (doDelete & 1) {
            if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, self, false);
        }
    return self;
} catch (...) { self->result = 0; throw; }
}   // namespace f4m_1425d4810

// @f4 0x1425d48a0
namespace f4m_1425d48a0 {
// The event sink's virtual table.
extern const void* const DAT_143038348[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* FUN_1425d48a0(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_143038348;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_1425d48a0

// @f4 0x1425d48f0
namespace f4m_1425d48f0 {
extern "C" {
    extern void* DAT_14303b6e0;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425d48f0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d48f0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d48f0 : public CallbackBase_1425d48f0 {
    ~Callback_1425d48f0() {
        vftable = &DAT_14303b6e0;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d48f0
void* scalar_dtor_1425d48f0(Callback_1425d48f0* p, unsigned int flags) {
    p->~Callback_1425d48f0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425d48f0

// @f4 0x1425d4980
namespace f4m_1425d4980 {
extern "C" {
    extern void* DAT_1430484f0;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425d4980 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d4980() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d4980 : public CallbackBase_1425d4980 {
    ~Callback_1425d4980() {
        vftable = &DAT_1430484f0;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4980
void* scalar_dtor_1425d4980(Callback_1425d4980* p, unsigned int flags) {
    p->~Callback_1425d4980();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425d4980

// @f4 0x1425d4a10
namespace f4m_1425d4a10 {
extern "C" {
    extern void* DAT_143048758;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425d4a10 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d4a10() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d4a10 : public CallbackBase_1425d4a10 {
    ~Callback_1425d4a10() {
        vftable = &DAT_143048758;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4a10
void* scalar_dtor_1425d4a10(Callback_1425d4a10* p, unsigned int flags) {
    p->~Callback_1425d4a10();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425d4a10

// @f4 0x1425d4aa0
namespace f4m_1425d4aa0 {
extern "C" {
    extern void* DAT_143048460;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425d4aa0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d4aa0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d4aa0 : public CallbackBase_1425d4aa0 {
    ~Callback_1425d4aa0() {
        vftable = &DAT_143048460;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4aa0
void* scalar_dtor_1425d4aa0(Callback_1425d4aa0* p, unsigned int flags) {
    p->~Callback_1425d4aa0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425d4aa0

// @f4 0x1425d4b30
namespace f4m_1425d4b30 {
extern "C" {
    extern void* DAT_14303b380;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425d4b30 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d4b30() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d4b30 : public CallbackBase_1425d4b30 {
    ~Callback_1425d4b30() {
        vftable = &DAT_14303b380;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4b30
void* scalar_dtor_1425d4b30(Callback_1425d4b30* p, unsigned int flags) {
    p->~Callback_1425d4b30();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425d4b30

// @f4 0x1425d4bc0
namespace f4m_1425d4bc0 {
extern "C" {
    extern void* DAT_14303b270;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425d4bc0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d4bc0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d4bc0 : public CallbackBase_1425d4bc0 {
    ~Callback_1425d4bc0() {
        vftable = &DAT_14303b270;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4bc0
void* scalar_dtor_1425d4bc0(Callback_1425d4bc0* p, unsigned int flags) {
    p->~Callback_1425d4bc0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425d4bc0

// @f4 0x1425d4c50
namespace f4m_1425d4c50 {
extern "C" {
    extern void* DAT_14303b780;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425d4c50 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d4c50() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d4c50 : public CallbackBase_1425d4c50 {
    ~Callback_1425d4c50() {
        vftable = &DAT_14303b780;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4c50
void* scalar_dtor_1425d4c50(Callback_1425d4c50* p, unsigned int flags) {
    p->~Callback_1425d4c50();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425d4c50

// @f4 0x1425d4ce0
namespace f4m_1425d4ce0 {
extern "C" {
    extern void* DAT_14303b608;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425d4ce0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d4ce0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d4ce0 : public CallbackBase_1425d4ce0 {
    ~Callback_1425d4ce0() {
        vftable = &DAT_14303b608;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4ce0
void* scalar_dtor_1425d4ce0(Callback_1425d4ce0* p, unsigned int flags) {
    p->~Callback_1425d4ce0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425d4ce0

// @f4 0x1425d4d70
namespace f4m_1425d4d70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488f8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d4d70(void** self, uint32_t flags) {
    *self = DAT_1430488f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4d70

// @f4 0x1425d4dc0
namespace f4m_1425d4dc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d4dc0(void** self, uint32_t flags) {
    *self = DAT_1430488b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4dc0

// @f4 0x1425d4e10
namespace f4m_1425d4e10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143048838[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d4e10(void** self, uint32_t flags) {
    *self = DAT_143048838;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4e10

// @f4 0x1425d4e60
namespace f4m_1425d4e60 {
struct MemoryManager;

struct PlatformResultCallbackBase
{
    const void* vtable;
};

extern const void* DAT_143048878[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

PlatformResultCallbackBase* FUN_1425d4e60(PlatformResultCallbackBase* handler, uint32_t destructionFlags)
{
    handler->vtable = DAT_143048878;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, handler, false);
    }
    return handler;
}
}   // namespace f4m_1425d4e60

// @f4 0x1425d4eb0
namespace f4m_1425d4eb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143048838[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d4eb0(void** self, uint32_t flags) {
    *self = DAT_143048838;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4eb0

// @f4 0x1425d4f00
namespace f4m_1425d4f00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d4f00(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4f00

// @f4 0x1425d4f50
namespace f4m_1425d4f50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d4f50(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d4f50

// @f4 0x1425d4fa0
namespace f4m_1425d4fa0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);
void  FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// The stored callable of a std::function, as far as this function uses it.
struct FunctionImpl_1425d4fa0
{
    void  FUN_1425d4020(); // destructor
    void* FUN_1425d4fa0(uint32_t flags);
};

// The deleting destructor, written out by hand.
void* FunctionImpl_1425d4fa0::FUN_1425d4fa0(uint32_t flags)
{
    FUN_1425d4020();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1425d4fa0
