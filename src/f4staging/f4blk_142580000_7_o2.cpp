// src/f4staging/f4blk_142580000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x142587000
namespace f4m_142587000 {
// src: PC_PDB_2019 0x142587000
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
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
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_142587000(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142587000

// @f4 0x142587050
namespace f4m_142587050 {
// src: PC_PDB_2019 0x142587050
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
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
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_142587050(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142587050

// @f4 0x1425870a0
namespace f4m_1425870a0 {
// src: PC_PDB_2019 0x1425870a0
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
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
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_1425870a0(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425870a0

// @f4 0x1425870f0
namespace f4m_1425870f0 {
// src: PC_PDB_2019 0x1425870f0
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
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
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_1425870f0(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425870f0

// @f4 0x142587140
namespace f4m_142587140 {
// src: PC_PDB_2019 0x142587140
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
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
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_142587140(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142587140

// @f4 0x142587190
namespace f4m_142587190 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587190(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587190

// @f4 0x1425871c0
namespace f4m_1425871c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425871c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425871c0

// @f4 0x1425871f0
namespace f4m_1425871f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425871f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425871f0

// @f4 0x142587220
namespace f4m_142587220 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587220(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587220

// @f4 0x142587250
namespace f4m_142587250 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587250(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587250

// @f4 0x142587280
namespace f4m_142587280 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587280(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587280

// @f4 0x1425872b0
namespace f4m_1425872b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425872b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425872b0

// @f4 0x1425872e0
namespace f4m_1425872e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425872e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425872e0

// @f4 0x142587310
namespace f4m_142587310 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587310(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587310

// @f4 0x142587340
namespace f4m_142587340 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587340(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587340

// @f4 0x142587370
namespace f4m_142587370 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587370(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587370

// @f4 0x1425873a0
namespace f4m_1425873a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425873a0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425873a0

// @f4 0x1425873d0
namespace f4m_1425873d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425873d0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425873d0

// @f4 0x142587400
namespace f4m_142587400 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587400(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587400

// @f4 0x142587430
namespace f4m_142587430 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587430(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587430

// @f4 0x142587460
namespace f4m_142587460 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587460(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587460

// @f4 0x142587490
namespace f4m_142587490 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587490(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587490

// @f4 0x1425874c0
namespace f4m_1425874c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425874c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425874c0

// @f4 0x1425874f0
namespace f4m_1425874f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425874f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425874f0

// @f4 0x142587520
namespace f4m_142587520 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587520(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587520

// @f4 0x142587550
namespace f4m_142587550 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587550(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587550

// @f4 0x142587580
namespace f4m_142587580 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587580(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587580

// @f4 0x1425875b0
namespace f4m_1425875b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425875b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425875b0

// @f4 0x1425875e0
namespace f4m_1425875e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425875e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425875e0

// @f4 0x142587610
namespace f4m_142587610 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587610(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587610

// @f4 0x142587640
namespace f4m_142587640 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587640(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587640

// @f4 0x142587670
namespace f4m_142587670 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587670(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587670

// @f4 0x1425876a0
namespace f4m_1425876a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425876a0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425876a0

// @f4 0x1425876d0
namespace f4m_1425876d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425876d0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425876d0

// @f4 0x142587700
namespace f4m_142587700 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587700(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587700

// @f4 0x142587730
namespace f4m_142587730 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587730(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587730

// @f4 0x142587760
namespace f4m_142587760 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587760(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587760

// @f4 0x142587790
namespace f4m_142587790 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587790(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587790

// @f4 0x1425877c0
namespace f4m_1425877c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425877c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425877c0

// @f4 0x1425877f0
namespace f4m_1425877f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425877f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425877f0

// @f4 0x142587820
namespace f4m_142587820 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587820(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587820

// @f4 0x142587850
namespace f4m_142587850 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142587850(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587850

// @f4 0x142587880
namespace f4m_142587880 {
// bnet callback helpers: copy a bound callback into bnet's heap (and wrap it in an owning pointer).

// bnet's allocation function.
extern void* (*DAT_1465a34b8)(size_t size);

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {

class HttpResponseInfo;

// A completion callback for a request returning R with details A.
template <class R, class A>
class Callback
{
public:
    typedef R ResultType;
    typedef A InfoType;

    Callback(const Callback& other);
    virtual ~Callback();
    virtual void Invoke(ResultType& result, const InfoType& info);

    unsigned char unk008[0x440];
};

// A callback bound to a member function of an object.
template <class CB, class T>
class CallbackBind : public CB
{
public:
    virtual void Invoke(typename CB::ResultType& result, const typename CB::InfoType& info);

    T* object;
    void* method;
};

// Owning pointer that deletes through bnet's allocator.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr();

    T* ptr;
};

namespace _impl {
class Memory
{
public:
    template <class T, class A1>
    static __forceinline T* New(A1 a1) { return new (DAT_1465a34b8(sizeof(T))) T(a1); }
};

class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* p);
};
}

class CallbackFactory
{
public:
    template <class T, class A1>
    static UniquePtr<T> Create(A1 a1);
};

}

namespace bnet { class HttpResponseInfo; }
namespace BSPlatform { class BSModsManager; }

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSPlatform::BSModsManager> Bind;

// src: PC_PDB_2019 0x142587880
template <>
Bind* bnet::_impl::Memory::New<Bind, const Bind&>(const Bind& a1)
{
    return new (DAT_1465a34b8(sizeof(Bind))) Bind(a1);
}
}   // namespace f4m_142587880

// @f4 0x142587900
namespace f4m_142587900 {
namespace BSPlatform
{
class BSModsManager;
}

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet_std
{
struct void_t
{
};
}

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

private:
    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_additionalInformation;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other)
        : m_operationId(other.m_operationId),
          m_dataSet(other.m_dataSet),
          m_data(static_cast<Data&&>(other.m_data)),
          m_error(other.m_error),
          m_status()
    {
    }
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;
typedef CallbackBind<VoidCallback, BSPlatform::BSModsManager> BoundModsCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x142587900
template <>
BoundModsCallback* Memory::New<BoundModsCallback, BoundModsCallback>(BoundModsCallback&& arg1)
{
    void* ptr = DAT_1465a34b8(sizeof(BoundModsCallback));
    return ::new (ptr) BoundModsCallback(static_cast<BoundModsCallback&&>(arg1));
}
}
}
}   // namespace f4m_142587900

// @f4 0x1425879a0
namespace f4m_1425879a0 {
// src: placeholder name FUN_1425879a0 (the real member is a CallbackBind<...>::Clone of a large template)
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b858;
void FUN_14258c4f0(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258c4f0(this, &source);
		vtable = &DAT_14303b858;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_1425879a0(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425879a0

// @f4 0x142587a20
namespace f4m_142587a20 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b820[];
    extern void* DAT_14303b858[];
}

struct _142587a20_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142587a20_MovePair(_142587a20_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142587a20_Sub1 {
    uint64_t m00;
    _142587a20_Sub1() : m00((uint64_t)-1) {}
};

struct _142587a20_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142587a20_Sub2() : m00(0), m08(0) {}
};

struct _142587a20_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142587a20_MovePair mp;
    uint64_t p28;
    _142587a20_Sub1 s1;
    uint8_t pad38[8];
    _142587a20_Sub2 s2;
    uint8_t pad50[0x200];
    _142587a20_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142587a20_Base(_142587a20_Base& o)
        : vtbl(DAT_14303b820), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142587a20_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142587a20_CallbackWrapper : public _142587a20_Base {
    _142587a20_Tail tail;

    _142587a20_CallbackWrapper(_142587a20_CallbackWrapper& o)
        : _142587a20_Base(o)
    {
        vtbl = DAT_14303b858;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142587a20_CallbackWrapper* MoveClone();
};

_142587a20_CallbackWrapper* _142587a20_CallbackWrapper::MoveClone() {
    return new _142587a20_CallbackWrapper(*this);
}
}   // namespace f4m_142587a20

// @f4 0x142587ad0
namespace f4m_142587ad0 {
// src: PC_PDB_2019 0x142587ad0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b718;
void FUN_14258c640(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258c640(this, &source);
		vtable = &DAT_14303b718;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_142587ad0(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_142587ad0

// @f4 0x142587b50
namespace f4m_142587b50 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b6e0[];
    extern void* DAT_14303b718[];
}

struct _142587b50_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142587b50_MovePair(_142587b50_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142587b50_Sub1 {
    uint64_t m00;
    _142587b50_Sub1() : m00((uint64_t)-1) {}
};

struct _142587b50_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142587b50_Sub2() : m00(0), m08(0) {}
};

struct _142587b50_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142587b50_MovePair mp;
    uint64_t p28;
    _142587b50_Sub1 s1;
    uint8_t pad38[8];
    _142587b50_Sub2 s2;
    uint8_t pad50[0x200];
    _142587b50_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142587b50_Base(_142587b50_Base& o)
        : vtbl(DAT_14303b6e0), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142587b50_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142587b50_CallbackWrapper : public _142587b50_Base {
    _142587b50_Tail tail;

    _142587b50_CallbackWrapper(_142587b50_CallbackWrapper& o)
        : _142587b50_Base(o)
    {
        vtbl = DAT_14303b718;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142587b50_CallbackWrapper* MoveClone();
};

_142587b50_CallbackWrapper* _142587b50_CallbackWrapper::MoveClone() {
    return new _142587b50_CallbackWrapper(*this);
}
}   // namespace f4m_142587b50

// @f4 0x142587c00
namespace f4m_142587c00 {
// src: PC_PDB_2019 0x142587c00
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b510;
void FUN_14258c790(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258c790(this, &source);
		vtable = &DAT_14303b510;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_142587c00(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_142587c00

// @f4 0x142587c80
namespace f4m_142587c80 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b4d8[];
    extern void* DAT_14303b510[];
}

struct _142587c80_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142587c80_MovePair(_142587c80_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142587c80_Sub1 {
    uint64_t m00;
    _142587c80_Sub1() : m00((uint64_t)-1) {}
};

struct _142587c80_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142587c80_Sub2() : m00(0), m08(0) {}
};

struct _142587c80_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142587c80_MovePair mp;
    uint64_t p28;
    _142587c80_Sub1 s1;
    uint8_t pad38[8];
    _142587c80_Sub2 s2;
    uint8_t pad50[0x200];
    _142587c80_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142587c80_Base(_142587c80_Base& o)
        : vtbl(DAT_14303b4d8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142587c80_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142587c80_CallbackWrapper : public _142587c80_Base {
    _142587c80_Tail tail;

    _142587c80_CallbackWrapper(_142587c80_CallbackWrapper& o)
        : _142587c80_Base(o)
    {
        vtbl = DAT_14303b510;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142587c80_CallbackWrapper* MoveClone();
};

_142587c80_CallbackWrapper* _142587c80_CallbackWrapper::MoveClone() {
    return new _142587c80_CallbackWrapper(*this);
}
}   // namespace f4m_142587c80

// @f4 0x142587d30
namespace f4m_142587d30 {
// src: PC_PDB_2019 0x142587d30
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b470;
void FUN_14258c8e0(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258c8e0(this, &source);
		vtable = &DAT_14303b470;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_142587d30(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_142587d30

// @f4 0x142587db0
namespace f4m_142587db0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b438[];
    extern void* DAT_14303b470[];
}

struct _142587db0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142587db0_MovePair(_142587db0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142587db0_Sub1 {
    uint64_t m00;
    _142587db0_Sub1() : m00((uint64_t)-1) {}
};

struct _142587db0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142587db0_Sub2() : m00(0), m08(0) {}
};

struct _142587db0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142587db0_MovePair mp;
    uint64_t p28;
    _142587db0_Sub1 s1;
    uint8_t pad38[8];
    _142587db0_Sub2 s2;
    uint8_t pad50[0x200];
    _142587db0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142587db0_Base(_142587db0_Base& o)
        : vtbl(DAT_14303b438), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142587db0_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142587db0_CallbackWrapper : public _142587db0_Base {
    _142587db0_Tail tail;

    _142587db0_CallbackWrapper(_142587db0_CallbackWrapper& o)
        : _142587db0_Base(o)
    {
        vtbl = DAT_14303b470;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142587db0_CallbackWrapper* MoveClone();
};

_142587db0_CallbackWrapper* _142587db0_CallbackWrapper::MoveClone() {
    return new _142587db0_CallbackWrapper(*this);
}
}   // namespace f4m_142587db0

// @f4 0x142587e60
namespace f4m_142587e60 {
// src: PC_PDB_2019 0x142587e60
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b3b8;
void FUN_14258ca30(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258ca30(this, &source);
		vtable = &DAT_14303b3b8;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_142587e60(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_142587e60

// @f4 0x142587ee0
namespace f4m_142587ee0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b380[];
    extern void* DAT_14303b3b8[];
}

struct _142587ee0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142587ee0_MovePair(_142587ee0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142587ee0_Sub1 {
    uint64_t m00;
    _142587ee0_Sub1() : m00((uint64_t)-1) {}
};

struct _142587ee0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142587ee0_Sub2() : m00(0), m08(0) {}
};

struct _142587ee0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142587ee0_MovePair mp;
    uint64_t p28;
    _142587ee0_Sub1 s1;
    uint8_t pad38[8];
    _142587ee0_Sub2 s2;
    uint8_t pad50[0x200];
    _142587ee0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142587ee0_Base(_142587ee0_Base& o)
        : vtbl(DAT_14303b380), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142587ee0_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142587ee0_CallbackWrapper : public _142587ee0_Base {
    _142587ee0_Tail tail;

    _142587ee0_CallbackWrapper(_142587ee0_CallbackWrapper& o)
        : _142587ee0_Base(o)
    {
        vtbl = DAT_14303b3b8;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142587ee0_CallbackWrapper* MoveClone();
};

_142587ee0_CallbackWrapper* _142587ee0_CallbackWrapper::MoveClone() {
    return new _142587ee0_CallbackWrapper(*this);
}
}   // namespace f4m_142587ee0

// @f4 0x142587f90
namespace f4m_142587f90 {
// src: PC_PDB_2019 0x142587f90
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b2a8;
void FUN_14258cb80(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258cb80(this, &source);
		vtable = &DAT_14303b2a8;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_142587f90(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_142587f90
