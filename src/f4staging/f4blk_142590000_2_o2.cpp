// src/f4staging/f4blk_142590000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <functional>

// @f4 0x142592010
namespace f4m_142592010 {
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
struct ByteBuffer_142592010
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_142592010& FUN_142592010(const char* a_string);
	void FUN_142594780(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (FUN_142594780); returns
// *this.
ByteBuffer_142592010& ByteBuffer_142592010::FUN_142592010(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	FUN_142594780(a_string);
	return *this;
}
}   // namespace f4m_142592010

// @f4 0x142592060
namespace f4m_142592060 {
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
struct ByteBuffer_142592060
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_142592060& FUN_142592060(const char* a_string);
	void FUN_142594b90(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (FUN_142594b90); returns
// *this.
ByteBuffer_142592060& ByteBuffer_142592060::FUN_142592060(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	FUN_142594b90(a_string);
	return *this;
}
}   // namespace f4m_142592060

// @f4 0x1425920b0
namespace f4m_1425920b0 {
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
struct ByteBuffer_1425920b0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_1425920b0& FUN_1425920b0(const char* a_string);
	void FUN_142594df0(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (FUN_142594df0); returns
// *this.
ByteBuffer_1425920b0& ByteBuffer_1425920b0::FUN_1425920b0(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	FUN_142594df0(a_string);
	return *this;
}
}   // namespace f4m_1425920b0

// @f4 0x142592100
namespace f4m_142592100 {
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
struct ByteBuffer_142592100
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_142592100& FUN_142592100(const char* a_string);
	void FUN_1425942c0(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (FUN_1425942c0); returns
// *this.
ByteBuffer_142592100& ByteBuffer_142592100::FUN_142592100(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	FUN_1425942c0(a_string);
	return *this;
}
}   // namespace f4m_142592100

// @f4 0x142592150
namespace f4m_142592150 {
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
struct ByteBuffer_142592150
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_142592150& FUN_142592150(const char* a_string);
	void FUN_142594520(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (FUN_142594520); returns
// *this.
ByteBuffer_142592150& ByteBuffer_142592150::FUN_142592150(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	FUN_142594520(a_string);
	return *this;
}
}   // namespace f4m_142592150

// @f4 0x1425921a0
namespace f4m_1425921a0 {
// The game's STL orphaning hook, declared with its import name so the call goes through the IAT.
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}  // namespace std

// Appends a C string to the collection's text.  // src: callee at 0x142594780
void FUN_142594780(void* self, const char* text);

// Collection with its array at the front and a trailing count and dirty flag.
struct FUN_1425921a0_T : std::_Container_base0 {
    void* first;    // 0x00
    void* last;     // 0x08
    void* end;      // 0x10
    size_t count;   // 0x18
    bool dirty;     // 0x20
};

// Clears the collection and appends the supplied text.  // src: reasoned name from callee and field layout
FUN_1425921a0_T* FUN_1425921a0(FUN_1425921a0_T* self, const char* text) {
    size_t* countOut = &self->count;
    *countOut = 0;
    self->dirty = false;
    self->_Orphan_all();
    self->last = self->first;
    FUN_142594780(self, text);
    return self;
}
}   // namespace f4m_1425921a0

// @f4 0x1425921f0
namespace f4m_1425921f0 {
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
struct ByteBuffer_1425921f0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_1425921f0& FUN_1425921f0(const char* a_string);
	void FUN_142594b90(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (FUN_142594b90); returns
// *this.
ByteBuffer_1425921f0& ByteBuffer_1425921f0::FUN_1425921f0(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	FUN_142594b90(a_string);
	return *this;
}
}   // namespace f4m_1425921f0

// @f4 0x142592240
namespace f4m_142592240 {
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
struct ByteBuffer_142592240
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_142592240& FUN_142592240(const char* a_string);
	void FUN_142594df0(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (FUN_142594df0); returns
// *this.
ByteBuffer_142592240& ByteBuffer_142592240::FUN_142592240(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	FUN_142594df0(a_string);
	return *this;
}
}   // namespace f4m_142592240

// @f4 0x142592290
namespace f4m_142592290 {
typedef void (*ReleaseFunc)(void*);

struct Handle
{
    void* object;
    ReleaseFunc release;
};

Handle* FUN_142592290(Handle* left, Handle* right)
{
    ReleaseFunc oldRightRelease = right->release;
    ReleaseFunc oldLeftRelease = left->release;
    left->release = oldRightRelease;

    void* oldRightObject = right->object;
    right->release = oldLeftRelease;
    void* oldLeftObject = left->object;
    left->object = oldRightObject;
    right->object = oldLeftObject;

    if (right->release != NULL)
        right->release(right->object);

    right->object = NULL;

    return left;
}
}   // namespace f4m_142592290

// @f4 0x142592300
namespace f4m_142592300 {
struct CallbackOwnedPointer142592300 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142592300* MoveCallbackOwnedPointer_142592300(CallbackOwnedPointer142592300* destination, CallbackOwnedPointer142592300* source)
{
    const CallbackOwnedPointer142592300::Release sourceRelease = source->release;
    const CallbackOwnedPointer142592300::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142592300::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142592300

// @f4 0x142592370
namespace f4m_142592370 {
struct CallbackOwnedPointer142592370 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142592370* MoveCallbackOwnedPointer_142592370(CallbackOwnedPointer142592370* destination, CallbackOwnedPointer142592370* source)
{
    const CallbackOwnedPointer142592370::Release sourceRelease = source->release;
    const CallbackOwnedPointer142592370::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142592370::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142592370

// @f4 0x1425923e0
namespace f4m_1425923e0 {
// An owned data pointer together with the routine that frees it.  src: reasoned from code
struct Owned {
    void* data;
    void (*release)(void*);
};

// Give the first object the second object's contents and free the first object's old data.  src: reasoned from code
Owned& takeOver(Owned& a, Owned& b) {
    void (*oldRelease)(void*) = a.release;
    a.release = b.release;
    b.release = oldRelease;
    void* oldData = a.data;
    a.data = b.data;
    b.data = oldData;
    if (b.release) {
        b.release(b.data);
        b.data = nullptr;
        return a;
    }
    b.data = nullptr;
    return a;
}
}   // namespace f4m_1425923e0

// @f4 0x142592450
namespace f4m_142592450 {
struct CallbackOwnedPointer142592450 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142592450* MoveCallbackOwnedPointer_142592450(CallbackOwnedPointer142592450* destination, CallbackOwnedPointer142592450* source)
{
    const CallbackOwnedPointer142592450::Release sourceRelease = source->release;
    const CallbackOwnedPointer142592450::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142592450::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142592450

// @f4 0x1425924c0
namespace f4m_1425924c0 {
struct CallbackOwnedPointer1425924c0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425924c0* MoveCallbackOwnedPointer_1425924c0(CallbackOwnedPointer1425924c0* destination, CallbackOwnedPointer1425924c0* source)
{
    const CallbackOwnedPointer1425924c0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425924c0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425924c0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425924c0

// @f4 0x142592530
namespace f4m_142592530 {
struct CallbackOwnedPointer142592530 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142592530* MoveCallbackOwnedPointer_142592530(CallbackOwnedPointer142592530* destination, CallbackOwnedPointer142592530* source)
{
    const CallbackOwnedPointer142592530::Release sourceRelease = source->release;
    const CallbackOwnedPointer142592530::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142592530::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142592530

// @f4 0x1425925a0
namespace f4m_1425925a0 {
struct CompletionContext
{
    typedef void (*Cleanup)(void* context);

    void* context;
    Cleanup cleanup;

    CompletionContext& FUN_1425925a0(CompletionContext&& incoming);
};

CompletionContext& CompletionContext::FUN_1425925a0(CompletionContext&& incoming)
{
    Cleanup previousCleanup = cleanup;
    cleanup = incoming.cleanup;
    void* nextContext = incoming.context;
    incoming.cleanup = previousCleanup;
    void* previousContext = context;
    context = nextContext;
    Cleanup release = incoming.cleanup;
    incoming.context = previousContext;
    if (release)
        release(previousContext);
    incoming.context = 0;
    return *this;
}
}   // namespace f4m_1425925a0

// @f4 0x142592610
namespace f4m_142592610 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct Holder_142592610
{
    void* data;

    Holder_142592610* FUN_142592610(Holder_142592610* other);
};

Holder_142592610* Holder_142592610::FUN_142592610(Holder_142592610* other)
{
    if (this != other)
    {
        void* incoming = other->data;
        other->data = 0;
        void* old = data;
        if (incoming != old)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(old, false);
            data = incoming;
        }
    }
    return this;
}
}   // namespace f4m_142592610

// @f4 0x142592690
namespace f4m_142592690 {
struct _142592690_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _142592690_Ptr {
    _142592690_Base* p;

    // src: reasoned name
    _142592690_Ptr* __fastcall MoveAssign(_142592690_Ptr* rhs);
};

_142592690_Ptr* __fastcall _142592690_Ptr::MoveAssign(_142592690_Ptr* rhs) {
    if (this != rhs) {
        _142592690_Base* np = rhs->p;
        rhs->p = 0;
        _142592690_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_142592690

// @f4 0x1425926e0
namespace f4m_1425926e0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_142c17800;
extern "C" void* DAT_1465a34c0;

struct Container_1425926e0 {
    void* first;
    void* last;
    void* end;
};

extern "C" Container_1425926e0* FUN_1425926e0(Container_1425926e0* self, Container_1425926e0* other)
{
    if (self != other) {
        if (self->first != nullptr) {
            reinterpret_cast<void(*)(Container_1425926e0*)>(DAT_142c176f8)(self);
            reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->first);
            self->first = nullptr;
            self->last = nullptr;
            self->end = nullptr;
        }
        reinterpret_cast<void(*)(Container_1425926e0*, Container_1425926e0*)>(DAT_142c17800)(self, other);
        self->first = other->first;
        self->last = other->last;
        self->end = other->end;
        other->first = nullptr;
        other->last = nullptr;
        other->end = nullptr;
    }
    return self;
}
}   // namespace f4m_1425926e0

// @f4 0x142592a20
namespace f4m_142592a20 {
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

void FUN_142592a20(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_142592a20

// @f4 0x142592a60
namespace f4m_142592a60 {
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

void FUN_142592a60(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_142592a60

// @f4 0x142592aa0
namespace f4m_142592aa0 {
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

void FUN_142592aa0(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_142592aa0

// @f4 0x142592ae0
namespace f4m_142592ae0 {
// The callable behind a std::function: slot 2 invokes it with each argument by reference.
struct Callable_142592ae0
{
    virtual void unk00();
    virtual void unk01();
    virtual void Invoke(uint32_t& a, void*& b, void*& c); // slot 2
};

struct Function_142592ae0
{
    void FUN_142592ae0(uint32_t a, void* b, void* c);

    uint8_t             unk00[0x18];
    Callable_142592ae0* impl; // 0x18
};

// std::function call operator: throws bad_function_call when empty.
void Function_142592ae0::FUN_142592ae0(uint32_t a, void* b, void* c)
{
    if (!impl)
    {
        std::_Xbad_function_call();
    }
    impl->Invoke(a, b, c);
}
}   // namespace f4m_142592ae0

// @f4 0x142592b20
namespace f4m_142592b20 {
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

void FUN_142592b20(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_142592b20

// @f4 0x142592b60
namespace f4m_142592b60 {
struct CallbackContext;
struct RequestData;
struct CallbackData;
struct CallbackResult;
struct CompletionData;

struct Callback
{
    typedef void (*Handler)(CallbackContext*, uint32_t, const RequestData*,
                            const CallbackData*, CallbackResult*, const CompletionData*);
    Handler invoke;
};

void FUN_142592b60(const Callback* callback, CallbackContext* context, uint32_t event,
                   const RequestData* request, const CallbackData* data,
                   CallbackResult* result, const CompletionData* completion)
{
    callback->invoke(context, event, request, data, result, completion);
}
}   // namespace f4m_142592b60

// @f4 0x142592bb0
namespace f4m_142592bb0 {
extern "C" void FUN_142592bb0(void* self, void* a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7)
{
    typedef void (*Fn)(void*, uint32_t, void*, void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self);
    fn(a2, a3, a4, a5, a6, a7);
}
}   // namespace f4m_142592bb0

// @f4 0x142592c00
namespace f4m_142592c00 {
typedef void (*FUN_142592c00_Function)(void* first, uint32_t second, void* third, void* fourth, void* fifth, void* sixth);

struct FUN_142592c00_Callable {
    FUN_142592c00_Function function;
};

// Invokes the stored function with the arguments, dropping the callable itself.
void FUN_142592c00(FUN_142592c00_Callable* callable, void* first, uint32_t second, void* third, void* fourth, void* fifth, void* sixth)
{
    callable->function(first, second, third, fourth, fifth, sixth);
}
}   // namespace f4m_142592c00

// @f4 0x142592c50
namespace f4m_142592c50 {
struct Dispatcher
{
    void (*invoke)(void* context, uint32_t value, void* data, void* extra);
};

void FUN_142592c50(Dispatcher* object, void* context, uint32_t value, void* data, void* extra)
{
    object->invoke(context, value, data, extra);
}
}   // namespace f4m_142592c50

// @f4 0x142592c80
namespace f4m_142592c80 {
struct DispatchObject_142592c80
{
    void (*handler)(void* target, int index, void* arg4, void* arg5, void* arg6);  
};

void FUN_142592c80(DispatchObject_142592c80* self, void* target, int index, void* arg4, void* arg5, void* arg6)
{
    self->handler(target, index, arg4, arg5, arg6);
}
}   // namespace f4m_142592c80

// @f4 0x142592cc0
namespace f4m_142592cc0 {
// Holds a callback invoked with the six arguments following the holder pointer.
struct Callback_142592cc0 {
    void* fn;
};

// Forwards args 2-7 of the call to the callback stored at offset 0 of the holder.
int FUN_142592cc0(Callback_142592cc0* self, void* a, int b, void* c,
                  void* h, void* i, void* j) {
    typedef int (*Fn)(void* a, int b, void* c, void* h, void* i, void* j);
    return ((Fn)self->fn)(a, b, c, h, i, j);
}
}   // namespace f4m_142592cc0

// @f4 0x142592d90
namespace f4m_142592d90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142590050(void*, int);

void* FUN_142592d90(void* apArg1, int apArg2)
{
    FUN_142590050(apArg1, apArg2);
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
}   // namespace f4m_142592d90

// @f4 0x142592df0
namespace f4m_142592df0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425900d0(void*, int);

void* FUN_142592df0(void* apArg1, int apArg2)
{
    FUN_1425900d0(apArg1, apArg2);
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
}   // namespace f4m_142592df0

// @f4 0x142592e50
namespace f4m_142592e50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142590150(void*, int);

void* FUN_142592e50(void* apArg1, int apArg2)
{
    FUN_142590150(apArg1, apArg2);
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
}   // namespace f4m_142592e50

// @f4 0x142592eb0
namespace f4m_142592eb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425901d0(void*, int);

void* FUN_142592eb0(void* apArg1, int apArg2)
{
    FUN_1425901d0(apArg1, apArg2);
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
}   // namespace f4m_142592eb0

// @f4 0x142592f10
namespace f4m_142592f10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142590250(void*, int);

void* FUN_142592f10(void* apArg1, int apArg2)
{
    FUN_142590250(apArg1, apArg2);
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
}   // namespace f4m_142592f10

// @f4 0x142592f70
namespace f4m_142592f70 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace bnet
{
    // src: RTTI
    class BaseCallback
    {
    public:
        virtual ~BaseCallback() {}

        BaseCallback* FUN_142592f70(uint32_t flags);
    };

    // Deleting destructor: runs the destructor and frees the callback when bit 0 is set.
    BaseCallback* BaseCallback::FUN_142592f70(uint32_t flags)
    {
        this->BaseCallback::~BaseCallback();
        if (flags & 1)
        {
            FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
        }
        return this;
    }
}
}   // namespace f4m_142592f70
