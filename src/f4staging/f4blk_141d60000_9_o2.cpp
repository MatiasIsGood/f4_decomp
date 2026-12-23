// src/f4staging/f4blk_141d60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x141d69050
namespace f4m_141d69050 {
// 0x141d69050

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
    const char* QString() const;
};

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void Deallocate(void* ptr, bool aligned);
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    static char DAT_1438cc980[];
    static unsigned int DAT_1438cce00;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->~T();
            MemoryManager::GetSingleton()->Deallocate(p, false);
        }
    }
    BSTSmartPointer& operator=(BSTSmartPointer&& rhs) {
        if (ptr != rhs.ptr) {
            T* tmp = ptr;
            ptr = rhs.ptr;
            rhs.ptr = tmp;
        }
        return *this;
    }
};

namespace BSConnectPoint {
class ConnectPointName {
public:
    char parent[128];
    char name[128];
};

class Parent {
public:
    volatile long refCount;
    BSFixedString parent;
    BSFixedString name;
    ~Parent() {}
};

class Parents {
public:
    BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const ConnectPointName& name) const;
};
}

struct NameSource {
    char pad00[0x10];
    const char* overrideName;
};

struct Visitor {
    NameSource* src;
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>* outParent;
    BSConnectPoint::Parents** parents;
};

extern "C" uint32_t FUN_141d69050(Visitor* self, const BSFixedString* str) {
    const char* overrideName = self->src->overrideName;
    const char* s = str->QString() + 2;

    BSConnectPoint::ConnectPointName cpName;
    char* p1 = cpName.parent;
    char* p2 = cpName.name;
    uint32_t state = 0;
    for (;;) {
        char c = *s++;
        switch (state) {
        case 0:
            if (c == ',' || c == '|') { state = 1; continue; }
            *p1++ = c;
            if (!c || p1 >= cpName.parent + 127) goto done;
            continue;
        case 1:
            *p2++ = c;
            if (!c || p2 >= cpName.name + 127) goto done;
            continue;
        default:
            goto done;
        }
    }
done:
    *p2 = '\0';
    *p1 = '\0';

    if (overrideName) {
        char* dst = cpName.name;
        const char* src = overrideName;
        while (*src && dst < cpName.name + 128) {
            *dst++ = *src++;
        }
        *dst = '\0';
    }

    *self->outParent = (*self->parents)->FindMatch(cpName);
    return self->outParent->ptr == nullptr;
}
}   // namespace f4m_141d69050

// @f4 0x141d691e0
namespace f4m_141d691e0 {
class NiNode;
class NiRTTI;
class NiTimeController;
class NiCollisionObject;
class NiExtraDataContainer;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

struct NiTransform { float m_rotation[3][4]; NiPoint3 m_translation; float m_scale; };
struct NiBound { NiPoint3 m_center; float m_radius; };

class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t m_userData;
    float m_fFadeAmount;
    uint8_t m_eMultType;
    uint8_t m_cMeshLODFadingLevel;
    uint8_t m_ucCurrentMeshLODLevel;
    uint8_t m_ucPreviousMeshLODLevel;
};

template <class T> class NiTNewInterface;
template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

namespace BSConnectPoint {
class Children;
struct ConnectData {
    NiNode* pParent;
    NiNode* pChild;
    const char* pSuffix;
    unsigned int uiSourceFormID;
    bool bRec;
};

bool DoAttach(const ConnectData& arData, const Children& arChildren);

namespace {
enum ChildVisitResult { kDone, kVisitNext };

template <class Visitor> void VisitChildren(NiNode* parent, const Visitor& visit)
{
    ChildVisitResult result = kVisitNext;
    for (unsigned int index = 0; result == kVisitNext && index < parent->GetArrayCount(); ++index) {
        if (NiAVObject* child = parent->GetAt(index))
            result = visit(child);
    }
}
}

// src: PC_PDB_2019 0x141d691e0
bool ConnectToParent(const ConnectData& arData, const Children& arChildren)
{
    bool attached = DoAttach(arData, arChildren);
    if (!attached && arData.bRec) {
        ConnectData newData = arData;
        VisitChildren(arData.pParent, [&](NiAVObject* child) -> ChildVisitResult {
            newData.pParent = child->IsNode();
            if (newData.pParent)
                attached = ConnectToParent(newData, arChildren);
            return attached ? kDone : kVisitNext;
        });
    }
    return attached;
}
}
}   // namespace f4m_141d691e0

// @f4 0x141d692e0
namespace f4m_141d692e0 {
struct Object;
class Arg1;
struct Type2_0;
struct Type3_8;

struct Object
{
	Type2_0* p0;
	Type3_8* p8;
	unsigned __int64 u10;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned __int64 V4();
};

struct Type2_0
{
	unsigned __int64 u0;
};

struct Type3_8
{
	unsigned char u0;
};

unsigned char FUN_141d691e0(Type2_0*, unsigned __int64);

unsigned int FUN_141d692e0(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0;
	if (apArg1)
	{
	unsigned __int64 r0 = apArg1->V4();
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	apThis->p0->u0 = v0;
	Type2_0* v1 = apThis->p0;
	if (apThis->p0->u0)
	{
	unsigned char r1 = FUN_141d691e0(v1, apThis->u10);
	apThis->p8->u0 = (unsigned char)r1;
	}
	return !apThis->p8->u0;
}
}   // namespace f4m_141d692e0

// @f4 0x141d69340
namespace f4m_141d69340 {
void FUN_141bba390(const char*, void (*)());
void FUN_141d66970();
void FUN_141d677a0();

void FUN_141d69340()
{
    FUN_141bba390("BSConnectPoint::Children", FUN_141d66970);
    FUN_141bba390("BSConnectPoint::Parents", FUN_141d677a0);
    FUN_141bba390("BSConnectPoints", FUN_141d66970);
    FUN_141bba390("BSConnectParents", FUN_141d677a0);
}
}   // namespace f4m_141d69340

// @f4 0x141d693a0
namespace f4m_141d693a0 {
void FUN_141bba3c0(const char*);

void FUN_141d693a0()
{
    FUN_141bba3c0("BSConnectPoint::Children");
    FUN_141bba3c0("BSConnectPoint::Parents");
    FUN_141bba3c0("BSConnectPoints");
    FUN_141bba3c0("BSConnectParents");
}
}   // namespace f4m_141d693a0

// @f4 0x141d693f0
namespace f4m_141d693f0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown141d693f0Allocator {
    void FUN_141b114b0() throw();

    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown141d693f0Functor {
    const void* const* vtable;
    Unknown141d693f0Allocator* allocator;
};

void FUN_141b10fc0(BSTArrayBase* base) throw();

// A position in an array.
template <class T>
class Unknown141d693f0Iterator {
public:
    explicit Unknown141d693f0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown141d693f0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown141d693f0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray.
template <class T>
class Unknown141d693f0Array {
public:
    ~Unknown141d693f0Array()
    {
        if (allocator.data) {
            allocator.FUN_141b114b0();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    T* Data() const { return static_cast<T*>(allocator.data); }

    Unknown141d693f0Iterator<T> begin() const
    {
        T* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown141d693f0Iterator<T>(first);
    }
    Unknown141d693f0Iterator<T> end() const
    {
        T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown141d693f0Iterator<T>(last);
    }

    uint32_t AddUninitialized()
    {
        Unknown141d693f0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        return index;
    }

    void Push(const T& item)
    {
        T value = item;
        uint32_t index = AddUninitialized();
        new (&Data()[index]) T(value);
    }

    Unknown141d693f0Allocator allocator;
    BSTArrayBase base;
};

typedef Unknown141d693f0Array<uint32_t> Unknown141d693f0ValueArray;

void FUN_14029f6b0(Unknown141d693f0ValueArray* array, const Unknown141d693f0ValueArray* other) throw();

// A key and the values gathered for it.
struct Unknown141d693f0Entry {
    Unknown141d693f0Entry(const Unknown141d693f0Entry& other) : key(other.key)
    {
        FUN_14029f6b0(&values, &other.values);
    }

    void* key;
    Unknown141d693f0ValueArray values;
};

class Unknown141d693f0EntryArray;

void FUN_14030e620(Unknown141d693f0EntryArray* array, uint32_t index, uint32_t count);

// The entries, one per key.
class Unknown141d693f0EntryArray : public Unknown141d693f0Array<Unknown141d693f0Entry> {
};

// The event: a key and a value.
struct Unknown141d693f0Event {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* key;
    uint32_t value;
};

// Gathers the values of the events by key.
class Unknown141d693f0 {
public:
    uint32_t FUN_141d693f0(const Unknown141d693f0Event* event);

    Unknown141d693f0EntryArray* entries;
};

// Adds the event's value to the values of its key, adding an entry for a new key.
uint32_t Unknown141d693f0::FUN_141d693f0(const Unknown141d693f0Event* event)
{
    void* key = event->key;
    if (key) {
        uint32_t index = 0xffffffff;
        uint32_t i = 0;
        for (Unknown141d693f0Entry entry : *entries) {
            if (entry.key == key) {
                index = i;
                break;
            }
            ++i;
        }
        if (index == 0xffffffff) {
            Unknown141d693f0EntryArray* array = entries;
            index = array->AddUninitialized();
            if (index != 0xffffffff) {
                FUN_14030e620(array, index, 1);
            }
            entries->Data()[index].key = key;
        }
        Unknown141d693f0Entry& entry = entries->Data()[index];
        entry.values.Push(event->value);
    }
    return 0;
}
}   // namespace f4m_141d693f0

// @f4 0x141d695e0
namespace f4m_141d695e0 {
class NiAVObject;
class bhkNPPhysicsSystem;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* begin() const { return !size ? nullptr : static_cast<T*>(data); }
    __forceinline T* end() const { return !size ? nullptr : static_cast<T*>(data) + size; }
};

struct ObjectArrayHolder {
    void* vtable;
    BSTArray<NiAVObject*, BSTArrayHeapAllocator> objects;
};

struct PhysicsSystemCreator {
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
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfA0();
    virtual void vfA8();
    virtual void vfB0();
    virtual void vfB8();
    virtual void vfC0();
    virtual void vfC8();
    virtual void vfD0();
    virtual void vfD8();
    virtual void vfE0();
    virtual void vfE8();
    virtual void vfF0();
    virtual void vfF8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual bhkNPPhysicsSystem* CreateSystem(void* apParam);
};

struct ConnectPointData {
    PhysicsSystemCreator* pCreator;
    uint8_t param[8];
};

struct InnerVisitor {
    ConnectPointData* pData;
    uint32_t* pCurrentBodyIdx;
    bhkNPPhysicsSystem** ppNewSystem;
};

extern "C" int FUN_141d6a800(NiAVObject* apObject, const InnerVisitor* apVisitor);

struct ConnectPointPhysicsVisitor {
    bool* pbUpdated;
    ObjectArrayHolder* pHolder;

    // src: PC_PDB_2019 0x141d695e0
    int operator()(ConnectPointData& arData) const;
};

int ConnectPointPhysicsVisitor::operator()(ConnectPointData& arData) const
{
    bhkNPPhysicsSystem* pnewSystem = arData.pCreator->CreateSystem(&arData.param);
    if (pnewSystem) {
        *pbUpdated = true;
        uint32_t uicurrentBodyIdx = 0;
        for (NiAVObject* pObj : pHolder->objects) {
            InnerVisitor visitor;
            visitor.pData = &arData;
            visitor.pCurrentBodyIdx = &uicurrentBodyIdx;
            visitor.ppNewSystem = &pnewSystem;
            FUN_141d6a800(pObj, &visitor);
        }
    }
    return 1;
}
}   // namespace f4m_141d695e0

// @f4 0x141d696c0
namespace f4m_141d696c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    Object4* m8;
    Object5* m10;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object6* m10;
    uint8_t pad18[0x8];
    void* m20;
};

struct Object4
{
    int m0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    uint8_t pad0[0x100];
    Object8* m100;
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1();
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40(void*);
    int m8;
    uint8_t padc[0x4];
    void* m10;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void* FUN_141d7eff0(void*, int, void*);

int FUN_141d696c0(Object* apArg1, Object3* apArg2)
{
    if ((void*)apArg2->m20 == (void*)apArg1->m0->m0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* result2 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x30, 0, 0);
        if (result2 != 0)
        {
            result2 = FUN_141d7eff0(result2, apArg1->m8->m0, apArg1->m10->m0);
        }
        Object6* value10 = apArg2->m10;
        if ((void*)apArg2->m10->m100 != (void*)result2)
        {
            Object6* value7 = apArg2->m10;
            Object8* value8 = apArg2->m10->m100;
            if (result2 != 0)
            {
                void* value5 = apArg2->m10;
                void* value6 = apArg2->m10->m100;
                _InterlockedIncrement((long*)((uint8_t*)result2 + 8));
                value7 = (Object6*)value5;
                value8 = (Object8*)value6;
            }
            value7->m100 = (Object8*)result2;
            if (value8 != 0)
            {
                long count0 = _InterlockedDecrement((long*)((uint8_t*)value8 + 8));
                if (count0 == 0)
                {
                    value8->vf1();
                }
            }
            value10 = value7;
        }
        if (value10->m100 != 0 && (void*)value10->m100->m10 != (void*)value10)
        {
            value10->m100->vf40(value10);
        }
        ++apArg1->m8->m0;
    }
    return 0;
}
}   // namespace f4m_141d696c0

// @f4 0x141d69790
namespace f4m_141d69790 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t FUN_141d69790(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_141d69790

// @f4 0x141d697f0
namespace f4m_141d697f0 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject_141d697f0 {
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_141d697f0 {
    ReferencedObject_141d697f0* object;

    explicit ObjectPointer_141d697f0(ReferencedObject_141d697f0* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray_141d697f0 : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t FUN_141d697f0(ObjectPointerArray_141d697f0* array, ReferencedObject_141d697f0* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer_141d697f0));
    if (index != uint32_t(-1))
        new (static_cast<ObjectPointer_141d697f0*>(array->data) + index) ObjectPointer_141d697f0(object);
    return index;
}
}   // namespace f4m_141d697f0

// @f4 0x141d698c0
namespace f4m_141d698c0 {
struct Item;
struct Context;

uint32_t FUN_141d68690(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_141d698c0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_141d68690(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_141d698c0

// @f4 0x141d69930
namespace f4m_141d69930 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_141d69050(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_141d69930(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_141d69050(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141d69930

// @f4 0x141d699b0
namespace f4m_141d699b0 {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

struct CallbackResult;
struct LeafItem;
struct InnerNode;
struct LeafData;
struct SourceNode;
struct InnerItem;

struct SystemIndexData {
    SourceNode* pNode;
    uint8_t unk08[0x20];
};

template <class T>
struct BSScrapArray {
    void* pAllocator;
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPad14;
    BSTArrayBase base;

    struct iterator {
        T* p;
        iterator(T* ptr) : p(ptr) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        iterator& operator++() { ++p; return *this; }
        T& operator*() const { return *p; }
    };

    iterator begin() const {
        return iterator(base.size == 0 ? 0 : pData);
    }

    iterator end() const {
        return iterator(base.size == 0 ? 0 : pData + base.size);
    }
};

struct SourceNode {
    virtual void vf00() = 0; virtual void vf01() = 0; virtual void vf02() = 0; virtual void vf03() = 0;
    virtual void vf04() = 0; virtual void vf05() = 0; virtual void vf06() = 0; virtual void vf07() = 0;
    virtual void vf08() = 0; virtual void vf09() = 0; virtual void vf0a() = 0; virtual void vf0b() = 0;
    virtual void vf0c() = 0; virtual void vf0d() = 0; virtual void vf0e() = 0; virtual void vf0f() = 0;
    virtual void vf10() = 0; virtual void vf11() = 0; virtual void vf12() = 0; virtual void vf13() = 0;
    virtual void vf14() = 0; virtual void vf15() = 0; virtual void vf16() = 0; virtual void vf17() = 0;
    virtual void vf18() = 0; virtual void vf19() = 0; virtual void vf1a() = 0; virtual void vf1b() = 0;
    virtual void vf1c() = 0; virtual void vf1d() = 0; virtual void vf1e() = 0; virtual void vf1f() = 0;
    virtual void vf20() = 0; virtual void vf21() = 0; virtual void vf22() = 0; virtual void vf23() = 0;
    virtual void vf24() = 0; virtual void vf25() = 0; virtual void vf26() = 0; virtual void vf27() = 0;
    virtual CallbackResult* GetResult(void* arg) = 0;
};

struct InnerNode {
    virtual void vf00() = 0; virtual void vf01() = 0; virtual void vf02() = 0; virtual void vf03() = 0;
    virtual void vf04() = 0; virtual void vf05() = 0; virtual void vf06() = 0; virtual void vf07() = 0;
    virtual void vf08() = 0; virtual void vf09() = 0; virtual void vf0a() = 0; virtual void vf0b() = 0;
    virtual void vf0c() = 0; virtual void vf0d() = 0; virtual void vf0e() = 0; virtual void vf0f() = 0;
    virtual void vf10() = 0; virtual void vf11() = 0; virtual void vf12() = 0; virtual void vf13() = 0;
    virtual void vf14() = 0; virtual void vf15() = 0; virtual void vf16() = 0; virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void* Probe() = 0;
};

struct LeafData {
    uint8_t unk00[0x128];
    LeafItem** ppItems;
    uint16_t unk130;
    uint16_t usCount;
};

struct InnerItem {
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual LeafData* GetLeaf() = 0;
    uint8_t unk08[0xF8];
    InnerNode* pNode;
};

struct TraverseContext {
    SystemIndexData* pElement;
    int32_t* pSharedState;
    CallbackResult** ppFound;
};

struct OuterFunctor {
    uint8_t* pFoundFlag;
    BSScrapArray<InnerItem*>* pItems;
};

int32_t FUN_141d696c0(TraverseContext* context, InnerNode* node);
int32_t FUN_141d6a800(LeafItem* item, TraverseContext* context);

inline void TraverseItem(InnerItem* pItem, TraverseContext& rCtx)
{
    int32_t result = 0;
    if (!pItem)
        return;

    InnerNode* pNode = pItem->pNode;
    if (pNode && pNode->Probe())
    {
        result = FUN_141d696c0(&rCtx, pNode);
        if (result == 2)
            return;
    }

    LeafData* pLeaf = pItem->GetLeaf();
    if (!pLeaf)
        return;

    uint32_t count = pLeaf->usCount;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (result == 1)
            break;
        LeafItem* pChild = *(pLeaf->ppItems + i);
        result = FUN_141d6a800(pChild, &rCtx);
    }
}

BSContainer::ForEachResult FUN_141d699b0(BSScrapArray<SystemIndexData>* apArray, const OuterFunctor& aFunctor)
{
    for (SystemIndexData& element : *apArray)
    {
        CallbackResult* pFound = element.pNode->GetResult(element.unk08);
        if (pFound)
        {
            *aFunctor.pFoundFlag = 1;
            int32_t sharedState = 0;
            for (InnerItem* pItem : *aFunctor.pItems)
            {
                TraverseContext ctx;
                ctx.pElement = &element;
                ctx.pSharedState = &sharedState;
                ctx.ppFound = &pFound;
                TraverseItem(pItem, ctx);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_141d699b0

// @f4 0x141d69de0
namespace f4m_141d69de0 {
// src: PC_PDB_2019 0x141d69de0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class BSFixedString;
extern "C" BSFixedString const DAT_146542bd8;

class NiObjectNET {
public:
    virtual ~NiObjectNET();
    bool RemoveExtraData(BSFixedString const& aString);
};

class NiNode;

class NiAVObject : public NiObjectNET {
public:
    virtual void vfn_08();
    virtual void vfn_10();
    virtual void vfn_18();
    virtual void vfn_20();
    virtual void vfn_28();
    virtual void vfn_30();
    virtual void vfn_38();
    virtual NiNode* GetAsNiNode();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    T* get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <class T>
class NiTObjectArray {
public:
    void* _vptr;
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
    uint16_t _pad16;
};

class NiNode : public NiAVObject {
public:
    char _pad[288 - sizeof(NiAVObject)];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;

    BSContainer::ForEachResult FUN_141d69de0(void const*) const;
};

BSContainer::ForEachResult NiNode::FUN_141d69de0(void const*) const
{
    BSContainer::ForEachResult res = BSContainer::CONTINUE;
    for (unsigned int i = 0; res == BSContainer::CONTINUE && i < m_kChildren.m_usESize; ++i) {
        NiAVObject* child = m_kChildren.m_pBase[i].m_pObject;
        if (child) {
            if (child->GetAsNiNode()) {
                child->RemoveExtraData(DAT_146542bd8);
            }
        }
    }
    return res;
}
}   // namespace f4m_141d69de0

// @f4 0x141d69e50
namespace f4m_141d69e50 {
// src: reasoned name unknown; kept as the placeholder.
// Asks each child for its object and tests it until one passes; returns 1 while none has.

class Child141d69e50
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void* GetObject();
};

bool FUN_141d691e0(void** object, void* argument);

struct Search141d69e50
{
    void** found;
    bool* passed;
    void* argument;
};

struct Node141d69e50
{
    uint8_t unk000[0x128];
    Child141d69e50** children;
    uint16_t unk130;
    uint16_t childCount;

    uint32_t FUN_141d69e50(Search141d69e50* search);
};

uint32_t Node141d69e50::FUN_141d69e50(Search141d69e50* search)
{
    uint32_t keepGoing = 1;
    uint32_t i = 0;
    do
    {
        if (i >= childCount)
            break;
        Child141d69e50* child = children[i];
        if (child)
        {
            *search->found = child->GetObject();
            if (*search->found)
                *search->passed = FUN_141d691e0(search->found, search->argument);
            keepGoing = *search->passed == 0;
        }
        ++i;
    } while (keepGoing == 1);
    return keepGoing;
}
}   // namespace f4m_141d69e50

// @f4 0x141d69ee0
namespace f4m_141d69ee0 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (NiMatrix3: rows padded to 16 bytes)
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& p)
    {
        float fX = p.x;
        float fW = p.w;
        float fZ = p.z;
        float fY = p.y;
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
        return *this;
    }

    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 (NiTransform)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};

// src: PC_PDB_2019 (NiAVObject, reduced to the local transform)
class NiAVObject
{
public:
    void* __vftable;            // 00
    char m_pad08[0x30 - 0x08];
    NiTransform m_kLocal;       // 30
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

template <class T>
class NiTObjectArray
{
public:
    void* __vftable;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

class NiNode : public NiAVObject
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const;

    char m_pad70[0x120 - 0x70];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // +0x120
};

// src: PC_PDB_2019 0x141d69ee0
template <class T>
BSContainer::ForEachResult NiNode::ForEachChild(const T& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}

// The lambda (BSConnectPoint.cpp): gives every child the captured local transform.
struct SetChildLocalTransformFunctor
{
    const NiTransform& kTransform;

    BSContainer::ForEachResult operator()(NiAVObject* pChild) const
    {
        pChild->m_kLocal = kTransform;
        return BSContainer::FER_CONTINUE;
    }
};

template BSContainer::ForEachResult NiNode::ForEachChild<SetChildLocalTransformFunctor>(const SetChildLocalTransformFunctor&) const;
}   // namespace f4m_141d69ee0
