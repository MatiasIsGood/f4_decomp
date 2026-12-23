// src/f4staging/f4blk_142400000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424091a0
namespace f4m_1424091a0 {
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

extern "C" void FUN_142217750(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142217880(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f14d28;
extern const void* const DAT_142f17a20[];
extern const void* const DAT_142f179a0[];
extern const void* const DAT_142f17a80[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class MouseEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseEventEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142217750(this, vm, ci);
        vtable = DAT_142f17a20;
    }
    static Pickable<MouseEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class MouseEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseEventEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142217880(this, vm, ci);
        vtable = DAT_142f179a0;
    }
};
}}

namespace Classes { namespace fl_gfx {
class MouseEventEx
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t LEFT_BUTTON;
    uint32_t RIGHT_BUTTON;
    uint32_t MIDDLE_BUTTON;
    char pad5c[0x4];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseEventEx(ClassTraits::fl_gfx::MouseEventEx& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f17a80;
        LEFT_BUTTON = 0;
        RIGHT_BUTTON = 1;
        MIDDLE_BUTTON = 2;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14d28 (TypeInfo "MouseEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::MouseEventEx> ClassTraits::fl_gfx::MouseEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MouseEventEx> ctr(new (mh) MouseEventEx(vm, DAT_142f14d28));
    Pickable<InstanceTraits::fl_gfx::MouseEventEx> itr(new (mh) InstanceTraits::fl_gfx::MouseEventEx(vm, DAT_142f14d28));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::MouseEventEx> cl(new (mh) Classes::fl_gfx::MouseEventEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1424091a0

// @f4 0x1424092a0
namespace f4m_1424092a0 {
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

extern "C" void FUN_142216aa0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142216d00(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14240f740(void* cls, void* classTraits);
extern const ClassInfo DAT_142f152f0;
extern const void* const DAT_142f185e0[];
extern const void* const DAT_142f18560[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class IMEEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEventEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142216aa0(this, vm, ci);
        vtable = DAT_142f185e0;
    }
    static Pickable<IMEEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class IMEEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEventEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142216d00(this, vm, ci);
        vtable = DAT_142f18560;
    }
};
}}

namespace Classes { namespace fl_gfx {
class IMEEventEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f152f0 (TypeInfo "IMEEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::IMEEventEx> ClassTraits::fl_gfx::IMEEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<IMEEventEx> ctr(new (mh) IMEEventEx(vm, DAT_142f152f0));
    Pickable<InstanceTraits::fl_gfx::IMEEventEx> itr(new (mh) InstanceTraits::fl_gfx::IMEEventEx(vm, DAT_142f152f0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x90, 0);
    if (cl)
        FUN_14240f740(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1424092a0

// @f4 0x142409700
namespace f4m_142409700 {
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
extern const ClassInfo DAT_142f15918;
extern const void* const DAT_142f174b0[];
extern const void* const DAT_142f17510[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class DisplayObjectEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplayObjectEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f174b0;
    }
    static Pickable<DisplayObjectEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class DisplayObjectEx;
}}

namespace Classes { namespace fl_gfx {
class DisplayObjectEx
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplayObjectEx(ClassTraits::fl_gfx::DisplayObjectEx& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f17510;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15918 (TypeInfo "DisplayObjectEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::DisplayObjectEx> ClassTraits::fl_gfx::DisplayObjectEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<DisplayObjectEx> ctr(new (mh) DisplayObjectEx(vm, DAT_142f15918));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::DisplayObjectEx> itr(static_cast<InstanceTraits::fl_gfx::DisplayObjectEx*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f15918) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::DisplayObjectEx> cl(new (mh) Classes::fl_gfx::DisplayObjectEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142409700

// @f4 0x142409bd0
namespace f4m_142409bd0 {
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

extern "C" void FUN_142216ef0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142216f70(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f158a0;
extern const void* const DAT_142f181d0[];
extern const void* const DAT_142f18150[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class FocusEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusEventEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142216ef0(this, vm, ci);
        vtable = DAT_142f181d0;
    }
    static Pickable<FocusEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class FocusEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusEventEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142216f70(this, vm, ci);
        vtable = DAT_142f18150;
    }
};
}}

namespace Classes { namespace fl_gfx {
class FocusEventEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f158a0 (TypeInfo "FocusEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::FocusEventEx> ClassTraits::fl_gfx::FocusEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FocusEventEx> ctr(new (mh) FocusEventEx(vm, DAT_142f158a0));
    Pickable<InstanceTraits::fl_gfx::FocusEventEx> itr(new (mh) InstanceTraits::fl_gfx::FocusEventEx(vm, DAT_142f158a0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142409bd0

// @f4 0x142409db0
namespace f4m_142409db0 {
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

extern "C" void FUN_142216aa0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142216d00(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f15778;
extern const void* const DAT_142f17f60[];
extern const void* const DAT_142f17ee0[];
extern const void* const DAT_142f17fc0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class GamePadAnalogEvent
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePadAnalogEvent(VM& vm, const ClassInfo& ci)
    {
        FUN_142216aa0(this, vm, ci);
        vtable = DAT_142f17f60;
    }
    static Pickable<GamePadAnalogEvent> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class GamePadAnalogEvent
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePadAnalogEvent(VM& vm, const ClassInfo& ci)
    {
        FUN_142216d00(this, vm, ci);
        vtable = DAT_142f17ee0;
    }
};
}}

namespace Classes { namespace fl_gfx {
class GamePadAnalogEvent
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* GAME_PAD_ANALOG_CHANGE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePadAnalogEvent(ClassTraits::fl_gfx::GamePadAnalogEvent& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f17fc0;
        GAME_PAD_ANALOG_CHANGE = "gamePadAnalogChange";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15778 (TypeInfo "GamePadAnalogEvent", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::GamePadAnalogEvent> ClassTraits::fl_gfx::GamePadAnalogEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GamePadAnalogEvent> ctr(new (mh) GamePadAnalogEvent(vm, DAT_142f15778));
    Pickable<InstanceTraits::fl_gfx::GamePadAnalogEvent> itr(new (mh) InstanceTraits::fl_gfx::GamePadAnalogEvent(vm, DAT_142f15778));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::GamePadAnalogEvent> cl(new (mh) Classes::fl_gfx::GamePadAnalogEvent(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142409db0
