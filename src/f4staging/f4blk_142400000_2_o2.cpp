// src/f4staging/f4blk_142400000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x142402000
namespace f4m_142402000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142402000()
{
}
}   // namespace f4m_142402000

// @f4 0x142402010
namespace f4m_142402010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142402010()
{
}
}   // namespace f4m_142402010

// @f4 0x142402020
namespace f4m_142402020 {
struct Arg1;
struct Object;
struct Local8;
struct Type3_28;
struct Type4_80;
struct Type5_2d0;
struct Type6_10;
struct Result0;
struct Type8_0;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Type3_28
{
	char pad00[0x80];
	Type4_80* p80;
};

struct Type4_80
{
	char pad00[0x2d0];
	Type5_2d0* p2d0;
};

struct Type5_2d0
{
	char pad00[0x10];
	Type6_10* p10;
};

struct Member10_Type6_10
{
	char data[0x8];
};

struct Type6_10
{
	char pad00[0x10];
	Member10_Type6_10 k10;
};

struct Result0
{
	Type8_0* p0;
};

struct Member18_Type8_0
{
	char data[0x8];
};

struct Type8_0
{
	char pad00[0x18];
	Member18_Type8_0 k18;
};

extern char DAT_142f10038[];
Result0* FUN_14212a020(void*, void*);
void FUN_14210ec90(unsigned __int64);
void FUN_142196aa0(void*, void*);

void FUN_142402020(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	apArg1->u0 = 0;
	Result0* r0 = FUN_14212a020(&apThis->p28->p80->p2d0->p10->k10, &kLocal8);
	unsigned __int64 v0 = kLocal8.u0;
	Type8_0* v1 = r0->p0;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	if (v1)
	{
	FUN_142196aa0(&v1->k18, DAT_142f10038);
	}
}
}   // namespace f4m_142402020

// @f4 0x142402080
namespace f4m_142402080 {
struct Object;
struct Local8;
struct Type2_28;
struct Type3_80;
struct Type4_2d0;
struct Type5_10;
struct Result0;
struct Type7_0;

struct Object
{
	char pad00[0x28];
	Type2_28* p28;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Type2_28
{
	char pad00[0x80];
	Type3_80* p80;
};

struct Type3_80
{
	char pad00[0x2d0];
	Type4_2d0* p2d0;
};

struct Type4_2d0
{
	char pad00[0x10];
	Type5_10* p10;
};

struct Member10_Type5_10
{
	char data[0x8];
};

struct Type5_10
{
	char pad00[0x10];
	Member10_Type5_10 k10;
};

struct Result0
{
	Type7_0* p0;
};

struct Member18_Type7_0
{
	char data[0x8];
};

struct Type7_0
{
	char pad00[0x18];
	Member18_Type7_0 k18;
};

extern char DAT_142f10038[];
Result0* FUN_14212a020(void*, void*);
void FUN_14210ec90(unsigned __int64);
void FUN_142196aa0(void*, void*);

void FUN_142402080(Object* apThis)
{
	Local8 kLocal8;
	Result0* r0 = FUN_14212a020(&apThis->p28->p80->p2d0->p10->k10, &kLocal8);
	unsigned __int64 v0 = kLocal8.u0;
	Type7_0* v1 = r0->p0;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	if (v1)
	{
	FUN_142196aa0(&v1->k18, DAT_142f10038);
	}
}
}   // namespace f4m_142402080

// @f4 0x1424020e0
namespace f4m_1424020e0 {
void FUN_14210ec90(void* object);   // Scaleform::RefCountVImpl::Release

namespace Scaleform {

template <class T> class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) FUN_14210ec90(pObject); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    char pad00[0x18];
    int RefCount;       // 0x18
};

class ASConstString { };
class ASString : public ASConstString
{
public:
    ASString& operator=(const ASString& src)
    {
        src.pNode->AddRef();
        pNode->Release();
        pNode = src.pNode;
        return *this;
    }
    ASStringNode* pNode;
};

class LogState;
template <class T> class LogBase
{
public:
    void LogWarning(const char* fmt, ...) const;
};
struct LogStateHeader { void* vptr; char pad08[0x10]; };
class LogState : public LogStateHeader, public LogBase<LogState>
{
};

class StateBag
{
public:
    Ptr<LogState> GetLogState() const;
};

struct LogOwner { char pad00[0x10]; StateBag bag; };
struct LogHolder { char pad00[0x10]; LogOwner* pOwner; };
struct StrHolder { char pad00[0x10]; ASStringNode* pEmpty; };
struct Root
{
    char pad00[0x10];
    StrHolder* pStrings;        // 0x10
    char pad18[0x2d0 - 0x18];
    LogHolder* pLog;            // 0x2d0
};
struct VMBase { char pad00[0x80]; Root* pRoot; };

namespace AS3 {
class Class { public: virtual void v0(); char pad08[0x20]; VMBase* pVM; };

namespace Classes { namespace fl_external {

class ExternalInterface : public Class
{
public:
    void objectIDGet(ASString& result);
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_external {

// src: PC_PDB_2019 0x1424020e0
void ExternalInterface::objectIDGet(ASString& result)
{
    ASStringNode* empty = pVM->pRoot->pStrings->pEmpty;
    empty->AddRef();
    result.pNode->Release();
    result.pNode = empty;
    LogState* pLog = pVM->pRoot->pLog->pOwner->bag.GetLogState().GetPtr();
    if (pLog)
        pLog->LogWarning("ExternalInterface::objectID is not supported.");
}

}}}}}
}   // namespace f4m_1424020e0

// @f4 0x142402180
namespace f4m_142402180 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f10450;
extern const void* const DAT_142f13e30[];
extern const void* const DAT_142f13e90[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class KeyLocation
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyLocation(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f13e30;
    }
    static Pickable<KeyLocation> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class KeyLocation;
}}

namespace Classes { namespace fl_ui {
class KeyLocation
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t LEFT;
    uint32_t NUM_PAD;
    uint32_t RIGHT;
    uint32_t STANDARD;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyLocation(ClassTraits::fl_ui::KeyLocation& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f13e90;
        LEFT = 1;
        NUM_PAD = 3;
        RIGHT = 2;
        STANDARD = 0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10450 (TypeInfo "KeyLocation", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::KeyLocation> ClassTraits::fl_ui::KeyLocation::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<KeyLocation> ctr(new (mh) KeyLocation(vm, DAT_142f10450));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::KeyLocation> itr(static_cast<InstanceTraits::fl_ui::KeyLocation*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f10450) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::KeyLocation> cl(new (mh) Classes::fl_ui::KeyLocation(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142402180

// @f4 0x142402270
namespace f4m_142402270 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142216d90(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142216df0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f12308;
extern const void* const DAT_142f13890[];
extern const void* const DAT_142f13810[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenu
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenu(VM& vm, const ClassInfo& ci)
    {
        FUN_142216d90(this, vm, ci);
        vtable = DAT_142f13890;
    }
    static Pickable<ContextMenu> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenu
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenu(VM& vm, const ClassInfo& ci)
    {
        FUN_142216df0(this, vm, ci);
        vtable = DAT_142f13810;
    }
};
}}

namespace Classes { namespace fl_ui {
class ContextMenu;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12308 (TypeInfo "ContextMenu", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenu> ClassTraits::fl_ui::ContextMenu::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenu> ctr(new (mh) ContextMenu(vm, DAT_142f12308));
    Pickable<InstanceTraits::fl_ui::ContextMenu> itr(new (mh) InstanceTraits::fl_ui::ContextMenu(vm, DAT_142f12308));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142402270

// @f4 0x142402350
namespace f4m_142402350 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f10510;
extern const void* const DAT_142f13f60[];
extern const void* const DAT_142f13fc0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class Mouse
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Mouse(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f13f60;
    }
    static Pickable<Mouse> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class Mouse;
}}

namespace Classes { namespace fl_ui {
class Mouse
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Mouse(ClassTraits::fl_ui::Mouse& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f13fc0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10510 (TypeInfo "Mouse", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::Mouse> ClassTraits::fl_ui::Mouse::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Mouse> ctr(new (mh) Mouse(vm, DAT_142f10510));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::Mouse> itr(static_cast<InstanceTraits::fl_ui::Mouse*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f10510) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::Mouse> cl(new (mh) Classes::fl_ui::Mouse(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142402350

// @f4 0x142402440
namespace f4m_142402440 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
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
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn DAT_146593520;
extern int32_t DAT_146593528;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_142402440(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    DAT_146593520(holder->unk10 + DAT_146593528, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        FUN_142081560(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_142402440

// @f4 0x1424024f0
namespace f4m_1424024f0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1424024f0
{
    virtual ~NativeBaseA_1424024f0();
};

struct NativeBaseB_1424024f0
{
    virtual ~NativeBaseB_1424024f0();
};

struct NativeTarget_1424024f0 : NativeBaseA_1424024f0, NativeBaseB_1424024f0
{
};

extern void (NativeTarget_1424024f0::*DAT_146593580)(bool& result);

struct CallState_1424024f0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1424024f0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1424024f0* target;  // 0x10
};

struct ResultValue_1424024f0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1424024f0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1424024f0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1424024f0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1424024f0* state;
    ResultSlot_1424024f0* out;
    bool result;
};

void FUN_1424024f0(void* self, CallState_1424024f0* state, CallArgs_1424024f0* args, ResultSlot_1424024f0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593580)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1424024f0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1424024f0(flag);
    }
}
}   // namespace f4m_1424024f0

// @f4 0x142402610
namespace f4m_142402610 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142402610
{
    virtual ~NativeBaseA_142402610();
};

struct NativeBaseB_142402610
{
    virtual ~NativeBaseB_142402610();
};

struct NativeTarget_142402610 : NativeBaseA_142402610, NativeBaseB_142402610
{
};

extern void (NativeTarget_142402610::*DAT_146593590)(bool& result);

struct CallState_142402610
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_142402610
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142402610* target;  // 0x10
};

struct ResultValue_142402610
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142402610(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142402610
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142402610 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142402610* state;
    ResultSlot_142402610* out;
    bool result;
};

void FUN_142402610(void* self, CallState_142402610* state, CallArgs_142402610* args, ResultSlot_142402610* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593590)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142402610* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142402610(flag);
    }
}
}   // namespace f4m_142402610

// @f4 0x142402680
namespace f4m_142402680 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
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
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn DAT_146593540;
extern int32_t DAT_146593548;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_142402680(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    DAT_146593540(holder->unk10 + DAT_146593548, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        FUN_142081560(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_142402680

// @f4 0x142402730
namespace f4m_142402730 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142402730
{
    virtual ~NativeBaseA_142402730();
};

struct NativeBaseB_142402730
{
    virtual ~NativeBaseB_142402730();
};

struct NativeTarget_142402730 : NativeBaseA_142402730, NativeBaseB_142402730
{
};

extern void (NativeTarget_142402730::*DAT_1465935a0)(bool& result);

struct CallState_142402730
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_142402730
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142402730* target;  // 0x10
};

struct ResultValue_142402730
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142402730(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142402730
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142402730 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142402730* state;
    ResultSlot_142402730* out;
    bool result;
};

void FUN_142402730(void* self, CallState_142402730* state, CallArgs_142402730* args, ResultSlot_142402730* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_1465935a0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142402730* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142402730(flag);
    }
}
}   // namespace f4m_142402730

// @f4 0x142402950
namespace f4m_142402950 {
extern void (*DAT_1465935c0)(void* target, void* slot);
extern int32_t DAT_1465935c8;

void FUN_142081480(void* target, void* slot);
void FUN_1421aca00(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            FUN_1421aca00(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void FUN_142402950(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_1465935c0(anchor + DAT_1465935c8, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_142402950

// @f4 0x1424029c0
namespace f4m_1424029c0 {
extern int DAT_146593578;
extern void (*DAT_146593570)(void*, void*);

void FUN_1424029c0(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146593570(*reinterpret_cast<char**>(apC + 0x10) + DAT_146593578, apD);
}
}   // namespace f4m_1424029c0

// @f4 0x1424029e0
namespace f4m_1424029e0 {
extern int DAT_1465935d8;
extern void (*DAT_1465935d0)(void*, void*);

void FUN_1424029e0(void* apA, void* apB, char* apC, void* apD)
{
	DAT_1465935d0(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465935d8, apD);
}
}   // namespace f4m_1424029e0

// @f4 0x142402a00
namespace f4m_142402a00 {
extern int DAT_1465935e8;
extern void (*DAT_1465935e0)(void*, void*);

void FUN_142402a00(void* apA, void* apB, char* apC, void* apD)
{
	DAT_1465935e0(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465935e8, apD);
}
}   // namespace f4m_142402a00

// @f4 0x142402a20
namespace f4m_142402a20 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f10630;
extern const void* const DAT_142f140e0[];
extern const void* const DAT_142f14140[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class MouseCursor
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursor(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f140e0;
    }
    static Pickable<MouseCursor> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class MouseCursor;
}}

namespace Classes { namespace fl_ui {
class MouseCursor
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* ARROW;
    const char* AUTO;
    const char* BUTTON;
    const char* HAND;
    const char* IBEAM;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursor(ClassTraits::fl_ui::MouseCursor& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f14140;
        ARROW = "arrow";
        AUTO = "auto";
        BUTTON = "button";
        HAND = "hand";
        IBEAM = "ibeam";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10630 (TypeInfo "MouseCursor", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::MouseCursor> ClassTraits::fl_ui::MouseCursor::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MouseCursor> ctr(new (mh) MouseCursor(vm, DAT_142f10630));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::MouseCursor> itr(static_cast<InstanceTraits::fl_ui::MouseCursor*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f10630) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::MouseCursor> cl(new (mh) Classes::fl_ui::MouseCursor(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142402a20

// @f4 0x142402b40
namespace f4m_142402b40 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_142403b40(void* cls, void* classTraits);
extern const ClassInfo DAT_142f10708;
extern const void* const DAT_142f13ae0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class Keyboard
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Keyboard(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f13ae0;
    }
    static Pickable<Keyboard> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class Keyboard;
}}

namespace Classes { namespace fl_ui {
class Keyboard;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10708 (TypeInfo "Keyboard", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::Keyboard> ClassTraits::fl_ui::Keyboard::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Keyboard> ctr(new (mh) Keyboard(vm, DAT_142f10708));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::Keyboard> itr(static_cast<InstanceTraits::fl_ui::Keyboard*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f10708) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x668, 0);
    if (cl)
        FUN_142403b40(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142402b40

// @f4 0x142402c20
namespace f4m_142402c20 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f11ee0;
extern const void* const DAT_142f14210[];
extern const void* const DAT_142f14270[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class Multitouch
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Multitouch(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f14210;
    }
    static Pickable<Multitouch> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class Multitouch;
}}

namespace Classes { namespace fl_ui {
class Multitouch
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Multitouch(ClassTraits::fl_ui::Multitouch& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f14270;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f11ee0 (TypeInfo "Multitouch", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::Multitouch> ClassTraits::fl_ui::Multitouch::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Multitouch> ctr(new (mh) Multitouch(vm, DAT_142f11ee0));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::Multitouch> itr(static_cast<InstanceTraits::fl_ui::Multitouch*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f11ee0) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::Multitouch> cl(new (mh) Classes::fl_ui::Multitouch(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142402c20

// @f4 0x142402d10
namespace f4m_142402d10 {
extern void (*DAT_1465935f0)(void* target, void* slot);
extern int32_t DAT_1465935f8;

void FUN_142081480(void* target, void* slot);
void FUN_1421aca00(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            FUN_1421aca00(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void FUN_142402d10(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_1465935f0(anchor + DAT_1465935f8, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_142402d10

// @f4 0x142402e80
namespace f4m_142402e80 {
extern int DAT_146593618;
extern void (*DAT_146593610)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void FUN_142402e80(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146593610(static_cast<long long>(DAT_146593618) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_142402e80

// @f4 0x142402ef0
namespace f4m_142402ef0 {
struct ScriptObject
{
    const void* dispatch;
    uintptr_t collector;
    ScriptObject* next;
    ScriptObject* previous;
    volatile uint32_t referenceState;
};

void FUN_1420c6790(ScriptObject* object);

struct ScriptReference
{
    ScriptObject* object;

    void Release()
    {
        ScriptObject* target = object;
        if (target && !(reinterpret_cast<uintptr_t>(target) & 1))
        {
            const uint32_t state = target->referenceState;
            if (state & 0x3fffff)
            {
                target->referenceState = state - 1;
                FUN_1420c6790(target);
            }
        }
    }

    ScriptReference Copy() const
    {
        ScriptReference copy = { object };
        if (copy.object)
        {
            ++copy.object->referenceState;
            copy.object->referenceState &= 0x8fbfffff;
        }
        return copy;
    }
};

struct LoadState
{
    std::aligned_storage<0xa8, 8>::type state;
    bool cancelled;
};

struct ResultReceiver;

struct ScriptSource
{
    const void* dispatch;
    uint64_t flags;
    char* object;
};

struct ScriptCallbackState
{
    LoadState* load;
    ResultReceiver* receiver;
    ScriptReference result;
};

extern void (*DAT_146593620)(void* receiver, ScriptReference* result);
extern int32_t DAT_146593628;

void FUN_142081560(ResultReceiver* receiver, ScriptObject* object);

void FUN_142402ef0(void* unusedContext, LoadState* load, const ScriptSource* source, ResultReceiver* receiver)
{
    ScriptCallbackState callback = { load, receiver, { 0 } };
    DAT_146593620(source->object + DAT_146593628, &callback.result);
    if (!callback.load->cancelled)
    {
        ResultReceiver* destination = callback.receiver;
        ScriptReference result = callback.result.Copy();
        FUN_142081560(destination, result.object);
        result.Release();
    }
    callback.result.Release();
}
}   // namespace f4m_142402ef0

// @f4 0x142402fa0
namespace f4m_142402fa0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142402fa0
{
    virtual ~NativeBaseA_142402fa0();
};

struct NativeBaseB_142402fa0
{
    virtual ~NativeBaseB_142402fa0();
};

struct NativeTarget_142402fa0 : NativeBaseA_142402fa0, NativeBaseB_142402fa0
{
};

extern void (NativeTarget_142402fa0::*DAT_146593630)(bool& result);

struct CallState_142402fa0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_142402fa0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142402fa0* target;  // 0x10
};

struct ResultValue_142402fa0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142402fa0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142402fa0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142402fa0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142402fa0* state;
    ResultSlot_142402fa0* out;
    bool result;
};

void FUN_142402fa0(void* self, CallState_142402fa0* state, CallArgs_142402fa0* args, ResultSlot_142402fa0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593630)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142402fa0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142402fa0(flag);
    }
}
}   // namespace f4m_142402fa0
