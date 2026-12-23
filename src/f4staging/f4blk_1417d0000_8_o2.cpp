// src/f4staging/f4blk_1417d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <windows.h>

// @f4 0x1417d8030
namespace f4m_1417d8030 {
// src: reasoned; the object the view forwards to
class Target_1417d8030 {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14(int index, void* value);
};

struct Owner_1417d8030 {
    char unk00[0x18];
    Target_1417d8030* target;  // 18
};

struct View_1417d8030 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d8030* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 14 of the owner target, with the index offset by this view base. Name unknown.
void FUN_1417d8030(const View_1417d8030* view, int index, void* value)
{
    view->owner->target->Slot14(index + view->base, value);
}
}   // namespace f4m_1417d8030

// @f4 0x1417d8050
namespace f4m_1417d8050 {
void FUN_1417d8050()
{
}
}   // namespace f4m_1417d8050

// @f4 0x1417d8060
namespace f4m_1417d8060 {
// src: reasoned; a 16-byte entry (pointer, then a 64-bit value)
struct Entry_1417d8060 {
    void* pointer;    // 00
    long long value;  // 08
};

struct Array_1417d8060 {
    Entry_1417d8060* entries;  // 00
};

// src: reasoned; stores the value of entry i. Name unknown.
void FUN_1417d8060(Array_1417d8060* array, int i, int value)
{
    array->entries[i].value = value;
}
}   // namespace f4m_1417d8060

// @f4 0x1417d8080
namespace f4m_1417d8080 {
// src: PC_PDB_2019 0x1417d8080 VecArrayImplementation::setVec
struct hkTypeManagerType;
int FUN_141935b60(hkTypeManagerType* t);
struct VecArrayImplementation { char pad[0x10]; float* m_data; int m_size; int m_cap; void* m_world; hkTypeManagerType* m_type; };
void FUN_1417d8080(VecArrayImplementation* self, int index, const float* val)
{
  int n = FUN_141935b60(self->m_type);
  for (int i = 0; i < n; i++) {
    self->m_data[index * n + i] = val[i];
  }
}
}   // namespace f4m_1417d8080

// @f4 0x1417d8190
namespace f4m_1417d8190 {
// src: reasoned; the object the view forwards to
class Target_1417d8190 {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12(int index, void* value);
};

struct Owner_1417d8190 {
    char unk00[0x18];
    Target_1417d8190* target;  // 18
};

struct View_1417d8190 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d8190* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 12 of the owner target, with the index offset by this view base. Name unknown.
void FUN_1417d8190(const View_1417d8190* view, int index, void* value)
{
    view->owner->target->Slot12(index + view->base, value);
}
}   // namespace f4m_1417d8190

// @f4 0x1417d81b0
namespace f4m_1417d81b0 {
struct Obj_1417d81b0
{
    void FUN_1417d81b0();
};

void Obj_1417d81b0::FUN_1417d81b0()
{
}
}   // namespace f4m_1417d81b0

// @f4 0x1417d81c0
namespace f4m_1417d81c0 {
struct Object_1417d81c0
{
    uint8_t unk00[0x20];
    uint32_t value; // 0x20
};

// Sets the 32-bit field at offset 0x20.
void FUN_1417d81c0(Object_1417d81c0* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_1417d81c0

// @f4 0x1417d81d0
namespace f4m_1417d81d0 {
class hkDataWorldDict;

class hkDataRefCounted {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_externalCount;
    int m_count;

    hkDataRefCounted() : m_memSizeAndFlags(0), m_externalCount(0xffff), m_count(0) {}
    virtual ~hkDataRefCounted();

    void addExternalReference() {
        ++m_count;
    }

    void removeExternalReference() {
        if (--m_count == 0) {
            delete this;
        }
    }

    static void* operator new(size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkDataRefCounted));
        }
    }
};

class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
};

struct ArrayOfTuplesImplementation : public hkDataArrayImpl {
    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    mutable ArrayOfTuplesImplementation* m_swizzle;

    ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* impl, int tupleCount)
        : m_world(world)
        , m_impl(impl)
        , m_tupleCount(tupleCount)
        , m_swizzle(0)
    {}

    void setImpl(hkDataArrayImpl* impl) {
        if (impl) {
            impl->addExternalReference();
        }
        if (m_impl) {
            m_impl->removeExternalReference();
        }
        m_impl = impl;
    }

    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
};

// src: PC_PDB_2019 0x1417d81d0
hkDataArrayImpl* ArrayOfTuplesImplementation::swizzleObjectMember(const char* name) const {
    if (!m_swizzle) {
        m_swizzle = new ArrayOfTuplesImplementation(m_world, 0, m_tupleCount);
        m_swizzle->addExternalReference();
    }
    m_swizzle->setImpl(m_impl->swizzleObjectMember(name));
    return m_swizzle;
}
}   // namespace f4m_1417d81d0

// @f4 0x1417d82a0
namespace f4m_1417d82a0 {
int FUN_1417d09c0(void* object);

struct Entry_1417d82a0 {
    void* unk00;   // 00
    void* value;   // 08
};

struct Object_1417d82a0 {
    void* unk00;               // 00
    void* unk08;               // 08
    Entry_1417d82a0* entries;  // 10
};

// src: reasoned; the value of the entry FUN_1417d09c0 selects. Name unknown.
void* FUN_1417d82a0(Object_1417d82a0* object)
{
    return object->entries[FUN_1417d09c0(object)].value;
}
}   // namespace f4m_1417d82a0

// @f4 0x1417d82d0
namespace f4m_1417d82d0 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long idx);

extern unsigned long DAT_145b02960;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xFFFF0000), pad0c(0) {}
    virtual ~hkDataRefCounted() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }

    void* operator new(size_t, void* p) { return p; }

    uint32_t m_memSizeAndRefCount;      // 0x08
    uint32_t pad0c;
};

class ImplBase_1417d82d0
{
public:
    virtual void Dummy00();
    virtual void Dummy08();
    virtual void Dummy10();
    virtual void Dummy18();
    virtual void Dummy20();
    virtual void Dummy28();
    virtual void Dummy30();
    virtual void Dummy38();
    virtual void Dummy40();
    virtual void Dummy48();
    virtual void* GetImpl();            // 0x50
};

namespace ArrayOfTuplesImplementation
{
    class View : public hkDataRefCounted
    {
    public:
        View(void* i, uint32_t idx) : impl((ImplBase_1417d82d0*)i), index(idx) {}
        virtual ~View();
        virtual void Dummy10();
        virtual void Dummy18();
        virtual void Dummy20();
        virtual void Dummy28();
        virtual void Dummy30();
        virtual void Dummy38();
        virtual void Dummy40();
        virtual void Dummy48();
        virtual void Dummy50();
        virtual View* FUN_1417d82d0();  // slot 10

        ImplBase_1417d82d0* impl;       // 0x10
        uint32_t index;                 // 0x18
    };
}

ArrayOfTuplesImplementation::View* ArrayOfTuplesImplementation::View::FUN_1417d82d0()
{
    void* source = impl->GetImpl();
    void* memory = hkDataRefCounted::operator new(sizeof(View));
    if (memory)
        return new (memory) View(source, index);
    return (View*)memory;
}
}   // namespace f4m_1417d82d0

// @f4 0x1417d8350
namespace f4m_1417d8350 {
struct Obj_1417d8350
{
    void* FUN_1417d8350();
};

void* Obj_1417d8350::FUN_1417d8350()
{
    return 0;
}
}   // namespace f4m_1417d8350

// @f4 0x1417d8360
namespace f4m_1417d8360 {
// src: PC_PDB_2019 0x1417d8360

struct hkStringMapOperations;
class hkDataWorldDict;

class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual hkDataWorldDict* getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl* getParent() const;
};

class hkDataClassDict : public hkDataClassImpl {
};

// src: PC_PDB_2019 0x1417c8ad0
template <typename OPS, typename ALLOC>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    void insert(hkUlong key, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    int unk10;
};

template <typename V, typename ALLOC = hkContainerHeapAllocator>
class hkStringMap {
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, ALLOC>::Iterator Iterator;

    Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    void insert(const char* key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }

    hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;
};

// src: PC_PDB_2019 0x1417d4ff0
template <typename K, typename V, typename M>
class hkSerializeMultiMap {
public:
    // Q14: noalias keeps the address-taken parameter in its register across the calls before it (the game's build knew this of the callee)
    unsigned int __declspec(noalias) insert(K k, const V& v);
};

// src: PC_PDB_2019 0x1417d8360
class hkDataWorldDict {
public:
    class ObjectTracker {
    public:
        void trackClass(hkDataClassDict* klass);

        hkMemoryAllocator* m_allocator;
        hkStringMap<hkDataClassDict*> m_classes;
        hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_derivedFromParent;
    };
};

// src: PC_PDB_2019 0x1417d8360
void hkDataWorldDict::ObjectTracker::trackClass(hkDataClassDict* klass)
{
    hkDataClassDict* parent = static_cast<hkDataClassDict*>(klass->getParent());
    if (!m_classes.isValid(m_classes.findKey(klass->getName()))) {
        m_classes.insert(klass->getName(), klass);
        if (parent) {
            m_derivedFromParent.insert(parent, klass);
        }
    }
}
}   // namespace f4m_1417d8360

// @f4 0x1417d83f0
namespace f4m_1417d83f0 {
// addr: 0x1417d83f0
// src: reasoned; adds a class dictionary entry for an object and remembers the first object

class hkDataClassDict;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class DictObjBase_1417d83f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual hkDataClassDict* getClass();
};

class hkDataObjectDict : public DictObjBase_1417d83f0
{
};

class MapBase_1417d83f0
{
public:
    void* storage;
};

template <class K, class V, class M>
class hkSerializeMultiMap : public MapBase_1417d83f0
{
public:
    unsigned int insert(K key, V const& value);
};

typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > ClassMap_1417d83f0;

struct Holder_1417d83f0
{
    unsigned char unk00[0x48];
    hkDataObjectDict* first;
    ClassMap_1417d83f0 map;
};

void FUN_1417d83f0(Holder_1417d83f0* self, hkDataObjectDict* obj)
{
    hkDataObjectDict* o = obj;
    self->map.insert(obj->getClass(), obj);
    if (self->first == 0)
        self->first = o;
}
}   // namespace f4m_1417d83f0

// @f4 0x1417d8440
namespace f4m_1417d8440 {
struct Key_1417d8440
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void* unk30();   
};

struct Object_1417d8440
{
    void* unk00;               
    uint32_t unk08;            
    uint32_t unk0c;            
};

struct Map_1417d8440
{
    uint8_t unk00[0xa8];
    uint8_t table[1];          
};

extern uint32_t DAT_145b02960;
extern char DAT_14382a4d0;

void* FUN_1416dc990(void* map, void* key, uint32_t flags);
void* FUN_1416dca50(void* map, void* keyType, void* key, Object_1417d8440* entry);

void* FUN_1417d8440(Map_1417d8440* map, Key_1417d8440* key)
{
    void* hash = key->unk30();
    Object_1417d8440* entry = (Object_1417d8440*)FUN_1416dc990(map->table, hash, 0);

    if (entry == 0)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        void* allocator = *(void**)((uint8_t*)tls + 0x58);
        void* vtable = *(void**)allocator;
        typedef void* (__fastcall *AllocFn_1417d8440)(void*, int);
        entry = (Object_1417d8440*)((AllocFn_1417d8440)(*(void**)((uint8_t*)vtable + 8)))(allocator, 0x10);

        if (entry != 0)
        {
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk0c = 0xffffffff;
        }
        else
        {
            entry = 0;
        }

        FUN_1416dca50(map->table, &DAT_14382a4d0, hash, entry);
    }

    return FUN_1416dca50(entry, &DAT_14382a4d0, key, 0);
}
}   // namespace f4m_1417d8440

// @f4 0x1417d87d0
namespace f4m_1417d87d0 {
// addr: 0x1417d87d0
// src: reasoned from the pointer map lookup and removal calls

struct Result_1417d87d0
{
    int m_enum;
};

struct PointerMap_1417d87d0
{
    unsigned __int64 FUN_1416dc990(unsigned __int64 key, unsigned __int64 def) const;
    Result_1417d87d0 FUN_1416dcbc0(unsigned __int64 key);
};

struct Keyed_1417d87d0
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual unsigned __int64 getKey();
};

struct Owner_1417d87d0
{
    char pad[0xa8];
    PointerMap_1417d87d0 m_map;
};

void FUN_1417d87d0(Owner_1417d87d0* self, Keyed_1417d87d0* obj)
{
    PointerMap_1417d87d0* inner = (PointerMap_1417d87d0*)self->m_map.FUN_1416dc990(obj->getKey(), 0);
    inner->FUN_1416dcbc0((unsigned __int64)obj);
}
}   // namespace f4m_1417d87d0

// @f4 0x1417d8c20
namespace f4m_1417d8c20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object5
{
    void* m0; // +0x0
};

extern int DAT_145b02960;
extern unsigned char DAT_142dc9928[];
void FUN_141938d90(void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*);

void* FUN_1417d8c20(Object4* apArg1, Object5* apArg2)
{
    Object* result = (Object*)(TlsGetValue(DAT_145b02960, apArg2));
    Object3* result2 = (Object3*)result->m58->vf1(0x30);
    Object3* value5;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0000;
        result2->mc = 0;
        result2->m0 = DAT_142dc9928;
        FUN_141938d90(&result2->m10, &apArg1->m40);
        result2->m20 = apArg1;
        result2->m28 = 0;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    apArg2->m0 = value5;
    if (value5 != 0)
    {
        ++(*(unsigned short*)&value5->m8);
        ++value5->mc;
    }
    return apArg2;
}
}   // namespace f4m_1417d8c20

// @f4 0x1417d8cc0
namespace f4m_1417d8cc0 {
struct Target_1417d8cc0;
struct Provider_1417d8cc0;
struct Item_1417d8cc0;
struct Registry_1417d8cc0;
struct Factory_1417d8cc0;
struct GlobalObject_1417d8cc0;

struct Context_1417d8cc0 {
    void* unk00; 
    void* unk08; 
    Target_1417d8cc0* unk10; 
};

struct Source_1417d8cc0 {
    Provider_1417d8cc0* unk00; 
};

struct Provider_1417d8cc0 {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

struct Target_1417d8cc0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual Item_1417d8cc0* unk28(void* arg);
};

struct Item_1417d8cc0 {
};

struct Registry_1417d8cc0 {
    virtual void unk00();
    virtual void* unk08(uint32_t key);
};

struct TlsBlock_1417d8cc0 {
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    void* unk38; 
    void* unk40; 
    void* unk48; 
    void* unk50; 
    Registry_1417d8cc0* unk58; 
};

struct GlobalObject_1417d8cc0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Factory_1417d8cc0* unk20();
};

struct Factory_1417d8cc0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void* unk40(void* arg);
};

struct Local_1417d8cc0 {
    void* unk00; 
    void* unk08; 
};

extern uint32_t DAT_145b02960;
extern void* DAT_145b02b90;
extern "C" {

uint32_t FUN_1414ffa80(Item_1417d8cc0* item);
void FUN_1416550c0(void* target, void* arg, uint32_t flags);
void FUN_1417c6320(void* target, void* context, uint32_t flags);
void FUN_1417d9230(Local_1417d8cc0* out, Context_1417d8cc0* context, uint32_t flags);
}

void FUN_1417d8cc0(Context_1417d8cc0* context, Source_1417d8cc0* source)
{
    Target_1417d8cc0* target = context->unk10;
    void* value = source->unk00->unk10();
    Item_1417d8cc0* item = target->unk28(value);
    uint32_t key = FUN_1414ffa80(item);
    TlsBlock_1417d8cc0* tls = static_cast<TlsBlock_1417d8cc0*>(TlsGetValue(DAT_145b02960));
    void* result = tls->unk58->unk08(key);
    Local_1417d8cc0 local;
    local.unk08 = item;
    local.unk00 = result;
    if (result != 0) {
        uint32_t code = FUN_1414ffa80(item);
        FUN_1416550c0(local.unk00, nullptr, code);
        Factory_1417d8cc0* factory = (*reinterpret_cast<GlobalObject_1417d8cc0**>(&DAT_145b02b90))->unk20();
        void* value2 = source->unk00->unk10();
        void* derived = factory->unk40(value2);
        if (derived != 0)
            FUN_1417c6320(derived, local.unk00, 0);
    }
    FUN_1417d9230(&local, context, 0);
}
}   // namespace f4m_1417d8cc0

// @f4 0x1417d8db0
namespace f4m_1417d8db0 {
// The native data world has no array storage of its own.
// src: PC_PDB_2019 0x1417d8db0
extern "C" void* FUN_1417d8db0()
{
    return NULL;
}
}   // namespace f4m_1417d8db0

// @f4 0x1417d8dc0
namespace f4m_1417d8dc0 {
struct Obj_1417d8dc0
{
    void* FUN_1417d8dc0();
};

void* Obj_1417d8dc0::FUN_1417d8dc0()
{
    return 0;
}
}   // namespace f4m_1417d8dc0

// @f4 0x1417d8dd0
namespace f4m_1417d8dd0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_1417d8dd0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1417d8dd0

// @f4 0x1417d8de0
namespace f4m_1417d8de0 {
struct LocalArray_1417d8de0 {
    void** data;
    int32_t count;
    int32_t capacity;
    inline void*& operator[](int i) { return data[i]; }
    inline int getSize() const { return count; }
};

struct Output_1417d8de0 {
    void** data;         
    int32_t count;       
    int32_t capacity;    
};

struct Source_1417d8de0 {
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual void unk28();  
    virtual void unk30(LocalArray_1417d8de0* out);  
};

struct Object_1417d8de0 {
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
    virtual void* unk50(void* value);  
    uint64_t unk08Pad;           
    Source_1417d8de0* source;    
};

struct AllocatorVtable_1417d8de0 {
    void (*unk00)();                                    
    void (*unk08)();                                    
    void (*unk10)();                                    
    void (*unk18)();                                    
    void (*unk20)(void* self, void* data, uint32_t sizeBytes);  
};

struct AllocatorObject_1417d8de0 {
    AllocatorVtable_1417d8de0* vtable;   
};

extern "C" uint8_t DAT_14382a4c8;
extern "C" AllocatorObject_1417d8de0 DAT_14382a4d0;

extern "C" uint8_t* FUN_1415002a0(void* element);
extern "C" void* FUN_1414ff3b0(void* element);
extern "C" void FUN_1414d7200(void* manager, Output_1417d8de0* output, uint32_t itemSize);

void FUN_1417d8de0(Object_1417d8de0* object, Output_1417d8de0* output)
{
    Source_1417d8de0* source = object->source;
    if (source == 0)
        return;

    LocalArray_1417d8de0 local;
    local.data = 0;
    local.count = 0;
    local.capacity = (int32_t)0x80000000;
    source->unk30(&local);

    for (int i = 0; i < local.getSize(); i++) {
        if (*FUN_1415002a0(local[i]) & 1)
            continue;
        void* result = object->unk50(FUN_1414ff3b0(local[i]));
        int32_t maxCount = output->capacity & 0x3fffffff;
        if (output->count == maxCount)
            FUN_1414d7200(&DAT_14382a4c8, output, 8);
        output->data[output->count] = result;
        output->count++;
    }

    int32_t capacity = local.capacity;
    local.count = 0;
    if (capacity >= 0) {
        AllocatorVtable_1417d8de0* vtable = DAT_14382a4d0.vtable;
        int numBytes = (capacity & 0x3fffffff) * 8;
        vtable->unk20(&DAT_14382a4d0, local.data, numBytes);
    }
}
}   // namespace f4m_1417d8de0

// @f4 0x1417d8f10
namespace f4m_1417d8f10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
    uint8_t pad18[0x10];
    unsigned char m28;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5(void*);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58;
};

struct Object4
{
    virtual void vf0();
    virtual Object5* vf1(int);
};

struct Object5
{
    void* m0;
    unsigned int m8;
    int mc;
    void* m10;
    void* m18;
};

extern int DAT_145b02960;
extern unsigned char DAT_142dc9748[];
void* FUN_1417c8e30(void*, void*, int);
void FUN_1417c8ee0(void*, void*, Object5*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* FUN_1417d8f10(Object* apArg1, void* apArg2)
{
    void* value3;
    if (apArg2 != 0)
    {
        void* result = FUN_1417c8e30(&apArg1->m28, apArg2, 0);
        if (result != 0)
        {
            return result;
        }
        void* result2 = apArg1->m10->vf5(apArg2);
        value3 = result2;
    }
    else
    {
        value3 = 0;
    }
    Object3* result3 = (Object3*)TlsGetValue(DAT_145b02960);
    Object5* result4 = (Object5*)result3->m58->vf1(0x20);
    Object5* value7;
    if (result4 != 0)
    {
        result4->m8 = 0xffff0000;
        result4->mc = 0;
        result4->m0 = DAT_142dc9748;
        result4->m10 = value3;
        result4->m18 = apArg1;
        value7 = result4;
    }
    else
    {
        value7 = 0;
    }
    FUN_1417c8ee0(&apArg1->m28, apArg2, value7);
    return value7;
}
}   // namespace f4m_1417d8f10

// @f4 0x1417d8fd0
namespace f4m_1417d8fd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned short m8; // +0x8
    uint8_t pada[0x2];
    int mc; // +0xc
};

extern int DAT_145b02960;
Object4* FUN_1417d94d0(void*, void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*, void*);

void* FUN_1417d8fd0(void* apArg1, Object3* apArg2, void* apArg3)
{
    Object* result = (Object*)(TlsGetValue(DAT_145b02960, apArg2, apArg3));
    void* result2 = result->m58->vf1(0x30);
    Object4* value4 = (Object4*)result2;
    if (result2 != 0)
    {
        Object4* result3 = (Object4*)(FUN_1417d94d0(result2, apArg3, apArg1));
        value4 = result3;
    }
    apArg2->m0 = value4;
    if (value4 != 0)
    {
        ++value4->m8;
        ++value4->mc;
    }
    return apArg2;
}
}   // namespace f4m_1417d8fd0
