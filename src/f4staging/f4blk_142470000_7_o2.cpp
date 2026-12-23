// src/f4staging/f4blk_142470000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>

// @f4 0x1424770c0
namespace f4m_1424770c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphFitter.cpp, GlyphFitter::computeLerpRamp
// src: Scaleform GFx 4.3.28, Src/Render/Render_Containers.h (ArrayUnsafe), Src/Kernel/SF_ArrayPaged.h
// src: PC_PDB_2019 0x1424770c0

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef short SInt16;
typedef unsigned char UByte;

class LinearHeap { public: void* Alloc(UPInt size); };

template<class T> class ArrayUnsafe
{
public:
    void Resize(UPInt size)
    {
        if(size > Size)
        {
            T* newArray = (T*)pHeap->Alloc(size * sizeof(T));
            memset(newArray, 0, size * sizeof(T));
            if (Array && Size)
                memcpy(newArray, Array, Size * sizeof(T));
            Array = newArray;
        }
        Size = size;
    }
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

struct VertexType { SInt16 x, y; };

template<class T, int PageShift, int PtrPoolInc> class ArrayPaged
{
public:
    enum { PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    void FUN_142476e70(UPInt nb);
    inline T* acquireDataPtr()
    {
        UPInt np = Size >> PageShift;
        if(np >= NumPages)
            FUN_142476e70(np);
        return Pages[np] + (Size & PageMask);
    }
    void Clear() { Size = 0; }
    void PushBack(const T& val) { *acquireDataPtr() = val; ++Size; }
    void PopBack() { if(Size) { --Size; } }
    UPInt GetSize() const { return Size; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
    T& At(UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
    T& Back() { return At(Size - 1); }
    void* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

class GlyphFitter
{
public:
    enum FitDir { FitX = 1, FitY = 2 };
    enum DirType { DirCW = 1, DirCCW = 2 };
    void computeLerpRamp(FitDir dir, int unitsPerPixel, int middle, int lowerCaseTop, int upperCaseTop);
    int snapToPixel(int x, int unitsPerPixel)
    {
        return (x + SnappedHeight) / unitsPerPixel * unitsPerPixel - SnappedHeight;
    }

    char pad0[8];
    int NominalFontHeight;
    char LHeapPad[40];
    char ContoursPad[40];
    char VerticesPad[40];
    ArrayUnsafe<UByte> Events;
    ArrayPaged<VertexType, 4, 16> LerpPairs;
    ArrayUnsafe<SInt16> LerpRampX;
    ArrayUnsafe<SInt16> LerpRampY;
    short MinX, MinY, MaxX, MaxY;
    int Direction;
    int UnitsPerPixelX;
    int UnitsPerPixelY;
    int SnappedHeight;
};

void GlyphFitter::computeLerpRamp(FitDir dir, int unitsPerPixel, int middle,
                                  int lowerCaseTop, int upperCaseTop)
{
    LerpPairs.Clear();
    VertexType lerpPair;

    lerpPair.x = SInt16(-SnappedHeight * 4);
    lerpPair.y = SInt16(-SnappedHeight * 4);
    LerpPairs.PushBack(lerpPair);

    int prev  = -32767;
    int top1  = lowerCaseTop;
    int top2  = upperCaseTop;
    int top1s = snapToPixel(top1 + unitsPerPixel, unitsPerPixel);
    int top2s = snapToPixel(top2 + unitsPerPixel, unitsPerPixel);
    int y, snapped;
    int minCoord = (dir == FitX) ? MinX : MinY;
    int minDist = unitsPerPixel + 1;
    UByte event;

    unsigned i;

    for(i = 0; i < Events.GetSize(); ++i)
    {
        y = int(i) + minCoord;
        event = Events[i];

        if(y <= middle || dir == FitX)
        {
            if(event & DirCW)
            {
                if(y > prev + minDist)
                {
                    snapped = snapToPixel(y + unitsPerPixel / 2 + 1, unitsPerPixel);
                    if(LerpPairs.Back().y != snapped)
                    {
                        lerpPair.x = (SInt16)y;
                        lerpPair.y = (SInt16)snapped;
                        LerpPairs.PushBack(lerpPair);
                    }
                    prev = y;
                }
            }
        }
        else
        {
            if(event & DirCCW)
            {
                bool done = false;
                if(top2)
                {
                    if(y >= top2 && y < top2 + minDist)
                    {
                        if(y <= prev + minDist ||
                           LerpPairs.Back().y + unitsPerPixel >= top2s)
                        {
                            LerpPairs.PopBack();
                        }
                        lerpPair.x = (SInt16)y;
                        lerpPair.y = (SInt16)top2s;
                        LerpPairs.PushBack(lerpPair);
                        prev = y;
                        done = true;
                    }
                    else
                    if(y >= top1 && y < top1 + minDist)
                    {
                        if(y <= prev + minDist ||
                           LerpPairs.Back().y + unitsPerPixel >= top1s)
                        {
                            LerpPairs.PopBack();
                        }
                        lerpPair.x = (SInt16)y;
                        lerpPair.y = (SInt16)top1s;
                        LerpPairs.PushBack(lerpPair);
                        prev = y;
                        done = true;
                    }
                }
                if(!done)
                {
                    snapped = snapToPixel(y + unitsPerPixel, unitsPerPixel);
                    if(y <= prev + minDist ||
                       LerpPairs.Back().y + unitsPerPixel >= snapped)
                    {
                        LerpPairs.PopBack();
                    }
                    lerpPair.x = (SInt16)y;
                    lerpPair.y = (SInt16)snapped;
                    LerpPairs.PushBack(lerpPair);
                    prev = y;
                }
            }
        }
    }

    lerpPair.x = SInt16(SnappedHeight * 4);
    lerpPair.y = SInt16(SnappedHeight * 4);
    LerpPairs.PushBack(lerpPair);

    ArrayUnsafe<SInt16>& ramp = (dir == FitX) ? LerpRampX : LerpRampY;
    ramp.Resize(Events.GetSize());

    VertexType v1 = LerpPairs[0];
    VertexType v2 = LerpPairs[1];
    unsigned topIdx = 2;
    for(i = 0; i < Events.GetSize(); ++i)
    {
        y = int(i) + minCoord;
        if(y >= v2.x && topIdx < LerpPairs.GetSize())
        {
            v1 = v2;
            v2 = LerpPairs[topIdx++];
        }
        ramp[i] = SInt16(v1.y + (y - v1.x) * (v2.y - v1.y) / (v2.x - v1.x) - minCoord);
    }
}

}}
}   // namespace f4m_1424770c0

// @f4 0x142477540
namespace f4m_142477540 {
struct Element
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142476dd0(Object* object, uint64_t blockIndex);

Element* FUN_142477540(Object* object)
{
    uint64_t blockIndex = object->count >> 2;
    if (blockIndex >= object->capacity)
    {
        FUN_142476dd0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 3;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142477540

// @f4 0x142477580
namespace f4m_142477580 {
struct Element
{
    uint32_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142476e70(Object* object, uint64_t blockIndex);

Element* FUN_142477580(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_142476e70(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142477580

// @f4 0x1424775c0
namespace f4m_1424775c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphFitter.cpp, GlyphFitter::detectEvents
// src: PC_PDB_2019 0x1424775c0

extern "C" void* memset(void*, int, size_t);

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef unsigned char UByte;
typedef short SInt16;

class LinearHeap;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T> class ArrayUnsafe
{
public:
    void Resize(UPInt size);

    void Zero()
    {
        memset(Array, 0, sizeof(T) * Size);
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

class TessBase
{
    char padBase[8];
};

class GlyphFitter : public TessBase
{
public:
    enum DirType
    {
        DirCW  = 1,
        DirCCW = 2
    };

    enum FitDir
    {
        FitX = 1,
        FitY = 2
    };

    struct VertexType
    {
        SInt16 x,y;
    };

    struct ContourType
    {
        unsigned StartVertex;
        unsigned NumVertices;
    };

    void detectEvents(FitDir dir);

private:
    char                            pad0[48];
    ArrayPaged<ContourType, 2, 4>   Contours;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayUnsafe<UByte>              Events;
    char                            pad1[88];
    SInt16                          MinX, MinY, MaxX, MaxY;
    DirType                         Direction;
};

void GlyphFitter::detectEvents(FitDir dir)
{
    unsigned i, j;
    int idx;
    int minCoord = (dir == FitX) ? MinX : MinY;

    Events.Resize((dir == FitX) ? MaxX - MinX + 1 : MaxY - MinY + 1);
    Events.Zero();

    for(i = 0; i < (unsigned)Contours.GetSize(); ++i)
    {
        const ContourType& c = Contours[i];
        if(c.NumVertices > 2)
        {
            Events[0] = DirCW | DirCCW;

            for(j = 0; j < c.NumVertices; ++j)
            {
                unsigned i1 = j;
                unsigned i2 = (j + 1) % c.NumVertices;
                unsigned i3 = (j + 2) % c.NumVertices;
                VertexType v1 = Vertices[c.StartVertex + i1];
                VertexType v2 = Vertices[c.StartVertex + i2];
                VertexType v3 = Vertices[c.StartVertex + i3];

                if(dir == FitX)
                {
                    SInt16 t;
                    t = v1.x; v1.x = -v1.y; v1.y = t;
                    t = v2.x; v1.x = -v2.y; v2.y = t;
                    t = v3.x; v1.x = -v3.y; v3.y = t;
                }

                bool done = false;
                if((v1.y >= v2.y && v3.y >= v2.y) ||
                   (v1.y <= v2.y && v3.y <= v2.y))
                {
                    idx = v2.y - minCoord;
                    if(v1.x <= v2.x && v2.x <= v3.x)
                    {
                        Events[idx] |= (Direction == DirCW)? DirCCW: DirCW;
                        done = true;
                    }
                    if(v1.x >= v2.x && v2.x >= v3.x)
                    {
                        Events[idx] |= (Direction == DirCW)? DirCW: DirCCW;
                        done = true;
                    }
                }

                if(!done)
                {
                    if(v1.y == v2.y)
                    {
                        idx = v2.y - minCoord;
                        if(v1.x < v2.x)
                            Events[idx] |= (Direction == DirCW)? DirCCW: DirCW;

                        if(v1.x > v2.x)
                            Events[idx] |= (Direction == DirCW)? DirCW: DirCCW;
                    }
                }
            }
        }
    }
}

}}
}   // namespace f4m_1424775c0

// @f4 0x142477830
namespace f4m_142477830 {
// src: PC_PDB_2019 0x142477830
// Drops the closing vertex of a contour whose first and last vertex coincide.

typedef unsigned __int64 UPInt;

namespace Scaleform
{
namespace Render
{
    class TessBase
    {
    public:
        virtual ~TessBase();
    };

    class LinearHeap
    {
    private:
        char m_data[0x28];
    };

    struct ContourType
    {
        unsigned int StartVertex;
        unsigned int NumVertices;
    };

    struct VertexType
    {
        short X;
        short Y;
    };

    class ContourArray
    {
    public:
        ContourType& operator[](UPInt i) const
        {
            return *(ContourType*)((char*)m_ppPages[i >> 2] + (i & 3) * sizeof(ContourType));
        }
        UPInt GetSize() const { return m_uiSize; }
    private:
        char m_pad0[8];
        UPInt m_uiSize;
        char m_pad1[0x10];
        void** m_ppPages;
    };

    class VertexArray
    {
    public:
        VertexType& operator[](UPInt i) const
        {
            return *(VertexType*)((char*)m_ppPages[i >> 4] + (i & 15) * sizeof(VertexType));
        }
    private:
        char m_pad0[8];
        UPInt m_uiSize;
        char m_pad1[0x10];
        void** m_ppPages;
    };

    class GlyphFitter : public TessBase
    {
    public:
        void removeDuplicateClosures(void);
    private:
        int NominalFontHeight;
        LinearHeap LHeap;
        ContourArray Contours;
        VertexArray Vertices;
    };

    void GlyphFitter::removeDuplicateClosures(void)
    {
        for (unsigned int i = 0; i < Contours.GetSize(); ++i)
        {
            ContourType& kContour = Contours[i];
            if (kContour.NumVertices > 2)
            {
                VertexType& kFirst = Vertices[kContour.StartVertex];
                VertexType& kLast = Vertices[kContour.StartVertex + kContour.NumVertices - 1];
                if (kFirst.X == kLast.X && kFirst.Y == kLast.Y)
                    --kContour.NumVertices;
            }
        }
    }
}
}
}   // namespace f4m_142477830

// @f4 0x142477900
namespace f4m_142477900 {
void FUN_14210ebf0(void* object);

struct HandleSlot_142477900
{
    void* value;
};

HandleSlot_142477900* FUN_142477900(HandleSlot_142477900* destination, HandleSlot_142477900* source)
{
    if (destination != nullptr)
    {
        if (source->value != nullptr)
            FUN_14210ebf0(source->value);

        destination->value = source->value;
        return destination;
    }

    return nullptr;
}
}   // namespace f4m_142477900

// @f4 0x142477960
namespace f4m_142477960 {
void FUN_14210ec90(void* object);

void FUN_142477960(void** items, uint64_t count)
{
    if (count == 0)
        return;
    void** cursor = items;
    do {
        void* item = *cursor;
        if (item != 0)
            FUN_14210ec90(item);
        cursor += 1;
        --count;
    } while (count != 0);
}
}   // namespace f4m_142477960

// @f4 0x1424779b0
namespace f4m_1424779b0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1424779b0(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1424779b0

// @f4 0x1424779f0
namespace f4m_1424779f0 {
struct Resource;

struct ResourceReference
{
    Resource* resource;
};

void FUN_14210ebf0(Resource* resource);

ResourceReference* FUN_1424779f0(ResourceReference* result, Resource* resource)
{
    if (resource)
        FUN_14210ebf0(resource);
    result->resource = resource;
    return result;
}
}   // namespace f4m_1424779f0

// @f4 0x142477a60
namespace f4m_142477a60 {
// A sort key keeps a pointer to its text-type implementation and an opaque data word.
struct SortKeyVtable {
    void* reserved;
    void (*initialize)(void* object, int flags);
};

struct SortKeyInterface {
    SortKeyVtable* vtable;
};

struct SortKey {
    SortKeyInterface* pImpl;
    void* Data;
};

extern SortKeyInterface DAT_1438a3050;
extern SortKeyInterface DAT_1438a3060;

// src: PC_PDB_2019 0x142477a60
SortKey* FUN_142477a60(SortKey* self, int textType, bool is3D) {
    self->Data = nullptr;
    if (!is3D) {
        self->pImpl = &DAT_1438a3050;
        DAT_1438a3050.vtable->initialize(&DAT_1438a3050, 0);
    } else {
        self->pImpl = &DAT_1438a3060;
        DAT_1438a3060.vtable->initialize(&DAT_1438a3060, 0);
    }
    return self;
}
}   // namespace f4m_142477a60

// @f4 0x142477ac0
namespace f4m_142477ac0 {
// The engine's refcount-base constructor at +0x00 (called, not inlined).
// src: traced callee
extern "C" void FUN_14232a860(void* self, void* a2, void* a3);

// The primary base: the refcounted core object; its first slot holds the
// primary interface table.  src: reasoned name
struct RefCountedCore {
    void* table;     // 0x00
    uint64_t pad08;  // 0x08

    RefCountedCore(void* a, void* b) { FUN_14232a860(this, a, b); }
};

// The secondary base at +0x10: its first slot holds the secondary interface
// table and its int member sits at +0x50 (absolute +0x60).
// src: reasoned name (layout from the constructor's stores)
struct InterfaceBase {
    void* table;           // 0x00 (absolute +0x10)
    uint8_t pad008[0x48];  // 0x08
    int value;             // 0x50 (absolute +0x60)

    InterfaceBase(int f) : value(f) {}
};

// The two interface tables the object installs.  The primary table's first
// entry is the deleting destructor at 0x142477e30; the secondary table holds
// the adjustor thunk at 0x142477da4.  src: reasoned name (constructor targets)
extern "C" void* DAT_14302b540;
extern "C" void* DAT_14302b548;

// Installs both interface tables into the object's two slots, after the
// refcount core and the interface base are initialized.
// src: reasoned name
struct InterfaceInstaller {
    InterfaceInstaller(RefCountedCore* primary, InterfaceBase* secondary)
    {
        primary->table = &DAT_14302b540;
        secondary->table = &DAT_14302b548;
    }
};

// The 0x80-byte object built by the factory at 0x142478ad0: the two bases,
// then three pointer fields at +0x68.  src: reasoned name
struct BuiltObject : RefCountedCore, InterfaceBase, InterfaceInstaller {
    void* field68;  // 0x68
    void* field70;  // 0x70
    void* field78;  // 0x78

    BuiltObject(void* a, int f, void* b);
};

// Builds the object: core constructor with the two pointers, the interface
// base's int, both interface tables, then the three null fields.
// src: reasoned name
BuiltObject::BuiltObject(void* a, int f, void* b)
    : RefCountedCore(a, b), InterfaceBase(f),
      InterfaceInstaller(static_cast<RefCountedCore*>(this), static_cast<InterfaceBase*>(this)),
      field68(NULL), field70(NULL), field78(NULL)
{
}
}   // namespace f4m_142477ac0

// @f4 0x142477b10
namespace f4m_142477b10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    unsigned char m30; // +0x30
    uint8_t pad31[0x3];
    int m34; // +0x34
    void* m38; // +0x38
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern unsigned char DAT_142f00910[];
extern unsigned char DAT_14302b560[];
extern unsigned char DAT_14302b580[];
void FUN_14239c600(Object*, int);

Object* FUN_142477b10(Object* apArg1)
{
    apArg1->m8 = 1;
    (&apArg1->m0)[0] = DAT_142f00910;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m30 = 1;
    apArg1->m34 = 0;
    FUN_14239c600(apArg1, 0);
    apArg1->m30 = 1;
    (&apArg1->m0)[0] = DAT_14302b560;
    apArg1->m38 = DAT_14302b580;
    (&apArg1->m40)[0] = 0;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace f4m_142477b10

// @f4 0x142477b80
namespace f4m_142477b80 {
extern void* DAT_146577eb0;

struct Released_142477b80 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg);
};

struct InlineRefHandle_142477b80 {
    uint64_t count;
    union {
        void* inlineItems[2];
        struct {
            void** items;
        } heap;
    };
};

void FUN_14210ec90(void* item);

void FUN_142477b80(InlineRefHandle_142477b80* container)
{
    uint64_t count = container->count;
    void** items = count > 2 ? container->heap.items : container->inlineItems;

    while (count != 0) {
        if (*items != 0)
            FUN_14210ec90(*items);
        items++;
        count--;
    }

    if (container->count > 2)
        ((Released_142477b80*)DAT_146577eb0)->unk60(container->heap.items);
}
}   // namespace f4m_142477b80

// @f4 0x142477c30
namespace f4m_142477c30 {
class Type_146577eb0;
struct Object;

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

struct Object
{
	char pad00[0x68];
	unsigned __int64 u68;
};

extern Type_146577eb0* DAT_146577eb0;
void FUN_14232b270(Object*);

void FUN_142477c30(Object* apThis)
{
	unsigned __int64 v0 = apThis->u68;
	DAT_146577eb0->V12(v0);
	FUN_14232b270(apThis);
}
}   // namespace f4m_142477c30

// @f4 0x142477c60
namespace f4m_142477c60 {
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
    uint8_t pad41[0x17];
    void* m58; // +0x58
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
extern unsigned char DAT_14302b560[];
extern unsigned char DAT_14302b580[];
void FUN_14210eae0(void*);
void FUN_14210ec90(void*);
void FUN_142477b80(void*);

void FUN_142477c60(Object* apArg1)
{
    apArg1->m0 = DAT_14302b560;
    apArg1->m38 = DAT_14302b580;
    if (apArg1->m58 != 0)
    {
        FUN_14210ec90(apArg1->m58);
    }
    FUN_142477b80(&apArg1->m40);
    apArg1->m38 = DAT_142eeb0a8;
    apArg1->m0 = DAT_142f00910;
    DAT_146577eb0->vf12((&apArg1->m10)[0]);
    FUN_14210eae0(apArg1);
}
}   // namespace f4m_142477c60

// @f4 0x142477cd0
namespace f4m_142477cd0 {
struct VTableObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, uint32_t* code);
};

extern VTableObject* DAT_146577eb0;

void FUN_142477cd0(uint64_t object, uint64_t source)
{
    uint32_t code = 0x43;
    DAT_146577eb0->unknown070(source, object, &code);
}
}   // namespace f4m_142477cd0

// @f4 0x142477d00
namespace f4m_142477d00 {
uint64_t FUN_14210ec90(uint64_t);

uint64_t FUN_142477d00(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        FUN_14210ec90(value1);
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    return arg1;
}
}   // namespace f4m_142477d00

// @f4 0x142477dc0
namespace f4m_142477dc0 {
uint64_t FUN_140003110(uint64_t);
uint64_t FUN_14210ec90(uint64_t);

uint64_t FUN_142477dc0(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        FUN_14210ec90(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        FUN_140003110(arg1);
    }
    return arg1;
}
}   // namespace f4m_142477dc0

// @f4 0x142477e00
namespace f4m_142477e00 {
void FUN_140003110(void *object);

extern void *DAT_142f008a0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142477e00(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142f008a0;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142477e00

// @f4 0x142477e30
namespace f4m_142477e30 {
extern void* DAT_146577eb0;

void FUN_14232b270(void* pPrimitive);

void* FUN_142477e30(void* pTextLayerPrimitive, uint32_t flags)
{
    void** pHeap = *(void***)DAT_146577eb0;
    ((void (*)(void*, void*))pHeap[0x60 / 8])(DAT_146577eb0, *(void**)((char*)pTextLayerPrimitive + 0x68));
    FUN_14232b270(pTextLayerPrimitive);
    if (flags & 1)
    {
        pHeap = *(void***)DAT_146577eb0;
        ((void (*)(void*, void*))pHeap[0x60 / 8])(DAT_146577eb0, pTextLayerPrimitive);
    }
    return pTextLayerPrimitive;
}
}   // namespace f4m_142477e30

// @f4 0x142477e80
namespace f4m_142477e80 {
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
void FUN_142477c60(void* apThis);

void* FUN_142477e80(void* apThis, unsigned int auiFlags)
{
	FUN_142477c60(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142477e80

// @f4 0x142477ec0
namespace f4m_142477ec0 {
namespace Scaleform
{
	typedef unsigned __int64 UPInt;

	struct ArrayDefaultPolicy
	{
		UPInt GetCapacity() const { return Capacity; }

		UPInt Capacity;
	};

	template <class T, int SID>
	struct AllocatorLH
	{
		static void Construct(void* p, const T& source) { ::new (p) T(source); }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		typedef T ValueType;

		void Reserve(const void* pheapAddr, UPInt newCapacity);

		void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
		{
			UPInt oldSize = Size;
			if (newSize < oldSize)
			{
				if (newSize < (Policy.GetCapacity() >> 1))
				{
					Reserve(pheapAddr, newSize);
				}
			}
			else if (newSize > Policy.GetCapacity())
			{
				Reserve(pheapAddr, newSize + (newSize >> 2));
			}
			Size = newSize;
		}

		ValueType* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
	{
		void PushBack(const T& val)
		{
			this->ResizeNoConstruct(this, this->Size + 1);
			Allocator::Construct(this->Data + this->Size - 1, val);
		}
	};

	template <class ArrayData>
	class ArrayBase
	{
	public:
		typedef typename ArrayData::ValueType ValueType;

		void PushBack(const ValueType& val) { Data.PushBack(val); }

		ArrayData Data;
	};

	template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
	class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
	{
	};

	namespace Render
	{
		class Mesh;
		class BundleEntry;

		class MatrixPoolImpl
		{
		public:
			class HMatrix
			{
			public:
				void* pHandle;
			};
		};

		class Primitive
		{
		public:
			unsigned int GetMeshCount() const { return static_cast<unsigned int>(MeshCount); }
			bool Insert(unsigned int index, Mesh* pmesh, const MatrixPoolImpl::HMatrix& m);

			unsigned char pad00[0x48];
			UPInt MeshCount;
			unsigned char pad50[0x60 - 0x50];
		};

		enum TextLayerType
		{
		};

		class TextLayerPrimitive : public Primitive
		{
		public:
			bool AddEntry(BundleEntry* e, Mesh* pmesh, const MatrixPoolImpl::HMatrix& m);

			TextLayerType Type;
			ArrayLH<BundleEntry*> Entries;
		};
	}
}

// src: PC_PDB_2019 0x142477ec0
bool Scaleform::Render::TextLayerPrimitive::AddEntry(BundleEntry* e, Mesh* pmesh, const MatrixPoolImpl::HMatrix& m)
{
	if (Insert(GetMeshCount(), pmesh, m))
	{
		Entries.PushBack(e);
		return true;
	}
	return false;
}
}   // namespace f4m_142477ec0

// @f4 0x142477f60
namespace f4m_142477f60 {
extern void* DAT_146577eb0;

struct Released_142477f60 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg);
};

struct InlineRefHandle_142477f60 {
    uint64_t count;
    union {
        void* inlineItems[2];
        struct {
            void** items;
        } heap;
    };
};

void FUN_14210ec90(void* item);

void FUN_142477f60(InlineRefHandle_142477f60* container)
{
    uint64_t count = container->count;
    void** items = count > 2 ? container->heap.items : container->inlineItems;

    while (count != 0) {
        if (*items != 0)
            FUN_14210ec90(*items);
        items++;
        count--;
    }

    if (container->count > 2)
        ((Released_142477f60*)DAT_146577eb0)->unk60(container->heap.items);

    container->count = 0;
}
}   // namespace f4m_142477f60

// @f4 0x142477fe0
namespace f4m_142477fe0 {
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

void FUN_142477fe0(ObjectSlot* slot)
{
    void* object = slot->object;
    if (object)
        FUN_14210ec90(object);
    slot->object = 0;
}
}   // namespace f4m_142477fe0
