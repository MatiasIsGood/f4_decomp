// src/f4staging/f4blk_141500000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141506040
namespace f4m_141506040 {
struct QwordArray_141506040 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, QwordArray_141506040* array, uint32_t itemSize);

uint64_t* FUN_141506040(QwordArray_141506040* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141506040

// @f4 0x1415060a0
namespace f4m_1415060a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1417c8e30(void*, void*, int);

void FUN_1415060a0(Object* apArg1, void* apArg2)
{
    FUN_1417c8e30(&apArg1->m18, apArg2, 0);
}
}   // namespace f4m_1415060a0

// @f4 0x1415060b0
namespace f4m_1415060b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1416dc990(void*, void*, int);

void FUN_1415060b0(Object2* apArg1, Object* apArg2)
{
    FUN_1416dc990(&apArg1->m10, apArg2->m0, 0);
}
}   // namespace f4m_1415060b0

// @f4 0x1415060c0
namespace f4m_1415060c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1416dc990(void*, void*, int);

void FUN_1415060c0(Object* apArg1, void* apArg2)
{
    FUN_1416dc990(&apArg1->m10, apArg2, 0);
}
}   // namespace f4m_1415060c0

// @f4 0x1415060d0
namespace f4m_1415060d0 {
extern void* DAT_145b070b0;

void* FUN_1415060d0()
{
    return DAT_145b070b0;
}
}   // namespace f4m_1415060d0

// @f4 0x1415060e0
namespace f4m_1415060e0 {
// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator getIterator() const;
    hkUlong getValue(Iterator i) const;
    Iterator getNext(Iterator i) const;
    hkBool isValid(Iterator i) const;

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const
    {
        return m_map.getIterator();
    }
    V getValue(Iterator i) const
    {
        return (V)m_map.getValue(i);
    }
    Iterator getNext(Iterator i) const
    {
        return m_map.getNext(i);
    }
    hkBool isValid(Iterator i) const
    {
        return m_map.isValid(i);
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual const char* getName() const = 0;
    virtual const hkClass* getClassByName(const char* className) const = 0;
    virtual void getClasses(hkArray<const hkClass*>& classes) const = 0;
};

// Havok 2014.1 hkDynamicClassNameRegistry.h
class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    virtual const char* getName() const;
    virtual const hkClass* getClassByName(const char* className) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

protected:
    const char* m_name;
    hkStringMap<const hkClass*> m_map;
};

// src: PC_PDB_2019 0x1415060e0
void hkDynamicClassNameRegistry::getClasses(hkArray<const hkClass*>& classes) const
{
    hkStringMap<const hkClass*>::Iterator iter = m_map.getIterator();
    while (m_map.isValid(iter))
    {
        classes.expandOne() = m_map.getValue(iter);
        iter = m_map.getNext(iter);
    }
}
}   // namespace f4m_1415060e0

// @f4 0x1415061a0
namespace f4m_1415061a0 {
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
public:
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* getClassFromVtable(const void* vtable);
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

protected:
    hkPointerMap<const void*, const hkClass*> m_map;
};

// Appends every registered class to classes.
// src: PC_PDB_2019 0x1415061a0
void hkVtableClassRegistry::getClasses(hkArray<const hkClass*>& classes) const
{
    hkPointerMap<const void*, const hkClass*>::Iterator iter = m_map.getIterator();
    while (m_map.isValid(iter))
    {
        classes.pushBack(m_map.getValue(iter));
        iter = m_map.getNext(iter);
    }
}
}   // namespace f4m_1415061a0

// @f4 0x141506330
namespace f4m_141506330 {
// FUN_141506330: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_141506330(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_141506330

// @f4 0x141506340
namespace f4m_141506340 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t FUN_141506340(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace f4m_141506340

// @f4 0x141506380
namespace f4m_141506380 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t FUN_141506380(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace f4m_141506380

// @f4 0x1415063c0
namespace f4m_1415063c0 {
void FUN_1417c8d70();

void FUN_1415063c0(void)
{
    FUN_1417c8d70();
    return;
}
}   // namespace f4m_1415063c0

// @f4 0x1415063d0
namespace f4m_1415063d0 {
// src: PC_PDB_2019 0x1415063d0  int hkArrayBase<hkClass const*>::FUN_1415063d0() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1415063d0() const;
};

int hkArrayBase::FUN_1415063d0() const
{
    return size;
}
}   // namespace f4m_1415063d0

// @f4 0x1415063e0
namespace f4m_1415063e0 {
extern void* DAT_145b070b8;

void* FUN_1415063e0()
{
    return DAT_145b070b8;
}
}   // namespace f4m_1415063e0

// @f4 0x1415063f0
namespace f4m_1415063f0 {
struct Table_1415063f0
{
    void** entries;   
};

void* FUN_1415063f0(Table_1415063f0* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace f4m_1415063f0

// @f4 0x141506400
namespace f4m_141506400 {
struct Table_141506400
{
    void** entries;   
};

void* FUN_141506400(Table_141506400* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace f4m_141506400

// @f4 0x141506410
namespace f4m_141506410 {
void FUN_1417c8e20();

void FUN_141506410(void)
{
    FUN_1417c8e20();
    return;
}
}   // namespace f4m_141506410

// @f4 0x141506420
namespace f4m_141506420 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_141506420();
};

// FUN_141506420: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_141506420()
{
    return this->unk20;
}
}   // namespace f4m_141506420

// @f4 0x141506430
namespace f4m_141506430 {
extern void* DAT_145b070a8;

void* FUN_141506430()
{
    return DAT_145b070a8;
}
}   // namespace f4m_141506430

// @f4 0x141506440
namespace f4m_141506440 {
void FUN_1416dc990();

void FUN_141506440(void)
{
    FUN_1416dc990();
    return;
}
}   // namespace f4m_141506440

// @f4 0x141506450
namespace f4m_141506450 {
void FUN_1417c8e30();

void FUN_141506450(void)
{
    FUN_1417c8e30();
    return;
}
}   // namespace f4m_141506450

// @f4 0x141506460
namespace f4m_141506460 {
// src: reasoned (stand-in types)
class hkTypeInfo;
class hkClass;
class hkVtableClassRegistry {
public:
    void registerList(const hkTypeInfo* const* typeInfos, const hkClass* const* classes);
};
class hkTypeInfoRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void registerClassList(const hkClass* const* classes);  // slot 10, 0x50
};
class hkDumbRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void addType(const hkTypeInfo* info);  // slot 4, 0x20
};

extern hkTypeInfoRegistry* DAT_145b070b0;      // src: reasoned
extern hkDumbRegistry* DAT_145b070b8;          // src: reasoned
extern hkVtableClassRegistry* DAT_145b070a8;   // src: reasoned
extern const hkClass* DAT_145b02b98[];         // src: reasoned
extern const hkTypeInfo* DAT_142e3edf0[];      // src: reasoned
extern const hkClass* DAT_142e40880[];         // src: reasoned

class hkBuiltinTypeRegistry {
public:
    virtual void init();
};

// src: PC_PDB_2019 0x141506460
class hkDefaultBuiltinTypeRegistry : public hkBuiltinTypeRegistry {
public:
    virtual void init();
};

void hkDefaultBuiltinTypeRegistry::init() {
    DAT_145b070b0->registerClassList((const hkClass* const*)DAT_145b02b98);
    hkDumbRegistry* reg = DAT_145b070b8;
    for (const hkTypeInfo* const* p = DAT_142e3edf0; *p; ++p) {
        reg->addType(*p);
    }
    DAT_145b070a8->registerList(DAT_142e3edf0, DAT_142e40880);
}
}   // namespace f4m_141506460

// @f4 0x141506580
namespace f4m_141506580 {
void FUN_1417c90b0(void*, void*);

void* FUN_141506580(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141506580

// @f4 0x1415065a0
namespace f4m_1415065a0 {
// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator getIterator() const;
    hkUlong getValue(Iterator i) const;
    Iterator getNext(Iterator i) const;
    hkBool isValid(Iterator i) const;

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const
    {
        return m_map.getIterator();
    }
    V getValue(Iterator i) const
    {
        return (V)m_map.getValue(i);
    }
    Iterator getNext(Iterator i) const
    {
        return m_map.getNext(i);
    }
    hkBool isValid(Iterator i) const
    {
        return m_map.isValid(i);
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual const char* getName() const = 0;
    virtual const hkClass* getClassByName(const char* className) const = 0;
    virtual void getClasses(hkArray<const hkClass*>& classes) const = 0;
};

// Havok 2014.1 hkDynamicClassNameRegistry.h
class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    virtual const char* getName() const;
    virtual void setName(const char* name);
    virtual const hkClass* getClassByName(const char* className) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;
    virtual void registerClass(const hkClass* klass, const char* name = 0);
    virtual void registerList(const hkClass* const* classes);
    virtual void merge(const hkStringMap<const hkClass*>& mergeFromMap);
    virtual void merge(const hkClassNameRegistry& mergeFrom);

protected:
    const char* m_name;
    hkStringMap<const hkClass*> m_map;
};

// src: PC_PDB_2019 0x1415065a0
void hkDynamicClassNameRegistry::merge(const hkStringMap<const hkClass*>& mergeFromMap)
{
    hkStringMap<const hkClass*>::Iterator iter = mergeFromMap.getIterator();
    while (mergeFromMap.isValid(iter))
    {
        registerClass(mergeFromMap.getValue(iter));
        iter = mergeFromMap.getNext(iter);
    }
}
}   // namespace f4m_1415065a0

// @f4 0x141506630
namespace f4m_141506630 {
class Allocator_1415036a0;

class Source_141506630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(void* out);   
};

class Target_141506630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40(void* item, void* unused);   
};

class Allocator_141506630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct PtrArray_141506630 {
    void** data;      
    uint32_t size;    
    uint32_t capacity;
};

extern Allocator_1415036a0 DAT_14382a4d0;

void FUN_141506630(Target_141506630* target, Source_141506630* source)
{
    PtrArray_141506630 collected;
    collected.data = 0;
    collected.size = 0;
    collected.capacity = 0x80000000;

    source->unk30(&collected);

    for (int index = 0; index < (int)collected.size; ++index) {
        void* item = collected.data[index];
        target->unk40(item, 0);
    }

    uint32_t capacity = collected.capacity;
    collected.size = 0;
    if ((int)capacity >= 0) {
        Allocator_141506630* allocator = reinterpret_cast<Allocator_141506630*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
        allocator->unk20(collected.data, (capacity & 0x3fffffff) * 8);
    }
}
}   // namespace f4m_141506630

// @f4 0x1415066f0
namespace f4m_1415066f0 {
// FUN_1415066f0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1415066f0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1415066f0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1415066f0(const uint64_t& t);
}   // namespace f4m_1415066f0

// @f4 0x141506750
namespace f4m_141506750 {
struct Object_141506750
{
    void* unk00;
    void* unk08;
    void* unk10;
};

void* FUN_1414ff3b0(void* self);
void FUN_1417c8ee0(void* self, void* arg1, void* arg2);

void FUN_141506750(Object_141506750* self, void* arg1, void* arg2)
{
    if (arg2 == 0)
        arg2 = FUN_1414ff3b0(arg1);

    FUN_1417c8ee0((char*)self + 0x18, arg2, arg1);
}
}   // namespace f4m_141506750

// @f4 0x141506790
namespace f4m_141506790 {
struct Object_141506790;

struct Processor_141506790
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40(Object_141506790* entry, int flags);
};

void FUN_141506790(Processor_141506790* processor, Object_141506790** entries)
{
    Object_141506790** current = entries;
    Object_141506790* entry = *current;
    while (entry != 0) {
        processor->unk40(entry, 0);
        entry = *(++current);
    }
}
}   // namespace f4m_141506790

// @f4 0x1415067e0
namespace f4m_1415067e0 {
struct ItemLink_1415067e0
{
    void* value;
    ItemLink_1415067e0* next;
};

struct Receiver_1415067e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* item);
};

void FUN_1415067e0(Receiver_1415067e0* receiver, ItemLink_1415067e0* item)
{
    void* value = item->value;
    while (value != 0) {
        receiver->unk20(value);
        item = (ItemLink_1415067e0*)((char*)item + 8);
        value = *(void**)((char*)item + 0);
    }
}
}   // namespace f4m_1415067e0

// @f4 0x141506aa0
namespace f4m_141506aa0 {
// src: PC_PDB_2019 0x141506aa0
class hkReferencedObject
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable volatile long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

class hkTypeInfoRegistry : public hkReferencedObject
{
};

extern hkTypeInfoRegistry* DAT_145b070b8; // hkSingleton<hkTypeInfoRegistry>::s_instance

template <class T> class hkSingleton
{
public:
    static void replaceInstance(T* t)
    {
        if (DAT_145b070b8)
            DAT_145b070b8->removeReference();
        DAT_145b070b8 = t;
    }
};

template void hkSingleton<hkTypeInfoRegistry>::replaceInstance(hkTypeInfoRegistry*);
}   // namespace f4m_141506aa0

// @f4 0x141506b00
namespace f4m_141506b00 {
// src: PC_PDB_2019 0x141506b00
// Havok/Common/Serialize/Util/hkBuiltinTypeRegistry.cpp: swaps the vtable class registry singleton, dropping
// the reference the old instance held.

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: PC_PDB_2019 (hkSingleton<T>)
template <class T>
class hkSingleton
{
public:
    static void replaceInstance(T* t);
};

// src: PC_PDB_2019 (hkVtableClassRegistry, reduced)
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
};

extern hkVtableClassRegistry* DAT_145b070a8;   // hkSingleton<hkVtableClassRegistry>::s_instance

template <>
void hkSingleton<hkVtableClassRegistry>::replaceInstance(hkVtableClassRegistry* t)
{
    if (DAT_145b070a8)
    {
        DAT_145b070a8->removeReference();
    }
    DAT_145b070a8 = t;
}
}   // namespace f4m_141506b00

// @f4 0x141506b60
namespace f4m_141506b60 {
// src: PC_PDB_2019 0x141506b60
class hkDynamicClassNameRegistry {
public:
    virtual void setName(char const *);
};

void hkDynamicClassNameRegistry::setName(char const * value)
{
    *reinterpret_cast<char const **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10) = value;
}
}   // namespace f4m_141506b60

// @f4 0x141506b70
namespace f4m_141506b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

extern unsigned char DAT_142dbd288[];

Object* FUN_141506b70(Object* apArg1, int apArg2)
{
    apArg1->m8 = 0;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dbd288;
    return apArg1;
}
}   // namespace f4m_141506b70

// @f4 0x141506b90
namespace f4m_141506b90 {
struct Allocator_141506b90
{
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct Range_141506b90
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Object_141506b90
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct Result_141506b90
{
    uint64_t unk00;
    Object_141506b90* buffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Allocator_141506b90* allocator;
};

void FUN_141506b90(Result_141506b90* result, uint64_t a, uint64_t b, Allocator_141506b90* allocator)
{
    Object_141506b90* buffer = (Object_141506b90*)allocator->unk08(0x28);

    if (buffer != 0)
    {
        buffer->unk00 = 0;
        buffer->unk08 = 0;
        buffer->unk0c = 0x80000000;
        buffer->unk10 = 0;
        buffer->unk18 = 0;
        buffer->unk1c = 0x80000000;
        buffer->unk20 = 0;
    }
    else
    {
        buffer = 0;
    }

    result->unk38 = a;
    result->unk40 = b;
    result->buffer = buffer;
    result->unk18 = 0;
    result->unk20 = 0;
    result->unk28 = 0;
    result->unk30 = 0;
    result->allocator = allocator;
}
}   // namespace f4m_141506b90

// @f4 0x141506c30
namespace f4m_141506c30 {
// src: PC_PDB_2019 0x141506c30

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline void clearAndDeallocate(hkMemoryAllocator& a) {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            a.bufFree(m_data, (cap & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct Slab {
    void* m_a;
    void* m_b;
    void* m_c;
};

struct Implementation {
    hkArrayBase<Slab> m_slabs;
    hkArrayBase<void*> m_active;
    void* m_unk20;
};

class hkLifoAllocator {
public:
    void quit(hkMemoryAllocator* const allocators[3]);

    void* m_unk00;
    Implementation* m_impl;
    int m_slabSize;
    int m_pad14;
    void* m_cur;
    void* m_end;
    void* m_firstNonCachedSlab;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

void hkLifoAllocator::quit(hkMemoryAllocator* const allocators[3]) {
    if (m_cur) {
        m_internalAllocator->blockFree(*m_impl->m_active.m_data, m_slabSize);
    }
    if (m_cachedEmptySlab) {
        m_internalAllocator->blockFree(m_cachedEmptySlab, m_slabSize);
    }
    Implementation* impl = m_impl;
    impl->m_active.clearAndDeallocate(*m_internalAllocator);
    impl = m_impl;
    impl->m_slabs.clearAndDeallocate(*m_internalAllocator);
    m_internalAllocator->blockFree(m_impl, sizeof(Implementation));
    m_impl = 0;
    if (allocators) {
        hkMemoryAllocator** out = const_cast<hkMemoryAllocator**>(allocators);
        out[0] = m_slabAllocator;
        out[1] = m_largeAllocator;
        out[2] = m_internalAllocator;
    }
}
}   // namespace f4m_141506c30

// @f4 0x141506d40
namespace f4m_141506d40 {
class hkLifoAllocator
{
public:
    virtual void* blockAlloc(int numBytesIn);

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_impl;
    const int m_slabSize;
    void* m_cur;
    void* m_end;
};

// src: PC_PDB_2019 0x141506d40
void* hkLifoAllocator::blockAlloc(int numBytesIn)
{
    char* cur = (char*)m_cur;
    int aligned = (numBytesIn + 15) & ~15;
    char* newCur = cur + aligned;
    if (aligned > m_slabSize || newCur > (char*)m_end)
        return allocateFromNewSlab(aligned);
    m_cur = newCur;
    return cur;
}
}   // namespace f4m_141506d40

// @f4 0x141506d80
namespace f4m_141506d80 {
struct Object_141506d80
{
    uint8_t unk00[0x10];
    int32_t size;               
    uint8_t unk14[0x18 - 0x14];
    void* end;                  
    uint8_t unk20[0x28 - 0x20];
    void* unk28;                
};

void FUN_141507190(Object_141506d80* allocator, void* ptr, uint32_t size);

void FUN_141506d80(Object_141506d80* allocator, void* ptr, uint32_t size)
{
    int32_t alignedSize = (int32_t)((size + 0xF) & 0xFFFFFFF0);

    if ((int32_t)size <= allocator->size)
    {
        if ((char*)ptr + alignedSize == (char*)allocator->end && allocator->unk28 != ptr)
        {
            allocator->end = ptr;
            return;
        }
    }

    FUN_141507190(allocator, ptr, (uint32_t)alignedSize);
}
}   // namespace f4m_141506d80

// @f4 0x141506dc0
namespace f4m_141506dc0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* v1();
    virtual void* v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
    inline void* blockAlloc(int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        char* p = (char*)m_cur;
        char* next = p + rounded;
        if (rounded <= m_slabSize && next <= (char*)m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(rounded);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
    void* m_impl;
    const int m_slabSize;
    void* m_cur;
    void* m_end;
};

// src: PC_PDB_2019 0x141506dc0
void* hkLifoAllocator::bufAlloc(int& reqNumBytesInOut)
{
    int numBytes = (reqNumBytesInOut + 15) & ~15;
    reqNumBytesInOut = numBytes;
    return blockAlloc(numBytes);
}
}   // namespace f4m_141506dc0

// @f4 0x141506e00
namespace f4m_141506e00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};

// src: PC_PDB_2019 0x141506e00
void hkLifoAllocator::bufFree(void* p, int numBytes) {
    fastBlockFree(p, numBytes);
}
}   // namespace f4m_141506e00

// @f4 0x141506e40
namespace f4m_141506e40 {
class Allocator_141506e40 {
public:
    virtual void unk00();
    virtual void* unk08(uint32_t size);
    virtual void unk10(void* base, uint32_t size);

    uint64_t field08;
    uint64_t field10;
    uint64_t committed;
    uint64_t capacity;
};

void FUN_1417c6070(void* destination, const void* source, uint32_t size);

void* FUN_141506e40(Allocator_141506e40* allocator, void* base, uint32_t offset, uint32_t* used)
{
    uint32_t alignedOffset = (offset + 0xf) & 0xfffffff0;
    uint32_t alignedUsed = (*used + 0xf) & 0xfffffff0;

    *used = alignedUsed;

    int64_t offsetEnd = (int64_t)(int)alignedOffset + (int64_t)base;
    if ((uint64_t)offsetEnd == allocator->committed &&
        (uint64_t)((int64_t)(int)alignedUsed + (int64_t)base) <= allocator->capacity)
    {
        allocator->committed = (uint64_t)((int64_t)(int)alignedUsed + (int64_t)base);
        return base;
    }

    void* block = allocator->unk08(alignedUsed);
    uint32_t copySize = *used;
    if ((int)alignedOffset < (int)copySize)
        copySize = alignedOffset;
    FUN_1417c6070(block, base, copySize);
    allocator->unk10(base, alignedOffset);
    return block;
}
}   // namespace f4m_141506e40

// @f4 0x141506f20
namespace f4m_141506f20 {
struct Checkpoint_506f20 {
    void* m_cur;
    void* m_next;
    int m_idx;
    int m_pad;
};

struct Impl_506f20 {
    hkArrayBase<Checkpoint_506f20> m_checkpoints;
    hkArrayBase<void*> m_activePointers;
    int m_numExternalAllocations;
};

struct Lifo_141506f20 {
    void* m_vtable;
    Impl_506f20* m_impl;
    int m_slabSize;
    int m_pad14;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;

    void* FUN_141506f20(int nbytes);
};

void* Lifo_141506f20::FUN_141506f20(int nbytes) {
    if (nbytes > m_slabSize) {
        m_impl->m_numExternalAllocations++;
        return m_largeAllocator->blockAlloc(nbytes);
    }
    void* slab;
    if (m_cachedEmptySlab) {
        slab = m_cachedEmptySlab;
        m_cachedEmptySlab = 0;
    } else {
        if (m_impl->m_activePointers.getSize() < 2) {
            slab = m_internalAllocator->blockAlloc(m_slabSize);
        } else {
            m_impl->m_numExternalAllocations++;
            slab = m_slabAllocator->blockAlloc(m_slabSize);
        }
    }
    if (m_impl->m_activePointers.getSize() != 0) {
        Checkpoint_506f20& cp = m_impl->m_checkpoints._expandOne(*m_internalAllocator);
        cp.m_next = slab;
        cp.m_cur = m_cur;
        cp.m_idx = m_impl->m_activePointers.getSize() - 1;
        m_firstNonLifoEnd = slab;
    }
    m_end = (char*)slab + m_slabSize;
    m_cur = (char*)slab + nbytes;
    m_impl->m_activePointers._pushBack(*m_internalAllocator, slab);
    return slab;
}
}   // namespace f4m_141506f20
