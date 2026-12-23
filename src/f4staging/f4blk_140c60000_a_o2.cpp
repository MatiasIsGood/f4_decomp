// src/f4staging/f4blk_140c60000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140c6a020
namespace f4m_140c6a020 {
extern float DAT_145a6a510; // fBS2HkScaleSC

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir;
		dir.setXYZ_W(direction, fraction);
		dir.zeroIfTrue(dir.equalZero());
		hkVector4f invDir;
		invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
		int mask = dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
		invDir.setInt24W(mask);
		m_direction = dir;
		m_invDirection = invDir;
	}

	__forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		setDirection(direction, fraction);
		m_origin = origin;
	}
};

class hknpRayCastQuery
{
public:
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	hkcdRay m_ray;
};

class bhkPickData
{
public:
	hknpRayCastQuery npCastQuery;

	void SetStartDirectionLen(NiPoint3 const& arStart, NiPoint3 const& arDir, float afLen);
};

// src: PC_PDB_2019 0x140c6a020
void bhkPickData::SetStartDirectionLen(NiPoint3 const& arStart, NiPoint3 const& arDir, float afLen)
{
	hkVector4f dir;
	dir.m_quad.m128_f32[0] = arDir.x;
	dir.m_quad.m128_f32[1] = arDir.y;
	dir.m_quad.m128_f32[2] = arDir.z;
	dir.m_quad.m128_f32[3] = 0.0f;

	hkVector4f start;
	start.m_quad.m128_f32[0] = arStart.x * DAT_145a6a510;
	start.m_quad.m128_f32[1] = arStart.y * DAT_145a6a510;
	start.m_quad.m128_f32[2] = arStart.z * DAT_145a6a510;
	start.m_quad.m128_f32[3] = 0.0f;

	hkSimdFloat32 len;
	len.m_real = _mm_set1_ps(afLen * DAT_145a6a510);
	npCastQuery.m_ray.setOriginDirection(start, dir, len);
}
}   // namespace f4m_140c6a020

// @f4 0x140c6a130
namespace f4m_140c6a130 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual float unknown368();
};

bool FUN_140c6a130(VirtualObject* object, float* result)
{
    float value = object->unknown368();
    if (result != NULL)
        *result = value;
    return value > 0.0f;
}
}   // namespace f4m_140c6a130

// @f4 0x140c6a1d0
namespace f4m_140c6a1d0 {
struct HeldObject {
    virtual ~HeldObject() {}
    virtual void DeleteThis() {}
    uint32_t refCount; // +8
};

struct SourceObject {
    void** vtable;
};

static inline void ReleaseRef(HeldObject*& ref) {
    HeldObject* old = ref;
    if (old) {
        ref = 0;
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0) old->DeleteThis();
    }
}

struct HolderRecord {
    void* field00;
    void* field08;
    HeldObject* first;   // +0x10
    HeldObject* second;  // +0x18
    float scale;         // +0x20
    uint32_t pad24;
    void* field28;
    uint8_t flag30;
};

extern void FUN_140c6a630(HolderRecord* self, uint32_t id, void* target);

HolderRecord* FUN_140c6a1d0(HolderRecord* self, uint32_t id, SourceObject* source)
{
    HeldObject** slots = &self->first;
    self->field00 = 0;
    slots[0] = 0;
    slots[1] = 0;
    self->field08 = 0;
    ReleaseRef(slots[0]);
    ReleaseRef(slots[1]);
    self->scale = 1.0f;
    self->flag30 = 0;
    self->field28 = 0;
    typedef void* (*GetTarget)(SourceObject*);
    if (((GetTarget)source->vtable[0x460 / 8])(source))
        FUN_140c6a630(self, id, ((GetTarget)source->vtable[0x460 / 8])(source));
    return self;
}
}   // namespace f4m_140c6a1d0

// @f4 0x140c6a290
namespace f4m_140c6a290 {
// addr: 0x140c6a290
// src: public, PC_PDB_2019 0x140c6a290
// MagicLight::MagicLight(aiLightID, apObj)

struct NiRefObject_140c6a290
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();

    unsigned int DecRefCount() throw()
    {
        unsigned int uiCount = (unsigned int)_InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    volatile long m_uiRefCount;
};

struct NiAVObject_140c6a290;

struct NiPointer_140c6a290
{
    NiPointer_140c6a290() throw() : m_pObject(0) {}

    void Reset() throw()
    {
        NiRefObject_140c6a290* pObject = m_pObject;
        if (pObject)
        {
            m_pObject = 0;
            pObject->DecRefCount();
        }
    }

    NiRefObject_140c6a290* m_pObject;
};

struct REFR_LIGHT_140c6a290
{
    void Clear() throw()
    {
        spLight.Reset();
        spShadowLight.Reset();
    }

    NiPointer_140c6a290 spLight;
    NiPointer_140c6a290 spShadowLight;
    float fFade;
};

struct MagicLight_140c6a290
{
    MagicLight_140c6a290(unsigned int aiLightID, NiAVObject_140c6a290* apObj);
    void FUN_140c6a630(unsigned int aiLightID, NiAVObject_140c6a290* apObj) throw();

    NiPointer_140c6a290 pParent;
    void* pLightObject;
    REFR_LIGHT_140c6a290 LightData;
    float fFadeTimer;
    float fFadeTargetTime;
    bool bFadeIn;
};

MagicLight_140c6a290::MagicLight_140c6a290(unsigned int aiLightID, NiAVObject_140c6a290* apObj)
{
    pLightObject = 0;
    LightData.Clear();
    LightData.fFade = 1.0f;
    bFadeIn = false;
    fFadeTimer = 0.0f;
    fFadeTargetTime = 0.0f;
    FUN_140c6a630(aiLightID, apObj);
}
}   // namespace f4m_140c6a290

// @f4 0x140c6a330
namespace f4m_140c6a330 {
struct Object2;
struct Object3;
struct Object4;

struct MagicLight
{
    Object2* pParent;
    void* pLightObject;
    Object3* LightData;
    Object4* field_18;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51() throw();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*);
    int refCount;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int refCount;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int refCount;
};

extern void* DAT_146721b70;
void FUN_14280fd90(void*, void*);

void FUN_140c6a330(MagicLight* apThis)
{
    if (apThis->pParent != 0)
    {
        apThis->pParent->vf61(apThis->LightData);
    }
    if ((&apThis->pParent)[0] != 0)
    {
        Object2* parent = apThis->pParent;
        (&apThis->pParent)[0] = 0;
        unsigned long count0 = _InterlockedDecrement((long*)&parent->refCount);
        if (count0 == 0)
        {
            parent->vf1();
        }
    }
    if (DAT_146721b70 != 0)
    {
        FUN_14280fd90(DAT_146721b70, apThis->LightData);
    }
    if (apThis->LightData != 0)
    {
        Object3* lightData = apThis->LightData;
        (&apThis->LightData)[0] = 0;
        if (_InterlockedDecrement((long*)&lightData->refCount) == 0)
        {
            lightData->vf1();
        }
    }
    if (apThis->field_18 != 0)
    {
        Object4* field18 = apThis->field_18;
        (&apThis->field_18)[0] = 0;
        if (_InterlockedDecrement((long*)&field18->refCount) == 0)
        {
            field18->vf1();
        }
    }
    (&apThis->pLightObject)[0] = 0;
    if (apThis->field_18 != 0)
    {
        Object4* field18 = apThis->field_18;
        if (_InterlockedDecrement((long*)&apThis->field_18->refCount) == 0)
        {
            field18->vf1();
        }
    }
    if (apThis->LightData != 0)
    {
        Object3* lightData = apThis->LightData;
        if (_InterlockedDecrement((long*)&apThis->LightData->refCount) == 0)
        {
            lightData->vf1();
        }
    }
    if (apThis->pParent != 0)
    {
        Object2* parent = apThis->pParent;
        if (_InterlockedDecrement((long*)&apThis->pParent->refCount) == 0)
        {
            parent->vf1();
        }
    }
}
}   // namespace f4m_140c6a330

// @f4 0x140c6a550
namespace f4m_140c6a550 {
struct Cls_140c6a550 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCounted_140c6a550 {
    void* vtable;
    volatile long refCount;
};

extern "C" void FUN_140c6a550(Cls_140c6a550* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(arg);
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(arg);
    if (rax != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(arg);
        void* rax2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x8c])(arg);
        if (self->unk08 != nullptr) {
            void* rcx = self->unk00;
            if (rcx != rax2) {
                if (rax2 != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted_140c6a550*>(rax2)->refCount);
                }
                self->unk00 = rax2;
                if (rcx != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140c6a550*>(rcx)->refCount) == 0) {
                        void** vtbl3 = *reinterpret_cast<void***>(rcx);
                        reinterpret_cast<void(*)(void*)>(vtbl3[1])(rcx);
                    }
                }
            }
            void* rcx2 = self->unk00;
            void* rdx = self->unk10;
            void** vtbl4 = *reinterpret_cast<void***>(rcx2);
            reinterpret_cast<void(*)(void*, void*, bool)>(vtbl4[0x3a])(rcx2, rdx, true);
        }
    }
}
}   // namespace f4m_140c6a550

// @f4 0x140c6a5d0
namespace f4m_140c6a5d0 {
struct RefCounted_140c6a5d0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_140c6a5d0 {
    RefCounted_140c6a5d0* ptr;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_140c6a5d0(Cls_140c6a5d0* self, RefCounted_140c6a5d0* ptr)
{
    if (self->unk08 == nullptr) {
        return;
    }
    RefCounted_140c6a5d0* old = self->ptr;
    if (old != ptr) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        self->ptr = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(RefCounted_140c6a5d0*)>(vtbl[1])(old);
            }
        }
    }
    RefCounted_140c6a5d0* p = self->ptr;
    void* arg = self->unk10;
    void** vtbl = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(RefCounted_140c6a5d0*, void*, bool)>(vtbl[0x3a])(p, arg, true);
}
}   // namespace f4m_140c6a5d0

// @f4 0x140c6a860
namespace f4m_140c6a860 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c6a860(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c6a860

// @f4 0x140c6a8e0
namespace f4m_140c6a8e0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c6a8e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c6a8e0

// @f4 0x140c6a990
namespace f4m_140c6a990 {
struct ResourceCache;
struct ResourceManager
{
    uint8_t cacheHeader[0x100];

    ResourceCache* Cache()
    {
        return reinterpret_cast<ResourceCache*>(this + 1);
    }
};

struct ResourceEntry
{
    const void* dispatch;
    uint32_t resourceId;
    volatile uint32_t state;
};

struct ResourceHandle
{
    ResourceEntry* entry;
};

struct ResourceVisitor;
extern ResourceManager* DAT_1438ccfd0;

void FUN_1400041b0(ResourceCache* cache, ResourceEntry* entry);

bool FUN_140c6a990(ResourceVisitor* visitor, const ResourceHandle& resource)
{
    ResourceEntry* entry = resource.entry;
    ResourceManager* manager = DAT_1438ccfd0;
    const uint32_t state = entry->state & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->Cache(), entry);
        entry->state;
    }
    return true;
}
}   // namespace f4m_140c6a990

// @f4 0x140c6a9e0
namespace f4m_140c6a9e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c6a9e0(ManagedObject* const& object)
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
}   // namespace f4m_140c6a9e0

// @f4 0x140c6aa60
namespace f4m_140c6aa60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c6aa60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c6aa60

// @f4 0x140c6aa80
namespace f4m_140c6aa80 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c6aa80(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c6aa80

// @f4 0x140c6ab60
namespace f4m_140c6ab60 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c6ab60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c6ab60

// @f4 0x140c6abb0
namespace f4m_140c6abb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c6abb0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c6abb0

// @f4 0x140c6ac00
namespace f4m_140c6ac00 {
class EffectSetting
{
public:
    int GetArchetype() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xD0);
    }
};

class EffectItem
{
public:
    float magnitude;
    int area;
    int duration;
    EffectSetting* baseEffect;
};

namespace ActiveEffectFactory
{
struct CheckTargetArgs
{
    unsigned int& FailureReason()
    {
        return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x2C);
    }
};
typedef bool (*CheckTargetFunction)(CheckTargetArgs&);
extern "C" CheckTargetFunction DAT_145a6a870[];

// src: PC_PDB_2019 0x140c6ac00
bool CheckTargetOverride(EffectItem* effect, CheckTargetArgs& args)
{
    const bool allowed = effect && (!DAT_145a6a870[effect->baseEffect->GetArchetype()] ||
                                    DAT_145a6a870[effect->baseEffect->GetArchetype()](args));
    if (!allowed && !args.FailureReason())
        args.FailureReason() = 1;
    return allowed;
}
}
}   // namespace f4m_140c6ac00

// @f4 0x140c6ad80
namespace f4m_140c6ad80 {
struct PointerArray_140c6ad80
{
    void** data;       
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t size;     
};

void FUN_140c73040(PointerArray_140c6ad80* array, uint32_t index, int mode);

void FUN_140c6ad80(PointerArray_140c6ad80* array, void* value)
{
    uint32_t size = array->size;
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    if (size != 0)
    {
        do
        {
            if (found != UINT32_MAX)
                break;
            if (array->data[index] == value)
                found = index;
            ++index;
        } while (index < size);
    }
    if (found != UINT32_MAX)
        FUN_140c73040(array, found, 1);
}
}   // namespace f4m_140c6ad80

// @f4 0x140c6add0
namespace f4m_140c6add0 {
class ActiveEffect;
class BGSSaveGameBuffer;

// BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
// src: PDB 1.10.155
struct ActiveEffectArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Active effect array plus the iteration guard.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveEffectList
{
    ActiveEffectArray DataA;
    unsigned __int8 ucIterating;

    void FUN_140c6add0(BGSSaveGameBuffer* apSaveGameBuffer);
};

extern "C" void FUN_140c4faa0(ActiveEffect* apEffect, BGSSaveGameBuffer* apSaveGameBuffer);
extern "C" void FUN_140d09c70(BGSSaveGameBuffer* apSaveGameBuffer, uint32_t auiValue);

// ActiveEffectList::Save  // src: PDB 1.10.155
void ActiveEffectList::FUN_140c6add0(BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t count;
    if (this != nullptr)
        count = DataA.size;
    else
        count = 0;

    FUN_140d09c70(apSaveGameBuffer, count);

    for (uint32_t i = 0; i < count; ++i)
        FUN_140c4faa0(static_cast<ActiveEffect**>(DataA.data)[i], apSaveGameBuffer);
}
}   // namespace f4m_140c6add0

// @f4 0x140c6ae50
namespace f4m_140c6ae50 {
struct Obj_140c6ae50
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Src_140c6ae50;

struct Array_140c6ae50
{
    Obj_140c6ae50** data;
};

void FUN_140c6afb0(Array_140c6ae50* self);
uint32_t FUN_140d06dc0(Src_140c6ae50* src);
void FUN_140c733a0(Array_140c6ae50* self, uint32_t n);
Obj_140c6ae50* FUN_140c4fb60(Src_140c6ae50* src);

void FUN_140c6ae50(Array_140c6ae50* self, Src_140c6ae50* src)
{
    FUN_140c6afb0(self);
    uint32_t count = FUN_140d06dc0(src);
    FUN_140c733a0(self, count);
    for (uint32_t i = 0; i < count; ++i)
    {
        Obj_140c6ae50** slot = &self->data[i];
        Obj_140c6ae50* newObj = FUN_140c4fb60(src);
        Obj_140c6ae50* old = *slot;
        if (newObj != old)
        {
            if (newObj)
                _InterlockedIncrement(&newObj->refCount);
            *slot = newObj;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Destroy(1);
        }
    }
}
}   // namespace f4m_140c6ae50

// @f4 0x140c6aef0
namespace f4m_140c6aef0 {
struct BGSLoadFormBuffer;

struct ActiveEffect
{
    void* vtable;
    void FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer);
};

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct ActiveEffectList
{
    BSTPointerArray DataA;
    uint8_t ucIterating;
};

struct Flag
{
    volatile uint32_t value;
};

extern "C" int FUN_140c73040(BSTPointerArray* a, uint32_t index, uint32_t count);

void ActiveEffect::FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer)
{
}

void FUN_140c6aef0(ActiveEffectList* apThis, BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t iterating = 0;
    Flag flag;
    flag.value = iterating;

    void** iter = apThis->DataA.size == 0 ? 0 : (void**)apThis->DataA.data;

    while (1)
    {
        uint32_t count = apThis->DataA.size;
        iterating |= 1;
        void** end = count == 0 ? 0 : (void**)((uint8_t*)apThis->DataA.data + (uint64_t)count * 8);
        {
            bool more = iter != end;
            if ((iterating & 1) != 0)
                iterating &= ~1u;
            if (!more)
                return;
        }
        ActiveEffect* effect = (ActiveEffect*)*iter;
        if (effect != 0)
        {
            ((void (__fastcall *)(ActiveEffect*, BGSLoadFormBuffer*))(*(void***)effect)[13])(effect, apLoadGameBuffer);
            iter = (void**)((uint8_t*)iter + 8);
        }
        else
        {
            uint64_t index = ((uint8_t*)iter - (uint8_t*)apThis->DataA.data) >> 3;
            FUN_140c73040(&apThis->DataA, (uint32_t)index, 1);
            iter = (&apThis->DataA.size)[0] == 0 ? 0 : (void**)((uint8_t*)apThis->DataA.data + (uint64_t)(uint32_t)index * 8);
        }
    }
}
}   // namespace f4m_140c6aef0

// @f4 0x140c6afb0
namespace f4m_140c6afb0 {
extern "C" void FUN_140d5c100(void* self, void* item);
extern "C" void* DAT_145ac64f0;

struct Cls_140c6afb0 {
    void** data;
    uint8_t unk08[8];
    uint32_t size;
};

struct RefCounted_140c6afb0 {
    volatile long refCount;
};

extern "C" void FUN_140c6afb0(Cls_140c6afb0* self, void* arg)
{
    if (self->size == 0) {
        return;
    }
    do {
        uint32_t idx = self->size - 1;
        void* item = self->data[idx];
        if (item != nullptr && arg != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(item);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xe])(item, arg);
        }
        FUN_140d5c100(DAT_145ac64f0, item);

        uint32_t idx2 = self->size - 1;
        void** slot = &self->data[idx2];
        void* p = *slot;
        if (p != nullptr) {
            *slot = nullptr;
            RefCounted_140c6afb0* rc = reinterpret_cast<RefCounted_140c6afb0*>(reinterpret_cast<uint8_t*>(p) + 8);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(p);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
            }
        }

        uint32_t idx3 = self->size - 1;
        void* q = self->data[idx3];
        if (q != nullptr) {
            RefCounted_140c6afb0* rc = reinterpret_cast<RefCounted_140c6afb0*>(reinterpret_cast<uint8_t*>(q) + 8);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(q);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(q, 1);
            }
        }
    } while (--self->size != 0);
}
}   // namespace f4m_140c6afb0
