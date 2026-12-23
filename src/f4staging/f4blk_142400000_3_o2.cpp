// src/f4staging/f4blk_142400000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142403010
namespace f4m_142403010 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142403010
{
    virtual ~NativeBaseA_142403010();
};

struct NativeBaseB_142403010
{
    virtual ~NativeBaseB_142403010();
};

struct NativeTarget_142403010 : NativeBaseA_142403010, NativeBaseB_142403010
{
};

extern void (NativeTarget_142403010::*DAT_146593640)(bool& result);

struct CallState_142403010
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

struct CallArgs_142403010
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142403010* target;  // 0x10
};

struct ResultValue_142403010
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142403010(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142403010
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142403010 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142403010* state;
    ResultSlot_142403010* out;
    bool result;
};

void FUN_142403010(void* self, CallState_142403010* state, CallArgs_142403010* args, ResultSlot_142403010* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593640)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142403010* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142403010(flag);
    }
}
}   // namespace f4m_142403010

// @f4 0x142403080
namespace f4m_142403080 {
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
extern const ClassInfo DAT_142f12258;
extern const void* const DAT_142f14360[];
extern const void* const DAT_142f143c0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class MultitouchInputMode
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MultitouchInputMode(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f14360;
    }
    static Pickable<MultitouchInputMode> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class MultitouchInputMode;
}}

namespace Classes { namespace fl_ui {
class MultitouchInputMode
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* GESTURE;
    const char* NONE;
    const char* TOUCH_POINT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MultitouchInputMode(ClassTraits::fl_ui::MultitouchInputMode& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f143c0;
        GESTURE = "gesture";
        NONE = "none";
        TOUCH_POINT = "touchPoint";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12258 (TypeInfo "MultitouchInputMode", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::MultitouchInputMode> ClassTraits::fl_ui::MultitouchInputMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MultitouchInputMode> ctr(new (mh) MultitouchInputMode(vm, DAT_142f12258));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::MultitouchInputMode> itr(static_cast<InstanceTraits::fl_ui::MultitouchInputMode*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f12258) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::MultitouchInputMode> cl(new (mh) Classes::fl_ui::MultitouchInputMode(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142403080

// @f4 0x142403190
namespace f4m_142403190 {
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
extern "C" void FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f12060;
extern const void* const DAT_142f13530[];
extern const void* const DAT_142f134b0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenuBuiltInItems
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuBuiltInItems(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f13530;
    }
    static Pickable<ContextMenuBuiltInItems> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenuBuiltInItems
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuBuiltInItems(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f134b0;
    }
};
}}

namespace Classes { namespace fl_ui {
class ContextMenuBuiltInItems;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12060 (TypeInfo "ContextMenuBuiltInItems", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenuBuiltInItems> ClassTraits::fl_ui::ContextMenuBuiltInItems::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenuBuiltInItems> ctr(new (mh) ContextMenuBuiltInItems(vm, DAT_142f12060));
    Pickable<InstanceTraits::fl_ui::ContextMenuBuiltInItems> itr(new (mh) InstanceTraits::fl_ui::ContextMenuBuiltInItems(vm, DAT_142f12060));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142403190

// @f4 0x142403270
namespace f4m_142403270 {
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
extern "C" void* FUN_142216df0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f12368;
extern const void* const DAT_142f13710[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenuItem
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuItem(VM& vm, const ClassInfo& ci)
    {
        FUN_142216d90(this, vm, ci);
        vtable = DAT_142f13710;
    }
    static Pickable<ContextMenuItem> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenuItem;
}}

namespace Classes { namespace fl_ui {
class ContextMenuItem;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12368 (TypeInfo "ContextMenuItem", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenuItem> ClassTraits::fl_ui::ContextMenuItem::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenuItem> ctr(new (mh) ContextMenuItem(vm, DAT_142f12368));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::ContextMenuItem> itr(static_cast<InstanceTraits::fl_ui::ContextMenuItem*>(itrMemory ? FUN_142216df0(itrMemory, vm, DAT_142f12368) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142403270

// @f4 0x142403350
namespace f4m_142403350 {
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
extern "C" void FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f120c0;
extern const void* const DAT_142f136b0[];
extern const void* const DAT_142f13630[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenuClipboardItems
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuClipboardItems(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f136b0;
    }
    static Pickable<ContextMenuClipboardItems> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenuClipboardItems
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuClipboardItems(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f13630;
    }
};
}}

namespace Classes { namespace fl_ui {
class ContextMenuClipboardItems;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f120c0 (TypeInfo "ContextMenuClipboardItems", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenuClipboardItems> ClassTraits::fl_ui::ContextMenuClipboardItems::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenuClipboardItems> ctr(new (mh) ContextMenuClipboardItems(vm, DAT_142f120c0));
    Pickable<InstanceTraits::fl_ui::ContextMenuClipboardItems> itr(new (mh) InstanceTraits::fl_ui::ContextMenuClipboardItems(vm, DAT_142f120c0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142403350

// @f4 0x142403430
namespace f4m_142403430 {
void FUN_1420be0d0(void* apThis);

void* FUN_142403430(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_142403430

// @f4 0x142403450
namespace f4m_142403450 {
struct ScriptValue
{
    ScriptValue* FUN_142403450(const ScriptValue& source);
};

void FUN_1420be0d0(ScriptValue* value, const ScriptValue& source);

ScriptValue* ScriptValue::FUN_142403450(const ScriptValue& source)
{
    FUN_1420be0d0(this, source);
    return this;
}
}   // namespace f4m_142403450

// @f4 0x142403470
namespace f4m_142403470 {
void FUN_1420be0d0(void* apThis);

void* FUN_142403470(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_142403470

// @f4 0x1424034a0
namespace f4m_1424034a0 {
void FUN_1420dc340(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 FUN_1424034a0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_1420dc340(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1424034a0

// @f4 0x1424034d0
namespace f4m_1424034d0 {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char DAT_142f12030[];

void FUN_1420852c0(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void FUN_1420c6b30(void* a_value);
void FUN_1420c6890(void* a_value);

void FUN_1424034d0(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue_1424034d0
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue_1424034d0 value;
    value.type = 0;
    value.objectInterface = 0;
    FUN_1420852c0(a_owner, DAT_142f12030, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) FUN_1420c6b30(&value); else FUN_1420c6890(&value);
    }
}
}   // namespace f4m_1424034d0

// @f4 0x142403600
namespace f4m_142403600 {
// FUN_142403600: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142403600 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_142403600 a_pred);

void FUN_142403600(void* a_first, void* a_last, Less_142403600 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_142403600

// @f4 0x142403610
namespace f4m_142403610 {
// FUN_142403610: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142403610 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_142403610 a_pred);

void FUN_142403610(void* a_first, void* a_last, Less_142403610 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_142403610

// @f4 0x142403620
namespace f4m_142403620 {
// FUN_142403620: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142403620 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_142403620 a_pred);

void FUN_142403620(void* a_first, void* a_last, Less_142403620 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_142403620

// @f4 0x142403630
namespace f4m_142403630 {
// Scaleform AS3 value (src: Scaleform GFx 4 SDK layout): kind in the low 5 flag bits, weak-reference bit 9.
class AS3Value_142403630
{
public:
    AS3Value_142403630() throw() : flags(0), bonus(0) {}
    ~AS3Value_142403630() throw()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kNamespace = 9
    };

    KindType GetKind() const { return KindType(flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void Release()
    {
        if (IsWeakRef())
            FUN_1420c6b30();
        else
            FUN_1420c6890();
    }

    void FUN_1420c6890() throw();   // ReleaseInternal
    void FUN_1420c6b30() throw();   // ReleaseWeakRef

    uint32_t flags;     // 0x00
    void* bonus;        // 0x08
    void* object;       // 0x10
    void* extra;        // 0x18
};

extern char DAT_142f12030;   // target type info for the conversion

void FUN_1420852c0(void* vm, void* type, AS3Value_142403630* result, const AS3Value_142403630* source) throw();

// Converts argument index (if present) to the target type and stores the object pointer.
void FUN_142403630(void* vm, uint32_t index, void** result, uint32_t argc, const AS3Value_142403630* argv)
{
    if (argc > index)
    {
        AS3Value_142403630 value;
        FUN_1420852c0(vm, &DAT_142f12030, &value, &argv[index]);
        *result = value.object;
    }
}
}   // namespace f4m_142403630

// @f4 0x1424036a0
namespace f4m_1424036a0 {
// Scripted value holder: type tag first, then the managing interface and the payload.
struct ScaleformValue
{
    uint32_t type;
    void* objectInterface;
    void* data;
    uint64_t dataAux;

    ScaleformValue() : type(0), objectInterface(0) {}
    int GetKind() const { return type & 0x1f; }
    bool IsDisplayObject() const { return (type >> 9) & 1; }
    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsDisplayObject())
                FUN_1420c6b30();
            else
                FUN_1420c6890();
        }
    }

    void FUN_1420c6b30();
    void FUN_1420c6890();
};

class ScaleformMemberName;
extern ScaleformMemberName DAT_142f12030;

struct ScaleformObject
{
    void* unk00;
    void FUN_1420852c0(ScaleformMemberName* name, ScaleformValue* value);
};

struct ValueReader
{
    void* unk00;
    ValueReader* FUN_1424036a0(ScaleformObject* object, void** result);
};

// Reads one member of the object, hands back its payload and releases the value.
ValueReader* ValueReader::FUN_1424036a0(ScaleformObject* object, void** result)
{
    ScaleformValue value;
    object->FUN_1420852c0(&DAT_142f12030, &value);
    *result = value.data;
    value.Release();
    return this;
}
}   // namespace f4m_1424036a0

// @f4 0x142403720
namespace f4m_142403720 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_142403720
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void FUN_142081560(void* target, HandleEntry_142403720* entry) throw();
void FUN_1420c6790(HandleEntry_142403720* entry);

struct TaggedHandle_142403720
{
    HandleEntry_142403720* entry;

    TaggedHandle_142403720(const TaggedHandle_142403720& other) : entry(other.entry) {}

    ~TaggedHandle_142403720()
    {
        HandleEntry_142403720* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_142403720*)((char*)current - 1);
            } else {
                unsigned int count = current->refCount;
                if (count & 0x3FFFFF) {
                    current->refCount = count - 1;
                    FUN_1420c6790(current);
                }
            }
        }
    }
};

struct HandleSink_142403720
{
    HandleSink_142403720* FUN_142403720(void* target, TaggedHandle_142403720 handle);
};

HandleSink_142403720* HandleSink_142403720::FUN_142403720(void* target, TaggedHandle_142403720 handle)
{
    FUN_142081560(target, handle.entry);
    return this;
}
}   // namespace f4m_142403720

// @f4 0x142403830
namespace f4m_142403830 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142f12030;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_142403830(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142f12030, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_142403830

// @f4 0x1424038c0
namespace f4m_1424038c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13890[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1424038c0();
};
// Base class constructor.
void FUN_142216d90(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1424038c0()
{
    FUN_142216d90(this);
    vftable = DAT_142f13890;
    return this;
}
}   // namespace f4m_1424038c0

// @f4 0x1424038f0
namespace f4m_1424038f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13810[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1424038f0();
};
// Base class constructor.
void FUN_142216df0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1424038f0()
{
    FUN_142216df0(this);
    vftable = DAT_142f13810;
    return this;
}
}   // namespace f4m_1424038f0

// @f4 0x142403920
namespace f4m_142403920 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13770[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142403920();
};
// Base class constructor.
void FUN_142216e20(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142403920()
{
    FUN_142216e20(this);
    vftable = DAT_142f13770;
    return this;
}
}   // namespace f4m_142403920

// @f4 0x142403950
namespace f4m_142403950 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13530[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142403950();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142403950()
{
    FUN_142166e80(this);
    vftable = DAT_142f13530;
    return this;
}
}   // namespace f4m_142403950

// @f4 0x142403980
namespace f4m_142403980 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f134b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142403980();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142403980()
{
    FUN_142166ee0(this);
    vftable = DAT_142f134b0;
    return this;
}
}   // namespace f4m_142403980

// @f4 0x1424039b0
namespace f4m_1424039b0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned int u40;
	unsigned int u44;
};
extern void* DAT_142f13410[];
void FUN_142166f40(Object* apThis);

Object* FUN_1424039b0(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f13410;
	apThis->u40 = 0x1010101;
	apThis->u44 = 0x1010101;
	return apThis;
}
}   // namespace f4m_1424039b0

// @f4 0x1424039e0
namespace f4m_1424039e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f136b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1424039e0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1424039e0()
{
    FUN_142166e80(this);
    vftable = DAT_142f136b0;
    return this;
}
}   // namespace f4m_1424039e0

// @f4 0x142403a10
namespace f4m_142403a10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13630[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142403a10();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142403a10()
{
    FUN_142166ee0(this);
    vftable = DAT_142f13630;
    return this;
}
}   // namespace f4m_142403a10

// @f4 0x142403a40
namespace f4m_142403a40 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned int u40;
	unsigned char u44;
};
extern void* DAT_142f13590[];
void FUN_142166f40(Object* apThis);

Object* FUN_142403a40(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f13590;
	apThis->u40 = 0;
	apThis->u44 = 1;
	return apThis;
}
}   // namespace f4m_142403a40

// @f4 0x142403a70
namespace f4m_142403a70 {
extern const void* const DAT_142f13710[];

void FUN_142216d90(void* object);

// Runs the base constructor, then installs the derived vtable.
void* FUN_142403a70(void* object)
{
    FUN_142216d90(object);
    *static_cast<const void* const**>(object) = DAT_142f13710;
    return object;
}
}   // namespace f4m_142403a70

// @f4 0x142403aa0
namespace f4m_142403aa0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13e30[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142403aa0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142403aa0()
{
    FUN_142166e80(this);
    vftable = DAT_142f13e30;
    return this;
}
}   // namespace f4m_142403aa0

// @f4 0x142403ad0
namespace f4m_142403ad0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned int u50;
	unsigned int u54;
	unsigned __int64 u58;
};
extern void* DAT_142f13e90[];
void FUN_14205f840(Object* apThis);

Object* FUN_142403ad0(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f13e90;
	apThis->u50 = 1;
	apThis->u54 = 3;
	apThis->u58 = 2;
	return apThis;
}
}   // namespace f4m_142403ad0

// @f4 0x142403b10
namespace f4m_142403b10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13ae0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142403b10();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142403b10()
{
    FUN_142166e80(this);
    vftable = DAT_142f13ae0;
    return this;
}
}   // namespace f4m_142403b10

// @f4 0x142403b40
namespace f4m_142403b40 {
struct KeyboardClass;
struct ClassTraits;
extern void FUN_14205f840(KeyboardClass*, ClassTraits*);
extern const void* const DAT_142f13b40[];

struct KeyboardClass {
    const void* dispatch;
    void* runtime;
    void* collectorLinks[2];
    unsigned referenceFlags;
    ClassTraits* traits;
    void* propertyStorage;
    void* scope;
    void* parentClass;
    void* prototype;
    enum { A, ALTERNATE, B, BACKQUOTE, BACKSLASH, BACKSPACE, C, CAPS_LOCK };
    unsigned firstKeyCodes[8];
    const void* characterCodeStrings;
    enum { COMMA, COMMAND, CONTROL, D, DELETE, DOWN, E, END, ENTER, EQUAL, ESCAPE, F, F1, F10, F11, F12, F13, F14, F15, F2, F3, F4, F5, F6, F7, F8, F9, G, H, HOME, I, INSERT, J, K };
    unsigned remainingKeyCodes[34];
    const char* keyNames[72];
    enum { L, LEFT, LEFTBRACKET, M, MINUS, N, NUMBER_0, NUMBER_1, NUMBER_2, NUMBER_3, NUMBER_4, NUMBER_5, NUMBER_6, NUMBER_7, NUMBER_8, NUMBER_9, NUMPAD, NUMPAD_0, NUMPAD_1, NUMPAD_2, NUMPAD_3, NUMPAD_4, NUMPAD_5, NUMPAD_6, NUMPAD_7, NUMPAD_8, NUMPAD_9, NUMPAD_ADD, NUMPAD_DECIMAL, NUMPAD_DIVIDE, NUMPAD_ENTER, NUMPAD_MULTIPLY, NUMPAD_SUBTRACT, O, P, PAGE_DOWN, PAGE_UP, PERIOD, Q, QUOTE, R, RIGHT, RIGHTBRACKET, S, SEMICOLON, SHIFT, SLASH, SPACE };
    unsigned middleKeyCodes[48];
    const char* keyCharacters[72];
    enum { T, TAB, U, UP, V, W, X, Y, Z };
    unsigned lastKeyCodes[9];
    KeyboardClass* FUN_142403b40(ClassTraits* traits);
};

KeyboardClass* KeyboardClass::FUN_142403b40(ClassTraits* traits) {
    FUN_14205f840(this, traits);
    dispatch = DAT_142f13b40;

    firstKeyCodes[A] = 0x41;
    firstKeyCodes[ALTERNATE] = 0x12;
    firstKeyCodes[B] = 0x42;
    firstKeyCodes[BACKQUOTE] = 0xc0;
    firstKeyCodes[BACKSLASH] = 0xdc;
    firstKeyCodes[BACKSPACE] = 8;
    firstKeyCodes[C] = 0x43;
    firstKeyCodes[CAPS_LOCK] = 0x14;
    characterCodeStrings = 0;
    remainingKeyCodes[COMMA] = 0xbc;
    remainingKeyCodes[COMMAND] = 0xf;
    remainingKeyCodes[CONTROL] = 0x11;
    remainingKeyCodes[D] = 0x44;
    remainingKeyCodes[DELETE] = 0x2e;
    remainingKeyCodes[DOWN] = 0x28;
    remainingKeyCodes[E] = 0x45;
    remainingKeyCodes[END] = 0x23;
    remainingKeyCodes[ENTER] = 0xd;
    remainingKeyCodes[EQUAL] = 0xbb;
    remainingKeyCodes[ESCAPE] = 0x1b;
    remainingKeyCodes[F] = 0x46;
    remainingKeyCodes[F1] = 0x70;
    remainingKeyCodes[F10] = 0x79;
    remainingKeyCodes[F11] = 0x7a;
    remainingKeyCodes[F12] = 0x7b;
    remainingKeyCodes[F13] = 0x7c;
    remainingKeyCodes[F14] = 0x7d;
    remainingKeyCodes[F15] = 0x7e;
    remainingKeyCodes[F2] = 0x71;
    remainingKeyCodes[F3] = 0x72;
    remainingKeyCodes[F4] = 0x73;
    remainingKeyCodes[F5] = 0x74;
    remainingKeyCodes[F6] = 0x75;
    remainingKeyCodes[F7] = 0x76;
    remainingKeyCodes[F8] = 0x77;
    remainingKeyCodes[F9] = 0x78;
    remainingKeyCodes[G] = 0x47;
    remainingKeyCodes[H] = 0x48;
    remainingKeyCodes[HOME] = 0x24;
    remainingKeyCodes[I] = 0x49;
    remainingKeyCodes[INSERT] = 0x2d;
    remainingKeyCodes[J] = 0x4a;
    remainingKeyCodes[K] = 0x4b;

    keyNames[0] = "Begin";
    keyNames[1] = "Break";
    keyNames[2] = "ClrDsp";
    keyNames[3] = "ClrLn";
    keyNames[4] = "Delete";
    keyNames[5] = "DelChr";
    keyNames[6] = "DelLn";
    keyNames[7] = "Down";
    keyNames[8] = "End";
    keyNames[9] = "Exec";
    keyNames[10] = "F1";
    keyNames[11] = "F10";
    keyNames[12] = "F11";
    keyNames[13] = "F12";
    keyNames[14] = "F13";
    keyNames[15] = "F14";
    keyNames[16] = "F15";
    keyNames[17] = "F16";
    keyNames[18] = "F17";
    keyNames[19] = "F18";
    keyNames[20] = "F19";
    keyNames[21] = "F2";
    keyNames[22] = "F20";
    keyNames[23] = "F21";
    keyNames[24] = "F22";
    keyNames[25] = "F23";
    keyNames[26] = "F24";
    keyNames[27] = "F25";
    keyNames[28] = "F26";
    keyNames[29] = "F27";
    keyNames[30] = "F28";
    keyNames[31] = "F29";
    keyNames[32] = "F3";
    keyNames[33] = "F30";
    keyNames[34] = "F31";
    keyNames[35] = "F32";
    keyNames[36] = "F33";
    keyNames[37] = "F34";
    keyNames[38] = "F35";
    keyNames[39] = "F4";
    keyNames[40] = "F5";
    keyNames[41] = "F6";
    keyNames[42] = "F7";
    keyNames[43] = "F8";
    keyNames[44] = "F9";
    keyNames[45] = "Find";
    keyNames[46] = "Help";
    keyNames[47] = "Home";
    keyNames[48] = "Insert";
    keyNames[49] = "InsChr";
    keyNames[50] = "InsLn";
    keyNames[51] = "Left";
    keyNames[52] = "Menu";
    keyNames[53] = "ModeSw";
    keyNames[54] = "Next";
    keyNames[55] = "PgDn";
    keyNames[56] = "PgUp";
    keyNames[57] = "Pause";
    keyNames[58] = "Prev";
    keyNames[59] = "Print";
    keyNames[60] = "PrntScrn";
    keyNames[61] = "Redo";
    keyNames[62] = "Reset";
    keyNames[63] = "Right";
    keyNames[64] = "ScrlLck";
    keyNames[65] = "Select";
    keyNames[66] = "Stop";
    keyNames[67] = "SysReq";
    keyNames[68] = "Sys";
    keyNames[69] = "Undo";
    keyNames[70] = "Up";
    keyNames[71] = "User";

    middleKeyCodes[L] = 0x4c;
    middleKeyCodes[LEFT] = 0x25;
    middleKeyCodes[LEFTBRACKET] = 0xdb;
    middleKeyCodes[M] = 0x4d;
    middleKeyCodes[MINUS] = 0xbd;
    middleKeyCodes[N] = 0x4e;
    middleKeyCodes[NUMBER_0] = 0x30;
    middleKeyCodes[NUMBER_1] = 0x31;
    middleKeyCodes[NUMBER_2] = 0x32;
    middleKeyCodes[NUMBER_3] = 0x33;
    middleKeyCodes[NUMBER_4] = 0x34;
    middleKeyCodes[NUMBER_5] = 0x35;
    middleKeyCodes[NUMBER_6] = 0x36;
    middleKeyCodes[NUMBER_7] = 0x37;
    middleKeyCodes[NUMBER_8] = 0x38;
    middleKeyCodes[NUMBER_9] = 0x39;
    middleKeyCodes[NUMPAD] = 0x15;
    middleKeyCodes[NUMPAD_0] = 0x60;
    middleKeyCodes[NUMPAD_1] = 0x61;
    middleKeyCodes[NUMPAD_2] = 0x62;
    middleKeyCodes[NUMPAD_3] = 0x63;
    middleKeyCodes[NUMPAD_4] = 0x64;
    middleKeyCodes[NUMPAD_5] = 0x65;
    middleKeyCodes[NUMPAD_6] = 0x66;
    middleKeyCodes[NUMPAD_7] = 0x67;
    middleKeyCodes[NUMPAD_8] = 0x68;
    middleKeyCodes[NUMPAD_9] = 0x69;
    middleKeyCodes[NUMPAD_ADD] = 0x6b;
    middleKeyCodes[NUMPAD_DECIMAL] = 0x6e;
    middleKeyCodes[NUMPAD_DIVIDE] = 0x6f;
    middleKeyCodes[NUMPAD_ENTER] = 0x6c;
    middleKeyCodes[NUMPAD_MULTIPLY] = 0x6a;
    middleKeyCodes[NUMPAD_SUBTRACT] = 0x6d;
    middleKeyCodes[O] = 0x4f;
    middleKeyCodes[P] = 0x50;
    middleKeyCodes[PAGE_DOWN] = 0x22;
    middleKeyCodes[PAGE_UP] = 0x21;
    middleKeyCodes[PERIOD] = 0xbe;
    middleKeyCodes[Q] = 0x51;
    middleKeyCodes[QUOTE] = 0xde;
    middleKeyCodes[R] = 0x52;
    middleKeyCodes[RIGHT] = 0x27;
    middleKeyCodes[RIGHTBRACKET] = 0xdd;
    middleKeyCodes[S] = 0x53;
    middleKeyCodes[SEMICOLON] = 0xba;
    middleKeyCodes[SHIFT] = 0x10;
    middleKeyCodes[SLASH] = 0xbf;
    middleKeyCodes[SPACE] = 0x20;

    keyCharacters[0] = "\xef\x9c\xaa";
    keyCharacters[1] = "\xef\x9c\xb2";
    keyCharacters[2] = "\xef\x9c\xba";
    keyCharacters[3] = "\xef\x9c\xb9";
    keyCharacters[4] = "\xef\x9c\xa8";
    keyCharacters[5] = "\xef\x9c\xbe";
    keyCharacters[6] = "\xef\x9c\xbc";
    keyCharacters[7] = "\xef\x9c\x81";
    keyCharacters[8] = "\xef\x9c\xab";
    keyCharacters[9] = "\xef\x9d\x82";
    keyCharacters[10] = "\xef\x9c\x84";
    keyCharacters[11] = "\xef\x9c\x8d";
    keyCharacters[12] = "\xef\x9c\x8e";
    keyCharacters[13] = "\xef\x9c\x8f";
    keyCharacters[14] = "\xef\x9c\x90";
    keyCharacters[15] = "\xef\x9c\x91";
    keyCharacters[16] = "\xef\x9c\x92";
    keyCharacters[17] = "\xef\x9c\x93";
    keyCharacters[18] = "\xef\x9c\x94";
    keyCharacters[19] = "\xef\x9c\x95";
    keyCharacters[20] = "\xef\x9c\x96";
    keyCharacters[21] = "\xef\x9c\x85";
    keyCharacters[22] = "\xef\x9c\x97";
    keyCharacters[23] = "\xef\x9c\x98";
    keyCharacters[24] = "\xef\x9c\x99";
    keyCharacters[25] = "\xef\x9c\x9a";
    keyCharacters[26] = "\xef\x9c\x9b";
    keyCharacters[27] = "\xef\x9c\x9c";
    keyCharacters[28] = "\xef\x9c\x9d";
    keyCharacters[29] = "\xef\x9c\x9e";
    keyCharacters[30] = "\xef\x9c\x9f";
    keyCharacters[31] = "\xef\x9c\xa0";
    keyCharacters[32] = "\xef\x9c\x86";
    keyCharacters[33] = "\xef\x9c\xa1";
    keyCharacters[34] = "\xef\x9c\xa2";
    keyCharacters[35] = "\xef\x9c\xa3";
    keyCharacters[36] = "\xef\x9c\xa4";
    keyCharacters[37] = "\xef\x9c\xa5";
    keyCharacters[38] = "\xef\x9c\xa6";
    keyCharacters[39] = "\xef\x9c\x87";
    keyCharacters[40] = "\xef\x9c\x88";
    keyCharacters[41] = "\xef\x9c\x89";
    keyCharacters[42] = "\xef\x9c\x8a";
    keyCharacters[43] = "\xef\x9c\x8b";
    keyCharacters[44] = "\xef\x9c\x8c";
    keyCharacters[45] = "\xef\x9d\x85";
    keyCharacters[46] = "\xef\x9d\x86";
    keyCharacters[47] = "\xef\x9c\xa9";
    keyCharacters[48] = "\xef\x9c\xa7";
    keyCharacters[49] = "\xef\x9c\xbd";
    keyCharacters[50] = "\xef\x9c\xbb";
    keyCharacters[51] = "\xef\x9c\x82";
    keyCharacters[52] = "\xef\x9c\xb5";
    keyCharacters[53] = "\xef\x9d\x87";
    keyCharacters[54] = "\xef\x9d\x80";
    keyCharacters[55] = "\xef\x9c\xad";
    keyCharacters[56] = "\xef\x9c\xac";
    keyCharacters[57] = "\xef\x9c\xb0";
    keyCharacters[58] = "\xef\x9c\xbf";
    keyCharacters[59] = "\xef\x9c\xb8";
    keyCharacters[60] = "\xef\x9c\xae";
    keyCharacters[61] = "\xef\x9d\x84";
    keyCharacters[62] = "\xef\x9c\xb3";
    keyCharacters[63] = "\xef\x9c\x83";
    keyCharacters[64] = "\xef\x9c\xaf";
    keyCharacters[65] = "\xef\x9d\x81";
    keyCharacters[66] = "\xef\x9c\xb4";
    keyCharacters[67] = "\xef\x9c\xb1";
    keyCharacters[68] = "\xef\x9c\xb7";
    keyCharacters[69] = "\xef\x9d\x83";
    keyCharacters[70] = "\xef\x9c\x80";
    keyCharacters[71] = "\xef\x9c\xb6";

    lastKeyCodes[T] = 0x54;
    lastKeyCodes[TAB] = 9;
    lastKeyCodes[U] = 0x55;
    lastKeyCodes[UP] = 0x26;
    lastKeyCodes[V] = 0x56;
    lastKeyCodes[W] = 0x57;
    lastKeyCodes[X] = 0x58;
    lastKeyCodes[Y] = 0x59;
    lastKeyCodes[Z] = 0x5a;
    return this;
}
}   // namespace f4m_142403b40
