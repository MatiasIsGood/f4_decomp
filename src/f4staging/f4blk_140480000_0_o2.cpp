// src/f4staging/f4blk_140480000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSimpleList.h"

// @f4 0x140480020
namespace f4m_140480020 {
extern "C" void* FUN_140480070(void* self);
extern "C" void FUN_1400b7e10(void* self, bool flag);
extern "C" void FUN_1403edba0(void* self);

extern "C" void FUN_140480020(void* self)
{
    void* p = FUN_140480070(self);
    if (p != nullptr) {
        FUN_1400b7e10(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x18), true);
        FUN_1403edba0(self);
    }
}
}   // namespace f4m_140480020

// @f4 0x140480060
namespace f4m_140480060 {
void FUN_140480070();

void FUN_140480060(void)
{
    FUN_140480070();
    return;
}
}   // namespace f4m_140480060

// @f4 0x140480130
namespace f4m_140480130 {
class ExtraDataList;
class TESLeveledList;

// Whether the list holds the leveled-creature marker.  src: symbol in the executable
bool ContainsLeveledCreatureExtraData(const ExtraDataList* list);

// Tests the leveled list's entries for form type 0x2E (level -1: any).
bool FUN_140148a20(const TESLeveledList* list, int32_t level);

// src: RTTI (class name); the common form header.
struct TESForm {
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    const TESLeveledList* GetLeveledList() const { return reinterpret_cast<const TESLeveledList*>(reinterpret_cast<const uint8_t*>(this) + 0x68); }
};

// src: RTTI (class name); only the base object and the extra data list are read.
struct TESObjectREFR {
    TESForm* GetBaseObject() const { return *reinterpret_cast<TESForm* const*>(reinterpret_cast<const uint8_t*>(this) + 0xe0); }
    ExtraDataList* GetExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100); }

    bool FUN_140480130();
};

// True when the base object is form type 0x2D and either the extra data carries the
// leveled-creature marker or the base's leveled list passes its entry test.
bool TESObjectREFR::FUN_140480130()
{
    bool result = false;
    if (GetBaseObject() && GetBaseObject()->formType == 0x2d) {
        if (ContainsLeveledCreatureExtraData(GetExtraList()))
            result = true;
        else if (FUN_140148a20(GetBaseObject()->GetLeveledList(), -1))
            result = true;
    }
    return result;
}
}   // namespace f4m_140480130

// @f4 0x1404801c0
namespace f4m_1404801c0 {
class ExtraDataList;
bool ContainsLeveledCreatureExtraData(const ExtraDataList* list);

struct FUN_1404801c0_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: whether this NPC reference (base form type 0x2d) carries leveled creature data.
struct FUN_1404801c0_Ref
{
    bool FUN_1404801c0() const;

    uint8_t             unk00[0xe0];
    FUN_1404801c0_Form* baseForm;  // 0xe0
    uint8_t             unkE8[0x18];
    ExtraDataList*      extraList; // 0x100
};

bool FUN_1404801c0_Ref::FUN_1404801c0() const
{
    if (baseForm && baseForm->formType == 0x2d)
        return ContainsLeveledCreatureExtraData(extraList);
    return false;
}
}   // namespace f4m_1404801c0

// @f4 0x1404801f0
namespace f4m_1404801f0 {
class DispatchInterface1404801f0_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_14008f880(uint64_t, uint64_t, uint64_t);
uint64_t FUN_140152980(uint64_t, uint32_t);

uint64_t FUN_1404801f0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value281 = *reinterpret_cast<const uint8_t*>(value151 + 0x1a);
    if (value281 != 0x2d) {
        return value151;
    } else {
        if ((arg2 == 0) || (arg3 == 0)) {
            const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1);
            reinterpret_cast<DispatchInterface1404801f0_43*>(arg1)->Invoke(0x40000);
        } else {
            FUN_140152980(arg1, 0x40000);
        }
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        const uint64_t callResult831 = FUN_14008f880(value701, arg2, arg3);
        return callResult831;
    }
}
}   // namespace f4m_1404801f0

// @f4 0x1404804a0
namespace f4m_1404804a0 {
void FUN_141b10d00(BSTArrayBase*) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();

struct ScrapArray_1404804a0 : BSScrapArrayAllocator
{
    BSTArrayBase base;
};

struct Params_1404804a0
{
    int32_t id;                 // 0x00
    uint16_t flags16;           // 0x04
    uint8_t flags8;             // 0x06
    ScrapArray_1404804a0 array; // 0x08
};

struct Child_1404804a0
{
    char pad[0x10];
    uint32_t flags;             // 0x10
    char pad14[6];
    uint8_t type;               // 0x1a
};

struct Other_1404804a0;

class Ref_1404804a0
{
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void SetFlags(uint32_t flags);
    void FUN_1404804a0();

    char pad[0xe0 - 8];
    Child_1404804a0* child;     // 0xe0
    char padE8[0x100 - 0xe8];
    void* other;                // 0x100
};

void* FUN_140344dd0(Child_1404804a0*) throw();
int16_t FUN_1403fdc40(Ref_1404804a0*) throw();
uint8_t FUN_1402f2b10(void*, void*, Params_1404804a0*, void*) throw();
void FUN_140089630(void*, uint32_t) throw();

void Ref_1404804a0::FUN_1404804a0()
{
    Child_1404804a0* c = child;
    if (c->type == 0x23 && (bool)((c->flags >> 7) & 1))
    {
        void* target = FUN_140344dd0(c);
        if (target)
        {
            Params_1404804a0 params;
            params.id = 0;
            params.flags16 = 0;
            params.flags8 = 0;
            params.array.heap = 0;
            params.array.data = 0;
            params.array.capacity = 0;
            FUN_141b10d00(&params.array.base);
            params.id = FUN_1403fdc40(this);
            uint8_t result = FUN_1402f2b10(0, target, &params, 0);
            FUN_140089630(other, result);
            SetFlags(0x80000000);
            if (params.array.data)
            {
                params.array.Deallocate();
                params.array.base.size = 0;
            }
            FUN_141b10fc0(&params.array.base);
        }
    }
}
}   // namespace f4m_1404804a0

// @f4 0x140480580
namespace f4m_140480580 {
extern "C" void FUN_140485000(void* self, void* pair);

struct Cls_140480580 {
    uint8_t unk00[0x68];
    uint8_t unk68[0x10];
};

extern "C" uint8_t FUN_140480580(Cls_140480580* self, Cls_140480580* other)
{
    void** vtable = *reinterpret_cast<void***>(self);
    uint8_t flag = 1;
    typedef uint32_t (__fastcall *Fn)(void*);
    uint32_t result = reinterpret_cast<Fn>(vtable[0x19])(self);
    struct {
        uint8_t* pFlag;
        uint32_t* pResult;
    } pair;
    pair.pFlag = &flag;
    pair.pResult = &result;
    FUN_140485000(other->unk68, &pair);
    return flag;
}
}   // namespace f4m_140480580

// @f4 0x1404805d0
namespace f4m_1404805d0 {
struct Cls_1404805d0 {
    void* vtable;
};

struct Cls_1404805d0_b {
    uint8_t unk00[0xb0];
    uint32_t unk0b0;
    uint8_t unk0b4[0x8];
    uint32_t unk0bc;
};

struct Cls_1404805d0_c {
    uint8_t unk00[0x18];
    void* unk18;
};

extern "C" bool FUN_1404805d0(Cls_1404805d0* self, Cls_1404805d0_c* arg)
{
    void** vt = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *Fn0)(Cls_1404805d0*);
    Cls_1404805d0_b* obj = static_cast<Cls_1404805d0_b*>(
        reinterpret_cast<Fn0>(vt[0x460 / 8])(self));
    if (obj == nullptr || obj->unk0bc == 0) {
        return false;
    }
    void** vt2 = *reinterpret_cast<void***>(arg->unk18);
    typedef int (__fastcall *Fn1)(void*, void*);
    int r = reinterpret_cast<Fn1>(vt2[0x158 / 8])(arg->unk18, &obj->unk0b0);
    return r == 2;
}
}   // namespace f4m_1404805d0

// @f4 0x140480620
namespace f4m_140480620 {
struct Vec3_140480620 {
    float x;
    float y;
    float z;
};

extern "C" void FUN_141caa930(void* self, Vec3_140480620* vec);

struct Obj_140480620 {
    uint8_t unk00[0xD0];
    float x;
    float y;
    float z;
};

extern "C" void FUN_140480620(Obj_140480620* self, void* out)
{
    Vec3_140480620 v;
    v.x = self->x;
    v.y = self->y;
    v.z = self->z;
    FUN_141caa930(out, &v);
}
}   // namespace f4m_140480620

// @f4 0x140480680
namespace f4m_140480680 {
extern "C" {
    struct FUN_140480680_VTable {
        uint8_t unk00[0x460];
        void (*func_460)(void* self);
    };

    struct FUN_140480680_Base {
        FUN_140480680_VTable* vtable;
    };
}

uint8_t FUN_140480680(FUN_140480680_Base* self)
{
    self->vtable->func_460(self);
    return 0;
}
}   // namespace f4m_140480680

// @f4 0x1404806a0
namespace f4m_1404806a0 {
struct Point
{
    float x;
    float y;
    float z;

    Point(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Bounds
{
    Point center;
    uint32_t extent;
};

struct ObjectData
{
    uint8_t dataState[0xb0];
    Bounds bounds;
};

struct SceneObject;
struct SceneObjectDispatch
{
    void* precedingMethods[0x8c];
    ObjectData* (*getData)(SceneObject*);
};

struct Volume;
struct VolumeDispatch
{
    void* precedingMethods[0x2b];
    uint32_t (*classify)(Volume*, const Bounds&);
};

struct Volume
{
    const VolumeDispatch* dispatch;
    bool Contains(const Bounds& bounds) { return dispatch->classify(this, bounds) == 2; }
};

struct Region
{
    uint8_t regionState[0x18];
    Volume* volume;

    bool ContainsBounds(const ObjectData* data) const
    {
        if (!data || !data->bounds.extent)
            return false;
        return volume->dispatch->classify(volume, data->bounds) == 2 ? true : false;
    }
};

struct SceneObject
{
    const SceneObjectDispatch* dispatch;
    uint8_t objectState[0xc8];
    Point position;

    bool FUN_1404806a0(Region* region, bool useBounds);
};

bool FUN_141caa930(Region*, const Point&);

bool SceneObject::FUN_1404806a0(Region* region, bool useBounds)
{
    Point point(position.x, position.y, position.z);
    const bool contains = FUN_141caa930(region, point);
    if (contains)
    {
        if (!useBounds || region->ContainsBounds(dispatch->getData(this)))
            return true;
    }
    else if (useBounds)
        return false;

    dispatch->getData(this);
    return false;
}
}   // namespace f4m_1404806a0

// @f4 0x140480770
namespace f4m_140480770 {
uint64_t FUN_1400907f0(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1459d6ef0;
extern uint64_t DAT_1459d6f00;

uint64_t FUN_140480770(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t value2 = DAT_1459d6ef0;
    if (!(value1 == value2)) {
        const uint64_t value3 = DAT_1459d6f00;
        if (!(value1 == value3)) {
            return static_cast<uint64_t>(0);
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        return FUN_1400907f0(value4, value1, arg3, arg4);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    return FUN_1400907f0(value3, value1, arg3, arg4);
}
}   // namespace f4m_140480770

// @f4 0x140480850
namespace f4m_140480850 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
    uint8_t pad14[0xcc];
    void* me0; // +0xe0
    uint8_t pade8[0x18];
    void* m100; // +0x100
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern void* DAT_1459d6ef0;
extern void* DAT_1459d6f00;
void* FUN_14000ab60(void*, void*);
void* FUN_140090920(void*);
void* FUN_1400909d0(void*, void*);
void* FUN_1400deec0(void*);

void* FUN_140480850(Object2* ahRef)
{
    Object* tmp;
    int tmp2;
    tmp = 0;
    FUN_14000ab60(ahRef, &tmp);
    void* value9 = 0;
    Object4* value10 = (Object4*)tmp;
    if ((void*)tmp->me0 == (void*)DAT_1459d6ef0 || (void*)tmp->me0 == (void*)DAT_1459d6f00)
    {
        void* value7 = 0;
        void* value8 = tmp;
        if ((((uint8_t)(tmp->m10 >> 5) & 1)) == 0)
        {
            Object3* value2 = (Object3*)tmp;
            void* result2 = FUN_140090920(tmp->m100);
            void* value6 = result2;
            if (result2 == 0)
            {
                tmp2 = ahRef->m0;
                void* result3 = FUN_1400deec0(&tmp2);
                FUN_1400909d0(value2->m100, result3);
                value6 = result3;
            }
            value7 = value6;
            value8 = value2;
        }
        value9 = value7;
        value10 = (Object4*)value8;
    }
    Object5* sub = (Object5*)&value10->m20;
    long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
    if (((result5 - 1) & 0x3ff) == 0)
    {
        sub->vf1();
    }
    return value9;
}
}   // namespace f4m_140480850

// @f4 0x140480910
namespace f4m_140480910 {
struct Object;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

void FUN_1400909d0(unsigned __int64, unsigned int);

void FUN_140480910(Object* apThis)
{
	FUN_1400909d0(apThis->u100, 0);
}
}   // namespace f4m_140480910

// @f4 0x140480930
namespace f4m_140480930 {
// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int QRefCount() const { return const_cast<const long&>(refCount) & 0x3ff; }

    volatile long refCount;  // 08
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& rhs) throw() : handle(rhs.handle) {}

    const uint32_t* GetBits() const { return &handle.iHandle; }

    Handle handle;
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESBoundObject;
class BSMultiBoundRoom;
class HandleManager;

// src: Gamebryo NiPointer<T> (for references released through the handle ref count)
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : ptr(0) {}
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* apObject, Adopt) throw() : ptr(apObject) {}
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// src: PC_PDB_2019 (RoomRefData: the refs linked to a room marker)
class RoomRefData
{
public:
    char pad00[0x10];
    BSSimpleList<ObjectRefHandle> RefList;  // 10
};

// src: PC_PDB_2019 (ExtraDataList room accessors)
class ExtraDataList
{
public:
    BSMultiBoundRoom* GetRoom() throw();
    void SetRoom(BSMultiBoundRoom* apRoom) throw();
    void AddRoomLinkedRoomRef(ObjectRefHandle ahRef) throw();
    bool GetRoomIsMaster() throw();
    RoomRefData* GetRoomLinkedRefData() const throw();
};

// src: PC_PDB_2019 (TESObjectREFR; only the parts used here)
class TESObjectREFR
{
public:
    static BSMultiBoundRoom* GetMultiBoundRoom(ObjectRefHandle ahRef);

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    ObjectRefHandle GetHandle();

    char pad00[0x10];
    uint32_t formFlags;               // 10
    char pad14[0x0c];
    BSHandleRefObject handleRef;      // 20
    char pad30[0xb0];
    TESBoundObject* objectReference;  // e0 (data.objectReference)
    char pade8[0x18];
    ExtraDataList* spExtraList;       // 100
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject) throw();
    static BSPointerHandle<T> CreateHandle(T* apObject) throw();
};

struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() throw() : pObject(0) {}

    TESObjectREFR* pObject;
};

// src: shared symbol map (BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer)
bool ResolveHandle_14000ac90(const unsigned int* phHandle, SmartPtr_14000ac90& arspObject) throw();

// src: PC_PDB_2019 (MultiBoundMarkerData)
class MultiBoundMarkerData
{
public:
    static BSMultiBoundRoom* CreateRoomForRef(ObjectRefHandle ahRef) throw();
};

extern TESBoundObject* DAT_1459d6ef0;      // room marker
extern TESBoundObject* DAT_1459d6f00;      // room marker (other kind)
extern const ObjectRefHandle DAT_1438cce04;  // the invalid handle

inline ObjectRefHandle TESObjectREFR::GetHandle()
{
    if (handleRef.QRefCount() == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
}

// src: PC_PDB_2019 0x140480930 (Shared/TESForms/World/TESObjectREFR_ExtraData.cpp)
BSMultiBoundRoom* TESObjectREFR::GetMultiBoundRoom(ObjectRefHandle ahRef)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref && (spref->objectReference == DAT_1459d6ef0 || spref->objectReference == DAT_1459d6f00) &&
        !spref->IsDeleted() && spref->spExtraList->GetRoomIsMaster())
    {
        BSMultiBoundRoom* pRoom = spref->spExtraList->GetRoom();
        if (!pRoom)
        {
            pRoom = MultiBoundMarkerData::CreateRoomForRef(ahRef);
            spref->spExtraList->SetRoom(pRoom);
            RoomRefData* pRoomData = spref->spExtraList->GetRoomLinkedRefData();
            if (pRoomData)
            {
                BSSimpleList<ObjectRefHandle>* pNode = &pRoomData->RefList;
                while (pNode && pNode->m_item.handle.iHandle)
                {
                    SmartPtr_14000ac90 spLinked;
                    ResolveHandle_14000ac90(pNode->m_item.GetBits(), spLinked);
                    NiPointer<TESObjectREFR> spexref(spLinked.pObject, NiPointer<TESObjectREFR>::Adopt());
                    if (spexref)
                    {
                        spexref->spExtraList->AddRoomLinkedRoomRef(spref->GetHandle());
                        spref->spExtraList->AddRoomLinkedRoomRef(pNode->m_item);
                    }
                    pNode = pNode->m_pkNext;
                }
            }
        }
        return pRoom;
    }
    return 0;
}
}   // namespace f4m_140480930

// @f4 0x140480b00
namespace f4m_140480b00 {
// FUN_140480b00: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140480b00 {
    uint64_t unk00;  // 00

    void FUN_1400906e0();
};

struct Object_140480b00 {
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
    Inner_140480b00* inner;  // 100

    void FUN_140480b00();
};

void Object_140480b00::FUN_140480b00()
{
    inner->FUN_1400906e0();
}
}   // namespace f4m_140480b00

// @f4 0x140480b20
namespace f4m_140480b20 {
extern void* DAT_1459d6ef0;
extern void* DAT_1459d6f00;

void FUN_140090710(void* arg);

struct ObjectB20_140480b20
{
    uint8_t unk00[0xE0];
    void* typeInfo;             
    uint8_t unkE8[0x100 - 0xE8];
    void* field100;             
};

void FUN_140480b20(ObjectB20_140480b20* self, ObjectB20_140480b20* other)
{
    if (other != 0)
    {
        void* typeInfo = other->typeInfo;
        if (typeInfo != DAT_1459d6ef0 && typeInfo != DAT_1459d6f00)
            return;
    }

    if (self == other)
        return;

    FUN_140090710(self->field100);
}
}   // namespace f4m_140480b20

// @f4 0x140480b60
namespace f4m_140480b60 {
struct Object;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

void FUN_14008ff50(unsigned __int64);

unsigned __int64 FUN_140480b60(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14008ff50(apThis->u100);
	return auiArg1;
}
}   // namespace f4m_140480b60

// @f4 0x140480c40
namespace f4m_140480c40 {
uint64_t FUN_140154b60(uint64_t, uint32_t);

uint64_t FUN_140480c40(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t callResult1 = FUN_140154b60(value1, 0x524c4643);
    if (!(callResult1 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
        return value3;
    }
    return callResult1;
}
}   // namespace f4m_140480c40

// @f4 0x140480d10
namespace f4m_140480d10 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
class BGSLocationRefType;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class BGSForcedLocRefType : public BaseFormComponent {
public:
    BGSLocationRefType* forcedType;
};
extern "C" BaseFormComponent* FUN_140154b60(TESForm*, uint32_t);
class ExtraDataList {
public:
    bool HasLocationRefType(const BGSLocationRefType*) const;
};
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm {
public:
    TESBoundObject* BaseObject() const {
        return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0);
    }
    const ExtraDataList* ExtraData() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
    bool HasLocationRefType(BGSLocationRefType* type) const;
};

// src: PC_PDB_2019 0x140480d10
bool TESObjectREFR::HasLocationRefType(BGSLocationRefType* type) const
{
    TESBoundObject* object = BaseObject();
    if (object) {
        BGSForcedLocRefType* forced = static_cast<BGSForcedLocRefType*>(FUN_140154b60(object, 'RLFC'));
        if (forced && ((!type && forced->forcedType) || (type && type == forced->forcedType)))
            return true;
    }
    return ExtraData()->HasLocationRefType(type);
}
}   // namespace f4m_140480d10

// @f4 0x140480d80
namespace f4m_140480d80 {
struct ReadWriteLock
{
    uint32_t state;
    uint32_t owner;
};

struct ExtraDataList
{
    void* records;
    void* presenceBits;
    void* recordPool;
    ReadWriteLock lock;
};

struct ExtraRecord
{
    void* vtable;
    ExtraRecord* next;
    uint8_t type;
    void* value;
};

struct ReferenceData
{
    void* owner;
    ExtraDataList extras;
};

struct Reference
{
    uint8_t baseReference[0x100];
    ReferenceData* data;
};

void FUN_141b10930(ReadWriteLock* lock);
void FUN_141b10bf0(ReadWriteLock* lock);
ExtraRecord* FUN_140080680(ExtraDataList* extras, uint8_t type);

struct ReadLockScope
{
    ReadWriteLock* heldLock;

    void Enter(ReadWriteLock* lock)
    {
        heldLock = lock;
        FUN_141b10930(heldLock);
    }

    void Leave()
    {
        if (heldLock)
            FUN_141b10bf0(heldLock);
    }
};

void** FUN_140480d80(Reference* reference)
{
    ReferenceData* data = reference->data;
    ReadLockScope scope;
    scope.Enter(&data->extras.lock);
    ExtraRecord* record = FUN_140080680(&data->extras, 0x8b);
    scope.Leave();
    return record ? &record->value : 0;
}
}   // namespace f4m_140480d80

// @f4 0x140480de0
namespace f4m_140480de0 {
struct DataHandler {
    uint8_t unk0000[0x100d];
    bool loading;
};
extern DataHandler* DAT_1458cf080;

struct ExtraEntry {
    uint64_t unk00;
    void* value;
};

struct ExtraList;
ExtraEntry* FUN_140154b60(ExtraList* list, uint32_t signature);

struct Cell;
bool FUN_14008d590(Cell* cell, uint32_t flags);
struct CellManager;
CellManager* FUN_140090360(Cell* cell);

struct TESObjectREFR;
void FUN_140380450(CellManager* manager, TESObjectREFR* ref, uint32_t flags);

struct TESObjectREFR {
    void FUN_140480de0();
    bool FUN_140153cc0();

    uint8_t unk000[0x14];
    uint32_t formID;
    uint8_t flags;
    uint8_t unk019[0xc7];
    ExtraList* extra;
    uint8_t unk0e8[0x18];
    Cell* parentCell;
};

// Registers the reference with its cell's manager when it qualifies.
void TESObjectREFR::FUN_140480de0() {
    if (!formID || !(flags & 1) || !FUN_140153cc0() || DAT_1458cf080->loading) {
        return;
    }
    if (extra) {
        ExtraEntry* entry = FUN_140154b60(extra, 0x524c4643);
        if (entry && entry->value) {
            goto add;
        }
    }
    if (!FUN_14008d590(parentCell, 0)) {
        return;
    }
add:
    CellManager* manager = FUN_140090360(parentCell);
    if (manager) {
        FUN_140380450(manager, this, 0);
    }
}
}   // namespace f4m_140480de0

// @f4 0x140480e80
namespace f4m_140480e80 {
// Private type for TESObjectREFR (not in shared headers yet, flagged Q5)
struct TESObjectREFR { // src: PDB 1.10.155
    void* vtable;              // +0x00
    char pad8[0xD8];           // +0x08 to +0xE0
    void* pObjectReference;    // +0xE0
    char padE8[0x18];          // +0xE8 to +0x100
    void* spExtraList;         // +0x100
};

// ExtraDataList::GetEmittanceSource  // src: PDB 1.10.155
extern "C" void* FUN_1400905d0(void* a1);

// FindEmittanceProperty  // src: PDB 1.10.155
extern "C" char FUN_1404834a0(void* a1);

// TESObjectREFR::CheckUsesExternalEmittance  // src: PDB 1.10.155
char __fastcall FUN_140480e80(TESObjectREFR* self) {
    if (*(unsigned char*)((char*)self->pObjectReference + 0x1A) == 0x22) {
        void* emittanceSource = FUN_1400905d0(self->spExtraList);
        if (emittanceSource != nullptr) {
            return 1;
        }
    }
    
    void* p3D = ((void* (__fastcall*)(TESObjectREFR*))((void**)self->vtable)[0x460 / 8])(self);
    
    if (p3D != nullptr) {
        void* p3D_2 = ((void* (__fastcall*)(TESObjectREFR*))((void**)self->vtable)[0x460 / 8])(self);
        char emittanceProperty = FUN_1404834a0(p3D_2);
        
        if (!emittanceProperty) {
            FUN_1400905d0(self->spExtraList);
        }
        
        return emittanceProperty;
    }
    
    return 0;
}
}   // namespace f4m_140480e80

// @f4 0x140480f10
namespace f4m_140480f10 {
struct Holder140480f10 {
    uint8_t unk000[0x100];
    void* object100;
};

void FUN_1400905d0(void* object);

// Forwards the object held at +0x100 to the shared helper.
void FUN_140480f10(Holder140480f10* holder)
{
    FUN_1400905d0(holder->object100);
}
}   // namespace f4m_140480f10

// @f4 0x140480f30
namespace f4m_140480f30 {
struct FUN_140480f30_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

struct FUN_140480f30_Extra;
void FUN_140090600(FUN_140480f30_Extra* extra);

// Reasoned: updates the extra data (0x100) unless the form is of another type than 0x22 / 0x3d.
struct FUN_140480f30_Ref
{
    void FUN_140480f30(const FUN_140480f30_Form* form);

    uint8_t              unk00[0x100];
    FUN_140480f30_Extra* extra; // 0x100
};

void FUN_140480f30_Ref::FUN_140480f30(const FUN_140480f30_Form* form)
{
    if (form)
    {
        int32_t type = form->formType;
        if (type != 0x22 && type != 0x3d)
            return;
    }
    FUN_140090600(extra);
}
}   // namespace f4m_140480f30

// @f4 0x140480f60
namespace f4m_140480f60 {
// FUN_140480f60: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140480f60 {
    uint64_t unk00;  // 00

    void FUN_14008d810();
};

struct Object_140480f60 {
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
    Inner_140480f60* inner;  // 100

    void FUN_140480f60();
};

void Object_140480f60::FUN_140480f60()
{
    inner->FUN_14008d810();
}
}   // namespace f4m_140480f60

// @f4 0x140480f80
namespace f4m_140480f80 {
// FUN_140480f80: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140480f80 {
    uint64_t unk00;  // 00

    void FUN_14008d840();
};

struct Object_140480f80 {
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
    Inner_140480f80* inner;  // 100

    void FUN_140480f80();
};

void Object_140480f80::FUN_140480f80()
{
    inner->FUN_14008d840();
}
}   // namespace f4m_140480f80

// @f4 0x140480fa0
namespace f4m_140480fa0 {
extern "C" void* FUN_14008dc80(void* self, int a2, bool a3);

struct Cls_140480fa0 {
    uint8_t unk00[0x100];
    void* ptr100;
};

extern "C" bool FUN_140480fa0(Cls_140480fa0* self)
{
    void* node = FUN_14008dc80(self->ptr100, 0, true);
    if (node != nullptr) {
        do {
            if (self == node) {
                return true;
            }
            node = FUN_14008dc80(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 0x100), 0, true);
        } while (node != nullptr);
    }
    return false;
}
}   // namespace f4m_140480fa0
