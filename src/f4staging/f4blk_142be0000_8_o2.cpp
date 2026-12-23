// src/f4staging/f4blk_142be0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142be8010
namespace f4m_142be8010 {
// Compiler intrinsic for the atomic count-down on an engine object.
extern "C" long _InterlockedDecrement(long volatile* value);

// A handle-referenced engine object.  The reference count shares its dword
// with the object's handle index, which the table validation reads from the
// upper bits.  src: RTTI (BSHandleRefObject)
class BSHandleRefObject {
public:
    BSHandleRefObject();
    virtual ~BSHandleRefObject();   // +0x00, vtable slot 0
    virtual void DeleteThis();      // +0x00, vtable slot 1
    long refCountAndIndex;          // +0x08
};

// One slot of the process-wide reference handle table: a flags word and the
// object the handle points at.  src: reasoned name (handle table entry)
struct ReferenceHandleEntry {
    uint32_t flags;                  // +0x00
    uint32_t pad04;                  // +0x04
    BSHandleRefObject* object;       // +0x08
};

// The reference handle table, one 16-byte entry per 21-bit handle index.
extern "C" ReferenceHandleEntry DAT_1438cd030[0x200000];

// Drops the handle's reference to every object still registered in the
// reference handle table, from the last entry back to the first, and deletes
// the objects whose reference count reaches zero.
// src: reasoned name (reference handle table release at shutdown)
void ReleaseAllReferenceHandles()
{
    int index = 0x1fffff;
    ReferenceHandleEntry* entry = DAT_1438cd030 + 0x200000;
    for (; index >= 0; --index) {
        BSHandleRefObject* object = (--entry)->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCountAndIndex) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8010

// @f4 0x142be8070
namespace f4m_142be8070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8070()
{
}
}   // namespace f4m_142be8070

// @f4 0x142be8080
namespace f4m_142be8080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8080()
{
}
}   // namespace f4m_142be8080

// @f4 0x142be8090
namespace f4m_142be8090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8090()
{
}
}   // namespace f4m_142be8090

// @f4 0x142be80a0
namespace f4m_142be80a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be80a0()
{
}
}   // namespace f4m_142be80a0

// @f4 0x142be80b0
namespace f4m_142be80b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be80b0()
{
}
}   // namespace f4m_142be80b0

// @f4 0x142be80c0
namespace f4m_142be80c0 {
struct ContactListenerData {
    uint8_t unk00[0x58];
};

struct ContactListenerDataA {
    uint32_t flag;
    uint8_t unk04[4];
    ContactListenerData* data;
};

struct ContactListenerCount {
    uint32_t count;
};

extern ContactListenerDataA DAT_1437b1e70;
extern ContactListenerCount DAT_1437b2558;

void FUN_140f9ef50(ContactListenerData* entry);
extern "C" void* FUN_141b11be0(void* allocator);
extern "C" void FUN_141b10fc0(ContactListenerCount* array);

// src: PC_PDB_2019 0x142be80c0
__forceinline void Help_1(uint32_t flagBits, ContactListenerData*& current, ContactListenerData* data, uint32_t count)
{
    if (flagBits == 0)
        current = data;

    if (count != 0)
    {
        int64_t remaining = count;
        do
        {
            FUN_140f9ef50(current);
            ++current;
        } while (--remaining != 0);
    }

    FUN_141b11be0(&DAT_1437b1e70);
    DAT_1437b2558.count = 0;
}

void FUN_142be80c0()
{
    uint32_t flagBits = (&DAT_1437b1e70.flag)[0] >> 31;
    ContactListenerData* data = DAT_1437b1e70.data;

    if (flagBits != 0 || data != 0)
    {
        ContactListenerData* current = (ContactListenerData *)(&DAT_1437b1e70.data);
        Help_1(flagBits, current, data, ((&DAT_1437b2558.count)[0]));
    }
    FUN_141b10fc0(&DAT_1437b2558);
}
}   // namespace f4m_142be80c0

// @f4 0x142be8150
namespace f4m_142be8150 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be8150() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8150

// @f4 0x142be81b0
namespace f4m_142be81b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be81b0()
{
}
}   // namespace f4m_142be81b0

// @f4 0x142be81c0
namespace f4m_142be81c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be81c0()
{
}
}   // namespace f4m_142be81c0

// @f4 0x142be81d0
namespace f4m_142be81d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be81d0()
{
}
}   // namespace f4m_142be81d0

// @f4 0x142be81e0
namespace f4m_142be81e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad6b60;
void FUN_141b41e60(void *object);

void FUN_142be81e0() { FUN_141b41e60(&DAT_145ad6b60); }
}   // namespace f4m_142be81e0

// @f4 0x142be81f0
namespace f4m_142be81f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad6b40;
void FUN_141b41e60(void *object);

void FUN_142be81f0() { FUN_141b41e60(&DAT_145ad6b40); }
}   // namespace f4m_142be81f0

// @f4 0x142be8200
namespace f4m_142be8200 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1437b28f8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bFootIKFeedback:Animation" (the key of the setting at DAT_1437b28f8)
void DestroyINISetting_bFootIKFeedback_Animation()
{
	DAT_1437b28f8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1437b28f8));
	FUN_141c91ef0(&DAT_1437b28f8);
}
}   // namespace f4m_142be8200

// @f4 0x142be8240
namespace f4m_142be8240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad6b48;
void FUN_141b41e60(void *object);

void FUN_142be8240() { FUN_141b41e60(&DAT_145ad6b48); }
}   // namespace f4m_142be8240

// @f4 0x142be8250
namespace f4m_142be8250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad6b58;
void FUN_141b41e60(void *object);

void FUN_142be8250() { FUN_141b41e60(&DAT_145ad6b58); }
}   // namespace f4m_142be8250

// @f4 0x142be8260
namespace f4m_142be8260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad6b50;
void FUN_141b41e60(void *object);

void FUN_142be8260() { FUN_141b41e60(&DAT_145ad6b50); }
}   // namespace f4m_142be8260

// @f4 0x142be8270
namespace f4m_142be8270 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be8270() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8270

// @f4 0x142be82d0
namespace f4m_142be82d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be82d0()
{
}
}   // namespace f4m_142be82d0

// @f4 0x142be82e0
namespace f4m_142be82e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be82e0()
{
}
}   // namespace f4m_142be82e0

// @f4 0x142be82f0
namespace f4m_142be82f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be82f0()
{
}
}   // namespace f4m_142be82f0

// @f4 0x142be8300
namespace f4m_142be8300 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142be8300()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8300

// @f4 0x142be8360
namespace f4m_142be8360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8360()
{
}
}   // namespace f4m_142be8360

// @f4 0x142be8370
namespace f4m_142be8370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8370()
{
}
}   // namespace f4m_142be8370

// @f4 0x142be8380
namespace f4m_142be8380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8380()
{
}
}   // namespace f4m_142be8380

// @f4 0x142be8390
namespace f4m_142be8390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8390()
{
}
}   // namespace f4m_142be8390

// @f4 0x142be83a0
namespace f4m_142be83a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be83a0()
{
}
}   // namespace f4m_142be83a0

// @f4 0x142be83b0
namespace f4m_142be83b0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be83b0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be83b0

// @f4 0x142be8410
namespace f4m_142be8410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8410()
{
}
}   // namespace f4m_142be8410

// @f4 0x142be8420
namespace f4m_142be8420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8420()
{
}
}   // namespace f4m_142be8420

// @f4 0x142be8430
namespace f4m_142be8430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8430()
{
}
}   // namespace f4m_142be8430

// @f4 0x142be8440
namespace f4m_142be8440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8440()
{
}
}   // namespace f4m_142be8440

// @f4 0x142be8450
namespace f4m_142be8450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8450()
{
}
}   // namespace f4m_142be8450

// @f4 0x142be8460
namespace f4m_142be8460 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1437b2a10;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "cBeamProjectileMaxRaycastResults:Combat" (the key of the setting at DAT_1437b2a10)
void DestroyINISetting_cBeamProjectileMaxRaycastResults_Combat()
{
	DAT_1437b2a10 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1437b2a10));
	FUN_141c91ef0(&DAT_1437b2a10);
}
}   // namespace f4m_142be8460

// @f4 0x142be84a0
namespace f4m_142be84a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad6c40;
void FUN_141b41e60(void *object);

void FUN_142be84a0() { FUN_141b41e60(&DAT_145ad6c40); }
}   // namespace f4m_142be84a0

// @f4 0x142be84b0
namespace f4m_142be84b0 {
struct Resource
{
    virtual void Detach() = 0;
    virtual void DeleteThis() = 0;

    long referenceFlags;
};

struct ResourceSlot
{
    Resource* resource;
    uint64_t key;
};

extern ResourceSlot DAT_1438cd038[0x200000];

void FUN_142be84b0()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = DAT_1438cd038 + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && ((_InterlockedExchangeAdd(&resource->referenceFlags, -1) - 1) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace f4m_142be84b0

// @f4 0x142be8510
namespace f4m_142be8510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8510()
{
}
}   // namespace f4m_142be8510

// @f4 0x142be8520
namespace f4m_142be8520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8520()
{
}
}   // namespace f4m_142be8520

// @f4 0x142be8530
namespace f4m_142be8530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8530()
{
}
}   // namespace f4m_142be8530

// @f4 0x142be8540
namespace f4m_142be8540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8540()
{
}
}   // namespace f4m_142be8540

// @f4 0x142be8550
namespace f4m_142be8550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8550()
{
}
}   // namespace f4m_142be8550

// @f4 0x142be8560
namespace f4m_142be8560 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be8560() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8560

// @f4 0x142be85c0
namespace f4m_142be85c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be85c0()
{
}
}   // namespace f4m_142be85c0

// @f4 0x142be85d0
namespace f4m_142be85d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be85d0()
{
}
}   // namespace f4m_142be85d0

// @f4 0x142be85e0
namespace f4m_142be85e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be85e0()
{
}
}   // namespace f4m_142be85e0

// @f4 0x142be85f0
namespace f4m_142be85f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be85f0()
{
}
}   // namespace f4m_142be85f0

// @f4 0x142be8600
namespace f4m_142be8600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8600()
{
}
}   // namespace f4m_142be8600

// @f4 0x142be8610
namespace f4m_142be8610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8610()
{
}
}   // namespace f4m_142be8610

// @f4 0x142be8620
namespace f4m_142be8620 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1437b2ba0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fDebrisDecalTimer:Decals" (the key of the setting at DAT_1437b2ba0)
void DestroyINISetting_fDebrisDecalTimer_Decals()
{
	DAT_1437b2ba0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1437b2ba0));
	FUN_141c91ef0(&DAT_1437b2ba0);
}
}   // namespace f4m_142be8620

// @f4 0x142be8660
namespace f4m_142be8660 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1437b2bc0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMaxLinearSpeedAfterExplosion:Explosion" (the key of the setting at DAT_1437b2bc0)
void DestroyINISetting_fMaxLinearSpeedAfterExplosion_Explosion()
{
	DAT_1437b2bc0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1437b2bc0));
	FUN_141c91ef0(&DAT_1437b2bc0);
}
}   // namespace f4m_142be8660

// @f4 0x142be86e0
namespace f4m_142be86e0 {
class IExplosionFactory
{
public:
    virtual ~IExplosionFactory() {}
};

// Keeps the factory that makes the explosions.
class ExplosionManager
{
public:
    ExplosionManager() { memset(this, 0, sizeof(*this)); }
    void SetFactory(IExplosionFactory* factory) { pFactory = factory; }

    IExplosionFactory* pFactory;
    IExplosionFactory* pDefault;
};
extern bool DAT_145ad6c90;          // set once the manager exists
extern ExplosionManager DAT_145ad6d00;

inline ExplosionManager& GetExplosionManager()
{
    if (!DAT_145ad6c90)
    {
        DAT_145ad6c90 = true;
        new (&DAT_145ad6d00) ExplosionManager;
    }
    return DAT_145ad6d00;
}

class DefaultExplosionFactory : public IExplosionFactory
{
public:
    virtual ~DefaultExplosionFactory() { GetExplosionManager().SetFactory(0); }
};
extern DefaultExplosionFactory DAT_1437b2bb8;

// Exit-time destructor of the default explosion factory: takes it out of the manager.
void FUN_142be86e0()
{
    DAT_1437b2bb8.DefaultExplosionFactory::~DefaultExplosionFactory();
}
}   // namespace f4m_142be86e0

// @f4 0x142be8730
namespace f4m_142be8730 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be8730() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8730

// @f4 0x142be8790
namespace f4m_142be8790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8790()
{
}
}   // namespace f4m_142be8790

// @f4 0x142be87a0
namespace f4m_142be87a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be87a0()
{
}
}   // namespace f4m_142be87a0

// @f4 0x142be87b0
namespace f4m_142be87b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be87b0()
{
}
}   // namespace f4m_142be87b0

// @f4 0x142be87c0
namespace f4m_142be87c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be87c0()
{
}
}   // namespace f4m_142be87c0

// @f4 0x142be87d0
namespace f4m_142be87d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be87d0()
{
}
}   // namespace f4m_142be87d0

// @f4 0x142be87e0
namespace f4m_142be87e0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142be87e0()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be87e0

// @f4 0x142be8840
namespace f4m_142be8840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8840()
{
}
}   // namespace f4m_142be8840

// @f4 0x142be8850
namespace f4m_142be8850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8850()
{
}
}   // namespace f4m_142be8850

// @f4 0x142be8860
namespace f4m_142be8860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8860()
{
}
}   // namespace f4m_142be8860

// @f4 0x142be8870
namespace f4m_142be8870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8870()
{
}
}   // namespace f4m_142be8870

// @f4 0x142be8880
namespace f4m_142be8880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8880()
{
}
}   // namespace f4m_142be8880

// @f4 0x142be8890
namespace f4m_142be8890 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142be8890()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8890

// @f4 0x142be88f0
namespace f4m_142be88f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be88f0()
{
}
}   // namespace f4m_142be88f0

// @f4 0x142be8900
namespace f4m_142be8900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8900()
{
}
}   // namespace f4m_142be8900

// @f4 0x142be8910
namespace f4m_142be8910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8910()
{
}
}   // namespace f4m_142be8910

// @f4 0x142be8920
namespace f4m_142be8920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8920()
{
}
}   // namespace f4m_142be8920

// @f4 0x142be8930
namespace f4m_142be8930 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8930()
{
}
}   // namespace f4m_142be8930

// @f4 0x142be8940
namespace f4m_142be8940 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8940()
{
}
}   // namespace f4m_142be8940

// @f4 0x142be8990
namespace f4m_142be8990 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be8990() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8990

// @f4 0x142be89f0
namespace f4m_142be89f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be89f0()
{
}
}   // namespace f4m_142be89f0

// @f4 0x142be8a00
namespace f4m_142be8a00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8a00()
{
}
}   // namespace f4m_142be8a00

// @f4 0x142be8a10
namespace f4m_142be8a10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8a10()
{
}
}   // namespace f4m_142be8a10

// @f4 0x142be8a20
namespace f4m_142be8a20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8a20()
{
}
}   // namespace f4m_142be8a20

// @f4 0x142be8a30
namespace f4m_142be8a30 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142be8a30()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8a30

// @f4 0x142be8a90
namespace f4m_142be8a90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8a90()
{
}
}   // namespace f4m_142be8a90

// @f4 0x142be8aa0
namespace f4m_142be8aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8aa0()
{
}
}   // namespace f4m_142be8aa0

// @f4 0x142be8ab0
namespace f4m_142be8ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8ab0()
{
}
}   // namespace f4m_142be8ab0

// @f4 0x142be8ac0
namespace f4m_142be8ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8ac0()
{
}
}   // namespace f4m_142be8ac0

// @f4 0x142be8ad0
namespace f4m_142be8ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8ad0()
{
}
}   // namespace f4m_142be8ad0

// @f4 0x142be8ae0
namespace f4m_142be8ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8ae0()
{
}
}   // namespace f4m_142be8ae0

// @f4 0x142be8af0
namespace f4m_142be8af0 {
// An object referred to by handle: the low ten bits of the word after the vtable count its references.
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// One entry of the handle table: the object and the handle's current number.
struct HandleEntry {
    ~HandleEntry()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    HandleRefObject* object;
    uint32_t handle;
};

// The handle table.
extern HandleEntry DAT_1438cd038[0x200000];

// Exit-time teardown of the handle table: releases every entry's object, from the last entry to the first.
void FUN_142be8af0()
{
    int32_t remaining = 0x1FFFFF;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142be8af0

// @f4 0x142be8b50
namespace f4m_142be8b50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8b50()
{
}
}   // namespace f4m_142be8b50

// @f4 0x142be8b60
namespace f4m_142be8b60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8b60()
{
}
}   // namespace f4m_142be8b60

// @f4 0x142be8b70
namespace f4m_142be8b70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8b70()
{
}
}   // namespace f4m_142be8b70

// @f4 0x142be8b80
namespace f4m_142be8b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8b80()
{
}
}   // namespace f4m_142be8b80

// @f4 0x142be8b90
namespace f4m_142be8b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8b90()
{
}
}   // namespace f4m_142be8b90

// @f4 0x142be8ba0
namespace f4m_142be8ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8ba0()
{
}
}   // namespace f4m_142be8ba0

// @f4 0x142be8bb0
namespace f4m_142be8bb0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142be8bb0()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8bb0

// @f4 0x142be8c10
namespace f4m_142be8c10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8c10()
{
}
}   // namespace f4m_142be8c10

// @f4 0x142be8c20
namespace f4m_142be8c20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8c20()
{
}
}   // namespace f4m_142be8c20

// @f4 0x142be8c30
namespace f4m_142be8c30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8c30()
{
}
}   // namespace f4m_142be8c30

// @f4 0x142be8c40
namespace f4m_142be8c40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8c40()
{
}
}   // namespace f4m_142be8c40

// @f4 0x142be8c50
namespace f4m_142be8c50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8c50()
{
}
}   // namespace f4m_142be8c50

// @f4 0x142be8c60
namespace f4m_142be8c60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be8c60()
{
}
}   // namespace f4m_142be8c60

// @f4 0x142be8c70
namespace f4m_142be8c70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1437b2e98;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius1:Combat" (the key of the setting at DAT_1437b2e98)
void DestroyINISetting_fMostCommonProjectileCollisionRadius1_Combat()
{
	DAT_1437b2e98 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1437b2e98));
	FUN_141c91ef0(&DAT_1437b2e98);
}
}   // namespace f4m_142be8c70

// @f4 0x142be8cb0
namespace f4m_142be8cb0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1437b2eb0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius2:Combat" (the key of the setting at DAT_1437b2eb0)
void DestroyINISetting_fMostCommonProjectileCollisionRadius2_Combat()
{
	DAT_1437b2eb0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1437b2eb0));
	FUN_141c91ef0(&DAT_1437b2eb0);
}
}   // namespace f4m_142be8cb0

// @f4 0x142be8cf0
namespace f4m_142be8cf0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1437b2ec8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius3:Combat" (the key of the setting at DAT_1437b2ec8)
void DestroyINISetting_fMostCommonProjectileCollisionRadius3_Combat()
{
	DAT_1437b2ec8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1437b2ec8));
	FUN_141c91ef0(&DAT_1437b2ec8);
}
}   // namespace f4m_142be8cf0

// @f4 0x142be8d30
namespace f4m_142be8d30 {
class RefObject_142be8d30 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142be8d30* DAT_145ad6f30;

// Releases the reference held at 0x145ad6f30 and clears it.
void FUN_142be8d30()
{
    if (DAT_145ad6f30) {
        DAT_145ad6f30->RemoveReference();
    }
    DAT_145ad6f30 = 0;
}
}   // namespace f4m_142be8d30

// @f4 0x142be8d90
namespace f4m_142be8d90 {
class RefObject_142be8d90 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142be8d90* DAT_145ad6f18;

// Releases the reference held at 0x145ad6f18 and clears it.
void FUN_142be8d90()
{
    if (DAT_145ad6f18) {
        DAT_145ad6f18->RemoveReference();
    }
    DAT_145ad6f18 = 0;
}
}   // namespace f4m_142be8d90

// @f4 0x142be8df0
namespace f4m_142be8df0 {
class RefObject_142be8df0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142be8df0* DAT_145ad6f20;

// Releases the reference held at 0x145ad6f20 and clears it.
void FUN_142be8df0()
{
    if (DAT_145ad6f20) {
        DAT_145ad6f20->RemoveReference();
    }
    DAT_145ad6f20 = 0;
}
}   // namespace f4m_142be8df0

// @f4 0x142be8e50
namespace f4m_142be8e50 {
class RefObject_142be8e50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142be8e50* DAT_145ad6f28;

// Releases the reference held at 0x145ad6f28 and clears it.
void FUN_142be8e50()
{
    if (DAT_145ad6f28) {
        DAT_145ad6f28->RemoveReference();
    }
    DAT_145ad6f28 = 0;
}
}   // namespace f4m_142be8e50

// @f4 0x142be8eb0
namespace f4m_142be8eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad6f38;
void FUN_141b41e60(void *object);

void FUN_142be8eb0() { FUN_141b41e60(&DAT_145ad6f38); }
}   // namespace f4m_142be8eb0

// @f4 0x142be8ec0
namespace f4m_142be8ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad6f40;
void FUN_141b41e60(void *object);

void FUN_142be8ec0() { FUN_141b41e60(&DAT_145ad6f40); }
}   // namespace f4m_142be8ec0

// @f4 0x142be8f50
namespace f4m_142be8f50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1437b2f80;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "cImpactDecalMaxResults:Combat" (the key of the setting at DAT_1437b2f80)
void DestroyINISetting_cImpactDecalMaxResults_Combat()
{
	DAT_1437b2f80 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1437b2f80));
	FUN_141c91ef0(&DAT_1437b2f80);
}
}   // namespace f4m_142be8f50

// @f4 0x142be8f90
namespace f4m_142be8f90 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140fddde0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ad6fa8;
extern ElementArray DAT_145ad6f90;
extern ElementArray DAT_145ad6f78;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140fddde0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be8f90() {
    DestroyArray(&DAT_145ad6fa8);
    DestroyArray(&DAT_145ad6f90);
    DestroyArray(&DAT_145ad6f78);
}
}   // namespace f4m_142be8f90
