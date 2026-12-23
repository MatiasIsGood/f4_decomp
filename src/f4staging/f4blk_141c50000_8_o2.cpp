// src/f4staging/f4blk_141c50000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"

// @f4 0x141c581b0
namespace f4m_141c581b0 {
class NiUpdateData;
class NiNode;

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct NiPoint4 {
    float x, y, z, w;

    NiPoint4& operator=(const NiPoint4& other)
    {
        Set(other.x, other.y, other.z, other.w);
        return *this;
    }

    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};

class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int row = 0; row < 3; ++row)
            m_rows[row] = matrix.m_rows[row];
        return *this;
    }

private:
    NiPoint4 m_rows[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

extern const NiPoint3 DAT_145c08da0; // NiPoint3::ZERO
extern const NiMatrix3 DAT_143848810; // NiMatrix3::IDENTITY

class NiAVObject {
public:
    virtual ~NiAVObject();
    const NiTransform& GetWorldTransform() const { return m_kWorld; }

protected:
    unsigned char objectState[0x20];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char worldState[0x70];
};

class NiNode : public NiAVObject {};

class BSGeometry : public NiAVObject {
public:
    virtual void UpdateWorldData(NiUpdateData* update);

private:
    unsigned char geometryState[0x48];
};

class NiParticles : public BSGeometry {
private:
    unsigned short particleSettings[4];
};

class NiParticleSystem : public NiParticles {
protected:
    void UpdateSystemTransform(NiUpdateData& update);

private:
    unsigned char modifierList[0x18];
    float fLODEmitScale;
    float fLODLastEmitScale;
    float fLODSizeScale;
    float fEmitScale;
    float m_fLastTime;
    bool m_bResetSystem;
    bool m_bDynamicBounds;
    bool m_bWorldSpace;
};

static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject layout");
static_assert(sizeof(NiParticles) == 0x170, "NiParticles layout");
static_assert(sizeof(NiParticleSystem) == 0x1A0, "NiParticleSystem layout");

// src: PC_PDB_2019 0x141c581b0
void NiParticleSystem::UpdateSystemTransform(NiUpdateData& update)
{
    if (m_bWorldSpace) {
        m_kWorld.m_Translate = DAT_145c08da0;
        m_kWorld.m_Rotate = DAT_143848810;
        m_kWorld.m_fScale = (m_pkParent ? m_pkParent->GetWorldTransform().m_fScale : 1.0f) * m_kLocal.m_fScale;
    } else {
        BSGeometry::UpdateWorldData(&update);
    }
}
}   // namespace f4m_141c581b0

// @f4 0x141c582f0
namespace f4m_141c582f0 {
void FUN_141c57610();

void FUN_141c582f0(void)
{
    FUN_141c57610();
    return;
}
}   // namespace f4m_141c582f0

// @f4 0x141c58300
namespace f4m_141c58300 {
struct RefCounted {
    void* unk00;
    long refCount;
};

struct Holder {
    RefCounted* ptr;
};

Holder* FUN_141c58300(Holder* holder, RefCounted* p) {
    holder->ptr = p;
    if (p)
        _InterlockedIncrement(&p->refCount);
    return holder;
}
}   // namespace f4m_141c58300

// @f4 0x141c58320
namespace f4m_141c58320 {
// src: RTTI
struct Foo
{
    unsigned long long a;
    unsigned long long b;
    unsigned int c;
};

Foo* FUN_141c58320(Foo* self)
{
    self->c = 0;
    self->a = 0;
    self->b = 0;
    return self;
}
}   // namespace f4m_141c58320

// @f4 0x141c58330
namespace f4m_141c58330 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};


Object* FUN_141c58330(Object* apThis)
{
	apThis->u10 = 0;
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_141c58330

// @f4 0x141c58340
namespace f4m_141c58340 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};


Object* FUN_141c58340(Object* apThis)
{
	apThis->u10 = 0;
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_141c58340

// @f4 0x141c58350
namespace f4m_141c58350 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141c58350(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_141c58350

// @f4 0x141c58370
namespace f4m_141c58370 {
// Does nothing (an empty override or callback).
void FUN_141c58370()
{
}
}   // namespace f4m_141c58370

// @f4 0x141c58380
namespace f4m_141c58380 {
void FUN_141c58840();

void FUN_141c58380(void)
{
    FUN_141c58840();
    return;
}
}   // namespace f4m_141c58380

// @f4 0x141c58390
namespace f4m_141c58390 {
void FUN_141c58840();

void FUN_141c58390(void)
{
    FUN_141c58840();
    return;
}
}   // namespace f4m_141c58390

// @f4 0x141c583a0
namespace f4m_141c583a0 {
// FUN_141c583a0: runs FUN_141c58840 on its part at +0x170, then FUN_141bb6ff0 on itself.
// src: reasoned (name unknown)
struct Inner_141c583a0 {
    uint64_t unk00;  // 00

    void FUN_141c58840();
};

struct Object_141c583a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    Inner_141c583a0 part;  // 170

    void FUN_141bb6ff0();
    void FUN_141c583a0();
};

void Object_141c583a0::FUN_141c583a0()
{
    part.FUN_141c58840();
    FUN_141bb6ff0();
}
}   // namespace f4m_141c583a0

// @f4 0x141c583d0
namespace f4m_141c583d0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c583d0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c583d0

// @f4 0x141c58410
namespace f4m_141c58410 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141c58410(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c58410

// @f4 0x141c58450
namespace f4m_141c58450 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct ParticleSystemBase_FUN_141bb6ff0 {
    ~ParticleSystemBase_FUN_141bb6ff0() throw();
    char reserved[0x170];
};

struct ParticleState_FUN_141c58840 {
    ~ParticleState_FUN_141c58840() throw();
    char reserved[8];
};

// src: RTTI
struct NiParticleSystem : ParticleSystemBase_FUN_141bb6ff0 {
    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(memory, true);
    }

    void* FUN_141c58450(unsigned int flags);
    ParticleState_FUN_141c58840 state;
};

void* NiParticleSystem::FUN_141c58450(unsigned int flags) {
    this->NiParticleSystem::~NiParticleSystem();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace f4m_141c58450

// @f4 0x141c584d0
namespace f4m_141c584d0 {
uint64_t FUN_141bb7450(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c584d0_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint32_t field10;
};

uint64_t FUN_141c584d0(ObservedLayout1* typed1, uint64_t arg2)
{
    const uint64_t callResult301 = FUN_141bb7450((reinterpret_cast<uintptr_t>(typed1) + 16));
    const uint64_t value381 = *reinterpret_cast<const uint64_t*>(callResult301 + 0x10);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value381 == value421)) {
        if (!(value421 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value421)->value);
        }
        *reinterpret_cast<uint64_t*>(callResult301 + 0x10) = value421;
        if (!(value381 == 0)) {
            const uint32_t atomicValue681 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value381)->value));
            if (!(atomicValue681 != 0)) {
                const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value381);
                reinterpret_cast<DispatchInterface141c584d0_4d*>(value381)->Invoke();
            }
        }
    }
    *reinterpret_cast<uint64_t*>(callResult301 + 0x8) = 0;
    const uint64_t value881 = typed1->field0;
    *reinterpret_cast<uint64_t*>(callResult301) = value881;
    const uint64_t value941 = typed1->field0;
    if (!(value941 == 0)) {
        *reinterpret_cast<uint64_t*>(value941 + 0x8) = callResult301;
    } else {
        typed1->field8 = callResult301;
    }
    typed1->field10 = (typed1->field10 + 1);
    typed1->field0 = callResult301;
    return value941;
}
}   // namespace f4m_141c584d0

// @f4 0x141c585f0
namespace f4m_141c585f0 {
struct RefObject {
    virtual void slot0();
    virtual void DeleteThis();
    long refCount;
};

struct ListNode {
    ListNode* next;
    ListNode* previous;
    RefObject* item;
};

struct List {
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

extern ListNode* FUN_141bb7450(unsigned int* pool);

// Appends a node holding a counted reference to the list.
void FUN_141c585f0(List* list, RefObject** value)
{
    ListNode* node = FUN_141bb7450(&list->count);
    RefObject* old = node->item;
    RefObject* item = *value;
    if (old != item) {
        if (item) {
            _InterlockedIncrement(&item->refCount);
        }
        node->item = item;
        if (old) {
            unsigned int newRefCount = _InterlockedDecrement(&old->refCount);
            if (newRefCount == 0) {
                old->DeleteThis();
            }
        }
    }
    node->next = 0;
    node->previous = list->tail;
    if (list->tail) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    ++list->count;
    list->tail = node;
}
}   // namespace f4m_141c585f0

// @f4 0x141c58680
namespace f4m_141c58680 {
struct UpdateTarget;

// Object with a deep virtual interface; only slot 40 is used here.
class ResettableObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void SetTarget(UpdateTarget* target);

    void FUN_141c58680();

    uint8_t pad08[0x98];
    uint32_t pendingCount : 16;  // 0xA0
    uint32_t pendingFlags : 16;
};

// Clears the target and the pending count and flags.
void ResettableObject::FUN_141c58680()
{
    SetTarget(0);
    pendingCount = 0;
    pendingFlags = 0;
}
}   // namespace f4m_141c58680

// @f4 0x141c586b0
namespace f4m_141c586b0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct ListEntry
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_object10;  // 10
};

// The owner's member at +0x10 that takes the entry (FUN_141bb7480).
struct EntryList
{
	void* m_head;  // 00

	void FUN_141bb7480(ListEntry* a_entry);
};

struct EntryListOwner_141c586b0
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	EntryList m_list;  // 10

	void FUN_141c586b0(ListEntry* a_entry);
};

// Drops the entry's pointer at +0x10 (set to null, the old object released), then hands the entry to the list at
// +0x10.
void EntryListOwner_141c586b0::FUN_141c586b0(ListEntry* a_entry)
{
	NiRefObject* old = a_entry->m_object10.m_object;
	if (old) {
		a_entry->m_object10.m_object = 0;
		old->DecRefCount();
	}
	m_list.FUN_141bb7480(a_entry);
}
}   // namespace f4m_141c586b0

// @f4 0x141c58760
namespace f4m_141c58760 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bd50;

class NiParticleSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticleSystem::GetRTTI() const
{
    return &DAT_145c0bd50;
}
}   // namespace f4m_141c58760

// @f4 0x141c58770
namespace f4m_141c58770 {
uint64_t FUN_141bb7450(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c58770_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[8];
    uint32_t field10;
};

uint64_t FUN_141c58770(ObservedLayout1* typed1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult311 = FUN_141bb7450((reinterpret_cast<uintptr_t>(typed1) + 16));
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(callResult311 + 0x10);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value361 == value431)) {
        if (!(value431 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value);
        }
        *reinterpret_cast<uint64_t*>(callResult311 + 0x10) = value431;
        if (!(value361 == 0)) {
            const uint32_t atomicValue691 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value361)->value));
            if (!(atomicValue691 != 0)) {
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(value361);
                reinterpret_cast<DispatchInterface141c58770_4e*>(value361)->Invoke();
            }
        }
    }
    *reinterpret_cast<uint64_t*>(callResult311) = arg2;
    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(callResult311 + 0x8) = value841;
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value921 == 0)) {
        *reinterpret_cast<uint64_t*>(value921) = callResult311;
    } else {
        typed1->field0 = callResult311;
    }
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = callResult311;
    typed1->field10 = (typed1->field10 + 1);
    return callResult311;
}
}   // namespace f4m_141c58770

// @f4 0x141c58800
namespace f4m_141c58800 {
class NiParticleSystem;

NiParticleSystem* FUN_141c58800(NiParticleSystem* self)
{
    return self;
}
}   // namespace f4m_141c58800

// @f4 0x141c58810
namespace f4m_141c58810 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* FUN_141bb7450(void*) throw();

void FUN_141c58810(Object* apArg1)
{
    FUN_141bb7450(&apArg1->m10);
}
}   // namespace f4m_141c58810

// @f4 0x141c58820
namespace f4m_141c58820 {
// FUN_141c58820: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c58820 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c58820 {
    uint64_t unk00;  // 00

    void FUN_141c58820(Inner_141c58820* a_object);
};

void Object_141c58820::FUN_141c58820(Inner_141c58820* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c58820

// @f4 0x141c58840
namespace f4m_141c58840 {
// Ref-counted object; the release path is the engine's
// DecRefCount(): atomic decrement, DeleteThis() at zero.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08

    void DecRefCount()
    {
        long refCount = _InterlockedDecrement(&m_uiRefCount);
        if (refCount == 0)
            DeleteThis();
    }
};

struct NiTListItem
{
    NiTListItem* m_pkNext;    // +0x00
    NiTListItem* m_pkPrev;    // +0x08
    NiRefObject* m_spObject;  // +0x10
};

// Node storage of the list.
struct NiTListPool
{
    uint32_t m_uiCount;   // +0x00
};

struct NiTList
{
    NiTListItem* m_pkFirst;   // +0x00
    NiTListItem* m_pkLast;    // +0x08
    NiTListPool m_kPool;      // +0x10
};

extern void FUN_141bb7480(NiTListPool* pool, NiTListItem* item);

// src: reasoned name (list node storage)
void FUN_141c58840(NiTList* list)
{
    NiTListItem* next = list->m_pkFirst;
    while (next)
    {
        NiTListItem* item = next;
        next = next->m_pkNext;

        if (item->m_spObject)
        {
            NiRefObject* object = item->m_spObject;
            item->m_spObject = 0;
            object->DecRefCount();
        }

        FUN_141bb7480(&list->m_kPool, item);
    }

    list->m_kPool.m_uiCount = 0;
    list->m_pkFirst = 0;
    list->m_pkLast = 0;
}
}   // namespace f4m_141c58840

// @f4 0x141c588d0
namespace f4m_141c588d0 {
// NiPSysMeshEmitter::CreateClone (vtable slot 26): makes a new mesh emitter on
// the game heap (memory context 0x3E, 16-byte aligned), copies the base emitter
// members, the mesh array grow size, the emission settings and the emit axis.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct NiObject;
struct NiCloningProcess;

struct EmitterMeshArray_FUN_141c588d0
{
	void* vtbl;             // +0x00
	void* data;             // +0x08
	uint16_t capacity;      // +0x10
	uint16_t freeIndex;     // +0x12
	uint16_t size;          // +0x14
	uint16_t growBy;        // +0x16
};

struct NiPSysMeshEmitter
{
	void* vtbl;
	char pad08[0x98];
	bool dirty;                             // +0xA0
	char padA1[0xF];
	EmitterMeshArray_FUN_141c588d0 meshes;  // +0xB0
	char padC8[0x18];
	uint32_t initVelocityType;              // +0xE0
	uint32_t emissionType;                  // +0xE4
	char padE8[8];
	__m128 emissionAxis;                    // +0xF0
};

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysMeshEmitter* FUN_141c592d0(void* memory);
void FUN_141c62c90(void* self, void* clone, void* cloning);
void FUN_141c5c390(EmitterMeshArray_FUN_141c588d0* array, uint16_t growBy);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c588d0
{
	explicit ContextSave_FUN_141c588d0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

NiObject* FUN_141c588d0(NiPSysMeshEmitter* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c588d0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysMeshEmitter), 0x10, true);
	NiPSysMeshEmitter* clone;
	if (memory)
		clone = FUN_141c592d0(memory);
	else
		clone = 0;
	FUN_141c62c90(self, clone, cloning);
	FUN_141c5c390(&clone->meshes, self->meshes.freeIndex);
	clone->initVelocityType = self->initVelocityType;
	clone->emissionType = self->emissionType;
	_mm_store_ps((float*)&clone->emissionAxis, _mm_load_ps((float*)&self->emissionAxis));
	clone->dirty = true;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c588d0

// @f4 0x141c589e0
namespace f4m_141c589e0 {
uint64_t FUN_141c62c90();
uint64_t FUN_141c5c390(uint64_t, uint32_t);

uint32_t FUN_141c589e0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c62c90();
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0xc2);
    FUN_141c5c390(arg2 + 0xb0, static_cast<uint32_t>(value2));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0xe0);
    *reinterpret_cast<uint32_t*>(arg2 + 0xe0) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0xe4);
    *reinterpret_cast<uint32_t*>(arg2 + 0xe4) = value6;
    const __m128 value8 = _mm_load_ps(reinterpret_cast<const float*>(arg1 + 0xf0));
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0xf0), value8);
    *reinterpret_cast<uint8_t*>(arg2 + 0xa0) = 1;
    return value6;
}
}   // namespace f4m_141c589e0

// @f4 0x141c58a50
namespace f4m_141c58a50 {
// NiPSysMeshEmitter::LoadBinary (vtable slot 27): loads the base emitter
// data, the mesh link array, the initial velocity and emission types and the
// emission axis.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct NiPSysMeshEmitter
{
	char pad00[0xE0];
	uint32_t velocityType;   // +0xE0
	uint32_t emissionType;   // +0xE4
	char padE8[8];
	NiPoint3 emissionAxis;   // +0xF0
};

void FUN_141c62d10(NiPSysMeshEmitter* self, NiStream* stream);
void FUN_141bba070(NiStream* stream);

void FUN_141c58a50(NiPSysMeshEmitter* self, NiStream* stream)
{
	FUN_141c62d10(self, stream);
	FUN_141bba070(stream);
	StreamRead(stream, &self->velocityType, 4);
	StreamRead(stream, &self->emissionType, 4);
	FUN_141b8f960(&self->emissionAxis, stream);
}
}   // namespace f4m_141c58a50

// @f4 0x141c58bd0
namespace f4m_141c58bd0 {
// src: PC_PDB_2019 0x141c58bd0
class NiStream;

class NiPSysMeshEmitter
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

extern bool FUN_141c62ea0(NiPSysMeshEmitter* emitter, NiStream& kStream);

// src: PC_PDB_2019 0x141c58bd0
bool NiPSysMeshEmitter::RegisterStreamables(NiStream& kStream)
{
    return FUN_141c62ea0(this, kStream);
}
}   // namespace f4m_141c58bd0

// @f4 0x141c58be0
namespace f4m_141c58be0 {
class NiBinaryStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t position;
};

class NiObject;

class NiStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void SaveLinkID(NiObject* object);

    uint8_t unk08[0x3a0 - 8];
    NiBinaryStream* output;
};

__forceinline void WriteValue(NiStream* stream, const void* value) {
    NiBinaryStream* output = stream->output;
    output->position += output->Write(value, 4);
}

struct NiBoundData {
    void FUN_141b8f9f0(NiStream* stream);
};

struct NiSkinPartitionHolder {
    void FUN_141c62eb0(NiStream* stream);
    void FUN_141c58be0(NiStream* stream);

    uint8_t unk00[0xb8];
    NiObject** objects;
    uint8_t unkc0[2];
    uint16_t objectCount;
    uint8_t unkc4[0x1c];
    uint32_t first;
    uint32_t second;
    uint8_t unke8[8];
    NiBoundData bound;
};

// Saves the holder to the stream.
void NiSkinPartitionHolder::FUN_141c58be0(NiStream* stream) {
    FUN_141c62eb0(stream);
    uint32_t count = objectCount;
    WriteValue(stream, &count);
    for (uint32_t i = 0; i < count; ++i) {
        stream->SaveLinkID(objects[i]);
    }
    WriteValue(stream, &first);
    WriteValue(stream, &second);
    bound.FUN_141b8f9f0(stream);
}
}   // namespace f4m_141c58be0
