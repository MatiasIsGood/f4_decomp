// src/f4staging/f4blk_1401d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x1401d1000
namespace f4m_1401d1000 {
extern void FUN_1401d15b0(void* value);

void FUN_1401d1000(void*, void* value)
{
    FUN_1401d15b0(value);
}
}   // namespace f4m_1401d1000

// @f4 0x1401d1010
namespace f4m_1401d1010 {
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** FUN_1401d1010(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}
}   // namespace f4m_1401d1010

// @f4 0x1401d1030
namespace f4m_1401d1030 {
struct Object
{
	unsigned short u0;
};


Object* FUN_1401d1030(Object* apThis)
{
	apThis->u0 = 0;
	return apThis;
}
}   // namespace f4m_1401d1030

// @f4 0x1401d1040
namespace f4m_1401d1040 {
uint64_t FUN_1401d1040(uint64_t value)
{
    return value;
}
}   // namespace f4m_1401d1040

// @f4 0x1401d1050
namespace f4m_1401d1050 {
// Returns the object itself.
void* FUN_1401d1050(void* self) { return self; }
}   // namespace f4m_1401d1050

// @f4 0x1401d1060
namespace f4m_1401d1060 {
// Returns the object itself.
void* FUN_1401d1060(void* self) { return self; }
}   // namespace f4m_1401d1060

// @f4 0x1401d1070
namespace f4m_1401d1070 {
// Returns the object itself.
void* FUN_1401d1070(void* self) { return self; }
}   // namespace f4m_1401d1070

// @f4 0x1401d1080
namespace f4m_1401d1080 {
// Returns the object itself.
void* FUN_1401d1080(void* self) { return self; }
}   // namespace f4m_1401d1080

// @f4 0x1401d1090
namespace f4m_1401d1090 {
// Returns the object itself.
void* FUN_1401d1090(void* self) { return self; }
}   // namespace f4m_1401d1090

// @f4 0x1401d10a0
namespace f4m_1401d10a0 {
// Returns the object itself.
void* FUN_1401d10a0(void* self) { return self; }
}   // namespace f4m_1401d10a0

// @f4 0x1401d10b0
namespace f4m_1401d10b0 {
// Returns the object itself.
void* FUN_1401d10b0(void* self) { return self; }
}   // namespace f4m_1401d10b0

// @f4 0x1401d10c0
namespace f4m_1401d10c0 {
// src: PC_PDB_2019 0x1401d10c0 (declaration types; members are read and written at byte offsets)

uint64_t FUN_1401d10c0(uint8_t* a0)
{
    *(uint32_t*)(a0) = 0;
    *(uint64_t*)(a0 + 0x8) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x18) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    ((uint64_t*)(a0 + 0x28))[0] = (uint64_t)3;
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x38) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x48) = 0;
    *(uint32_t*)(a0 + 0x5c) = 0;
    *(uint32_t*)(a0 + 0x80) = 0;
    *(uint32_t*)(a0 + 0x4c) = 0x3f800000;
    *(uint32_t*)(a0 + 0x50) = 0x3f800000;
    *(uint64_t*)(a0 + 0x54) = (uint64_t)0x3f800000;
    *(uint32_t*)(a0 + 0x60) = 0x3f800000;
    *(uint32_t*)(a0 + 0x64) = 0x3f800000;
    *(uint64_t*)(a0 + 0x68) = (uint64_t)0x3f800000;
    *(uint32_t*)(a0 + 0x70) = 6;
    *(uint32_t*)(a0 + 0x74) = 7;
    *(uint64_t*)(a0 + 0x78) = (uint64_t)1;
    return (uint64_t)a0;
}
}   // namespace f4m_1401d10c0

// @f4 0x1401d1140
namespace f4m_1401d1140 {
struct Object;

struct Object
{
	unsigned char u0;
	char pad01[0x7];
	unsigned __int64 u8;
};



Object* FUN_1401d1140(Object* apThis, unsigned char auiArg1)
{
	apThis->u0 = (unsigned char)auiArg1;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1401d1140

// @f4 0x1401d1150
namespace f4m_1401d1150 {
extern uint8_t DAT_145c0a7c8;

struct RefCounted_1401d1150 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;                          
};

struct LookupResult_1401d1150 {
    void* unk00;                            
    void* unk08;                            
    void* unk10;                            
    void* unk18;                            
    void* unk20;                            
    void* unk28;                            
    void* unk30;                            
    void* unk38;                            
    void* unk40;                            
    void* unk48;                            
    void* unk50;                            
    void* unk58;                            
    void* unk60;                            
    void* unk68;                            
    void* unk70;                            
    void* unk78;                            
    void* unk80;                            
    void* unk88;                            
    void* unk90;                            
    void* unk98;                            
    void* unka0;                            
    void* unka8;                            
    void* unkb0;                            
    void* unkb8;                            
    RefCounted_1401d1150* found;            
};

struct Target_1401d1150 {
    RefCounted_1401d1150* first;            
    RefCounted_1401d1150* second;           
};

LookupResult_1401d1150* FUN_141b97e00(RefCounted_1401d1150* key, void* data);

Target_1401d1150* FUN_1401d1150(Target_1401d1150* target, RefCounted_1401d1150* __restrict incoming)
{
    target->first = 0;
    (&target->second)[0] = incoming;
    if (incoming != 0)
        _InterlockedIncrement(&incoming->refCount);

    LookupResult_1401d1150* result = FUN_141b97e00(incoming, &DAT_145c0a7c8);
    if (result != 0) {
        RefCounted_1401d1150* value = result->found;
        RefCounted_1401d1150* previous = target->first;
        if (previous != value) {
            if (value != 0)
                _InterlockedIncrement(&value->refCount);
            target->first = value;
            if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
                previous->unk08();
        }
    }
    return target;
}
}   // namespace f4m_1401d1150

// @f4 0x1401d11c0
namespace f4m_1401d11c0 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	volatile unsigned short u28;
	volatile unsigned char u2a;
};
extern void* DAT_142c5e0f8[];
void FUN_141b97f10(Object* apThis);

Object* FUN_1401d11c0(Object* apThis)
{
	FUN_141b97f10(apThis);
	apThis->pVtable = DAT_142c5e0f8;
	apThis->u28 = 0xec;
	apThis->u2a = 0;
	return apThis;
}
}   // namespace f4m_1401d11c0

// @f4 0x1401d11f0
namespace f4m_1401d11f0 {
uint64_t FUN_141baac60(uint64_t);

uint64_t FUN_1401d11f0(uint64_t arg1)
{
    uint64_t loopValue1 = arg1;
    uint32_t loopValue2 = 5;
    do {
        FUN_141baac60(loopValue1);
        loopValue1 = (loopValue1 + 16);
        loopValue2 = (loopValue2 - 1);
    } while (static_cast<int32_t>(loopValue2) >= 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x3f;
    *reinterpret_cast<uint32_t*>(arg1 + 0x64) = 0x3f;
    return arg1;
}
}   // namespace f4m_1401d11f0

// @f4 0x1401d1270
namespace f4m_1401d1270 {
extern char DAT_142c5df98;

struct VtableObject {
    void* vtable;
};

void FUN_141b97f10(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1401d1270(VtableObject* object)
{
    FUN_141b97f10(object);
    object->vtable = &DAT_142c5df98;
    return object;
}
}   // namespace f4m_1401d1270

// @f4 0x1401d12c0
namespace f4m_1401d12c0 {
namespace std
{
    struct _Container_proxy;

    struct __declspec(dllimport) _Container_base12
    {
        ~_Container_base12() throw();
        void _Orphan_all();
        _Container_proxy* _Myproxy;
    };
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeContainerProxy(void* proxy)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, proxy, false);
}

void FUN_1401d12c0(std::_Container_base12* container)
{
    container->_Orphan_all();
    FreeContainerProxy(container->_Myproxy);
    container->_Myproxy = 0;
    container->~_Container_base12();
}
}   // namespace f4m_1401d12c0

// @f4 0x1401d1320
namespace f4m_1401d1320 {
namespace std {
struct __declspec(dllimport) _Container_base12
{
    void _Orphan_all();
    ~_Container_base12();
};
}

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

struct Object_1401d1320 : std::_Container_base12
{
    void* buffer;
};

void FUN_1401d1320(Object_1401d1320* collection)
{
    collection->_Orphan_all();
    void* buffer = collection->buffer;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
    collection->buffer = 0;
    collection->_Container_base12::~_Container_base12();
}
}   // namespace f4m_1401d1320

// @f4 0x1401d13a0
namespace f4m_1401d13a0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct String_1401d13a0 {
    union {
        char buf[16];
        char* ptr;
    };
    uint64_t size;
    uint64_t capacity;

    void FUN_1401d13a0();
};

void String_1401d13a0::FUN_1401d13a0()
{
    if (capacity >= 16) {
        char* p = ptr;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
    }
    capacity = 15;
    size = 0;
    buf[0] = 0;
}
}   // namespace f4m_1401d13a0

// @f4 0x1401d1410
namespace f4m_1401d1410 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1401d2120(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* proxy, bool aligned);

namespace std {
struct _Container_base12 {
    void __declspec(dllimport) _Orphan_all();
    __declspec(dllimport) ~_Container_base12();
    void* _Myproxy;                   
};
}

void FUN_1401d1410(std::_Container_base12* container)
{
    FUN_1401d2120(container);
    container->_Orphan_all();
    void* proxy = container->_Myproxy;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, proxy, false);
    container->_Myproxy = 0;
    container->~_Container_base12();
}
}   // namespace f4m_1401d1410

// @f4 0x1401d1500
namespace f4m_1401d1500 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1401d1500_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1401d1500_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1401d1500_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint8_t unknown0[16];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

void FUN_1401d1500(const ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->field20;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1401d1500_1f*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = typed1->field18;
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface1401d1500_34*>(value341)->Invoke();
        }
    }
    const uint64_t value551 = typed1->field10;
    if (!(value551 == 0)) {
        const uint32_t atomicValue641 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value551)->value));
        if (!(atomicValue641 != 0)) {
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value551);
            reinterpret_cast<DispatchInterface1401d1500_49*>(value551)->Invoke();
        }
    }
}
}   // namespace f4m_1401d1500

// @f4 0x1401d1560
namespace f4m_1401d1560 {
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

// Two reference-counted pointers; FUN_1401d1560 releases both, the second first.
struct PointerPair_1401d1560
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_1401d1560();
};

void PointerPair_1401d1560::FUN_1401d1560()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1401d1560

// @f4 0x1401d15b0
namespace f4m_1401d15b0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

struct StringHolder_1401d15b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* buffer;
    uint64_t unk20;
    void* unk28;
    uint64_t capacity;
};

void FUN_1401d15b0(StringHolder_1401d15b0* holder)
{
    if (holder->capacity >= 0x10)
    {
        void* buffer = holder->buffer;

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
    }

    holder->capacity = 0xf;
    holder->unk28 = 0;
    *(uint8_t*)&holder->buffer = 0;
}
}   // namespace f4m_1401d15b0

// @f4 0x1401d1640
namespace f4m_1401d1640 {
extern "C" void FUN_141b0f450(void* manager, BSSpinLock* lock);
extern "C" void FUN_1401d1410(void* self);
extern "C" void FUN_1401d1480(void* self);

extern BSSpinLock DAT_1438cce00;

extern MemoryManager DAT_1438cc980;

// Small-string storage shared by the two text members.
union StringData {
    char buf[16];
    void* block;
};

struct Text {
    StringData data;
    uint64_t size;
    uint64_t capacity;
};

// The owner of the text members and of the two containers that precede them.
struct Owner {
    char container0[0x28];
    char container1[0x28];
    Text text1;
    char unknown[0x28];
    Text text2;
};

void FUN_1401d1640(Owner* self)
{
    if (self->text2.capacity >= 0x10) {
        void* block = self->text2.data.block;
        if (DAT_1438cce00.owningThread != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
    }
    self->text2.capacity = 0xf;
    self->text2.size = 0;
    self->text2.data.buf[0] = 0;
    if (self->text1.capacity >= 0x10) {
        void* block = self->text1.data.block;
        if (DAT_1438cce00.owningThread != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
    }
    self->text1.capacity = 0xf;
    self->text1.size = 0;
    self->text1.data.buf[0] = 0;
    FUN_1401d1480(&self->container1);
    FUN_1401d1410(self);
}
}   // namespace f4m_1401d1640

// @f4 0x1401d1720
namespace f4m_1401d1720 {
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
RefCell42a* FUN_1401d1720(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_1401d1720

// @f4 0x1401d17b0
namespace f4m_1401d17b0 {
struct NiRTTI;
struct NiNode;
struct NiSwitchNode;
struct NiTimeController;
struct NiExtraDataContainer;
struct NiCollisionObject;

struct FixedString
{
    const void* entry;
};

struct NiTransform
{
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct NiBound
{
    float center[3];
    float radius;
};

struct NiAVObject
{
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual NiAVObject* IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsBhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void ApplyLocalTransformToWorld();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool culled);

    uint32_t referenceCount;
    FixedString name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
};

struct MarkerCullVisitor
{
    bool culled;
    NiAVObject* fadeRoot;
};

const char* FUN_141b41fe0(const FixedString* name);
const char* FUN_140053f30(const char* text, const char* substring);

uint32_t FUN_1401d17b0(MarkerCullVisitor* visitor, NiAVObject* object)
{
    const uint64_t fadeVisibilityFlag = 1ull << 30;
    if (object)
    {
        if (!visitor->fadeRoot)
        {
            visitor->fadeRoot = ((static_cast<uint8_t>(object->flags >> 14) & uint8_t(1)) == uint8_t(1)) ? object->IsFadeNode() : nullptr;
        }

        const char* name = FUN_141b41fe0(&object->name);
        if (name && *name &&
            (FUN_140053f30(name, "EditorMarker") ||
             FUN_140053f30(name, "LRTMarker") ||
             FUN_140053f30(name, "AnimInteractionMarker") ||
             FUN_140053f30(name, "FurnitureMarker")))
        {
            object->SetAppCulled(visitor->culled);
            if (visitor->fadeRoot)
            {
                visitor->fadeRoot->flags &= ~fadeVisibilityFlag;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401d17b0

// @f4 0x1401d18a0
namespace f4m_1401d18a0 {
class Arg1;
class Type1_28;

struct Member10_Arg1
{
	char data[0x18];
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
	char pad08[0x8];
	Member10_Arg1 k10;
	Type1_28* p28;
};

class Type1_28
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61(Arg1*);
};

extern unsigned char DAT_14378f110;
extern unsigned char DAT_14378f0f8;
extern char DAT_142c5e270[];
unsigned __int64 FUN_141b41fe0(void*);
unsigned __int64 FUN_140053f30(unsigned __int64, void*);

unsigned int FUN_1401d18a0(void*, Arg1* apArg1)
{
	unsigned __int64 r0 = FUN_141b41fe0(&apArg1->k10);
	unsigned __int64 v1;
	v1 = r0;
	if (r0)
	{
	unsigned __int64 r1 = FUN_141b41fe0(&apArg1->k10);
	unsigned __int64 r2 = FUN_140053f30(r1, DAT_142c5e270);
	if (r2)
	{
	if (DAT_14378f110)
	{
	apArg1->V45(!DAT_14378f0f8);
	return 2;
	}
	Type1_28* v0 = apArg1->p28;
	if (v0)
	{
	v0->V61(apArg1);
	}
	return 2;
	}
	v1 = r2;
	}
	return 0;
}
}   // namespace f4m_1401d18a0

// @f4 0x1401d1940
namespace f4m_1401d1940 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
    Object3* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1401d1940(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m18 != 0)
    {
        Object3* value2 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m10 != 0)
    {
        Object4* value3 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value3->vf1();
        }
    }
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
}   // namespace f4m_1401d1940

// @f4 0x1401d19e0
namespace f4m_1401d19e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401d15b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401d19e0(void* object, uint32_t flags)
{
    FUN_1401d15b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d19e0

// @f4 0x1401d1a40
namespace f4m_1401d1a40 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b977b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401d1a40(void* object, uint32_t flags)
{
    FUN_141b977b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d1a40

// @f4 0x1401d1aa0
namespace f4m_1401d1aa0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b977b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401d1aa0(void* object, uint32_t flags)
{
    FUN_141b977b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d1aa0

// @f4 0x1401d1bd0
namespace f4m_1401d1bd0 {
// Returns the address of an element in a 16-byte-strided array rooted at base.
char* FUN_1401d1bd0(char* base, uint32_t index)
{
    return base + (uint64_t)index * 16;
}
}   // namespace f4m_1401d1bd0

// @f4 0x1401d1be0
namespace f4m_1401d1be0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a0a0;

class NiAlphaProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAlphaProperty::GetRTTI() const
{
    return &DAT_145c0a0a0;
}
}   // namespace f4m_1401d1be0

// @f4 0x1401d1bf0
namespace f4m_1401d1bf0 {
class NiRTTI;
extern const NiRTTI DAT_145c0a088;

class NiProperty {
public:
    virtual const NiRTTI* FUN_1401d1bf0() const;
};

const NiRTTI* NiProperty::FUN_1401d1bf0() const
{
    return &DAT_145c0a088;
}
}   // namespace f4m_1401d1bf0

// @f4 0x1401d1c00
namespace f4m_1401d1c00 {
// A four-component float record; only the fourth component is read here.
struct FloatRecord {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
};

// Returns the fourth float component of the record.
float FUN_1401d1c00(FloatRecord* record)
{
    return record->unk0C;
}
}   // namespace f4m_1401d1c00

// @f4 0x1401d1c10
namespace f4m_1401d1c10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1401d1c10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401d1c10

// @f4 0x1401d1c20
namespace f4m_1401d1c20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* FUN_1401d1c20(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1401d1c20

// @f4 0x1401d1c30
namespace f4m_1401d1c30 {
struct UnkObject {
    float unk00;
};

float FUN_1401d1c30(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1401d1c30

// @f4 0x1401d1c40
namespace f4m_1401d1c40 {
// src: reasoned name

extern unsigned char DAT_1458d4f10[];

void* FUN_1401d1c40()
{
    return DAT_1458d4f10;
}
}   // namespace f4m_1401d1c40

// @f4 0x1401d1c50
namespace f4m_1401d1c50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1401d1c50(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1401d1c50

// @f4 0x1401d1c60
namespace f4m_1401d1c60 {
struct Object_1401d1c60
{
    uint32_t FUN_1401d1c60() const;

    uint8_t unk00[0x18];
    uint32_t unkBits : 5; // 0x18
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_1401d1c60::FUN_1401d1c60() const
{
    return flag;
}
}   // namespace f4m_1401d1c60

// @f4 0x1401d1c70
namespace f4m_1401d1c70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* FUN_1401d1c70(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1401d1c70

// @f4 0x1401d1c80
namespace f4m_1401d1c80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t unk2C;
};

void* FUN_1401d1c80(UnkObject* self) {
    return &self->unk2C;
}
}   // namespace f4m_1401d1c80

// @f4 0x1401d1c90
namespace f4m_1401d1c90 {
extern "C" {
    
    int32_t FUN_141b477e0();
}














void FUN_1401d1c90(int32_t* out_val) {
    int32_t result = FUN_141b477e0();
    
    
    out_val[0] &= 0x80000000;
    
    
    out_val[0] |= result;
}
}   // namespace f4m_1401d1c90

// @f4 0x1401d1d20
namespace f4m_1401d1d20 {
void FUN_1401d1d20(void* alphaProperty, bool enabled)
{
    char* property = static_cast<char*>(alphaProperty);
    uint16_t& flags = *reinterpret_cast<uint16_t*>(property + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1;
}
}   // namespace f4m_1401d1d20

// @f4 0x1401d1d40
namespace f4m_1401d1d40 {
extern "C" void FUN_1401d1d40(void* rcx, uint8_t r8)
{
    uint16_t* target = (uint16_t*)((uint8_t*)rcx + 0x28);

    if (r8 != 0)
    {
        *target |= 0x200;
    }
    else
    {
        *target &= 0xfdff;
    }
}
}   // namespace f4m_1401d1d40

// @f4 0x1401d1d60
namespace f4m_1401d1d60 {
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk08() = 0;

    long refCount;     
    uint32_t unk0c;
};

struct RefHolder1d1d60_1401d1d60
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedObject* target;  
};

void FUN_1401d1d60(RefHolder1d1d60_1401d1d60* holder, RefCountedObject* incoming)
{
    RefCountedObject* previous = holder->target;

    if (previous != incoming)
    {
        if (incoming != nullptr)
            _InterlockedIncrement(&incoming->refCount);

        holder->target = incoming;

        if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }
}
}   // namespace f4m_1401d1d60

// @f4 0x1401d1d90
namespace f4m_1401d1d90 {
void FUN_1401d1d90(uint16_t* value, bool enable, uint16_t mask)
{
    if (enable)
        *value |= mask;
    else
        *value &= ~mask;
}
}   // namespace f4m_1401d1d90

// @f4 0x1401d1db0
namespace f4m_1401d1db0 {
struct Object
{
    uint8_t unknown000[0x28];
    uint16_t flags;
};

void FUN_1401d1db0(Object* object, bool enable, uint16_t mask)
{
    if (enable)
        object->flags |= mask;
    else
        object->flags &= ~mask;
}
}   // namespace f4m_1401d1db0

// @f4 0x1401d1dd0
namespace f4m_1401d1dd0 {
struct Object
{
    uint8_t unknown000[0x28];
    uint16_t flags;
};

void FUN_1401d1dd0(Object* object, uint16_t value)
{
    value <<= 5;
    object->flags &= 0xfe1f;
    object->flags |= value;
}
}   // namespace f4m_1401d1dd0

// @f4 0x1401d1df0
namespace f4m_1401d1df0 {
struct SharedDataBlock
{
    long refCount;
};

void FUN_1401d1940(SharedDataBlock* block, int flags);

struct SharedDataUser
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    int limit;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    SharedDataBlock* block;
};

void FUN_1427bc4c0(SharedDataUser* user);

// src: reasoned name (swaps the shared block reference, resets the limit, then refreshes)
void SharedDataUser_SetBlock(SharedDataUser* user, SharedDataBlock* block)
{
    if (block)
        _InterlockedIncrement(&block->refCount);
    user->limit = 0x7fffffff;
    if (user->block && _InterlockedDecrement(&user->block->refCount) == 0 && user->block)
        FUN_1401d1940(user->block, 1);
    user->block = block;
    FUN_1427bc4c0(user);
}
}   // namespace f4m_1401d1df0

// @f4 0x1401d1ec0
namespace f4m_1401d1ec0 {
uint32_t FUN_1401d1ec0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint16_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x28) & static_cast<uint16_t>(0xffe1));
    *reinterpret_cast<uint16_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x28) | (static_cast<uint16_t>(arg2) + static_cast<uint16_t>(arg2)));
    return 0xffe1;
}
}   // namespace f4m_1401d1ec0

// @f4 0x1401d1ee0
namespace f4m_1401d1ee0 {
struct Object
{
    uint8_t unknown000[0x28];
    uint16_t flags;
};

void FUN_1401d1ee0(Object* object, uint16_t bits)
{
    object->flags = (object->flags & 0xe3ff) | (bits << 0xa);
}
}   // namespace f4m_1401d1ee0

// @f4 0x1401d1f00
namespace f4m_1401d1f00 {
class NiAlphaProperty;

int FUN_1401d1f00(const NiAlphaProperty*)
{
    return 0;
}
}   // namespace f4m_1401d1f00

// @f4 0x1401d1f60
namespace f4m_1401d1f60 {
struct StringBuffer {
    uint8_t* data;
    uint8_t pad8[0x8];
    uint64_t size;
    uint64_t capacity;
};

void FUN_1401d1f60(StringBuffer* s, uint64_t length)
{
    s->size = length;
    uint8_t* p = s->capacity >= 0x10 ? s->data : (uint8_t*)s;
    p[length] = 0;
}
}   // namespace f4m_1401d1f60

// @f4 0x1401d1f80
namespace f4m_1401d1f80 {
namespace std {
struct _Container_proxy;

// The msvcp110 export the game's code calls (the inline header version is empty without iterator debugging).
struct _Container_base12 {
    __declspec(dllimport) void _Orphan_all();

    _Container_proxy* _Myproxy;
};
}

extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock) throw();  // MemoryManager::Deallocate

// The iterator-debugging proxy holder of a std container whose allocator frees through the MemoryManager.
struct MemoryManagerContainerProxyBase : std::_Container_base12 {
    void _Free_proxy();
};

// src: VS2012 <xmemory>/<vector> (_Free_proxy: orphan every iterator, free the proxy, clear the pointer);
// the owning container type is not known.
void MemoryManagerContainerProxyBase::_Free_proxy()
{
    _Orphan_all();
    void* proxy = _Myproxy;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, proxy, false);
    _Myproxy = 0;
}
}   // namespace f4m_1401d1f80

// @f4 0x1401d1fe0
namespace f4m_1401d1fe0 {
// src: PC_PDB_2019 0x1401d1fe0
// std::_Deque_alloc<0, std::_Deque_base_types<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> > >::_Free_proxy
// Original source file: Shared/Misc/GlobalFunc.cpp

namespace std
{
	// The container base; its orphan bookkeeping is an imported CRT routine.
	class _Container_base12
	{
	public:
		__declspec(dllimport) void _Orphan_all();
	};
}

// The game's build declares this static member with a name Visual C++ 2012 cannot emit
// (it mangles static members as S, the shared symbols bind K), so it is called by its
// placeholder, as the shared header convention allows.
extern "C" void FUN_141b0f450(char* pManager, unsigned int* pInitState);

extern char         DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class _Deque_alloc : public std::_Container_base12
{
public:
	void** _Pmap;

	void _Free_proxy();
};

void _Deque_alloc::_Free_proxy()
{
	_Orphan_all();

	void* pMap = _Pmap;
	if (DAT_1438cce00 != 2) {
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	((MemoryManager*)&DAT_1438cc980)->Deallocate(pMap, false);
	_Pmap = 0;
}
}   // namespace f4m_1401d1fe0
