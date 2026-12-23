// src/f4staging/f4blk_142050000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14205e4f0
namespace f4m_14205e4f0 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x168];
	unsigned __int64 u170;
	unsigned __int64 u178;
};

extern char DAT_142eb1ff0[];
void FUN_14205fd60();
void FUN_1421281b0(unsigned __int64);
void FUN_14210ebf0(unsigned __int64);

Object* FUN_14205e4f0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_14205fd60();
	apThis->p0 = DAT_142eb1ff0;
	if (auiArg1)
	{
	FUN_1421281b0(auiArg1);
	}
	apThis->u170 = auiArg1;
	if (auiArg2)
	{
	FUN_14210ebf0(auiArg2);
	}
	apThis->u178 = auiArg2;
	return apThis;
}
}   // namespace f4m_14205e4f0

// @f4 0x14205e5b0
namespace f4m_14205e5b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    void* m20;
    int m28;
    unsigned char m2c;
    uint8_t pad2d[0x3];
    int m30;
    uint8_t pad34[0x4];
    unsigned int m38;
    uint8_t pad3c[0x4];
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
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

extern Object3* DAT_146577eb0;
void FUN_1420c6790(Object2*);
void FUN_1420c6890(void*);
void FUN_14210ec90(void*);
void FUN_14210ecb0(void*);

void* FUN_14205e5b0(Object* apArg1)
{
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m2c)[0] = 0;
    apArg1->m30 = 0xff00;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m60 = 0;
    (&apArg1->m0)[0] = 0;
    apArg1->m8 = 0;
    if (apArg1->m10 != 0)
    {
        FUN_14210ecb0(apArg1->m10);
    }
    (&apArg1->m10)[0] = 0;
    if (apArg1->m18 != 0)
    {
        if ((((unsigned __int64)apArg1->m18) & 1) != 0)
        {
            apArg1->m18 = (void*)((uint8_t*)apArg1->m18 - 1);
        }
        else
        {
            Object2* sub = (Object2*)apArg1->m18;
            if ((sub->m20 & 0x3fffff) != 0)
            {
                void* value4 = apArg1->m18;
                sub->m20 = sub->m20 - 1;
                FUN_1420c6790((Object2*)value4);
            }
        }
        (&apArg1->m18)[0] = 0;
    }
    (&apArg1->m58)[0] = 0;
    uint32_t value = apArg1->m38;
    if ((int)(value & 0x1f) > 9)
    {
        if (((uint8_t)(value >> 9) & 1) != 0)
        {
            void* value7 = apArg1->m40;
            if (--(*(int*)apArg1->m40) == 0)
            {
                DAT_146577eb0->vf12(value7);
            }
            (&apArg1->m38)[0] &= -0x220;
            (&apArg1->m40)[0] = 0;
            (&apArg1->m48)[0] = 0;
            (&apArg1->m50)[0] = 0;
        }
        else
        {
            FUN_1420c6890(&apArg1->m38);
        }
    }
    (&apArg1->m38)[0] &= -0x20;
    if (apArg1->m60 != 0)
    {
        FUN_14210ec90(apArg1->m60);
    }
    (&apArg1->m60)[0] = 0;
    return apArg1;
}
}   // namespace f4m_14205e5b0

// @f4 0x14205e7a0
namespace f4m_14205e7a0 {
extern uint8_t DAT_142eb0d80[];
void FUN_14226e920(uint64_t, uint64_t);

uint64_t * FUN_14205e7a0(uint64_t *arg1,uint64_t arg2,uint8_t arg3)
{
  *(uint32_t *)(arg1 + 1) = 1;
  *arg1 = (uint64_t)DAT_142eb0d80;
  arg1[2] = 0;
  arg1[3] = 0;
  *(uint32_t *)(arg1 + 4) = 100;
  *(uint32_t *)((int64_t)arg1 + 0x24) = 100;
  *(uint32_t *)(arg1 + 5) = 1;
  arg1[6] = arg2;
  FUN_14226e920((uint64_t)(arg1 + 7), (uint64_t)(arg2));
  *(uint8_t *)(arg1 + 0x11) = arg3;
  return arg1;
}
}   // namespace f4m_14205e7a0

// @f4 0x14205e810
namespace f4m_14205e810 {
// src: PC_PDB_2019 0x14205e810
// Scaleform::AmpMovieObjectDesc::AmpMovieObjectDesc()

extern "C" {
extern char DAT_142d274a0[];
extern char DAT_142eaf370[];
void FUN_1421236f0(void*);
}

namespace Scaleform {
typedef void* volatile VolatilePtr;
inline void storeVt1(void* vt, uintptr_t p) { *(VolatilePtr*)(p - 0x10) = vt; }
class AmpMovieObjectDesc {
public:
    AmpMovieObjectDesc();
    void** vftable;
    uint32_t refCount;
    char pad0c[4];
    char description[8];
    struct ChildrenType { void* data; size_t count; size_t capacity; } children;
};
}
Scaleform::AmpMovieObjectDesc::AmpMovieObjectDesc() {
    Scaleform::storeVt1((void*)DAT_142d274a0, (uintptr_t)this + 0x10);
    uintptr_t p = (uintptr_t)this + 0x10;
    *(uint32_t*)(p - 8) = 1;
    *(Scaleform::VolatilePtr*)(p - 0x10) = (void*)DAT_142eaf370;
    FUN_1421236f0((void*)p);
    children.data = 0; children.count = 0; children.capacity = 0;
}
}   // namespace f4m_14205e810

// @f4 0x14205e860
namespace f4m_14205e860 {
extern "C" void FUN_14205ef80(void* self, void* param_rdx, void* param_r8);
extern "C" void FUN_1420d17d0(void* self, void* param_rdx);

extern "C" void* DAT_142eaef00;
extern "C" void* DAT_142eaf7b0;
extern "C" void* DAT_142eaf830;

struct FUN_14205e860_Sub {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

struct FUN_14205e860_Obj {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

struct FUN_14205e860_Arg {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
};

extern "C" void* FUN_14205e860(FUN_14205e860_Obj* self, FUN_14205e860_Arg* arg)
{
    FUN_14205ef80(self, arg, &DAT_142eaef00);
    self->unk00 = (uint64_t)&DAT_142eaf7b0;
    FUN_14205e860_Sub* sub = *(FUN_14205e860_Sub**)((uint8_t*)arg->unk1d8 + 0xc8);
    if (sub->unk88 == 0) {
        void** vtable = *(void***)sub;
        typedef void (*FUN_VTBL)(void*);
        ((FUN_VTBL)vtable[0x50 / 8])(sub);
    }
    FUN_1420d17d0((uint8_t*)self + 0x88, (void*)sub->unk88);
    self->unk00 = (uint64_t)&DAT_142eaf830;
    return self;
}
}   // namespace f4m_14205e860

// @f4 0x14205e900
namespace f4m_14205e900 {
// Reference-holding pointer member.
template <class T>
struct Ptr
{
    T* object;

    T* operator->() const { return object; }
};

// Resource id: passed by value through a copy (user-declared copy constructor).
struct ResourceId
{
    uint32_t id;

    ResourceId(const ResourceId& other) : id(other.id) {}
    bool IsValid() const { return id != 0x40000; }
};

// Reference-counted resource (slot 2 returns the type code).
struct Resource
{
    virtual ~Resource();
    virtual void* GetKey();
    virtual uint32_t GetResourceTypeCode() const;
};

void FUN_1421281b0(void* object);
void FUN_142128e20(void* object);

// Resource reference held either as a pointer (type 0) or as a binding index.
struct ResourceHandle
{
    uint32_t type;
    Resource* resource;

    ResourceHandle() : type(0), resource(0) {}
    Resource* FUN_1420ab940(void* binding) const;
    void Release()
    {
        if (type == 0 && resource)
            FUN_142128e20(resource);
    }
};

struct ResourceLib
{
    bool FUN_1421fb4e0(ResourceHandle* handle, ResourceId id);
};

struct LoaderState
{
    uint8_t unk00[0x40];
    Ptr<ResourceLib> library;

    bool GetResourceHandle(ResourceHandle* handle, ResourceId id) const { return library->FUN_1421fb4e0(handle, id); }
};

struct BindData
{
    uint8_t unk00[0x18];
    LoaderState* state;
    uint8_t unk20[0x10];
    uint8_t binding[8];

    LoaderState* GetDataDef() const { return state; }
};

struct MovieDefImpl
{
    uint8_t unk00[0x38];
    BindData* bindData;

    LoaderState* GetDataDef() const { return bindData->GetDataDef(); }
};

struct CreateInfo
{
    void* unk00;
    MovieDefImpl* bindDefImpl;
    Resource* defaultResource;
};

extern const void* DAT_142eb08b0[];
extern const void* DAT_142eb0b58[];
extern const void* DAT_142eb0b70[];

struct Base90
{
    const void* const* vtable;

    void FUN_14205eac0(void* owner);
};

struct ResourceObject
{
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* vtable18;
    uint8_t unk20[0x70];
    Base90 base90;
    uint8_t unk98[0x30];
    MovieDefImpl* defImpl;
    Resource* resource;

    ResourceObject* FUN_14205e900(void* movie, CreateInfo* info, void* parent, ResourceId id);
};

void FUN_1421e3ba0(ResourceObject* self, void* movie, void* parent, ResourceId id);

// Builds the object on its two bases, keeps a reference to the binding movie definition and
// takes the image resource named by id (or the creation default) when it is an image.
ResourceObject* ResourceObject::FUN_14205e900(void* movie, CreateInfo* info, void* parent, ResourceId id)
{
    FUN_1421e3ba0(this, movie, parent, id);
    base90.FUN_14205eac0(this);
    vtable = DAT_142eb08b0;
    vtable18 = DAT_142eb0b58;
    base90.vtable = DAT_142eb0b70;

    MovieDefImpl** slot = &defImpl;
    MovieDefImpl* impl = info->bindDefImpl;
    if (impl)
        FUN_1421281b0(impl);
    *slot = impl;
    resource = 0;

    Resource* found = info->defaultResource;
    if (id.IsValid())
    {
        ResourceHandle handle;
        if (defImpl->GetDataDef()->GetResourceHandle(&handle, id))
            found = handle.FUN_1420ab940(defImpl->bindData->binding);
        handle.Release();
    }
    if (found && (found->GetResourceTypeCode() & 0xff00) == 0x100)
    {
        FUN_1421281b0(found);
        if (resource)
            FUN_142128e20(resource);
        resource = found;
    }
    return this;
}
}   // namespace f4m_14205e900

// @f4 0x14205ea50
namespace f4m_14205ea50 {
extern unsigned char DAT_142eb2390[];
extern unsigned char DAT_142eb2460[];
extern unsigned char DAT_142eb2510[];

void FUN_14205eac0();

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x30];
    void* unknown038;
    uint8_t unknown040[2];
    uint8_t unknown042[6];
    void* unknown048;
};

struct Target
{
    uint8_t unknown000[0xb8];
    uint32_t unknown0b8;
    int16_t unknown0bc;
};

Object* FUN_14205ea50(Object* object, Target* target)
{
    FUN_14205eac0();
    object->unknown040[0] = 0;
    object->unknown040[1] = 0;
    target->unknown0bc = -1;
    object->unknown000 = DAT_142eb2390;
    object->unknown038 = DAT_142eb2460;
    object->unknown048 = DAT_142eb2510;
    target->unknown0b8 |= 0x60;
    return object;
}
}   // namespace f4m_14205ea50

// @f4 0x14205eac0
namespace f4m_14205eac0 {
// Scaleform::GFx::AS3::AvmDisplayObj::AvmDisplayObj: the constructor. 184 bytes, equal to the game's code.
// VM::GetFrameAppDomain() is inlined: the call stack's size is tested in memory, then read again for the last frame.

// AvmDisplayObj vftable (two slots: the vector and scalar deleting destructors).
extern const void* const DAT_142eb0450[];
extern bool DAT_143866608;

namespace Scaleform
{
typedef unsigned __int64 UPInt;

namespace GFx
{
class AvmDisplayObjBase;
class MovieImpl;

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase() {}
    virtual void SetMovie(MovieImpl* pmovie) {}
    virtual void AdvanceFrame(bool doAdvance) {}
    virtual void ChangeMouseCursorType(unsigned cursorIndex, unsigned cursorAnchor) {}
    virtual bool CheckAvm() const { return true; }
};

class DisplayObjectBase
{
public:
    ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
    void BindAvmObj(AvmDisplayObjBase* p);

    void* unk00[4];
    ASMovieRootBase* pASRoot;
};

class DisplayObject : public DisplayObjectBase
{
};

class AvmDisplayObjBase
{
public:
    AvmDisplayObjBase(const void* const* vtable) : vfptr(vtable) {}

    const void* const* vfptr;
};

namespace AS3
{
class VMAppDomain;
class VM;
class MovieRoot;
}

class ASMovieRootBase;

namespace AS3
{
class VMFile
{
public:
    void* unk00[6];
    VMAppDomain* AppDomain;
};

struct CallFrame
{
    void* unk00[5];
    VMFile* pFile;
    char unk30[0x58];
};

template <class T>
class ArrayPagedCC
{
public:
    UPInt GetSize() const { return Size; }
    // Q14: the size read of Back() is a compiler barrier in the game (the size is re-read after the flag test)
    UPInt GetSizeV() const volatile { return Size; }
    T& Back() const
    {
        UPInt i = GetSizeV() - 1;
        return Pages[i >> 6][i & 63];
    }

    UPInt Size;
    void* unk08[2];
    T** Pages;
};

class VM
{
public:
    VMAppDomain& GetFrameAppDomain() const
    {
        if (CallStack.Size != 0 && DAT_143866608)
            return *CallStack.Back().pFile->AppDomain;
        return *CurrentDomain;
    }

    char unk00[0xf0];
    ArrayPagedCC<CallFrame> CallStack;
    char unk110[0x90];
    VMAppDomain* CurrentDomain;
};

class MovieRoot : public ASMovieRootBase
{
public:
    VM* GetAVM() const { return pAVM; }

    void* unk08[8];
    VM* pAVM;
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

class AvmDisplayObj : public AvmDisplayObjBase
{
public:
    AvmDisplayObj(DisplayObject* pdispObj);

    MovieRoot* GetAS3Root() const { return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot()); }

    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};

// src: PC_PDB_2019 0x14205eac0
AvmDisplayObj::AvmDisplayObj(DisplayObject* pdispObj)
    : AvmDisplayObjBase(DAT_142eb0450), pDispObj(pdispObj), pClassName(0)
{
    pdispObj->GetASMovieRoot()->CheckAvm();
    // Q14: shaped for the bytes: the reference to the member, given the member's own value, leaves no instruction,
    // but makes the movie root take rcx and the VM rax, as the game's code does.
    VMAppDomain*& pAppDomain = AppDomain;
    pAppDomain = AppDomain;
    AppDomain = &static_cast<MovieRoot*>(pDispObj->GetASMovieRoot())->GetAVM()->GetFrameAppDomain();
    Flags = 0;
    pdispObj->BindAvmObj(this);
    pAS3RawPtr = 0;
}
}
}
}
}   // namespace f4m_14205eac0

// @f4 0x14205eb90
namespace f4m_14205eb90 {
extern const void* DAT_142eb0fc0[];
extern const void* DAT_142eb10b0[];
extern const void* DAT_142eb1160[];

struct DisplayState
{
    void SetDepth(int16_t depth)
    {
        const size_t depthOffset = 0xbc;
        *reinterpret_cast<int16_t*>(reinterpret_cast<char*>(this) + depthOffset) = depth;
    }
};

struct DisplayAdapter
{
    const void* displayDispatch;
    void* resource;
    void* parent;
    DisplayState* state;
    void* eventContext;
    void* movieContext;
    bool eventPending;
    const void* eventDispatch;
    bool hasFocus;
    bool handlesInput;
    const void* interactionDispatch;
};

void FUN_14205eac0(DisplayAdapter* adapter, DisplayState* state);

DisplayAdapter* FUN_14205eb90(DisplayAdapter* adapter, DisplayState* state)
{
    FUN_14205eac0(adapter, state);
    adapter->hasFocus = false;
    adapter->handlesInput = false;
    state->SetDepth(-1);
    adapter->displayDispatch = DAT_142eb0fc0;
    adapter->eventDispatch = DAT_142eb10b0;
    adapter->interactionDispatch = DAT_142eb1160;
    return adapter;
}
}   // namespace f4m_14205eb90

// @f4 0x14205ec00
namespace f4m_14205ec00 {
struct AvmInteractiveObj;
struct Object2;

struct AvmInteractiveObj
{
    void* m0; // +0x0
    char pad8[0x30];
    void* m38; // +0x38
    uint8_t m40;
    uint8_t m40_hi; // +0x40
};

struct Object2
{
    uint8_t pad0[0xbc];
    short mbc; // +0xbc
};

extern unsigned char DAT_142eb0e20[];
extern unsigned char DAT_142eb0ef0[];
void FUN_14205eac0(void*, void*);

void* FUN_14205ec00(AvmInteractiveObj* apThis, Object2* pdispObj)
{
    FUN_14205eac0(apThis, pdispObj);
    apThis->m40 = 0x0; apThis->m40_hi = 0x0;
    apThis->m0 = DAT_142eb0e20;
    apThis->m38 = DAT_142eb0ef0;
    pdispObj->mbc = -1;
    return apThis;
}
}   // namespace f4m_14205ec00

// @f4 0x14205ec60
namespace f4m_14205ec60 {
// AS3::AvmDisplayObjContainer vftables (AvmInteractiveObjBase part, AvmDisplayObjContainerBase part)
extern const void* const DAT_142eb10b0[];
extern const void* const DAT_142eb1160[];
// AS3::AvmLoader vftables (DisplayObjContainer parts, AvmDisplayObjContainer parts)
extern const void* const DAT_142eb2640[];
extern const void* const DAT_142eb2a20[];
extern const void* const DAT_142eb2a30[];
extern const void* const DAT_142eb2b20[];
extern const void* const DAT_142eb2bd0[];

namespace Scaleform
{
    namespace GFx
    {
        class ASMovieRootBase;
        class MovieDefImpl;

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        // stand-ins without virtuals: the game's vftables here have no symbol-map names,
        // so the ctors store them by hand.
        class DisplayObject
        {
        public:
            const void* const* vfptr;
            void* unk08[2];
            const void* const* vfptr18;
            void* unk20[14];
        };

        class InteractiveObject : public DisplayObject
        {
        public:
            void* unk90[5];
            unsigned long Flags;
            short TabIndex;
            unsigned short FocusGroupMask;
            unsigned char RollOverCnt;
            void* pDisplayCallback;
            void* DisplayCallbackUserPtr;
        };

        class DisplayObjContainer : public InteractiveObject
        {
        public:
            DisplayObjContainer(MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);

            void* mDisplayList[6];
            void* pRootNode;
        };

        class AvmDisplayObjBase
        {
        public:
            const void* const* vfptr;
        };

        class AvmInteractiveObjBase
        {
        public:
            const void* const* vfptr;
        };

        class AvmDisplayObjContainerBase
        {
        public:
            const void* const* vfptr;
        };

        namespace AS3
        {
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                AvmDisplayObj(DisplayObject* pdispObj);

                void* pAS3CollectiblePtr;
                void* pAS3RawPtr;
                DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                AvmInteractiveObj(InteractiveObject* pobj) : AvmDisplayObj(pobj), MouseOverCnt(0), Flags(0)
                {
                    pobj->TabIndex = -1;
                }

                unsigned char MouseOverCnt;
                unsigned char Flags;
            };

            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                AvmDisplayObjContainer(DisplayObjContainer* pobj) : AvmInteractiveObj(pobj)
                {
                    static_cast<AvmInteractiveObjBase*>(this)->vfptr = DAT_142eb10b0;
                    static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = DAT_142eb1160;
                }
            };

            class AvmLoader : public DisplayObjContainer, public AvmDisplayObjContainer
            {
            public:
                AvmLoader(ASMovieRootBase* pasRoot, MovieDefImpl* pdefImpl, InteractiveObject* pparent, ResourceId id);
            };

            // src: PC_PDB_2019 0x14205ec60
            AvmLoader::AvmLoader(ASMovieRootBase* pasRoot, MovieDefImpl* pdefImpl, InteractiveObject* pparent, ResourceId id)
                : DisplayObjContainer(pdefImpl, pasRoot, pparent, id), AvmDisplayObjContainer(this)
            {
                DisplayObjContainer::vfptr = DAT_142eb2640;
                vfptr18 = DAT_142eb2a20;
                static_cast<AvmDisplayObjBase*>(this)->vfptr = DAT_142eb2a30;
                static_cast<AvmInteractiveObjBase*>(this)->vfptr = DAT_142eb2b20;
                static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = DAT_142eb2bd0;
            }
        }
    }
}
}   // namespace f4m_14205ec60

// @f4 0x14205ed20
namespace f4m_14205ed20 {
// AS3::AvmDisplayObjContainer vftables (AvmInteractiveObjBase part, AvmDisplayObjContainerBase part)
extern const void* const DAT_142eb10b0[];
extern const void* const DAT_142eb1160[];
// AS3::AvmSprite vftables (AvmDisplayObj, AvmInteractiveObjBase, AvmDisplayObjContainerBase, AvmSpriteBase parts)
extern const void* const DAT_142eb1240[];
extern const void* const DAT_142eb1330[];
extern const void* const DAT_142eb13e0[];
extern const void* const DAT_142eb14a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc();
        virtual void* AllocAligned();
        virtual void* Realloc();
        virtual void Free();
        virtual void* AllocAutoHeapPtr();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    template <int Stat>
    class FixedBitSetLH
    {
    public:
        FixedBitSetLH(unsigned numBits) : NumBits(numBits)
        {
            unsigned bytes = (numBits + 7) / 8;
            pData = (unsigned char*)DAT_146577eb0->AllocAutoHeap(this, bytes, AllocInfo(Stat));
            memset(pData, 0, bytes);
        }

        unsigned char* pData;
        unsigned NumBits;
    };

    namespace GFx
    {
        class ASMovieRootBase;
        class MovieDefImpl;

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class DisplayObject
        {
        public:
            const void* const* vfptr;
            void* DisplayBaseData[2];
            const void* const* SecondaryVfptr;
            void* DisplayObjectData[14];
        };

        class InteractiveObject : public DisplayObject
        {
        public:
            void* InteractiveBaseData[5];
            unsigned long Flags;
            short TabIndex;
            unsigned short FocusGroupMask;
            unsigned char RollOverCnt;
            void* pDisplayCallback;
            void* DisplayCallbackUserPtr;
        };

        class DisplayObjContainer : public InteractiveObject
        {
        public:
            void* mDisplayList[6];
            void* pRootNode;
        };

        class TimelineDef
        {
        public:
            virtual ~TimelineDef();
            virtual void GetResourceTypeCode();
            virtual void GetResourceReport();
            virtual void GetVersion();
            virtual void GetFrameRate();
            virtual void GetFrameRect();
            virtual void GetSWFFlags();
            virtual void GetTagCount();
            virtual void GetLoadingFrame();
            virtual void GetResourceId();
            virtual unsigned GetFrameCount() const;
        };

        class Sprite : public DisplayObjContainer
        {
        public:
            TimelineDef* pDef;
            unsigned PlayStatePriv;
            unsigned CurrentFrame;
            void* pDrawingAPI;
            void* pHitAreaHandle;
            Sprite* pHitAreaHolder;
            unsigned char Flags;

            void SetLoaded(bool v)
            {
                Flags = v ? (Flags | 0x20) : (Flags & ~0x20);
            }
        };

        class AvmSpriteBase
        {
        public:
            const void* const* vfptr;
        };

        class AvmDisplayObjBase
        {
        public:
            const void* const* vfptr;
        };

        class AvmInteractiveObjBase
        {
        public:
            const void* const* vfptr;
        };

        class AvmDisplayObjContainerBase
        {
        public:
            const void* const* vfptr;
        };

        namespace AS3
        {
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                AvmDisplayObj(DisplayObject* pdispObj);

                void* pAS3CollectiblePtr;
                void* pAS3RawPtr;
                DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                AvmInteractiveObj(InteractiveObject* pobj) : AvmDisplayObj(pobj), MouseOverCnt(0), Flags(0)
                {
                    pobj->TabIndex = -1;
                }

                unsigned char MouseOverCnt;
                unsigned char Flags;
            };

            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                AvmDisplayObjContainer(DisplayObjContainer* pobj) : AvmInteractiveObj(pobj)
                {
                    static_cast<AvmInteractiveObjBase*>(this)->vfptr = DAT_142eb10b0;
                    static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = DAT_142eb1160;
                }
            };

            // The game's AvmSprite vftables have no symbol-map names, so the ctor stores them by hand.
            class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
            {
            public:
                AvmSprite(Sprite* psprite);

                Sprite* GetSprite() const { return static_cast<Sprite*>(pDispObj); }

                FixedBitSetLH<323> InitActionsExecuted;
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x14205ed20
            AvmSprite::AvmSprite(Sprite* psprite)
                : AvmDisplayObjContainer(psprite),
                  InitActionsExecuted((static_cast<AvmDisplayObjBase*>(this)->vfptr = DAT_142eb1240,
                                       static_cast<AvmInteractiveObjBase*>(this)->vfptr = DAT_142eb1330,
                                       static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = DAT_142eb13e0,
                                       static_cast<AvmSpriteBase*>(this)->vfptr = DAT_142eb14a0,
                                       GetSprite()->pDef->GetFrameCount())),
                  Flags(0)
            {
                GetSprite()->SetLoaded(false);
            }
        }
    }
}
}   // namespace f4m_14205ed20

// @f4 0x14205ee00
namespace f4m_14205ee00 {
struct ObjectA_14205ee00
{
    void* vtable;                    
    uint8_t unk08[0x38 - 0x08];      
    void* unk38;                     
    uint8_t unk40;
    uint8_t unk40_hi;                  
    uint8_t unk42[0x48 - 0x42];      
    void* unk48;                     
};

struct ObjectB_14205ee00
{
    uint8_t unk00[0xbc];             
    int16_t unkbc;                   
};

extern uint8_t DAT_142eb1d60;
extern uint8_t DAT_142eb1e50;
extern uint8_t DAT_142eb1f00;

void FUN_14205eac0(ObjectA_14205ee00* object, ObjectB_14205ee00* other);

ObjectA_14205ee00* FUN_14205ee00(ObjectA_14205ee00* object, ObjectB_14205ee00* other)
{
    FUN_14205eac0(object, other);
    object->unk40 = 0x0; object->unk40_hi = 0x0;
    other->unkbc = -1;
    object->vtable = &DAT_142eb1d60;
    object->unk38 = &DAT_142eb1e50;
    object->unk48 = &DAT_142eb1f00;
    return object;
}
}   // namespace f4m_14205ee00

// @f4 0x14205ee60
namespace f4m_14205ee60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142eb31e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14205ee60();
};
// Base class constructor.
void FUN_14205eac0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14205ee60()
{
    FUN_14205eac0(this);
    vftable = DAT_142eb31e0;
    return this;
}
}   // namespace f4m_14205ee60

// @f4 0x14205ee90
namespace f4m_14205ee90 {
// Vtables of the three bases (no RTTI for these classes).
extern void* const DAT_142eb32b0[];
extern void* const DAT_142eb3380[];
extern void* const DAT_142eb3430[];

struct NodeOwner {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    uint32_t unk0B8;
    int16_t index;          // 0xBC
    uint16_t unk0BE;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    uint32_t unk0F8;
    uint32_t flags;         // 0xFC
};

struct OwnedNode;
OwnedNode* FUN_14205eac0(OwnedNode* self, NodeOwner* owner);
void FUN_142299230(NodeOwner* owner, void* first, void* second);

struct OwnedNode {
    void* const* vtable0;   // 0x00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* const* vtable38;  // 0x38
    uint8_t active;         // 0x40
    uint8_t pending;        // 0x41
    uint16_t unk42;
    uint32_t unk44;
    void* const* vtable48;  // 0x48

    OwnedNode* FUN_14205ee90(NodeOwner* owner);
};

// Constructs the node on top of its base, detaches the owner's index and flags the owner for an update.
OwnedNode* OwnedNode::FUN_14205ee90(NodeOwner* owner)
{
    FUN_14205eac0(this, owner);
    active = 0;
    pending = 0;
    owner->index = -1;
    vtable0 = DAT_142eb32b0;
    vtable38 = DAT_142eb3380;
    vtable48 = DAT_142eb3430;
    owner->flags |= 2;
    FUN_142299230(owner, 0, 0);
    return this;
}
}   // namespace f4m_14205ee90
