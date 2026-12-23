// src/f4staging/f4blk_140f80000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>

// @f4 0x140f8f000
namespace f4m_140f8f000 {
struct Node_140f8f000;

class Object_140f8f000 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140f8f000* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void* unka0();
};

struct Node_140f8f000 {
    uint8_t unk00[0x128];
    Object_140f8f000** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

void FUN_14280fd90(void* target, void* value);

int FUN_140f8f000(Object_140f8f000* object, void** visitor)
{
    int result = 0;
    if (object) {
        if (void* target = object->unka0()) {
            void* value = object->unka0();
            void* inner = *visitor;
            void* first = *(void**)inner;
            FUN_14280fd90(first, value);
        }

        if (Node_140f8f000* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140f8f000* child = node->children[i];
                result = FUN_140f8f000(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140f8f000

// @f4 0x140f8f0c0
namespace f4m_140f8f0c0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140f8e8c0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140f8f0c0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140f8e8c0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140f8f0c0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140f8f0c0

// @f4 0x140f8f190
namespace f4m_140f8f190 {
// Tells the walker whether to keep visiting the scene graph.  src: reasoned
enum BSVisitControl
{
    BSVC_CONTINUE = 0,
    BSVC_STOP = 1
};

class NiAVObject;
class NiNode;
class GraphVisitor;

// The virtual slots of a scene graph object that the walk uses.  src: PDB 1.10.155
struct NiAVObjectVtbl
{
    void* m_pSlotsUpToNode[4];                                            // 000-01F
    NiNode* ( *IsNode_2 )( NiAVObject* apAVObject );                      // 020, the non-const IsNode
    void* m_pSlotsUpToLight[15];                                          // 028-09F
    NiAVObject* ( *IsLight )( NiAVObject* apAVObject );                   // 0A0
    void* m_pSlotsUpToAppCulled[24];                                      // 0A8-167
    void ( *SetAppCulled )( NiAVObject* apAVObject, bool abAppCulled );   // 168
};

// A scene graph object.  src: PDB 1.10.155
class NiAVObject
{
public:
    NiAVObjectVtbl* m_pVtbl;  // 000
};

// The child array of a node, NiTArray<NiAVObject*> without the members the walk skips.  src: F4SE
struct NiChildArray
{
    void* m_pVtbl;               // 00
    NiAVObject** m_ppObjects;    // 08
    uint16_t m_usCapacity;       // 10
    uint16_t m_usEmptyRunStart;  // 12
    uint16_t m_usSize;           // 14
    uint16_t m_usGrowSize;       // 16
};

// A node of the scene graph; only its child array is read here.  src: PDB 1.10.155
class NiNode
{
public:
    uint8_t m_ucPadding[0x120];
    NiChildArray m_kChildren;  // 120
};

// The visitor callbacks the walk runs on every scene graph object.  src: reasoned
class GraphVisitor
{
};

namespace BSVisit
{
// Walks the subtree of apAVObject depth first.  src: PDB 1.10.155
template <class TVisitor>
BSVisitControl TraverseScenegraphAVObjects( NiAVObject* apAVObject, const TVisitor* visitor )
{
    BSVisitControl result = BSVC_CONTINUE;
    if ( apAVObject == nullptr )
        goto done;
    if ( apAVObject->m_pVtbl->IsLight( apAVObject ) != nullptr )
        apAVObject->m_pVtbl->SetAppCulled( apAVObject, true );
    {
        NiNode* node = apAVObject->m_pVtbl->IsNode_2( apAVObject );
        if ( node == nullptr )
            goto done;
        unsigned int count = node->m_kChildren.m_usEmptyRunStart;
        unsigned int index = 0;
        if ( count == 0 )
            goto done;
        size_t offset = 0;
    scan:
        if ( result == BSVC_STOP )
            goto done;
        NiAVObject* child = *(NiAVObject**)( (char*)node->m_kChildren.m_ppObjects + offset );
        result = TraverseScenegraphAVObjects( child, visitor );
        ++index;
        offset += sizeof( NiAVObject* );
        if ( index < count )
            goto scan;
    }
done:
    return result;
}

// The instance the animation object loader calls.  src: PDB 1.10.155
template BSVisitControl TraverseScenegraphAVObjects<GraphVisitor>( NiAVObject* apAVObject, const GraphVisitor* visitor );
}  // namespace BSVisit
}   // namespace f4m_140f8f190

// @f4 0x140f8f270
namespace f4m_140f8f270 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140f8f270(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140f8f270

// @f4 0x140f8f330
namespace f4m_140f8f330 {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class AnimationObject
{
public:
    virtual ~AnimationObject();

    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

// The reference-count policy of BSTSmartPointer for objects that count their own references.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount
{
};

// A counted reference to an object, released through its policy.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    T* object;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x140f8f330
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_140f8f330

// @f4 0x140f8f440
namespace f4m_140f8f440 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140f8f440(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140f8f440

// @f4 0x140f8f480
namespace f4m_140f8f480 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140f8f480(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140f8f480

// @f4 0x140f8f570
namespace f4m_140f8f570 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140f8f570(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 24)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f8f570

// @f4 0x140f8f5e0
namespace f4m_140f8f5e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AnimationObject;

void FUN_140f8c8f0(AnimationObject* object);  // AnimationObject's destructor

// src: RTTI (slot 0 of AnimationObject's vtable, .?AVAnimationObject@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AnimationObject* object, unsigned int flags)
{
    FUN_140f8c8f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f8f5e0

// @f4 0x140f8f660
namespace f4m_140f8f660 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140f8f660(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140f8f660

// @f4 0x140f8f6a0
namespace f4m_140f8f6a0 {
struct RefCounted_140f8f6a0
{
    virtual void Release(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Array_140f8f6a0
{
    RefCounted_140f8f6a0** data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

void FUN_140f8f6a0(Array_140f8f6a0* array, uint8_t freeMemory)
{
    RefCounted_140f8f6a0** items = array->data;
    if (items != 0)
    {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i)
        {
            RefCounted_140f8f6a0* item = items[i];
            if (item != 0 && _InterlockedDecrement(&item->refCount) == 0)
                item->Release(1);
        }

        if (freeMemory)
            ((BSTArrayHeapAllocator*)array)->Deallocate();

        array->size = 0;
    }
}
}   // namespace f4m_140f8f6a0

// @f4 0x140f8f720
namespace f4m_140f8f720 {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct RefArray_140f8f720
{
    RefCountedObject** items;
};

void FUN_140f8f720(RefArray_140f8f720* array, uint32_t startIndex, uint32_t count)
{
    RefCountedObject** slot = &array->items[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = *slot;
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++slot;
    }
}
}   // namespace f4m_140f8f720

// @f4 0x140f8f780
namespace f4m_140f8f780 {
struct BSTSmartPointerAnimationObjectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerAnimationObjectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerAnimationObjectBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140f8f780

// @f4 0x140f8f800
namespace f4m_140f8f800 {
struct _140f8f800_Ref {
    void* vtbl;
    uint8_t pad08[16];
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _140f8f800_Ptr {
    _140f8f800_Ref* p;
    ~_140f8f800_Ptr() {
        _140f8f800_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _140f8f800_Arr {
    _140f8f800_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _140f8f800_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _140f8f800_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_140f8f800_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_140f8f800

// @f4 0x140f8f910
namespace f4m_140f8f910 {
// src: RTTI
class IAnimationStreamRead
{
public:
    IAnimationStreamRead() {}
    virtual ~IAnimationStreamRead();

    void FUN_140f8f910();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IAnimationStreamRead::FUN_140f8f910()
{
    this->IAnimationStreamRead::IAnimationStreamRead();
}
}   // namespace f4m_140f8f910

// @f4 0x140f8f930
namespace f4m_140f8f930 {
// FUN_140f8f930: calls virtual function 1 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner_140f8f930 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_140f8f930 {
    uint64_t unk00;  // 00
    Inner_140f8f930* inner;  // 08

    void FUN_140f8f930();
};

void Object_140f8f930::FUN_140f8f930()
{
    inner->Unk01();
}
}   // namespace f4m_140f8f930

// @f4 0x140f8f950
namespace f4m_140f8f950 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void FUN_140d06d40(void* target);

bool FUN_140f8f950(Object* object)
{
    FUN_140d06d40(object->unknown008);
    return true;
}
}   // namespace f4m_140f8f950

// @f4 0x140f8f970
namespace f4m_140f8f970 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool FUN_140f8f970(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 8, 8);
    return true;
}
}   // namespace f4m_140f8f970

// @f4 0x140f8f9a0
namespace f4m_140f8f9a0 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool FUN_140f8f9a0(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 4, 4);
    return true;
}
}   // namespace f4m_140f8f9a0

// @f4 0x140f8f9d0
namespace f4m_140f8f9d0 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream_140f8f9d0(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 4, 4);
    return true;
}
}   // namespace f4m_140f8f9d0

// @f4 0x140f8fa00
namespace f4m_140f8fa00 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool FUN_140f8fa00(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 2, 2);
    return true;
}
}   // namespace f4m_140f8fa00

// @f4 0x140f8fa30
namespace f4m_140f8fa30 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read2BytesFromBoundStream_140f8fa30(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 2, 2);
    return true;
}
}   // namespace f4m_140f8fa30

// @f4 0x140f8fa60
namespace f4m_140f8fa60 {
// Read from the save file: buffer, element size, element count.
void FUN_140d06e20(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f8fa60 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool FUN_140f8fa60(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f8fa60::FUN_140f8fa60(void* buffer)
{
    FUN_140d06e20(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace f4m_140f8fa60

// @f4 0x140f8fa90
namespace f4m_140f8fa90 {
// Read from the save file: buffer, element size, element count.
void FUN_140d06e20(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f8fa90 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool FUN_140f8fa90(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f8fa90::FUN_140f8fa90(void* buffer)
{
    FUN_140d06e20(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace f4m_140f8fa90

// @f4 0x140f8fac0
namespace f4m_140f8fac0 {
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);

uint8_t FUN_140f8fac0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_140d06e20(value1, arg2, 4, 4);
    return 1;
}
}   // namespace f4m_140f8fac0

// @f4 0x140f8faf0
namespace f4m_140f8faf0 {
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* out, uint32_t size, uint32_t elemSize);
};

namespace BSResource {
    struct FileID {
        uint32_t file;
        uint32_t ext;
        FileID() {}
        FileID(uint32_t a, uint32_t b);
    };
    struct ID : public FileID {
        uint32_t dir;
        ID(uint32_t f, uint32_t e, uint32_t d) : FileID(f, e), dir(d) {}
        void SetFile(FileID fid) {
            file = fid.file;
            ext = fid.ext;
        }
    };
}

struct Loader {
    uint64_t pad00;
    BGSLoadGameBuffer* buf;
};

bool FUN_140f8faf0(Loader* self, BSResource::ID* out) {
    uint32_t dir;
    uint32_t file;
    uint32_t ext;
    self->buf->LoadDataEndian(&dir, 4, 4);
    self->buf->LoadDataEndian(&file, 4, 4);
    self->buf->LoadDataEndian(&ext, 4, 4);
    BSResource::ID id(file, ext, dir);
    uint64_t packed = (static_cast<uint64_t>(id.ext) << 32) | id.file;
    out->dir = id.dir;
    out->file = static_cast<uint32_t>(packed);
    out->ext = static_cast<uint32_t>(packed >> 32);
    return true;
}
}   // namespace f4m_140f8faf0

// @f4 0x140f8fb90
namespace f4m_140f8fb90 {
extern "C" {
    void FUN_140d06e20(void* param_rcx, void* param_rdx, uint32_t param_r8, uint32_t param_r9);
}

int8_t FUN_140f8fb90(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9)
{
    void* param_rcx_8 = *(void**)((uint8_t*)param_rcx + 8);
    uint32_t param_r8_adj = 0x10; 

    FUN_140d06e20(param_rcx_8, param_rdx, param_r8_adj, 4);

    return 1;
}
}   // namespace f4m_140f8fb90

// @f4 0x140f8fbc0
namespace f4m_140f8fbc0 {
extern "C" {
    void FUN_140d06e20(void* param_rcx, void* param_rdx, uint32_t param_r8, uint32_t param_r9);
}

int8_t FUN_140f8fbc0(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9)
{
    void* param_rcx_8 = *(void**)((uint8_t*)param_rcx + 8);
    uint32_t param_r8_adj = 0x10; 

    FUN_140d06e20(param_rcx_8, param_rdx, param_r8_adj, 4);

    return 1;
}
}   // namespace f4m_140f8fbc0

// @f4 0x140f8fbf0
namespace f4m_140f8fbf0 {
// AnimationStreamLoadGame, virtual function slot 3 (src: RTTI, owner tag in pack).
// Appends two 16-byte records to the stream's buffer and dispatches the payload
// at offset 0x10 to the next virtual method.
void FUN_140d06e20(void* dest, void* src, uint32_t size, uint32_t count);

class AnimationStreamLoadGame {
public:
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4(void* p) = 0;

    void* mBuffer;

    bool LoadGame(void* data);
};

bool AnimationStreamLoadGame::LoadGame(void* data)
{
    FUN_140d06e20(mBuffer, data, 16, 4);
    FUN_140d06e20(mBuffer, (char*)data + 0x20, 16, 4);
    vfn4((char*)data + 0x10);
    return true;
}
}   // namespace f4m_140f8fbf0

// @f4 0x140f8fc50
namespace f4m_140f8fc50 {
struct AnimationHandle {
    void* value;
};

class AnimationLoadStream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void ReadHandle(void** value);
};

extern AnimationHandle* FUN_1414a5bf0(AnimationHandle* handle, void* value);

bool FUN_140f8fc50(AnimationLoadStream* stream, AnimationHandle* result)
{
    void* value;
    stream->ReadHandle(&value);

    AnimationHandle handle;
    *result = *FUN_1414a5bf0(&handle, value);
    return true;
}
}   // namespace f4m_140f8fc50

// @f4 0x140f8fc90
namespace f4m_140f8fc90 {
// src: RTTI
class IAnimationStreamWrite
{
public:
    IAnimationStreamWrite() {}
    virtual ~IAnimationStreamWrite();

    void FUN_140f8fc90();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IAnimationStreamWrite::FUN_140f8fc90()
{
    this->IAnimationStreamWrite::IAnimationStreamWrite();
}
}   // namespace f4m_140f8fc90

// @f4 0x140f8fcb0
namespace f4m_140f8fcb0 {
extern "C" {
    void FUN_140d09b30(void* param_rcx, void* param_rdx, uint32_t param_r8);
}

uint8_t FUN_140f8fcb0(void* param_rcx, void* param_rdx)
{
    void* param_rdx_deref = *(void**)param_rdx;
    void* param_rcx_deref_1 = *(void**)((uint8_t*)param_rcx + 0x8);

    FUN_140d09b30(param_rcx_deref_1, param_rdx_deref, 0);

    return 1;
}
}   // namespace f4m_140f8fcb0

// @f4 0x140f8fcd0
namespace f4m_140f8fcd0 {
struct AnimationSaveBuffer_140f8fcd0 {
    char unknown[8];
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
};

void FUN_140d0a110(AnimationSaveBuffer_140f8fcd0* buffer, uint32_t newCapacity);

struct AnimationStreamSaveGame {
    char unknown[8];
    AnimationSaveBuffer_140f8fcd0* buffer;

    bool FUN_140f8fcd0(const uint64_t& value);
};

bool AnimationStreamSaveGame::FUN_140f8fcd0(const uint64_t& value)
{
    AnimationSaveBuffer_140f8fcd0* writer = buffer;
    const uint64_t savedValue = value;
    const uint32_t newSize = writer->size + sizeof(savedValue);
    if (newSize > writer->capacity) {
        FUN_140d0a110(writer, newSize);
    }
    memcpy(writer->data + writer->size, &savedValue, sizeof(savedValue));
    writer->size = newSize;
    return true;
}
}   // namespace f4m_140f8fcd0

// @f4 0x140f8fd30
namespace f4m_140f8fd30 {
extern "C" void FUN_140d0a110(void* self, uint32_t size);

struct Container_140f8fd30 {
    uint32_t unk00;
    uint32_t unk04;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner_140f8fd30 {
    uint64_t unk00;
    Container_140f8fd30* container;
};

extern "C" bool FUN_140f8fd30(Owner_140f8fd30* self, uint32_t* value)
{
    Container_140f8fd30* c = self->container;
    uint32_t v = *value;
    uint32_t newSize = c->size + 4;
    if (newSize > c->capacity) {
        FUN_140d0a110(c, newSize);
    }
    uint32_t offset = c->size;
    uint8_t* data = static_cast<uint8_t*>(c->data);
    *reinterpret_cast<uint32_t*>(data + offset) = v;
    c->size = newSize;
    return true;
}
}   // namespace f4m_140f8fd30

// @f4 0x140f8fd80
namespace f4m_140f8fd80 {
extern "C" void FUN_140d0a110(void* self, uint32_t size);

struct Container_140f8fd30 {
    uint32_t unk00;
    uint32_t unk04;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner_140f8fd30 {
    uint64_t unk00;
    Container_140f8fd30* container;
};

extern "C" bool FUN_140f8fd80(Owner_140f8fd30* self, uint32_t* value)
{
    Container_140f8fd30* c = self->container;
    uint32_t v = *value;
    uint32_t newSize = c->size + 4;
    if (newSize > c->capacity) {
        FUN_140d0a110(c, newSize);
    }
    uint32_t offset = c->size;
    uint8_t* data = static_cast<uint8_t*>(c->data);
    *reinterpret_cast<uint32_t*>(data + offset) = v;
    c->size = newSize;
    return true;
}
}   // namespace f4m_140f8fd80

// @f4 0x140f8fdd0
namespace f4m_140f8fdd0 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Cls_140f8fdd0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool FUN_140f8fdd0(void* self, uint16_t* value)
{
    Cls_140f8fdd0* arr = *reinterpret_cast<Cls_140f8fdd0**>(reinterpret_cast<uint8_t*>(self) + 8);
    uint16_t val = *value;
    uint32_t newSize = arr->size + 2;
    if (newSize > arr->capacity) {
        FUN_140d0a110(arr, newSize);
    }
    uint32_t idx = arr->size;
    *reinterpret_cast<uint16_t*>(arr->data + idx) = val;
    arr->size = newSize;
    return true;
}
}   // namespace f4m_140f8fdd0

// @f4 0x140f8fe30
namespace f4m_140f8fe30 {
struct AnimationSaveBuffer_140f8fe30 {
    char unknown[8];
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
};

void FUN_140d0a110(AnimationSaveBuffer_140f8fe30* buffer, uint32_t newCapacity);

struct AnimationStreamSaveGame {
    char unknown[8];
    AnimationSaveBuffer_140f8fe30* buffer;

    bool FUN_140f8fe30(const uint16_t& value);
};

bool AnimationStreamSaveGame::FUN_140f8fe30(const uint16_t& value)
{
    AnimationSaveBuffer_140f8fe30* writer = buffer;
    const uint16_t savedValue = value;
    const uint32_t newSize = writer->size + sizeof(savedValue);
    if (newSize > writer->capacity) {
        FUN_140d0a110(writer, newSize);
    }
    memcpy(writer->data + writer->size, &savedValue, sizeof(savedValue));
    writer->size = newSize;
    return true;
}
}   // namespace f4m_140f8fe30

// @f4 0x140f8fe90
namespace f4m_140f8fe90 {
// The growing byte buffer.  src: reasoned name
struct ByteBuffer {
    char pad00[0x08];
    uint8_t* data;       // +0x08
    uint32_t capacity;   // +0x10
    uint32_t count;      // +0x14
};

// The owner of the buffer.  src: reasoned name
struct BufferOwner {
    char pad00[0x08];
    ByteBuffer* buffer;  // +0x08
};

extern "C" void FUN_140d0a110(ByteBuffer* buffer, uint32_t needed);

// Appends the byte to the owner's buffer.
bool FUN_140f8fe90(BufferOwner* self, const uint8_t* value)
{
    ByteBuffer* buffer = self->buffer;
    uint8_t byte = *value;

    uint32_t needed = buffer->count + 1;
    if (needed > buffer->capacity)
        FUN_140d0a110(buffer, needed);

    buffer->data[buffer->count] = byte;
    buffer->count = needed;

    return true;
}
}   // namespace f4m_140f8fe90

// @f4 0x140f8fee0
namespace f4m_140f8fee0 {
// src: PDB 1.10.155
struct BGSSaveLoadBuffer
{
    char* pBuffer;
};

// src: PDB 1.10.155
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
};

// src: PDB 1.10.155
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    bool FUN_140f8fee0(const bool* arbBool);

    BGSSaveGameBuffer* apSaveGameBuffer;
};

void FUN_140d0a110(BGSSaveGameBuffer* apSaveGameBuffer, unsigned int newSize); // BGSSaveGameBuffer::ExpandBuffer  // src: PDB 1.10.155

// AnimationStreamSaveGame::WriteImpl  // src: PDB 1.10.155
bool AnimationStreamSaveGame::FUN_140f8fee0(const bool* arbBool)
{
    BGSSaveGameBuffer* apSaveGameBuffer = this->apSaveGameBuffer;
    bool value = *arbBool;
    unsigned int iNewPosition = apSaveGameBuffer->iBufferPosition + 1;

    if (iNewPosition > apSaveGameBuffer->iBufferSize)
        FUN_140d0a110(apSaveGameBuffer, iNewPosition);

    apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = value;
    apSaveGameBuffer->iBufferPosition = iNewPosition;
    return true;
}
}   // namespace f4m_140f8fee0

// @f4 0x140f8ff30
namespace f4m_140f8ff30 {
struct AnimationSaveBuffer {
    char base[8];
    char* data;
    uint32_t capacity;
    uint32_t used;
};

struct AnimationSaveStream {
    char base[8];
    AnimationSaveBuffer* buffer;
};

extern void FUN_140d0a110(AnimationSaveBuffer*, uint32_t);

bool FUN_140f8ff30(AnimationSaveStream* stream, const float* sample)
{
    AnimationSaveBuffer* buffer = stream->buffer;
    const float value = *sample;
    const uint32_t next = buffer->used + sizeof(value);
    if (next > buffer->capacity)
        FUN_140d0a110(buffer, next);

    *reinterpret_cast<float*>(buffer->data + buffer->used) = value;
    buffer->used = next;
    return true;
}
}   // namespace f4m_140f8ff30

// @f4 0x140f8ff90
namespace f4m_140f8ff90 {
namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;   // name guessed: file name hash
        unsigned int uiExt;    // name guessed: extension
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };
}

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const unsigned* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            unsigned uiValue = *apValues;
            unsigned uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
};

class AnimationStreamSaveGame : public IAnimationStreamWrite
{
private:
    virtual bool WriteImpl(const BSResource::ID& arResourceID);

    BGSSaveGameBuffer* apSaveGameBuffer;
};

// src: PC_PDB_2019 0x140f8ff90
bool AnimationStreamSaveGame::WriteImpl(const BSResource::ID& arResourceID)
{
    unsigned int uitemp = arResourceID.uiDir;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    uitemp = arResourceID.uiFile;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    uitemp = arResourceID.uiExt;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    return true;
}
}   // namespace f4m_140f8ff90
