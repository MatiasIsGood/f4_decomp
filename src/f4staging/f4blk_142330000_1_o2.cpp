// src/f4staging/f4blk_142330000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <new>

// @f4 0x142331040
namespace f4m_142331040 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142331040(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_14210ebf0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_14210ec90(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142331040

// @f4 0x142331080
namespace f4m_142331080 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142331080(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_142331080(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142331080

// @f4 0x1423310c0
namespace f4m_1423310c0 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423310c0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1423310c0(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1423310c0

// @f4 0x142331100
namespace f4m_142331100 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142331100(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142331100(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142331100

// @f4 0x1423311a0
namespace f4m_1423311a0 {
class DispatchInterface1423311a0_4b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1423311a0_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14210ec90(uint64_t);
uint64_t FUN_14210ebf0(uint64_t);

struct ObservedLayout2 {
    uint64_t field0;
    uint64_t field8;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
};

uint64_t FUN_1423311a0(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint64_t value131 = typed2->field0;
    if (!(value131 == 0)) {
        FUN_14210ebf0(value131);
    }
    const uint64_t value291 = typed1->field0;
    if (!(value291 == 0)) {
        FUN_14210ec90(value291);
    }
    const uint64_t value421 = typed2->field0;
    typed1->field0 = value421;
    const uint64_t value481 = typed2->field8;
    if (!(value481 == 0)) {
        const uint64_t value571 = *reinterpret_cast<const uint64_t*>(value481);
        reinterpret_cast<DispatchInterface1423311a0_3c*>(value481)->Invoke();
    }
    const uint64_t value631 = typed1->field8;
    if (!(value631 == 0)) {
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value631);
        reinterpret_cast<DispatchInterface1423311a0_4b*>(value631)->Invoke();
    }
    const uint64_t value781 = typed2->field8;
    typed1->field8 = value781;
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace f4m_1423311a0

// @f4 0x142331310
namespace f4m_142331310 {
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
void FUN_14210ead0(void* apThis);

void* FUN_142331310(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142331310

// @f4 0x142331350
namespace f4m_142331350 {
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
void FUN_14210ead0(void* apThis);

void* FUN_142331350(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142331350

// @f4 0x142331390
namespace f4m_142331390 {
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
void FUN_14210eae0(void* apThis);

void* FUN_142331390(void* apThis, unsigned int auiFlags)
{
	FUN_14210eae0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142331390

// @f4 0x1423313d0
namespace f4m_1423313d0 {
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
void FUN_14210eae0(void* apThis);

void* FUN_1423313d0(void* apThis, unsigned int auiFlags)
{
	FUN_14210eae0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423313d0

// @f4 0x142331410
namespace f4m_142331410 {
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
void FUN_142147f80(void* apThis);

void* FUN_142331410(void* apThis, unsigned int auiFlags)
{
	FUN_142147f80(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142331410

// @f4 0x142331450
namespace f4m_142331450 {
void FUN_140003110(void *object);

extern void *DAT_142eeb0a8;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142331450(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eeb0a8;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142331450

// @f4 0x142331480
namespace f4m_142331480 {
extern void* DAT_142eeb0a8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142331480(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeb0a8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142331480

// @f4 0x1423314b0
namespace f4m_1423314b0 {
extern void* DAT_142eeb158[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1423314b0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeb158;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423314b0

// @f4 0x1423314e0
namespace f4m_1423314e0 {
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
void FUN_14210ead0(void* apThis);

void* FUN_1423314e0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423314e0

// @f4 0x142331540
namespace f4m_142331540 {
struct NiPoint3 { float x, y, z;
  NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct Node_142331540
{
    void* p00;
    void* p08;
    NiPoint3 pts[4];
};
struct Pool_142331540
{
    Node_142331540* FUN_142335c50() throw();
    Node_142331540* FUN_142331540(const Node_142331540* src);
};
Node_142331540* Pool_142331540::FUN_142331540(const Node_142331540* src)
{
    Node_142331540* node = FUN_142335c50();
    *node = *src;
    return node;
}
}   // namespace f4m_142331540

// @f4 0x1423316a0
namespace f4m_1423316a0 {
struct FUN_1423316a0_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

class FUN_1423316a0_Heap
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
    virtual void Unk00B();    virtual void Free(FUN_1423316a0_Object* object); // 0x60
};

extern FUN_1423316a0_Heap* DAT_146577eb0;

// Reasoned: drops a reference to the object held in a tagged pointer; frees it at zero.
struct FUN_1423316a0_Owner
{
    void FUN_1423316a0(uintptr_t* handle);
};

void FUN_1423316a0_Owner::FUN_1423316a0(uintptr_t* handle)
{
    FUN_1423316a0_Object* object = (FUN_1423316a0_Object*)(*handle & ~(uintptr_t)3);
    if (_InterlockedDecrement(&object->refCount) == 0)
        DAT_146577eb0->Free(object);
}
}   // namespace f4m_1423316a0

// @f4 0x1423316c0
namespace f4m_1423316c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp, HAL::BeginDisplay (no checkState branch in the game)
// src: PC_PDB_2019 0x1423316c0

namespace Scaleform {

typedef unsigned long long UPInt;
typedef unsigned long UInt32;

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace Render {

class Color
{
public:
    UInt32 Raw;
    inline Color() {}
    inline Color(const Color &c) { Raw = c.Raw; }
    inline const Color& operator = (const Color &c) { Raw = c.Raw; return *this; }
};

class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
    Viewport() {}
    Viewport(const Viewport& src)
    {
        BufferWidth = src.BufferWidth; BufferHeight = src.BufferHeight;
        Left = src.Left; Top = src.Top; Width = src.Width; Height = src.Height; Flags = src.Flags;
        ScissorLeft = src.ScissorLeft; ScissorTop = src.ScissorTop; ScissorWidth = src.ScissorWidth; ScissorHeight = src.ScissorHeight;
    }
};

class BeginDisplayData : public ListNode<BeginDisplayData>
{
public:
    BeginDisplayData() { }
    BeginDisplayData( const Color & bgcol, const Viewport & vpin) :
    BackgroundColor(bgcol), VP(vpin) {}
    Color       BackgroundColor;
    Viewport    VP;
};

}

template<class T>
class ConstructorPOD
{
public:
    static void Construct(void *) {}
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
};

template<class T, int SID = 2> struct AllocatorLH_POD : ConstructorPOD<T> {};

template<class T, int PageSize, class Allocator> class ListAllocBase
{
public:
    T* Alloc(const T& v)
    {
        T* ret = allocate();
        Allocator::Construct(ret, v);
        return ret;
    }
    void* FirstPage;
    void* LastPage;
    unsigned NumElementsInPage;
    void* FirstEmptySlot;
    void* pHeapOrPtr;
private:
    T* allocate();
};

template<class T, int PageSize = 127, int SID = 2>
class ListAllocLH_POD : public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};

namespace Render {

class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual ~Interface() {}
    };
    RenderQueueItem(Interface* i, void* data) : pImpl(i), Data(data) { }
    RenderQueueItem(const RenderQueueItem& other) : pImpl(other.pImpl), Data(other.Data) { }
    Interface* pImpl;
    void*      Data;
};

extern RenderQueueItem::Interface DAT_143872cb8;

enum { HS_InFrame = 0x2, HS_InScene = 0x4 };

class HAL
{
public:
    virtual ~HAL();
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
    virtual void beginDisplay(BeginDisplayData* data);
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void Draw(const RenderQueueItem& item);
    inline void Draw(RenderQueueItem::Interface* i, void* data = 0)
    {
        Draw(RenderQueueItem(i, data));
    }

    void BeginDisplay(Color backgroundColor, const Viewport& vpin);

    char pad0[8];
    unsigned int HALState;
    char pad1[0x2b0 - 0x14];
    ListAllocLH_POD<BeginDisplayData, 127, 2> BeginDisplayDataList;
};

void HAL::BeginDisplay(Color backgroundColor, const Viewport& vpin)
{
    if (!(HALState & HS_InFrame))
        return;

    BeginDisplayData entry(backgroundColor, vpin);
    BeginDisplayData* data = BeginDisplayDataList.Alloc(entry);

    if ( !(HALState & HS_InScene) )
        beginDisplay(data);
    else
        Draw(&DAT_143872cb8, data);
}

}}
}   // namespace f4m_1423316c0

// @f4 0x142331810
namespace f4m_142331810 {
struct ProfileScope_142331810
{
    uint64_t unk00;                     
};

struct SubObject_142331810
{
    void** vtable;                      
};

struct RenderObject_142331810
{
    void** vtable;                      
    uint64_t unk08;                     
    uint32_t flags;                     
};

void* FUN_142122cc0(ProfileScope_142331810* scope, const char* name);
void FUN_14232f8b0(void* target);

bool FUN_142331810(RenderObject_142331810* object)
{
    uint32_t flags = object->flags;
    if ((flags & 1) == 0)
        return false;
    if ((flags & 0x2000) != 0)
        return false;

    SubObject_142331810* frame = ((SubObject_142331810* (*)(RenderObject_142331810*, int))object->vtable[0x1e0 / 8])(object, 1);
    void** frameVtable = frame->vtable;

    ProfileScope_142331810 scope;
    void* marker = FUN_142122cc0(&scope, "Scaleform::Render::HAL::BeginFrame");
    ((void (*)(SubObject_142331810*, void*))frameVtable[0x10 / 8])(frame, marker);

    object->flags |= 2;

    SubObject_142331810* display = ((SubObject_142331810* (*)(RenderObject_142331810*))object->vtable[0x208 / 8])(object);
    if (display != 0)
    {
        SubObject_142331810* next = ((SubObject_142331810* (*)(RenderObject_142331810*))object->vtable[0x208 / 8])(object);
        ((void (*)(SubObject_142331810*))next->vtable[8 / 8])(next);
    }

    void* handle = ((void* (*)(RenderObject_142331810*))object->vtable[0x200 / 8])(object);
    FUN_14232f8b0(handle);

    SubObject_142331810* stage = ((SubObject_142331810* (*)(RenderObject_142331810*))object->vtable[0x1f0 / 8])(object);
    ((void (*)(SubObject_142331810*))stage->vtable[0x18 / 8])(stage);

    SubObject_142331810* context = ((SubObject_142331810* (*)(RenderObject_142331810*))object->vtable[0x1e8 / 8])(object);
    ((void (*)(SubObject_142331810*))context->vtable[0x48 / 8])(context);

    SubObject_142331810* tail = ((SubObject_142331810* (*)(RenderObject_142331810*))object->vtable[0x98 / 8])(object);
    ((void (*)(SubObject_142331810*))tail->vtable[0x18 / 8])(tail);

    return true;
}
}   // namespace f4m_142331810

// @f4 0x142331900
#pragma push_macro("VPAD10")
namespace f4m_142331900 {
// src: PC_PDB_2019 0x142331900

namespace Scaleform {

class String {
public:
    String(const char* pdata);
    void* pData;
};

namespace Render {

enum BlendMode {};

class RenderEvent {
public:
    virtual void v0();
    virtual void v1();
    virtual void Begin(const String& name); // +0x10 (2)
};

class Events {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void BeginFrame(); // +0x58 (11)
};

#define VPAD10(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3(); virtual void v##n##_4(); virtual void v##n##_5(); virtual void v##n##_6(); virtual void v##n##_7(); virtual void v##n##_8(); virtual void v##n##_9()

class HAL {
public:
    virtual ~HAL();
    VPAD10(a); VPAD10(b); VPAD10(c); VPAD10(d);
    virtual void v_148(bool); // +0x148 (41)
    VPAD10(e);
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual RenderEvent* GetEvent(int id); // +0x1e0 (60)
    virtual Events* GetEvents();           // +0x1e8 (61)
    VPAD10(f);
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77();
    virtual void v_270(int, bool);         // +0x270 (78)
    virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v_2a0(int);               // +0x2a0 (84)

    uint64_t f08;                          // +0x08
    unsigned int HALState;                 // +0x10
    uint32_t pad14;                        // +0x14
    uint64_t f18[(0x220 - 0x18) / 8];
    uint32_t f220;                         // +0x220
    uint16_t pad224;
    uint8_t f226;                          // +0x226
    uint8_t pad227;
    uint32_t f228;                         // +0x228
    int32_t f22c;                          // +0x22c
    uint32_t f230;                         // +0x230
    int32_t NextSceneRasterMode;           // +0x234
    int32_t CurrentSceneRasterMode;        // +0x238
    int32_t AppliedSceneRasterMode;        // +0x23c

    void applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc);
    bool BeginScene();
};

// src: PC_PDB_2019 0x142331900
bool HAL::BeginScene()
{
    if (!(HALState & 2)) {
        return false;
    }
    GetEvent(2)->Begin(String("Scaleform::Render::HAL::BeginScene"));
    if (GetEvents()) {
        GetEvents()->BeginFrame();
    }
    f220 = 0x14;
    f226 = 0;
    applyBlendMode(static_cast<BlendMode>(0), false, false);
    v_148(true);
    f228 = 0;
    f22c = -1;
    v_270(1, false);
    int32_t mode = NextSceneRasterMode;
    CurrentSceneRasterMode = mode;
    AppliedSceneRasterMode = 3;
    if (mode != 3) {
        v_2a0(mode);
        AppliedSceneRasterMode = mode;
    }
    HALState |= 4;
    return true;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142331900
#pragma pop_macro("VPAD10")

// @f4 0x142331a10
namespace f4m_142331a10 {
namespace Scaleform {
namespace Render {

template<class T>
struct Rect {
    T x1, y1, x2, y2;
};

template<class T>
struct Matrix2x4 {
    T M[2][4];

    void SetIdentity() {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};

class MatrixState_142331a10 {
public:
    void CalcViewportMatrix_142331a10(unsigned int flags, Matrix2x4<float>* pm, const Rect<int>& viewRect, int dx, int dy);
};

void MatrixState_142331a10::CalcViewportMatrix_142331a10(unsigned int flags, Matrix2x4<float>* pm, const Rect<int>& viewRect, int dx, int dy) {
    int w = viewRect.x2 - viewRect.x1;
    int h = viewRect.y2 - viewRect.y1;
    float fw = static_cast<float>(w);
    float fh = static_cast<float>(h);
    float halfX = 0.0f;
    float halfY = 0.0f;
    if (flags & 0x100) {
        halfX = (w > 0) ? (1.0f / fw) : 0.0f;
        halfY = (h > 0) ? (1.0f / fh) : 0.0f;
    }
    pm->SetIdentity();
    if (flags & 1) {
        pm->M[0][0] = 2.0f / fw;
        pm->M[1][1] = 2.0f / fh;
        pm->M[0][3] = -1.0f - static_cast<float>(dx) * pm->M[0][0] - halfX;
        pm->M[1][3] = -1.0f - static_cast<float>(dy) * pm->M[1][1] - halfY;
    } else {
        pm->M[0][0] = 2.0f / fw;
        pm->M[1][1] = -2.0f / fh;
        pm->M[0][3] = -1.0f - static_cast<float>(dx) * pm->M[0][0] - halfX;
        pm->M[1][3] = 1.0f - static_cast<float>(dy) * pm->M[1][1] + halfY;
    }
}

}
}
}   // namespace f4m_142331a10

// @f4 0x142331b40
namespace f4m_142331b40 {
struct FUN_142331b40_Point
{
    int32_t x;
    int32_t y;
};

// Reasoned: the centre of the rectangle.
struct FUN_142331b40_Rect
{
    FUN_142331b40_Point FUN_142331b40() const;

    int32_t left;   // 0x00
    int32_t top;    // 0x04
    int32_t right;  // 0x08
    int32_t bottom; // 0x0c
};

FUN_142331b40_Point FUN_142331b40_Rect::FUN_142331b40() const
{
    FUN_142331b40_Point p;
    p.x = (left + right) / 2;
    p.y = (top + bottom) / 2;
    return p;
}
}   // namespace f4m_142331b40

// @f4 0x142331b70
namespace f4m_142331b70 {
void FUN_1423351c0(void*, void*, int);

void FUN_142331b70(void* apArg1)
{
    FUN_1423351c0(apArg1, apArg1, 0);
}
}   // namespace f4m_142331b70

// @f4 0x142331b80
namespace f4m_142331b80 {
void FUN_14214f6e0(void*, void*, int);

void FUN_142331b80(void* apArg1)
{
    FUN_14214f6e0(apArg1, apArg1, 0);
}
}   // namespace f4m_142331b80

// @f4 0x142331b90
namespace f4m_142331b90 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields10And8And0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
}
}   // namespace f4m_142331b90

// @f4 0x142331ba0
namespace f4m_142331ba0 {
// Does nothing (an empty override or callback).
void FUN_142331ba0()
{
}
}   // namespace f4m_142331ba0

// @f4 0x142331bb0
namespace f4m_142331bb0 {
// Reasoned: constructs a pointer in place (the storage may be NULL).
void FUN_142331bb0(void** storage, void* const* value)
{
    if (storage)
        *storage = *value;
}
}   // namespace f4m_142331bb0

// @f4 0x142331bc0
namespace f4m_142331bc0 {
// Two pointers, both null when constructed.
struct PointerPair_142331bc0
{
	void* m_first;   // 00
	void* m_second;  // 08

	PointerPair_142331bc0() : m_first(0), m_second(0) {}
};

// Default-constructs a pointer pair in place at the given storage (placement new; nothing for null storage).
void FUN_142331bc0(void* a_where)
{
	new (a_where) PointerPair_142331bc0();
}
}   // namespace f4m_142331bc0

// @f4 0x142331bd0
namespace f4m_142331bd0 {
extern "C" void FUN_14210ebf0(void* self);

struct Cls_142331bd0 {
    void* ptr00;
    void* ptr08;
};

extern "C" void FUN_142331bd0(Cls_142331bd0* self, Cls_142331bd0* src)
{
    if (self == nullptr) {
        return;
    }
    void* p = src->ptr00;
    if (p != nullptr) {
        FUN_14210ebf0(p);
    }
    self->ptr00 = src->ptr00;
    void* q = src->ptr08;
    if (q != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(q);
        reinterpret_cast<void(*)(void*)>(vtbl[1])(q);
    }
    self->ptr08 = src->ptr08;
}
}   // namespace f4m_142331bd0

// @f4 0x142331c40
namespace f4m_142331c40 {
// src: PDB 1.10.155
struct MaskPrimitive;

// src: PDB 1.10.155 - Scaleform::Render::HAL::MaskStackEntry
struct MaskStackEntry {
    MaskPrimitive* pPrimitiveObject;  // Scaleform::Ptr<MaskPrimitive>::pObject
    bool OldViewportValid;
    int OldViewRect_x1;  // Scaleform::Render::Rect<int>::x1
    int OldViewRect_y1;
    int OldViewRect_x2;
    int OldViewRect_y2;
};

// src: PDB 1.10.155 - Scaleform::RefCountImpl::AddRef
void FUN_14210ebf0(MaskPrimitive* pObject);

// src: PDB 1.10.155 - Scaleform::ConstructorMov<MaskStackEntry>::Construct
void FUN_142331c40(MaskStackEntry* p, const MaskStackEntry* source)
{
    if (p != nullptr)
    {
        if (source->pPrimitiveObject != nullptr)
            FUN_14210ebf0(source->pPrimitiveObject);
        p->pPrimitiveObject = source->pPrimitiveObject;
        p->OldViewportValid = source->OldViewportValid;
        int y2 = source->OldViewRect_y2;
        int x2 = source->OldViewRect_x2;
        int y1 = source->OldViewRect_y1;
        p->OldViewRect_x1 = source->OldViewRect_x1;
        p->OldViewRect_y1 = y1;
        p->OldViewRect_x2 = x2;
        p->OldViewRect_y2 = y2;
    }
}
}   // namespace f4m_142331c40

// @f4 0x142331ca0
namespace f4m_142331ca0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

extern "C" void FUN_142331ca0(void* self)
{
    if (self == nullptr)
        return;
    FUN_142936d38(self, 0, 0x30);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x00) = 0x3F800000U;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x14) = 0x3F800000U;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x28) = 0x3F800000U;
}
}   // namespace f4m_142331ca0

// @f4 0x142331d30
namespace f4m_142331d30 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

struct FUN_142331d30_Struct {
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
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void FUN_142331d30(FUN_142331d30_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    FUN_142936d38(self, 0, 0x40);
    self->unk00 = 0x3F800000U;
    self->unk14 = 0x3F800000U;
    self->unk28 = 0x3F800000U;
    self->unk3c = 0x3F800000U;
}
}   // namespace f4m_142331d30

// @f4 0x142331ea0
namespace f4m_142331ea0 {
// Constructs a_count 3x4 matrices in place, each set to identity.

struct Matrix34
{
	float m[3][4];  // 00
};

void FUN_142331ea0(Matrix34* a_matrices, size_t a_count)
{
	for (; a_count; --a_count, ++a_matrices) {
		if (a_matrices) {
			memset(a_matrices, 0, sizeof(Matrix34));
			a_matrices->m[0][0] = 1.0f;
			a_matrices->m[1][1] = 1.0f;
			a_matrices->m[2][2] = 1.0f;
		}
	}
}
}   // namespace f4m_142331ea0

// @f4 0x142331f00
namespace f4m_142331f00 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

extern "C" void FUN_142331f00(void* ptr, uint64_t count)
{
    if (count == 0) {
        return;
    }
    do {
        if (ptr != nullptr) {
            FUN_142936d38(ptr, 0, 0x40);
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(ptr) + 0x00) = 0x3f800000U;
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(ptr) + 0x14) = 0x3f800000U;
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(ptr) + 0x28) = 0x3f800000U;
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(ptr) + 0x3c) = 0x3f800000U;
        }
        ptr = static_cast<uint8_t*>(ptr) + 0x40;
        --count;
    } while (count != 0);
}
}   // namespace f4m_142331f00

// @f4 0x142331f60
namespace f4m_142331f60 {
struct RefObject_142331f60 {
    virtual ~RefObject_142331f60();
    virtual void Apply(void* value);
    virtual void* GetValue();
};

void FUN_14210ebf0(RefObject_142331f60* object);
void FUN_14210ec90(RefObject_142331f60* object);

struct Quad_142331f60 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void Set(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
    {
        unk00 = a;
        unk04 = b;
        unk08 = c;
        unk0c = d;
    }
};

struct RefHandle_142331f60 {
    RefObject_142331f60* object;
    RefHandle_142331f60& operator=(const RefHandle_142331f60& other)
    {
        if (other.object)
            FUN_14210ebf0(other.object);
        if (object)
            FUN_14210ec90(object);
        object = other.object;
        return *this;
    }
};

struct State_142331f60 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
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
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint32_t unkcc;
    uint32_t unkd0;
    uint32_t unkd4;
    uint32_t unkd8;
    uint32_t unkdc;
    uint32_t unke0;
    uint32_t unke4;
    uint32_t unke8;
    uint32_t unkec;
    uint32_t unkf0;
    uint32_t unkf4;
    uint32_t unkf8;
    uint32_t unkfc;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12c;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13c;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14c;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15c;
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16c;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17c;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18c;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19c;
    uint32_t unk1a0;
    uint32_t unk1a4;
    uint32_t unk1a8;
    uint32_t unk1ac;
    uint32_t unk1b0;
    uint32_t unk1b4;
    uint32_t unk1b8;
    uint32_t unk1bc;
    Quad_142331f60 unk1c0;
    Quad_142331f60 unk1d0;
    uint32_t unk1e0;
    uint32_t unk1e4;
    uint32_t unk1e8;
    uint32_t unk1ec;
    uint32_t unk1f0;
    uint32_t unk1f4;
    uint32_t unk1f8;
    uint32_t unk1fc;
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20c;
    uint32_t unk210;
    uint32_t unk214;
    uint32_t unk218;
    uint32_t unk21c;
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22c;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23c;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24c;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25c;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26c;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27c;
    uint8_t unk280;
    uint8_t unk281;
    uint32_t unk284;
    RefHandle_142331f60 unk288;
    uint64_t unk290;
};

// Copies the settings block of source into target, marks target as changed and shares
// source's attached object with it.
void FUN_142331f60(void* owner, State_142331f60* target, const State_142331f60* source)
{
    target->unk10 = source->unk10;
    target->unk14 = source->unk14;
    target->unk18 = source->unk18;
    target->unk1c = source->unk1c;
    target->unk20 = source->unk20;
    target->unk24 = source->unk24;
    target->unk28 = source->unk28;
    target->unk2c = source->unk2c;
    target->unk30 = source->unk30;
    target->unk34 = source->unk34;
    target->unk38 = source->unk38;
    target->unk3c = source->unk3c;
    target->unk40 = source->unk40;
    target->unk44 = source->unk44;
    target->unk48 = source->unk48;
    target->unk4c = source->unk4c;
    target->unk50 = source->unk50;
    target->unk54 = source->unk54;
    target->unk58 = source->unk58;
    target->unk5c = source->unk5c;
    target->unk60 = source->unk60;
    target->unk64 = source->unk64;
    target->unk68 = source->unk68;
    target->unk6c = source->unk6c;
    target->unk70 = source->unk70;
    target->unk74 = source->unk74;
    target->unk78 = source->unk78;
    target->unk7c = source->unk7c;
    target->unk80 = source->unk80;
    target->unk84 = source->unk84;
    target->unk88 = source->unk88;
    target->unk8c = source->unk8c;
    target->unk90 = source->unk90;
    target->unk94 = source->unk94;
    target->unk98 = source->unk98;
    target->unk9c = source->unk9c;
    target->unka0 = source->unka0;
    target->unka4 = source->unka4;
    target->unka8 = source->unka8;
    target->unkac = source->unkac;
    target->unkb0 = source->unkb0;
    target->unkb4 = source->unkb4;
    target->unkb8 = source->unkb8;
    target->unkbc = source->unkbc;
    target->unkc0 = source->unkc0;
    target->unkc4 = source->unkc4;
    target->unkc8 = source->unkc8;
    target->unkcc = source->unkcc;
    target->unkd0 = source->unkd0;
    target->unkd4 = source->unkd4;
    target->unkd8 = source->unkd8;
    target->unkdc = source->unkdc;
    target->unke0 = source->unke0;
    target->unke4 = source->unke4;
    target->unke8 = source->unke8;
    target->unkec = source->unkec;
    target->unkf0 = source->unkf0;
    target->unkf4 = source->unkf4;
    target->unkf8 = source->unkf8;
    target->unkfc = source->unkfc;
    target->unk100 = source->unk100;
    target->unk104 = source->unk104;
    target->unk108 = source->unk108;
    target->unk10c = source->unk10c;
    target->unk110 = source->unk110;
    target->unk114 = source->unk114;
    target->unk118 = source->unk118;
    target->unk11c = source->unk11c;
    target->unk120 = source->unk120;
    target->unk124 = source->unk124;
    target->unk128 = source->unk128;
    target->unk12c = source->unk12c;
    target->unk130 = source->unk130;
    target->unk134 = source->unk134;
    target->unk138 = source->unk138;
    target->unk13c = source->unk13c;
    target->unk140 = source->unk140;
    target->unk144 = source->unk144;
    target->unk148 = source->unk148;
    target->unk14c = source->unk14c;
    target->unk150 = source->unk150;
    target->unk154 = source->unk154;
    target->unk158 = source->unk158;
    target->unk15c = source->unk15c;
    target->unk160 = source->unk160;
    target->unk164 = source->unk164;
    target->unk168 = source->unk168;
    target->unk16c = source->unk16c;
    target->unk170 = source->unk170;
    target->unk174 = source->unk174;
    target->unk178 = source->unk178;
    target->unk17c = source->unk17c;
    target->unk180 = source->unk180;
    target->unk184 = source->unk184;
    target->unk188 = source->unk188;
    target->unk18c = source->unk18c;
    target->unk190 = source->unk190;
    target->unk194 = source->unk194;
    target->unk198 = source->unk198;
    target->unk19c = source->unk19c;
    target->unk1a0 = source->unk1a0;
    target->unk1a4 = source->unk1a4;
    target->unk1a8 = source->unk1a8;
    target->unk1ac = source->unk1ac;
    target->unk1b0 = source->unk1b0;
    target->unk1b4 = source->unk1b4;
    target->unk1b8 = source->unk1b8;
    target->unk1bc = source->unk1bc;
    target->unk1c0.Set(source->unk1c0.unk00, source->unk1c0.unk04, source->unk1c0.unk08, source->unk1c0.unk0c);
    target->unk1d0.Set(source->unk1d0.unk00, source->unk1d0.unk04, source->unk1d0.unk08, source->unk1d0.unk0c);
    target->unk1e0 = source->unk1e0;
    target->unk1e4 = source->unk1e4;
    target->unk1e8 = source->unk1e8;
    target->unk1ec = source->unk1ec;
    target->unk1f0 = source->unk1f0;
    target->unk1f4 = source->unk1f4;
    target->unk1f8 = source->unk1f8;
    target->unk1fc = source->unk1fc;
    target->unk200 = source->unk200;
    target->unk204 = source->unk204;
    target->unk208 = source->unk208;
    target->unk20c = source->unk20c;
    target->unk210 = source->unk210;
    target->unk214 = source->unk214;
    target->unk218 = source->unk218;
    target->unk21c = source->unk21c;
    target->unk220 = source->unk220;
    target->unk224 = source->unk224;
    target->unk228 = source->unk228;
    target->unk22c = source->unk22c;
    target->unk230 = source->unk230;
    target->unk234 = source->unk234;
    target->unk238 = source->unk238;
    target->unk23c = source->unk23c;
    target->unk240 = source->unk240;
    target->unk244 = source->unk244;
    target->unk248 = source->unk248;
    target->unk24c = source->unk24c;
    target->unk250 = source->unk250;
    target->unk254 = source->unk254;
    target->unk258 = source->unk258;
    target->unk25c = source->unk25c;
    target->unk260 = source->unk260;
    target->unk264 = source->unk264;
    target->unk268 = source->unk268;
    target->unk26c = source->unk26c;
    target->unk270 = source->unk270;
    target->unk274 = source->unk274;
    target->unk278 = source->unk278;
    target->unk27c = source->unk27c;
    target->unk280 = 1;
    target->unk281 = source->unk281;
    const RefHandle_142331f60& sourceHandle = source->unk288;
    if (sourceHandle.object) {
        target->unk288 = source->unk288;
        RefObject_142331f60* object = target->unk288.object;
        object->Apply(sourceHandle.object->GetValue());
    }
    target->unk284 = source->unk284;
    target->unk290 = source->unk290;
}
}   // namespace f4m_142331f60
