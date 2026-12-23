// src/f4staging/f4blk_141ba0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>

// @f4 0x141ba3040
namespace f4m_141ba3040 {
// One bone of a flattened skeleton: local and world transforms, the tree links, the scene graph node and the
// bone name. Copying it copies every member in order.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

class NiNode : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& src);

    const char* pString;
};

class NiPoint4
{
public:
    // Assignment goes through the by-value setter: the game copies the first component through a general
    // register and the other three through SSE registers, which is how this forwarding compiles.
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class BSFlattenedBoneTree
{
public:
    struct FlattenedBone
    {
        FlattenedBone& operator=(const FlattenedBone& src);

        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
    };
};

// src: PC_PDB_2019 0x141ba3040
BSFlattenedBoneTree::FlattenedBone& BSFlattenedBoneTree::FlattenedBone::operator=(const FlattenedBone& src)
{
    Local = src.Local;
    World = src.World;
    iParent = src.iParent;
    iFirstChild = src.iFirstChild;
    uiChildCount = src.uiChildCount;
    iNextSibling = src.iNextSibling;
    spGBNode = src.spGBNode;
    Name = src.Name;
    bDeferredAttach = src.bDeferredAttach;
    return *this;
}
}   // namespace f4m_141ba3040

// @f4 0x141ba3200
namespace f4m_141ba3200 {
void FUN_14170f680(void*);

int FUN_141ba3200(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_14170f680(v1);
    return 1;
}
}   // namespace f4m_141ba3200

// @f4 0x141ba3230
namespace f4m_141ba3230 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141ba1790(void*, int);

void* FUN_141ba3230(void* apArg1, int apArg2)
{
    FUN_141ba1790(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141ba3230

// @f4 0x141ba3290
namespace f4m_141ba3290 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x88];
    Object2* m88; // +0x88
    unsigned char m90; // +0x90
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*, int);

void* FUN_141ba3290(Object* apArg1, int apArg2)
{
    FUN_141b41e60(&apArg1->m90, apArg2);
    if (apArg1->m88 != 0)
    {
        Object2* value2 = apArg1->m88;
        if (_InterlockedDecrement((long*)&apArg1->m88->m8) == 0)
        {
            value2->vf1();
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
}   // namespace f4m_141ba3290

// @f4 0x141ba3310
namespace f4m_141ba3310 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_141ba3310();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141ba3310()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_141ba3310

// @f4 0x141ba3370
namespace f4m_141ba3370 {
struct Anonymous_namespace_ChildBoneAccum;  // `anonymous_namespace'::ChildBoneAccum
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ChildBoneAccum, BSScrapArrayAllocator>
struct Anonymous_namespace_ChildBoneAccumArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ChildBoneAccumArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(`anonymous_namespace'::ChildBoneAccum) */);
}
}   // namespace f4m_141ba3370

// @f4 0x141ba33b0
namespace f4m_141ba33b0 {
class NiCollisionObject;
class NiExtraData;
class NiNode;
class NiTimeController;

// src: RTTI for the object classes. Field names are reasoned from their roles.
template <class T>
class NiPointer {
public:
    T* object;
};

class NiObject : public NiRefObject {};

class BSReadWriteLock {
public:
    // src: PC_PDB_2019 0x141b10930
    void LockForRead();
    // src: PC_PDB_2019 0x141b10bf0
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

// src: PC_PDB_2019, read-lock policy for BSAutoLock.
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019, NiExtraDataContainer member symbols.
class NiExtraDataContainer {
public:
    uint32_t GetSize() const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(lock);
        return entries.size;
    }

private:
    struct ExtraDataArray : BSTArrayHeapAllocator, BSTArrayBase {};
    ExtraDataArray entries;
    mutable BSReadWriteLock lock;
};

class NiObjectNET : public NiObject {
public:
    uint16_t GetExtraDataSize() const
    {
        return extraData ? static_cast<uint16_t>(extraData->GetSize()) : 0;
    }

    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};

// src: modding community, scene graph transform and bound layouts.
class NiMatrix3 {
public:
    float rows[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};

class NiBound {
public:
    NiPoint3 center;
    float radius;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    NiPointer<NiCollisionObject> collisionObject;
};

class NiNode : public NiAVObject {};

namespace {

// src: PC_PDB_2019 0x141ba33b0
bool CanBeCollapsed(const NiNode& arNode)
{
    return !arNode.controllers.object && !arNode.collisionObject.object &&
           arNode.GetExtraDataSize() == 0;
}

}
}   // namespace f4m_141ba33b0

// @f4 0x141ba3410
namespace f4m_141ba3410 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141ba3410(bool enable);
};

void NiCamera::FUN_141ba3410(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141ba3410

// @f4 0x141ba3490
namespace f4m_141ba3490 {
struct NiRTTI;
extern const NiRTTI DAT_145c08f18;

class BSFlattenedBoneTree {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFlattenedBoneTree::GetRTTI() const
{
    return &DAT_145c08f18;
}
}   // namespace f4m_141ba3490

// @f4 0x141ba34a0
namespace f4m_141ba34a0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_141ba34a0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141ba34a0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 24);
}
}   // namespace f4m_141ba34a0

// @f4 0x141ba34e0
namespace f4m_141ba34e0 {
// Owner of the virtual slot that resolves the registered target object.
class TargetOwner {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
};

extern unsigned char DAT_145c08ec0;

bool FUN_141ba34e0(TargetOwner* self)
{
    if (self == nullptr) {
        return false;
    }
    if (self->v02() == &DAT_145c08ec0) {
        return true;
    }
    return false;
}
}   // namespace f4m_141ba34e0

// @f4 0x141ba3510
namespace f4m_141ba3510 {
struct TypeInfo; struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType(); bool FUN_141ba3510(const TypeInfo* type); };
bool Object::FUN_141ba3510(const TypeInfo* type) { return GetType()==type; }
}   // namespace f4m_141ba3510

// @f4 0x141ba3530
namespace f4m_141ba3530 {
struct TypeInfo; struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType() const; };
bool FUN_141ba3530(const TypeInfo* type,const Object* object) { if(!object) return false; return object->GetType()==type; }
}   // namespace f4m_141ba3530

// @f4 0x141ba35d0
namespace f4m_141ba35d0 {
// FUN_141ba35d0: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141ba35d0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141ba29f0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_141ba35d0
{
	void*           vtbl;   // 00
	Table_141ba35d0 table;  // 08

	void FUN_141ba35d0(void* const& a_key, void* a_value);
};
void Owner_141ba35d0::FUN_141ba35d0(void* const& a_key, void* a_value)
{
	Table_141ba35d0* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141ba29f0(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ba35d0

// @f4 0x141ba3630
namespace f4m_141ba3630 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141ba29f0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141ba3630(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141ba29f0(a, b, c, d, &value);
}
}   // namespace f4m_141ba3630

// @f4 0x141ba3660
namespace f4m_141ba3660 {
// FUN_141ba3660: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141ba3660
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141ba29f0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_141ba3660(void* const& a_key, void* a_value);
};

void Table_141ba3660::FUN_141ba3660(void* const& a_key, void* a_value)
{
	Table_141ba3660* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141ba29f0(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ba3660

// @f4 0x141ba3730
namespace f4m_141ba3730 {
// src: PC_PDB_2019 0x141ba3730 (declaration types; members are read and written at byte offsets)

void FUN_141b97360(uint8_t*, uint8_t*, uint8_t*);

void FUN_141ba3730(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t v0;
    float t0;
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;
    float t7;
    float t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t r11;
    uint8_t* t12;
    uint64_t t13;
    int32_t r14;
    FUN_141b97360(self, a1, a2);
    *(uint64_t*)(a1 + 0x108) = *(uint64_t*)(self + 0x108);
    t0 = *(float*)(self + 0x3c);
    t1 = *(float*)(self + 0x38);
    t2 = *(float*)(self + 0x34);
    *(uint32_t*)(a1 + 0x30) = *(uint32_t*)(self + 0x30);
    *(float*)(a1 + 0x34) = t2;
    *(float*)(a1 + 0x38) = t1;
    *(float*)(a1 + 0x3c) = t0;
    t3 = *(float*)(self + 0x44);
    t4 = *(float*)(self + 0x48);
    t5 = *(float*)(self + 0x4c);
    *(uint32_t*)(a1 + 0x40) = *(uint32_t*)(self + 0x40);
    *(float*)(a1 + 0x44) = t3;
    *(float*)(a1 + 0x48) = t4;
    *(float*)(a1 + 0x4c) = t5;
    t6 = *(float*)(self + 0x54);
    t7 = *(float*)(self + 0x58);
    t8 = *(float*)(self + 0x5c);
    *(uint32_t*)(a1 + 0x50) = *(uint32_t*)(self + 0x50);
    *(float*)(a1 + 0x54) = t6;
    *(float*)(a1 + 0x58) = t7;
    *(float*)(a1 + 0x5c) = t8;
    *(uint32_t*)(a1 + 0x60) = *(uint32_t*)(self + 0x60);
    *(uint32_t*)(a1 + 0x64) = *(uint32_t*)(self + 0x64);
    *(uint32_t*)(a1 + 0x68) = *(uint32_t*)(self + 0x68);
    *(uint32_t*)(a1 + 0x6c) = *(uint32_t*)(self + 0x6c);
    t9 = *(uint64_t*)(self + 0x100);
    if ((t9 != (uint64_t)0)) {
        t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9);
        r11 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0xd0))(t9, a2);
        t12 = *(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0xd0);
        t13 = *(uint64_t*)(a1 + 0x100);
        if ((t13 != r11)) {
            if ((r11 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)r11 + 0x8));
                v0 = r11;
            } else {
                v0 = (uint64_t)0;
            }
            *(uint64_t*)(a1 + 0x100) = v0;
            if ((t13 != (uint64_t)0)) {
                r14 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
                if ((r14 == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t13) + 0x8))();
                }
            }
        }
        if ((*(uint64_t*)(a1 + 0x100) != (uint64_t)0)) {
            if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1 + 0x100) + 0x10) != (uint64_t)a1)) {
                ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1 + 0x100)) + 0x140))(*(uint64_t*)(a1 + 0x100), a1);
            }
        }
    }
}
}   // namespace f4m_141ba3730

// @f4 0x141ba3860
namespace f4m_141ba3860 {
// src: PC_PDB_2019 0x141ba3860
// NiAVObject::LoadBinary

class NiStream;

struct NiPoint3
{
    float x;                     // +0x00
    float y;                     // +0x04
    float z;                     // +0x08

    void FUN_141b8f960(NiStream& kStream);
};

struct NiMatrix3
{
    float m_fEntry[0x30 / 4];    // +0x00

    void FUN_141b92b00(NiStream& kStream);
};

struct NiTransform
{
    NiMatrix3 kRot;              // +0x00
    NiPoint3 kTranslate;         // +0x30
    float fScale;                // +0x3C
};

struct NiTFlags64
{
    unsigned __int64 uiFlags;    // +0x00
};

struct BSStreamHeader
{
    unsigned int uiVersion;      // +0x00
};

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned __int64 Read(void* pvBuffer, unsigned int uiBytes);

    unsigned __int64 m_uiBytesRead;   // +0x08
};

class NiStream
{
public:
    unsigned char pad_00[0x08];            // +0x00
    BSStreamHeader m_BSStreamHeader;       // +0x08
    unsigned char pad_10[0x398 - 0x10];    // +0x10
    NiBinaryStream* m_pkIstr;              // +0x398

    unsigned int FUN_141bba070();          // ReadMultipleLinkIDs
    void FUN_141bb9fe0();                  // ReadLinkID
};

class NiObjectNET
{
public:
    virtual void FUN_141b974b0(NiStream& kStream);

    unsigned char pad_08[0x28 - 0x08];     // +0x08
};

class NiAVObject : public NiObjectNET
{
public:
    void* m_pkParent;                      // +0x28
    NiTransform m_kLocal;                  // +0x30
    NiTransform m_kWorld;                  // +0x70
    unsigned char m_kWorldBound[0x10];     // +0xB0
    NiTransform m_kPreviousWorld;          // +0xC0
    void* m_spCollisionObject;             // +0x100
    NiTFlags64 m_uFlags;                   // +0x108

    virtual void LoadBinary(NiStream& kStream);
};

void NiAVObject::LoadBinary(NiStream& kStream)
{
    NiObjectNET::FUN_141b974b0(kStream);

    NiBinaryStream* pIstr = kStream.m_pkIstr;
    unsigned int uiFlags = 0;
    pIstr->m_uiBytesRead += pIstr->Read(&uiFlags, 4);

    unsigned int uiObjectFlags = uiFlags;
    if (kStream.m_BSStreamHeader.uiVersion < 0x75)
    {
        uiObjectFlags &= ~0x1000;
        if (uiObjectFlags & 0x08000000)
        {
            uiObjectFlags &= ~0x08000000;
            uiObjectFlags |= 0x1000;
        }
    }

    m_uFlags.uiFlags = (m_uFlags.uiFlags & ~0xFFFFFFull) | (uiObjectFlags & 0xFFFFFF);

    m_kLocal.kTranslate.FUN_141b8f960(kStream);
    m_kLocal.kRot.FUN_141b92b00(kStream);

    pIstr = kStream.m_pkIstr;
    pIstr->m_uiBytesRead += pIstr->Read(&m_kLocal.fScale, 4);

    if (kStream.m_BSStreamHeader.uiVersion < 0x44)
        kStream.FUN_141bba070();

    kStream.FUN_141bb9fe0();

    m_uFlags.uiFlags = (m_uFlags.uiFlags & ~0x10ull) | 0xE;
}
}   // namespace f4m_141ba3860

// @f4 0x141ba3950
namespace f4m_141ba3950 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct NiRefObject_141ba3950
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target_141ba3950 : NiRefObject_141ba3950
{
    virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21();
    virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26();
    virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36();
    virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41();
    virtual void Slot42();
    virtual void Apply(uint32_t value, uint32_t flag);
};

struct Node_141ba3950
{
    uint8_t pad00[0x200];
    uint32_t value;             // 0x200
};


void FUN_141b97500(void* self, void* src) throw();
Target_141ba3950* FUN_141bba1a0(void* src) throw();


struct Obj_141ba3950
{
    uint8_t pad00[0x100];
    Target_141ba3950* held;    // 0x100

    void FUN_141ba3950(Node_141ba3950* src);
};

void Obj_141ba3950::FUN_141ba3950(Node_141ba3950* src)
{
    FUN_141b97500(this, src);
    Target_141ba3950* newObj = FUN_141bba1a0(src);
    Target_141ba3950* old = held;
    if (old != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        held = newObj;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
    if (held)
        held->Apply(src->value, 0);
}
}   // namespace f4m_141ba3950

// @f4 0x141ba39d0
namespace f4m_141ba39d0 {
// Registers a scene object with the stream: its base class's objects, then its collision object.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject
{
public:
    bool FUN_141b975d0(NiStream& stream);   // NiObjectNET::RegisterStreamables, the base class's own
};

// src: RTTI (NiCollisionObject)
class NiCollisionObject : public NiObject
{
};

// src: RTTI (NiAVObject); collisionObject after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObjectNET
{
public:
    bool FUN_141ba39d0(NiStream& stream);

    unsigned char unknown010[0xF0];
    NiCollisionObject* collisionObject;
};

bool NiAVObject::FUN_141ba39d0(NiStream& stream)
{
    if (!NiObjectNET::FUN_141b975d0(stream))
        return false;
    if (collisionObject)
        collisionObject->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141ba39d0

// @f4 0x141ba3a20
namespace f4m_141ba3a20 {
// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    void *vtbl;
    char pad[0x398];
    NiBinaryStream *m_pkOstr; // offset 0x3a0
};

// NiMatrix3 // src: PDB 1.10.155
struct NiMatrix3
{
    char pad[0x30];
};

// NiTransform // src: PDB 1.10.155
struct NiTransform
{
    NiMatrix3 m_Rotate;   // offset 0x0
    NiPoint3 m_Translate; // offset 0x30
    float m_fScale;       // offset 0x3c
};

// NiAVObject // src: PDB 1.10.155
struct NiAVObject
{
    char pad[0x28];
    void *m_pkParent;             // offset 0x28
    NiTransform m_kLocal;         // offset 0x30
    char pad2[0x90];
    void *m_spCollisionObject;    // offset 0x100
    uint64_t m_uFlags;            // offset 0x108
};

// NiObjectNET::SaveBinary // src: PDB 1.10.155
void __fastcall FUN_141b97640(NiAVObject *object, NiStream *stream);

// NiPoint3::SaveBinary // src: PDB 1.10.155
void __fastcall FUN_141b8f9f0(NiPoint3 *point, NiStream *stream);

// NiMatrix3::SaveBinary // src: PDB 1.10.155
void __fastcall FUN_141b92bf0(NiMatrix3 *matrix, NiStream *stream);

// NiAVObject::SaveBinary // src: PDB 1.10.155
void __fastcall FUN_141ba3a20(NiAVObject *thisObj, NiStream *stream)
{
    FUN_141b97640(thisObj, stream);

    uint32_t uflags = (uint32_t)thisObj->m_uFlags;
    NiBinaryStream *ostr = stream->m_pkOstr;
    ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, &uflags, 4u);

    FUN_141b8f9f0(&thisObj->m_kLocal.m_Translate, stream);
    FUN_141b92bf0(&thisObj->m_kLocal.m_Rotate, stream);

    ostr = stream->m_pkOstr;
    ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, &thisObj->m_kLocal.m_fScale, 4u);

    ((void (*)(NiStream *, void *))((void **)stream->vtbl)[0x58 / 8])(stream, thisObj->m_spCollisionObject);
}
}   // namespace f4m_141ba3a20

// @f4 0x141ba3ac0
namespace f4m_141ba3ac0 {
class NiObject : public NiRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool IsEqual(NiObject* pkObject);
};

class NiObjectNET : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    char pad[0x18];
};

class NiTransform
{
public:
    bool operator!=(const NiTransform& xform) const;
    char data[0x40];
};

class NiCollisionObject : public NiObject
{
};

class NiAVObject : public NiObjectNET
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    void* m_pkParent;                       // 0x28
    NiTransform m_kLocal;                   // 0x30
    char pad70[0x100 - 0x70];
    NiCollisionObject* m_spCollisionObject; // 0x100
    uint64_t m_uFlags;                      // 0x108
};

// src: PC_PDB_2019 0x141ba3ac0
bool NiAVObject::IsEqual(NiObject* pkObject)
{
    if (!NiObjectNET::IsEqual(pkObject))
        return false;
    NiAVObject* pkObj = (NiAVObject*)pkObject;
    if ((m_uFlags & 1) != (pkObj->m_uFlags & 1))
        return false;
    if (m_kLocal != pkObj->m_kLocal)
        return false;
    NiCollisionObject* pkThisCol = m_spCollisionObject;
    NiCollisionObject* pkOtherCol = pkObj->m_spCollisionObject;
    if (pkThisCol && pkOtherCol)
    {
        if (!pkThisCol->IsEqual(pkOtherCol))
            return false;
    }
    else if (pkThisCol != pkOtherCol)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_141ba3ac0

// @f4 0x141ba3be0
namespace f4m_141ba3be0 {
inline bool IsRequestForwardingSuppressed(uint32_t flags) {
  return (flags >> 9) & 1;
}

// src: reasoned initialization and conditional forwarding of a request.
void ProcessForwardableRequest(void *object, void *request) {
  uint8_t *data = static_cast<uint8_t *>(request);
  *reinterpret_cast<uint16_t *>(data + 0x12) = 0;
  *reinterpret_cast<uint32_t *>(data + 0x14) = 0;
  typedef void (*Initialize)(void *, void *, uint32_t);
  reinterpret_cast<Initialize>((*static_cast<void ***>(object))[48])(
      object, request, 0);
  void *receiver = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(object) + 0x28);
  if (receiver && !IsRequestForwardingSuppressed(
                      *reinterpret_cast<const uint32_t *>(data + 0x10))) {
    typedef void (*Forward)(void *, void *);
    reinterpret_cast<Forward>((*static_cast<void ***>(receiver))[66])(
        receiver, request);
  }
}
}   // namespace f4m_141ba3be0

// @f4 0x141ba3c40
namespace f4m_141ba3c40 {
inline bool IsRequestForwardingSuppressed(uint32_t flags) {
  return (flags >> 9) & 1;
}

// src: reasoned initialization and forwarding of an alternate request.
void ProcessAlternateForwardableRequest(void *object, void *request) {
  uint8_t *data = static_cast<uint8_t *>(request);
  *reinterpret_cast<uint16_t *>(data + 0x12) = 0;
  *reinterpret_cast<uint32_t *>(data + 0x14) = 0;
  typedef void (*Initialize)(void *, void *, uint32_t);
  reinterpret_cast<Initialize>((*static_cast<void ***>(object))[49])(
      object, request, 0);
  void *receiver = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(object) + 0x28);
  if (receiver && !IsRequestForwardingSuppressed(
                      *reinterpret_cast<const uint32_t *>(data + 0x10))) {
    typedef void (*Forward)(void *, void *);
    reinterpret_cast<Forward>((*static_cast<void ***>(receiver))[66])(
        receiver, request);
  }
}
}   // namespace f4m_141ba3c40

// @f4 0x141ba3ca0
namespace f4m_141ba3ca0 {
struct SceneUpdate
{
    std::aligned_storage<0x10, 8>::type updateState;
    uint8_t flags;
};

struct SceneObject;
struct SceneObjectDispatch
{
    std::aligned_storage<0x150, 8>::type objectMethods;
    void (*Update)(SceneObject* object, SceneUpdate& update);
};

struct SceneObject
{
    const SceneObjectDispatch* dispatch;
    std::aligned_storage<0x10, 8>::type objectState;
    SceneObject* firstLinkedObject;
    std::aligned_storage<0x20, 8>::type linkState;
    SceneObject* nextLinkedObject;
};

void FUN_141ba3ca0(SceneObject* object, SceneUpdate& update)
{
    if (update.flags & 1)
    {
        for (SceneObject* link = object->firstLinkedObject; link; link = link->nextLinkedObject)
            link->dispatch->Update(link, update);
    }
}
}   // namespace f4m_141ba3ca0

// @f4 0x141ba3cf0
namespace f4m_141ba3cf0 {
class NiAVObject;

// Visitor over scene-graph objects; slot 1 visits one object.
class NiVisitor
{
public:
    virtual ~NiVisitor();
    virtual void Visit(NiAVObject* object);
};

// Scene-graph object.  src: RTTI
class NiAVObject
{
public:
    void FUN_141ba3cf0(NiVisitor* visitor);
};

// Lets the visitor visit this object.
void NiAVObject::FUN_141ba3cf0(NiVisitor* visitor)
{
    visitor->Visit(this);
}
}   // namespace f4m_141ba3cf0

// @f4 0x141ba3d10
namespace f4m_141ba3d10 {
class BGSDecalNode;

void FUN_141ba3d10(BGSDecalNode*)
{
}
}   // namespace f4m_141ba3d10

// @f4 0x141ba3d20
namespace f4m_141ba3d20 {
class BGSDecalNode;

void FUN_141ba3d20(BGSDecalNode*)
{
}
}   // namespace f4m_141ba3d20

// @f4 0x141ba3d30
namespace f4m_141ba3d30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0xd8];
    unsigned char m108; // +0x108
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0xd8];
    unsigned __int64 m108; // +0x108
};


void FUN_141ba3d30(Object* apArg1, unsigned char apArg2)
{
    if ((apArg1->m108 & 1) != apArg2)
    {
        if (apArg2 != 0)
        {
            (*(__int64*)&apArg1->m108) |= 1;
        }
        else
        {
            (*(__int64*)&apArg1->m108) &= -2;
        }
        (*(__int64*)&apArg1->m108) |= 0x20000000;
        if ((&apArg1->m28)[0] != 0)
        {
            void* value4 = apArg1->m28;
            Object2* cur = (Object2*)value4;
            unsigned __int64 value6;
            do
            {
                if ((((uint8_t)(cur->m108 >> 29) & 1)) != 0)
                {
                    return;
                }
                value6 = cur->m108 >> 0x1d;
                cur->m108 = ((unsigned __int64)cur->m108) | 0x20000000;
                cur = (Object2*)cur->m28;
            } while (cur != 0);
        }
    }
}
}   // namespace f4m_141ba3d30

// @f4 0x141ba3da0
namespace f4m_141ba3da0 {
// Reasoned: this node when it has the key, else NULL.
struct FUN_141ba3da0_Node
{
    FUN_141ba3da0_Node* FUN_141ba3da0(void* const* key);

    uint8_t unk00[0x10];
    void*   key; // 0x10
};

FUN_141ba3da0_Node* FUN_141ba3da0_Node::FUN_141ba3da0(void* const* k)
{
    return key == *k ? this : NULL;
}
}   // namespace f4m_141ba3da0

// @f4 0x141ba3dc0
namespace f4m_141ba3dc0 {
class NiTimeController
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual bool IsTransformController() const;  // slot 44

    uint8_t unk08[0x38];
    NiTimeController* next;  // 40
};

struct NiFlags
{
    uint64_t value;

    void SetBit(bool set, uint64_t mask)
    {
        if (set)
            value |= mask;
        else
            value &= ~mask;
    }
};

struct NiAVObject
{
    uint8_t unk00[0x18];
    NiTimeController* controllers;  // 18
    uint8_t unk20[0x108 - 0x20];
    NiFlags flags;  // 108

    bool IsFlag80Set() const { return (flags.value >> 7) & 1; }
    void FUN_141ba3dc0(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
};

// Works out the selective-update flags of the object from its controllers and flags.
void NiAVObject::FUN_141ba3dc0(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid)
{
    bool hasTransform = false;
    for (NiTimeController* controller = controllers; controller; controller = controller->next)
    {
        if (controller->IsTransformController())
        {
            hasTransform = true;
            break;
        }
    }
    rigid = !hasTransform && !IsFlag80Set();
    if (!selectiveUpdateTransforms)
        selectiveUpdateTransforms = !rigid;
    if (selectiveUpdateTransforms || controllers)
        selectiveUpdate = true;
    else
        selectiveUpdate = false;
    flags.SetBit(selectiveUpdate, 2);
    flags.SetBit(selectiveUpdateTransforms, 4);
    flags.SetBit(true, 0x10);
}
}   // namespace f4m_141ba3dc0

// @f4 0x141ba3ea0
namespace f4m_141ba3ea0 {
struct UpdateData141ba3ea0 {
    char pad00[0x10];
    uint32_t flags;  // 10
};

// A time controller; slot 42 updates it; controllers are chained through +0x40.
struct Controller141ba3ea0 {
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
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Update(UpdateData141ba3ea0& data);  // 42
    char pad08[0x38];
    Controller141ba3ea0* next;  // 40
};

// Stand-in for NiAVObject.
struct AVObject141ba3ea0 {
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
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void UpdateWorldBound();                       // 51
    virtual void UpdateWorldData(UpdateData141ba3ea0& data);  // 52
    char pad08[0x10];
    Controller141ba3ea0* controllers;  // 18
    char pad20[0xe8];
    uint64_t flags;                    // 108

    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    void FUN_141ba3ea0(UpdateData141ba3ea0& data);
};

// src: RTTI - NiAVObject, virtual function slot 48: run the controllers when asked, update world data and bound,
// and mark the update when the object is not flagged (bit 30).
void AVObject141ba3ea0::FUN_141ba3ea0(UpdateData141ba3ea0& data)
{
    if (data.flags & 1)
    {
        for (Controller141ba3ea0* controller = controllers; controller != NULL; controller = controller->next)
        {
            controller->Update(data);
        }
    }
    UpdateWorldData(data);
    UpdateWorldBound();
    if (!TestFlag(30))
    {
        data.flags |= 0x80000;
    }
}
}   // namespace f4m_141ba3ea0

// @f4 0x141ba3f30
namespace f4m_141ba3f30 {
struct UpdateContext
{
    float time;
    float deltaTime;
    void* scene;
    uint32_t flags;

    bool UpdateControllers() const { return (static_cast<uint8_t>(flags) & 1) != 0; }
    bool SkipTransform() const { return ((flags >> 1) & 1) != 0; }

    void SetUpdateControllers(bool enabled)
    {
        if (enabled)
            flags |= 1;
        else
            flags &= ~1u;
    }
};

struct NiTimeController
{
    typedef void (*UpdateMethod)(NiTimeController*, UpdateContext&);
    const void* const* methods;
    uint32_t referenceCount;
    uint16_t flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    float lastWeightedTime;
    void* target;
    NiTimeController* next;

    void Update(UpdateContext& context)
    {
        reinterpret_cast<UpdateMethod>(methods[42])(this, context);
    }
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
    typedef void (*UpdateTransformMethod)(NiAVObject*, UpdateContext&);
    typedef void (*UpdateBoundsMethod)(NiAVObject*);
    const void* const* methods;
    uint32_t referenceCount;
    const void* name;
    NiTimeController* controllers;
    void* extraData;
    void* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    void* collisionObject;
    uint64_t flags;

    bool HasSelectiveControllerUpdate() const { return (static_cast<uint8_t>(flags >> 3) & 1) != 0; }
    bool HasSelectiveTransformUpdate() const { return (static_cast<uint8_t>(flags >> 2) & 1) != 0; }

    void FUN_141ba3f30(UpdateContext& context);
};

void NiAVObject::FUN_141ba3f30(UpdateContext& context)
{
    const bool updateControllers = context.UpdateControllers();
    context.SetUpdateControllers(HasSelectiveControllerUpdate());
    if (context.UpdateControllers())
    {
        for (NiTimeController* controller = controllers; controller; controller = controller->next)
            controller->Update(context);
    }
    context.SetUpdateControllers(updateControllers);

    if (!context.SkipTransform() && HasSelectiveTransformUpdate())
    {
        reinterpret_cast<UpdateTransformMethod>(methods[52])(this, context);
        reinterpret_cast<UpdateBoundsMethod>(methods[51])(this);
        if ((static_cast<uint8_t>(flags >> 30) & 1) == 0)
            context.flags |= 0x80000;
    }
}
}   // namespace f4m_141ba3f30
