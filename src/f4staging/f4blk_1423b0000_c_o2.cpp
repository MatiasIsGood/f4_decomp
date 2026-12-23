// src/f4staging/f4blk_1423b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423bc020
namespace f4m_1423bc020 {
struct Log_1423bc020
{
    virtual ~Log_1423bc020();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc020 { unsigned char unknown[0x20]; Log_1423bc020* log; };
struct Runtime_1423bc020 { unsigned char unknown[0x80]; Services_1423bc020* services; };
struct Binding_1423bc020 { unsigned char unknown[0x28]; Runtime_1423bc020* runtime; };
extern const char DAT_142f07790[];

void FUN_1423bc020(const Binding_1423bc020* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07790);
}
}   // namespace f4m_1423bc020

// @f4 0x1423bc050
namespace f4m_1423bc050 {
struct Log_1423bc050
{
    virtual ~Log_1423bc050();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc050 { unsigned char unknown[0x20]; Log_1423bc050* log; };
struct Runtime_1423bc050 { unsigned char unknown[0x80]; Services_1423bc050* services; };
struct Binding_1423bc050 { unsigned char unknown[0x28]; Runtime_1423bc050* runtime; };
extern const char DAT_142f07a48[];

void FUN_1423bc050(const Binding_1423bc050* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07a48);
}
}   // namespace f4m_1423bc050

// @f4 0x1423bc080
namespace f4m_1423bc080 {
struct Log_1423bc080
{
    virtual ~Log_1423bc080();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc080 { unsigned char unknown[0x20]; Log_1423bc080* log; };
struct Runtime_1423bc080 { unsigned char unknown[0x80]; Services_1423bc080* services; };
struct Binding_1423bc080 { unsigned char unknown[0x28]; Runtime_1423bc080* runtime; };
extern const char DAT_142f07a88[];

void FUN_1423bc080(const Binding_1423bc080* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07a88);
}
}   // namespace f4m_1423bc080

// @f4 0x1423bc0b0
namespace f4m_1423bc0b0 {
struct Log_1423bc0b0
{
    virtual ~Log_1423bc0b0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc0b0 { unsigned char unknown[0x20]; Log_1423bc0b0* log; };
struct Runtime_1423bc0b0 { unsigned char unknown[0x80]; Services_1423bc0b0* services; };
struct Binding_1423bc0b0 { unsigned char unknown[0x28]; Runtime_1423bc0b0* runtime; };
extern const char DAT_142f07ad0[];

void FUN_1423bc0b0(const Binding_1423bc0b0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07ad0);
}
}   // namespace f4m_1423bc0b0

// @f4 0x1423bc0e0
namespace f4m_1423bc0e0 {
struct Log_1423bc0e0
{
    virtual ~Log_1423bc0e0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc0e0 { unsigned char unknown[0x20]; Log_1423bc0e0* log; };
struct Runtime_1423bc0e0 { unsigned char unknown[0x80]; Services_1423bc0e0* services; };
struct Binding_1423bc0e0 { unsigned char unknown[0x28]; Runtime_1423bc0e0* runtime; };
extern const char DAT_142f07b10[];

void FUN_1423bc0e0(const Binding_1423bc0e0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07b10);
}
}   // namespace f4m_1423bc0e0

// @f4 0x1423bc110
namespace f4m_1423bc110 {
struct Log_1423bc110
{
    virtual ~Log_1423bc110();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc110 { unsigned char unknown[0x20]; Log_1423bc110* log; };
struct Runtime_1423bc110 { unsigned char unknown[0x80]; Services_1423bc110* services; };
struct Binding_1423bc110 { unsigned char unknown[0x28]; Runtime_1423bc110* runtime; };
extern const char DAT_142f07698[];

void FUN_1423bc110(const Binding_1423bc110* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07698);
}
}   // namespace f4m_1423bc110

// @f4 0x1423bc140
namespace f4m_1423bc140 {
struct Log_1423bc140
{
    virtual ~Log_1423bc140();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc140 { unsigned char unknown[0x20]; Log_1423bc140* log; };
struct Runtime_1423bc140 { unsigned char unknown[0x80]; Services_1423bc140* services; };
struct Binding_1423bc140 { unsigned char unknown[0x28]; Runtime_1423bc140* runtime; };
extern const char DAT_142f07730[];

void FUN_1423bc140(const Binding_1423bc140* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07730);
}
}   // namespace f4m_1423bc140

// @f4 0x1423bc170
namespace f4m_1423bc170 {
struct Log_1423bc170
{
    virtual ~Log_1423bc170();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc170 { unsigned char unknown[0x20]; Log_1423bc170* log; };
struct Runtime_1423bc170 { unsigned char unknown[0x80]; Services_1423bc170* services; };
struct Binding_1423bc170 { unsigned char unknown[0x28]; Runtime_1423bc170* runtime; };
extern const char DAT_142f07b50[];

void FUN_1423bc170(const Binding_1423bc170* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07b50);
}
}   // namespace f4m_1423bc170

// @f4 0x1423bc1a0
namespace f4m_1423bc1a0 {
struct Log_1423bc1a0
{
    virtual ~Log_1423bc1a0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc1a0 { unsigned char unknown[0x20]; Log_1423bc1a0* log; };
struct Runtime_1423bc1a0 { unsigned char unknown[0x80]; Services_1423bc1a0* services; };
struct Binding_1423bc1a0 { unsigned char unknown[0x28]; Runtime_1423bc1a0* runtime; };
extern const char DAT_142f07b88[];

void FUN_1423bc1a0(const Binding_1423bc1a0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07b88);
}
}   // namespace f4m_1423bc1a0

// @f4 0x1423bc1d0
namespace f4m_1423bc1d0 {
struct Log_1423bc1d0
{
    virtual ~Log_1423bc1d0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc1d0 { unsigned char unknown[0x20]; Log_1423bc1d0* log; };
struct Runtime_1423bc1d0 { unsigned char unknown[0x80]; Services_1423bc1d0* services; };
struct Binding_1423bc1d0 { unsigned char unknown[0x28]; Runtime_1423bc1d0* runtime; };
extern const char DAT_142f07760[];

void FUN_1423bc1d0(const Binding_1423bc1d0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07760);
}
}   // namespace f4m_1423bc1d0

// @f4 0x1423bc200
namespace f4m_1423bc200 {
struct Log_1423bc200
{
    virtual ~Log_1423bc200();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc200 { unsigned char unknown[0x20]; Log_1423bc200* log; };
struct Runtime_1423bc200 { unsigned char unknown[0x80]; Services_1423bc200* services; };
struct Binding_1423bc200 { unsigned char unknown[0x28]; Runtime_1423bc200* runtime; };
extern const char DAT_142f077d0[];

void FUN_1423bc200(const Binding_1423bc200* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f077d0);
}
}   // namespace f4m_1423bc200

// @f4 0x1423bc230
namespace f4m_1423bc230 {
struct Log_1423bc230
{
    virtual ~Log_1423bc230();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc230 { unsigned char unknown[0x20]; Log_1423bc230* log; };
struct Runtime_1423bc230 { unsigned char unknown[0x80]; Services_1423bc230* services; };
struct Binding_1423bc230 { unsigned char unknown[0x28]; Runtime_1423bc230* runtime; };
extern const char DAT_142f07810[];

void FUN_1423bc230(const Binding_1423bc230* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07810);
}
}   // namespace f4m_1423bc230

// @f4 0x1423bc260
namespace f4m_1423bc260 {
struct Log_1423bc260
{
    virtual ~Log_1423bc260();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc260 { unsigned char unknown[0x20]; Log_1423bc260* log; };
struct Runtime_1423bc260 { unsigned char unknown[0x80]; Services_1423bc260* services; };
struct Binding_1423bc260 { unsigned char unknown[0x28]; Runtime_1423bc260* runtime; };
extern const char DAT_142f07bc0[];

void FUN_1423bc260(const Binding_1423bc260* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07bc0);
}
}   // namespace f4m_1423bc260

// @f4 0x1423bc290
namespace f4m_1423bc290 {
struct Log_1423bc290
{
    virtual ~Log_1423bc290();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc290 { unsigned char unknown[0x20]; Log_1423bc290* log; };
struct Runtime_1423bc290 { unsigned char unknown[0x80]; Services_1423bc290* services; };
struct Binding_1423bc290 { unsigned char unknown[0x28]; Runtime_1423bc290* runtime; };
extern const char DAT_142f07c00[];

void FUN_1423bc290(const Binding_1423bc290* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07c00);
}
}   // namespace f4m_1423bc290

// @f4 0x1423bc2c0
namespace f4m_1423bc2c0 {
struct Log_1423bc2c0
{
    virtual ~Log_1423bc2c0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc2c0 { unsigned char unknown[0x20]; Log_1423bc2c0* log; };
struct Runtime_1423bc2c0 { unsigned char unknown[0x80]; Services_1423bc2c0* services; };
struct Binding_1423bc2c0 { unsigned char unknown[0x28]; Runtime_1423bc2c0* runtime; };
extern const char DAT_142f07c40[];

void FUN_1423bc2c0(const Binding_1423bc2c0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07c40);
}
}   // namespace f4m_1423bc2c0

// @f4 0x1423bc2f0
namespace f4m_1423bc2f0 {
struct Log_1423bc2f0
{
    virtual ~Log_1423bc2f0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc2f0 { unsigned char unknown[0x20]; Log_1423bc2f0* log; };
struct Runtime_1423bc2f0 { unsigned char unknown[0x80]; Services_1423bc2f0* services; };
struct Binding_1423bc2f0 { unsigned char unknown[0x28]; Runtime_1423bc2f0* runtime; };
extern const char DAT_142f07c90[];

void FUN_1423bc2f0(const Binding_1423bc2f0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07c90);
}
}   // namespace f4m_1423bc2f0

// @f4 0x1423bc320
namespace f4m_1423bc320 {
extern const char DAT_142f07850[];

// Receives messages at a severity level.
struct MessageSink
{
    virtual ~MessageSink();
    virtual void Post(int level, const char* message);
};

struct SinkOwner
{
    uint8_t pad00[0x20];
    MessageSink* sink;  // 0x20
};

struct SystemContext
{
    uint8_t pad00[0x80];
    SinkOwner* owner;  // 0x80
};

// An empty result handle.
struct ResultHandle
{
    ResultHandle() : object(0) {}

    void* object;
};

struct UnsupportedQuery
{
    uint8_t pad00[0x28];
    SystemContext* context;  // 0x28

    ResultHandle FUN_1423bc320();
};

// Reports that the query is unsupported and returns an empty handle.
ResultHandle UnsupportedQuery::FUN_1423bc320()
{
    ResultHandle result;
    context->owner->sink->Post(2, DAT_142f07850);
    return result;
}
}   // namespace f4m_1423bc320

// @f4 0x1423bc360
namespace f4m_1423bc360 {
struct Log_1423bc360
{
    virtual ~Log_1423bc360();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc360 { unsigned char unknown[0x20]; Log_1423bc360* log; };
struct Runtime_1423bc360 { unsigned char unknown[0x80]; Services_1423bc360* services; };
struct Binding_1423bc360 { unsigned char unknown[0x28]; Runtime_1423bc360* runtime; };
extern const char DAT_142f07850[];

void FUN_1423bc360(const Binding_1423bc360* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07850);
}
}   // namespace f4m_1423bc360

// @f4 0x1423bc390
namespace f4m_1423bc390 {
struct Log_1423bc390
{
    virtual ~Log_1423bc390();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc390 { unsigned char unknown[0x20]; Log_1423bc390* log; };
struct Runtime_1423bc390 { unsigned char unknown[0x80]; Services_1423bc390* services; };
struct Binding_1423bc390 { unsigned char unknown[0x28]; Runtime_1423bc390* runtime; };
extern const char DAT_142f078a0[];

void FUN_1423bc390(const Binding_1423bc390* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f078a0);
}
}   // namespace f4m_1423bc390

// @f4 0x1423bc3c0
namespace f4m_1423bc3c0 {
struct Log_1423bc3c0
{
    virtual ~Log_1423bc3c0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc3c0 { unsigned char unknown[0x20]; Log_1423bc3c0* log; };
struct Runtime_1423bc3c0 { unsigned char unknown[0x80]; Services_1423bc3c0* services; };
struct Binding_1423bc3c0 { unsigned char unknown[0x28]; Runtime_1423bc3c0* runtime; };
extern const char DAT_142f078e8[];

void FUN_1423bc3c0(const Binding_1423bc3c0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f078e8);
}
}   // namespace f4m_1423bc3c0

// @f4 0x1423bc3f0
namespace f4m_1423bc3f0 {
struct Log_1423bc3f0
{
    virtual ~Log_1423bc3f0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc3f0 { unsigned char unknown[0x20]; Log_1423bc3f0* log; };
struct Runtime_1423bc3f0 { unsigned char unknown[0x80]; Services_1423bc3f0* services; };
struct Binding_1423bc3f0 { unsigned char unknown[0x28]; Runtime_1423bc3f0* runtime; };
extern const char DAT_142f076d0[];

void FUN_1423bc3f0(const Binding_1423bc3f0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f076d0);
}
}   // namespace f4m_1423bc3f0

// @f4 0x1423bc420
namespace f4m_1423bc420 {
struct Log_1423bc420
{
    virtual ~Log_1423bc420();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc420 { unsigned char unknown[0x20]; Log_1423bc420* log; };
struct Runtime_1423bc420 { unsigned char unknown[0x80]; Services_1423bc420* services; };
struct Binding_1423bc420 { unsigned char unknown[0x28]; Runtime_1423bc420* runtime; };
extern const char DAT_142f07cd8[];

void FUN_1423bc420(const Binding_1423bc420* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07cd8);
}
}   // namespace f4m_1423bc420

// @f4 0x1423bc450
namespace f4m_1423bc450 {
struct Log_1423bc450
{
    virtual ~Log_1423bc450();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bc450 { unsigned char unknown[0x20]; Log_1423bc450* log; };
struct Runtime_1423bc450 { unsigned char unknown[0x80]; Services_1423bc450* services; };
struct Binding_1423bc450 { unsigned char unknown[0x28]; Runtime_1423bc450* runtime; };
extern const char DAT_142f07d18[];

void FUN_1423bc450(const Binding_1423bc450* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07d18);
}
}   // namespace f4m_1423bc450

// @f4 0x1423bc480
namespace f4m_1423bc480 {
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
extern "C" void* FUN_142166960(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f07fb0;
extern const void* const DAT_142f085e0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class ISimpleTextSelection
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ISimpleTextSelection(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f085e0;
    }
    static Pickable<ISimpleTextSelection> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class ISimpleTextSelection;
}}

namespace Classes { namespace fl_accessibility {
class ISimpleTextSelection;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f07fb0 (TypeInfo "ISimpleTextSelection", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::ISimpleTextSelection> ClassTraits::fl_accessibility::ISimpleTextSelection::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ISimpleTextSelection> ctr(new (mh) ISimpleTextSelection(vm, DAT_142f07fb0));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_accessibility::ISimpleTextSelection> itr(static_cast<InstanceTraits::fl_accessibility::ISimpleTextSelection*>(itrMemory ? FUN_142166960(itrMemory, vm, DAT_142f07fb0) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423bc480

// @f4 0x1423bc560
namespace f4m_1423bc560 {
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
extern const ClassInfo DAT_142f07e90;
extern const void* const DAT_142f08a10[];
extern const void* const DAT_142f08990[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class AccessibilityProperties
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityProperties(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f08a10;
    }
    static Pickable<AccessibilityProperties> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class AccessibilityProperties
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityProperties(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f08990;
    }
};
}}

namespace Classes { namespace fl_accessibility {
class AccessibilityProperties;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f07e90 (TypeInfo "AccessibilityProperties", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::AccessibilityProperties> ClassTraits::fl_accessibility::AccessibilityProperties::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<AccessibilityProperties> ctr(new (mh) AccessibilityProperties(vm, DAT_142f07e90));
    Pickable<InstanceTraits::fl_accessibility::AccessibilityProperties> itr(new (mh) InstanceTraits::fl_accessibility::AccessibilityProperties(vm, DAT_142f07e90));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423bc560

// @f4 0x1423bc640
namespace f4m_1423bc640 {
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
extern const ClassInfo DAT_142f08070;
extern const void* const DAT_142f08640[];
extern const void* const DAT_142f086a0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class Accessibility
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Accessibility(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f08640;
    }
    static Pickable<Accessibility> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class Accessibility;
}}

namespace Classes { namespace fl_accessibility {
class Accessibility
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Accessibility(ClassTraits::fl_accessibility::Accessibility& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f086a0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08070 (TypeInfo "Accessibility", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::Accessibility> ClassTraits::fl_accessibility::Accessibility::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Accessibility> ctr(new (mh) Accessibility(vm, DAT_142f08070));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_accessibility::Accessibility> itr(static_cast<InstanceTraits::fl_accessibility::Accessibility*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f08070) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_accessibility::Accessibility> cl(new (mh) Classes::fl_accessibility::Accessibility(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423bc640

// @f4 0x1423bc730
namespace f4m_1423bc730 {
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
extern "C" void* FUN_142166960(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f08130;
extern const void* const DAT_142f08580[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class ISearchableText
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ISearchableText(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f08580;
    }
    static Pickable<ISearchableText> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class ISearchableText;
}}

namespace Classes { namespace fl_accessibility {
class ISearchableText;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08130 (TypeInfo "ISearchableText", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::ISearchableText> ClassTraits::fl_accessibility::ISearchableText::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ISearchableText> ctr(new (mh) ISearchableText(vm, DAT_142f08130));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_accessibility::ISearchableText> itr(static_cast<InstanceTraits::fl_accessibility::ISearchableText*>(itrMemory ? FUN_142166960(itrMemory, vm, DAT_142f08130) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423bc730

// @f4 0x1423bc810
namespace f4m_1423bc810 {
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
extern const ClassInfo DAT_142f08190;
extern const void* const DAT_142f08890[];
extern const void* const DAT_142f08810[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class AccessibilityImplementation
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityImplementation(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f08890;
    }
    static Pickable<AccessibilityImplementation> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class AccessibilityImplementation
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityImplementation(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f08810;
    }
};
}}

namespace Classes { namespace fl_accessibility {
class AccessibilityImplementation;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08190 (TypeInfo "AccessibilityImplementation", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::AccessibilityImplementation> ClassTraits::fl_accessibility::AccessibilityImplementation::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<AccessibilityImplementation> ctr(new (mh) AccessibilityImplementation(vm, DAT_142f08190));
    Pickable<InstanceTraits::fl_accessibility::AccessibilityImplementation> itr(new (mh) InstanceTraits::fl_accessibility::AccessibilityImplementation(vm, DAT_142f08190));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423bc810

// @f4 0x1423bc8f0
namespace f4m_1423bc8f0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423bc8f0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423bc8f0

// @f4 0x1423bc910
namespace f4m_1423bc910 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423bc910(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423bc910

// @f4 0x1423bc930
namespace f4m_1423bc930 {
// FUN_1423bc930: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423bc930 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423bc930 a_pred);

void FUN_1423bc930(void* a_first, void* a_last, Less_1423bc930 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423bc930

// @f4 0x1423bc940
namespace f4m_1423bc940 {
// FUN_1423bc940: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423bc940 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423bc940 a_pred);

void FUN_1423bc940(void* a_first, void* a_last, Less_1423bc940 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423bc940

// @f4 0x1423bc970
namespace f4m_1423bc970 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08640[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bc970();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bc970()
{
    FUN_142166e80(this);
    vftable = DAT_142f08640;
    return this;
}
}   // namespace f4m_1423bc970

// @f4 0x1423bc9a0
namespace f4m_1423bc9a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f086a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bc9a0();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bc9a0()
{
    FUN_14205f840(this);
    vftable = DAT_142f086a0;
    return this;
}
}   // namespace f4m_1423bc9a0

// @f4 0x1423bc9d0
namespace f4m_1423bc9d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08890[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bc9d0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bc9d0()
{
    FUN_142166e80(this);
    vftable = DAT_142f08890;
    return this;
}
}   // namespace f4m_1423bc9d0

// @f4 0x1423bca00
namespace f4m_1423bca00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08810[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bca00();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bca00()
{
    FUN_142166ee0(this);
    vftable = DAT_142f08810;
    return this;
}
}   // namespace f4m_1423bca00

// @f4 0x1423bca30
namespace f4m_1423bca30 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned int u40;
	unsigned char u44;
};
extern void* DAT_142f08770[];
void FUN_142166f40(Object* apThis);

Object* FUN_1423bca30(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f08770;
	apThis->u40 = 0;
	apThis->u44 = 0;
	return apThis;
}
}   // namespace f4m_1423bca30

// @f4 0x1423bca60
namespace f4m_1423bca60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08a10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bca60();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bca60()
{
    FUN_142166e80(this);
    vftable = DAT_142f08a10;
    return this;
}
}   // namespace f4m_1423bca60

// @f4 0x1423bca90
namespace f4m_1423bca90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08990[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bca90();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bca90()
{
    FUN_142166ee0(this);
    vftable = DAT_142f08990;
    return this;
}
}   // namespace f4m_1423bca90

// @f4 0x1423bcac0
namespace f4m_1423bcac0 {
extern "C" void FUN_142166f40(void* self);
extern "C" void* DAT_142f088f0;

struct Cls_1423bcac0 {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
    uint8_t unk30[0x10];
    void* unk40;
    uint8_t unk48;
    uint8_t unk49[7];
    void* unk50;
    uint8_t unk58;
    uint8_t unk59[7];
    void* unk60;
    uint8_t unk68;
};

struct RefCounted_1423bcac0 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

static inline void IncRef_1423bcac0(RefCounted_1423bcac0* r)
{
    ++r->refCount;
}

extern "C" Cls_1423bcac0* FUN_1423bcac0(Cls_1423bcac0* self)
{
    FUN_142166f40(self);
    self->vtable = &DAT_142f088f0;

    void* a = self->unk28;
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x80);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x10);
    void* d = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c) + 0x208);
    RefCounted_1423bcac0* r1 = reinterpret_cast<RefCounted_1423bcac0*>(reinterpret_cast<uint8_t*>(d) + 0x40);
    self->unk40 = r1;
    IncRef_1423bcac0(r1);
    self->unk48 = 0;

    void* a2 = self->unk28;
    void* b2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a2) + 0x80);
    void* c2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b2) + 0x10);
    void* d2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c2) + 0x208);
    RefCounted_1423bcac0* r2 = reinterpret_cast<RefCounted_1423bcac0*>(reinterpret_cast<uint8_t*>(d2) + 0x40);
    self->unk50 = r2;
    IncRef_1423bcac0(r2);
    self->unk58 = 0;

    void* a3 = self->unk28;
    void* b3 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a3) + 0x80);
    void* c3 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b3) + 0x10);
    void* d3 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c3) + 0x208);
    RefCounted_1423bcac0* r3 = reinterpret_cast<RefCounted_1423bcac0*>(reinterpret_cast<uint8_t*>(d3) + 0x40);
    self->unk60 = r3;
    IncRef_1423bcac0(r3);
    self->unk68 = 0;

    return self;
}
}   // namespace f4m_1423bcac0

// @f4 0x1423bcb50
namespace f4m_1423bcb50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08580[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bcb50();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bcb50()
{
    FUN_142166e80(this);
    vftable = DAT_142f08580;
    return this;
}
}   // namespace f4m_1423bcb50

// @f4 0x1423bcb80
namespace f4m_1423bcb80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f085e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423bcb80();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423bcb80()
{
    FUN_142166e80(this);
    vftable = DAT_142f085e0;
    return this;
}
}   // namespace f4m_1423bcb80

// @f4 0x1423bcbb0
namespace f4m_1423bcbb0 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423bcbb0(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423bcbb0

// @f4 0x1423bcc20
namespace f4m_1423bcc20 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423bcc20(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423bcc20

// @f4 0x1423bcca0
namespace f4m_1423bcca0 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423bcca0(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423bcca0

// @f4 0x1423bcd10
namespace f4m_1423bcd10 {
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_14206c290(void* self);

struct Cls_1423bcd10 {
    uint8_t unk00[0x40];
    void* ptr40;
    uint8_t unk48[0x8];
    void* ptr50;
    uint8_t unk58[0x8];
    void* ptr60;
};

extern "C" void FUN_1423bcd10(Cls_1423bcd10* self)
{
    void* p60 = self->ptr60;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p60) + 0x18) == 0) {
        FUN_1421aca00(p60);
    }
    void* p50 = self->ptr50;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p50) + 0x18) == 0) {
        FUN_1421aca00(p50);
    }
    void* p40 = self->ptr40;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p40) + 0x18) == 0) {
        FUN_1421aca00(p40);
    }
    FUN_14206c290(self);
}
}   // namespace f4m_1423bcd10

// @f4 0x1423bcd50
namespace f4m_1423bcd50 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423bcd50(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423bcd50

// @f4 0x1423bcdb0
namespace f4m_1423bcdb0 {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void FUN_1420c6790(GcObject* object);

struct ScriptObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
    uint32_t objectFlags;
    uint64_t objectData28;
    uint64_t objectData30;
    uint64_t propertyData38;
    uint64_t propertyData40;
    uint64_t propertyData48;
    uint64_t propertyData50;
    uint64_t propertyData58;
    uint64_t propertyData60;
    uint64_t propertyData68;
    uint64_t propertyData70;
    uint64_t propertyData78;
    uint64_t propertyData80;
    uintptr_t objectLink;
    uintptr_t ownerLink;
    uint64_t memberData98;
    uint64_t memberDataA0;
    void* memberStorage;
    uint64_t memberStorageSize;
    uint64_t objectDataB8;
    uint64_t objectDataC0;
    uintptr_t retainedObject;

    void FUN_1423bcdb0();
};

void FUN_14206e3c0(ScriptObject* object);

void ScriptObject::FUN_1423bcdb0()
{
    const uintptr_t taggedObject = retainedObject;
    if (taggedObject)
    {
        if (taggedObject & 1)
        {
            retainedObject = taggedObject - 1;
            return FUN_14206e3c0(this);
        }

        GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
        const uint32_t state = object->referenceState;
        const uint32_t referenceCountMask = 0x3fffff;
        if (state & referenceCountMask)
        {
            object->referenceState = state - 1;
            FUN_1420c6790(object);
        }
    }

    return FUN_14206e3c0(this);
}
}   // namespace f4m_1423bcdb0

// @f4 0x1423bce10
namespace f4m_1423bce10 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423bce10(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bce10

// @f4 0x1423bce80
namespace f4m_1423bce80 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206bcd0(void* apThis);

void* FUN_1423bce80(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bce80

// @f4 0x1423bcec0
namespace f4m_1423bcec0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423bcec0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bcec0

// @f4 0x1423bcf30
namespace f4m_1423bcf30 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bcf30(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bcf30

// @f4 0x1423bcf70
namespace f4m_1423bcf70 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423bcf70(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bcf70

// @f4 0x1423bcfb0
namespace f4m_1423bcfb0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423bcfb0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bcfb0
