// src/f4staging/f4blk_142220000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1422260f0
namespace f4m_1422260f0 {
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::clone
// src: PDB 1.10.155


namespace Scaleform { namespace GFx { namespace AS3 {

// Reference-counted base of the engine's GC objects.  The count sits at
// offset 0x20 and the low 22 bits hold the number of owners; the flags in
// the upper bits are left alone by a release.
template <int Stat>
class RefCountBaseGC
{
public:
    RefCountBaseGC() : RefCount(0) {}

    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();

    void*    pHeap;
    void*    pAllocator;
    uint32_t StatId;
    uint32_t Flags;

    mutable uint32_t RefCount;
};

// Smart pointer that keeps an AS3 object alive.  A pointer with bit 0 set
// points at a static object and is not reference counted.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    ~SPtr()
    {
        if (pObject && (reinterpret_cast<uintptr_t>(pObject) & 1) == 0)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    SPtr<T>& SetPtr(T* p);

private:
    T* pObject;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 {

// The shared base of the ActionScript object instances.
class AS3Object : public RefCountBaseGC<328>
{
public:
    virtual ~AS3Object();
    virtual void GetClass() const = 0;
    virtual void GetBaseClass() const = 0;
    virtual bool IsInstanceOf(const AS3Object* rhs) const = 0;
    virtual void GetObjectType() const = 0;
    virtual void SetObjectType(unsigned int type) = 0;
    virtual void ToString() const = 0;
    virtual void ToNumber() const = 0;
    virtual void ToBoolean() const = 0;
    virtual void ToPrimitive() const = 0;
    virtual void GetProperty(unsigned int index) const = 0;
    virtual void SetProperty(unsigned int index) = 0;
    virtual void DeleteProperty(unsigned int index) = 0;
    virtual bool HasProperty(unsigned int index) const = 0;
    virtual void Call(unsigned int argc) = 0;
    virtual void Construct(unsigned int argc) = 0;
    virtual void GetSlot(unsigned int index) const = 0;
    virtual void SetSlot(unsigned int index) = 0;
    virtual void GetVtable() const = 0;
    virtual void Resolve(unsigned int index) const = 0;
    virtual void GetNamespace() const = 0;
    virtual void Coerce() const = 0;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

class Event : public AS3Object
{
public:
    virtual ~Event();

    // Returns a fresh event object of this event's runtime type.
    virtual SPtr<Event> CreateCopy() const;
};

class AppLifecycleEvent : public Event
{
public:
    void clone(SPtr<Event>& result) const;
};

}}}}}

void Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::clone(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>& result) const
{
    result.SetPtr(this->CreateCopy().GetPtr());
}
}   // namespace f4m_1422260f0

// @f4 0x142226140
namespace f4m_142226140 {
// Scaleform GFx AS3 event clone.
// src: PDB 1.10.155 0x142226140


namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Instances
{
namespace fl_events
{
class Event;
}
}

// Base of every AS3 instance: reference count with a tag bit.
template <unsigned int Stat>
class RefCountBaseGC
{
public:
    virtual void Destroy();

    void AddRef() const;

    void Release() const
    {
        if ((reinterpret_cast<uintptr_t>(this) & 1) == 0)
        {
            if ((RefCount & 0x3FFFFF) != 0)
            {
                --RefCount;
                ReleaseInternal();
            }
        }
    }

private:
    void ReleaseInternal() const;

    void* pHeap;
    void* pGCNext;
    void* pGCInfo;
    mutable unsigned int RefCount;
};

// Smart pointer with a tagged pointer and an intrusive count.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    SPtr& operator=(const SPtr& src) { return SetPtr(src.pObject); }

    SPtr& SetPtr(T* p);

    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

namespace Instances
{
namespace fl_events
{

class Event : public RefCountBaseGC<328>
{
public:
    virtual void GetType();
    virtual void GetBubbles();
    virtual void GetCancelable();
    virtual void GetTarget();
    virtual void GetCurrentTarget();
    virtual void GetEventPhase();
    virtual void StopPropagation();
    virtual void StopImmediatePropagation();
    virtual void PreventDefault();
    virtual void IsDefaultPrevented();
    virtual void GetText();
    virtual void GetId();
    virtual void GetKeyCode();
    virtual void GetCharCode();
    virtual void GetKeyLocation();
    virtual void GetCtrlKey();
    virtual void GetShiftKey();
    virtual void GetAltKey();
    virtual void GetRelatedObject();
    virtual void GetDelta();
    virtual void GetLocalX();

    virtual SPtr<Event> Clone() const;
};

class ErrorEvent : public Event
{
public:
    SPtr<Event> clone() const;
};

SPtr<Event> ErrorEvent::clone() const
{
    SPtr<Event> result;
    result = this->Clone();
    return result;
}

} // namespace fl_events
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142226140

// @f4 0x1422261a0
namespace f4m_1422261a0 {
// src: PC_PDB_2019 0x1422261a0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void FUN_1422261a0(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
}
}   // namespace f4m_1422261a0

// @f4 0x1422261f0
namespace f4m_1422261f0 {
// src: PC_PDB_2019 0x1422261f0
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
public:
    void AddRef() const
    {
        ++RefCount;
        RefCount &= 0x8FBFFFFF;
    }
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
public:
    virtual void V0();
    char pad[0x18];
    mutable unsigned int RefCount; // 0x20
};

template <class T> class SPtr
{
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (T*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
        }
    }
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
            {
                if ((unsigned __int64)pObject & 1)
                    pObject = (T*)((unsigned __int64)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event : public RefCountBaseGC<328>
{
public:
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21();
    virtual SPtr<Event> Clone() const; // slot 22 (+0xb0)
    void clone(SPtr<Event>& result);
};

void Event::clone(SPtr<Event>& result)
{
    SPtr<Event> e = Clone();
    result = e;
}

} }

} } }
}   // namespace f4m_1422261f0

// @f4 0x142226290
namespace f4m_142226290 {
// src: PC_PDB_2019 0x142226290
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *FUN_142226290(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
	return result;
}
}   // namespace f4m_142226290

// @f4 0x1422262f0
namespace f4m_1422262f0 {
// src: PC_PDB_2019 0x1422262f0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void FUN_1422262f0(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
}
}   // namespace f4m_1422262f0

// @f4 0x142226420
namespace f4m_142226420 {
// src: PC_PDB_2019 0x142226420
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *FUN_142226420(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
	return result;
}
}   // namespace f4m_142226420

// @f4 0x142226480
namespace f4m_142226480 {
// src: PC_PDB_2019 0x142226480
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void FUN_142226480(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
}
}   // namespace f4m_142226480

// @f4 0x1422264f0
namespace f4m_1422264f0 {
// src: PC_PDB_2019 0x1422264f0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *FUN_1422264f0(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
	return result;
}
}   // namespace f4m_1422264f0

// @f4 0x142226550
namespace f4m_142226550 {
// src: PC_PDB_2019 0x142226550
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void FUN_142226550(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
}
}   // namespace f4m_142226550

// @f4 0x1422265a0
namespace f4m_1422265a0 {
// src: PC_PDB_2019 0x1422265a0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *FUN_1422265a0(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
	return result;
}
}   // namespace f4m_1422265a0

// @f4 0x142226600
namespace f4m_142226600 {
// src: PC_PDB_2019 0x142226600
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void FUN_142226600(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
}
}   // namespace f4m_142226600

// @f4 0x142226650
namespace f4m_142226650 {
// src: PC_PDB_2019 0x142226650
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *FUN_142226650(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
	return result;
}
}   // namespace f4m_142226650

// @f4 0x1422266b0
namespace f4m_1422266b0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject && (reinterpret_cast<uintptr_t>(pObject) & 1) == 0)
            pObject->Release();
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    SPtr& operator=(const SPtr& o) { return SetPtr(o.pObject); }
    SPtr& SetPtr(T* p);
    T* GetPtr() const { return pObject; }
    T* pObject;
};
namespace Instances { namespace fl_events {
class Event : public Object {
public:
    virtual SPtr<Event> Clone() const;   // b0
};
class MouseEvent : public Event {
public:
    void clone(SPtr<Event>& result);
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_events;

// src: PC_PDB_2019 0x1422266b0
void MouseEvent::clone(SPtr<Event>& result) {
    result = Clone();
}
}   // namespace f4m_1422266b0

// @f4 0x142226700
namespace f4m_142226700 {
// src: PC_PDB_2019 0x142226700
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *FUN_142226700(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
	return result;
}
}   // namespace f4m_142226700

// @f4 0x142226760
namespace f4m_142226760 {
// src: PC_PDB_2019 0x142226760
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void FUN_142226760(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
}
}   // namespace f4m_142226760

// @f4 0x1422267b0
namespace f4m_1422267b0 {
// src: PC_PDB_2019 0x1422267b0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *FUN_1422267b0(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
	return result;
}
}   // namespace f4m_1422267b0

// @f4 0x142226810
namespace f4m_142226810 {
// src: PC_PDB_2019 0x142226810
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void FUN_142226810(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
}
}   // namespace f4m_142226810

// @f4 0x142226860
namespace f4m_142226860 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject && (reinterpret_cast<uintptr_t>(pObject) & 1) == 0)
            pObject->Release();
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    SPtr& operator=(const SPtr& o) { return SetPtr(o.pObject); }
    SPtr& SetPtr(T* p);
    T* GetPtr() const { return pObject; }
    T* pObject;
};
namespace Instances { namespace fl_events {
class Event : public Object {
public:
    virtual SPtr<Event> Clone() const;   // b0
};
class ProgressEvent : public Event {
public:
    SPtr<Event> clone();
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_events;

// src: PC_PDB_2019 0x142226860
SPtr<Event> ProgressEvent::clone() {
    SPtr<Event> r;
    r = Clone();
    return r;
}
}   // namespace f4m_142226860

// @f4 0x1422268c0
namespace f4m_1422268c0 {
// src: PC_PDB_2019 0x1422268c0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void FUN_1422268c0(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
}
}   // namespace f4m_1422268c0

// @f4 0x142226910
namespace f4m_142226910 {
// src: PC_PDB_2019 0x142226910
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *FUN_142226910(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
	return result;
}
}   // namespace f4m_142226910

// @f4 0x142226970
namespace f4m_142226970 {
// src: PC_PDB_2019 0x142226970
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void FUN_142226970(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
}
}   // namespace f4m_142226970

// @f4 0x1422269c0
namespace f4m_1422269c0 {
// src: PC_PDB_2019 0x1422269c0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *FUN_1422269c0(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
	return result;
}
}   // namespace f4m_1422269c0

// @f4 0x142226a70
namespace f4m_142226a70 {
// src: PC_PDB_2019 0x142226a70
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *FUN_142226a70(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
	return result;
}
}   // namespace f4m_142226a70

// @f4 0x142226ad0
namespace f4m_142226ad0 {
// src: PC_PDB_2019 0x142226ad0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void FUN_1420c6790(void *object) throw();
void FUN_1422253d0(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			FUN_1420c6790(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void FUN_142226ad0(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	FUN_1422253d0(result, made->pObject);
}
}   // namespace f4m_142226ad0

// @f4 0x142226f30
namespace f4m_142226f30 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.cpp:232 (EventDispatcher::dispatchEvent);
//      Src/GFx/AS3/AS3_Value.h, AS3_GC.h, Abc/AS3_Abc_Type.h (SPtr), AS3_Object.h (Multiname), AS3_Traits.h, AS3_VM.h,
//      Src/GFx/GFx_ASString.h, Obj/Events/AS3_Obj_Events_Event.h
// src: PC_PDB_2019 0x142226f30
namespace Scaleform {
typedef unsigned long    UInt32;
typedef unsigned __int64 UPInt;
typedef __int64          SPInt;

template <class T>
class Pickable
{
    T* pV;
public:
    T* GetPtr() const { return pV; }
};

extern "C" UPInt strlen(const char* str);
inline UPInt SFstrlen(const char* str) { return strlen(str); }

namespace GFx {

class ASStringManager;
struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pNextAlloc;
    int              RefCount;
    UInt32           HashFlags;
    UInt32           Size;
    void AddRef()  { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
    ASString CreateConstString(const char* pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
};

class DisplayObject;

namespace AS3 {

class VM;
class Traits;
class Object;
namespace ClassTraits { class Traits; }
namespace Instances { namespace fl { class Namespace; } }

// Memory stat id of the AS3 heap objects (StatMV_ActionScript_Mem; 0x148 in the game's decorated names)
enum { StatMV_ActionScript_Mem = 0x148 };

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:66
template <int Stat = StatMV_ActionScript_Mem>
class RefCountBaseGC
{
    template <typename T> friend class SPtr;
    enum
    {
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount      = 0x03FFFFF,
        Mask_State         = 0x7,
        Shift_State        = 28,
        State_InUse        = 0
    };
public:
    virtual ~RefCountBaseGC() {}
private:
    UPInt          pRCCRaw;
    const void*    pNext;
    const void*    pPrev;
    mutable UInt32 RefCount;

    void SetState(UInt32 c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) | ((c & Mask_State) << Shift_State);
    }
    void AddRef() const
    {
        ++RefCount;
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    void ReleaseInternal() const;
    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Type.h:134
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;

    SPtr(ObjType* v = 0) : pObject(v) { AddRef(); }
    ~SPtr() { Release(); }

    SelfType& operator =(const SelfType& other) { return Set(other); }
    SelfType& operator =(ObjType* p) { return SetPtr(p); }

    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();

            pObject = p;
        }

        return *this;
    }
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();

            pObject = other.pObject;
        }

        return *this;
    }

    ObjType* operator->() const { return pObject; }
    ObjType& operator*() const  { return *pObject; }
    operator ObjType*() const   { return pObject; }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

    mutable ObjType* pObject;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h:250
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    Value() : Flags(kUndefined) {}
    Value(const ASString& v);
    ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    bool IsWeakRef() const   { return (Flags & weakRefMask) != 0; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    Object* GetObject() const { return value.VObj; }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    class WeakProxy;
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    struct VU
    {
        Object* VObj;
        void*   VSecond;
    };

    UInt32 Flags;
    Extra  Bonus;
    VU     value;
};

// Q14: Value::Value(Object*) is called by address; the kit binds no name for 0x142065d50.
Value FUN_142065d50(Object* v);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h:97
class Multiname
{
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name);
private:
    UInt32                   Kind;
    SPtr<RefCountBaseGC<> >  Obj;
    Value                    Name;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h (CheckResult)
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h:401
class Traits
{
public:
    enum { IsAbcObjectMask = 0x10, IsClassMask = 0x20 };
    UPInt  Unknown00[14];   // +0x00 (fields this function does not use)
    SPInt  Flags;           // +0x70
    int    TraitsType;      // +0x78
    VM*    pVM;             // +0x80

    bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
    bool IsAbcObject() const      { return (Flags & IsAbcObjectMask) != 0; }
    bool IsUserDefined() const    { return IsAbcObject(); }
    int  GetTraitsType() const    { return TraitsType; }
    VM&  GetVM() const            { return *pVM; }
};

enum BuiltinTraitsType
{
    Traits_DisplayObject_Begin = 0x11,
    Traits_DisplayObject_End   = 0x1d
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h
class Object : public RefCountBaseGC<>
{
public:
    virtual void        VirtualSlot01();
    virtual void        VirtualSlot02();
    virtual void        VirtualSlot03();
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    Traits& GetTraits() const    { return *pTraits; }
    VM&     GetVM() const        { return pTraits->GetVM(); }
    int     GetTraitsType() const { return GetTraits().GetTraitsType(); }

    SPtr<Traits> pTraits;       // +0x28
    UPInt        Unknown30[2];  // +0x30 (fields this function does not use)
};

namespace ClassTraits {
class Traits : public AS3::Traits
{
};
}

class Class : public Object
{
public:
    ClassTraits::Traits& GetClassTraits() const { return static_cast<ClassTraits::Traits&>(GetTraits()); }
};

class StringManager
{
public:
    UPInt            Unknown00[65];    // +0x000 builtin strings (unused here)
    ASStringManager* pStringManager;   // +0x208
    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h
class VM
{
public:
    enum ErrorID
    {
        eConvertNullToObjectError = 1009,
        eNullPointerError         = 2007
    };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
    private:
        ErrorID  ID;
        ASString Message;
    };

    // The kit binds the game's VM::ThrowTypeError as ThrowUninitializedError (shifted map names).
    void ThrowUninitializedError(const Error& e);
    void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }
    bool IsOfType(const Value& v, const ClassTraits::Traits& ctr) const;

    StringManager& GetStringManager() const { return *StringManagerRef; }
    bool IsException() const { return HandleException; }
    Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc,
                               const Value* argv, bool discard_result = false);
public:
    UPInt                               Unknown00[2];
    StringManager*                      StringManagerRef;   // +0x10
    UPInt                               Unknown18[18];
    bool                                HandleException;    // +0xa8
    UPInt                               UnknownB0[31];
    SPtr<Instances::fl::Namespace>      PublicNamespace;    // +0x1a8
};

class ASVM : public VM
{
public:
    UPInt       Unknown1B0[43];
    SPtr<Class> EventClass;     // +0x308
};

namespace Instances {
namespace fl {
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Object.h
class Object : public AS3::Object
{
};
}

namespace fl_events {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Events/AS3_Obj_Events_Event.h:66
class Event : public Instances::fl::Object
{
public:
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual SPtr<Event> Clone() const;

    bool IsDefaultPrevented() const { return DefaultPrevented; }
    bool NeedsCloning() const;

    ASString      Type;
    SPtr<Object>  CurrentTarget;
    SPtr<Object>  Target;
    unsigned      Phase;
    bool          Bubbles             :1;
    bool          Cancelable          :1;
    bool          DefaultPrevented    :1;
    bool          PropagationStopped  :1;
    bool          ImmPropagationStopped :1;
    bool          WasDispatched       :1;
};

}}

namespace Instances {
namespace fl_display { class DisplayObject; }
namespace fl_events {

class EventDispatcher : public Instances::fl::Object
{
public:
    void dispatchEvent(bool& result, Event* event);
protected:
    void DoDispatchEvent(Event* evt, GFx::DisplayObject* dispObj);
    UPInt Unknown40[3];   // +0x40 VMRef, pImpl (unused here)
};

}

namespace fl_display {
class DisplayObject : public fl_events::EventDispatcher
{
public:
    UPInt               Unknown58;  // +0x58 (field this function does not use)
    GFx::DisplayObject* pDispObj;   // +0x60
};
}

namespace fl_events {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.cpp:232
void EventDispatcher::dispatchEvent(bool& result, Instances::fl_events::Event* event)
{
    if (!event)
    {
        GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
        return;
    }

    SPtr<Instances::fl_events::Event> newEvent;

    if (event->NeedsCloning())
    {
        if (event->GetTraits().IsUserDefined())
        {
            Value _this = FUN_142065d50(event);
            Value result;
            Value cloneMethod;
            Multiname cloneMethodName(GetVM().GetPublicNamespace(), GetVM().GetStringManager().CreateConstString("clone"));
            if (event->GetProperty(cloneMethodName, cloneMethod))
            {
                GetVM().ExecuteUnsafe(cloneMethod, _this, result, 0, 0);
                if (GetVM().IsException())
                    return;
                ASVM& vm = static_cast<ASVM&>(GetVM());
                if (result.IsObject() && GetVM().IsOfType(result, vm.EventClass->GetClassTraits()))
                {
                    newEvent = static_cast<Instances::fl_events::Event*>(result.GetObject());
                }
            }
        }
        else
        {
            newEvent = event->Clone();
        }
    }
    else
        newEvent = event;
    if (!newEvent)
    {
        Value v(GetVM().GetStringManager().CreateConstString("event"));
        GetVM().ThrowUninitializedError(VM::Error(VM::eNullPointerError, GetVM()));
        return;
    }
    newEvent->Target = this;
    int tt = GetTraitsType();
    if (tt >= Traits_DisplayObject_Begin && tt <= Traits_DisplayObject_End && GetTraits().IsInstanceTraits())
    {
        Instances::fl_display::DisplayObject* dobj = static_cast<Instances::fl_display::DisplayObject*>(this);
        DoDispatchEvent(newEvent, dobj->pDispObj);
    }
    else
        DoDispatchEvent(newEvent, 0);

    result = !newEvent->IsDefaultPrevented();
}

}}
}}}
}   // namespace f4m_142226f30
