// src/f4staging/f4blk_142330000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14233d050
namespace f4m_14233d050 {
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_146577eb0;
extern "C" void* DAT_142eeb770;

struct Cls_1423281a0 {
    void* vtable;
};

extern "C" Cls_1423281a0* FUN_14233d050(Cls_1423281a0* self, uint32_t flags)
{
    self->vtable = &DAT_142eeb770;
    FUN_14210ead0(self);
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace f4m_14233d050

// @f4 0x14233d0a0
namespace f4m_14233d0a0 {
uint64_t FUN_14210ead0(uint64_t);
class DispatchInterface14233d0a0_5d {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14233d0a0_38 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_14210ec90(uint64_t);

extern unsigned char DAT_142ebb990[];
extern uint64_t DAT_146577eb0;

uint64_t FUN_14233d0a0(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value131 == 0)) {
        FUN_14210ec90(value131);
    }
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142ebb990);
    if (!(value291 == 0)) {
        const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value291);
        reinterpret_cast<DispatchInterface14233d0a0_38*>(value291)->Invoke(1);
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    }
    FUN_14210ead0(arg1);
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        const uint64_t value801 = DAT_146577eb0;
        const uint64_t value901 = *reinterpret_cast<const uint64_t*>(value801);
        reinterpret_cast<DispatchInterface14233d0a0_5d*>(value801)->Invoke(arg1);
    }
    return arg1;
}
}   // namespace f4m_14233d0a0

// @f4 0x14233d110
namespace f4m_14233d110 {
struct Record_14233d110
{
    int unk00;
    int unk04;
    int unk08;
};
void FUN_14233d110(Record_14233d110* record)
{
    ++record->unk08;
}
}   // namespace f4m_14233d110

// @f4 0x14233d120
namespace f4m_14233d120 {
struct Record_14233d120
{
    int unk00;
    int unk04;
    int unk08;
};
void FUN_14233d120(Record_14233d120* record)
{
    ++record->unk08;
}
}   // namespace f4m_14233d120

// @f4 0x14233d130
namespace f4m_14233d130 {
// src: REASONED returns the low 32 bits of the product of the two components.
uint32_t MultiplyTwoComponents(const uint32_t* components) {
    return components[1] * components[0];
}
}   // namespace f4m_14233d130

// @f4 0x14233d140
namespace f4m_14233d140 {
void FUN_14233df60(void*, int);

void FUN_14233d140(void* apArg1)
{
    FUN_14233df60(apArg1, 6);
    FUN_14233df60(apArg1, 4);
}
}   // namespace f4m_14233d140

// @f4 0x14233d180
namespace f4m_14233d180 {
extern "C" {
    void FUN_14210ec90(void* param);
}

void FUN_14233d180(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        FUN_14210ec90(sub_ptr);
    }
    *param = nullptr;
}
}   // namespace f4m_14233d180

// @f4 0x14233d470
namespace f4m_14233d470 {
// An object whose work needs the pointer at +0x10.
struct Guarded_14233d470
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_data;   // 10

	int FUN_14233d470();
	int FUN_14233dcd0();
};

// Zero when there is no data, otherwise what FUN_14233dcd0 returns.
int Guarded_14233d470::FUN_14233d470()
{
	if (!m_data)
		return 0;
	return FUN_14233dcd0();
}
}   // namespace f4m_14233d470

// @f4 0x14233d680
namespace f4m_14233d680 {
void FUN_14210ec90(void* object);

// An owned child released through FUN_14210ec90.
struct Child_14233d680
{
    void Release()
    {
        if (object)
        {
            FUN_14210ec90(object);
        }
        object = NULL;
    }

    void* object;
};

struct Object_14233d680
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void Reset(); // slot 5

    void FUN_14233d680();

    void*    unk08;
    Child_14233d680 child; // 0x10
    uint8_t  unk18[0x20];
    uint32_t count; // 0x38
};

// Resets, clears the count and releases the child.
void Object_14233d680::FUN_14233d680()
{
    Reset();
    count = 0;
    child.Release();
}
}   // namespace f4m_14233d680

// @f4 0x14233d6c0
namespace f4m_14233d6c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;
struct Object14;
struct Object15;
struct Object16;
struct Object17;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58;
    uint8_t pad59[0xf];
    unsigned char m68;
    uint8_t pad69[0xf];
    unsigned char m78;
    uint8_t pad79[0xf];
    unsigned char m88;
    uint8_t pad89[0xf];
    unsigned char m98;
    uint8_t pad99[0xf];
    unsigned char ma8;
};

struct Object2
{
    Object4* m0;
    Object5* m8;
};

struct Object3
{
    Object12* m0;
    Object6* m8;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    Object9* m0;
    Object10* m8;
};

struct Object8
{
    uint8_t pad0[0x8];
    Object11* m8;
};

struct Object9
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object10
{
    void* m0;
};

struct Object11
{
    void* m0;
};

struct Object12
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object13
{
    Object15* m0;
    Object16* m8;
};

struct Object14
{
    uint8_t pad0[0x8];
    Object17* m8;
};

struct Object15
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object16
{
    void* m0;
};

struct Object17
{
    void* m0;
};

void FUN_14233d6c0(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m58;
    Object3* value11 = (Object3*)&apArg1->m68;
    if ((void*)sub->m8 != (void*)sub)
    {
        Object5* value2 = sub->m8;
        Object4* value3 = sub->m0;
        sub->m8 = (Object5*)sub;
        sub->m0 = (Object4*)sub;
        value3->m8 = value11->m8;
        value2->m0 = value11;
        value11->m8->m0 = value3;
        value11->m8 = (Object6*)value2;
    }
    Object7* sub3 = (Object7*)&apArg1->m78;
    Object8* sub4 = (Object8*)&apArg1->m88;
    if ((void*)sub3->m8 != (void*)sub3)
    {
        Object10* value8 = sub3->m8;
        Object9* value7 = sub3->m0;
        sub3->m8 = (Object10*)sub3;
        sub3->m0 = (Object9*)sub3;
        value7->m8 = sub4->m8;
        value8->m0 = sub4;
        sub4->m8->m0 = value7;
        sub4->m8 = (Object11*)value8;
    }
    if ((void*)value11->m8 != (void*)value11)
    {
        Object6* value12 = value11->m8;
        Object12* value13 = value11->m0;
        value11->m8 = (Object6*)value11;
        value11->m0 = (Object12*)value11;
        value13->m8 = sub3->m8;
        value12->m0 = sub3;
        sub3->m8->m0 = value13;
        sub3->m8 = (Object10*)value12;
    }
    Object13* sub5 = (Object13*)&apArg1->m98;
    Object14* sub6 = (Object14*)((uint8_t*)apArg1 + 0xa8);
    if ((void*)sub5->m8 != (void*)sub5)
    {
        Object16* value16 = sub5->m8;
        Object15* value17 = sub5->m0;
        sub5->m8 = (Object16*)sub5;
        sub5->m0 = (Object15*)sub5;
        value17->m8 = sub6->m8;
        value16->m0 = sub6;
        sub6->m8->m0 = value17;
        sub6->m8 = (Object17*)value16;
    }
}
}   // namespace f4m_14233d6c0

// @f4 0x14233d790
namespace f4m_14233d790 {
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeE
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

void* FUN_14233d790(LinkedNodeE* node)
{
    return node->unk10;
}
}   // namespace f4m_14233d790

// @f4 0x14233d7a0
namespace f4m_14233d7a0 {
struct Getter14233d7a0 {
    void* f00;
    void* value08;
};

void* FUN_14233d7a0(Getter14233d7a0* self) {
    return self->value08;
}
}   // namespace f4m_14233d7a0

// @f4 0x14233d7b0
namespace f4m_14233d7b0 {
struct Object_14233d7b0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14233d7b0(const Object_14233d7b0* object)
{
    return object->value;
}
}   // namespace f4m_14233d7b0

// @f4 0x14233d7c0
namespace f4m_14233d7c0 {
struct Getter14233d7c0 {
    void* f00;
    void* f08;
    void* value10;
};

void* FUN_14233d7c0(Getter14233d7c0* self) {
    return self->value10;
}
}   // namespace f4m_14233d7c0

// @f4 0x14233d7d0
namespace f4m_14233d7d0 {
struct Record_14233d7d0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
};
int FUN_14233d7d0(const Record_14233d7d0* record)
{
    return record->unk70;
}
}   // namespace f4m_14233d7d0

// @f4 0x14233d7e0
namespace f4m_14233d7e0 {
struct Getter14233d7e0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* value58;
};

void* FUN_14233d7e0(Getter14233d7e0* self) {
    return self->value58;
}
}   // namespace f4m_14233d7e0

// @f4 0x14233d7f0
namespace f4m_14233d7f0 {
struct Getter14233d7f0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* value68;
};

void* FUN_14233d7f0(Getter14233d7f0* self) {
    return self->value68;
}
}   // namespace f4m_14233d7f0

// @f4 0x14233d800
namespace f4m_14233d800 {
namespace Scaleform {

typedef size_t UPInt;

// The reference count shared by Scaleform objects with virtual destructors.
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef() { FUN_14210ebf0(); }
    void Release() { FUN_14210ec90(); }

    void FUN_14210ebf0();    // AddRef
    void FUN_14210ec90();    // Release

    int RefCount;
};

// A strong reference.
template <class C>
class Ptr {
public:
    Ptr& operator=(C* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }

    C* pObject;
};

namespace Render {

enum ImageFormat {};

enum ImageUse { ImageUse_RenderTarget = 0x400 };

template <class T>
class Size {
public:
    bool IsEmpty() const { return Width == 0 && Height == 0; }

    T Width;
    T Height;
};

typedef Size<unsigned long> ImageSize;

class TextureManager : public RefCountVImpl {
public:
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool IsNonPow2Supported(ImageFormat format, unsigned int use);
};

// The base of the render target buffer managers.
class RenderBufferManager : public RefCountVImpl {
public:
    virtual bool Initialize(TextureManager* manager, ImageFormat format, const ImageSize& screenSize) = 0;
};

namespace RBGenericImpl {

enum DSSizeMode {};

enum { RBCacheLimit_ScreenSize = -1 };

// The generic render buffer manager: caches render targets up to a memory limit.
class RenderBufferManager : public Render::RenderBufferManager {
public:
    virtual bool Initialize(TextureManager* manager, ImageFormat format, const ImageSize& screenSize);

    Ptr<TextureManager> pTextureManager;
    UPInt CtorReuseLimit;
    UPInt ReuseLimit;
    UPInt AbsoluteLimit;
    UPInt AllocSize;
    ImageFormat DefImageFormat;
    bool RequirePow2;
    DSSizeMode DepthStencilSizeMode;
};

// Takes the texture manager and the default format, and sets the reuse limit from the screen size when asked to.
// src: PC_PDB_2019 0x14233d800
bool RenderBufferManager::Initialize(TextureManager* manager, ImageFormat format, const ImageSize& screenSize)
{
    pTextureManager = manager;
    DefImageFormat = format;
    RequirePow2 = !manager->IsNonPow2Supported(format, ImageUse_RenderTarget);
    ReuseLimit = (CtorReuseLimit == (UPInt)RBCacheLimit_ScreenSize) ? (screenSize.IsEmpty() ? 0 : screenSize.Height * screenSize.Width * 16) : CtorReuseLimit;
    return true;
}

}
}
}
}   // namespace f4m_14233d800

// @f4 0x14233d910
namespace f4m_14233d910 {
struct ImageSize {
    uint32_t width;
    uint32_t height;
};

inline bool FitsMostly(const ImageSize* target, const ImageSize* candidate) {
    uint32_t width = candidate->width;
    uint32_t targetWidth = target->width;
    if (width <= targetWidth) {
        uint32_t height = candidate->height;
        uint32_t targetHeight = target->height;
        if (height <= targetHeight) {
            return (targetHeight * targetWidth * 27) >> 5 <= height * width;
        }
    }
    return false;
}

// Compares candidate with target: mode 1 needs an exact match, mode 2 at least the target size, otherwise
// the candidate must fit inside target and cover at least 27/32 of its area.
bool FUN_14233d910(void* unused, int32_t mode, const ImageSize* target, const ImageSize* candidate) {
    switch (mode) {
    case 1:
        return candidate->width == target->width && candidate->height == target->height;
    case 2:
        return target->width >= candidate->width && target->height >= candidate->height;
    default:
        return FitsMostly(target, candidate);
    }
}
}   // namespace f4m_14233d910

// @f4 0x14233d980
namespace f4m_14233d980 {
// Reasoned: a circular list node (next at 0x00, previous at 0x08); links a node in before this head.
struct FUN_14233d980_Node
{
    void FUN_14233d980(FUN_14233d980_Node* node);

    FUN_14233d980_Node* next; // 0x00
    FUN_14233d980_Node* prev; // 0x08
};

void FUN_14233d980_Node::FUN_14233d980(FUN_14233d980_Node* node)
{
    FUN_14233d980_Node* last = prev;
    node->next = this;
    node->prev = last;
    prev->next = node;
    prev = node;
}
}   // namespace f4m_14233d980

// @f4 0x14233d9a0
namespace f4m_14233d9a0 {
void FUN_14233d9a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value1 == arg2)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = arg2;
        *reinterpret_cast<uint64_t*>(arg2) = arg2;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(value2 + 0x8) = value5;
        *reinterpret_cast<uint64_t*>(value1) = arg1;
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(value8) = value2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value1;
    }
}
}   // namespace f4m_14233d9a0

// @f4 0x14233d9d0
namespace f4m_14233d9d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_BufferGeneric.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x14233d9d0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void PushFront(ValueType* p)
    {
        p->pNext          =  Root.pNext;
        p->pPrev          = (ValueType*)&Root;
        Root.pNext->pPrev =  p;
        Root.pNext        =  p;
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class RectData
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class TextureManager;
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
}}
namespace Scaleform { namespace Render {
enum RenderBufferType
{
    RBuffer_None,
    RBuffer_Default,
    RBuffer_User,
    RBuffer_Temporary,
    RBuffer_Texture,
    RBuffer_DepthStencil,
    RBuffer_UserDepthStencil
};
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
    friend class RenderBufferManager;
public:
    class RenderTargetData : public NewOverrideBase<StatRender_TextureManager_Mem>
    {
    };
protected:
    const RenderBufferType Type;
    RenderBufferManager*   pManager;
    RenderTargetData*               pRenderTargetData;
    ImageSize              BufferSize;
};
class DepthStencilBuffer : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
namespace RBGenericImpl {
enum RBCacheListType
{
    RBCL_Uncached,
    RBCL_InUse,
    RBCL_ThisFrame,
    RBCL_PrevFrame,
    RBCL_LRU,
    RBCL_Reuse_ThisFrame,
    RBCL_Reuse_LRU,
    RBCL_ItemCount
};
enum DSSizeMode
{
    DSSM_None,
    DSSM_Exact,
    DSSM_EqualOrBigger
};
class DepthStencilBuffer;
class CacheData : public ListNode<CacheData>
{
public:
    RenderBuffer*   pBuffer;
    RBCacheListType ListType;
};
class RenderBufferManager : public Render::RenderBufferManager
{
    friend class DepthStencilBuffer;
protected:
    void pushFront(RBCacheListType ltype, CacheData* p)
    {
        p->ListType = ltype;
        BufferCache[ltype].PushFront(p);
    }
    void moveToFront(RBCacheListType ltype, CacheData* p)
    {
        p->RemoveNode();
        pushFront(ltype, p);
    }
    Ptr<TextureManager> pTextureManager;
    UPInt               CtorReuseLimit;
    UPInt               ReuseLimit, AbsoluteLimit;
    UPInt               AllocSize;
    ImageFormat         DefImageFormat;
    bool                RequirePow2;
    DSSizeMode          DepthStencilSizeMode;
    List<CacheData> BufferCache[RBCL_ItemCount];
};
class DepthStencilBuffer : public Render::DepthStencilBuffer, public CacheData
{
public:
    virtual void Release();
protected:
    RenderBufferManager* getManager() const { return (RenderBufferManager*)pManager; }
};
}}}
namespace Scaleform { namespace Render { namespace RBGenericImpl {
void DepthStencilBuffer::Release()
{
    RefCount--;
    if (RefCount > 0)
        return;
    if (Type == RBuffer_DepthStencil)
    {
        RBCacheListType newList = (ListType <= RBCL_ThisFrame) ?
                                  RBCL_Reuse_ThisFrame : RBCL_Reuse_LRU;
        getManager()->moveToFront(newList, this);
    }
    else
    {
        delete this;
    }
}
}}}
}   // namespace f4m_14233d9d0

// @f4 0x14233da60
namespace f4m_14233da60 {
namespace Scaleform {
namespace Render {

class RenderBufferManagerBase;

class RenderTarget
{
public:
    virtual ~RenderTarget();
    virtual void Release();
    volatile int RefCount;              // 0x08
    int pad0c;
    int Type;                           // 0x10
    char pad14[0x18 - 0x14];
    RenderBufferManagerBase* pManager;  // 0x18
    char pad20[0x40 - 0x20];
};

namespace RBGenericImpl {

struct CacheData
{
    CacheData* pPrev;                   // 0x00
    CacheData* pNext;                   // 0x08
    RenderTarget* pBuffer;              // 0x10
    int Flags;                          // 0x18
    unsigned long long Size;            // 0x20
};

}

class RenderBufferManagerBase
{
public:
    char pad00[0x48];
    struct { RBGenericImpl::CacheData* pPrev; RBGenericImpl::CacheData* pNext; } BufferCache[8];   // 0x48
};

namespace RBGenericImpl {

enum RenderTargetStatus { RTS_Unknown, RTS_Locked, RTS_InUse, RTS_Dead };

class Texture;

class RenderTarget : public Render::RenderTarget, public CacheData
{
public:
    virtual void Release();

    Texture* pTexture;                  // 0x68
    int RTStatus;                       // 0x70
};

// src: PC_PDB_2019 0x14233da60
void RenderTarget::Release()
{
    if (--RefCount > 0)
        return;
    if (pBuffer->Type == 3 && RTStatus != RTS_Dead)
    {
        CacheData* data = this;
        const int ltype = (Flags > 2) + 5;
        RenderBufferManagerBase* mgr = pManager;
        data->pPrev->pNext = data->pNext;
        data->pNext->pPrev = data->pPrev;
        data->pPrev = (CacheData*)-1;
        data->pNext = (CacheData*)-1;
        data->Flags = ltype;
        CacheData* root = (CacheData*)&mgr->BufferCache[ltype];
        CacheData* next = root->pNext;
        data->pPrev = root;
        data->pNext = next;
        root->pNext->pPrev = data;
        root->pNext = data;
        RTStatus = RTS_Locked;
        return;
    }
    delete this;
}

}
}
}
}   // namespace f4m_14233da60

// @f4 0x14233db00
namespace f4m_14233db00 {
struct ListNode {
    ListNode* prev;
    ListNode* next;
};

void FUN_14233db00(ListNode* node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = (ListNode*)-1;
    node->next = (ListNode*)-1;
}
}   // namespace f4m_14233db00

// @f4 0x14233db30
namespace f4m_14233db30 {
void FUN_14233de60(void*, int);

void FUN_14233db30(void* apArg1)
{
    FUN_14233de60(apArg1, 2);
    FUN_14233de60(apArg1, 3);
    FUN_14233de60(apArg1, 4);
    FUN_14233de60(apArg1, 5);
    FUN_14233de60(apArg1, 6);
}
}   // namespace f4m_14233db30

// @f4 0x14233dbf0
namespace f4m_14233dbf0 {
// src: symbol map (?SetInUse@RenderTarget@RBGenericImpl@Render@Scaleform@@UEAAXW4RenderTargetUse@34@@Z)

namespace Scaleform {

template <class T>
struct ListNode
{
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }

    T* pPrev;
    T* pNext;
};

template <class T>
class List
{
public:
    void PushFront(T* p)
    {
        p->pNext = Root.pNext;
        p->pPrev = (T*)&Root;
        Root.pNext->pPrev = p;
        Root.pNext = p;
    }
    static void Remove(T* p)
    {
        p->RemoveNode();
        p->pPrev = (T*)(unsigned __int64)-1;
        p->pNext = (T*)(unsigned __int64)-1;
    }

    ListNode<T> Root;
};

namespace Render {

enum RenderTargetUse
{
    RTUse_Unused,
    RTUse_InUse,
    RTUse_Unused_Cacheable
};

enum RenderBufferType
{
    RBuffer_Default,
    RBuffer_User,
    RBuffer_Texture,
    RBuffer_Temporary
};

namespace RBGenericImpl {

enum RBCacheListType
{
    RBCL_Uncached,
    RBCL_InUse,
    RBCL_LRU,
    RBCL_Count
};

class RenderBufferManager;

struct CacheData : public ListNode<CacheData>
{
    void* pBuffer;              // 10
    RBCacheListType ListType;   // 18
};

class RenderBufferManager
{
public:
    void MoveToCacheList(CacheData* data, RBCacheListType type)
    {
        List<CacheData>::Remove(data);
        data->ListType = type;
        CacheLists[type].PushFront(data);
    }

    char unk00[0x48];
    List<CacheData> CacheLists[RBCL_Count];   // 48
};

class RenderTarget
{
public:
    virtual void SetInUse(RenderTargetUse use);

    char unk08[0x8];
    RenderBufferType Type;           // 10
    RenderBufferManager* pManager;   // 18
    char unk20[0x20];
    CacheData Cache;                 // 40
    char unk60[0x10];
    unsigned Unused;                 // 70
};

void RenderTarget::SetInUse(RenderTargetUse use)
{
    switch (use)
    {
    case RTUse_Unused:
    case RTUse_Unused_Cacheable:
        if (Type == RBuffer_Temporary && Cache.ListType < RBCL_LRU)
            pManager->MoveToCacheList(&Cache, RBCL_LRU);
        Unused = 1;
        break;
    case RTUse_InUse:
        if (Type == RBuffer_Temporary)
            pManager->MoveToCacheList(&Cache, RBCL_InUse);
        Unused = 0;
        break;
    }
}

}
}
}
}   // namespace f4m_14233dbf0

// @f4 0x14233de60
namespace f4m_14233de60 {
namespace Scaleform {

class Texture {
public:
    void FUN_14210ec90();
};

namespace Render {

class RenderBufferManager {
public:
    virtual ~RenderBufferManager();
    uint64_t RefCount;
};

namespace RBGenericImpl {

enum RBCacheListType {
    RBCL_Uncached = 0,
    RBCL_InUse = 1,
    RBCL_Reuse_LRU = 2,
    RBCL_Reuse_LRU_2 = 3,
    RBCL_DepthStencil = 4,
    RBCL_Count = 7
};

struct TexturePtr {
    Texture* pObject;
    inline void Clear() { if (pObject) pObject->FUN_14210ec90(); pObject = 0; }
};

struct RenderTargetData {
    virtual ~RenderTargetData();
};

struct RenderBuffer {
    virtual ~RenderBuffer();
    volatile int32_t RefCount;
    int32_t Pad0C;
    int32_t Type;
    int32_t Pad14;
    void* pManager;
    RenderTargetData* pRenderTargetData;
    uint64_t Pad28[8];
    TexturePtr pTexture;
    int32_t Status;

    inline void Evict()
    {
        pTexture.Clear();
        if (pRenderTargetData) {
            delete pRenderTargetData;
            pRenderTargetData = 0;
        }
        Status = 3;
        if (RefCount == 0)
            delete this;
    }
};

struct CacheData {
    CacheData* pPrev;
    CacheData* pNext;
    RenderBuffer* pBuffer;
    int32_t ListType;
    int32_t Pad1C;
    size_t DataSize;

    inline void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<CacheData*>(-1);
        pNext = reinterpret_cast<CacheData*>(-1);
    }
};

struct CacheList {
    CacheData* pPrev;
    CacheData* pNext;

    inline bool IsEmpty() const
    {
        return pNext == reinterpret_cast<const CacheData*>(this);
    }

    inline CacheData* GetFirst() const
    {
        return pNext;
    }
};

class RenderBufferManager : public Scaleform::Render::RenderBufferManager {
public:
    void* pTextureManager;
    size_t CtorReuseLimit;
    size_t ReuseLimit;
    size_t AbsoluteLimit;
    size_t AllocSize;
    int32_t DefImageFormat;
    bool RequirePow2;
    int32_t DepthStencilSizeMode;
    CacheList BufferCache[7];

protected:
    inline void evict(CacheData* pdata)
    {
        pdata->RemoveNode();
        pdata->ListType = RBCL_Uncached;
        AllocSize -= pdata->DataSize;
        pdata->DataSize = 0;

        RenderBuffer* pbuffer = pdata->pBuffer;
        if (pbuffer->Type == 3) {
            pbuffer->pTexture.Clear();
            if (pbuffer->pRenderTargetData) {
                delete pbuffer->pRenderTargetData;
                pbuffer->pRenderTargetData = 0;
            }
            pbuffer->Status = 3;
            if (pbuffer->RefCount == 0)
                delete pbuffer;
        }
        else if (pbuffer->Type == 5)
        {
            RenderBuffer* p = pdata->pBuffer;
            delete p;
        }
    }

    void evictAll(RBCacheListType ltype);
};

// src: PC_PDB_2019 0x14233de60
void RenderBufferManager::evictAll(RBCacheListType ltype)
{
    while (!BufferCache[ltype].IsEmpty()) {
        evict(BufferCache[ltype].GetFirst());
    }
}

}
}
}
}   // namespace f4m_14233de60

// @f4 0x14233df60
namespace f4m_14233df60 {
// src: PC_PDB_2019 0x14233df60 (declaration types; members are read and written at byte offsets)
// Scaleform::Render::RBGenericImpl::RenderBufferManager::evictOverReuseLimit(RBCacheListType) (symbols file)

// Scaleform::RefCountVImpl::Release
void FUN_14210ec90(void*);

enum RenderBufferType14233df60
{
    RBuffer_None,
    RBuffer_Default,
    RBuffer_Temporary,
    RBuffer_Texture,
    RBuffer_User,
    RBuffer_DepthStencil
};

enum RBCacheListType14233df60
{
    RBCL_Uncached = 0
};

// Scaleform::Render::RenderBuffer
class RenderBuffer14233df60
{
public:
    virtual ~RenderBuffer14233df60();

    RenderBufferType14233df60 GetType() const { return Type; }

    volatile int RefCount;              // 0x08
    uint32_t unk0c;
    RenderBufferType14233df60 Type;     // 0x10
};

// Scaleform::Render::RenderTargetData
class RenderTargetData14233df60
{
public:
    virtual ~RenderTargetData14233df60();
};

// Scaleform::Ptr<Texture>
struct TexturePtr14233df60
{
    void* pObject;
    void operator=(void* p)
    {
        if (pObject)
            FUN_14210ec90(pObject);
        pObject = p;
    }
};

// Scaleform::Render::RBGenericImpl::RenderTarget
class RenderTarget14233df60 : public RenderBuffer14233df60
{
public:
    void onEvict()
    {
        pTexture = 0;
        if (pRenderTargetData)
        {
            delete pRenderTargetData;
            pRenderTargetData = 0;
        }
        Status = 3;
        if (RefCount == 0)
            delete this;
    }

    uint8_t pad18[0x08];
    RenderTargetData14233df60* pRenderTargetData;   // 0x20
    uint8_t pad28[0x40];
    TexturePtr14233df60 pTexture;                   // 0x68
    uint32_t Status;                                // 0x70
};

// Scaleform::Render::RBGenericImpl::CacheData
struct CacheData14233df60
{
    CacheData14233df60* pPrev;
    CacheData14233df60* pNext;
    RenderBuffer14233df60* pBuffer;     // 0x10
    RBCacheListType14233df60 ListType;  // 0x18
    size_t BufferSize;                  // 0x20

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (CacheData14233df60*)(size_t)-1;
        pNext = (CacheData14233df60*)(size_t)-1;
    }
};

// Scaleform::List<CacheData>
struct CacheList14233df60
{
    CacheData14233df60* pPrev;
    CacheData14233df60* pNext;

    CacheData14233df60* GetLast() const { return pPrev; }
    bool IsNull(const CacheData14233df60* p) const { return p == (const CacheData14233df60*)this; }
};

// Scaleform::Render::RBGenericImpl::RenderBufferManager
class RenderBufferManager14233df60
{
public:
    void FUN_14233df60(RBCacheListType14233df60 listType);

    void evict(CacheData14233df60* p)
    {
        p->RemoveNode();
        p->ListType = RBCL_Uncached;
        TotalSize -= p->BufferSize;
        p->BufferSize = 0;
        if (p->pBuffer->GetType() == RBuffer_Texture)
            ((RenderTarget14233df60*)p->pBuffer)->onEvict();
        else if (p->pBuffer->GetType() == RBuffer_DepthStencil)
            delete p->pBuffer;
    }

    uint8_t pad00[0x20];
    size_t ReuseLimit;                  // 0x20
    uint8_t pad28[0x08];
    size_t TotalSize;                   // 0x30
    uint8_t pad38[0x10];
    CacheList14233df60 CacheLists[3];   // 0x48
};

void RenderBufferManager14233df60::FUN_14233df60(RBCacheListType14233df60 listType)
{
    while (TotalSize > ReuseLimit)
    {
        CacheData14233df60* p = CacheLists[listType].GetLast();
        if (CacheLists[listType].IsNull(p))
            break;
        evict(p);
    }
}
}   // namespace f4m_14233df60
