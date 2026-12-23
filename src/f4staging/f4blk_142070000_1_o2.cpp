// src/f4staging/f4blk_142070000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142071000
namespace f4m_142071000 {
extern "C" void FUN_142141350(void* self);

struct RefCounted_142070f60 {
    uint64_t unk00;
    uint64_t refCount;
};

struct Holder_142070f60 {
    RefCounted_142070f60* ptr;
};

extern "C" Holder_142070f60* FUN_142071000(Holder_142070f60* self, Holder_142070f60* other)
{
    RefCounted_142070f60* incoming = other->ptr;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted_142070f60* current = self->ptr;
    if (current != nullptr) {
        if (--current->refCount == 0) {
            FUN_142141350(current);
        }
    }
    self->ptr = other->ptr;
    return self;
}
}   // namespace f4m_142071000

// @f4 0x142071050
namespace f4m_142071050 {
struct RefCounted
{
    uint8_t unknown000[8];
    int64_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_142141350(RefCounted* object);

Holder* FUN_142071050(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL && --previous->refCount == 0)
    {
        FUN_142141350(previous);
        holder->object = replacement;
        return holder;
    }

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142071050

// @f4 0x1420710a0
namespace f4m_1420710a0 {
struct Allocator_1420710a0 {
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
    virtual void Free(void* p);
};

extern Allocator_1420710a0* DAT_146577eb0;

struct Shared_1420710a0 {
    int32_t refCount;
};

struct Handle_1420710a0 {
    Shared_1420710a0* ptr;
    Handle_1420710a0* FUN_1420710a0(Shared_1420710a0* newPtr);
};

Handle_1420710a0* Handle_1420710a0::FUN_1420710a0(Shared_1420710a0* newPtr) {
    Shared_1420710a0* old = ptr;
    if (old && --old->refCount == 0) {
        DAT_146577eb0->Free(old);
    }
    ptr = newPtr;
    return this;
}
}   // namespace f4m_1420710a0

// @f4 0x142071120
namespace f4m_142071120 {
struct RefCounted
{
    uint8_t unknown000[0x20];
    uint32_t refCount;
};

struct ReferenceHolder
{
    RefCounted* data;
};

void FUN_1420c6790(RefCounted* ref);

ReferenceHolder* FUN_142071120(ReferenceHolder* object, ReferenceHolder* source)
{
    if (source == object)
        return object;

    RefCounted* added = source->data;
    if (added != NULL)
        added->refCount = (added->refCount + 1) & 0x8fbfffff;

    RefCounted* removed = object->data;
    if (removed != NULL)
    {
        if (((uintptr_t)removed & 1) != 0)
        {
            object->data = (RefCounted*)((uintptr_t)removed - 1);
        }
        else if ((removed->refCount & 0x3fffff) != 0)
        {
            removed->refCount--;
            FUN_1420c6790(removed);
        }
    }

    object->data = source->data;
    return object;
}
}   // namespace f4m_142071120

// @f4 0x1420711a0
namespace f4m_1420711a0 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1420711a0(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1420711a0

// @f4 0x142071220
namespace f4m_142071220 {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* FUN_142071220(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace f4m_142071220

// @f4 0x1420712a0
namespace f4m_1420712a0 {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* FUN_1420712a0(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace f4m_1420712a0

// @f4 0x142071300
namespace f4m_142071300 {
void FUN_14210ecb0(void *value);

void *FUN_142071300(void *object, void *input) {
  if (input == *static_cast<void **>(object)) {
    return object;
  }
  if (input) {
    ++*reinterpret_cast<uint32_t *>(static_cast<char *>(input) + 8);
  }
  void *old = *static_cast<void **>(object);
  if (old) {
    uintptr_t address = reinterpret_cast<uintptr_t>(old);
    if (address & 1) {
      *static_cast<void **>(object) = reinterpret_cast<void *>(address - 1);
    } else {
      FUN_14210ecb0(old);
    }
  }
  *static_cast<void **>(object) = input;
  return object;
}
}   // namespace f4m_142071300

// @f4 0x142071360
namespace f4m_142071360 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_142071360(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_142071360

// @f4 0x1420713e0
namespace f4m_1420713e0 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1420713e0(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1420713e0

// @f4 0x142071450
namespace f4m_142071450 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_142071450(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_142071450

// @f4 0x1420714d0
namespace f4m_1420714d0 {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* FUN_1420714d0(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace f4m_1420714d0

// @f4 0x142071530
namespace f4m_142071530 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_142071530(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_142071530

// @f4 0x1420715b0
namespace f4m_1420715b0 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1420715b0(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1420715b0

// @f4 0x142071630
namespace f4m_142071630 {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* FUN_142071630(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace f4m_142071630

// @f4 0x1420716a0
namespace f4m_1420716a0 {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* FUN_1420716a0(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace f4m_1420716a0

// @f4 0x142071720
namespace f4m_142071720 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_142071720(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_142071720

// @f4 0x142071790
namespace f4m_142071790 {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* FUN_142071790(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace f4m_142071790

// @f4 0x142071810
namespace f4m_142071810 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_142071810(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_142071810

// @f4 0x142071890
namespace f4m_142071890 {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* FUN_142071890(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace f4m_142071890

// @f4 0x1420718f0
namespace f4m_1420718f0 {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* FUN_1420718f0(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace f4m_1420718f0

// @f4 0x142071950
namespace f4m_142071950 {
struct PoolAllocator {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void Vfunc7();
    virtual void Vfunc8();
    virtual void Vfunc9();
    virtual void Vfunc10();
    virtual void Vfunc11();
    virtual void Free(void* block);
};

struct StringData {
    int32_t refs;
};

extern PoolAllocator* DAT_146577eb0;
StringData* FUN_14210ec10(const char* text);

struct StringHandle {
    StringData* data;
    void Assign(const char* text);
};

void FUN_142071950(StringHandle* self, const char* text) {
    if (text) {
        StringData* fresh = FUN_14210ec10(text);
        StringData* old = self->data;
        if (old && --old->refs == 0) DAT_146577eb0->Free(old);
        self->data = fresh;
    } else {
        StringData* old = self->data;
        if (old && --old->refs == 0) DAT_146577eb0->Free(old);
        self->data = 0;
    }
}
}   // namespace f4m_142071950

// @f4 0x1420719c0
namespace f4m_1420719c0 {
// Shared string data with a plain (single-threaded) reference count.
struct SharedString
{
    int refCount;
};

// Heap that owns shared strings; slot 12 frees one.
class StringHeap
{
public:
    virtual void Function000();
    virtual void Function001();
    virtual void Function002();
    virtual void Function003();
    virtual void Function004();
    virtual void Function005();
    virtual void Function006();
    virtual void Function007();
    virtual void Function008();
    virtual void Function009();
    virtual void Function010();
    virtual void Function011();
    virtual void Free(SharedString* string);
};

extern StringHeap* DAT_146577eb0;

SharedString* FUN_14210ec10(const char* text);

// Releases one reference, freeing the data on the last.
inline void ReleaseString(SharedString* string)
{
    if (string && --string->refCount == 0)
        DAT_146577eb0->Free(string);
}

// Reference to shared string data.
struct StringRef
{
    SharedString* data;

    void FUN_1420719c0(const char* text);
};

// Points the reference at the shared copy of text, or clears it when text is null.
void StringRef::FUN_1420719c0(const char* text)
{
    if (text)
    {
        SharedString* newData = FUN_14210ec10(text);
        ReleaseString(data);
        data = newData;
    }
    else
    {
        ReleaseString(data);
        data = 0;
    }
}
}   // namespace f4m_1420719c0

// @f4 0x142071a30
namespace f4m_142071a30 {
// Releases the reference-counted object.  src: reasoned name
extern "C" void FUN_1421aca00(void* aObject);

// The reference-counted object.  src: reasoned name
struct RefObject
{
    char pad000[0x18];
    int m_iRefCount;  // 0x18
};

// Replaces the slot's reference with the source's.
// src: reasoned name
void FUN_142071a30(RefObject** slot, RefObject** src)
{
    RefObject* obj = *src;
    obj->m_iRefCount++;
    RefObject* old = *slot;
    if (--old->m_iRefCount == 0)
        FUN_1421aca00(old);
    *slot = obj;
}
}   // namespace f4m_142071a30

// @f4 0x142071a70
namespace f4m_142071a70 {
struct RefCounted_142071a70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;      
};

struct Inner_142071a70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;         
};

struct Obj_142071a70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    RefCounted_142071a70* unk10;
    Inner_142071a70* unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e;
    uint8_t unk2f;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint8_t unk33;
    uint8_t unk34[0x24];
    uint64_t unk58;
    RefCounted_142071a70* unk60;
};

void FUN_14210ecb0(RefCounted_142071a70*);
void FUN_1420c6790(Inner_142071a70*);
void FUN_14210ebf0(RefCounted_142071a70*);
void FUN_14210ec90(RefCounted_142071a70*);

Obj_142071a70* FUN_142071a70(Obj_142071a70* dest, Obj_142071a70* src)
{
    dest->unk08 = src->unk08;

    RefCounted_142071a70* srcRef = src->unk10;
    if (srcRef != 0)
        ++srcRef->refCount;

    RefCounted_142071a70* oldRef = dest->unk10;
    if (oldRef != 0)
        FUN_14210ecb0(oldRef);

    dest->unk10 = src->unk10;

    Inner_142071a70** srcInner = &src->unk18;
    Inner_142071a70** destInner = &dest->unk18;
    if (srcInner != destInner)
    {
        Inner_142071a70* srcObj = *srcInner;
        if (srcObj != 0)
        {
            uint32_t flags = srcObj->flags;
            ++flags;
            flags &= 0x8fbfffff;
            srcObj->flags = flags;
        }

        Inner_142071a70* oldInner = *destInner;
        if (oldInner != 0)
        {
            if ((uintptr_t)oldInner & 1)
            {
                *destInner = (Inner_142071a70*)((uintptr_t)oldInner - 1);
            }
            else
            {
                uint32_t flags = oldInner->flags;
                if ((flags & 0x3fffff) != 0)
                {
                    --flags;
                    oldInner->flags = flags;
                    FUN_1420c6790(oldInner);
                }
            }
        }
        *destInner = *srcInner;
    }

    dest->unk20 = src->unk20;
    dest->unk24 = src->unk24;
    dest->unk28 = src->unk28;
    dest->unk2c = src->unk2c;
    dest->unk30 = src->unk30;
    dest->unk31 = src->unk31;
    dest->unk32 = src->unk32;
    dest->unk33 = src->unk33;
    dest->unk58 = src->unk58;

    RefCounted_142071a70* srcRef2 = src->unk60;
    if (srcRef2 != 0)
        FUN_14210ebf0(srcRef2);

    RefCounted_142071a70* oldRef2 = dest->unk60;
    if (oldRef2 != 0)
        FUN_14210ec90(oldRef2);

    dest->unk60 = src->unk60;
    return dest;
}
}   // namespace f4m_142071a70

// @f4 0x142071b80
namespace f4m_142071b80 {
uint64_t FUN_1420715b0(uint64_t, uint64_t);
uint64_t FUN_142080fd0(uint64_t, uint64_t);

uint64_t FUN_142071b80(uint64_t arg1, uint64_t arg2)
{
    if (arg1 == arg2) {
        return arg1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
    *reinterpret_cast<uint8_t*>((arg1 + 0x58) - 0x58) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x50) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x48);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x48) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x40);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x40) = value8;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x38);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x38) = value10;
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x30);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x30) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>((arg2 + 0x58) - 0x28);
    *reinterpret_cast<uint32_t*>((arg1 + 0x58) - 0x28) = value14;
    const uint64_t value16 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x20);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x20) = value16;
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x18);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x18) = value18;
    const uint64_t value20 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x10);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x10) = value20;
    const uint64_t value22 = *reinterpret_cast<const uint64_t*>((arg2 + 0x58) - 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 0x58) - 0x8) = value22;
    FUN_1420715b0((arg1 + 0x58), (arg2 + 0x58));
    const uint64_t value25 = *reinterpret_cast<const uint64_t*>(arg2 + 0x60);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = value25;
    FUN_142080fd0(arg1 + 0x68, arg2 + 0x68);
    return arg1;
}
}   // namespace f4m_142071b80

// @f4 0x142071c30
namespace f4m_142071c30 {
extern "C" void FUN_1421aca00(void* self);

struct Obj_142071c30 {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

extern "C" Obj_142071c30* FUN_142071c30(Obj_142071c30* self, Obj_142071c30* other)
{
    self->unk00 = other->unk00;
    void* ref = other->unk08;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(ref) + 0x18) += 1;
    void* old = self->unk08;
    if (--*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(old) + 0x18) == 0) {
        FUN_1421aca00(old);
    }
    self->unk08 = ref;
    return self;
}
}   // namespace f4m_142071c30

// @f4 0x142071cd0
namespace f4m_142071cd0 {
extern "C" void FUN_14210ebf0(void* ptr);
extern "C" void FUN_14210ec90(void* ptr);

struct FUN_142071cd0_Struct {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

extern "C" FUN_142071cd0_Struct* FUN_142071cd0(FUN_142071cd0_Struct* self, FUN_142071cd0_Struct* other)
{
    self->unk00 = other->unk00;
    if (other->unk08 != nullptr) {
        FUN_14210ebf0(other->unk08);
    }
    if (self->unk08 != nullptr) {
        FUN_14210ec90(self->unk08);
    }
    self->unk08 = other->unk08;
    return self;
}
}   // namespace f4m_142071cd0

// @f4 0x142071d30
namespace f4m_142071d30 {
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_1420c6790(void* self);

struct Ref_142071d30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags20;
};

struct Holder_142071d30 {
    Ref_142071d30* ptr;
    Ref_142071d30* other;
};

extern "C" Holder_142071d30* FUN_142071d30(Holder_142071d30* self, Holder_142071d30* src)
{
    Ref_142071d30* incoming = src->ptr;
    ++incoming->unk18;
    Ref_142071d30* current = self->ptr;
    if (--current->unk18 == 0) {
        FUN_1421aca00(current);
    }
    self->ptr = incoming;
    Ref_142071d30** dst = &self->other;
    Ref_142071d30** srcSlot = &src->other;
    if (srcSlot != dst) {
        Ref_142071d30* s = *srcSlot;
        if (s != nullptr) {
            uint32_t f = s->flags20;
            f = (f + 1) & 0x8fbfffff;
            s->flags20 = f;
        }
        Ref_142071d30* d = *dst;
        if (d != nullptr) {
            if ((reinterpret_cast<uintptr_t>(d) & 1) != 0) {
                *dst = reinterpret_cast<Ref_142071d30*>(reinterpret_cast<uintptr_t>(d) - 1);
            } else {
                uint32_t f = d->flags20;
                if ((f & 0x3fffff) != 0) {
                    d->flags20 = f - 1;
                    FUN_1420c6790(d);
                }
            }
        }
        *dst = *srcSlot;
    }
    return self;
}
}   // namespace f4m_142071d30

// @f4 0x142071dc0
namespace f4m_142071dc0 {
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_1420c6790(void* self);

struct Ref_142071d30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags20;
};

struct Holder_142071d30 {
    Ref_142071d30* ptr;
    Ref_142071d30* other;
};

extern "C" Holder_142071d30* FUN_142071dc0(Holder_142071d30* self, Holder_142071d30* src)
{
    Ref_142071d30* incoming = src->ptr;
    ++incoming->unk18;
    Ref_142071d30* current = self->ptr;
    if (--current->unk18 == 0) {
        FUN_1421aca00(current);
    }
    self->ptr = incoming;
    Ref_142071d30** dst = &self->other;
    Ref_142071d30** srcSlot = &src->other;
    if (srcSlot != dst) {
        Ref_142071d30* s = *srcSlot;
        if (s != nullptr) {
            uint32_t f = s->flags20;
            f = (f + 1) & 0x8fbfffff;
            s->flags20 = f;
        }
        Ref_142071d30* d = *dst;
        if (d != nullptr) {
            if ((reinterpret_cast<uintptr_t>(d) & 1) != 0) {
                *dst = reinterpret_cast<Ref_142071d30*>(reinterpret_cast<uintptr_t>(d) - 1);
            } else {
                uint32_t f = d->flags20;
                if ((f & 0x3fffff) != 0) {
                    d->flags20 = f - 1;
                    FUN_1420c6790(d);
                }
            }
        }
        *dst = *srcSlot;
    }
    return self;
}
}   // namespace f4m_142071dc0

// @f4 0x142071e50
namespace f4m_142071e50 {
extern "C" void FUN_1421281b0(void* ptr);
extern "C" void FUN_142128e20(void* ptr);

struct FUN_142071e50_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" FUN_142071e50_Struct* FUN_142071e50(FUN_142071e50_Struct* self, FUN_142071e50_Struct* other)
{
    void* p1 = other->unk00;
    if (p1 != nullptr) {
        FUN_1421281b0(p1);
    }
    void* p2 = self->unk00;
    if (p2 != nullptr) {
        FUN_142128e20(p2);
    }
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    return self;
}
}   // namespace f4m_142071e50

// @f4 0x142071eb0
namespace f4m_142071eb0 {
namespace Scaleform
{

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;

namespace Render
{

template<typename T>
class Matrix3x4
{
public:
    T M[3][4];
};

template<typename T>
class Rect
{
public:
    Rect& operator=(const Rect& r)
    {
        T y2v = r.y2;
        T x2v = r.x2;
        T x1v = r.x1;
        T y1v = r.y1;
        x1 = x1v;
        y1 = y1v;
        x2 = x2v;
        y2 = y2v;
        return *this;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

class Cxform
{
public:
    __declspec(align(8)) float M[2][4];
};

class StateData
{
public:
    StateData& operator=(const StateData& src);

    const void* pData;
    UPInt       Count;
};

class StateBag : public StateData
{
};

class ContextImpl
{
public:
    class EntryData
    {
    public:
        virtual ~EntryData() {}

        UInt16 Type;
        UInt16 Flags;
    };
};

class TreeNode
{
public:
    struct NodeData : public ContextImpl::EntryData
    {
        NodeData& operator=(const NodeData& __that);

        Matrix3x4<float> M34;
        StateBag         States;
        Cxform           Cx;
        Rect<float>      AproxLocalBounds;
        Rect<float>      AproxParentBounds;
    };
};

void FUN_1421cbf50(StateData*, const StateData&);

// src: PC_PDB_2019 0x142071eb0
TreeNode::NodeData& TreeNode::NodeData::operator=(const TreeNode::NodeData& __that)
{
    UInt16 typeValue = __that.Type;
    this->Type = typeValue;
    UInt16 flagsValue = __that.Flags;
    this->Flags = flagsValue;
    float m00 = __that.M34.M[0][0];
    this->M34.M[0][0] = m00;
    float m01 = __that.M34.M[0][1];
    this->M34.M[0][1] = m01;
    float m02 = __that.M34.M[0][2];
    this->M34.M[0][2] = m02;
    float m03 = __that.M34.M[0][3];
    this->M34.M[0][3] = m03;
    float m10 = __that.M34.M[1][0];
    this->M34.M[1][0] = m10;
    float m11 = __that.M34.M[1][1];
    this->M34.M[1][1] = m11;
    float m12 = __that.M34.M[1][2];
    this->M34.M[1][2] = m12;
    float m13 = __that.M34.M[1][3];
    this->M34.M[1][3] = m13;
    float m20 = __that.M34.M[2][0];
    this->M34.M[2][0] = m20;
    float m21 = __that.M34.M[2][1];
    this->M34.M[2][1] = m21;
    float m22 = __that.M34.M[2][2];
    this->M34.M[2][2] = m22;
    float m23 = __that.M34.M[2][3];
    this->M34.M[2][3] = m23;
    if ((UPInt)States.pData | (UPInt)__that.States.pData)
    {
        FUN_1421cbf50(&States, __that.States);
    }
    Cx = __that.Cx;
    AproxLocalBounds = __that.AproxLocalBounds;
    AproxParentBounds = __that.AproxParentBounds;
    return *this;
}

}
}
}   // namespace f4m_142071eb0

// @f4 0x142071fc0
namespace f4m_142071fc0 {
uint64_t FUN_142071eb0();
typedef uint64_t (*MemberCallback142071fc0_40)(uint64_t);
typedef uint64_t (*MemberCallback142071fc0_29)(uint64_t);

uint64_t FUN_142071fc0(uint64_t arg1, uint64_t arg2)
{
    FUN_142071eb0();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x90);
    if (!(value211 == 0)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(value211 + 0x10);
        (*reinterpret_cast<const MemberCallback142071fc0_29*>(value331 + 0x8))((value211 + 16));
    }
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    if (!(value441 == 0)) {
        const uint64_t value561 = *reinterpret_cast<const uint64_t*>(value441 + 0x10);
        (*reinterpret_cast<const MemberCallback142071fc0_40*>(value561 + 0x10))((value441 + 16));
    }
    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg2 + 0x90);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = value671;
    const uint32_t value811 = *reinterpret_cast<const uint32_t*>(arg2 + 0x98);
    *reinterpret_cast<uint32_t*>(arg1 + 0x98) = value811;
    return arg1;
}
}   // namespace f4m_142071fc0
