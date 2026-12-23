// src/f4staging/f4blk_142130000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142137050
namespace f4m_142137050 {
namespace Scaleform
{
namespace Render
{
struct TextureGlyph
{
    virtual ~TextureGlyph();

    unsigned char m_pad[0x38];
};
}

template <class T, int Stat>
struct AllocatorLH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + count * sizeof(T) - sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

// src: PC_PDB_2019 0x142137050
template <>
void ArrayDataBase<Render::TextureGlyph, AllocatorLH<Render::TextureGlyph, 261>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorLH<Render::TextureGlyph, 261>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace f4m_142137050

// @f4 0x142137100
namespace f4m_142137100 {
namespace Scaleform {
namespace Render {

template <class T>
struct RectData {
    T x1, y1, x2, y2;
};

template <class T>
struct Rect : public RectData<T> {
    void SetRect(T ax1, T ay1, T ax2, T ay2) { x1 = ax1; y1 = ay1; x2 = ax2; y2 = ay2; }
    Rect<T>& operator=(const Rect<T>& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
};

}

namespace GFx {

class ShapeDataBase {
public:
    virtual ~ShapeDataBase();
    char pad08[0x20 - 8];
};

class ConstShapeWithStyles : public ShapeDataBase {
public:
    virtual void SetBoundsLocal(const Render::Rect<float>& r);

    unsigned char* Styles;              // 0x20
    unsigned int FillStylesNum;         // 0x28
    unsigned int StrokeStylesNum;       // 0x2c
    Render::Rect<float> Bound;          // 0x30
    Render::Rect<float> RectBound;      // 0x40
};

// src: PC_PDB_2019 0x142137100
void ConstShapeWithStyles::SetBoundsLocal(const Render::Rect<float>& r)
{
    Bound.SetRect(r.x1, r.y1, r.x2, r.y2);
}

}
}
}   // namespace f4m_142137100

// @f4 0x142137130
namespace f4m_142137130 {
// Empty stub: returns immediately without touching any state.
void FUN_142137130() {
}
}   // namespace f4m_142137130

// @f4 0x142137140
namespace f4m_142137140 {
struct Obj_142137140
{
    __int64 f;
};

void FUN_142137140(Obj_142137140* p, __int64 v)
{
    p->f = v;
}
}   // namespace f4m_142137140

// @f4 0x142137150
namespace f4m_142137150 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
};


void* FUN_142137150(Object* apArg1, int apArg2)
{
    void* value = apArg1->m38;
    apArg1->m38->md0 = apArg2;
    return value;
}
}   // namespace f4m_142137150

// @f4 0x142137160
namespace f4m_142137160 {
// src: PC_PDB_2019 0x142137160
namespace Scaleform {
namespace GFx {
namespace MovieDataDef {

class LoadTaskData {
public:
    void SetFileAttributesA(unsigned int attrs);

private:
    unsigned char baseAndEarlierFields[208]; // stand-ins for the base and fields up to offset 0xd0
    unsigned int FileAttributes;            // 0xd0
};

void LoadTaskData::SetFileAttributesA(unsigned int attrs) {
    FileAttributes = attrs;
}

} // namespace MovieDataDef
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142137160

// @f4 0x142137170
namespace f4m_142137170 {
// src: PC_PDB_2019 0x142137170

namespace Scaleform {
namespace GFx {

struct ResourceId {
    unsigned long Id;
};

class Resource {
    int unk00, unk04, unk08, unk0c, unk10, unk14;
};

class CharacterDef : public Resource {
public:
    ResourceId m_Id;
    void SetId(const ResourceId &id);
};

void CharacterDef::SetId(const ResourceId &id)
{
    m_Id = id;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142137170

// @f4 0x142137180
namespace f4m_142137180 {
// src: PC_PDB_2019 0x142137180
namespace Scaleform {
namespace GFx {
class GFxInitImportActions {
public:
    void SetImportIndex(unsigned int);
};
}
}

void Scaleform::GFx::GFxInitImportActions::SetImportIndex(unsigned int value)
{
    *reinterpret_cast<unsigned int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = value;
}
}   // namespace f4m_142137180

// @f4 0x142137190
namespace f4m_142137190 {
struct Object;

struct Object
{
    uint8_t pad0[0x360];
    void* m360; // +0x360
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void FUN_142137190(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m360 != 0)
    {
        FUN_14210ec90(apArg1->m360);
    }
    apArg1->m360 = apArg2;
}
}   // namespace f4m_142137190

// @f4 0x142137200
namespace f4m_142137200 {
namespace Scaleform { namespace Render {
template <class T> class Rect {
public:
    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    Rect& operator=(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
    T x1, y1, x2, y2;
};
}
namespace GFx {
class ConstShapeWithStyles {
public:
    virtual void SetRectBoundsLocal(const Render::Rect<float>& r);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Render::Rect<float> RectBound;   // 40
};
}}

using namespace Scaleform;

// src: PC_PDB_2019 0x142137200
void GFx::ConstShapeWithStyles::SetRectBoundsLocal(const Render::Rect<float>& r) {
    RectBound = r;
}
}   // namespace f4m_142137200

// @f4 0x142137230
namespace f4m_142137230 {
// Empty stub: returns immediately without touching any state.
void FUN_142137230() {
}
}   // namespace f4m_142137230

// @f4 0x142137240
namespace f4m_142137240 {
// src: PC_PDB_2019 0x142137240
// Scaleform::GFx::ButtonDef::SetScale9Grid (Scaleform/GFx/GFx_TagLoaders.cpp): stores the button's scale-9 grid,
// allocating it (from the button's own heap) the first time.

namespace Scaleform
{
    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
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
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo* info);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, unsigned __int64 align,
                                    const AllocInfo* info);
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo& info)
        {
            return DAT_146577eb0->AllocAutoHeap(p, size, &info);
        }
    };

    // src: Scaleform SDK (MemAddressPtr: the address whose heap SF_HEAP_AUTO_NEW allocates from)
    struct MemAddressStub;
    typedef MemAddressStub* MemAddressPtr;

    // src: PC_PDB_2019 (NewOverrideBase<Stat>, reduced to its auto-heap operator new)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(size_t size, MemAddressPtr addr) { return Memory::AllocAutoHeap(addr, size, AllocInfo(Stat)); }
        void operator delete(void* p, MemAddressPtr addr);
    };

    namespace Render
    {
        // src: Scaleform SDK (RectData<T> / Rect<T>)
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(const Rect<T>& rc) { SetRect(rc); }
            void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
            const Rect<T>& operator=(const Rect<T>& rc)
            {
                SetRect(rc);
                return *this;
            }
        };
    }

    typedef Render::Rect<float> RectF;

    namespace GFx
    {
        // src: Scaleform SDK (Scale9Grid: a rectangle allocated with the character-definition memory stat)
        class Scale9Grid : public RectF, public NewOverrideBase<258>
        {
        public:
            Scale9Grid(const RectF& r) : RectF(r) {}
        };

        // src: PC_PDB_2019 (Scaleform::GFx::ButtonDef, reduced)
        class ButtonDef
        {
        public:
            void SetScale9Grid(const RectF& r);

            void* vtable;            // 00 CharacterDef
            char CharacterDefData[0x50 - 0x08];
            Scale9Grid* pScale9Grid;   // 50
            bool Menu;               // 58
        };

        void ButtonDef::SetScale9Grid(const RectF& r)
        {
            if (pScale9Grid == 0)
                pScale9Grid = new ((MemAddressPtr)(void*)this) Scale9Grid(r);
            else
                pScale9Grid->SetRect(r);
        }
    }
}
}   // namespace f4m_142137240

// @f4 0x1421372f0
namespace f4m_1421372f0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo {
    unsigned StatId;
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

class MemoryHeap {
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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class Memory {
public:
    static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
};

namespace Render {

template <class T>
struct RectData {
    T x1, y1, x2, y2;
};

template <class T>
struct Rect : public RectData<T> {
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    Rect<T>& operator=(const Rect<T>& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
};

}

namespace GFx {

struct Scale9Grid : public Render::Rect<float> {
};

class SpriteDef
{
public:
    void SetScale9Grid(const Render::Rect<float>& r);

    char pad00[0x50];
    Scale9Grid* pScale9Grid;        // 0x50
};

void SpriteDef::SetScale9Grid(const Render::Rect<float>& r)
{
    if (!pScale9Grid)
    {
        Scale9Grid* pGrid = static_cast<Scale9Grid*>(Memory::AllocAutoHeap(this, 0x10, AllocInfo(0x102)));
        pScale9Grid = pGrid ? new (pGrid) Scale9Grid : 0;
    }
    Scale9Grid* g = pScale9Grid;
    float d = r.y2; float c = r.x2; float b = r.y1; float a = r.x1;
    g->x1 = a; g->y1 = b; g->x2 = c; g->y2 = d;
}

}}
}   // namespace f4m_1421372f0

// @f4 0x1421373d0
namespace f4m_1421373d0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421373d0() {
}
}   // namespace f4m_1421373d0

// @f4 0x1421373e0
namespace f4m_1421373e0 {
void FUN_142317770(void*, void*, unsigned char);

void FUN_1421373e0(void* apArg1, void* apArg2)
{
    FUN_142317770(apArg1, apArg2, 6);
}
}   // namespace f4m_1421373e0

// @f4 0x1421373f0
namespace f4m_1421373f0 {
void FUN_142317770(void*, void*, unsigned char);

void FUN_1421373f0(void* apArg1, void* apArg2)
{
    FUN_142317770(apArg1, apArg2, 3);
}
}   // namespace f4m_1421373f0

// @f4 0x142137400
namespace f4m_142137400 {
void FUN_1423181e0(void*, void*, unsigned char);

void FUN_142137400(void* apArg1, void* apArg2)
{
    FUN_1423181e0(apArg1, apArg2, 6);
}
}   // namespace f4m_142137400

// @f4 0x142137410
namespace f4m_142137410 {
void FUN_1423181e0(void*, void*, unsigned char);

void FUN_142137410(void* apArg1, void* apArg2)
{
    FUN_1423181e0(apArg1, apArg2, 3);
}
}   // namespace f4m_142137410

// @f4 0x142137420
namespace f4m_142137420 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142137420();
};

int BGSActionData::FUN_142137420() {
    return 0;
}
}   // namespace f4m_142137420

// @f4 0x142137430
namespace f4m_142137430 {
int FUN_142137430(int apArg1, int apArg2)
{
    return ((unsigned int)apArg2 < (unsigned int)apArg1 ? apArg1 : apArg2);
}
}   // namespace f4m_142137430

// @f4 0x142137440
namespace f4m_142137440 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142137440(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142137440

// @f4 0x142137460
namespace f4m_142137460 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142137460(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142137460

// @f4 0x142137480
namespace f4m_142137480 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_142137480(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142137480

// @f4 0x142137490
namespace f4m_142137490 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142137490(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142137490

// @f4 0x1421374b0
namespace f4m_1421374b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421374b0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421374b0

// @f4 0x1421374d0
namespace f4m_1421374d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421374d0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421374d0

// @f4 0x1421374f0
namespace f4m_1421374f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421374f0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421374f0

// @f4 0x142137510
namespace f4m_142137510 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142137510(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142137510

// @f4 0x142137530
namespace f4m_142137530 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142137530(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142137530

// @f4 0x142137550
namespace f4m_142137550 {
// Intrusive list of textures.
class TextureList
{
public:
    TextureList();

    struct Node
    {
        Node* pNext;   // 0x00
        Node* pPrev;   // 0x08
    };

    Node Root;   // 0x00
};

// src: PC_PDB_2019 0x142137550
TextureList::TextureList()
{
    Node* pRoot = this ? (Node*)((char*)this - 0x10) : 0;
    Root.pNext = pRoot;
    Root.pPrev = pRoot;
}
}   // namespace f4m_142137550

// @f4 0x142137580
namespace f4m_142137580 {
struct ListLinks_142137580
{
    ListLinks_142137580* links[2];                 
};

ListLinks_142137580* FUN_142137580(ListLinks_142137580* node)
{
    ListLinks_142137580* target = node ? node - 1 : 0;
    node->links[0] = target;
    node->links[1] = target;
    return node;
}
}   // namespace f4m_142137580

// @f4 0x1421375b0
namespace f4m_1421375b0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* FUN_1421375b0(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1421375b0

// @f4 0x142137610
namespace f4m_142137610 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142137610(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_142137610

// @f4 0x142137650
namespace f4m_142137650 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142137650(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_142137650

// @f4 0x1421377d0
namespace f4m_1421377d0 {
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ebb328[];

struct Image
{
    virtual void vf0();
    virtual void AddRef();
};

struct ImageUpdate
{
    void* volatile vftable;
    int volatile RefCount;
    Image* pImage;

    ImageUpdate* FUN_1421377d0(Image* pimage);
};

ImageUpdate* ImageUpdate::FUN_1421377d0(Image* pimage)
{
    vftable = DAT_142d274a0;
    RefCount = 1;
    vftable = DAT_142ebb328;
    if (pimage != 0)
        pimage->AddRef();
    pImage = pimage;
    return this;
}
}   // namespace f4m_1421377d0

// @f4 0x142137bc0
namespace f4m_142137bc0 {
extern void* DAT_142ebb300;
extern const void* const DAT_142d274a0[];

struct RefCountObject
{
    const void* const* vtable; 
    volatile uint32_t refCount;
    uint32_t unk0C;
    void* unk10;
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
};

void FUN_14211e2e0(void* object, int mode);
void FUN_14203e9b0(void* object, uint8_t flag, int mode);
void FUN_14203ed20(void* object);

void* FUN_142137bc0(RefCountObject* object, void* arg)
{
    object->unk10 = arg;
    object->vtable = DAT_142d274a0;
    object->refCount = 1;
    object->vtable = reinterpret_cast<const void* const*>(&DAT_142ebb300);
    FUN_14211e2e0(&object->unk18, 0);
    FUN_14203e9b0(&object->unk40, 1, 0);
    FUN_14203ed20(&object->unk68);
    return object;
}
}   // namespace f4m_142137bc0

// @f4 0x142137e00
namespace f4m_142137e00 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};
typedef void (*Callback)(__int64);

extern unsigned char DAT_142ee8268[];
extern __int64 DAT_146577eb0;
void FUN_14210ead0(__int64);
void FUN_14210ec90(__int64);

void FUN_142137e00(__int64 obj)
{
    *(__int64*)obj = (__int64)DAT_142ee8268;
    __int64 ptr = _InterlockedExchange64((__int64*)((char*)obj + 0x10), (__int64)(unsigned int)0);
    if (ptr != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)ptr + 0x40))(ptr);
        FUN_14210ec90(ptr);
    }
    __int64 value = *(__int64*)((char*)obj + 0x20);
    if (value != 0) {
        ((VObject*)DAT_146577eb0)->Unk_0C(value);
    }
    FUN_14210ead0(obj);
}
}   // namespace f4m_142137e00

// @f4 0x142137e70
namespace f4m_142137e70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

void FUN_14210ead0(void*);

void FUN_142137e70(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2();
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142137e70

// @f4 0x142137ea0
namespace f4m_142137ea0 {
struct Object_142138f80;

extern Object_142138f80* DAT_146577eb0;
extern void FUN_14210ec90(void* ptr);

struct PtrArray_142137ea0 {
    void** data;
    uint64_t count;
};

void FUN_142137ea0(PtrArray_142137ea0* array)
{
    uint32_t i = 0;
    if (array->count > 0) {
        do {
            uintptr_t value = (uintptr_t)array->data[i];
            if (value & 1) {
                void** obj = (void**)(value & ~(uintptr_t)1);
                void (*fn)(void*) = *(void (**)(void*))((uint8_t*)*obj + 0x10);
                fn(obj);
            } else {
                FUN_14210ec90((void*)value);
            }
            ++i;
        } while ((uint64_t)i < array->count);
    }
    void** vtable = *(void***)DAT_146577eb0;
    void (*freeFn)(void*, void*) = *(void (**)(void*, void*))((uint8_t*)vtable + 0x60);
    freeFn(DAT_146577eb0, array->data);
}
}   // namespace f4m_142137ea0

// @f4 0x142137f20
namespace f4m_142137f20 {
struct Manager_142137f20
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void deallocate(void* ptr) = 0;
};

struct RefCounter_142137f20
{
    long refCount; 
};

struct RefCountVImpl_142137f20
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
};

struct RawImage_142137f20
{
    const void* const* vtable; 
    uint64_t unk08; 
    RefCountVImpl_142137f20* binding; 
    uint64_t unk18; 
    void* unk20; 
    uint64_t unk28; 
    uint8_t flags; 
    void* data; 
    RefCounter_142137f20* counter; 
    uint8_t inlineData[0x20]; 
};

extern const void* const DAT_142ebb430[];
extern const void* const DAT_142ee8268[];
extern Manager_142137f20* DAT_146577eb0;

void FUN_14213d810(RawImage_142137f20* object);
void FUN_14210ec90(RefCountVImpl_142137f20* object);
RawImage_142137f20* FUN_14210ead0(RawImage_142137f20* object);

// src: PC_PDB_2019 0x142137f20
RawImage_142137f20* FUN_142137f20(RawImage_142137f20* object)
{
    object->vtable = DAT_142ebb430;
    FUN_14213d810(object);

    uint8_t flags = object->flags;
    if (flags & 2) {
        void* oldData = object->data;
        object->flags = flags & 0xFD;
        DAT_146577eb0->deallocate(oldData);
    }

    object->data = &object->inlineData;

    RefCounter_142137f20* counter = (&object->counter)[0];
    if (counter != 0) {
        if (_InterlockedDecrement(&counter->refCount) == 0)
            DAT_146577eb0->deallocate(counter);
    }

    RefCountVImpl_142137f20* previous = 0;
    object->vtable = DAT_142ee8268;
    previous = (RefCountVImpl_142137f20*)_InterlockedExchangePointer(reinterpret_cast<void**>(&object->binding), previous);

    if (previous != 0) {
        previous->unk40();
        FUN_14210ec90(previous);
    }

    void* extra = object->unk20;
    if (extra != 0)
        DAT_146577eb0->deallocate(extra);

    return FUN_14210ead0(object);
}
}   // namespace f4m_142137f20
