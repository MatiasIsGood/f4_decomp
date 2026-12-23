// src/f4staging/f4blk_142590000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include "MemoryManager.h"
#include <xutility>

// @f4 0x1425970d0
namespace f4m_1425970d0 {
// Same code as 0x14014c150 (matched). Original name unknown.

int FUN_1425970d0(int* record)
{
    return record[2];
}
}   // namespace f4m_1425970d0

// @f4 0x142597100
namespace f4m_142597100 {
namespace bnet
{

enum BNetError
{
};

namespace _impl
{

class Mutex;
class SharedMutex;
class AsyncOperation;

void FUN_1425ddfd0(Mutex *mutex);
void FUN_1425ddfe0(Mutex *mutex);

// The game's allocator entry points live in a table of function pointers.
extern void (*DAT_1465a34c0)(void *block);

class Mutex
{
public:
    void lock() { FUN_1425ddfd0(this); }
    void unlock() { FUN_1425ddfe0(this); }

private:
    unsigned char m_criticalSection[0x28];
};

class RefCount
{
public:
    // Virtual destructor slot: the object is torn down, then its block is returned separately.
    virtual void dtr_RefCount(unsigned int flags); // src: PDB 1.10.155

    std::atomic<int> m_counter;
};

class SharedMutex : public RefCount
{
public:
    Mutex m_mutex;
};

// Holds a shared mutex for the duration of a scope.
template <class T>
class ScopedMutex
{
public:
    explicit ScopedMutex(T *mutex) : m_mutex(mutex)
    {
        if (m_mutex != nullptr)
            m_mutex->m_mutex.lock();
    }

    ~ScopedMutex()
    {
        if (m_mutex != nullptr)
            m_mutex->m_mutex.unlock();
    }

private:
    T *m_mutex;
};

class AsyncOperation
{
public:
    virtual void Cancel();
    virtual float GetProgress();
    virtual ~AsyncOperation();

    unsigned __int64 m_operationId;
};

template <class T, class E>
class Observable;

template <class O>
class Observer
{
public:
    void Release();

    O *m_observable;
    BNetError m_terminationState;
    SharedMutex *m_mutex;
};

template <class T, class E>
class Observable : public T
{
public:
    Observer<Observable<T, E> > *m_observer;
    SharedMutex *m_mutex;
    E m_terminationState;
};

typedef Observable<AsyncOperation, BNetError> AsyncObservable;
typedef Observer<AsyncObservable> AsyncObserver;

// src: PC_PDB_2019 0x142597100
void AsyncObserver::Release()
{
    if (m_mutex != nullptr)
    {
        {
            ScopedMutex<SharedMutex> lock(m_mutex);
            AsyncObservable *observable = m_observable;
            if (observable != nullptr)
            {
                ScopedMutex<SharedMutex> observableLock(observable->m_mutex);
                observable->m_observer = nullptr;
            }
            m_observable = nullptr;
        }
        SharedMutex *mutex = m_mutex;
        if (--mutex->m_counter <= 0 && mutex != nullptr)
        {
            mutex->dtr_RefCount(0);
            DAT_1465a34c0(mutex);
        }
        m_mutex = nullptr;
    }
}

} // namespace _impl
} // namespace bnet
}   // namespace f4m_142597100

// @f4 0x1425971c0
namespace f4m_1425971c0 {
extern "C" long _InterlockedDecrement(long* value);

struct Object
{
    virtual void unknown000(int flag);
    long refCount;
};

extern "C" void (*DAT_1465a34c0)(Object* object);

void FUN_1425971c0(Object* object)
{
    if (_InterlockedDecrement(&object->refCount) > 0)
        return;
    if (object != NULL)
    {
        object->unknown000(0);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425971c0

// @f4 0x142597200
namespace f4m_142597200 {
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
struct ByteBuffer_142597200
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void FUN_142597200();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_142597200::FUN_142597200()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_142597200

// @f4 0x142597230
namespace f4m_142597230 {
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
struct ByteBuffer_142597230
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void FUN_142597230();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_142597230::FUN_142597230()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_142597230

// @f4 0x142597260
namespace f4m_142597260 {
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
struct ByteBuffer_142597260
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void FUN_142597260();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_142597260::FUN_142597260()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_142597260

// @f4 0x142597290
namespace f4m_142597290 {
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
struct ByteBuffer_142597290
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void FUN_142597290();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_142597290::FUN_142597290()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_142597290

// @f4 0x1425972c0
namespace f4m_1425972c0 {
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
struct ByteBuffer_1425972c0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void FUN_1425972c0();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_1425972c0::FUN_1425972c0()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_1425972c0

// @f4 0x1425972f0
namespace f4m_1425972f0 {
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
struct ByteBuffer_1425972f0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void FUN_1425972f0();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_1425972f0::FUN_1425972f0()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_1425972f0

// @f4 0x142597320
namespace f4m_142597320 {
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
struct ByteBuffer_142597320
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void FUN_142597320();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_142597320::FUN_142597320()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_142597320

// @f4 0x142597350
namespace f4m_142597350 {
namespace std {
// The container base of the standard vector (internal MSVC type).  src: reasoned name
class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};
}

// The object holding the container.  src: reasoned name
struct Container {
    void* begin;     // +0x00
    void* end;       // +0x08
    char pad10[0x08];
    void* field18;   // +0x18
    uint8_t field20; // +0x20
};

void FUN_142594b90(void* self, void* arg);

// Resets the container and forwards to the assignment helper.  src: reasoned name
void FUN_142597350(Container* self, void* arg)
{
    void*& slot = self->field18;
    slot = NULL;
    self->field20 = 0;

    ((std::_Container_base0*)self)->_Orphan_all();

    self->end = self->begin;
    FUN_142594b90(self, arg);
}
}   // namespace f4m_142597350

// @f4 0x142597390
namespace f4m_142597390 {
struct FixedString512
{
    char* pBegin;
    char* pEnd;
    char* pCapacity;
    uint64_t uiLength;
    char acBuffer[512];
};

extern void (*DAT_142c176f8)(FixedString512* apContainer);
void FUN_142594780(FixedString512* apString, const char* apText);

namespace bnet {
class UgcEditInfo
{
public:
    void SetDescription(const char* description);

    char pad0[0xa8];
    FixedString512 kDescription;
    bool bDescriptionSet;
};

// src: PC_PDB_2019 0x142597390
void UgcEditInfo::SetDescription(const char* description)
{
    FixedString512* pString = &kDescription;
    pString->uiLength = 0;
    pString->acBuffer[0] = 0;
    DAT_142c176f8(pString);
    pString->pEnd = pString->pBegin;
    FUN_142594780(pString, description);
    bDescriptionSet = true;
}
}
}   // namespace f4m_142597390

// @f4 0x1425973f0
namespace f4m_1425973f0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
enum Platform {};
const char* PlatformEnumToString(Platform platform);
}

struct CharVector_1425973f0 : public std::_Container_base0 {
    void clear() { _Orphan_all(); _Mylast = _Myfirst; }

    char* _Myfirst;     // 0x00
    char* _Mylast;      // 0x08
    char* _Myend;       // 0x10
};

struct FixedString10_1425973f0 {
    void FUN_1425942c0(const char* text);

    CharVector_1425973f0 m_data;   // 0x00
    uint64_t m_length;             // 0x18
    char m_buffer[16];             // 0x20
};

struct UgcFilterInfo_1425973f0 {
    void FUN_1425973f0(bnet::Platform platform);

    uint8_t pad00[0x1180];
    FixedString10_1425973f0 m_platform;    // 0x1180
};

// src: PC_PDB_2019 0x1425973f0 (bnet::_detail::UgcFilterInfo::SetPlatform)
void UgcFilterInfo_1425973f0::FUN_1425973f0(bnet::Platform platform)
{
    const char* text = bnet::PlatformEnumToString(platform);
    FixedString10_1425973f0& s = m_platform;
    s.m_length = 0;
    s.m_buffer[0] = 0;
    s.m_data.clear();
    s.FUN_1425942c0(text);
}
}   // namespace f4m_1425973f0

// @f4 0x142597440
namespace f4m_142597440 {
extern "C" void* DAT_142c176f8;
extern "C" void FUN_142594df0(void* self, void* arg);

struct Container_142597440 {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void FUN_142597440(void* self, void* arg)
{
    Container_142597440* c = reinterpret_cast<Container_142597440*>(reinterpret_cast<uint8_t*>(self) + 0x11B0);
    c->unk18 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    c->unk20 = 0;
    reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(c);
    c->unk08 = c->unk00;
    FUN_142594df0(c, arg);
}
}   // namespace f4m_142597440

// @f4 0x142597490
namespace f4m_142597490 {
namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

struct VectorData_142597490 : std::_Container_base0 {
    void* first;                 
    void* last;                  
    uint64_t unk10;              
    void* storage;               
    uint8_t flag;                
};

struct OwnerData_142597490 {
    uint8_t unk000[0x1368];      
    uint8_t active;              
    uint8_t unk369[7];           
    VectorData_142597490 vector; 
};

void FUN_142594df0(VectorData_142597490* self, void* arg);

void FUN_142597490(OwnerData_142597490* owner, void* arg)
{
    VectorData_142597490* vec = &owner->vector;
    owner->active = 1;
    vec->storage = 0;
    (&vec->flag)[0] = 0;
    vec->_Orphan_all();
    vec->last = vec->first;
    FUN_142594df0(vec, arg);
}
}   // namespace f4m_142597490

// @f4 0x1425974e0
namespace f4m_1425974e0 {
extern "C" void* DAT_142c176f8;
extern "C" void FUN_142594520(void* self, void* arg);

struct Cls_1425974e0 {
    void* data;
    void* unk08;
    uint8_t unk10[8];
    void* unk18;
    uint8_t unk20;
};

extern "C" void FUN_1425974e0(Cls_1425974e0* self, void* arg)
{
    self->unk18 = 0;
    (&self->unk20)[0] = 0;
    reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
    self->unk08 = self->data;
    FUN_142594520(self, arg);
}
}   // namespace f4m_1425974e0

// @f4 0x142597520
namespace f4m_142597520 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

// Vector of pointers (std::vector layout): first, last, end.
struct PtrVectorStandIn : std::_Container_base0 {
    void **first;  // +0x00
    void **last;   // +0x08
    void **end;    // +0x10

    void clear()
    {
        this->_Orphan_all();
        last = first;
    }
};

struct ListStandIn {
    PtrVectorStandIn items;  // +0x00
    size_t count;            // +0x18
    volatile bool dirty;     // +0x20
    void *unk28;             // +0x28
    void *unk30;             // +0x30
    void *unk38;             // +0x38
    void *unk40;             // +0x40
    void *unk48;             // +0x48
    void *unk50;             // +0x50
    void *unk58;             // +0x58
    void *unk60;             // +0x60
    void *unk68;             // +0x68
    void *unk70;             // +0x70
    void *unk78;             // +0x78
    void *unk80;             // +0x80
    void *unk88;             // +0x88
    void *unk90;             // +0x90
    void *unk98;             // +0x98
    bool ready;              // +0xa0
};

void FUN_142594df0(ListStandIn *self, void *arg);

// Empty the list, rebuild it from the argument, then mark it ready.
void FUN_142597520(ListStandIn *self, void *arg)
{
    self->count = 0;
    self->dirty = false;
    self->items.clear();
    FUN_142594df0(self, arg);
    self->ready = true;
}
}   // namespace f4m_142597520

// @f4 0x1425975d0
namespace f4m_1425975d0 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void FUN_141b11260(Record16* first, Record16* second, Record16* result, uint64_t size);

void FUN_1425975d0(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    FUN_141b11260(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_1425975d0

// @f4 0x142597610
namespace f4m_142597610 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_142597610(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 16);
}
}   // namespace f4m_142597610

// @f4 0x142597630
namespace f4m_142597630 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Swap_all(_Container_base0& right);
};
}

// A std::vector of pointers, as laid out by the C++ library.
struct PointerVector142597630 : std::_Container_base0 {
    void** first;
    void** last;
    void** end;

    void AssignMove(PointerVector142597630& right);
};

// src: reasoned name (std::vector move assignment: takes over the other vector's storage)
void PointerVector142597630::AssignMove(PointerVector142597630& right)
{
    _Swap_all(right);
    first = right.first;
    last = right.last;
    end = right.end;
    right.first = 0;
    right.last = 0;
    right.end = 0;
}
}   // namespace f4m_142597630

// @f4 0x142597740
namespace f4m_142597740 {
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
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303bb38[];

Object* FUN_142597740(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303bb38;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_142597740

// @f4 0x1425977d0
namespace f4m_1425977d0 {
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
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303baf8[];

Object* FUN_1425977d0(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303baf8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_1425977d0

// @f4 0x142597860
namespace f4m_142597860 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Allocate from the heap: size, alignment, aligned.
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// vftable of std::_Func_impl<_Callable_obj<_Bind<..., BSPlatform::BSModsManager ...>>> (src: RTTI)
extern const void* const DAT_14303ba78[];

// Stand-in for the std::function implementation object holding
// std::bind(&BSPlatform::BSModsManager::<callback>, manager, _1, _2, _3, result, content).
struct ModsManagerBoundCallback
{
    const void* const* vftable;  // 00
    void* method;                // 08 member function pointer
    void* methodAdjust;          // 10
    void* manager;               // 18
    void* placeholders[3];       // 20
    void* boundArg;              // 38
    void* unused40;              // 40

    ModsManagerBoundCallback* Copy(void* where) const;
};

// src: RTTI - std::_Func_impl<...>::_Copy, virtual slot 0: copy the callable into `where`, or a new heap block.
ModsManagerBoundCallback* ModsManagerBoundCallback::Copy(void* where) const
{
    if (where == NULL)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        where = FUN_141b0efd0(DAT_1438cc980, sizeof(ModsManagerBoundCallback), 0, false);
        if (where == NULL)
        {
            std::_Xbad_alloc();
        }
    }
    ModsManagerBoundCallback* copy = static_cast<ModsManagerBoundCallback*>(where);
    copy->vftable = DAT_14303ba78;
    copy->method = method;
    copy->methodAdjust = methodAdjust;
    copy->manager = manager;
    copy->boundArg = boundArg;
    return copy;
}
}   // namespace f4m_142597860

// @f4 0x1425978f0
namespace f4m_1425978f0 {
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
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* DAT_14303ba38[];

Object* FUN_1425978f0(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x38, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303ba38;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace f4m_1425978f0

// @f4 0x142597970
namespace f4m_142597970 {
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
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x18];
	unsigned __int64 u30;
	char pad38[0x8];
};
extern void* DAT_14303bab8[];

Object* FUN_142597970(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x40, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303bab8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u30 = apThis->u30;
	return pObject;
}
}   // namespace f4m_142597970

// @f4 0x1425979f0
namespace f4m_1425979f0 {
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
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303b9f8[];

Object* FUN_1425979f0(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303b9f8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_1425979f0

// @f4 0x142597ae0
namespace f4m_142597ae0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char>>&)>>, ...>,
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

struct ModsManagerStringArrayBindFuncImpl
{
    virtual ModsManagerStringArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* strings) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringArrayBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597ae0

// @f4 0x142597b40
namespace f4m_142597b40 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSUserContent>&)>>, ...>,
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

struct ModsManagerUserContentArrayBindFuncImpl
{
    virtual ModsManagerUserContentArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerUserContentArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* contents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerUserContentArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerUserContentArrayBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597b40

// @f4 0x142597ba0
namespace f4m_142597ba0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent&)>>, ...>,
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

struct ModsManagerUserContentBindFuncImpl
{
    virtual ModsManagerUserContentBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerUserContentBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* content) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerUserContentBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerUserContentBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597ba0

// @f4 0x142597c00
namespace f4m_142597c00 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64)>>, ...>,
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

struct ModsManagerResultBindFuncImpl
{
    virtual ModsManagerResultBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerResultBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerResultBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerResultBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597c00

// @f4 0x142597c60
namespace f4m_142597c60 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const char*)>>, ...>,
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

struct ModsManagerStringBindFuncImpl
{
    virtual ModsManagerStringBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const char* text) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597c60

// @f4 0x142597cc0
namespace f4m_142597cc0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const char*)>>, ...>,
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

struct ModsManagerStringResultOutBindFuncImpl
{
    virtual ModsManagerStringResultOutBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringResultOutBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const char* text) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringResultOutBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringResultOutBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597cc0

// @f4 0x142597d30
namespace f4m_142597d30 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142597d30 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x18];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142597d30(void* unused, Elem_142597d30* cur, Elem_142597d30* end);


// Destroys and frees element buffers across [cur, end) with stride 0x30.
void DestroyRange_142597d30(void* unused, Elem_142597d30* cur, Elem_142597d30* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142597d30

// @f4 0x142597da0
namespace f4m_142597da0 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142597da0 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x28];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142597da0(void* unused, Elem_142597da0* cur, Elem_142597da0* end);


// Destroys and frees element buffers across [cur, end) with stride 0x40.
void DestroyRange_142597da0(void* unused, Elem_142597da0* cur, Elem_142597da0* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142597da0

// @f4 0x142597e10
namespace f4m_142597e10 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142597e10 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x48];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142597e10(void* unused, Elem_142597e10* cur, Elem_142597e10* end);


// Destroys and frees element buffers across [cur, end) with stride 0x60.
void DestroyRange_142597e10(void* unused, Elem_142597e10* cur, Elem_142597e10* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142597e10

// @f4 0x142597e80
namespace f4m_142597e80 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142597e80 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x88];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142597e80(void* unused, Elem_142597e80* cur, Elem_142597e80* end);


// Destroys and frees element buffers across [cur, end) with stride 0xa0.
void DestroyRange_142597e80(void* unused, Elem_142597e80* cur, Elem_142597e80* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142597e80

// @f4 0x142597f00
namespace f4m_142597f00 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void FUN_142597f00(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_142597f00

// @f4 0x142597f30
namespace f4m_142597f30 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void FUN_142597f30(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_142597f30

// @f4 0x142597f60
namespace f4m_142597f60 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void FUN_142597f60(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_142597f60

// @f4 0x142597f90
namespace f4m_142597f90 {
extern "C" {
    extern void FUN_142597f90_target(void* rcx, uint32_t edx, void* r8, void* r9);
}

void FUN_142597f90(void* rcx, void* rdx, void* r8) {
    void* r9 = *(void**)((uint8_t*)rcx + 0x10);
    void* r8_ptr = *(void**)(r8);
    uint32_t edx = *(uint32_t*)(rdx);
    void* rax = rcx;
    void* rcx_new = *(void**)((uint8_t*)rcx + 0x28);

    void (*vtable_call)(void*, uint32_t, void*, void*) = (void (*)(void*, uint32_t, void*, void*))(*(void**)((uint8_t*)rax + 8));
    vtable_call(rcx_new, edx, r8_ptr, r9);
}
}   // namespace f4m_142597f90

// @f4 0x142597fb0
namespace f4m_142597fb0 {
typedef void (*FUN_142597fb0_Fn)(void* target, uint32_t a, void* b, void* c, void* user);

// Reasoned: a bound callback; invokes it on the target (0x30) with the user data (0x10).
struct FUN_142597fb0_Callback
{
    void FUN_142597fb0(const uint32_t* a, void* const* b, void* const* c);

    uint64_t         unk00;
    FUN_142597fb0_Fn fn;     // 0x08
    void*            user;   // 0x10
    uint8_t          unk18[0x18];
    void*            target; // 0x30
};

void FUN_142597fb0_Callback::FUN_142597fb0(const uint32_t* a, void* const* b, void* const* c)
{
    fn(target, *a, *b, *c, user);
}
}   // namespace f4m_142597fb0

// @f4 0x142597fe0
namespace f4m_142597fe0 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void FUN_142597fe0(Object* object, const uint32_t& value, void* const& source, void* const& context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_142597fe0
