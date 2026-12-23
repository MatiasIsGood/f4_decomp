// src/f4staging/f4blk_1418e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1418e1030
namespace f4m_1418e1030 {
class hkbNodeInfo {
public:
    char pad00[0x3c];
    signed char m_flags;         // 0x3c
    bool isActive() const { return ((unsigned)m_flags >> 6) & 1; }
};

class hkbContext;

class hkbNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06();
    virtual void unrefNodeA(const hkbContext& context);      // 0x38
    virtual void v08(); virtual void v09();
    virtual void unrefNodeB(const hkbContext& context);      // 0x50
    char pad08[0x40];
    hkbNodeInfo* m_nodeInfo;     // 0x48
};

class hkbModifier : public hkbNode {
};

class hkbModifierUtils {
public:
    static bool disableModifier(const hkbContext& context, hkbModifier& modifier);
};

// src: PC_PDB_2019 0x1418e1030
bool hkbModifierUtils::disableModifier(const hkbContext& context, hkbModifier& modifier)
{
    hkbNodeInfo* info = modifier.m_nodeInfo;
    if (info->isActive()) {
        modifier.unrefNodeB(context);
        modifier.unrefNodeA(context);
        info->m_flags &= ~0x40;
        return true;
    }
    return false;
}
}   // namespace f4m_1418e1030

// @f4 0x1418e1750
namespace f4m_1418e1750 {
// hkMemoryRouter::getEasyAllocSize (not bound in the symbol map)
hk_size_t FUN_1414aea30(hkMemoryAllocator& b, const void* ptr);

// Havok 2014.1 hkTypeInfo.h
class hkTypeInfo
{
	public:
		void cleanupLoadedObject(void* ptr) const;
};

// Havok 2014.1 hkDeepCopier.h
namespace hkDeepCopier
{
	// One record per copied object that needs cleanup, stored at the end of the copy block before the record count.
	struct CleanupRecord
	{
		const hkTypeInfo* m_typeInfo;
		void* m_object;
	};

	hkResult freeDeepCopy(void* data);
}

// src: PC_PDB_2019 0x1418e1750
hkResult hkDeepCopier::freeDeepCopy(void* data)
{
	hk_size_t size = FUN_1414aea30(hkMemoryRouter::getInstance().heap(), data);
	int numRecords = *(int*)((char*)data + size - sizeof(int));
	if (numRecords)
	{
		CleanupRecord* records = (CleanupRecord*)((char*)data + size - (numRecords * int(sizeof(CleanupRecord)) + int(sizeof(int))));
		for (int i = 0; i < numRecords; ++i)
		{
			if (records[i].m_typeInfo)
			{
				records[i].m_typeInfo->cleanupLoadedObject(records[i].m_object);
			}
		}
	}
	hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), data);
	return HK_SUCCESS;
}
}   // namespace f4m_1418e1750

// @f4 0x1418e18f0
namespace f4m_1418e18f0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418e18f0)

struct hkMemoryAllocator_1418e18f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418e18f0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1418e18f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418e18f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e18f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e18f0<Elem_1418e18f0>;
}   // namespace f4m_1418e18f0

// @f4 0x1418e1960
namespace f4m_1418e1960 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1418e1960(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1418e1960

// @f4 0x1418e19a0
namespace f4m_1418e19a0 {
// src: PC_PDB_2019 0x1418e19a0

struct hkMemoryAllocator_1418e19a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1418e19a0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1418e19a0(hkArrayBase_1418e19a0* self, hkMemoryAllocator_1418e19a0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1418e19a0

// @f4 0x1418e19f0
namespace f4m_1418e19f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

void FUN_1414d7200(void*, Object*, int);

void FUN_1418e19f0(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        sub->m0 = apArg3->m0;
        sub->m8 = apArg3->m8;
        sub->m10 = apArg3->m10;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1418e19f0

// @f4 0x1418e1a70
namespace f4m_1418e1a70 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418e1a70)

struct hkMemoryAllocator_1418e1a70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418e1a70 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1418e1a70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418e1a70() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e1a70*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e1a70<Elem_1418e1a70>;
}   // namespace f4m_1418e1a70

// @f4 0x1418e1b30
namespace f4m_1418e1b30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7200(void*, Object*, int);

void FUN_1418e1b30(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        sub->m0 = apArg2->m0;
        sub->m8 = apArg2->m8;
        sub->m10 = apArg2->m10;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1418e1b30

// @f4 0x1418e1bc0
namespace f4m_1418e1bc0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1418a9e00(void* apThis);

void FUN_1418e1bc0(void* apThis)
{
	if (apThis)
		FUN_1418a9e00(apThis);
}
}   // namespace f4m_1418e1bc0

// @f4 0x1418e1be0
namespace f4m_1418e1be0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1418e1be0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418e1be0

// @f4 0x1418e1bf0
namespace f4m_1418e1bf0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void FUN_1418a9e00(void*, int);

// src: PC_PDB_2019 0x1418e1bf0
void* getVtablehkbBehaviorReferenceGenerator()
{
    struct { void* vtable; uint8_t pad[0x98]; } obj;
    FUN_1418a9e00(&obj, 0);
    return obj.vtable;
}
}   // namespace f4m_1418e1bf0

// @f4 0x1418e1c60
namespace f4m_1418e1c60 {
void FUN_1418e1c60()
{
}
}   // namespace f4m_1418e1c60

// @f4 0x1418e1c70
namespace f4m_1418e1c70 {
void FUN_1418e1c70()
{
}
}   // namespace f4m_1418e1c70

// @f4 0x1418e1c80
namespace f4m_1418e1c80 {
void FUN_1418ae3c0(void* object);

void FUN_1418e1c80(void* object)
{
    if (object != 0)
        FUN_1418ae3c0(object);
}
}   // namespace f4m_1418e1c80

// @f4 0x1418e1ca0
namespace f4m_1418e1ca0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1418e1ca0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418e1ca0

// @f4 0x1418e1cb0
namespace f4m_1418e1cb0 {
void FUN_1418ae3c0(void* pObject, int flag);

void* FUN_1418e1cb0()
{
    char object[0x160];
    FUN_1418ae3c0(object, 0);
    return *(void**)object;
}
}   // namespace f4m_1418e1cb0

// @f4 0x1418e1ce0
namespace f4m_1418e1ce0 {
void FUN_1418aa030(void* object);

void FUN_1418e1ce0(void* object)
{
    if (object != 0)
        FUN_1418aa030(object);
}
}   // namespace f4m_1418e1ce0

// @f4 0x1418e1d00
namespace f4m_1418e1d00 {
// src: PC_PDB_2019 0x1418e1d00

struct hkRefObj_1418e1d00 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_1418e1d00 {
    uint8_t unk00[0x10];
    hkRefObj_1418e1d00* m_pntr;
};

void target_1418e1d00(hkbClipTrigger_1418e1d00* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_1418e1d00

// @f4 0x1418e1d70
namespace f4m_1418e1d70 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dce260;

void FUN_1418e1d70(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dce260;
    }
}
}   // namespace f4m_1418e1d70

// @f4 0x1418e1d90
namespace f4m_1418e1d90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1418e1d90(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418e1d90

// @f4 0x1418e1da0
namespace f4m_1418e1da0 {
extern unsigned char DAT_142dce260[];

void* FUN_1418e1da0()
{
    return DAT_142dce260;
}
}   // namespace f4m_1418e1da0

// @f4 0x1418e1db0
namespace f4m_1418e1db0 {
// src: PC_PDB_2019 0x1418e1db0  hkbClipGenerator::Echo::Echo(hkFinishLoadedObjectFlag flag)
struct FUN_1418e1db0
{
    FUN_1418e1db0();
};

FUN_1418e1db0::FUN_1418e1db0()
{
}
}   // namespace f4m_1418e1db0

// @f4 0x1418e1dc0
namespace f4m_1418e1dc0 {
// src: PC_PDB_2019 0x1418e1dc0  hkArrayBase<hkbClipTrigger>::hkArrayBase<hkbClipTrigger>(hkFinishLoadedObjectFlag f)
struct FUN_1418e1dc0
{
    FUN_1418e1dc0();
};

FUN_1418e1dc0::FUN_1418e1dc0()
{
}
}   // namespace f4m_1418e1dc0

// @f4 0x1418e1dd0
namespace f4m_1418e1dd0 {
// src: PC_PDB_2019 0x1418e1dd0  
struct FUN_1418e1dd0
{
    FUN_1418e1dd0();
};

FUN_1418e1dd0::FUN_1418e1dd0()
{
}
}   // namespace f4m_1418e1dd0

// @f4 0x1418e1de0
namespace f4m_1418e1de0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dce260[];

Object* FUN_1418e1de0(Object* apArg1)
{
    apArg1->m0 = DAT_142dce260;
    return apArg1;
}
}   // namespace f4m_1418e1de0

// @f4 0x1418e1df0
namespace f4m_1418e1df0 {
// src: PC_PDB_2019 0x1418e1df0  static void* hkbClipTrigger::operator new(unsigned __int64, void* p)
void* FUN_1418e1df0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1418e1df0

// @f4 0x1418e1e00
namespace f4m_1418e1e00 {
// src: PC_PDB_2019 0x1418e1e00  static void* hkbClipGenerator::operator new(unsigned __int64, void* p)
void* FUN_1418e1e00(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1418e1e00

// @f4 0x1418e1e10
namespace f4m_1418e1e10 {
// src: PC_PDB_2019 0x1418e1e10  static void* hkbClipTriggerArray::operator new(unsigned __int64, void* p)
void* FUN_1418e1e10(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1418e1e10

// @f4 0x1418e1e20
namespace f4m_1418e1e20 {
// src: PC_PDB_2019 0x1418e1e20  static void* hkbClipTriggerArray::operator new(unsigned __int64, void* p)
void* FUN_1418e1e20(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1418e1e20

// @f4 0x1418e1e30
namespace f4m_1418e1e30 {
extern unsigned char DAT_145b07a10[];

void* FUN_1418e1e30()
{
    return DAT_145b07a10;
}
}   // namespace f4m_1418e1e30

// @f4 0x1418e1e40
namespace f4m_1418e1e40 {
void FUN_1419cdfc0(void* object);

void FUN_1418e1e40(void* object)
{
    if (object != 0)
        FUN_1419cdfc0(object);
}
}   // namespace f4m_1418e1e40

// @f4 0x1418e1e60
namespace f4m_1418e1e60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1418e1e60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418e1e60

// @f4 0x1418e1e70
namespace f4m_1418e1e70 {
void FUN_1419cdfc0(void* pObject, int flag);

void* FUN_1418e1e70()
{
    char object[0x100];
    FUN_1419cdfc0(object, 0);
    return *(void**)object;
}
}   // namespace f4m_1418e1e70

// @f4 0x1418e1ea0
namespace f4m_1418e1ea0 {
struct Object_1418e1ea0 {
    uint64_t unk00;             
    uint16_t refCount;          
    uint16_t flags;             
};

struct RefPtr_1418e1ea0 {
    Object_1418e1ea0* object;   
};

RefPtr_1418e1ea0* FUN_1418e1ea0(RefPtr_1418e1ea0* self, Object_1418e1ea0** source)
{
    Object_1418e1ea0* incoming = *source;

    if (incoming == 0 || incoming->flags == 0)
    {
        self->object = incoming;
        return self;
    }

    while (true)
    {
        uint32_t oldValue = *(uint32_t*)&incoming->refCount;
        uint32_t newValue = oldValue ^ (((oldValue + 1) ^ oldValue) & 0xffffu);
        if (_InterlockedCompareExchange((long*)&incoming->refCount, (long)newValue, (long)oldValue) == (long)oldValue)
            break;
    }

    self->object = incoming;
    return self;
}
}   // namespace f4m_1418e1ea0

// @f4 0x1418e1ef0
namespace f4m_1418e1ef0 {
class hkClass;

// A reference-counted object: the reference count in the low 16 bits, the memory size and flags in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		long oldValue;
		long newValue;
		do {
			oldValue = m_memSizeAndRefCount;
			newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
		} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

// A variant holding a reference to a Havok object.
class hkRefVariant
{
public:
	hkRefVariant(void* o, hkClass const* k);  // src: PC_PDB_2019 0x1418e1ef0

	hkReferencedObject* m_object;  // 00
};

hkRefVariant::hkRefVariant(void* o, hkClass const* k)
{
	if (o && static_cast<hkReferencedObject*>(o)->getMemorySizeAndFlags() != 0) {
		static_cast<hkReferencedObject*>(o)->addReference();
		m_object = static_cast<hkReferencedObject*>(o);
	} else {
		m_object = static_cast<hkReferencedObject*>(o);
	}
}
}   // namespace f4m_1418e1ef0

// @f4 0x1418e1f40
namespace f4m_1418e1f40 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418e1f40 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418e1f40
template <>
void hkRefPtr<Obj_1418e1f40>::operator=(Obj_1418e1f40* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418e1f40

// @f4 0x1418e1fd0
namespace f4m_1418e1fd0 {
// src: PC_PDB_2019 0x1418e1fd0

class hkClassTypeRegistry
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual const void* GetClassOf(const void* type);   // +0x30
};

extern hkClassTypeRegistry* DAT_145b070a8;

class hkRefVariant
{
public:
    const void* getClass() const;

    const void* m_pType;   // +0x00
};

const void* hkRefVariant::getClass() const
{
    if (m_pType)
        return DAT_145b070a8->GetClassOf(m_pType);
    return 0;
}
}   // namespace f4m_1418e1fd0

// @f4 0x1418e1ff0
namespace f4m_1418e1ff0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB 1.10.155 0x1418e1ff0; Havok 2014 SDK hkPackfileSectionHeader.cpp getExports (rebuilt from the listing; no .cpp in the SDK tree)

struct hkResourceExport
{
    const char* name;
    void* data;
};

class hkPackfileSectionHeader
{
public:
    int getExportsSize() const { return m_importsOffset - m_exportsOffset; }
    char pad[0x24];
    hkInt32 m_exportsOffset;  // +0x24
    hkInt32 m_importsOffset;  // +0x28
};

namespace
{
    template <typename T> T extractAndAdvance(const void* p, int& offset);
    const char* extractAndAdvanceString(const void* p, int& offset);
}

void FUN_1418e1ff0(const hkPackfileSectionHeader* __restrict self, const void* sectionBegin, hkArray<hkResourceExport, hkContainerHeapAllocator>& exportsOut)
{
    const void* data = hkAddByteOffsetConst(sectionBegin, self->m_exportsOffset);
    for (int i = 0; i < self->getExportsSize(); )
    {
        int off = extractAndAdvance<int>(data, i);
        if (off == -1) break;
        const char* name = extractAndAdvanceString(data, i);
        hkResourceExport& e = exportsOut.expandOne();
        e.name = name;
        e.data = hkAddByteOffset(const_cast<void*>(sectionBegin), off);
    }
}
}   // namespace f4m_1418e1ff0
