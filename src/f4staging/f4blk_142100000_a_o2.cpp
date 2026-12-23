// src/f4staging/f4blk_142100000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14210a100
namespace f4m_14210a100 {
class Allocator_14210a100
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_14210a100* DAT_146577eb0;
inline Allocator_14210a100& GetAllocator_14210a100() { return *DAT_146577eb0; }

namespace Scaleform {

class WeakPtrProxy
{
public:
    int32_t RefCount;
    void Release()
    {
        if (--RefCount == 0)
            GetAllocator_14210a100().Free(this);
    }
};

class RefCountWeakSupportImpl
{
public:
    virtual ~RefCountWeakSupportImpl();
    WeakPtrProxy* CreateWeakProxy() const;
};

namespace GFx {

class InteractiveObject : public RefCountWeakSupportImpl
{
};

template <class T>
class WeakPtr
{
public:
    WeakPtr& operator=(const WeakPtr& other)
    {
        if (other.pProxy)
            other.pProxy->RefCount++;
        if (pProxy)
            pProxy->Release();
        pProxy = other.pProxy;
        return *this;
    }
    void Assign(WeakPtrProxy* proxy)
    {
        if (pProxy)
            pProxy->Release();
        pProxy = proxy;
    }

    WeakPtrProxy* pProxy;
};

class MouseState
{
public:
    void SetTopmostEntity(InteractiveObject* pch);

    WeakPtr<InteractiveObject> TopmostEntity;
    WeakPtr<InteractiveObject> PrevTopmostEntity;
    WeakPtr<InteractiveObject> ActiveEntity;
    char pad18[0x34];
    bool TopmostEntityIsNull : 1;
    bool PrevTopmostEntityWasNull : 1;
    bool MouseInsideEntityLast : 1;
    bool MouseMoved : 1;
    bool Activated : 1;
};

// src: PC_PDB_2019 0x14210a100
void MouseState::SetTopmostEntity(InteractiveObject* pch)
{
    PrevTopmostEntity = TopmostEntity;
    PrevTopmostEntityWasNull = TopmostEntityIsNull;
    if (pch)
        TopmostEntity.Assign(pch->CreateWeakProxy());
    else
        TopmostEntity.Assign(0);
    TopmostEntityIsNull = !pch;
}

}
}
}   // namespace f4m_14210a100

// @f4 0x14210a1d0
namespace f4m_14210a1d0 {
struct Obj {
    char m_pad_0x0[0x2228];
    void* m_value;
};

void FUN_14210a1d0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14210a1d0

// @f4 0x14210a1e0
namespace f4m_14210a1e0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    Base* m_obj;
};

void FUN_14210a1e0(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14210a1e0

// @f4 0x14210a1f0
namespace f4m_14210a1f0 {
class FUN_14210a1f0_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();    virtual void* Handle(void* a, void* b, void* c, void* d); // 0x198
};

// Reasoned: forwards to the object at 0x18.
struct FUN_14210a1f0_Forwarder
{
    void* FUN_14210a1f0(void* a, void* b, void* c, void* d);

    uint8_t         unk00[0x18];
    FUN_14210a1f0_Target* target; // 0x18
};

void* FUN_14210a1f0_Forwarder::FUN_14210a1f0(void* a, void* b, void* c, void* d)
{
    return target->Handle(a, b, c, d);
}
}   // namespace f4m_14210a1f0

// @f4 0x14210a200
namespace f4m_14210a200 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    Base* m_obj;
};

void FUN_14210a200(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14210a200

// @f4 0x14210a210
namespace f4m_14210a210 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2F80Mask4(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[3040] |= 0x4;
    } else {
        fields[3040] &= ~0x4;
    }
}
}   // namespace f4m_14210a210

// @f4 0x14210a230
namespace f4m_14210a230 {
struct FUN_14210a230_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

struct FUN_14210a230_Dst {
    uint8_t unk00[0x50];
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
};

extern "C" void FUN_14210a230(FUN_14210a230_Dst* self, FUN_14210a230_Src* src)
{
    self->unk50 = src->unk00;
    self->unk54 = src->unk04;
    self->unk58 = src->unk08;
    self->unk5c = src->unk0c;
    self->unk60 = src->unk10;
    self->unk64 = src->unk14;
    self->unk68 = src->unk18;
    self->unk6c = src->unk1c;
    self->unk70 = src->unk20;
    self->unk74 = src->unk24;
    self->unk78 = src->unk28;
    self->unk7c = src->unk2c;
}
}   // namespace f4m_14210a230

// @f4 0x14210a280
namespace f4m_14210a280 {
// The state a snapshot hands to the handler.  src: reasoned name
struct Snapshot {
    int32_t p00;
    int32_t p04;
    int32_t p08;
    int32_t p0C;
    int32_t p10;
    int32_t p14;
    int32_t p18;
    int32_t p1C;
    int32_t p20;
    int32_t p24;
    int32_t serial;
    float p2C;
    float p30;

    Snapshot() {}

    Snapshot& operator=(const Snapshot& other)
    {
        p00 = other.p00;
        p04 = other.p04;
        p08 = other.p08;
        p0C = other.p0C;
        p10 = other.p10;
        p14 = other.p14;
        serial = other.serial;
        p18 = other.p18;
        p1C = other.p1C;
        p20 = other.p20;
        p24 = other.p24;
        p2C = other.p2C;
        p30 = other.p30;
        return *this;
    }
};

class SnapshotSource {
public:
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void slot50();
    virtual void slot58();
    virtual void takeSnapshot(const Snapshot& snapshot);
    void update(uint32_t value);

    uint8_t padding[0x98];
    Snapshot snapshot;
    uint8_t padding2[0x18];
    uint32_t pEC;
};

// Records the new value, snapshots the state and hands it to the handler.  src: reasoned name
void SnapshotSource::update(uint32_t value)
{
    this->pEC = value;
    Snapshot copy;
    copy = snapshot;
    ++snapshot.serial;
    takeSnapshot(copy);
}
}   // namespace f4m_14210a280

// @f4 0x14210a330
namespace f4m_14210a330 {
extern "C" void FUN_14210a330(void* self, void* arg)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    void** vtbl = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn80)(void*, void*);
    void* result = reinterpret_cast<Fn80>(vtbl[0x10])(obj, nullptr);
    if (result != nullptr) {
        void** rvtbl = *reinterpret_cast<void***>(result);
        typedef void (__fastcall *Fn50)(void*, void*);
        reinterpret_cast<Fn50>(rvtbl[0x0a])(result, arg);
    }
}
}   // namespace f4m_14210a330

// @f4 0x14210a370
namespace f4m_14210a370 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::SetViewScaleMode (line 1308)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Viewport.h (Viewport), Src/GFx/GFx_Event.h (Event, ClippingEvent)
// src: PC_PDB_2019 0x14210a370
namespace Scaleform {
namespace GFx {

namespace Movie {
enum ScaleModeType
{
    SM_NoScale = 0,
    SM_ShowAll = 1
};
}
using Movie::ScaleModeType;
using Movie::SM_NoScale;

struct Viewport
{
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft, ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
    float    Scale[2];

    Viewport() {}
    Viewport(const Viewport& o)
    {
        BufferWidth = o.BufferWidth; BufferHeight = o.BufferHeight;
        Left = o.Left; Top = o.Top;
        Width = o.Width; Height = o.Height;
        Flags = o.Flags;
        ScissorLeft = o.ScissorLeft; ScissorTop = o.ScissorTop;
        ScissorWidth = o.ScissorWidth;
        Scale[0] = o.Scale[0]; Scale[1] = o.Scale[1];
        ScissorHeight = o.ScissorHeight;
    }
};

class Event
{
public:
    enum EventType
    {
        EnableClipping = 0x18,
        DisableClipping = 0x19
    };
    Event(EventType t) : Type(t), Flag(0) {}
    EventType     Type;
    unsigned char Flag;
};

class ClippingEvent : public Event
{
public:
    ClippingEvent(EventType eventType) : Event(eventType) {}
};

class MovieImpl;

class UserEventHandler
{
public:
    virtual void vf0();
    virtual void HandleEvent(MovieImpl* pmovie, const Event& event);
};

class MovieImpl
{
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void SetViewport(const Viewport& vp);
    void SetViewScaleMode(ScaleModeType scaleMode);

    unsigned char     pad00[0xa0 - 8];
    Viewport          mViewport;
    unsigned char     pad01[0xe8 - 0xa0 - sizeof(Viewport)];
    ScaleModeType     ViewScaleMode;
    unsigned char     pad02[0x228 - 0xec];
    UserEventHandler* pUserEventHandler;
};


void MovieImpl::SetViewScaleMode(ScaleModeType scaleMode)
{
    if (pUserEventHandler)
    {
        pUserEventHandler->HandleEvent(this, ClippingEvent(scaleMode == SM_NoScale ? Event::DisableClipping : Event::EnableClipping));
    }
    ViewScaleMode = scaleMode;
    Viewport v(mViewport);
    ++mViewport.Flags;
    SetViewport(v);
}

}
}
}   // namespace f4m_14210a370

// @f4 0x14210a460
namespace f4m_14210a460 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::SetViewport
// src: PC_PDB_2019 0x14210a460

extern "C" int memcmp(const void*, const void*, size_t);

namespace Scaleform { namespace Render {

struct Viewport
{
    int   BufferWidth, BufferHeight;
    int   Left, Top, Width, Height;
    int   ScissorLeft, ScissorTop, ScissorWidth, ScissorHeight;
    unsigned Flags;
};

template<typename T>
struct Rect
{
    T x1, y1, x2, y2;
    Rect() {}
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) {}
    bool operator == (const Rect& r) const
    {
        return x1 == r.x1 && x2 == r.x2 && y1 == r.y1 && y2 == r.y2;
    }
    bool operator != (const Rect& r) const { return !(*this == r); }
};
typedef Rect<float> RectF;

struct Matrix2x4F { float M[2][4]; };
struct Color { unsigned Raw; };

class TreeNode
{
public:
    void FUN_1421cf310(const Matrix2x4F& m);
    void SetMatrix(const Matrix2x4F& m) { FUN_1421cf310(m); }
};

class TreeRoot : public TreeNode
{
public:
    void FUN_1421cfa00(const Viewport& vp);
    void FUN_142109090(const Color& c);
    void SetViewport(const Viewport& vp) { FUN_1421cfa00(vp); }
    void SetBackgroundColor(const Color& c) { FUN_142109090(c); }
};

}}

namespace Scaleform { namespace GFx {

struct Viewport : public Render::Viewport
{
    float Scale, AspectRatio;
};

class ASMovieRootBase
{
public:
    virtual void FUN_s0();
    virtual void FUN_s1();
    virtual void FUN_s2();
    virtual void FUN_s3();
    virtual void FUN_s4();
    virtual void FUN_s5();
    virtual void FUN_s6();
    virtual void FUN_s7();
    virtual void FUN_s8();
    virtual void FUN_s9();
    virtual void FUN_s10();
    virtual void FUN_s11();
    virtual void FUN_s12();
    virtual void FUN_s13();
    virtual void FUN_s14();
    virtual void FUN_s15();
    virtual void FUN_s16();
    virtual void FUN_s17();
    virtual void FUN_s18();
    virtual void NotifyOnResize();
};

template<unsigned mask> inline void G_SetFlag(unsigned& flags, bool value)
{
    if(value)
        flags |= mask;
    else
        flags &= ~mask;
}

class MovieImpl
{
public:
    enum { SM_NoScale = 0, SM_ShowAll = 1, SM_ExactFit = 2, SM_NoBorder = 3 };
    virtual void SetViewport(const Viewport& viewDesc);
    void FUN_14210c1b0();
    void UpdateViewport() { FUN_14210c1b0(); }

    char                  pad0[0x10];
    ASMovieRootBase*      pASMovieRoot;
    char                  pad1[0x68];
    Render::TreeRoot*     pRenderRoot;
    char                  pad2[0x10];
    Viewport              mViewport;
    float                 PixelScale;
    float                 ViewScaleX, ViewScaleY, ViewOffsetX, ViewOffsetY;
    int                   ViewScaleMode;
    int                   ViewAlignment;
    Render::RectF         VisibleFrameRect;
    char                  pad3[0x10];
    Render::Matrix2x4F    ViewportMatrix;
    char                  pad4[0x2098];
    Render::Color         BackgroundColor;
    char                  pad5[0xdb4];
    unsigned              Flags;
};

void MovieImpl::SetViewport(const Viewport& viewDesc)
{
    if(memcmp(&viewDesc, &mViewport, sizeof(mViewport)) == 0)
        return;

    int   prevLeft = mViewport.Left;
    int   prevTop = mViewport.Top;
    int   prevWidth = mViewport.Width;
    int   prevHeight = mViewport.Height;
    float prevScale = mViewport.Scale;
    float prevRatio = mViewport.AspectRatio;

    G_SetFlag<1>(Flags, true);
    mViewport = viewDesc;

    Render::RectF prevVisRect = VisibleFrameRect;
    UpdateViewport();

    if(prevVisRect != VisibleFrameRect ||
        (ViewScaleMode == SM_NoScale &&
            (prevWidth != mViewport.Width || prevHeight != mViewport.Height ||
             prevLeft != mViewport.Left || prevTop != mViewport.Top ||
             prevScale != mViewport.Scale || prevRatio != mViewport.AspectRatio)) ||
        (ViewScaleMode != SM_ExactFit &&
            (prevWidth != mViewport.Width ||
             prevHeight != mViewport.Height || prevRatio != mViewport.AspectRatio)))
    {
        pASMovieRoot->NotifyOnResize();
    }
    pRenderRoot->SetViewport(mViewport);
    pRenderRoot->SetBackgroundColor(BackgroundColor);
    pRenderRoot->SetMatrix(ViewportMatrix);
}

}}
}   // namespace f4m_14210a460

// @f4 0x14210a6b0
namespace f4m_14210a6b0 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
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
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x1d0
};

// An object with an optional part at +0x50.  src: reasoned name
struct Owner {
    char unknown000[0x50];
    Part* part;

    void FUN_14210a6b0(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_14210a6b0(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_14210a6b0

// @f4 0x14210a6d0
namespace f4m_14210a6d0 {
struct Object;

struct Object
{
	float f0;
	char pad04[0x4];
	float f8;
};



void FUN_14210a6d0(Object* apThis, float afArg1)
{
	apThis->f8 = afArg1 + apThis->f0;
}
}   // namespace f4m_14210a6d0

// @f4 0x14210a6e0
namespace f4m_14210a6e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x2fe0];
    unsigned char m2fe0; // +0x2fe0
};

void FUN_142140f40(void*);

void FUN_14210a6e0(Object* apArg1)
{
    FUN_142140f40(&apArg1->m2fe0);
}
}   // namespace f4m_14210a6e0

// @f4 0x14210a6f0
namespace f4m_14210a6f0 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
};

struct Object
{
    uint8_t unknown000[0x2928];
    Element** elements;
    uint64_t count;
};

void FUN_1421088e0(Element*** array, Element*** begin, uint32_t flags);

void FUN_14210a6f0(Object* object)
{
    uint64_t count = object->count;
    for (uint64_t index = 0; index < count; ++index)
        object->elements[index]->unknown020();
    FUN_1421088e0(&object->elements, &object->elements, 0);
}
}   // namespace f4m_14210a6f0

// @f4 0x14210a750
namespace f4m_14210a750 {
struct Handler_14210a750 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual bool Process(void* owner, void* arg);
};

void FUN_14210ec90(Handler_14210a750* h);

struct Owner_14210a750 {
    char pad[0x2928];
    Handler_14210a750** handlers;
    uint64_t count;

    void FUN_14210a750(void* arg);
};

void Owner_14210a750::FUN_14210a750(void* arg)
{
    uint64_t n = count;
    for (uint64_t i = 0; i < n; ++i) {
        if (handlers[i]->Process(this, arg)) {
            Handler_14210a750* h = handlers[i];
            Handler_14210a750** slot = &handlers[i];
            if (h)
                FUN_14210ec90(h);
            *slot = 0;
        }
    }
}
}   // namespace f4m_14210a750

// @f4 0x14210a800
namespace f4m_14210a800 {
uint32_t FUN_14210a800(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2)) * 8) + 0x28c8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2)) * 8) + 0x28d0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 2)) * 8) + 0x28f4) = 0xffffffffu;
    return 0;
}
}   // namespace f4m_14210a800

// @f4 0x14210a830
namespace f4m_14210a830 {
void FUN_14210a830(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28c8);
    if (!(value1 != arg2)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x28f4) = 0xffffffffu;
        *reinterpret_cast<uint64_t*>(arg1 + 0x28c8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x28d0) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_14210a830

// @f4 0x14210a860
namespace f4m_14210a860 {
// FUN_14210a860: calls virtual function 11 of the object held at +0x18.
// src: reasoned (name unknown)
class Inner_14210a860 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();  // 58
};

struct Object_14210a860 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner_14210a860* inner;  // 18

    void FUN_14210a860();
};

void Object_14210a860::FUN_14210a860()
{
    inner->Unk0B();
}
}   // namespace f4m_14210a860

// @f4 0x14210a870
namespace f4m_14210a870 {
// Swap the two bytes of a 16-bit value (endian conversion).
uint32_t FUN_14210a870(uint16_t value) {
    return (uint16_t)((value << 8) | (value >> 8));
}
}   // namespace f4m_14210a870

// @f4 0x14210ab00
namespace f4m_14210ab00 {
struct StringNode_14210ab00 {
    uint64_t header;
    volatile long refCount;
    char text[4];
};

struct StringRef_14210ab00 {
    uintptr_t tagged;
    StringNode_14210ab00* Node() const { return (StringNode_14210ab00*)(tagged & ~(uintptr_t)3); }
};

struct Allocator_14210ab00 {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void Free(void* block);
};

extern Allocator_14210ab00* DAT_146577eb0;

struct String_14210ab00 {
    uintptr_t tagged;
};

struct Value_14210ab00 {
    uint64_t pad00;
    uint32_t flags;
    uint32_t pad0c;
    void* object;
};

StringRef_14210ab00* FUN_14210a880(Value_14210ab00* value, StringRef_14210ab00* out, void* context);
void FUN_14211d2f0(String_14210ab00* out, const char* text, intptr_t length);
void FUN_14210fff0(String_14210ab00* out, void* context, void* object);

// src: reasoned
String_14210ab00* FUN_14210ab00(Value_14210ab00* self, String_14210ab00* result, void* context) {
    if ((self->flags & 0x8f) != 7) {
        StringRef_14210ab00 temp;
        FUN_14211d2f0(result, FUN_14210a880(self, &temp, context)->Node()->text, -1);
        StringNode_14210ab00* node = temp.Node();
        long previous = _InterlockedExchangeAdd(&node->refCount, -1);
        uint32_t newCount = (uint32_t)(previous - 1);
        if (newCount == 0) DAT_146577eb0->Free(node);
    } else {
        FUN_14210fff0(result, context, self->object);
    }
    return result;
}
}   // namespace f4m_14210ab00
