// src/f4staging/f4blk_140830000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x140834030
namespace f4m_140834030 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140834030(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140834030

// @f4 0x140834070
namespace f4m_140834070 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_140834070(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_140834070

// @f4 0x1408340b0
namespace f4m_1408340b0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1408340b0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1408340b0

// @f4 0x140834210
namespace f4m_140834210 {
extern void* DAT_145a59060;
extern const void* const DAT_142d073a8[];
void FUN_141720f30(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSAlignBoneModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSAlignBoneModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d073a8;
    DAT_145a59060 = nullptr;
    FUN_141720f30(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140834210

// @f4 0x140834350
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_140834350 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    void FUN_141ba94c0(const NiMatrix3& arRotation);  // FromRotation
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 0x00
    float m_Translate[3];   // 0x30
    float m_fScale;         // 0x3c
};

// Translation, rotation and scale as laid out by hkQsTransformf.
struct QsTransformLayout
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

extern const __m128 DAT_142c49380;  // xyz lane mask

// NI2HKNS: converts a Gamebryo transform to a Havok translation/rotation/scale transform.
QsTransformLayout& FUN_140834350(QsTransformLayout& arhkTran, NiTransform const& arNiTran)
{
    NiQuaternion rotation;
    rotation.FUN_141ba94c0(arNiTran.m_Rotate);

    arhkTran.m_rotation.m_vec(0) = rotation.m_fX;
    arhkTran.m_rotation.m_vec(1) = rotation.m_fY;
    arhkTran.m_rotation.m_vec(2) = rotation.m_fZ;
    arhkTran.m_rotation.m_vec(3) = rotation.m_fW;
    arhkTran.m_rotation.normalize();

    __m128 translateAndScale = *reinterpret_cast<const __m128*>(arNiTran.m_Translate);
    arhkTran.m_translation.m_quad = _mm_and_ps(DAT_142c49380, translateAndScale);
    arhkTran.m_scale.m_quad = _mm_shuffle_ps(translateAndScale, translateAndScale, 0xff);
    return arhkTran;
}
}   // namespace f4m_140834350
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x140834670
namespace f4m_140834670 {
// addr: 0x140834670
// src: PC_PDB_2019 0x140834670
// src: reasoned, Havok quaternion product of the first and second operand


struct hkQuaternionf_140834670
{
    __m128 m_vec;    // 0x00
};

void FUN_140834670(hkQuaternionf_140834670* self, const hkQuaternionf_140834670* q0, const hkQuaternionf_140834670* q1)
{
    const __m128 a = q0->m_vec;
    const __m128 b = q1->m_vec;
    const __m128 aw = _mm_shuffle_ps(a, a, 0xff);
    const __m128 bw = _mm_shuffle_ps(b, b, 0xff);
    const __m128 c0 = _mm_mul_ps(a, _mm_shuffle_ps(b, b, 0xc9));
    const __m128 c1 = _mm_mul_ps(_mm_shuffle_ps(a, a, 0xc9), b);
    __m128 v = _mm_shuffle_ps(_mm_sub_ps(c0, c1), _mm_sub_ps(c0, c1), 0xc9);
    v = _mm_add_ps(v, _mm_mul_ps(aw, b));
    v = _mm_add_ps(v, _mm_mul_ps(bw, a));
    const __m128 x2 = _mm_mul_ps(b, a);
    const __m128 d = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0)), _mm_shuffle_ps(x2, x2, 0xaa));
    const __m128 w = _mm_sub_ps(_mm_mul_ps(bw, aw), d);
    self->m_vec = _mm_shuffle_ps(v, _mm_unpackhi_ps(v, w), 0xc4);
}
}   // namespace f4m_140834670

// @f4 0x140834840
namespace f4m_140834840 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140834840(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140834840

// @f4 0x140834890
namespace f4m_140834890 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140834890(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140834890

// @f4 0x1408348e0
namespace f4m_1408348e0 {
extern "C" void FUN_141720f70(void* self);
extern "C" void* DAT_142d074f8;
extern "C" void* DAT_145a590b0;

struct BSLookAtModifierInterface_1408348e0 {
    void* vtable;
    uint64_t unk08;
};

extern "C" BSLookAtModifierInterface_1408348e0* FUN_1408348e0(BSLookAtModifierInterface_1408348e0* self)
{
    FUN_141720f70(self);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145a590b0 = p - 8;
    } else {
        DAT_145a590b0 = nullptr;
    }
    self->vtable = &DAT_142d074f8;
    return self;
}
}   // namespace f4m_1408348e0

// @f4 0x140834960
namespace f4m_140834960 {
extern "C" bool FUN_140db88e0(void* self);
extern "C" float* FUN_140db8900(void* self);

struct Cls_140834960_b {
    void* unk00;
    void* unk08;
};

struct Cls_140834960_c {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x300 - 0x1b];
    void* unk300;
    uint8_t unk308[0x380 - 0x308];
    void* unk380;
};

extern "C" void FUN_140834960(Cls_140834960_c* self, Cls_140834960_b* b, uint8_t* outFlag, float* outVec)
{
    *outFlag = 0;
    void* rax = b->unk08;
    if (rax == nullptr) {
        rax = b->unk00;
        rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x80);
        if (rax == nullptr) {
            return;
        }
    }
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x30);
    if (rbx == nullptr) {
        return;
    }
    rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x380);
    if (rbx == nullptr) {
        return;
    }
    Cls_140834960_c* c = static_cast<Cls_140834960_c*>(rbx);
    if (c->unk1a != 0x41) {
        return;
    }
    if (c->unk300 == nullptr) {
        return;
    }
    bool r = FUN_140db88e0(c);
    *outFlag = r;
    float* v = FUN_140db8900(c);
    float x = v[0];
    float y = v[1];
    float z = v[2];
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(outVec) + 0xc) = 0;
    outVec[0] = x;
    outVec[1] = y;
    outVec[2] = z;
}
}   // namespace f4m_140834960

// @f4 0x140834a10
namespace f4m_140834a10 {
void FUN_140f92b90(void*, void*, void*);

void FUN_140834a10(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140f92b90(apArg2, apArg3, apArg3);
}
}   // namespace f4m_140834a10

// @f4 0x140834a30
namespace f4m_140834a30 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_140834a30(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_140834a30(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140834a30

// @f4 0x140834a40
namespace f4m_140834a40 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140834a40(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140834a40

// @f4 0x140834ac0
namespace f4m_140834ac0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140834ac0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140834ac0

// @f4 0x140834b50
namespace f4m_140834b50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140834b50(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140834b50

// @f4 0x140834ba0
namespace f4m_140834ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140834ba0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140834ba0

// @f4 0x140834c20
namespace f4m_140834c20 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140834c20(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140834c20

// @f4 0x140834c40
namespace f4m_140834c40 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140834c40(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140834c40

// @f4 0x140834d10
namespace f4m_140834d10 {
// BSLookAtModifierInterface // src: PDB 1.10.155
struct BSLookAtModifierInterface
{
    const void **__vftable;
};

extern const void *DAT_142d074f8[]; // vtable
extern BSLookAtModifierInterface *DAT_145a590b0; // singleton instance ptr
extern unsigned char DAT_1438cc980[]; // MemoryManager buffer
extern unsigned int DAT_1438cce00; // MemoryManager init fence

// Callees
void FUN_141720f90(BSLookAtModifierInterface *thisPtr); // BSILookAtModifierSingleton::~BSILookAtModifierSingleton
void FUN_141b0f450(unsigned char *buffer, unsigned int *fence); // MemoryManager::UpdateInitState
void FUN_141b0f2e0(unsigned char *buffer, BSLookAtModifierInterface *ptr, int zero); // MemoryManager::Deallocate

// Scalar deleting destructor for BSLookAtModifierInterface // src: PDB 1.10.155
BSLookAtModifierInterface *FUN_140834d10(BSLookAtModifierInterface *thisPtr, int flags)
{
    thisPtr->__vftable = DAT_142d074f8;
    DAT_145a590b0 = nullptr;
    FUN_141720f90(thisPtr);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_140834d10

// @f4 0x140834e20
namespace f4m_140834e20 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140834e20(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140834e20

// @f4 0x140834e70
namespace f4m_140834e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140834e70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140834e70

// @f4 0x140834ec0
namespace f4m_140834ec0 {
class AttractionObjectLOSManager;
extern AttractionObjectLOSManager* DAT_145a59110;
extern unsigned char DAT_14374d014;
struct AttractionCacheEntry;
struct AttractionCacheMap
{
    unsigned char mapTraits[8];
    unsigned char tableTraits[4];
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    unsigned char allocator[8];
    AttractionCacheEntry* pTable;
    AttractionCacheMap() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&DAT_14374d014), pTable(0) {}
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { FUN_141b10fd0(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { FUN_141b10d00(this); } };
struct AttractionCacheArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock { ConstructedSpinLock() { owningThread=0;lockCount=0; } };
struct AttractionSingleton
{
    unsigned char storage;
    AttractionSingleton() { DAT_145a59110 = reinterpret_cast<AttractionObjectLOSManager*>(this); }
};
class AttractionObjectLOSManager : public AttractionSingleton
{
    AttractionCacheMap CachedAttractionObjectLOSMap;
    AttractionCacheArray QueuedCachedAttractionObjectLOSArray;
    ConstructedSpinLock AttractionObjectLOSQueueLock;
public:
    AttractionObjectLOSManager();
    void Clear();
};
// src: PC_PDB_2019 0x140834ec0
AttractionObjectLOSManager::AttractionObjectLOSManager() : AttractionObjectLOSQueueLock(ConstructedSpinLock()) { Clear(); }
}   // namespace f4m_140834ec0

// @f4 0x140834f30
namespace f4m_140834f30 {
struct Object;

struct Member10_Object
{
	char data[0x28];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member38_Object k38;
};

extern unsigned __int64 DAT_145a59110;
void FUN_140834f70();
unsigned __int64 FUN_140836580(void*);
unsigned __int64 FUN_140836630(void*);

void FUN_140834f30(Object* apThis)
{
	FUN_140834f70();
	unsigned __int64 r1 = FUN_140836580(&apThis->k38);
	unsigned __int64 v0 = r1;
	unsigned __int64 r2 = FUN_140836630(&apThis->k10);
	unsigned __int64 v1 = r2;
	DAT_145a59110 = 0;
}
}   // namespace f4m_140834f30

// @f4 0x140834f70
namespace f4m_140834f70 {
extern "C" {
    extern uint32_t DAT_145a590e0;
    extern uint32_t DAT_145a590e4;
}

struct RefObject_140834f70
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;                       
};

struct TargetEntry_140834f70
{
    uint64_t unk00;                      
    RefObject_140834f70* ref;            
    uint64_t handle;                     
};

// src: PC_PDB_2019 0x140834f70
class AttractionObjectLOSManager
{
public:
    void Clear();

    uint8_t unk00[0x14];
    uint32_t count;
    uint32_t count18;
    uint32_t count1c;
    uint8_t unk20[0x10];
    TargetEntry_140834f70* entries;
    BSTArrayHeapAllocator items;
    uint32_t itemCount;
    uint32_t unk4c;
    BSSpinLock lock;
};

extern "C" void FUN_140836e90(TargetEntry_140834f70* entry, RefObject_140834f70** ref);

static inline void ReleaseRef_140834f70(RefObject_140834f70* ref)
{
    if (ref) {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&ref->refCount);
        if (newRefCount == 0)
            ref->unk08();
    }
}

void AttractionObjectLOSManager::Clear()
{
    this->lock.Lock();

    RefObject_140834f70** items = static_cast<RefObject_140834f70**>(this->items.data);
    if (items)
    {
        uint32_t count = this->itemCount;
        if (count)
        {
            for (uint64_t index = count; index != 0; --index)
            {
                ReleaseRef_140834f70(*items);
                ++items;
            }
        }
        this->items.Deallocate();
        this->itemCount = 0;
    }
    this->lock.Unlock();

    uint32_t threadId = GetCurrentThreadId();
    if (DAT_145a590e0 == threadId)
    {
        _InterlockedIncrement((long*)&DAT_145a590e4);
    }
    else
    {
        uint32_t spinCount = 0;
        while (_InterlockedCompareExchange((long*)&DAT_145a590e4, 1, 0) != 0)
        {
            if (spinCount < 10000)
            {
                ++spinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        DAT_145a590e0 = threadId;
        _mm_mfence();
    }

    TargetEntry_140834f70* entry = this->entries;
    if (entry)
    {
        uint32_t count = this->count;
        while (count)
        {
            --count;
            if (entry->handle)
            {
                FUN_140836e90(entry, &entry->ref);
                RefObject_140834f70* ref = entry->ref;
                entry->handle = 0;
                ReleaseRef_140834f70(ref);
            }
            ++entry;
        }
    }
    else
    {
        this->count = 0;
    }
    this->count18 = this->count;
    this->count1c = this->count;

    uint32_t lockCount = DAT_145a590e4;
    uint32_t remaining = lockCount - 1;
    if (remaining == 0)
    {
        DAT_145a590e0 = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a590e4, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145a590e4);
    }
}
}   // namespace f4m_140834f70
