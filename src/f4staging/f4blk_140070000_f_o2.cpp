// src/f4staging/f4blk_140070000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <string.h>

// @f4 0x14007f020
namespace f4m_14007f020 {
class MemoryManager;

struct ReferencedResourceStorage14007f020 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_140080790(ReferencedResourceStorage14007f020* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_14007f020(ReferencedResourceStorage14007f020* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_140080790(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_14007f020

// @f4 0x14007f070
namespace f4m_14007f070 {
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long referenceCount;
};
template<class T> class NiPointer {
public:
    NiPointer(T* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->referenceCount);
    }
    T* object;
};

class ExtraCell3D : public BSExtraData {
public:
    ExtraCell3D(NiRefObject* root);
    NiPointer<NiRefObject> root;
};

// src: RTTI for ExtraCell3D; retains the referenced scene object.
ExtraCell3D::ExtraCell3D(NiRefObject* root) : BSExtraData(2), root(root)
{}
}   // namespace f4m_14007f070

// @f4 0x14007f0a0
namespace f4m_14007f0a0 {
extern "C" char DAT_142c51af8[];
extern "C" char DAT_142c4bdf0[];
struct RC { void** vtable; volatile long refs; };
struct S { void* vtbl; char pad[0x10]; RC* field18; };
void* FUN_14007f0a0(S* self)
{
    self->vtbl = DAT_142c51af8;
    RC* p = self->field18;
    if (p && _InterlockedDecrement(&p->refs) == 0)
        ((void (*)(RC*))p->vtable[1])(p);
    self->vtbl = DAT_142c4bdf0;
    return self->vtbl;
}
}   // namespace f4m_14007f0a0

// @f4 0x14007f0e0
namespace f4m_14007f0e0 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: modding community (NiRefObject: vtable, then the reference count at +08)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    void IncRefCount() { _InterlockedIncrement(&refCount); }

    volatile long refCount;   // 08
};

// src: RTTI
class bhkWorld : public NiRefObject
{
};

template<class T> class NiPointer
{
public:
    NiPointer(T* object) : object(object) { if (object) object->IncRefCount(); }
    ~NiPointer();

    T* object;
};

// src: RTTI
class ExtraHavok : public BSExtraData
{
public:
    ExtraHavok(bhkWorld* world);
    virtual ~ExtraHavok();

    NiPointer<bhkWorld> world;   // 18
    void* unk20;                    // 20
};

ExtraHavok::ExtraHavok(bhkWorld* world) : BSExtraData(0x1), world(world), unk20(0)
{
}
}   // namespace f4m_14007f0e0

// @f4 0x14007f120
namespace f4m_14007f120 {
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long referenceCount;
};
template<class T> class NiPointer {
public:
    NiPointer(T* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->referenceCount);
    }
    T* object;
};

class ExtraHavok : public BSExtraData {
public:
    ExtraHavok(NiRefObject* world);
    void* simulation;
    NiPointer<NiRefObject> world;
};

// src: RTTI for ExtraHavok; retains the referenced physics world.
ExtraHavok::ExtraHavok(NiRefObject* world) : BSExtraData(1), simulation(0), world(world)
{}
}   // namespace f4m_14007f120

// @f4 0x14007f200
namespace f4m_14007f200 {
// src: RTTI vtable ??_7ExtraRegionList@@6B@
struct ExtraRegionList {
    virtual ~ExtraRegionList();
    void* unk08;
    unsigned short unk10;
    unsigned char type;
    void* unk18;
    ExtraRegionList() {}
};

ExtraRegionList* FUN_14007f200(ExtraRegionList* self, void* p)
{
    self->type = 4;
    self->unk18 = p;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraRegionList::ExtraRegionList();
    return self;
}
}   // namespace f4m_14007f200

// @f4 0x14007f230
namespace f4m_14007f230 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraProcessMiddleLow : BSExtraData { unsigned int m18; ExtraProcessMiddleLow(); virtual ~ExtraProcessMiddleLow(); };
ExtraProcessMiddleLow::ExtraProcessMiddleLow() : BSExtraData(9), m18(0) {}
}   // namespace f4m_14007f230

// @f4 0x14007f260
namespace f4m_14007f260 {
// src: RTTI vtable ??_7ExtraCellMusicType@@6B@
struct ExtraCellMusicType {
    virtual ~ExtraCellMusicType();
    void* unk08;
    unsigned short unk10;
    unsigned char type;
    void* unk18;
    ExtraCellMusicType() {}
};

ExtraCellMusicType* FUN_14007f260(ExtraCellMusicType* self, void* p)
{
    self->type = 7;
    self->unk18 = p;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraCellMusicType::ExtraCellMusicType();
    return self;
}
}   // namespace f4m_14007f260

// @f4 0x14007f290
namespace f4m_14007f290 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_14007f290(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_14007f290(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f290

// @f4 0x14007f2b0
namespace f4m_14007f2b0 {
// src: RTTI vtable ??_7ExtraCellAcousticSpace@@6B@
struct ExtraCellAcousticSpace {
    virtual ~ExtraCellAcousticSpace();
    void* unk08;
    unsigned short unk10;
    unsigned char type;
    void* unk18;
    ExtraCellAcousticSpace() {}
};

ExtraCellAcousticSpace* FUN_14007f2b0(ExtraCellAcousticSpace* self, void* p)
{
    self->type = 0x7d;
    self->unk18 = p;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraCellAcousticSpace::ExtraCellAcousticSpace();
    return self;
}
}   // namespace f4m_14007f2b0

// @f4 0x14007f2e0
namespace f4m_14007f2e0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_14007f2e0(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_14007f2e0(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f2e0

// @f4 0x14007f300
namespace f4m_14007f300 {
// src: RTTI vtable ??_7ExtraCellSkyRegion@@6B@
struct ExtraCellSkyRegion {
    virtual ~ExtraCellSkyRegion();
    void* unk08;
    unsigned short unk10;
    unsigned char type;
    void* unk18;
    ExtraCellSkyRegion() {}
};

ExtraCellSkyRegion* FUN_14007f300(ExtraCellSkyRegion* self, void* p)
{
    self->type = 8;
    self->unk18 = p;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraCellSkyRegion::ExtraCellSkyRegion();
    return self;
}
}   // namespace f4m_14007f300

// @f4 0x14007f330
namespace f4m_14007f330 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_14007f330(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_14007f330(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f330

// @f4 0x14007f350
namespace f4m_14007f350 {
// src: RTTI vtable ??_7ExtraCellImageSpace@@6B@
struct ExtraCellImageSpace {
    virtual ~ExtraCellImageSpace();
    void* unk08;
    unsigned short unk10;
    unsigned char type;
    void* unk18;
    ExtraCellImageSpace() {}
};

ExtraCellImageSpace* FUN_14007f350(ExtraCellImageSpace* self, void* p)
{
    self->type = 0x56;
    self->unk18 = p;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraCellImageSpace::ExtraCellImageSpace();
    return self;
}
}   // namespace f4m_14007f350

// @f4 0x14007f380
namespace f4m_14007f380 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_14007f380(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_14007f380(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f380

// @f4 0x14007f3a0
namespace f4m_14007f3a0 {
extern void* const DAT_142c51bf8[];

// src: RTTI
struct ExtraCellWaterType {
    void* vfptr;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint64_t unk18;
};

ExtraCellWaterType* FUN_14007f3a0(ExtraCellWaterType* self) {
    self->unk08 = 0;
    self->vfptr = (void*)DAT_142c51bf8;
    self->unk12 = 3;
    self->unk10 = 0;
    self->unk18 = 0;
    return self;
}
}   // namespace f4m_14007f3a0

// @f4 0x14007f3d0
namespace f4m_14007f3d0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_14007f3d0(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_14007f3d0(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f3d0

// @f4 0x14007f3f0
namespace f4m_14007f3f0 {
// src: RTTI ??_7ExtraSeenData@@6B@
struct BSExtraData {
    virtual ~BSExtraData() {}
    void* f08;
    uint16_t f10;
    uint8_t f12;
    BSExtraData() : f08(nullptr), f10(0), f12(5) {}
};

// src: RTTI ??_7ExtraSeenData@@6B@
struct ExtraSeenData : BSExtraData {
    uint64_t f18;
    ExtraSeenData();
};

ExtraSeenData::ExtraSeenData() : f18(0) {}

ExtraSeenData* FUN_14007f3f0(ExtraSeenData* self)
{
    self->ExtraSeenData::ExtraSeenData();
    return self;
}
}   // namespace f4m_14007f3f0

// @f4 0x14007f420
namespace f4m_14007f420 {
extern "C" char DAT_142c51c18[];
extern "C" char DAT_142c4bdf0[];
struct RC { void** vtable; volatile long refs; };
struct S { void* vtbl; char pad[0x10]; RC* field18; };
void* FUN_14007f420(S* self)
{
    self->vtbl = DAT_142c51c18;
    RC* p = self->field18;
    if (p)
        ((void (*)(RC*, int))p->vtable[0])(p, 1);
    self->vtbl = DAT_142c4bdf0;
    return self->vtbl;
}
}   // namespace f4m_14007f420

// @f4 0x14007f460
namespace f4m_14007f460 {
// src: RTTI ??_7ExtraNorthRotation@@6B@
struct BSExtraData {
    virtual ~BSExtraData() {}
    void* f08;
    uint16_t f10;
    uint8_t f12;
    BSExtraData() : f08(nullptr), f10(0), f12(0x42) {}
};

// src: RTTI ??_7ExtraNorthRotation@@6B@
struct ExtraNorthRotation : BSExtraData {
    uint32_t f18;
    ExtraNorthRotation();
};

ExtraNorthRotation::ExtraNorthRotation() : f18(0) {}

ExtraNorthRotation* FUN_14007f460(ExtraNorthRotation* self)
{
    self->ExtraNorthRotation::ExtraNorthRotation();
    return self;
}
}   // namespace f4m_14007f460

// @f4 0x14007f490
namespace f4m_14007f490 {
// src: RTTI ??_7ExtraDetachTime@@6B@
struct BSExtraData {
    virtual ~BSExtraData() {}
    void* f08;
    uint16_t f10;
    uint8_t f12;
    BSExtraData() : f08(nullptr), f10(0), f12(0xa) {}
};

// src: RTTI ??_7ExtraDetachTime@@6B@
struct ExtraDetachTime : BSExtraData {
    uint32_t f18;
    ExtraDetachTime();
};

ExtraDetachTime::ExtraDetachTime() : f18(0) {}

ExtraDetachTime* FUN_14007f490(ExtraDetachTime* self)
{
    self->ExtraDetachTime::ExtraDetachTime();
    return self;
}
}   // namespace f4m_14007f490

// @f4 0x14007f4c0
namespace f4m_14007f4c0 {
// src: RTTI ??_7ExtraCellGodRays@@6B@
struct BSExtraData {
    virtual ~BSExtraData() {}
    void* f08;
    uint16_t f10;
    uint8_t f12;
};

// src: RTTI ??_7ExtraCellGodRays@@6B@
struct ExtraCellGodRays : BSExtraData {
    uint64_t f18;
};

ExtraCellGodRays* FUN_14007f4c0(ExtraCellGodRays* self, uint64_t p)
{
    self->f12 = 0x76;
    self->f18 = p;
    self->f08 = nullptr;
    self->f10 = 0;
    self->ExtraCellGodRays::ExtraCellGodRays();
    return self;
}
}   // namespace f4m_14007f4c0

// @f4 0x14007f4f0
namespace f4m_14007f4f0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_14007f4f0(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_14007f4f0(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f4f0

// @f4 0x14007f500
namespace f4m_14007f500 {
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** FUN_14007f500(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}
}   // namespace f4m_14007f500

// @f4 0x14007f520
namespace f4m_14007f520 {
void* FUN_14007f520(void** self) { *self = NULL; return self; }
}   // namespace f4m_14007f520

// @f4 0x14007f530
namespace f4m_14007f530 {
struct RefObj {
    char pad08[8];
    long ref;
};

struct RefPtr {
    RefObj* ptr;
};

RefPtr* FUN_14007f530(RefPtr* self, RefObj* p)
{
    self->ptr = p;
    if (p)
        _InterlockedIncrement(&p->ref);
    return self;
}
}   // namespace f4m_14007f530

// @f4 0x14007f550
namespace f4m_14007f550 {
void* FUN_14007f550(void** self) { *self = NULL; return self; }
}   // namespace f4m_14007f550

// @f4 0x14007f560
namespace f4m_14007f560 {
struct RefObj {
    virtual void slot0();
    virtual void destroy();
    long ref;
};

struct RefPtr {
    RefObj* ptr;
};

void FUN_14007f560(RefPtr* self)
{
    RefObj* p = self->ptr;
    if (p && _InterlockedDecrement(&p->ref) == 0)
        p->destroy();
}
}   // namespace f4m_14007f560

// @f4 0x14007f580
namespace f4m_14007f580 {
struct RefObj {
    virtual void slot0();
    virtual void destroy();
    long ref;
};

struct RefPtr {
    RefObj* ptr;
};

void FUN_14007f580(RefPtr* self)
{
    RefObj* p = self->ptr;
    if (p && _InterlockedDecrement(&p->ref) == 0)
        p->destroy();
}
}   // namespace f4m_14007f580

// @f4 0x14007f5a0
namespace f4m_14007f5a0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5a0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5a0

// @f4 0x14007f5b0
namespace f4m_14007f5b0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5b0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5b0

// @f4 0x14007f5c0
namespace f4m_14007f5c0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5c0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5c0

// @f4 0x14007f5d0
namespace f4m_14007f5d0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5d0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5d0

// @f4 0x14007f5e0
namespace f4m_14007f5e0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5e0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5e0

// @f4 0x14007f5f0
namespace f4m_14007f5f0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5f0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5f0

// @f4 0x14007f600
namespace f4m_14007f600 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f600(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f600

// @f4 0x14007f610
namespace f4m_14007f610 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f610(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f610

// @f4 0x14007f620
namespace f4m_14007f620 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f620(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f620

// @f4 0x14007f630
namespace f4m_14007f630 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f630(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f630

// @f4 0x14007f640
namespace f4m_14007f640 {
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
RefCell42a* FUN_14007f640(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_14007f640

// @f4 0x14007f680
namespace f4m_14007f680 {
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
RefCell42a* FUN_14007f680(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_14007f680

// @f4 0x14007f6c0
namespace f4m_14007f6c0 {
extern "C" char DAT_142c51af8[];
extern "C" char DAT_142c4bdf0[];
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
struct RC { void** vtable; volatile long refs; };
struct S { void* vtbl; char pad[0x10]; RC* field18; };
S* FUN_14007f6c0(S* self, uint32_t flags)
{
    self->vtbl = DAT_142c51af8;
    RC* p = self->field18;
    if (p && _InterlockedDecrement(&p->refs) == 0)
        ((void (*)(RC*))p->vtable[1])(p);
    self->vtbl = DAT_142c4bdf0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, nullptr);
    }
    return self;
}
}   // namespace f4m_14007f6c0

// @f4 0x14007f740
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f740 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_14007f740(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f740
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f790
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f790 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_14007f790(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f790
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f7e0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f7e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_14007f7e0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f7e0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f830
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f830 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_14007f830(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f830
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f880
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f880 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_14007f880(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f880
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f8d0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f8d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_14007f8d0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f8d0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f920
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f920 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_14007f920(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f920
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f970
namespace f4m_14007f970 {
class ExtraHavok {
public:
    void* FUN_14007f970(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_14007f160(void* object);

void* ExtraHavok::FUN_14007f970(unsigned int flags)
{
    FUN_14007f160(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14007f970

// @f4 0x14007f9d0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f9d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_14007f9d0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f9d0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007fa20
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007fa20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_14007fa20(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007fa20
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007fa70
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007fa70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_14007fa70(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007fa70
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007fac0
namespace f4m_14007fac0 {
extern "C" {
    extern void* DAT_142c51c18;
    extern void* DAT_142c4bdf0;
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

struct Obj { void* vtbl; char pad[0x10]; void* ptr; };

Obj* FUN_14007fac0(Obj* self, uint32_t b)
{
    self->vtbl = &DAT_142c51c18;
    if (self->ptr) {
        void** vt = *(void***)self->ptr;
        ((int(*)(void*, int))vt[0])(self->ptr, 1);
    }
    self->vtbl = &DAT_142c4bdf0;
    if (b & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14007fac0

// @f4 0x14007fc10
namespace f4m_14007fc10 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14007fc10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007fc10

// @f4 0x14007fc60
namespace f4m_14007fc60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14007fc60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14007fc60

// @f4 0x14007fcd0
namespace f4m_14007fcd0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14007fcd0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14007fcd0

// @f4 0x14007fd30
namespace f4m_14007fd30 {
// FUN_14007fd30: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14007fd30;

class Checker_14007fd30 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14007fd30* a_item);  // 20
};

struct Callback_14007fd30 {
    bool*              result;   // 00
    Checker_14007fd30* checker;  // 08

    uint32_t FUN_14007fd30(void* a_key, Item_14007fd30* a_item);
};

uint32_t Callback_14007fd30::FUN_14007fd30(void* a_key, Item_14007fd30* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14007fd30

// @f4 0x14007fd70
namespace f4m_14007fd70 {
struct ExtraData {
    virtual void slot0();
    virtual bool isEqual();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
};

bool FUN_14007fd70(ExtraData* self, ExtraData* other)
{
    if (other && self->type == other->type)
        return self->isEqual();
    return true;
}
}   // namespace f4m_14007fd70

// @f4 0x14007fd90
namespace f4m_14007fd90 {
// Always false (a trivial override).
bool FUN_14007fd90()
{
    return false;
}
}   // namespace f4m_14007fd90

// @f4 0x14007fda0
namespace f4m_14007fda0 {
struct ExtraData {
    virtual void slot0();
    virtual bool isEqual();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
};

bool FUN_14007fda0(ExtraData* self, ExtraData* other)
{
    if (other && self->type == other->type)
        return self->isEqual();
    return true;
}
}   // namespace f4m_14007fda0

// @f4 0x14007fdc0
namespace f4m_14007fdc0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_14007fdc0
{
    explicit ScopedMemoryContext_14007fdc0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14007fdc0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData;

struct ExtraFlags_14007fdc0
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint16_t d;
    uint8_t e;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;         // 0x00
    BSExtraData** ppTail;       // 0x08
    uint8_t* pFlags;            // 0x10

    void SetHasExtra(unsigned char acType);
};

// src: PC_PDB_2019 0x14007fdc0
void BaseExtraList::SetHasExtra(unsigned char acType)
{
    ScopedMemoryContext_14007fdc0 scope(0x5e);
    uint32_t index = acType >> 3;
    if (index < 0x1b)
    {
        if (!pFlags)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x1b, 0, false);
            ExtraFlags_14007fdc0* flags = (ExtraFlags_14007fdc0*)memory;
            pFlags = (uint8_t*)flags;
            flags->a = 0;
            flags->b = 0;
            flags->c = 0;
            flags->d = 0;
            flags->e = 0;
        }
        pFlags[index] |= (uint8_t)(1 << (acType & 7));
    }
}
}   // namespace f4m_14007fdc0

// @f4 0x14007fed0
namespace f4m_14007fed0 {
// src: PC_PDB_2019 0x14007fed0
// One change from v3: name the TLS slots g_<address> (standards data names).

enum EXTRA_DATA_TYPE : int {};

class BSExtraData;

class BaseExtraList {
public:
	BSExtraData* pHead;
	BSExtraData** ppTail;
	unsigned char* pFlags;

protected:
	static BSExtraData* GetLastExtra(const BaseExtraList* apList, EXTRA_DATA_TYPE aeType);
	static void CheckDirty();
};

extern __declspec(thread) const BaseExtraList* g_146a8c018;
extern __declspec(thread) BSExtraData* g_146a8c020[0xd6];

BSExtraData* BaseExtraList::GetLastExtra(const BaseExtraList* apList, EXTRA_DATA_TYPE aeType)
{
	BSExtraData* pretval = 0;
	if (apList == g_146a8c018) {
		CheckDirty();
		if ((unsigned int)aeType <= 0xd5) {
			pretval = g_146a8c020[aeType];
		}
	}
	return pretval;
}
}   // namespace f4m_14007fed0

// @f4 0x14007ff40
namespace f4m_14007ff40 {
struct ExtraDataList;

struct ExtraData
{
    void* vtable;
    ExtraData* next;
    uint16_t flags;
    uint8_t type;
};

const size_t extraTypeCount = 214;
extern __declspec(thread) ExtraDataList* DAT_146a8c018;
extern __declspec(thread) ExtraData* DAT_146a8c020[extraTypeCount];

void FUN_14007ff40(ExtraDataList* list, ExtraData* record)
{
    if (!list)
        return;

    if (record)
    {
        if (list != DAT_146a8c018)
        {
            memset(DAT_146a8c020, 0, sizeof(DAT_146a8c020));
            DAT_146a8c018 = list;
        }
        DAT_146a8c020[record->type] = record;
    }
}
}   // namespace f4m_14007ff40
