// src/f4staging/f4blk_1425c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdio.h>
#include "MemoryManager.h"

// @f4 0x1425c1040
namespace f4m_1425c1040 {
class CallbackBind_1425c1040;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdd60
{
public:
    ~FUN_1425bdd60();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c1040Ptr
{
public:
    ~CallbackBind_1425c1040Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c1040* m_ptr;
    void (*m_deleter)(CallbackBind_1425c1040*);
};

CallbackBind_1425c1040Ptr FUN_1425b8a50(CallbackBind_1425c1040& source);
FUN_1425bdd60 FUN_1425b9da0(CallbackBind_1425c1040Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c1040.
class CallbackBind_1425c1040
{
public:
    virtual FUN_1425bdd60 MakePtr();
};

// src: PC_PDB_2019 0x1425c1040
FUN_1425bdd60 CallbackBind_1425c1040::MakePtr()
{
    return FUN_1425b9da0(FUN_1425b8a50(*this));
}
}   // namespace f4m_1425c1040

// @f4 0x1425c10a0
namespace f4m_1425c10a0 {
class CallbackBind_1425c10a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdda0
{
public:
    ~FUN_1425bdda0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c10a0Ptr
{
public:
    ~CallbackBind_1425c10a0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c10a0* m_ptr;
    void (*m_deleter)(CallbackBind_1425c10a0*);
};

CallbackBind_1425c10a0Ptr FUN_1425b8b80(CallbackBind_1425c10a0& source);
FUN_1425bdda0 FUN_1425b9e00(CallbackBind_1425c10a0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c10a0.
class CallbackBind_1425c10a0
{
public:
    virtual FUN_1425bdda0 MakePtr();
};

// src: PC_PDB_2019 0x1425c10a0
FUN_1425bdda0 CallbackBind_1425c10a0::MakePtr()
{
    return FUN_1425b9e00(FUN_1425b8b80(*this));
}
}   // namespace f4m_1425c10a0

// @f4 0x1425c1100
namespace f4m_1425c1100 {
class CallbackBind_1425c1100;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdde0
{
public:
    ~FUN_1425bdde0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c1100Ptr
{
public:
    ~CallbackBind_1425c1100Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c1100* m_ptr;
    void (*m_deleter)(CallbackBind_1425c1100*);
};

CallbackBind_1425c1100Ptr FUN_1425b8d20(CallbackBind_1425c1100& source);
FUN_1425bdde0 FUN_1425b9e60(CallbackBind_1425c1100Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c1100.
class CallbackBind_1425c1100
{
public:
    virtual FUN_1425bdde0 MakePtr();
};

// src: PC_PDB_2019 0x1425c1100
FUN_1425bdde0 CallbackBind_1425c1100::MakePtr()
{
    return FUN_1425b9e60(FUN_1425b8d20(*this));
}
}   // namespace f4m_1425c1100

// @f4 0x1425c1160
namespace f4m_1425c1160 {
// src: PC_PDB_2019 0x1425c1160
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *FUN_1425c1160(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1425c1160

// @f4 0x1425c11c0
namespace f4m_1425c11c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet
{
namespace _impl
{
template <class T> struct StdAllocator { };
template <int N, int A, int B, class Alloc> struct FixedString { char data[N]; };
template <class T, int N, int A, class Alloc> struct FixedVector { T items[N]; };
}

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.m_deleter;
        other.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = other.m_ptr;
        other.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void Reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};

struct HttpResponseInfo { char pad[0x420]; };

template <class T, class S>
class Callback
{
public:
    T&& MoveData_1425c11c0();

    void* vtable;
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

typedef _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > Str;
typedef _impl::FixedVector<Str, 16, 1, _impl::StdAllocator<Str> > Vec;

// src: PC_PDB_2019 0x1425c11c0
template <>
UniquePtr<const Vec>&& Callback<UniquePtr<const Vec>, HttpResponseInfo>::MoveData_1425c11c0()
{
    if (!m_dataSet)
    {
        UniquePtr<const Vec> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace f4m_1425c11c0

// @f4 0x1425c1220
namespace f4m_1425c1220 {
// src: PC_PDB_2019 0x1425c1220
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *FUN_1425c1220(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1425c1220

// @f4 0x1425c1280
namespace f4m_1425c1280 {
// src: PC_PDB_2019 0x1425c1280
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *FUN_1425c1280(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1425c1280

// @f4 0x1425c1380
namespace f4m_1425c1380 {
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
struct ByteBuffer_1425c1380
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void FUN_1425c1380();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_1425c1380::FUN_1425c1380()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_1425c1380

// @f4 0x1425c13b0
namespace f4m_1425c13b0 {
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
struct ByteBuffer_1425c13b0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void FUN_1425c13b0();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_1425c13b0::FUN_1425c13b0()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_1425c13b0

// @f4 0x1425c13e0
namespace f4m_1425c13e0 {
// bool BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)
// src: PC_PDB_2019 0x1425c13e0
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t allocSize, uint32_t itemSize); // BSTArrayBase::SetAllocSize

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor_1425c13e0
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor_1425c13e0(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor_1425c13e0() { functor.allocator = 0; }
};

struct Array_1425c13e0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool FUN_1425c13e0(uint32_t allocSize);
};

bool Array_1425c13e0::FUN_1425c13e0(uint32_t allocSize)
{
    Functor_1425c13e0 f(&allocator);
    return FUN_141b10f40(&base, f.functor, allocator.capacity, allocSize, 0x30);
}
}   // namespace f4m_1425c13e0

// @f4 0x1425c1430
namespace f4m_1425c1430 {
size_t FUN_14259b740(const char* apText);

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

class FUN_1425bdb50;
void FUN_1425bfa10(FUN_1425bdb50* apThis, const char* apText, size_t auiLen);

void FUN_1425c1deb(void* apThis);
struct Storage {
    char* pBegin;
    char* pEnd;
    char* pCap;
    char* pExtra;
    Storage() : pBegin(0), pEnd(0), pCap(0), pExtra(0) {}
    ~Storage() { FUN_1425c1deb(this); }
};
// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_1425bdb50 : public std::_Container_base0 {
public:
    Storage kStorage;
    char acBuffer[1024];
    FUN_1425bdb50() : kStorage() {
        acBuffer[0] = 0;
        _Orphan_all();
        kStorage.pEnd = kStorage.pBegin;
        FUN_1425bfa10(this, "", FUN_14259b740(""));
    }
    ~FUN_1425bdb50();
};
typedef FUN_1425bdb50 FixedString1024;

namespace bnet {
struct SteamExternalAuthInfo {
private:
    static FixedString1024 SetPayload(const unsigned char* encryptedAppTicket, size_t encryptedAppTicketSize);
};
}

// src: PC_PDB_2019 0x1425c1430
FixedString1024 bnet::SteamExternalAuthInfo::SetPayload(const unsigned char* encryptedAppTicket, size_t encryptedAppTicketSize)
{
    FixedString1024 kResult;
    for (size_t i = 0; i < encryptedAppTicketSize; ++i) {
        char buffer[3];
        sprintf_s(buffer, 3, "%02x", encryptedAppTicket[i]);
        FUN_1425bfa10(&kResult, buffer, FUN_14259b740(buffer));
    }
    return kResult;
}
}   // namespace f4m_1425c1430

// @f4 0x1425c1500
namespace f4m_1425c1500 {
namespace BSPlatform
{
	// One store entitlement: two ids, a status and two strings, 48 bytes with an out-of-line
	// destructor (class size, field names, offsets and the destructor from the PDB class facts).
	// The status enum's values and the string class's layout are not known, so the status is an
	// enum without enumerators and each string is left as 16 opaque, 8-byte aligned bytes (its size
	// and alignment follow from the PDB field offsets: sName starts at 16 after the 4-byte status).
	// src: PC_PDB_2019 0x1425be300
	class BSEntitlement {
	public:
		enum Status {
		};

		~BSEntitlement();

	private:
		int iEntitlementId;
		int iMappingId;
		Status eStatus;
		uint64_t sName[2];
		uint64_t sDescription[2];
	};
}

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1425c1500
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> BSEntitlementArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x1425c1500
template <>
bool BSEntitlementArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		BSPlatform::BSEntitlement* pItems = static_cast<BSPlatform::BSEntitlement*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~BSEntitlement();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = FUN_141b10ff0(this, aiNewSize, sizeof(BSPlatform::BSEntitlement));
		} else {
			bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BSEntitlement));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_1425c1500

// @f4 0x1425c15f0
namespace f4m_1425c15f0 {
// Imported from msvcp110.dll // src: PDB 1.10.155
namespace std {
    class _Container_base0 {
    public:
        __declspec(dllimport) void _Orphan_all();
    };
}

namespace bnet {
    namespace _impl {
        namespace _detail {
            // bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char>> // src: PDB 1.10.155
            struct FixedString : std::_Container_base0 {
                char* m_first;
                char* m_last;
                char* m_end;
                size_t m_length;
                char m_buffer[64];
            };
        }
    }

    // bnet::AccountQuickCreationInfo // src: PDB 1.10.155
    class AccountQuickCreationInfo {
    public:
        void SetUsername(const char* username);

        unsigned char m_pad00[0x90];
        _impl::_detail::FixedString m_username;
    };
}

// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char>>::Append
void FUN_142594b90(bnet::_impl::_detail::FixedString* self, const char* text);

// Clears the quick-creation account's username string and appends the new one. // src: PDB 1.10.155
void bnet::AccountQuickCreationInfo::SetUsername(const char* username)
{
    _impl::_detail::FixedString* usernameString = &m_username;
    usernameString->m_length = 0;
    usernameString->m_buffer[0] = '\0';
    usernameString->_Orphan_all();
    usernameString->m_last = usernameString->m_first;
    FUN_142594b90(usernameString, username);
}
}   // namespace f4m_1425c15f0

// @f4 0x1425c1660
namespace f4m_1425c1660 {
extern "C" void FUN_141b11260(void* dest, void* src, void* tmp, uint32_t size);

extern "C" void FUN_1425c1660(void* self, uint32_t destIndex, uint32_t srcIndex)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint8_t* dest = base + (static_cast<uint64_t>(destIndex) << 6);
    uint8_t* src = base + (static_cast<uint64_t>(srcIndex) << 6);
    uint8_t tmp[0x40];
    FUN_141b11260(dest, src, tmp, 0x40);
}
}   // namespace f4m_1425c1660

// @f4 0x1425c16a0
namespace f4m_1425c16a0 {
void FUN_141b11260(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls FUN_141b11260 for 0x40-byte items with a one-item scratch buffer on the stack.
void FUN_1425c16a0(void* target, void* source)
{
    char scratch[0x40];
    FUN_141b11260(target, source, scratch, 0x40);
}
}   // namespace f4m_1425c16a0

// @f4 0x1425c16d0
namespace f4m_1425c16d0 {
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
	char pad20[0x8];
};
extern void* DAT_143046088[];

Object* FUN_1425c16d0(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143046088;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1425c16d0

// @f4 0x1425c1750
namespace f4m_1425c1750 {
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
extern void* DAT_143046108[];

Object* FUN_1425c1750(Object* apThis, void* apWhere)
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
	pObject->pVtable = DAT_143046108;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_1425c1750

// @f4 0x1425c17e0
namespace f4m_1425c17e0 {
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
extern void* DAT_1430460c8[];

Object* FUN_1425c17e0(Object* apThis, void* apWhere)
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
	pObject->pVtable = DAT_1430460c8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_1425c17e0

// @f4 0x1425c1870
namespace f4m_1425c1870 {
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
extern void* DAT_143046048[];

Object* FUN_1425c1870(Object* apThis, void* apWhere)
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
	pObject->pVtable = DAT_143046048;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace f4m_1425c1870

// @f4 0x1425c18f0
namespace f4m_1425c18f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fb41d256...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdafb41d256FuncImpl
{
    virtual Lambdafb41d256FuncImpl* _Copy(void* where) = 0;
    virtual Lambdafb41d256FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafb41d256FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdafb41d256FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425c18f0

// @f4 0x1425c1950
namespace f4m_1425c1950 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSBNetAccountManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSEntitlement>&)>>, ...>,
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

struct AccountManagerEntitlementArrayBindFuncImpl
{
    virtual AccountManagerEntitlementArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual AccountManagerEntitlementArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* entitlements) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AccountManagerEntitlementArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void AccountManagerEntitlementArrayBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425c1950

// @f4 0x1425c19b0
namespace f4m_1425c19b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSBNetAccountManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSLegalDocument>&)>>, ...>,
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

struct AccountManagerLegalDocumentArrayBindFuncImpl
{
    virtual AccountManagerLegalDocumentArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual AccountManagerLegalDocumentArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* documents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AccountManagerLegalDocumentArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void AccountManagerLegalDocumentArrayBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425c19b0

// @f4 0x1425c1a10
namespace f4m_1425c1a10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSBNetAccountManager member function, ...>>,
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

struct AccountManagerResultBindFuncImpl
{
    virtual AccountManagerResultBindFuncImpl* _Copy(void* where) = 0;
    virtual AccountManagerResultBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AccountManagerResultBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void AccountManagerResultBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425c1a10

// @f4 0x1425c1a80
namespace f4m_1425c1a80 {
namespace BSPlatform
{
enum BNetResult
{
    BNetResult_Unknown = 0
};
}

struct BSStringT_char
{
    char pad00[8];
};

extern "C" bool FUN_140044040(BSStringT_char* str, const char* value, uint64_t length);

struct LambdaStorage
{
    char pad00[8];
    int* result;
    BSStringT_char* field10;
    BSStringT_char* field18;
};

// src: PC_PDB_2019 0x1425c1a80
void FUN_1425c1a80(LambdaStorage* obj, BSPlatform::BNetResult* _V0, uint64_t* _V1, const char** _V2, const char** _V3)
{
    const char* third = *_V2;
    BSPlatform::BNetResult value = *_V0;
    obj->result;
    const char* fourth = *_V3;
    *obj->result = (int)value;
    if (value == BSPlatform::BNetResult_Unknown)
    {
        FUN_140044040(obj->field10, third, 0);
        FUN_140044040(obj->field18, fourth, 0);
    }
}
}   // namespace f4m_1425c1a80

// @f4 0x1425c1ad0
namespace f4m_1425c1ad0 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void FUN_1425c1ad0(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_1425c1ad0

// @f4 0x1425c1b00
namespace f4m_1425c1b00 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void FUN_1425c1b00(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_1425c1b00

// @f4 0x1425c1b30
namespace f4m_1425c1b30 {
// Call thunk of a std::function holding std::bind(&BSBNetAccountManager::<handler>, manager, _1, _2, resultOut):
// forwards the result code and value to the bound manager.  src: RTTI (the owner's _Func_impl type)

namespace BSPlatform
{
	enum BNetResult
	{
	};

	class BSBNetAccountManager  // src: RTTI
	{
	public:
		uint64_t unk00;  // 00
	};
}

typedef void (BSPlatform::BSBNetAccountManager::*BNetHandler)(BSPlatform::BNetResult, uint64_t, BSPlatform::BNetResult*);

class BoundBNetCall
{
public:
	virtual void Unk00();

	void FUN_1425c1b30(BSPlatform::BNetResult& a_result, uint64_t& a_value);

	BNetHandler handler;                        // 08
	BSPlatform::BNetResult* resultOut;          // 10
	uint64_t unk18;                             // 18
	uint64_t unk20;                             // 20
	BSPlatform::BSBNetAccountManager* manager;  // 28
};

void BoundBNetCall::FUN_1425c1b30(BSPlatform::BNetResult& a_result, uint64_t& a_value)
{
	(manager->*handler)(a_result, a_value, resultOut);
}
}   // namespace f4m_1425c1b30

// @f4 0x1425c1b50
namespace f4m_1425c1b50 {
class NiRefObject {
public:
    bool FUN_1425c1b50();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::FUN_1425c1b50()
{
    return reference == 0;
}
}   // namespace f4m_1425c1b50

// @f4 0x1425c1b60
namespace f4m_1425c1b60 {
class NiRefObject {
public:
    bool FUN_1425c1b60();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::FUN_1425c1b60()
{
    return reference == 0;
}
}   // namespace f4m_1425c1b60

// @f4 0x1425c1b70
namespace f4m_1425c1b70 {
class NiRefObject {
public:
    bool FUN_1425c1b70();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::FUN_1425c1b70()
{
    return reference == 0;
}
}   // namespace f4m_1425c1b70

// @f4 0x1425c1b80
namespace f4m_1425c1b80 {
// Returns the record unchanged; no field is read.
void* FUN_1425c1b80(void* self)
{
    return self;
}
}   // namespace f4m_1425c1b80

// @f4 0x1425c1b90
namespace f4m_1425c1b90 {
void* FUN_1425c1b90(void* value)
{
    return value;
}
}   // namespace f4m_1425c1b90

// @f4 0x1425c1ba0
namespace f4m_1425c1ba0 {
// Returns its argument unchanged.
void* FUN_1425c1ba0(void* object)
{
    return object;
}
}   // namespace f4m_1425c1ba0

// @f4 0x1425c1bb0
namespace f4m_1425c1bb0 {
void* FUN_1425c1bb0(void* value)
{
    return value;
}
}   // namespace f4m_1425c1bb0

// @f4 0x1425c1bc0
namespace f4m_1425c1bc0 {
void* FUN_1425c1bc0(void* value)
{
    return value;
}
}   // namespace f4m_1425c1bc0

// @f4 0x1425c1bd0
namespace f4m_1425c1bd0 {
void* FUN_1425c1bd0(void* value)
{
    return value;
}
}   // namespace f4m_1425c1bd0

// @f4 0x1425c1be0
namespace f4m_1425c1be0 {
// Returns its argument unchanged.
void* FUN_1425c1be0(void* object)
{
    return object;
}
}   // namespace f4m_1425c1be0

// @f4 0x1425c1bf0
namespace f4m_1425c1bf0 {
void* FUN_1425c1bf0(void* value)
{
    return value;
}
}   // namespace f4m_1425c1bf0

// @f4 0x1425c1c00
namespace f4m_1425c1c00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425c1c00(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425c1c00

// @f4 0x1425c1c10
namespace f4m_1425c1c10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425c1c10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425c1c10

// @f4 0x1425c1c20
namespace f4m_1425c1c20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425c1c20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425c1c20

// @f4 0x1425c1c30
namespace f4m_1425c1c30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425c1c30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425c1c30

// @f4 0x1425c1c40
namespace f4m_1425c1c40 {
void* FUN_1425c1c40(void* value)
{
    return value;
}
}   // namespace f4m_1425c1c40

// @f4 0x1425c1c50
namespace f4m_1425c1c50 {
void* FUN_1425c1c50(void* value)
{
    return value;
}
}   // namespace f4m_1425c1c50

// @f4 0x1425c1c60
namespace f4m_1425c1c60 {
void* FUN_1425c1c60(void* value)
{
    return value;
}
}   // namespace f4m_1425c1c60

// @f4 0x1425c1c70
namespace f4m_1425c1c70 {
void* FUN_1425c1c70(void* value)
{
    return value;
}
}   // namespace f4m_1425c1c70

// @f4 0x1425c1c80
namespace f4m_1425c1c80 {
// Returns its argument unchanged.
void* FUN_1425c1c80(void* object)
{
    return object;
}
}   // namespace f4m_1425c1c80

// @f4 0x1425c1c90
namespace f4m_1425c1c90 {
void* FUN_1425c1c90(void* value)
{
    return value;
}
}   // namespace f4m_1425c1c90

// @f4 0x1425c1ca0
namespace f4m_1425c1ca0 {
void* FUN_1425c1ca0(void* value)
{
    return value;
}
}   // namespace f4m_1425c1ca0

// @f4 0x1425c1cb0
namespace f4m_1425c1cb0 {
void* FUN_1425c1cb0(void* value)
{
    return value;
}
}   // namespace f4m_1425c1cb0

// @f4 0x1425c1cc0
namespace f4m_1425c1cc0 {
// Returns its argument unchanged.
void* FUN_1425c1cc0(void* object)
{
    return object;
}
}   // namespace f4m_1425c1cc0

// @f4 0x1425c1cd0
namespace f4m_1425c1cd0 {
void* FUN_1425c1cd0(void* value)
{
    return value;
}
}   // namespace f4m_1425c1cd0

// @f4 0x1425c1ce0
namespace f4m_1425c1ce0 {
void* FUN_1425c1ce0(void* value)
{
    return value;
}
}   // namespace f4m_1425c1ce0

// @f4 0x1425c1cf0
namespace f4m_1425c1cf0 {
// Returns its argument unchanged.
void* FUN_1425c1cf0(void* object)
{
    return object;
}
}   // namespace f4m_1425c1cf0

// @f4 0x1425c1d00
namespace f4m_1425c1d00 {
void* FUN_1425c1d00(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d00

// @f4 0x1425c1d10
namespace f4m_1425c1d10 {
void* FUN_1425c1d10(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d10

// @f4 0x1425c1d20
namespace f4m_1425c1d20 {
void* FUN_1425c1d20(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d20

// @f4 0x1425c1d30
namespace f4m_1425c1d30 {
// Returns its argument unchanged.
void* FUN_1425c1d30(void* object)
{
    return object;
}
}   // namespace f4m_1425c1d30

// @f4 0x1425c1d40
namespace f4m_1425c1d40 {
void* FUN_1425c1d40(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d40

// @f4 0x1425c1d50
namespace f4m_1425c1d50 {
void* FUN_1425c1d50(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d50

// @f4 0x1425c1d60
namespace f4m_1425c1d60 {
void* FUN_1425c1d60(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d60

// @f4 0x1425c1d70
namespace f4m_1425c1d70 {
// Returns its argument unchanged.
void* FUN_1425c1d70(void* object)
{
    return object;
}
}   // namespace f4m_1425c1d70

// @f4 0x1425c1d80
namespace f4m_1425c1d80 {
void* FUN_1425c1d80(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d80

// @f4 0x1425c1d90
namespace f4m_1425c1d90 {
void* FUN_1425c1d90(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d90

// @f4 0x1425c1da0
namespace f4m_1425c1da0 {
// Returns its argument unchanged.
void* FUN_1425c1da0(void* object)
{
    return object;
}
}   // namespace f4m_1425c1da0

// @f4 0x1425c1db0
namespace f4m_1425c1db0 {
void* FUN_1425c1db0(void* value)
{
    return value;
}
}   // namespace f4m_1425c1db0

// @f4 0x1425c1dc0
namespace f4m_1425c1dc0 {
void* FUN_1425c1dc0(void* value)
{
    return value;
}
}   // namespace f4m_1425c1dc0

// @f4 0x1425c1dd0
namespace f4m_1425c1dd0 {
void* FUN_1425c1dd0(void* value)
{
    return value;
}
}   // namespace f4m_1425c1dd0

// @f4 0x1425c1de0
namespace f4m_1425c1de0 {
// Pass-through converter: hands the value back unchanged.
struct IdentityConverter
{
    void* FUN_1425c1de0(void* value) const;
};

// Returns the value as given.
void* IdentityConverter::FUN_1425c1de0(void* value) const
{
    return value;
}
}   // namespace f4m_1425c1de0

// @f4 0x1425c1df0
namespace f4m_1425c1df0 {
struct Buffer
{
    uint32_t* begin;
    uint8_t unknown008[0x8];
    uint32_t* end;
};

uint64_t FUN_1425c1df0(const Buffer* buffer, uint64_t value)
{
    uint64_t capacity = buffer->end - buffer->begin;
    uint64_t half = capacity >> 1;
    uint64_t limit = 0x3fffffffffffffffULL - half;
    if (limit < capacity)
        capacity = 0;
    else
        capacity += half;
    if (capacity < value)
        capacity = value;
    return capacity;
}
}   // namespace f4m_1425c1df0

// @f4 0x1425c1e30
namespace f4m_1425c1e30 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1425c1e30(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1425c1e30

// @f4 0x1425c1e50
namespace f4m_1425c1e50 {
class NiPointer {
public:
    bool FUN_1425c1e50();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_1425c1e50()
{
    return pointer == this;
}
}   // namespace f4m_1425c1e50

// @f4 0x1425c1e60
namespace f4m_1425c1e60 {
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
	char pad20[0x8];
};
extern void* DAT_143046088[];

Object* FUN_1425c1e60(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143046088;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1425c1e60

// @f4 0x1425c1ee0
namespace f4m_1425c1ee0 {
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
extern void* DAT_143046108[];

Object* FUN_1425c1ee0(Object* apThis, void* apWhere)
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
	pObject->pVtable = DAT_143046108;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_1425c1ee0

// @f4 0x1425c1f70
namespace f4m_1425c1f70 {
// Clone of the std::function implementation for the BNetAccountManager legal-document bind.
// src: RTTI (vftable ??_7?$_Func_impl@U?$_Callable_obj@V?$_Bind@...@6B@).

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430460c8;

void FUN_141b0f450(void* a, void* b);
void* FUN_141b0efd0(void* a, uint32_t size, uint32_t b, uint32_t c);

struct FuncImpl {
    void* vtable;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
};

FuncImpl* FUN_1425c1f70(FuncImpl* self, FuncImpl* dest) {
    if (!dest) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x48, 0, 0);
        if (!dest) std::_Xbad_alloc();
    }
    dest->vtable = &DAT_1430460c8;
    dest->f08 = self->f08;
    dest->f10 = self->f10;
    dest->f18 = self->f18;
    dest->f38 = self->f38;
    return dest;
}
}   // namespace f4m_1425c1f70
