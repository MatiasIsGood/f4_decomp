// src/f4staging/f4blk_142580000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <utility>

// @f4 0x14258d110
namespace f4m_14258d110 {
extern "C" extern const void* DAT_14303b858[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_14258c4f0(Obj* self, Obj* other);

Obj* FUN_14258d110(Obj* self, Obj* other) {
    FUN_14258c4f0(self, other);
    self->vptr = DAT_14303b858;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_14258d110

// @f4 0x14258d160
namespace f4m_14258d160 {
extern "C" {
extern const unsigned char DAT_14303b6e0[];
extern const unsigned char DAT_14303b718[];
}

// Move constructor of the mod-list callback bind.  // src: PDB 1.10.155
struct TransferredData {
    void* m_ptr;
    void* m_deleter;
};

struct PointerField {
    void* value;
};

struct CallbackBindObject {
    const unsigned char* vftable;          // 0x000
    uint64_t m_operationId;                // 0x008
    uint8_t m_dataSet;                     // 0x010
    char pad011[7];                        // 0x011
    void* m_dataPtr;                       // 0x018
    void* m_dataDeleter;                   // 0x020
    void* m_error;                         // 0x028
    int32_t m_status;                      // 0x030
    int32_t m_code;                        // 0x034
    char pad038[8];                        // 0x038
    uint64_t m_serverMessageLength;        // 0x040
    char m_serverMessageBuffer[1];         // 0x048
    char pad049[0x207];                    // 0x049
    uint64_t m_additionalInformationLength; // 0x250
    char m_additionalInformationBuffer[1];  // 0x258
    char pad259[0x1FF];                    // 0x259
    void* m_listener;                      // 0x458
    void* m_fct;                           // 0x460
};

CallbackBindObject* FUN_14258d160(CallbackBindObject* thisObject, CallbackBindObject* other)
{
    thisObject->vftable = DAT_14303b6e0;
    thisObject->m_operationId = other->m_operationId;
    thisObject->m_dataSet = other->m_dataSet;
    thisObject->m_dataPtr = other->m_dataPtr;
    thisObject->m_dataDeleter = other->m_dataDeleter;
    TransferredData* movedData = reinterpret_cast<TransferredData*>(&other->m_dataPtr);
    movedData->m_ptr = nullptr;
    movedData->m_deleter = nullptr;
    PointerField* errorDst = reinterpret_cast<PointerField*>(&thisObject->m_error);
    PointerField* errorSrc = reinterpret_cast<PointerField*>(&other->m_error);
    errorDst->value = errorSrc->value;
    thisObject->m_status = -1;
    thisObject->m_code = -1;
    thisObject->m_serverMessageLength = 0;
    thisObject->m_serverMessageBuffer[0] = 0;
    thisObject->m_additionalInformationLength = 0;
    thisObject->m_additionalInformationBuffer[0] = 0;
    thisObject->vftable = DAT_14303b718;
    thisObject->m_listener = other->m_listener;
    thisObject->m_fct = other->m_fct;
    return thisObject;
}
}   // namespace f4m_14258d160

// @f4 0x14258d1f0
namespace f4m_14258d1f0 {
namespace BSPlatform {
    class BSModsManager {
    };
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

namespace _impl {
    template <class T>
    class StdAllocator {
    };

    template <class T, int N, bool Inline, class Alloc>
    class FixedVector {
    };
}

template <class T>
class UniquePtr {
};

// Request handle slot, invalid until a request is issued.
struct RequestHandle {
    RequestHandle() : value(-1) {}
    int64_t value;
};

// Pending HTTP result storage shared by every bound callback.
template <class Result, class Info>
class Callback {
public:
    Callback() : unk08(-1), unk10(false), unk18(0), unk20(0), unk28(0),
                 unk40(0), unk48(false), unk250(0), unk258(false) {}
    virtual void Invoke();

    int64_t unk08;
    bool unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    RequestHandle unk30;
    uint64_t unk38;
    uint64_t unk40;
    bool unk48;
    uint8_t unk49[0x250 - 0x49];
    uint64_t unk250;
    bool unk258;
    uint8_t unk259[0x458 - 0x259];
};

// Binds a Callback to an owner object and one of its member handlers.
template <class Base, class Owner>
class CallbackBind : public Base {
public:
    typedef void (Owner::*Handler)();

    CallbackBind(Owner* owner, Handler handler) : owner(owner), handler(handler) {}
    virtual void Invoke();

    Owner* owner;
    Handler handler;
};

} // namespace bnet

// src: RTTI
template bnet::CallbackBind<
    bnet::Callback<
        bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, true,
                                                 bnet::_impl::StdAllocator<bnet::UgcContent> > >,
        bnet::HttpResponseInfo>,
    BSPlatform::BSModsManager>::CallbackBind(BSPlatform::BSModsManager* owner,
                                             void (BSPlatform::BSModsManager::*handler)());
}   // namespace f4m_14258d1f0

// @f4 0x14258d250
namespace f4m_14258d250 {
extern "C" extern const void* DAT_14303b718[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_14258c640(Obj* self, Obj* other);

Obj* FUN_14258d250(Obj* self, Obj* other) {
    FUN_14258c640(self, other);
    self->vptr = DAT_14303b718;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_14258d250

// @f4 0x14258d390
namespace f4m_14258d390 {
extern "C" extern const void* DAT_14303b510[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_14258c790(Obj* self, Obj* other);

Obj* FUN_14258d390(Obj* self, Obj* other) {
    FUN_14258c790(self, other);
    self->vptr = DAT_14303b510;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_14258d390

// @f4 0x14258d4d0
namespace f4m_14258d4d0 {
class BSPlatform_BSModsManager_dummy;
namespace BSPlatform { class BSModsManager; }

namespace bnet {

class UgcChunkUploadResult;
class HttpResponseInfo;
template <class T> class UniquePtr;
template <class R, class A> class Callback;

class CallbackBase_FUN_14258c8e0
{
public:
    CallbackBase_FUN_14258c8e0(const CallbackBase_FUN_14258c8e0& other) throw();
    virtual ~CallbackBase_FUN_14258c8e0();
};

template <class C, class T>
class CallbackBind : public CallbackBase_FUN_14258c8e0
{
public:
    CallbackBind(const CallbackBind& other) throw()
        : CallbackBase_FUN_14258c8e0(other), object(other.object), method(other.method)
    {
    }
    virtual ~CallbackBind() {}

    char pad[0x450];
    uint64_t object;     // 0x458 (approx)
    uint64_t method;
};

template class CallbackBind<Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo>, BSPlatform::BSModsManager>;

}
}   // namespace f4m_14258d4d0

// @f4 0x14258d610
namespace f4m_14258d610 {
extern "C" extern const void* DAT_14303b3b8[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_14258ca30(Obj* self, Obj* other);

Obj* FUN_14258d610(Obj* self, Obj* other) {
    FUN_14258ca30(self, other);
    self->vptr = DAT_14303b3b8;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_14258d610

// @f4 0x14258d750
namespace f4m_14258d750 {
// vtable of bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>, bnet::HttpResponseInfo>,
// BSPlatform::BSModsManager>
extern const void* const DAT_14303b2a8;

// bnet::CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>
struct UgcCreationModsManagerCallbackBind {
    const void* vtable;
    uint8_t callback[0x450];
    void* target;   // 458
    void* function; // 460
};

void FUN_14258cb80(UgcCreationModsManagerCallbackBind* bind, const UgcCreationModsManagerCallbackBind* other);

// src: RTTI (bnet::CallbackBind<..., BSPlatform::BSModsManager> copy constructor)
UgcCreationModsManagerCallbackBind* FUN_14258d750(UgcCreationModsManagerCallbackBind* bind,
                                                  const UgcCreationModsManagerCallbackBind* other)
{
    FUN_14258cb80(bind, other);
    bind->vtable = &DAT_14303b2a8;
    bind->target = other->target;
    bind->function = other->function;
    return bind;
}
}   // namespace f4m_14258d750

// @f4 0x14258d890
namespace f4m_14258d890 {
struct ModsManager {};
struct CategoryCallback;
typedef void (ModsManager::*CategoryHandler)();

struct CategoryCallbackDispatch;
extern const CategoryCallbackDispatch DAT_14303b7b8;

struct CategoryCallbackState
{
    const CategoryCallbackDispatch* dispatch;
    uint8_t requestAndResponseState[0x450];
};

struct CategoryCallback
{
    CategoryCallbackState state;
    ModsManager* manager;
    CategoryHandler handler;

    CategoryCallback* FUN_14258d890(const CategoryCallback& source);
};

void FUN_14258ccd0(CategoryCallbackState* state, const CategoryCallbackState& source);

CategoryCallback* CategoryCallback::FUN_14258d890(const CategoryCallback& source)
{
    FUN_14258ccd0(&state, source.state);
    state.dispatch = &DAT_14303b7b8;
    manager = source.manager;
    handler = source.handler;
    return this;
}
}   // namespace f4m_14258d890

// @f4 0x14258d9d0
namespace f4m_14258d9d0 {
extern "C" extern const void* DAT_14303b640[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_14258ce20(Obj* self, Obj* other);

Obj* FUN_14258d9d0(Obj* self, Obj* other) {
    FUN_14258ce20(self, other);
    self->vptr = DAT_14303b640;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_14258d9d0

// @f4 0x14258da20
namespace f4m_14258da20 {
// src: PC_PDB_2019 0x14258da20
// bnet::_impl::FixedString<256,1,1,StdAllocator<char>> default constructor.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString() {}

	unsigned long long fourth;
	unsigned char flag;
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString();
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<256, 1, 1, StdAllocator<char> >;

}
}
}   // namespace f4m_14258da20

// @f4 0x14258da60
namespace f4m_14258da60 {
// src: PC_PDB_2019 0x14258da60

extern "C" void (*DAT_142c176f8)(void* self);

namespace bnet {
namespace _impl {

template <class T> struct StdAllocator {};

struct Destructible { ~Destructible(); };
struct FixedStringBase
{
    void* m_data;
    void* m_end;
    void* m_capacity;
    void* m_alloc;
    unsigned char m_flag;
    Destructible m_dtor;
};

template <unsigned N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString();
    FixedStringBase m_base;
    char m_buffer[N];
};

} }

bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString()
{
    m_base.m_data = 0;
    m_base.m_end = 0;
    m_base.m_capacity = 0;
    m_base.m_alloc = 0;
    m_base.m_flag = 0;
    DAT_142c176f8(this);
    m_base.m_end = m_base.m_data;
}
}   // namespace f4m_14258da60

// @f4 0x14258daa0
namespace f4m_14258daa0 {
// src: PC_PDB_2019 0x14258daa0

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:

	unsigned long long fourth;
	unsigned char flag;
};

}

extern void FUN_142594780(void *self, const char *s);

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString(const char *ptr);
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString(const char *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	FUN_142594780(this, ptr);
}

template FixedString<512, 1, 0, StdAllocator<char> >::FixedString(const char *);

}
}
}   // namespace f4m_14258daa0

// @f4 0x14258db00
namespace f4m_14258db00 {
namespace std
{
	struct __declspec(dllimport) _Container_base0
	{
		void _Orphan_all();
	};
}

namespace bnet
{
	namespace _impl
	{
		template <class T> class StdAllocator {};

		// Stand-in for std::vector<T, Alloc> as built with this allocator.
		template <class T, class Alloc>
		class StdVector : public std::_Container_base0
		{
		public:
			StdVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
			~StdVector();
			void clear()
			{
				this->_Orphan_all();
				_Mylast = _Myfirst;
			}

			T* _Myfirst;
			T* _Mylast;
			T* _Myend;
		};

		template <int N, int A, int B, class Alloc>
		class FixedString
		{
		public:
			FixedString();

			StdVector<char, Alloc> m_buffer;  // 00
			const char* m_external;             // 18
			bool m_flag;                        // 20
		};

		// src: PC_PDB_2019 0x14258db00
		template <>
		FixedString<512, 1, 0, StdAllocator<char> >::FixedString() : m_external(0), m_flag(false)
		{
			m_buffer.clear();
		}
	}
}
}   // namespace f4m_14258db00

// @f4 0x14258db40
namespace f4m_14258db40 {
// src: PC_PDB_2019 0x14258db40

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:

	unsigned long long fourth;
	unsigned char flag;
};

}

extern void FUN_142594930(void *self, const char *s);

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString(const char *ptr);
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString(const char *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	FUN_142594930(this, ptr);
}

template FixedString<50, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}   // namespace f4m_14258db40

// @f4 0x14258dba0
namespace f4m_14258dba0 {
void FUN_14258dec0(void* apThis);

void* FUN_14258dba0(void* apThis)
{
	FUN_14258dec0(apThis);
	return apThis;
}
}   // namespace f4m_14258dba0

// @f4 0x14258dbc0
namespace f4m_14258dbc0 {
// src: PC_PDB_2019 0x14258dbc0

namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet { namespace _impl {

template<class T>
class StdAllocator;

template<int N, int A, int B, class Alloc>
class FixedString;

namespace _detail {

template<class T, int N, int A, int B, class Alloc>
class FixedString : public std::_Container_base0
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    T* m_begin;
    T* m_end;
    T* m_end_storage;
    void* m_alloc;
    T m_buffer[N];

    void Append(const T* ptr);

public:
    FixedString()
        : m_begin(0), m_end(0), m_end_storage(0), m_alloc(0)
    {
        m_buffer[0] = 0;
    }

    void clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    ~FixedString();
};

}

template<int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(const char* ptr);
};

}}

bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >::
FixedString(const char* ptr)
{
    this->clear();
    this->Append(ptr);
}
}   // namespace f4m_14258dbc0

// @f4 0x14258dc20
namespace f4m_14258dc20 {
// src: PC_PDB_2019 0x14258dc20
// bnet::_impl FixedString default constructor (N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString() {}

	unsigned long long fourth;
	unsigned char flag;
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString();
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<96, 1, 1, StdAllocator<char> >;

}
}
}   // namespace f4m_14258dc20

// @f4 0x14258dc60
namespace f4m_14258dc60 {
// src: PC_PDB_2019 0x14258dc60
// bnet::_impl FixedString default constructor (N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocatorB {
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString() {}

	unsigned long long fourth;
	unsigned char flag;
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString();
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<96, 1, 1, StdAllocatorB<char> >;

}
}
}   // namespace f4m_14258dc60

// @f4 0x14258dca0
namespace f4m_14258dca0 {
// src: PC_PDB_2019 0x14258dca0

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:

	unsigned long long fourth;
	unsigned char flag;
};

}

extern void FUN_142594df0(void *self, const char *s);

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString(const char *ptr);
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString(const char *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	FUN_142594df0(this, ptr);
}

template FixedString<128, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}   // namespace f4m_14258dca0

// @f4 0x14258dd00
namespace f4m_14258dd00 {
namespace std {

// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};

}  // namespace std

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
struct DynamicBuffer : std::_Container_base0
{
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

// src: PC_PDB_2019 0x14258dd00
class FixedString
{
public:
    DynamicBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[10];

    FixedString();
};

FixedString::FixedString() try
{
    m_dynamicBuffer._Myfirst = nullptr;
    m_dynamicBuffer._Mylast = nullptr;
    m_dynamicBuffer._Myend = nullptr;
    m_length = 0;
    m_buffer[0] = 0;
    m_dynamicBuffer._Orphan_all();
    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
}
catch (...)
{
    m_length = 1;
}

}  // namespace _impl
}  // namespace bnet
}   // namespace f4m_14258dd00

// @f4 0x14258dd40
namespace f4m_14258dd40 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x14258dd40
// bnet::_impl::FixedString_14258dd40<256,1,1,StdAllocator<char>> default constructor.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString_14258dd40 : public std::_Container_base0 {
public:
	FixedString_14258dd40() {}
	~FixedString_14258dd40();

	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
	unsigned long long fourth;
	unsigned char flag;
};

}

template <int N, int A, int B, class Alloc>
class FixedString_14258dd40 : public _detail::FixedString_14258dd40<char, N, A, B, Alloc> {
public:
	FixedString_14258dd40();
};

template <int N, int A, int B, class Alloc>
FixedString_14258dd40<N, A, B, Alloc>::FixedString_14258dd40()
{
	this->first = 0;
	this->second = 0;
	this->third = 0;
	this->fourth = 0;
	this->flag = 0;
	this->_Orphan_all();
	this->second = this->first;
}

template class FixedString_14258dd40<256, 1, 1, StdAllocator<char> >;

}
}
}   // namespace f4m_14258dd40

// @f4 0x14258dd80
namespace f4m_14258dd80 {
// src: PC_PDB_2019 0x14258dd80
// bnet::_impl FixedString default constructor (base class, N=256): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 256, 1, 1, StdAllocator<char> >;

}
}
}
}   // namespace f4m_14258dd80

// @f4 0x14258ddc0
namespace f4m_14258ddc0 {
// src: PC_PDB_2019 0x14258ddc0

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void FUN_142594780(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	FUN_142594780(this, ptr);
}

template FixedString<char, 512, 1, 0, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_14258ddc0

// @f4 0x14258de20
namespace f4m_14258de20 {
// src: PC_PDB_2019 0x14258de20
// bnet::_impl FixedString default constructor (base class, N=512): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 512, 1, 0, StdAllocator<char> >;

}
}
}
}   // namespace f4m_14258de20

// @f4 0x14258de60
namespace f4m_14258de60 {
// src: PC_PDB_2019 0x14258de60

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void FUN_142594930(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	FUN_142594930(this, ptr);
}

template FixedString<char, 50, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_14258de60

// @f4 0x14258dec0
namespace f4m_14258dec0 {
// src: PC_PDB_2019 0x14258dec0
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> > move constructor.

namespace bnet {
namespace _impl {

template <typename T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <typename U>
    struct rebind {
        typedef StdAllocator<U> other;
    };
    StdAllocator() throw() {}
    StdAllocator(const StdAllocator&) throw() {}
    template <typename U>
    StdAllocator(const StdAllocator<U>&) throw() {}
    pointer allocate(size_type count) {
        return static_cast<pointer>(::operator new(count * sizeof(T)));
    }
    void deallocate(pointer p, size_type) { ::operator delete(p); }
    void construct(pointer p, const T& value) { new (p) T(value); }
    void destroy(pointer p) { p->~T(); }
    size_type max_size() const throw() {
        return static_cast<size_type>(-1) / sizeof(T);
    }
    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }
    template <typename U>
    bool operator==(const StdAllocator<U>&) const { return true; }
    template <typename U>
    bool operator!=(const StdAllocator<U>&) const { return false; }
};

namespace _detail {

// The iterator-orphan hook the placement containers call before they release their storage.
extern "C" void (*const DAT_142c176f8)(void*);

template <typename T, int N, bool DynamicCopy, bool DynamicMove, typename Allocator>
class FixedString {
public:
    FixedString(FixedString&& other);

private:
    void Append(const T* data, size_t length);

    std::vector<T, Allocator> m_dynamicBuffer;
    size_t m_length;
    T m_buffer[N];
};

template <typename T, int N, bool DynamicCopy, bool DynamicMove, typename Allocator>
FixedString<T, N, DynamicCopy, DynamicMove, Allocator>::FixedString(FixedString&& other)
    : m_dynamicBuffer()
    , m_length(0)
{
    m_buffer[0] = 0;
    DAT_142c176f8(&m_dynamicBuffer);
    m_dynamicBuffer.clear();
    if (other.m_dynamicBuffer.capacity() != 0) {
        m_dynamicBuffer = std::move(other.m_dynamicBuffer);
        m_length = other.m_length;
    } else {
        Append(other.m_buffer, other.m_length);
    }
    other.m_length = 0;
    other.m_buffer[0] = 0;
    DAT_142c176f8(&other.m_dynamicBuffer);
    other.m_dynamicBuffer.clear();
}

} // namespace _detail
} // namespace _impl
} // namespace bnet

template bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> >::FixedString(
    bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> >&&);
}   // namespace f4m_14258dec0

// @f4 0x14258df60
namespace f4m_14258df60 {
// src: PC_PDB_2019 0x14258df60

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void FUN_142594b90(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	FUN_142594b90(this, ptr);
}

template FixedString<char, 64, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_14258df60

// @f4 0x14258dfc0
namespace f4m_14258dfc0 {
// src: PC_PDB_2019 0x14258dfc0
// bnet::_impl FixedString default constructor (base class, N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 96, 1, 1, StdAllocator<char> >;

}
}
}
}   // namespace f4m_14258dfc0
