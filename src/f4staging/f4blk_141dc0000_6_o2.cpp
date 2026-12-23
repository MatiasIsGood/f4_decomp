// src/f4staging/f4blk_141dc0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dc61f0
namespace f4m_141dc61f0 {
void FUN_141d98680();

void FUN_141dc61f0(void)
{
    FUN_141d98680();
    return;
}
}   // namespace f4m_141dc61f0

// @f4 0x141dc6200
namespace f4m_141dc6200 {
void FUN_141dc8480(char* controller, void* argument);
void FUN_141dc89a0(char* controller, void* argument);

// src: RTTI (slot 74 of bhkCharProxyController's vtable, a base at -0x88); the function's name is not known. Forwards
// to FUN_141dc8480 when the flag is set, otherwise to FUN_141dc89a0, for the full controller.
void FUN_141dc6200(char* base, void* argument, bool flag)
{
    char* controller = base + 0x88;
    if (flag) {
        FUN_141dc8480(controller, argument);
    } else {
        FUN_141dc89a0(controller, argument);
    }
}
}   // namespace f4m_141dc6200

// @f4 0x141dc6220
namespace f4m_141dc6220 {
class bhkCharProxyController;

extern const __m128 DAT_143828660;  // the default up vector

// src: RTTI (slot 54 of bhkCharProxyController's vtable); the function's name is not known. Resets the proxy (+0x470):
// clears its state (+0x18) and velocity (+0xB0), and restores the controller's up vector (+0x450).
void FUN_141dc6220(bhkCharProxyController* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(*reinterpret_cast<char**>(bytes + 0x470) + 0x18) = 0;
    *reinterpret_cast<__m128*>(*reinterpret_cast<char**>(bytes + 0x470) + 0xB0) = _mm_setzero_ps();
    *reinterpret_cast<__m128*>(bytes + 0x450) = DAT_143828660;
}
}   // namespace f4m_141dc6220

// @f4 0x141dc6260
namespace f4m_141dc6260 {
void FUN_141dc4350(unsigned __int64, unsigned int);

void FUN_141dc6260(unsigned __int64 auiArg0)
{
	FUN_141dc4350(auiArg0 + 0xfffffffffffffff0, 0);
}
}   // namespace f4m_141dc6260

// @f4 0x141dc6280
namespace f4m_141dc6280 {
class bhkCharProxyController;

// src: RTTI (slot 70 of bhkCharProxyController's vtable); the function's name is not known. Returns the flag byte at
// +0x138 of the controller's proxy (+0x470), or 0 without a proxy.
uint8_t FUN_141dc6280(bhkCharProxyController* object)
{
    const char* proxy = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(object) + 0x470);
    if (proxy) {
        return proxy[0x138];
    }
    return 0;
}
}   // namespace f4m_141dc6280

// @f4 0x141dc62a0
namespace f4m_141dc62a0 {
// src: PC_PDB_2019 0x141dc62a0

class bhkCharacterProxy
{
public:
    unsigned char m_pad_000[0x38];
    void* m_rigidBody;
    unsigned char m_pad_040[0x138 - 0x40];
    bool m_bSubscribed;
};

class bhkCharProxyController
{
public:
    unsigned char m_pad_000[0x468];
    bhkCharacterProxy* m_proxy;

private:
    virtual bool RemovePhysicsStepSubscriptionsImpl();
};

static bool StartSteps(bhkCharacterProxy* proxy)
{
    if (!proxy->m_bSubscribed)
    {
        proxy->m_bSubscribed = true;
        return true;
    }
    return false;
}

bool bhkCharProxyController::RemovePhysicsStepSubscriptionsImpl()
{
    if (!m_proxy->m_bSubscribed)
    {
        if (m_proxy->m_rigidBody)
            StartSteps(m_proxy);
        return true;
    }
    return false;
}
}   // namespace f4m_141dc62a0

// @f4 0x141dc62e0
namespace f4m_141dc62e0 {
// src: PC_PDB_2019 0x141dc62e0
// bhkCharProxyController::RemovePhysicsStepSubscriptionsImpl
//   own field 0x470 is the bhkCharacterProxy*; its 0x138 byte is the enabled
//   flag and its 0x38 pointer is the listener list.

class bhkCharacterProxy
{
public:
    uint8_t pad00[0x38];
    void* list;          // 0x38
    uint8_t pad40[0xf8];
    bool enabled;        // 0x138

    bool IsEnabled() const { return enabled; }
    void Disable() { if (enabled) enabled = false; }
};

class bhkCharProxyController
{
public:
    virtual bool RemovePhysicsStepSubscriptionsImpl();
    uint8_t pad08[0x468];
    bhkCharacterProxy* proxy;   // 0x470
};

bool bhkCharProxyController::RemovePhysicsStepSubscriptionsImpl()
{
    bhkCharacterProxy* p = proxy;
    bool ok = false;
    if (p->enabled) {
        ok = true;
        if (p->list != 0) {
            bool* flag = (bool*)((uint8_t*)p + 0x138);
            if (*flag)
                *flag = false;
        }
    }
    return ok;
}
}   // namespace f4m_141dc62e0

// @f4 0x141dc6320
namespace f4m_141dc6320 {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void FUN_141e1d110(void*);

void FUN_141dc6320(Object* apArg1)
{
    FUN_141e1d110(&apArg1->m460);
}
}   // namespace f4m_141dc6320

// @f4 0x141dc6380
namespace f4m_141dc6380 {
struct HknpBody;  // hknpBody
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<hknpBody*, BSScrapArrayAllocator>
struct HknpBodyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(HknpBodyPtrArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, sizeof(HknpBody*));
    }
}
}   // namespace f4m_141dc6380

// @f4 0x141dc6430
namespace f4m_141dc6430 {
// src: PC_PDB_2019 0x141dc6430
// BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharProxyManager::AddDynamicBodyContactCmd const&>
// (BSHavok/bhkCharProxyController.cpp)

struct hkContactPoint {
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

class bhkCharRigidBodyController;

struct hknpCharacterRigidBody {
    enum ContactType { CONTACT_TYPE_NONE };

    struct ContactPointInfo {
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        unsigned int m_characterShapeKey;
        unsigned int m_otherBodyShapeKey;
        hkEnum<ContactType, unsigned char> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
    };
};

class bhkCharProxyManager {
public:
    struct AddDynamicBodyContactCmd {
        hknpCharacterRigidBody::ContactPointInfo ContactPoint;
        bhkCharRigidBodyController* pOtherController;
    };
};

template <int N>
struct BSTAlignedHeapArrayAllocator {
    class Allocator;
};

template <int N>
class BSTAlignedHeapArrayAllocator<N>::Allocator {
public:
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const bhkCharProxyManager::AddDynamicBodyContactCmd&>(unsigned int, unsigned int, const bhkCharProxyManager::AddDynamicBodyContactCmd&);
}   // namespace f4m_141dc6430

// @f4 0x141dc6630
namespace f4m_141dc6630 {
void FUN_141dd2330(void* element, void* context);

struct Element
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ElementArray
{
    Element* data;
};

void FUN_141dc6630(ElementArray* array, uint32_t start, uint32_t count, void* context)
{
    Element* element = &array->data[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (element != 0)
            FUN_141dd2330(element, context);
        ++element;
    }
}
}   // namespace f4m_141dc6630

// @f4 0x141dc6720
namespace f4m_141dc6720 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141dc6720(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141dc6720

// @f4 0x141dc6770
namespace f4m_141dc6770 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBhkNonSupportContactEventPtrArray& array, BSTEventSinkBhkNonSupportContactEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkNonSupportContactEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141dc6770

// @f4 0x141dc67c0
namespace f4m_141dc67c0 {
struct SearchValue
{
    void* value;
};

struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint8_t unknown010[0x98];
    uint32_t count;
};

int FUN_141dc67c0(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        uint64_t index = startIndex;
        if (result != -1)
            break;
        void** entries;
        if (object->unknown000 & 0x80000000)
            entries = (void**)&object->data;
        else
            entries = (void**)object->data;
        if (entries[index] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_141dc67c0

// @f4 0x141dc6820
namespace f4m_141dc6820 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<bhkNonSupportContactEvent>*, BSTEventSink<bhkNonSupportContactEvent>*>: tells whether two items are the same.
struct BSTEventSinkBhkNonSupportContactEventEqualFunctor {
    bool operator()(const BSTEventSinkBhkNonSupportContactEvent* a, const BSTEventSinkBhkNonSupportContactEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBhkNonSupportContactEventPtrArray& array, BSTEventSinkBhkNonSupportContactEvent*& key, BSTEventSinkBhkNonSupportContactEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBhkNonSupportContactEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141dc6820

// @f4 0x141dc6880
namespace f4m_141dc6880 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBhkNonSupportContactEventPtrArray& array, BSTEventSinkBhkNonSupportContactEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkNonSupportContactEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141dc6880

// @f4 0x141dc68e0
namespace f4m_141dc68e0 {
// An array of up to twenty pointers held inline, growing to a heap block as needed: the capacity sits in
// the first word with its top bit set while the entries are inline.
struct PointerArray_141dc68e0
{
    uint32_t capacityAndStorage;  // 0x00
    union
    {
        void* inlineEntries[20];  // 0x08
        void** heapEntries;       // 0x08
    };
    BSTArrayBase base;            // 0xa8
};

__forceinline void** Entries_141dc68e0(PointerArray_141dc68e0* array)
{
    return array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
}

// Removes the first entry equal to the pointer, keeping the order of the rest.
bool FUN_141dc68e0(PointerArray_141dc68e0* array, void** entry)
{
    uint32_t count = array->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i)
    {
        if (Entries_141dc68e0(array)[i] == *entry)
            index = i;
    }

    if (index != ~0u)
    {
        uint32_t moved = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < moved)
            moved = tail;
        uint32_t source = array->base.size - moved;
        array->base.MoveItems(Entries_141dc68e0(array), index, source, moved, sizeof(void*));
        --array->base.size;
    }
    return index != ~0u;
}
}   // namespace f4m_141dc68e0

// @f4 0x141dc69c0
namespace f4m_141dc69c0 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1[21];
};

TargetObject* FUN_141dc69c0(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0xA8);
    return self;
}
}   // namespace f4m_141dc69c0

// @f4 0x141dc6aa0
namespace f4m_141dc6aa0 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1[21];
};

TargetObject* FUN_141dc6aa0(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0xA8);
    return self;
}
}   // namespace f4m_141dc6aa0

// @f4 0x141dc6c30
namespace f4m_141dc6c30 {
extern uint8_t DAT_142e43a28[];
extern uint32_t DAT_146577330;
void FUN_141b94ee0();
void FUN_141e1ae70(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t * FUN_141dc6c30(uint64_t *argument1)

{
  FUN_141b94ee0();
  *argument1 = (uint64_t)DAT_142e43a28;
  argument1[2] = 0;
  FUN_141e1ae70((uint64_t)(argument1 + 4),(uint64_t)(0x7fffffff),(uint64_t)(0),(uint64_t)(0));
  DAT_146577330 = DAT_146577330 + 1;
  return argument1;
}
}   // namespace f4m_141dc6c30

// @f4 0x141dc6ce0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dc6ce0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141dc6ce0 (symbol map: hknpCharacterProxyCinfo::hknpCharacterProxyCinfo(), vtable
//      ??_7hknpCharacterProxyCinfo@@6B@; field names follow the Havok 2014 character proxy cinfo)

class hknpShape;
class hknpWorld;

// src: RTTI
struct hknpCharacterProxyCinfo : public hkReferencedObject
{
    hknpCharacterProxyCinfo();

    hkVector4 m_position;                       // 10
    hkQuaternion m_orientation;                 // 20
    hkVector4 m_velocity;                       // 30
    hkReal m_dynamicFriction;                   // 40
    hkReal m_staticFriction;                    // 44
    hkReal m_keepContactTolerance;              // 48
    hkVector4 m_up;                             // 50
    const hknpShape* m_shape;                   // 60
    hknpWorld* m_world;                         // 68
    hkUlong m_userData;                         // 70
    hkUint32 m_collisionFilterInfo;             // 78
    hkReal m_keepDistance;                      // 7c
    hkReal m_contactAngleSensitivity;           // 80
    hkUint32 m_userPlanes;                      // 84
    hkReal m_maxCharacterSpeedForSolver;        // 88
    hkReal m_characterStrength;                 // 8c
    hkReal m_characterMass;                     // 90
    hkReal m_maxSlope;                          // 94
    hkReal m_penetrationRecoverySpeed;          // 98
    int m_maxCastIterations;                    // 9c
    hkBool m_refreshManifoldInCheckSupport;     // a0
    hkBool m_presenceInWorld;                   // a1
};

hknpCharacterProxyCinfo::hknpCharacterProxyCinfo()
{
    m_position.setZero();
    m_orientation.setIdentity();
    m_velocity.setZero();
    m_dynamicFriction = 1.0f;
    m_staticFriction = 0.0f;
    m_keepContactTolerance = 0.1f;
    m_up.set(0.0f, 1.0f, 0.0f, 0.0f);
    m_shape = 0;
    m_world = 0;
    m_userData = 0;
    m_collisionFilterInfo = 0;
    m_keepDistance = 0.05f;
    m_contactAngleSensitivity = 10.0f;
    m_userPlanes = 4;
    m_maxCharacterSpeedForSolver = 10.0f;
    m_characterStrength = 3.40282e+38f;   // HK_REAL_MAX
    m_characterMass = 0.0f;
    m_maxSlope = 3.14159265358979f * 0.5f;   // HK_REAL_PI * 0.5f
    m_penetrationRecoverySpeed = 1.0f;
    m_maxCastIterations = 10;
    m_refreshManifoldInCheckSupport = false;
    m_presenceInWorld = false;
}
}   // namespace f4m_141dc6ce0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dc6d90
namespace f4m_141dc6d90 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_142e439b8[];

Object* FUN_141dc6d90(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e439b8;
	return apThis;
}
}   // namespace f4m_141dc6d90

// @f4 0x141dc6db0
namespace f4m_141dc6db0 {
// FUN_141dc6db0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141dc6db0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141dc6db0 {
    void FUN_141dc6db0();

    SmallArrayAllocator_141dc6db0 allocator;  // 00
    BSTArrayBase              base;       // A8
};

void SmallArray_141dc6db0::FUN_141dc6db0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141dc6db0

// @f4 0x141dc6e90
namespace f4m_141dc6e90 {
// FUN_141dc6e90: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141dc6e90 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141dc6e90 {
    void FUN_141dc6e90();

    SmallArrayAllocator_141dc6e90 allocator;  // 00
    BSTArrayBase              base;       // A8
};

void SmallArray_141dc6e90::FUN_141dc6e90()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141dc6e90

// @f4 0x141dc6ee0
namespace f4m_141dc6ee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141dc6ee0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141dc6ee0

// @f4 0x141dc6f20
namespace f4m_141dc6f20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141dc6f20(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dc6f20

// @f4 0x141dc6f70
namespace f4m_141dc6f70 {
struct Counter_141dc6f70 {
    virtual void Unused0();
    virtual void Destroy();
    volatile long refCount;
};

struct Counted_141dc6f70 {
    char unused0[0x10];
    Counter_141dc6f70 counter;
};

// Assigns a reference-counted object to the holder: a reference is taken on the new one (+0x18) and the old one's
// counter (+0x10) is released, destroying it at zero. Returns the holder.
Counted_141dc6f70** FUN_141dc6f70(Counted_141dc6f70** holder, Counted_141dc6f70* object)
{
    Counted_141dc6f70* old = *holder;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->counter.refCount);
        }
        *holder = object;
        if (old) {
            Counter_141dc6f70* counter = &old->counter;
            if (_InterlockedDecrement(&counter->refCount) == 0) {
                counter->Destroy();
            }
        }
    }
    return holder;
}
}   // namespace f4m_141dc6f70
