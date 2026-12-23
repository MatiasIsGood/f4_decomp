// src/f4staging/f4blk_142430000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x142433214
namespace f4m_142433214 {
namespace Scaleform {
namespace Render {

struct GlyphCachePrimaryBase_142433214 {
    virtual ~GlyphCachePrimaryBase_142433214();
    char pad[0x8];
};

struct GlyphCacheSecondaryBase_142433214 {
    virtual ~GlyphCacheSecondaryBase_142433214();
};

class GlyphCache : public GlyphCachePrimaryBase_142433214, public GlyphCacheSecondaryBase_142433214 {
public:
    // src: RTTI 0x142433214
    virtual ~GlyphCache();
};

} // namespace Render
} // namespace Scaleform

template <class T>
void InstantiateVtable_142433214() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142433214<Scaleform::Render::GlyphCache>();
}   // namespace f4m_142433214

// @f4 0x142433220
namespace f4m_142433220 {
namespace Scaleform {
namespace Render {

struct GlyphCachePrimaryBase_142433220 {
    virtual ~GlyphCachePrimaryBase_142433220();
    char pad[0x10];
};

struct GlyphCacheSecondaryBase_142433220 {
    virtual ~GlyphCacheSecondaryBase_142433220();
};

class GlyphCache : public GlyphCachePrimaryBase_142433220, public GlyphCacheSecondaryBase_142433220 {
public:
    // src: RTTI 0x142433220
    virtual ~GlyphCache();
};

} // namespace Render
} // namespace Scaleform

template <class T>
void InstantiateVtable_142433220() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142433220<Scaleform::Render::GlyphCache>();
}   // namespace f4m_142433220

// @f4 0x14243322c
namespace f4m_14243322c {
namespace Scaleform {
    // src: reasoned from the reference-counted primary base and its size
    template <class T, int Stat>
    class RefCountBase
    {
    public:
        virtual ~RefCountBase();
        int RefCount;
    };

    namespace Render {
        // src: PC_PDB_2019 0x142f1af90
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
        };

        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            MeshProvider_RCImpl();
            MeshProvider_RCImpl(const MeshProvider_RCImpl&);
            virtual ~MeshProvider_RCImpl();
        };

        // src: PC_PDB_2019 0x142433650
        // src: PC_PDB_2019 0x14243322c
        // Destruction through MeshProvider adjusts to the complete glyph shape.
        struct VectorGlyphShape : MeshProvider_RCImpl
        {
            template <class Provider>
            explicit VectorGlyphShape(const Provider& provider) : MeshProvider_RCImpl(provider) {}
            virtual ~VectorGlyphShape();
        };

        template VectorGlyphShape::VectorGlyphShape(const MeshProvider_RCImpl&);
    }
}
}   // namespace f4m_14243322c

// @f4 0x142433240
namespace f4m_142433240 {
extern "C" void FUN_140003110(void* ptr);

struct Cls_142433240 {
    void* ptr;
};

extern "C" Cls_142433240* FUN_142433240(Cls_142433240* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(static_cast<uint8_t*>(p) + 0x10);
        void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(vtbl[2]);
        fn(static_cast<uint8_t*>(p) + 0x10);
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142433240

// @f4 0x142433280
namespace f4m_142433280 {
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

void* FUN_142433280(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142433280

// @f4 0x1424332c0
namespace f4m_1424332c0 {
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

void* FUN_1424332c0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424332c0

// @f4 0x142433300
namespace f4m_142433300 {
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

void* FUN_142433300(void* apThis, unsigned int auiFlags)
{
	FUN_14210eae0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142433300

// @f4 0x142433340
namespace f4m_142433340 {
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

void* FUN_142433340(void* apThis, unsigned int auiFlags)
{
	FUN_14210eae0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142433340

// @f4 0x142433380
namespace f4m_142433380 {
extern "C" void FUN_1420674f0(void* self);
extern "C" void FUN_1420672e0(void* self);
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_142433380 {
    uint8_t unk00[0x30];
    uint64_t unk30;
    uint8_t unk38[0x10];
    uint64_t unk48;
};

extern "C" Cls_142433380* FUN_142433380(Cls_142433380* self, uint32_t flags)
{
    FUN_1420674f0(reinterpret_cast<uint8_t*>(self) + 0x48);
    FUN_1420672e0(reinterpret_cast<uint8_t*>(self) + 0x30);
    FUN_14210ead0(self);
    if (flags & 1) {
        void* obj = DAT_146577eb0;
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(obj, self);
    }
    return self;
}
}   // namespace f4m_142433380

// @f4 0x1424333d0
namespace f4m_1424333d0 {
void FUN_140003110(void *object);

extern void *DAT_142f1ae90;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1424333d0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142f1ae90;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1424333d0

// @f4 0x142433400
namespace f4m_142433400 {
extern void* DAT_142f1b000[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142433400(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1b000;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142433400

// @f4 0x142433430
namespace f4m_142433430 {
extern "C" void* DAT_142f1b1f8;
extern "C" void FUN_142423890(void* self);
extern "C" void FUN_14211e360(void* self);
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_142433430 {
    void* vtable;
    uint64_t unk08;
    uint8_t unk10[0x10];
};

extern "C" Cls_142433430* FUN_142433430(Cls_142433430* self, uint32_t flags)
{
    self->vtable = &DAT_142f1b1f8;
    FUN_142423890(self);
    FUN_14211e360(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_14210ead0(self);
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace f4m_142433430

// @f4 0x142433490
namespace f4m_142433490 {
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
void FUN_1424327c0(void* apThis);

void* FUN_142433490(void* apThis, unsigned int auiFlags)
{
	FUN_1424327c0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142433490

// @f4 0x1424334d0
namespace f4m_1424334d0 {
extern void* DAT_142f1b020[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1424334d0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1b020;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1424334d0

// @f4 0x142433500
namespace f4m_142433500 {
extern void* DAT_142f1b000[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142433500(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1b000;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142433500

// @f4 0x142433530
namespace f4m_142433530 {
extern "C" void* DAT_146577eb0;
extern "C" void FUN_14210eae0(void* self);

struct Cls_142433530 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" Cls_142433530* FUN_142433530(Cls_142433530* self, uint32_t flags)
{
    void* mgr = DAT_146577eb0;
    void** vt = *reinterpret_cast<void***>(mgr);
    typedef void (*Fn60)(void*, void*);
    reinterpret_cast<Fn60>(vt[0xc])(mgr, self->unk10);
    FUN_14210eae0(self);
    if (flags & 1) {
        void* mgr2 = DAT_146577eb0;
        void** vt2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<Fn60>(vt2[0xc])(mgr2, self);
    }
    return self;
}
}   // namespace f4m_142433530

// @f4 0x142433580
namespace f4m_142433580 {
// The engine-wide block allocator interface.
class BlockAllocator {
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
    virtual void Unk0B();
    virtual void Free(void* memory);
};

extern BlockAllocator* DAT_146577eb0;

struct PooledNode {
    uint8_t unk00[0x30];
    uint8_t children[0x18];
    uint8_t links[0x18];
    void* buffer;
};

void FUN_1420674f0(void* links);
void FUN_1420672e0(void* children);
void FUN_14210ead0(PooledNode* node);

// The node's deleting destructor: frees its buffer, destroys its members and base, and frees the node when asked.
PooledNode* FUN_142433580(PooledNode* node, uint32_t flags) {
    DAT_146577eb0->Free(node->buffer);
    FUN_1420674f0(node->links);
    FUN_1420672e0(node->children);
    FUN_14210ead0(node);
    if (flags & 1) {
        DAT_146577eb0->Free(node);
    }
    return node;
}
}   // namespace f4m_142433580

// @f4 0x1424335e0
namespace f4m_1424335e0 {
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
void FUN_142137e00(void* apThis);

void* FUN_1424335e0(void* apThis, unsigned int auiFlags)
{
	FUN_142137e00(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424335e0

// @f4 0x142433620
namespace f4m_142433620 {
extern void* DAT_142eeade0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142433620(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeade0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142433620

// @f4 0x142433650
namespace f4m_142433650 {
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
void FUN_142432c60(void* apThis);

void* FUN_142433650(void* apThis, unsigned int auiFlags)
{
	FUN_142432c60(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142433650

// @f4 0x142433690
namespace f4m_142433690 {
class FUN_142433690_Child
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual void SetSize(float x, float y); // 0x20
};

// Reasoned: stores the size (0x18) and passes it, scaled (0x10), to the child (0x08).
struct FUN_142433690_Object
{
    void FUN_142433690(float x, float y);

    uint64_t             unk00;
    FUN_142433690_Child* child;  // 0x08
    float                scaleX; // 0x10
    float                scaleY; // 0x14
    float                x;      // 0x18
    float                y;      // 0x1c
};

void FUN_142433690_Object::FUN_142433690(float newX, float newY)
{
    x = newX;
    y = newY;
    child->SetSize(newX * scaleX, newY * scaleY);
}
}   // namespace f4m_142433690

// @f4 0x1424336c0
namespace f4m_1424336c0 {
struct Cls_1424336c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" bool FUN_1424336c0(Cls_1424336c0* self, uint32_t a2, uint32_t a3, uint32_t* a4, uint32_t* a5)
{
    uint32_t ecx = self->unk08;
    if (ecx + a2 <= self->unk00) {
        uint32_t r10d = self->unk0c + a3;
        if (r10d <= self->unk04) {
            *a4 = ecx;
            *a5 = self->unk0c;
            self->unk08 += a2;
            if (a3 > self->unk10) {
                self->unk10 = a3;
            }
            return true;
        }
    }
    self->unk0c += self->unk10;
    uint32_t eax = self->unk0c;
    if (eax + a3 <= self->unk04) {
        *a4 = 0;
        *a5 = self->unk0c;
        self->unk08 = a2;
        self->unk10 = a3;
        return true;
    }
    return false;
}
}   // namespace f4m_1424336c0

// @f4 0x1424337c0
namespace f4m_1424337c0 {
class PinnedArrayAllocator;
void FUN_1424337d0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1424337c0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1424337c0()
{
    FUN_1424337d0(allocator);
}
}   // namespace f4m_1424337c0

// @f4 0x1424337d0
namespace f4m_1424337d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::ApplyInUseList (line 791)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_List.h (ListNode, List), Src/Render/Render_TextMeshProvider.h (flags)
// src: PC_PDB_2019 0x1424337d0
namespace Scaleform {

typedef size_t UPInt;

template <class T>
class ListNode
{
public:
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void InsertNodeBefore(T* p)
    {
        p->pNext          = pNext->pPrev; // this
        p->pPrev          = pPrev;
        pPrev->pNext      = p;
        pPrev             = p;
    }
};

template <class T, class B = T>
class List
{
public:
    typedef T ValueType;
    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
    ValueType* GetFirst() { return (ValueType*)Root.pNext; }
    bool IsNull(const ValueType* p) const { return p == (const T*)(const B*)&Root; }
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }

    ListNode<B> Root;
};

namespace Render {

class MeshProvider
{
public:
    virtual ~MeshProvider();
};

class TextMeshProvider : public MeshProvider, public ListNode<TextMeshProvider>
{
public:
    enum BatchFlags
    {
        BF_InUseList = 0x0002,
        BF_InPinList = 0x0004
    };

    void SetInUseList(bool f) { if (f) Flags |= BF_InUseList; else Flags &= ~BF_InUseList; }
    void SetInPinList(bool f) { if (f) Flags |= BF_InPinList; else Flags &= ~BF_InPinList; }
    bool IsInUseList() const  { return (Flags & (BF_InUseList | BF_InPinList)) == BF_InUseList; }
    bool IsInUse() const;
    void PinSlots();

    unsigned char pad18[8];
    unsigned      Flags;
};

class GlyphCache
{
public:
    void ApplyInUseList();

    unsigned char                         pad00[0x1240];
    List<TextMeshProvider>                TextInUse;
    List<TextMeshProvider>                TextInPin;
};

void GlyphCache::ApplyInUseList()
{
    TextMeshProvider* tm = TextInUse.GetFirst();
    while (!TextInUse.IsNull(tm))
    {
        TextMeshProvider* next = tm->pNext;
        tm->SetInUseList(false);
        tm->PinSlots();
        TextInPin.PushBack(tm);
        tm->SetInPinList(true);
        tm = next;
    }
    TextInUse.Clear();
}

}
}
}   // namespace f4m_1424337d0

// @f4 0x142433890
namespace f4m_142433890 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_14243a600(Container* object, void* context, uint64_t size);

void FUN_142433890(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_14243a600(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_14243a600(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142433890

// @f4 0x1424339b0
namespace f4m_1424339b0 {
class ObjectBase_1424339b0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Object_1424339b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    ObjectBase_1424339b0 unk10;      
};

struct Slot_1424339b0
{
    int64_t key;                     
    uint64_t unk08;                  
    Object_1424339b0* obj;           
};

struct Table_1424339b0
{
    uint64_t unk00;                  
    uint64_t lastIndex;              
    Slot_1424339b0 slots[1];         
};

class MemoryManager_1424339b0
{
public:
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
    virtual void unk60(void* block);
};

class HandleManager_1424339b0;

extern HandleManager_1424339b0* DAT_146577eb0;

void FUN_1424339b0(Table_1424339b0** self)
{
    Table_1424339b0* table = *self;
    if (table)
    {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            Slot_1424339b0& slot = (*self)->slots[index];
            if (slot.key != -2)
            {
                Object_1424339b0* obj = slot.obj;
                if (obj)
                    obj->unk10.unk10();
                slot.key = -2;
            }
        }
        ((MemoryManager_1424339b0*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1424339b0

// @f4 0x142433a40
namespace f4m_142433a40 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ChildObject
{
    uint8_t unknown000[0x10];
    VirtualObject virtualObject;
};

struct ObjectHolder
{
    VirtualObject* object;
    uint8_t unknown008[0x8];
    ChildObject* child;
};

void FUN_142433a40(ObjectHolder* holder)
{
    ChildObject* child = holder->child;
    if (child != NULL)
        child->virtualObject.unknown010();
    holder->object = (VirtualObject*)-2;
}
}   // namespace f4m_142433a40

// @f4 0x142433ac0
namespace f4m_142433ac0 {
extern "C" {
    void FUN_14210ec90(void* param);
}

void FUN_142433ac0(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        FUN_14210ec90(sub_ptr);
    }
    *param = nullptr;
}
}   // namespace f4m_142433ac0

// @f4 0x142433af0
namespace f4m_142433af0 {
// Does nothing (an empty override or callback).
void FUN_142433af0()
{
}
}   // namespace f4m_142433af0

// @f4 0x142433b00
namespace f4m_142433b00 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields8And10(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
}
}   // namespace f4m_142433b00

// @f4 0x142433b10
namespace f4m_142433b10 {
// The heap the engine allocates from.  src: reasoned name (the global heap the
// allocation helpers in this build share); its Free entry sits at vtable 0x60.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
};

extern IMemoryHeap* DAT_146577eb0;

struct HeapPointerBlock {
    void* link00;
    void* link08;
    size_t count;
    void* link18;
    void** items;
};

void FUN_142433b10(HeapPointerBlock* self)
{
    if (self->count != 0) {
        void** item = self->items + self->count - 1;
        for (; self->count != 0; --item) {
            --self->count;
            DAT_146577eb0->Free(*item);
        }
        --self->count;
        DAT_146577eb0->Free(self->items);
    }
    self->link18 = 0;
    self->count = 0;
    self->link08 = 0;
    self->items = 0;
}
}   // namespace f4m_142433b10

// @f4 0x142433ba0
namespace f4m_142433ba0 {
extern "C" void FUN_1424374c0(void* self);
extern "C" void FUN_142473bf0(void* self);
extern "C" void FUN_1424339b0(void* self);

struct Cls_142433ba0 {
    uint8_t unk00[0x11d4];
    uint32_t unk11d4;
    uint32_t unk11d8;
    uint32_t unk11dc;
    uint8_t unk11e0[0x10];
    uint32_t unk11f0;
    uint32_t unk11f4;
    uint8_t unk11f8[0x20];
    uint32_t unk1218;
    uint32_t unk121c;
    uint8_t unk1220[0x50];
    void* unk1270;
    void* unk1278;
    uint8_t unk1280[0x8];
};

extern "C" void FUN_142433ba0(Cls_142433ba0* self)
{
    FUN_1424374c0(reinterpret_cast<uint8_t*>(self) - 0x18);
    FUN_142473bf0(reinterpret_cast<uint8_t*>(self) + 0x1080);
    self->unk11d4 = 0;
    self->unk11d8 = 0;
    self->unk11dc = 0;
    self->unk11f0 = 0;
    self->unk11f4 = 0;
    self->unk1218 = 0;
    self->unk121c = 0;
    void* rcx = reinterpret_cast<uint8_t*>(self) + 0x1270;
    void* rax = nullptr;
    if (rcx != nullptr) {
        rax = reinterpret_cast<uint8_t*>(rcx) - 0x28;
    }
    *reinterpret_cast<void**>(rcx) = rax;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 8) = rax;
    FUN_1424339b0(reinterpret_cast<uint8_t*>(self) + 0x1280);
}
}   // namespace f4m_142433ba0

// @f4 0x142433c20
namespace f4m_142433c20 {
// Does nothing (an empty override or callback).
void FUN_142433c20()
{
}
}   // namespace f4m_142433c20

// @f4 0x142433c30
namespace f4m_142433c30 {
// Pair of same-shaped records this copy moves between.
struct WordRecord {
    uint32_t value;  // 0x00
};

void FUN_142433c30(WordRecord* target, const WordRecord* source)
{
    target->value = source->value;
}
}   // namespace f4m_142433c30

// @f4 0x142433c40
namespace f4m_142433c40 {
struct DataBlock7
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" void FUN_142433c40(DataBlock7* dest, DataBlock7* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;
    dest->field18 = src->field18;
}
}   // namespace f4m_142433c40

// @f4 0x142433c70
namespace f4m_142433c70 {
// Does nothing (an empty override or callback).
void FUN_142433c70()
{
}
}   // namespace f4m_142433c70

// @f4 0x142433c80
namespace f4m_142433c80 {
// Does nothing (an empty override or callback).
void FUN_142433c80()
{
}
}   // namespace f4m_142433c80

// @f4 0x142433c90
namespace f4m_142433c90 {
struct PixelCopyRegion { unsigned char* data; unsigned int pitch; unsigned int x; unsigned int y; };
// src: reasoned name; copies bytes into a pitched region at a relative pixel offset.
void CopyPitchedRegionBytes(PixelCopyRegion* region, unsigned int x, unsigned int y,
    unsigned int count, const void* source)
{
    unsigned __int64 offset = (region->y + y) * region->pitch;
    offset += region->x;
    offset += x;
    memcpy(region->data + offset, source, count);
}
}   // namespace f4m_142433c90

// @f4 0x142433cc0
namespace f4m_142433cc0 {
struct FUN_142433cc0_Struct {
    uint8_t* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void FUN_142433cc0(FUN_142433cc0_Struct* self, uint32_t x, uint32_t y, uint32_t count, uint8_t* src)
{
    uint32_t a = self->unk10 + x;
    uint32_t b = self->unk0c;
    uint32_t c = a * self->unk08;
    uint64_t offset = (uint64_t)c + b + y;
    uint8_t* dst = self->unk00 + offset;
    do {
        *dst = *src;
        src++;
        dst += self->unk08;
    } while (--count);
}
}   // namespace f4m_142433cc0

// @f4 0x142433d00
namespace f4m_142433d00 {
// Scaleform::Render::GlyphTextureImage vftable
extern const void* const DAT_142f1b0c0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        ArrayData() : Data(0), Size(0) {}

        void Resize(UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }
        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    namespace Render
    {
        class Texture;
        template <class T>
        class Matrix2x4;

        class ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync();
        };

        enum ImageFormat
        {
            Image_None,
            Image_A8 = 9
        };

        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Texture;

        class Image : public ImageBase
        {
        public:
            Image(ImageUpdateSync* sync = 0) : pUpdateSync(sync), pInverseMatrix(0) {}
            virtual ~Image();

        protected:
            void initTexture_NoAddRef(Texture* ptexture);

        public:

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct TextureFormat
        {
            struct Mapping;
        };

        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, TextureFormat::Mapping* pmapping = 0);
        };

        class GlyphCache;

        class TextureImage : public Image
        {
        public:
            TextureImage(ImageFormat format, const Size<unsigned long>& size, unsigned use, ImageUpdateSync* sync = 0)
                : Image(sync), Format(format), ISize(size), Use(use) {}
            virtual ~TextureImage();

            ImageFormat Format;
            Size<unsigned long> ISize;
            unsigned Use;
        };

        // The game's GlyphTextureImage vftable (DAT_142f1b0c0) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) GlyphTextureImage : public TextureImage
        {
        public:
            GlyphTextureImage(GlyphCache* cache, unsigned textureId, const Size<unsigned long>& size, unsigned use)
                : TextureImage(Image_A8, size, use), pCache(cache), TextureId(textureId)
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142f1b0c0;
            }

            void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* heap);

            static GlyphTextureImage* Create(MemoryHeap* heap, TextureManager* texMan, GlyphCache* cache, unsigned textureId, const Size<unsigned long>& size, unsigned use);

            GlyphCache* pCache;
            unsigned TextureId;
        };

        // src: PC_PDB_2019 0x142433d00
        GlyphTextureImage* GlyphTextureImage::Create(MemoryHeap* heap, TextureManager* texMan, GlyphCache* cache, unsigned textureId, const Size<unsigned long>& size, unsigned use)
        {
            GlyphTextureImage* pimage = new (heap) GlyphTextureImage(cache, textureId, size, use);
            Texture* ptexture = texMan->CreateTexture(Image_A8, 1, size, use, pimage, 0);
            if (!ptexture)
            {
                pimage->Release();
                return 0;
            }
            pimage->initTexture_NoAddRef(ptexture);
            return pimage;
        }    }
}
}   // namespace f4m_142433d00
