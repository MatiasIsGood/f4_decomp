// src/f4staging/f4blk_140ae0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x140aeb090
namespace f4m_140aeb090 {
struct Item {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
    uint64_t f;
    uint64_t g;
    uint64_t h;
    uint64_t i;
    uint32_t j;
    uint8_t flag;
};

extern uint8_t DAT_145a66b50;
extern Item** DAT_145a66b58;
extern uint32_t DAT_145a66b68;

void FUN_141b10930(void*);
void FUN_141b10bf0(void*);

uint32_t FUN_140aeb090(const std::function<void(Item*)>& callback, bool onlyFlagged)
{
    FUN_141b10930(&DAT_145a66b50);
    uint32_t count = 0;
    for (uint32_t i = 0; i < DAT_145a66b68; ++i) {
        if (!onlyFlagged || DAT_145a66b58[i]->flag) {
            callback(DAT_145a66b58[i]);
            ++count;
        }
    }
    FUN_141b10bf0(&DAT_145a66b50);
    return count;
}
}   // namespace f4m_140aeb090

// @f4 0x140aeb150
namespace f4m_140aeb150 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140aeb150(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aeb150

// @f4 0x140aeb1a0
namespace f4m_140aeb1a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140aeb1a0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aeb1a0

// @f4 0x140aeb1f0
namespace f4m_140aeb1f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140aeb1f0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aeb1f0

// @f4 0x140aeb240
namespace f4m_140aeb240 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140aeb240(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aeb240

// @f4 0x140aeb290
namespace f4m_140aeb290 {
struct Element
{
    uint8_t unknown000[0x10];
    void* unknown010;
    uint8_t unknown018[0x8];
};

struct Object
{
    uint8_t unknown000[0x168];
    Element* begin;
    uint8_t unknown170[0x8];
    uint32_t count;
};

struct Target;

bool FUN_140aea750(Target* target, void* value);

void FUN_140aeb290(Object* object, Target* target)
{
    uint32_t count = object->count;
    Element* end = 0;
    Element* begin = 0;
    if (count != 0)
    {
        begin = object->begin;
        end = begin + count;
    }
    for (Element* element = begin; element != end; ++element)
    {
        if (!FUN_140aea750(target, element->unknown010))
            break;
    }
}
}   // namespace f4m_140aeb290

// @f4 0x140aeb300
namespace f4m_140aeb300 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140aeab40(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140aeac30(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140aeb300(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140aeab40(list, key, 0, last);
            if (found != 0) {
                FUN_140aeac30(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140aeac30(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140aeb300

// @f4 0x140aeb380
namespace f4m_140aeb380 {
class NiNode;
class BSGeometry;

// src: RTTI / vtable layout (slot 4 IsNode and slot 8 IsGeometry return this in NiNode and BSGeometry)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void SetAppCulled(bool culled);
};

class BSGeometry : public NiAVObject
{
};

class NiNode : public NiAVObject
{
public:
    char pad08[0x118];          // NiAVObject data, not used here
    void* childrenVtable;       // 120 NiTObjectArray<NiPointer<NiAVObject>>
    NiAVObject** children;      // 128
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    // The geometry visitor this traversal was instantiated with: makes every geometry visible again.
    struct ShowGeometryFunctor
    {
        BSVisitControl operator()(BSGeometry* geometry) const
        {
            geometry->SetAppCulled(false);
            return kContinue;
        }

        void* context;
    };

    // src: modding community (BSVisit::TraverseScenegraphGeometries, depth-first walk calling the functor on each geometry)
    template <class Functor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* object, Functor functor)
    {
        BSVisitControl result = kContinue;
        if (object) {
            BSGeometry* geometry = object->IsGeometry();
            if (geometry) {
                result = functor(geometry);
            } else {
                NiNode* node = object->IsNode();
                if (node) {
                    uint32_t count = node->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* child = node->children[i];
                        result = TraverseScenegraphGeometries(child, functor);
                    }
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphGeometries<ShowGeometryFunctor>(NiAVObject* object, ShowGeometryFunctor functor);
}
}   // namespace f4m_140aeb380

// @f4 0x140aeb440
namespace f4m_140aeb440 {
extern "C" void FUN_140ae7310(void* a, void* g);

struct NiNode_140aeb440;
struct BSGeom_140aeb440 {

};
struct NiAVObject_140aeb440 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_140aeb440* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_140aeb440* IsGeometry();
};
struct NiNode_140aeb440 : public NiAVObject_140aeb440 {
    uint8_t pad08[0x120];
    NiAVObject_140aeb440** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_140aeb440 {
    void* target;
    uint32_t operator()(BSGeom_140aeb440* g) const {
        FUN_140ae7310(target, g);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x140aeb440
uint32_t Traverse_140aeb440(NiAVObject_140aeb440* obj, Functor_140aeb440& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_140aeb440* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_140aeb440* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_140aeb440* child = node->children[i];
                    res = Traverse_140aeb440(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_140aeb440

// @f4 0x140aeb4f0
namespace f4m_140aeb4f0 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

struct NiMatrix3 { float m_entry[3][4]; }; // Three rows of four floats.
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiRTTI;
class NiSwitchNode;
class BSFadeNode;

// Slot names follow which classes override them in the vtables
// (NiNode: IsNode, NiSwitchNode: IsSwitchNode, BSFadeNode: IsFadeNode at 0x30).
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
    bool Get(unsigned int bit) const { return static_cast<bool>((flags >> bit) & 1); }
    void Set(T mask) { flags |= mask; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

template <class T>
struct NiTObjectArray
{
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

class BSFadeNode : public NiNode
{
public:
    uint32_t uiUnknown140; // meaning unknown
    uint32_t uiUnknown144; // meaning unknown
    uint32_t uiUnknown148; // meaning unknown
    uint32_t uiUnknown14C; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    uint64_t uiUnknown160; // meaning unknown
    uint64_t uiUnknown168; // meaning unknown
    uint64_t uiUnknown170; // meaning unknown
    uint64_t uiUnknown178; // meaning unknown
    uint64_t uiUnknown180; // meaning unknown
    uint64_t uiUnknown188; // meaning unknown
    uint64_t uiUnknown190; // meaning unknown
    // Range and fade member names inferred from SetRange and IsVisible.
    float nearDistance, farDistance, currentFade;
};

// Stands in for the lambda of the caller in Interface3DRenderer.cpp (its compiler-generated name).
struct lambda_e1396b870cd182d102e4ddd0acf253e1
{
    void operator()(NiNode* node) const
    {
        if (node->m_uFlags.Get(14)) {
            BSFadeNode* fade = node->IsFadeNode();
            if (fade) {
                fade->currentFade = 1.0f;
                fade->m_uFlags.Set(0x800);
                fade->m_kWorldBound.m_fRadius = 1.0f;
            }
        }
    }
};

namespace BSVisit
{
    enum BSVisitControl { Continue, Stop };

    // src: PC_PDB_2019 0x140aeb4f0
    template <class Visitor>
    BSVisitControl TraverseScenegraphNodes(NiAVObject* ap3D, const Visitor& visitor)
    {
        BSVisitControl control = Continue;
        if (ap3D) {
            NiNode* node = ap3D->IsNode();
            if (node) {
                visitor(node);
                const unsigned int count = node->m_kChildren.m_usSize;
                for (unsigned int i = 0; i < count && control != Stop; ++i) {
                    NiAVObject* child = node->m_kChildren.m_pBase[i].m_pObject;
                    if (child)
                        control = TraverseScenegraphNodes(child, visitor);
                }
            }
        }
        return control;
    }

    template BSVisitControl TraverseScenegraphNodes(NiAVObject*, const lambda_e1396b870cd182d102e4ddd0acf253e1&);
}
}   // namespace f4m_140aeb4f0

// @f4 0x140aeb5f0
namespace f4m_140aeb5f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140aeb5f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140aeb5f0

// @f4 0x140aeb610
namespace f4m_140aeb610 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140aeb610(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140aeb610

// @f4 0x140aeb630
namespace f4m_140aeb630 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b114f0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_140aeb630(RecordArray* self)
{
    FUN_141b114f0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_140aeb630

// @f4 0x140aeb650
namespace f4m_140aeb650 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140aeb650(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140aeb650

// @f4 0x140aeb7b0
namespace f4m_140aeb7b0 {
struct Interface3D_Renderer;  // Interface3D::Renderer
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>
struct Interface3D_RendererPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140aeb7b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Interface3D_RendererPtrArray::FUN_140aeb7b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140aeb7b0

// @f4 0x140aeb880
namespace f4m_140aeb880 {
struct Holder
{
    void* resource;
    uint8_t unknown008[0x8];
    uint32_t value;
};

void FUN_141b11720(Holder* holder);
void FUN_141b10fc0(uint32_t* value);
void FUN_141b11790(Holder* holder);

void FUN_140aeb880(Holder* holder)
{
    if (holder->resource != NULL)
    {
        FUN_141b11720(holder);
        holder->value = 0;
    }
    FUN_141b10fc0(&holder->value);
    FUN_141b11790(holder);
}
}   // namespace f4m_140aeb880

// @f4 0x140aeb8c0
namespace f4m_140aeb8c0 {
struct RefBase_140aeb8c0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140aeb8c0 { RefBase_140aeb8c0* obj; };

struct ScrapArr_140aeb8c0 {
    Elem_140aeb8c0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_140aeb8c0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140aeb8c0::FUN_140aeb8c0() {
    Elem_140aeb8c0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_140aeb8c0

// @f4 0x140aeb970
namespace f4m_140aeb970 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// Two reference-counted pointers at +0x18 and +0x20; FUN_140aeb970 releases them last to first.
struct PointersAt18_140aeb970
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20

	void FUN_140aeb970();
};

void PointersAt18_140aeb970::FUN_140aeb970()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140aeb970

// @f4 0x140aeb9c0
namespace f4m_140aeb9c0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_140aeb9c0(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140aeb9c0

// @f4 0x140aebae0
namespace f4m_140aebae0 {
// std::_Func_class<void, Interface3D::Renderer *>::operator()
// src: PDB 1.10.155

namespace Interface3D
{
// src: PDB 1.10.155
class Renderer;
} // namespace Interface3D

// Type-erased target of a std::function<void(Interface3D::Renderer *)>.
// The virtual slots follow std::_Func_base of this toolset: _Copy, _Move, _Do_call, _Target_type, _Delete_this.
class RendererCallableBase
{
public:
	virtual RendererCallableBase* Copy(void* where) = 0;
	virtual RendererCallableBase* Move(void* where) = 0;
	virtual void DoCall(Interface3D::Renderer*& renderer) = 0;
	virtual const std::type_info& TargetType() const = 0;
	virtual void DeleteThis(bool deallocate) = 0;
};

// std::function<void(Interface3D::Renderer *)>: inline storage for a small target, then the target itself.
class RendererCallable
{
public:
	void operator()(Interface3D::Renderer* renderer) const;

	void* m_storage[3];
	RendererCallableBase* m_impl;
};

void RendererCallable::operator()(Interface3D::Renderer* renderer) const
{
	RendererCallableBase* const impl = m_impl;
	if (impl == nullptr)
		std::_Xbad_function_call();
	impl->DoCall(renderer);
}
}   // namespace f4m_140aebae0

// @f4 0x140aebb10
namespace f4m_140aebb10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140aebb10(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m18 != 0)
    {
        Object3* value2 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value2->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140aebb10

// @f4 0x140aebba0
namespace f4m_140aebba0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ae7b70(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140aebba0(void* apArg1, int apArg2)
{
    FUN_140ae7b70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140aebba0

// @f4 0x140aebc10
namespace f4m_140aebc10 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aebc10(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aebc10

// @f4 0x140aebc70
namespace f4m_140aebc70 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_18;
struct Type4_20;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
	Type3_18* p18;
	Type4_20* p20;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
	Type3_18* p18;
	Type4_20* p20;
};

struct Type3_18
{
	char pad00[0x8];
	volatile long u8;
};

struct Type4_20
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_140aebc70(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x28);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->u10 = apArg1->u10;
	v2->p18 = apArg1->p18;
	Type3_18* v3 = (Type3_18*)apArg1->p18;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p18 = v3;
	v2->p20 = apArg1->p20;
	Type4_20* v4 = (Type4_20*)apArg1->p20;
	if (v4)
	{
	_InterlockedIncrement(&v4->u8);
	}
	v2->p20 = v4;
	}
	}
	return v1;
}
}   // namespace f4m_140aebc70

// @f4 0x140aebd30
namespace f4m_140aebd30 {
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    struct AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 0x00
    uint32_t capacity;  // 0x08
};

struct Element_140aebd30
{
    __m128 row[5];
};

class AlignedArray_140aebd30 : public BSTAlignedHeapArrayAllocator<16>
{
public:
    uint32_t FUN_140aebd30(const Element_140aebd30* element);

    BSTArrayBase base;  // 0x10
};

uint32_t AlignedArray_140aebd30::FUN_140aebd30(const Element_140aebd30* element)
{
    uint32_t cap = capacity;
    AllocatorFunctor functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Element_140aebd30));
    if (index != 0xffffffff)
        new ((Element_140aebd30*)data + index) Element_140aebd30(*element);
    return index;
}
}   // namespace f4m_140aebd30

// @f4 0x140aebdb0
namespace f4m_140aebdb0 {
// The same machine code as BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add(NiPointer<NiAVObject>&) (0x140174a10); the declarations below are named after that copy's types.

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiAVObjectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140aebdb0(const NiPointer<NiAVObject>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiAVObjectNiPtrArray::FUN_140aebdb0(const NiPointer<NiAVObject>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiAVObject>*>(data)[index]) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace f4m_140aebdb0

// @f4 0x140aebe20
namespace f4m_140aebe20 {
struct Interface3D_Renderer;  // Interface3D::Renderer

// BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>
struct Interface3D_RendererPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Interface3D_RendererPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Interface3D_Renderer*));
}
}   // namespace f4m_140aebe20

// @f4 0x140aebe60
namespace f4m_140aebe60 {
// A BSTArray of 0x28-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray28 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x28-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140aebe60(HeapArray28* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x28);
}
}   // namespace f4m_140aebe60

// @f4 0x140aebea0
namespace f4m_140aebea0 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::AddUninitialized, one instance of the
// template). Makes room for one more 0x50-byte item and returns its index, or -1.
uint32_t FUN_140aebea0(AlignedHeapArrayParts* array)
{
    uint32_t capacity = array->allocator.capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    return array->base.AddUninitialized(allocator, capacity, 0x50);
}
}   // namespace f4m_140aebea0

// @f4 0x140aebee0
namespace f4m_140aebee0 {
struct NiPointerBSGeometry;  // NiPointer<BSGeometry>

// BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>
struct NiPointerBSGeometryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSGeometryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSGeometry>) */);
}
}   // namespace f4m_140aebee0

// @f4 0x140aebf20
namespace f4m_140aebf20 {
struct Interface3D_Renderer;  // Interface3D::Renderer

// BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>
struct Interface3D_RendererPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Interface3D_RendererPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aebf20

// @f4 0x140aebfe0
namespace f4m_140aebfe0 {
struct ScratchBuffer
{
    void* data;
    size_t capacity;
    uint32_t used;
};

void FUN_141b11720(ScratchBuffer* buffer);

void FUN_140aebfe0(ScratchBuffer* buffer, bool releaseStorage)
{
    if (buffer->data)
    {
        if (releaseStorage)
            FUN_141b11720(buffer);
        buffer->used = 0;
    }
}
}   // namespace f4m_140aebfe0
