// src/f4staging/f4blk_142390000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x142398030
namespace f4m_142398030 {
extern "C" {
extern const unsigned char DAT_142f00910[];
extern const unsigned char DAT_142f009c8[];
extern const unsigned char DAT_142f007c8[];
extern const unsigned char DAT_142f007e0[];

void FUN_14210ebf0(void* obj);
void FUN_14239c600(void* bundle, void* entry);
void FUN_14232a330(void* prim, bool maskPresent);
}

namespace Scaleform {
namespace Render {

class FilterSet;
class BundleEntry;

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() {}
    void Init(T* obj) {
        if (obj)
            FUN_14210ebf0(obj);
        pObject = obj;
    }
};

struct ArrayData {
    void* Data;
    size_t Size;
    size_t Capacity;

    ArrayData() : Data(0), Size(0), Capacity(0) {}
};

class Bundle {
public:
    const void* vftable;
    uint32_t RefCount;
    uint32_t pad0c;
    ArrayData Entries;
    uint64_t pTop;
    bool NeedUpdate;
    uint32_t FrameId;

    Bundle(BundleEntry* top)
        : vftable(DAT_142f00910), RefCount(1), Entries(), NeedUpdate(true), FrameId(0) {
        FUN_14239c600(this, top);
        NeedUpdate = true;
        vftable = DAT_142f009c8;
    }
};

class CacheablePrimitive {
public:
    const void* vftable;
    uint64_t refCountField;
    const void* interfaceVftable;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;

    CacheablePrimitive(bool maskPresent) {
        FUN_14232a330(this, maskPresent);
    }
};

class FilterPrimitive : public CacheablePrimitive {
public:
    Ptr<FilterSet> pFilters;

    FilterPrimitive(FilterSet* filters, bool maskPresent)
        : CacheablePrimitive(maskPresent) {
        vftable = DAT_142f007c8;
        interfaceVftable = DAT_142f007e0;
        pFilters.Init(filters);
    }
};

class FilterBundle : public Bundle {
public:
    FilterPrimitive Prim;

    // src: PC_PDB_2019 0x142398030
    FilterBundle(FilterSet* filters, bool maskPresent);
};

// src: PC_PDB_2019 0x142398030
FilterBundle::FilterBundle(FilterSet* filters, bool maskPresent)
    : Bundle(0), Prim(filters, maskPresent) {
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142398030

// @f4 0x1423980e0
namespace f4m_1423980e0 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	char pad18[0x38];
	unsigned __int64 u50;
};

extern char DAT_142f007c8[];
extern char DAT_142f007e0[];
void FUN_14232a330(Object*, unsigned int);
void FUN_14210ebf0(unsigned __int64);

Object* FUN_1423980e0(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	FUN_14232a330(apThis, (unsigned char)auiArg2);
	apThis->p0 = DAT_142f007c8;
	apThis->p10 = DAT_142f007e0;
	if (auiArg1)
	{
	FUN_14210ebf0(auiArg1);
	}
	apThis->u50 = auiArg1;
	return apThis;
}
}   // namespace f4m_1423980e0

// @f4 0x142398130
namespace f4m_142398130 {
uint64_t FUN_14210ebf0(uint64_t);

extern unsigned char DAT_143873020[];

uint64_t FUN_142398130(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value101;
    if (!(value101 == reinterpret_cast<uintptr_t>(DAT_143873020))) {
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value101);
        *reinterpret_cast<uint32_t*>(value341 + 0x8) = (*reinterpret_cast<const uint32_t*>(value341 + 0x8) + 1);
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value401 == 0)) {
        FUN_14210ebf0(value401);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value541;
    return arg1;
}
}   // namespace f4m_142398130

// @f4 0x1423981a0
namespace f4m_1423981a0 {
// The vtables this constructor installs (no RTTI names for the class's own ones in the symbol map).
extern const void* const DAT_142f00910;
extern const void* const DAT_142f009a8;
extern const void* const DAT_142d274a0;  // Scaleform::RefCountImplCore's vtable (??_7RefCountImplCore@Scaleform@@6B@)
extern const void* const DAT_142f007a8;
extern const void* const DAT_142f007b0;

// A Scaleform object with three vtables: its primary base (reference count at +8), a RefCountImpl base at +0x38 and
// a third interface at +0x48.
struct ScaleformTripleBaseObject
{
	const void* volatile m_vtable;
	volatile int m_refCount;
	void* volatile m_unk10;
	void* volatile m_unk18;
	void* volatile m_unk20;
	void* m_unk28;
	bool m_unk30;
	int m_unk34;
	const void* volatile m_refCountImplVtable;
	volatile int m_refCountImplCount;
	const void* volatile m_interfaceVtable;
	void* volatile m_unk50;
	void* volatile m_unk58;
	void* volatile m_unk60;

	ScaleformTripleBaseObject* FUN_1423981a0();
};

void FUN_14239c600(ScaleformTripleBaseObject* a_object, void* a_argument);

// Constructor: the primary base (count 1, empty fields, flag set), its initialisation through FUN_14239c600, then the
// class's own vtables and the RefCountImpl base (count 1) and the empty fields after it.
ScaleformTripleBaseObject* ScaleformTripleBaseObject::FUN_1423981a0()
{
	m_refCount = 1;
	m_vtable = &DAT_142f00910;
	m_unk10 = 0;
	m_unk18 = 0;
	m_unk20 = 0;
	m_unk30 = true;
	m_unk34 = 0;
	FUN_14239c600(this, 0);
	m_unk30 = true;
	m_vtable = &DAT_142f009a8;
	m_refCountImplVtable = &DAT_142d274a0;
	m_refCountImplCount = 1;
	m_refCountImplVtable = &DAT_142f007a8;
	m_interfaceVtable = &DAT_142f007b0;
	m_unk50 = 0;
	m_unk58 = 0;
	m_unk60 = 0;
	return this;
}
}   // namespace f4m_1423981a0

// @f4 0x142398270
namespace f4m_142398270 {
// src: PDB 1.10.155 -- Scaleform::Render::PrimitiveBundle::PrimitiveBundle

extern const void *DAT_142f00950[];

struct TreeCacheRoot;

struct Primitive {
    char reserved[1];
};

struct Renderer2DImpl {
    char reserved[0x50];
    void *pObject;
};

struct SortKey {
    char reserved[8];
    void *Data;
};

void FUN_142397fc0(void *pThis, void *proot, Renderer2DImpl *pr2d);
void FUN_14232a860(Primitive *pPrim, void *pObject, void *pFill);

namespace Scaleform { namespace Render {

struct PrimitiveBundle {
    const void **vftable;
    char reserved[0x38];
    Renderer2DImpl *pRenderer2D;
    Primitive Prim;

    PrimitiveBundle(TreeCacheRoot *proot, const SortKey *key, Renderer2DImpl *pr2d); // src: PDB 1.10.155
};

PrimitiveBundle::PrimitiveBundle(TreeCacheRoot *proot, const SortKey *key, Renderer2DImpl *pr2d)
{
    FUN_142397fc0(this, proot, pr2d);
    Renderer2DImpl *renderer = pRenderer2D;
    vftable = DAT_142f00950;
    void *pObject = renderer->pObject;
    void *pFill = key->Data;
    FUN_14232a860(&Prim, pObject, pFill);
}

}}
}   // namespace f4m_142398270

// @f4 0x142398490
namespace f4m_142398490 {
extern void* DAT_142f00858;
extern void* DAT_142f00860;

namespace Scaleform
{
    // src: RTTI
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace Render
    {
        // src: PC_PDB_2019 0x142398490
        class ProjectionMatrix3DPrimitive : public RefCountImplCore
        {
        public:
            ProjectionMatrix3DPrimitive();

            void* interfaceVtbl;
            char pad18[8];
            float ProjectionMatrix[4][4];
            bool bHasProjectionMatrix;
        };

        // src: PC_PDB_2019 0x142398490
        ProjectionMatrix3DPrimitive::ProjectionMatrix3DPrimitive()
        {
            *reinterpret_cast<void**>(this) = &DAT_142f00858;
            interfaceVtbl = &DAT_142f00860;
            memset(ProjectionMatrix, 0, sizeof(ProjectionMatrix));
            ProjectionMatrix[0][0] = 1.0f;
            ProjectionMatrix[1][1] = 1.0f;
            ProjectionMatrix[2][2] = 1.0f;
            ProjectionMatrix[3][3] = 1.0f;
            bHasProjectionMatrix = false;
        }
    }
}
}   // namespace f4m_142398490

// @f4 0x142398630
namespace f4m_142398630 {
namespace Scaleform {
namespace Render {

class MeshProvider
{
public:
    virtual ~MeshProvider();
};

class SortKeyInterface
{
public:
    virtual ~SortKeyInterface();
    virtual void Init(void* data) = 0;
};

class SortKey
{
public:
    SortKey(MeshProvider* fill, bool is3D);

    SortKeyInterface* pImpl;
    void* Data;
};

}
}

extern char DAT_1438a05c0[];
extern char DAT_1438a05d0[];

// src: PC_PDB_2019 0x142398630
Scaleform::Render::SortKey::SortKey(Scaleform::Render::MeshProvider* fill, bool is3D)
{
    Data = fill;
    if (!is3D) {
        pImpl = (Scaleform::Render::SortKeyInterface*)DAT_1438a05c0;
        (*(void (**)(Scaleform::Render::SortKeyInterface*, void*))(*(uint8_t**)DAT_1438a05c0 + 8))(pImpl, Data);
    }
    else {
        pImpl = (Scaleform::Render::SortKeyInterface*)DAT_1438a05d0;
        (*(void (**)(Scaleform::Render::SortKeyInterface*, void*))(*(uint8_t**)DAT_1438a05d0 + 8))(pImpl, Data);
    }
}
}   // namespace f4m_142398630

// @f4 0x142398680
namespace f4m_142398680 {
// src: PC_PDB_2019 0x142398680 (Scaleform::Render::SortKeyInterface, only the vtable slots used)
struct SortKeyInterface_142398680 {
    virtual void Slot0();     // src: reasoned
    virtual void Slot1(void* data);  // src: reasoned
};

struct PrimitiveFill_142398680;

// src: PC_PDB_2019 0x142398680 (Scaleform::Render::SortKey)
struct SortKey_142398680 {
    SortKeyInterface_142398680* pImpl;
    PrimitiveFill_142398680* Data;
};

extern SortKeyInterface_142398680 DAT_1438a05a0;
extern SortKeyInterface_142398680 DAT_1438a05b0;

// src: PC_PDB_2019 0x142398680 (SortKey::SortKey(PrimitiveFill* fill, bool is3D))
SortKey_142398680* FUN_142398680(SortKey_142398680* self, PrimitiveFill_142398680* fill, bool is3D) {
    self->Data = fill;
    if (!is3D) {
        self->pImpl = &DAT_1438a05a0;
        self->pImpl->Slot1(fill);
    } else {
        self->pImpl = &DAT_1438a05b0;
        self->pImpl->Slot1(fill);
    }
    return self;
}
}   // namespace f4m_142398680

// @f4 0x1423986d0
namespace f4m_1423986d0 {
class DispatchInterface1423986d0_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(int64_t) = 0;
};

extern unsigned char DAT_1438a0588[];

uint64_t FUN_1423986d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DAT_1438a0588) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 8));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))));
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    reinterpret_cast<DispatchInterface1423986d0_21*>(value1)->Invoke(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))));
    return arg1;
}
}   // namespace f4m_1423986d0

// @f4 0x142398700
namespace f4m_142398700 {
namespace Scaleform {
namespace Render {

enum class SortKeyType : int
{
    UserData = 14
};

namespace UserDataState
{
struct Data;
}

struct SortKeyInterface;

}
}

extern void* DAT_1438a0698;
extern void* DAT_1438a06a8;

namespace Scaleform {
namespace Render {

class SortKey
{
public:
    SortKey(SortKeyType keyType, UserDataState::Data* data);

private:
    SortKeyInterface* pImpl;
    void* Data;
};

// src: PC_PDB_2019 0x142398700
SortKey::SortKey(SortKeyType keyType, UserDataState::Data* data)
{
    if (keyType == SortKeyType::UserData)
    {
        pImpl = (SortKeyInterface*)&DAT_1438a0698;
        Data = data;
        ((void(__fastcall*)(SortKeyInterface*, void*))(*(void***)&DAT_1438a0698)[1])(pImpl, data);
    }
    else
    {
        pImpl = (SortKeyInterface*)&DAT_1438a06a8;
        Data = nullptr;
        ((void(__fastcall*)(SortKeyInterface*, void*))(*(void***)&DAT_1438a06a8)[1])(pImpl, nullptr);
    }
}

}
}
}   // namespace f4m_142398700

// @f4 0x142398760
namespace f4m_142398760 {
struct Target
{
    virtual void unknown000();
    virtual void unknown008(uint64_t value);
};

extern Target DAT_1438a0658;
extern Target DAT_1438a0668;

struct Object
{
    Target* target;
    uint64_t value;
};

Object* FUN_142398760(Object* object, int type, uint64_t value)
{
    if (type == 10)
    {
        object->target = &DAT_1438a0658;
        object->value = value;
        object->target->unknown008(value);
    }
    else
    {
        object->target = &DAT_1438a0668;
        object->value = 0;
        object->target->unknown008(0);
    }
    return object;
}
}   // namespace f4m_142398760

// @f4 0x1423987c0
namespace f4m_1423987c0 {
// An error category: a singleton object with virtual functions.
struct Category_1423987c0
{
    virtual void unk00();
    virtual void Notify(void* value); // slot 1
};

extern Category_1423987c0 DAT_1438a0678; // the category used for code 12
extern Category_1423987c0 DAT_1438a0688; // the default category

inline Category_1423987c0& SpecialCategory_1423987c0() { return DAT_1438a0678; }
inline Category_1423987c0& DefaultCategory_1423987c0() { return DAT_1438a0688; }

// A value paired with its category.
struct CategorizedValue_1423987c0
{
    CategorizedValue_1423987c0* FUN_1423987c0(int32_t code, void* value);

    Category_1423987c0* category; // 0x00
    void*               value;    // 0x08
};

// Constructor: code 12 keeps the value under its own category, anything else becomes an empty default.
CategorizedValue_1423987c0* CategorizedValue_1423987c0::FUN_1423987c0(int32_t code, void* value)
{
    if (code == 12)
    {
        category = &SpecialCategory_1423987c0();
        this->value = value;
        category->Notify(value);
        return this;
    }
    category = &DefaultCategory_1423987c0();
    this->value = NULL;
    category->Notify(NULL);
    return this;
}
}   // namespace f4m_1423987c0

// @f4 0x142398820
namespace f4m_142398820 {
struct Target
{
    virtual void unknown000();
    virtual void unknown008(void* value);
};

struct Object
{
    Target* target;
    void* value;
};

extern Target DAT_1438a0638;
extern Target DAT_1438a0648;

Object* FUN_142398820(Object* object, int mode, void* value)
{
    if (mode == 8)
    {
        object->target = &DAT_1438a0638;
        object->value = value;
        object->target->unknown008(value);
    }
    else
    {
        object->target = &DAT_1438a0648;
        object->value = 0;
        object->target->unknown008(0);
    }
    return object;
}
}   // namespace f4m_142398820

// @f4 0x142398880
namespace f4m_142398880 {
namespace Scaleform {
namespace Render {

enum SortKeyType { SortKey_Dummy };
enum BlendMode { Blend_None };

class SortKeyInterface
{
public:
    virtual void vfunc0();
    virtual void InitData(unsigned long long data);
};

}
}

extern Scaleform::Render::SortKeyInterface DAT_1438a0618;
extern Scaleform::Render::SortKeyInterface DAT_1438a0608;
extern Scaleform::Render::SortKeyInterface DAT_1438a0628;

static Scaleform::Render::SortKeyInterface& GetBlendA() { return DAT_1438a0618; }
static Scaleform::Render::SortKeyInterface& GetBlendB() { return DAT_1438a0608; }
static Scaleform::Render::SortKeyInterface& GetOther() { return DAT_1438a0628; }

bool IsInValueSet2_7_13_14(unsigned int mode);

namespace Scaleform {
namespace Render {

class SortKey
{
public:
    SortKey(SortKeyType blendKeyType, BlendMode mode);
    SortKeyInterface* pImpl;
    void* Data;
};

// src: PC_PDB_2019 0x142398880
SortKey::SortKey(SortKeyType blendKeyType, BlendMode mode)
{
    if ((int)blendKeyType == 6)
    {
        bool alloc = IsInValueSet2_7_13_14(mode);
        Data = (void*)(long long)mode;
        if (alloc)
        {
            pImpl = &GetBlendA();
            GetBlendA().InitData((unsigned long long)Data);
        }
        else
        {
            pImpl = &GetBlendB();
            GetBlendB().InitData((unsigned long long)Data);
        }
    }
    else
    {
        pImpl = &GetOther();
        Data = (void*)(long long)mode;
        GetOther().InitData((unsigned long long)Data);
    }
}

}
}
}   // namespace f4m_142398880

// @f4 0x142398a00
namespace f4m_142398a00 {
extern const unsigned char DAT_142d274a0[];
extern const unsigned char DAT_142f00880[];
extern const unsigned char DAT_142f00888[];

void FUN_14210ebf0(void* object);

struct RefCountImplCore
{
    const void* volatile vftable; // +0x00
    volatile int refCount;        // +0x08
};

struct UserDataPrimitive : RefCountImplCore
{
    const void* interfaceVftable; // +0x10
    void* pUserData;              // +0x18
};

// Scaleform::Render::UserDataPrimitive::UserDataPrimitive — src: PC_PDB_2019 0x142398a00
UserDataPrimitive* FUN_142398a00(UserDataPrimitive* self, void* data)
{
    self->vftable = DAT_142d274a0;
    self->refCount = 1;
    self->vftable = DAT_142f00880;
    self->interfaceVftable = DAT_142f00888;
    if (data != nullptr)
    {
        FUN_14210ebf0(data);
    }
    self->pUserData = data;
    return self;
}
}   // namespace f4m_142398a00

// @f4 0x142398a70
namespace f4m_142398a70 {
extern "C" char DAT_142f00910[];
extern "C" char DAT_142f00a08[];
extern "C" char DAT_142f00830[];
extern "C" char DAT_142f00838[];
extern "C" char DAT_142d274a0[];
extern "C" void FUN_14239c600(void* bundle, void* entry);

struct Mat4 { float M[3][4]; };
struct MatRef {
    void* vt;
    volatile int ref;
    char pad[4];
    Mat4 m;
};
struct Bundle {
    void* vt;
    volatile int ref;
    void* data;
    unsigned __int64 size;
    unsigned __int64 cap;
    void* ptop;
    bool needUpdate;
    volatile unsigned int frameId;
    char pad38[8];
    void* primVt;
    volatile int primRef;
    char primPad[4];
    void* primIvt;
    char primPad2[8];
    Mat4 view;
    bool hasView;
    char pad91[15];
};

// src: PC_PDB_2019 0x142398a70
Bundle* FUN_142398a70(Bundle* self, MatRef* pvm)
{
    self->ref = 1;
    void** pvt0 = &self->vt;
    *pvt0 = DAT_142f00910;
    self->data = 0;
    self->size = 0;
    self->cap = 0;
    bool* pNeed = &self->needUpdate;
    *pNeed = true;
    self->frameId = 0;
    FUN_14239c600(self, 0);
    self->needUpdate = true;
    void** pvt = &self->vt;
    *pvt = DAT_142f00a08;

    self->primVt = DAT_142d274a0;
    self->primRef = 1;
    self->primVt = DAT_142f00830;
    self->primIvt = DAT_142f00838;
    memset(&self->view, 0, sizeof(self->view));
    self->view.M[0][0] = 1.0f;
    self->view.M[1][1] = 1.0f;
    self->view.M[2][2] = 1.0f;
    self->hasView = false;
    if (pvm) {
        Mat4 tmp = pvm->m;
        self->view = tmp;
        self->hasView = true;
    }
    return self;
}
}   // namespace f4m_142398a70

// @f4 0x142398bd0
namespace f4m_142398bd0 {
// Scaleform::Render::ViewMatrix3DPrimitive  // src: PDB 1.10.155
struct ViewMatrix3DPrimitive
{
    const void* coreVftable;      // +0x00
    volatile int RefCount;        // +0x08
    const void* interfaceVftable; // +0x10
    char pad_0x18[8];             // +0x18
    float ViewMatrix[3][4];       // +0x20
    bool bHasViewMatrix;          // +0x50
};

// RefCountImplCore::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142d274a0[];
// ViewMatrix3DPrimitive::`vftable' (for RefCountBase)  // src: PDB 1.10.155
extern const unsigned char DAT_142f00830[];
// RenderQueueItem::Interface::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142f00838[];

// memset  // src: PDB 1.10.155
void FUN_142936d38(__int64, int, int);

// Scaleform::Render::ViewMatrix3DPrimitive::ViewMatrix3DPrimitive  // src: PDB 1.10.155
ViewMatrix3DPrimitive* FUN_142398bd0(ViewMatrix3DPrimitive* this_)
{
    this_->coreVftable = (const void*)DAT_142d274a0;
    this_->RefCount = 1;
    this_->coreVftable = (const void*)DAT_142f00830;
    this_->interfaceVftable = (const void*)DAT_142f00838;
    FUN_142936d38((__int64)this_->ViewMatrix, 0, 0x30);
    this_->ViewMatrix[0][0] = 1.0f;
    this_->ViewMatrix[1][1] = 1.0f;
    this_->ViewMatrix[2][2] = 1.0f;
    this_->bHasViewMatrix = false;
    return this_;
}
}   // namespace f4m_142398bd0

// @f4 0x142398cc0
namespace f4m_142398cc0 {
extern "C" void FUN_14210ec90(void* ptr);
extern "C" void FUN_14233f900(void* ptr);
extern "C" void* DAT_146577eb0;
extern "C" uint8_t DAT_143873020[];

struct Cls_142398cc0 {
    void* begin;
    uint64_t count;
};

struct Elem_142398cc0 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_142398cc0(Cls_142398cc0* self)
{
    Elem_142398cc0* cur = reinterpret_cast<Elem_142398cc0*>(
        reinterpret_cast<uint8_t*>(self->begin) + (self->count << 4) - 0x10);
    uint64_t n = self->count;
    if (n != 0) {
        void* sentinel = DAT_143873020;
        do {
            void* p = cur->unk08;
            if (p != nullptr) {
                FUN_14210ec90(p);
            }
            void* q = cur->unk00;
            if (q != sentinel) {
                FUN_14233f900(*reinterpret_cast<void**>(q));
            }
            --cur;
            --n;
        } while (n != 0);
    }
    void* mgr = DAT_146577eb0;
    void* data = self->begin;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, data);
}
}   // namespace f4m_142398cc0

// @f4 0x142398e70
namespace f4m_142398e70 {
// The object's virtual table.  src: reasoned name
extern "C" char DAT_142f00910[];

// The global manager.  src: reasoned name
extern "C" void* DAT_146577eb0;

// Initialises the base record.  src: reasoned name
extern "C" void FUN_14232ae90(void* aField);

// Destroys the base object.  src: reasoned name
extern "C" void FUN_14210eae0(void* aSelf);

// The manager's virtual table.  src: reasoned name
struct ManagerVtbl
{
    char pad000[0x60];
    void (*m_pfn60)(void* aSelf, void* aArg);  // 0x60
};

// The manager.  src: reasoned name
struct Manager
{
    ManagerVtbl* m_pVtbl;  // 0x00
};

// The object being destroyed.  src: reasoned name
struct Self
{
    void* m_pVtbl;       // 0x00
    char pad008[0x08];
    void* m_p10;         // 0x10
    char pad018[0x20];
    char m_a38[0x08];    // 0x38
};

// Unregisters the object and destroys it.
// src: reasoned name
void FUN_142398e70(Self* self)
{
    FUN_14232ae90(self->m_a38);
    void** pVtbl = &self->m_pVtbl;
    *pVtbl = DAT_142f00910;

    Manager* manager = (Manager*)DAT_146577eb0;
    manager->m_pVtbl->m_pfn60(manager, self->m_p10);

    FUN_14210eae0(self);
}
}   // namespace f4m_142398e70

// @f4 0x142398ec0
namespace f4m_142398ec0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142f00910[];
extern int64_t * DAT_146577eb0;
extern void FUN_14210eae0(uint64_t);

void FUN_142398ec0(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142f00910);
  ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1[2]));
  FUN_14210eae0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142398ec0

// @f4 0x142398f00
namespace f4m_142398f00 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x20];
    void* m38; // +0x38
    unsigned char m40; // +0x40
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eeb0a8[];
extern unsigned char DAT_142f00910[];
extern unsigned char DAT_142f00970[];
extern unsigned char DAT_142f00990[];
void FUN_14210eae0(void*);
void FUN_142398cc0(void*);

void FUN_142398f00(Object* apArg1)
{
    apArg1->m0 = DAT_142f00970;
    apArg1->m38 = DAT_142f00990;
    FUN_142398cc0(&apArg1->m40);
    apArg1->m38 = DAT_142eeb0a8;
    apArg1->m0 = DAT_142f00910;
    DAT_146577eb0->vf12((&apArg1->m10)[0]);
    FUN_14210eae0(apArg1);
}
}   // namespace f4m_142398f00

// @f4 0x142398f60
namespace f4m_142398f60 {
struct Allocator_142398f60
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_142398f60* DAT_146577eb0;
extern void* DAT_142f00910[];

void FUN_14210eae0(void* object); // base destructor

// A block owned through the global allocator.
struct Buffer_142398f60
{
    ~Buffer_142398f60() { DAT_146577eb0->Free(data); }
    void* data;
};

struct Object_142398f60
{
    void FUN_142398f60(); // destructor

    void** vtable; // 0x00
    void*  unk08;
    Buffer_142398f60 buffer; // 0x10
};

// Frees the buffer, then runs the base destructor.
void Object_142398f60::FUN_142398f60()
{
    vtable = DAT_142f00910;
    buffer.~Buffer_142398f60();
    FUN_14210eae0(this);
}
}   // namespace f4m_142398f60

// @f4 0x142398fa0
namespace f4m_142398fa0 {
extern "C" void FUN_14210ec90(void* object);
extern "C" void FUN_14232ae90(void* object);
extern "C" void FUN_14210eae0(void* object);
extern "C" uint8_t DAT_142f00910[];

// The allocator interface with the free slot at 0x60.  src: reasoned name
struct AllocatorVtable
{
    void* m_auSlots00[12];                     // 0x00..0x5f
    void (*m_vfunc60)(void* self, void* ptr);  // 0x60
};

// src: reasoned name
struct Allocator
{
    AllocatorVtable* m_pVtable;  // 0x00
};

extern "C" Allocator* DAT_146577eb0;

// src: reasoned name — tears the object down.
struct Obj
{
    void* m_pVtable;           // 0x00
    uint8_t m_auGap08[8];
    void* m_pField10;          // 0x10
    uint8_t m_auGap18[0x20];
    uint8_t m_kField38[0x50];  // 0x38
    void* m_pField88;          // 0x88
};

void FUN_142398fa0(Obj* self)
{
    char* sub = (char*)self->m_kField38;
    if (self->m_pField88)
        FUN_14210ec90(self->m_pField88);

    FUN_14232ae90(sub);

    void** slot = &self->m_pVtable;
    *slot = DAT_142f00910;

    Allocator* allocator = DAT_146577eb0;
    allocator->m_pVtable->m_vfunc60(allocator, self->m_pField10);

    FUN_14210eae0(self);
}
}   // namespace f4m_142398fa0
