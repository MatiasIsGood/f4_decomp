// src/f4staging/f4blk_142590000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>

// @f4 0x142590050
namespace f4m_142590050 {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

namespace bnet { namespace _impl {

class AsyncOperation;
template <class T, class E> class Observable;

template <class T>
class Observer
{
public:
    ~Observer() { Release(); }
    void Release();
    void* pSubject;
};

} }

namespace bnet { enum BNetError { kNoError = 0 }; }

namespace BSPlatform {

enum BNetResult { kResultOk = 0 };

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase() {}
    virtual void Dispatch();

    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > observer;    // 0x08
    char pad10[0x30 - 0x10];
    BSFixedString name;                                                                                         // 0x30
    char pad38[8];
};

template <class F>
class __declspec(novtable) BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();

    F callback;                 // 0x40
};

// src: PC_PDB_2019 0x142590050
template <class F>
BSAsyncRequest<F>::~BSAsyncRequest()
{
}

template class BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >;

}
}   // namespace f4m_142590050

// @f4 0x1425900d0
namespace f4m_1425900d0 {
// src: placeholder name FUN_1425900d0 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425900d0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void FUN_142597100(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { FUN_142597100(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

extern void *DAT_14303b1d0;

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    void *vtable;
    ~BSAsyncRequestBase() { vtable = &DAT_14303b1d0; }
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void FUN_1425900d0(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425900d0

// @f4 0x142590150
namespace f4m_142590150 {
// src: placeholder name FUN_142590150 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x142590150)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void FUN_142597100(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { FUN_142597100(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

extern void *DAT_14303b1d0;

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    void *vtable;
    ~BSAsyncRequestBase() { vtable = &DAT_14303b1d0; }
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void FUN_142590150(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_142590150

// @f4 0x1425901d0
namespace f4m_1425901d0 {
// src: placeholder name FUN_1425901d0 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425901d0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void FUN_142597100(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { FUN_142597100(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

extern void *DAT_14303b1d0;

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    void *vtable;
    ~BSAsyncRequestBase() { vtable = &DAT_14303b1d0; }
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void FUN_1425901d0(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425901d0

// @f4 0x142590250
namespace f4m_142590250 {
// src: placeholder name FUN_142590250 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x142590250)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void FUN_142597100(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { FUN_142597100(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

extern void *DAT_14303b1d0;

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    void *vtable;
    ~BSAsyncRequestBase() { vtable = &DAT_14303b1d0; }
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void FUN_142590250(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_142590250

// @f4 0x1425902e0
namespace f4m_1425902e0 {
extern "C" {
    extern void* DAT_14303b820;
    extern void* DAT_143038348;
}

struct CallbackBase_1425902e0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425902e0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425902e0 : public CallbackBase_1425902e0 {
    ~Callback_1425902e0();
};

// src: PC_PDB_2019 0x1425902e0
Callback_1425902e0::~Callback_1425902e0() {
    vftable = &DAT_14303b820;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425902e0

// @f4 0x142590330
namespace f4m_142590330 {
extern "C" {
    extern void* DAT_14303b6e0;
    extern void* DAT_143038348;
}

struct CallbackBase_142590330 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142590330() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142590330 : public CallbackBase_142590330 {
    ~Callback_142590330();
};

// src: PC_PDB_2019 0x142590330
Callback_142590330::~Callback_142590330() {
    vftable = &DAT_14303b6e0;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590330

// @f4 0x142590380
namespace f4m_142590380 {
extern "C" {
    extern void* DAT_14303b4d8;
    extern void* DAT_143038348;
}

struct CallbackBase_142590380 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142590380() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142590380 : public CallbackBase_142590380 {
    ~Callback_142590380();
};

// src: PC_PDB_2019 0x142590380
Callback_142590380::~Callback_142590380() {
    vftable = &DAT_14303b4d8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590380

// @f4 0x1425903d0
namespace f4m_1425903d0 {
extern "C" {
    extern void* DAT_14303b438;
    extern void* DAT_143038348;
}

struct CallbackBase_1425903d0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425903d0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425903d0 : public CallbackBase_1425903d0 {
    ~Callback_1425903d0();
};

// src: PC_PDB_2019 0x1425903d0
Callback_1425903d0::~Callback_1425903d0() {
    vftable = &DAT_14303b438;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425903d0

// @f4 0x142590420
namespace f4m_142590420 {
extern "C" {
    extern void* DAT_14303b380;
    extern void* DAT_143038348;
}

struct CallbackBase_142590420 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142590420() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142590420 : public CallbackBase_142590420 {
    ~Callback_142590420();
};

// src: PC_PDB_2019 0x142590420
Callback_142590420::~Callback_142590420() {
    vftable = &DAT_14303b380;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590420

// @f4 0x142590470
namespace f4m_142590470 {
extern "C" {
    extern void* DAT_14303b270;
    extern void* DAT_143038348;
}

struct CallbackBase_142590470 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142590470() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142590470 : public CallbackBase_142590470 {
    ~Callback_142590470();
};

// src: PC_PDB_2019 0x142590470
Callback_142590470::~Callback_142590470() {
    vftable = &DAT_14303b270;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590470

// @f4 0x1425904c0
namespace f4m_1425904c0 {
extern "C" {
    extern void* DAT_14303b780;
    extern void* DAT_143038348;
}

struct CallbackBase_1425904c0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425904c0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425904c0 : public CallbackBase_1425904c0 {
    ~Callback_1425904c0();
};

// src: PC_PDB_2019 0x1425904c0
Callback_1425904c0::~Callback_1425904c0() {
    vftable = &DAT_14303b780;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425904c0

// @f4 0x142590510
namespace f4m_142590510 {
extern "C" {
    extern void* DAT_14303b608;
    extern void* DAT_143038348;
}

struct CallbackBase_142590510 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142590510() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142590510 : public CallbackBase_142590510 {
    ~Callback_142590510();
};

// src: PC_PDB_2019 0x142590510
Callback_142590510::~Callback_142590510() {
    vftable = &DAT_14303b608;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590510

// @f4 0x142590560
namespace f4m_142590560 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_142590560(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_142590560

// @f4 0x142590570
namespace f4m_142590570 {
extern "C" {
    extern void* DAT_14303b820;
    extern void* DAT_143038348;
}

struct CallbackBase_142590570 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142590570() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142590570 : public CallbackBase_142590570 {
    ~Callback_142590570();
};

// src: PC_PDB_2019 0x142590570
Callback_142590570::~Callback_142590570() {
    vftable = &DAT_14303b820;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590570

// @f4 0x1425905c0
namespace f4m_1425905c0 {
extern "C" {
    extern void* DAT_14303b6e0;
    extern void* DAT_143038348;
}

struct CallbackBase_1425905c0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425905c0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425905c0 : public CallbackBase_1425905c0 {
    ~Callback_1425905c0();
};

// src: PC_PDB_2019 0x1425905c0
Callback_1425905c0::~Callback_1425905c0() {
    vftable = &DAT_14303b6e0;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425905c0

// @f4 0x142590610
namespace f4m_142590610 {
extern "C" {
    extern void* DAT_14303b4d8;
    extern void* DAT_143038348;
}

struct CallbackBase_142590610 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142590610() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142590610 : public CallbackBase_142590610 {
    ~Callback_142590610();
};

// src: PC_PDB_2019 0x142590610
Callback_142590610::~Callback_142590610() {
    vftable = &DAT_14303b4d8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590610

// @f4 0x142590660
namespace f4m_142590660 {
extern "C" {
    extern void* DAT_14303b438;
    extern void* DAT_143038348;
}

struct CallbackBase_142590660 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142590660() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142590660 : public CallbackBase_142590660 {
    ~Callback_142590660();
};

// src: PC_PDB_2019 0x142590660
Callback_142590660::~Callback_142590660() {
    vftable = &DAT_14303b438;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590660

// @f4 0x1425906b0
namespace f4m_1425906b0 {
extern "C" {
    extern void* DAT_14303b380;
    extern void* DAT_143038348;
}

struct CallbackBase_1425906b0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425906b0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425906b0 : public CallbackBase_1425906b0 {
    ~Callback_1425906b0();
};

// src: PC_PDB_2019 0x1425906b0
Callback_1425906b0::~Callback_1425906b0() {
    vftable = &DAT_14303b380;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425906b0

// @f4 0x142590700
namespace f4m_142590700 {
extern "C" {
    extern void* DAT_14303b270;
    extern void* DAT_143038348;
}

struct CallbackBase_142590700 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142590700() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142590700 : public CallbackBase_142590700 {
    ~Callback_142590700();
};

// src: PC_PDB_2019 0x142590700
Callback_142590700::~Callback_142590700() {
    vftable = &DAT_14303b270;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590700

// @f4 0x142590750
namespace f4m_142590750 {
extern "C" {
    extern void* DAT_14303b780;
    extern void* DAT_143038348;
}

struct CallbackBase_142590750 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142590750() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142590750 : public CallbackBase_142590750 {
    ~Callback_142590750();
};

// src: PC_PDB_2019 0x142590750
Callback_142590750::~Callback_142590750() {
    vftable = &DAT_14303b780;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590750

// @f4 0x1425907a0
namespace f4m_1425907a0 {
extern "C" {
    extern void* DAT_14303b608;
    extern void* DAT_143038348;
}

struct CallbackBase_1425907a0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425907a0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425907a0 : public CallbackBase_1425907a0 {
    ~Callback_1425907a0();
};

// src: PC_PDB_2019 0x1425907a0
Callback_1425907a0::~Callback_1425907a0() {
    vftable = &DAT_14303b608;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425907a0

// @f4 0x1425907f0
namespace f4m_1425907f0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_1425907f0(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425907f0

// @f4 0x142590830
namespace f4m_142590830 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_142590830(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590830

// @f4 0x142590870
namespace f4m_142590870 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_142590870(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590870

// @f4 0x1425908b0
namespace f4m_1425908b0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_1425908b0(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425908b0

// @f4 0x1425908f0
namespace f4m_1425908f0 {
// std::vector storage tidy with the module's allocator: when it owns a buffer, orphans its iterators, frees the
// buffer through the module's free hook and leaves the vector empty.

namespace std
{
	// The C++ runtime's container base as the game links it: _Orphan_all comes from the runtime DLL.
	struct __declspec(dllimport) _Container_base0
	{
		void _Orphan_all();
	};
}

extern void (*DAT_1465a34c0)(void* a_memory);  // free hook

struct HookedVector : std::_Container_base0
{
	void FUN_1425908f0();

	void* first;  // 00
	void* last;   // 08
	void* end;    // 10
};

void HookedVector::FUN_1425908f0()
{
	if (first) {
		_Orphan_all();
		DAT_1465a34c0(first);
		first = 0;
		last = 0;
		end = 0;
	}
}
}   // namespace f4m_1425908f0

// @f4 0x142590930
namespace f4m_142590930 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_142590930(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590930

// @f4 0x142590970
namespace f4m_142590970 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_142590970(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590970

// @f4 0x1425909b0
namespace f4m_1425909b0 {
// src: MSVC STL RTTI / import table: _Container_base0::_Orphan_all is reached via the import address table.
namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

// src: data reference in the executable (DAT_1465a34c0): the global deallocator entry point.
typedef void (*Deallocator)(void*);
extern "C" extern Deallocator DAT_1465a34c0;

// A three-pointer owning container.  src: field offsets in the disassembly.
struct Container : std::_Container_base0 {
    void* first;
    void* last;
    void* end;

    void FUN_1425909b0();
};

void Container::FUN_1425909b0() {
    if (first) {
        _Orphan_all();
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1425909b0

// @f4 0x1425909f0
namespace f4m_1425909f0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_1425909f0(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425909f0

// @f4 0x142590a30
namespace f4m_142590a30 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_142590a30(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590a30

// @f4 0x142590a70
namespace f4m_142590a70 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_142590a70(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590a70

// @f4 0x142590ab0
namespace f4m_142590ab0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_142590ab0(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590ab0

// @f4 0x142590af0
namespace f4m_142590af0 {
namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

struct PointerVectorStorage : std::_Container_base0
{
    void* begin;
    void* end;
    void* capacityEnd;
};

extern void (*DAT_1465a34c0)(void* memory);

// src: reasoned name; releases a vector allocation and resets its three storage pointers.
void ReleasePointerVectorStorage(PointerVectorStorage* vector)
{
    if (vector->begin) {
        vector->_Orphan_all();
        DAT_1465a34c0(vector->begin);
        vector->begin = 0;
        vector->end = 0;
        vector->capacityEnd = 0;
    }
}
}   // namespace f4m_142590af0

// @f4 0x142590b30
namespace f4m_142590b30 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_142590b30(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590b30

// @f4 0x142590b70
namespace f4m_142590b70 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_142590b70(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590b70

// @f4 0x142590bb0
namespace f4m_142590bb0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_142590bb0(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590bb0

// @f4 0x142590bf0
namespace f4m_142590bf0 {
// src: PC_PDB_2019 0x142590bf0
// bnet::_impl::FixedVector<FixedString<10>,16>::~FixedVector

extern void (*DAT_1465a34c0)(void* apMemory);

namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };
}

typedef std::_Container_base0 ContainerBase;

struct FixedStringElement;

void FUN_142597d30(void* apAllocator, FixedStringElement* apFirst, FixedStringElement* apLast);

struct StringVectorBase : ContainerBase
{
    FixedStringElement* pFirst;
    FixedStringElement* pLast;
    FixedStringElement* pEnd;

    void FUN_142599a70();

    ~StringVectorBase()
    {
        if (pFirst)
        {
            _Orphan_all();
            FUN_142597d30(this, pFirst, pLast);
            DAT_1465a34c0(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }
};

struct FixedStringVector : StringVectorBase
{
    uint64_t m_size;
    unsigned char m_buffer[768];

    void FUN_142595c20();

    ~FixedStringVector();
};

FixedStringVector::~FixedStringVector()
{
    if (pFirst == pLast)
        FUN_142595c20();
    else
        FUN_142599a70();
    m_size = 0;
}
}   // namespace f4m_142590bf0

// @f4 0x142590c70
namespace f4m_142590c70 {
struct Container_142590c70 {
    void* begin;     
    void* end;       
    void* capacity;  
    void* unk18;     
};

extern "C" void FUN_142595c90(Container_142590c70* container);
extern "C" void FUN_142599b00(Container_142590c70* container);
extern "C" void FUN_142597da0(Container_142590c70* container, void* begin, void* end);

extern "C" __declspec(dllimport) void DAT_142c176f8(void* container);
extern "C" __declspec(dllimport) void DAT_1465a34c0(void* ptr);

void FUN_142590c70(Container_142590c70* container) try
{
    if (container->begin == container->end)
        FUN_142595c90(container);
    else
        FUN_142599b00(container);

    container->unk18 = 0;

    if (container->begin != 0) {
        DAT_142c176f8(container);
        FUN_142597da0(container, container->begin, container->end);
        DAT_1465a34c0(container->begin);
        container->begin = 0;
        container->end = 0;
        container->capacity = 0;
    }
}
catch (...)
{
    container->unk18 = 0;
}
}   // namespace f4m_142590c70

// @f4 0x142590cf0
namespace f4m_142590cf0 {
// src: PC_PDB_2019 0x142590cf0

extern void (*DAT_1465a34c0)(void*);

struct Elem_142597e10;
void DestroyRange_142597e10(void* alloc, Elem_142597e10* first, Elem_142597e10* last);

namespace std {

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

template <class T, class Alloc>
class vector : public _Container_base0 {
public:
    T* first;
    T* last;
    T* end;

    void clear();

    ~vector() {
        if (first) {
            _Orphan_all();
            DestroyRange_142597e10(
                this,
                reinterpret_cast<Elem_142597e10*>(first),
                reinterpret_cast<Elem_142597e10*>(last));
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

template <size_t N, int A, int B, class Alloc>
class FixedString {
public:
    uint8_t storage[0x60];
};

template <class T, size_t N, int A, class Alloc>
class FixedVector : public std::vector<T, Alloc> {
private:
    size_t m_size;

    void ClearStaticBuffer();

public:
    ~FixedVector();
};

template <>
FixedVector<
    FixedString<64, 1, 1, StdAllocator<char>>,
    40,
    1,
    StdAllocator<FixedString<64, 1, 1, StdAllocator<char>>>>::~FixedVector() {
    if (this->first == this->last) {
        ClearStaticBuffer();
    } else {
        this->clear();
    }
    m_size = 0;
}

}
}
}   // namespace f4m_142590cf0

// @f4 0x142590d70
namespace f4m_142590d70 {
struct Container_142590d70 {
    void* begin;     
    void* end;       
    void* capacity;  
    void* unk18;     
};

extern "C" void FUN_142595d70(Container_142590d70* container);
extern "C" void FUN_142599c20(Container_142590d70* container);
extern "C" void FUN_142597e80(Container_142590d70* container, void* begin, void* end);

extern "C" __declspec(dllimport) void DAT_142c176f8(void* container);
extern "C" __declspec(dllimport) void DAT_1465a34c0(void* ptr);

void FUN_142590d70(Container_142590d70* container) try
{
    if (container->begin == container->end)
        FUN_142595d70(container);
    else
        FUN_142599c20(container);

    container->unk18 = 0;

    if (container->begin != 0) {
        DAT_142c176f8(container);
        FUN_142597e80(container, container->begin, container->end);
        DAT_1465a34c0(container->begin);
        container->begin = 0;
        container->end = 0;
        container->capacity = 0;
    }
}
catch (...)
{
    container->unk18 = 0;
}
}   // namespace f4m_142590d70

// @f4 0x142590df0
namespace f4m_142590df0 {
extern "C" char DAT_142c176f8[];
extern "C" char DAT_1465a34c0[];

namespace bnet
{
enum Platform { Platform_None = 0 };

namespace _impl
{
template <class T> struct StdAllocator { };

template <class T, int N, int InlineCapacity, class Allocator>
struct FixedVector
{
    T* m_begin;
    T* m_end;
    T* m_limit;
    unsigned __int64 m_size;
    unsigned char m_buffer[N * sizeof(T)];
    ~FixedVector();
};
} // namespace _impl
} // namespace bnet

// src: PC_PDB_2019 0x142590df0
bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> >::~FixedVector()
{
    try
    {
        if (m_begin != m_end)
        {
            ((void (*)(void*))(*(void**)DAT_142c176f8))(this);
            m_end = m_begin;
        }
        m_size = 0;
        if (m_begin)
        {
            ((void (*)(void*))(*(void**)DAT_142c176f8))(this);
            ((void (*)(void*))(*(void**)DAT_1465a34c0))(m_begin);
            m_begin = 0;
            m_end = 0;
            m_limit = 0;
        }
    }
    catch (...)
    {
        m_size = 0;
    }
}
}   // namespace f4m_142590df0

// @f4 0x142590e60
namespace f4m_142590e60 {
void FUN_142597100();

void FUN_142590e60(void)
{
    FUN_142597100();
    return;
}
}   // namespace f4m_142590e60

// @f4 0x142590e70
namespace f4m_142590e70 {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void FUN_142590e70();
};

// Clears the flag if it is set.
void Object::FUN_142590e70()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_142590e70

// @f4 0x142590e80
namespace f4m_142590e80 {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void FUN_142590e80();
};

// Clears the flag if it is set.
void Object::FUN_142590e80()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_142590e80

// @f4 0x142590e90
namespace f4m_142590e90 {
struct Inner_142590e90
{
    char pad00[0x10];
    char member[0x8];           // 0x10
};

struct Holder_142590e90
{
    Inner_142590e90* inner;     // 0x00
};

void FUN_1425ddfe0(void* member);

// Runs FUN_1425ddfe0 on the held object's member at 0x10, when there is one.
void FUN_142590e90(Holder_142590e90* holder)
{
    if (holder->inner)
        FUN_1425ddfe0(holder->inner->member);
}
}   // namespace f4m_142590e90

// @f4 0x142590eb0
namespace f4m_142590eb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_142590eb0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590eb0

// @f4 0x142590ef0
namespace f4m_142590ef0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_142590ef0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590ef0

// @f4 0x142590f30
namespace f4m_142590f30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_142590f30(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590f30

// @f4 0x142590f70
namespace f4m_142590f70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_142590f70(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590f70

// @f4 0x142590fb0
namespace f4m_142590fb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_142590fb0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590fb0

// @f4 0x142590ff0
namespace f4m_142590ff0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_142590ff0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590ff0
