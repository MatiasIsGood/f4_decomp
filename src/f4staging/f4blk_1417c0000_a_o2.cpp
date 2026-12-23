// src/f4staging/f4blk_1417c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417ca070
namespace f4m_1417ca070 {
class hkStreamReader {
public:
    virtual ~hkStreamReader();
    virtual void vfunc08() = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc18() = 0;
    virtual void vfunc20() = 0;
    virtual void vfunc28() = 0;
    virtual int skip(int nbytes) = 0;
    virtual int peek(void* buf, int nbytes) = 0;
};

// Note: vtable offsets:
// +0x00: dtor
// +0x08..+0x28: 5 virtuals
// +0x30: skip(int)
// +0x38: peek(void*, int)

namespace hkString {
    float atof(const char* s);
}

void eatWhiteSpace(hkStreamReader& reader);

extern float DAT_142c4b1f0;

// src: PC_PDB_2019 0x1417ca070
float readFloat(hkStreamReader& reader)
{
    eatWhiteSpace(reader);

    char storage[256];
    int len = 0;
    int nread = reader.peek(storage, 255);
    if (nread != 0 && ((storage[0] >= '0' && storage[0] <= '9') || storage[0] == '+' || storage[0] == '-' || storage[0] == '.' || storage[0] == ',')) {
        for (len = 1; len < nread; ++len) {
            char ch = storage[len];
            if ((ch >= '0' && ch <= '9') || ch == '+' || ch == '-' || ch == 'e' || ch == 'E' || ch == '.' || ch == ',') {
                if (ch == '.' || ch == ',') {
                    storage[len] = '.';
                }
            } else {
                break;
            }
        }
        reader.skip(len);
    } else {
        reader.skip(1);
    }

    storage[len] = '\0';

    if (len > 0) {
        return hkString::atof(storage);
    }
    return DAT_142c4b1f0;
}
}   // namespace f4m_1417ca070

// @f4 0x1417ca160
namespace f4m_1417ca160 {
uint16_t FUN_1417c9ef0(uint64_t address, bool* negative);

void FUN_1417ca160(uint64_t address, uint16_t* out)
{
    bool negative;
    uint16_t value = FUN_1417c9ef0(address, &negative);
    if (negative)
        value = -value;
    *out = value;
}
}   // namespace f4m_1417ca160

// @f4 0x1417ca190
namespace f4m_1417ca190 {
uint16_t FUN_1417c9ef0(uint64_t address, bool* negative);

void FUN_1417ca190(uint64_t address, uint16_t* out)
{
    bool negative;
    uint16_t value = FUN_1417c9ef0(address, &negative);
    if (negative)
        value = -value;
    *out = value;
}
}   // namespace f4m_1417ca190

// @f4 0x1417ca1c0
namespace f4m_1417ca1c0 {
struct ResultSlot_1417c9920;
int FUN_1417c9ef0(void*,ResultSlot_1417c9920*);

void FUN_1417ca1c0(void* self, int* result)
{
    uint8_t flag;
    int value = FUN_1417c9ef0(self, (ResultSlot_1417c9920*)&flag);
    if (flag != 0)
        value = -value;
    *result = value;
}
}   // namespace f4m_1417ca1c0

// @f4 0x1417ca1f0
namespace f4m_1417ca1f0 {
struct ResultSlot_1417c9920;
int FUN_1417c9ef0(void*,ResultSlot_1417c9920*);

void FUN_1417ca1f0(void* self, int* result)
{
    uint8_t flag;
    int value = FUN_1417c9ef0(self, (ResultSlot_1417c9920*)&flag);
    if (flag != 0)
        value = -value;
    *result = value;
}
}   // namespace f4m_1417ca1f0

// @f4 0x1417ca220
namespace f4m_1417ca220 {
struct Object;

int64_t FUN_1417c9ef0(Object* object, bool* flag);

void FUN_1417ca220(Object* object, int64_t* result)
{
    bool flag;
    int64_t value = FUN_1417c9ef0(object, &flag);
    if (flag)
        value = -value;
    *result = value;
}
}   // namespace f4m_1417ca220

// @f4 0x1417ca250
namespace f4m_1417ca250 {
struct Object;

int64_t FUN_1417c9ef0(Object* object, bool* flag);

void FUN_1417ca250(Object* object, int64_t* result)
{
    bool flag;
    int64_t value = FUN_1417c9ef0(object, &flag);
    if (flag)
        value = -value;
    *result = value;
}
}   // namespace f4m_1417ca250

// @f4 0x1417ca2e0
namespace f4m_1417ca2e0 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr() throw();
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca2e0
template <class T>
hkRefPtr<T>::~hkRefPtr() throw()
{
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = 0;
}

template class hkRefPtr<hkStreamReader>;
}   // namespace f4m_1417ca2e0

// @f4 0x1417ca340
namespace f4m_1417ca340 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1417ca340(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417ca340

// @f4 0x1417ca370
namespace f4m_1417ca370 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1417ca370(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417ca370

// @f4 0x1417ca3a0
namespace f4m_1417ca3a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1417ca3a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417ca3a0

// @f4 0x1417ca3f0
namespace f4m_1417ca3f0 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    void operator=(T* e);
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca3f0
template <class T>
void hkRefPtr<T>::operator=(T* e)
{
    if (e)
        e->addReference();
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = e;
}

template void hkRefPtr<hkStreamReader>::operator=(hkStreamReader* e);
}   // namespace f4m_1417ca3f0

// @f4 0x1417ca480
namespace f4m_1417ca480 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void pad1();
    virtual void pad2();
    virtual void deleteThisReferencedObject() const;

    union {
        struct {
            short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = m_memSizeAndRefCount;
                newVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newVal, oldVal) != oldVal);
            if ((newVal & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }
};

class hkStreamReader : public hkReferencedObject {};

template <typename T>
class hkRefNew {
public:
    T* m_pntr;
};

template <typename T>
class hkRefPtr {
public:
    void operator=(hkRefNew<T> e);
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca480
template <>
void hkRefPtr<hkStreamReader>::operator=(hkRefNew<hkStreamReader> e) {
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e.m_pntr;
}
}   // namespace f4m_1417ca480

// @f4 0x1417ca4f0
namespace f4m_1417ca4f0 {
// src: PC_PDB_2019 0x1417ca4f0
// hkIstream's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkIstream : public hkReferencedObject
{
public:
    virtual ~hkIstream();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkIstream) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_1417ca4f0(unsigned int auiFlags);

    uint8_t unk10[0x18 - 0x10];
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkIstream::FUN_1417ca4f0(unsigned int auiFlags)
{
    this->hkIstream::~hkIstream();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417ca4f0

// @f4 0x1417ca550
namespace f4m_1417ca550 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T> class hkRefPtr;

template <> class hkRefPtr<hkStreamReader>
{
public:
    void setAndDontIncrementRefCount(hkStreamReader* e);

    hkStreamReader* m_pntr;
};

// src: PC_PDB_2019 0x1417ca550
void hkRefPtr<hkStreamReader>::setAndDontIncrementRefCount(hkStreamReader* e)
{
    hkStreamReader* old = m_pntr;
    if (old && old != e && old->m_memSize != 0)
        old->removeReference();
    m_pntr = e;
}
}   // namespace f4m_1417ca550

// @f4 0x1417ca660
namespace f4m_1417ca660 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142dc7d48[];
void* FUN_1417cbf90(void*, void*);
void FUN_1419372e0(void*, void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_1417ca660(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc7d48;
    FUN_1419372e0(&apArg1->m20, apArg2);
    apArg1->m18 = apArg2;
    Object2* result2 = TlsGetValue(DAT_145b02960);
    void* result3 = result2->m58->vf1(0xb8);
    if (result3 != 0)
    {
        void* result4 = FUN_1417cbf90(result3, apArg1->m18);
        apArg1->m10 = result4;
        return apArg1;
    }
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1417ca660

// @f4 0x1417ca6f0
namespace f4m_1417ca6f0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint8_t DAT_142dc7d48[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1417cc040(uint64_t);
extern void FUN_141937430(uint64_t);

void FUN_1417ca6f0(uint64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dc7d48);
  if (value1 != 0) {
    FUN_1417cc040((uint64_t)(value1));
    value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0xb8));
  }
  FUN_141937430((uint64_t)(argument1 + 4));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  return;
}
}   // namespace f4m_1417ca6f0

// @f4 0x1417ca760
namespace f4m_1417ca760 {
int64_t * FUN_1417ca760(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x48);
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417ca760

// @f4 0x1417caa00
namespace f4m_1417caa00 {
extern DWORD DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xffff0000), m_count(0) {}
    virtual ~hkDataRefCounted();

    void addExternalReference() const { ++m_count; }

    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    static void operator delete(void* p);

    uint32_t m_memSizeAndRefCount;
    mutable int m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
};

class hkDataClassDict : public hkDataClassImpl
{
};

// A counted reference: adds one when set.
template <class T>
class hkDataRefPtr
{
public:
    hkDataRefPtr(T* p)
    {
        if (p)
            p->addExternalReference();
        m_pntr = p;
    }

    T* m_pntr;
};

class hkDataClass
{
public:
    hkDataClassImpl* getImpl() const { return m_impl; }

    hkDataClassImpl* m_impl;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void v08();
    virtual hkDataClassImpl* getClass() const = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;

    hkDataObjectDict(hkDataClassDict* klass, bool createdDuringPatching)
        : m_class(klass), m_memberData(0), m_size(0), m_capacityAndFlags(0x80000000), m_createdDuringPatching(createdDuringPatching)
    {
    }

    virtual hkDataClassImpl* getClass() const;

    hkDataRefPtr<hkDataClassDict> m_class;
    MemberData* m_memberData;
    int m_size;
    int m_capacityAndFlags;
    int m_createdDuringPatching;
};

template <class K, class V, class Map>
class hkSerializeMultiMap
{
public:
    unsigned int insert(K k, const V& v);
};

template <class K, class V, class Allocator>
class hkPointerMap;
struct hkContainerHeapAllocator;

class hkTypeManager
{
public:
    uint64_t m_data[32];
};

class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const = 0;

    uint64_t unk08;
};

class hkDataWorldDict : public hkDataWorld
{
public:
    // Keeps every object made in the world, by class, and the first one made.
    class ObjectTracker
    {
    public:
        void trackObject(hkDataObjectImpl* obj)
        {
            m_objectsFromClass.insert(static_cast<hkDataClassDict*>(obj->getClass()), static_cast<hkDataObjectDict*>(obj));
            if (!m_topLevelObject)
                m_topLevelObject = obj;
        }

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        hkDataObjectImpl* m_topLevelObject;
        hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
    };

    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;
};

// src: PC_PDB_2019 0x1417caa00
hkDataObjectImpl* hkDataWorldDict::newObject(const hkDataClass& klass, bool createdDuringPatching) const
{
    hkDataObjectDict* obj = new hkDataObjectDict(static_cast<hkDataClassDict*>(klass.getImpl()), createdDuringPatching);
    obj->addExternalReference();
    m_tracker->trackObject(obj);
    return obj;
}
}   // namespace f4m_1417caa00

// @f4 0x1417caad0
namespace f4m_1417caad0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_1417caad0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1417caad0

// @f4 0x1417caae0
namespace f4m_1417caae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1417d38f0(void*);

void FUN_1417caae0(Object* apArg1)
{
    FUN_1417d38f0(apArg1->m10);
}
}   // namespace f4m_1417caae0

// @f4 0x1417caaf0
namespace f4m_1417caaf0 {
// src: PC_PDB_2019 0x1417caaf0

class hkDataClassImpl;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 defaultValue) const;

private:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

class ObjectTracker
{
public:
    void* m_unknown;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classMap;
};

class hkDataWorld
{
public:
    virtual ~hkDataWorld();

private:
    unsigned __int64 m_reserved;
};

class hkDataWorldDict : public hkDataWorld
{
public:
    virtual hkDataClassImpl* findClass(const char* name) const;

private:
    ObjectTracker* m_tracker;
};

hkDataClassImpl* hkDataWorldDict::findClass(const char* name) const
{
    ObjectTracker* tracker = m_tracker;
    return name ? (hkDataClassImpl*)tracker->m_classMap.getWithDefault((unsigned __int64)name, 0) : 0;
}
}   // namespace f4m_1417caaf0

// @f4 0x1417cab10
namespace f4m_1417cab10 {
extern "C" const char DAT_142dc7eb0[];
extern "C" const char* DAT_143830470;

class hkClass {};

struct hkTypeManager
{
    void* m_vtable;
    unsigned int m_memSizeAndExternalCount;
    int m_count;
    void* m_homogenousClass;
    struct Type {};
    Type* m_builtInTypes[10];
};

struct hkDataRefCounted
{
    void** m_vtable;
    unsigned int m_memSizeAndExternalCount;
    int m_count;
};

struct hkDataClassImpl : hkDataRefCounted {};
struct hkDataWorld
{
    void* m_vtable;
    unsigned int m_memSizeAndExternalCount;
    int m_count;
};
struct hkDataWorldDict;

struct hkCachedHashMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_operations;
};
struct hkStringMap
{
    hkCachedHashMap m_map;
};
struct hkInternedString
{
    const char* m_cachedString;
};
struct hkDataClassDict : hkDataClassImpl
{
    struct MemberInfo
    {
        hkInternedString m_name;
        union { void* m_default; __int64 m_defaultInt; };
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };
    struct Array
    {
        MemberInfo* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
    hkDataWorldDict* m_world;
    hkInternedString m_name;
    int m_version;
    struct Ref { hkDataClassImpl* m_pntr; } m_parent;
    struct PointerArray { void** m_data; int m_size; int m_capacityAndFlags; } m_enums;
    Array m_memberInfo;
    Array m_hiddenMemberInfo;
};

struct hkDataWorldDict : hkDataWorld
{
    struct ObjectTracker
    {
        void* m_allocator;
        hkStringMap m_classes;
        struct MultiMap
        {
            struct Array { void* m_data; int m_size; int m_capacityAndFlags; } m_values;
            struct Map { void* m_data; int m_size; int m_capacityAndFlags; } m_index;
            int m_freeChainStart;
        } m_derivedFromParent;
        void* m_topLevelObject;
        MultiMap m_objectsFromClass;
        hkStringMap m_interns;
        hkStringMap m_internedClassNames;
        struct Map { void* m_data; int m_size; int m_capacityAndFlags; } m_arraysFromClass;
    };
    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;

    hkDataClassImpl* wrapClass(const hkClass& klass);
};

struct hkClassMemberAccessor
{
    void* m_address;
    const hkClassMember* m_member;
};

extern "C"
{
int FUN_1414fffe0(const hkClass*);
const char* FUN_1414ff3b0(const hkClass*);
const hkClass* FUN_1414ff420(const hkClass*);
const hkClassMember* FUN_1414ff950(const hkClass*, int);
int FUN_1414ffa70(const hkClass*);
const void* FUN_141500280(const hkClass*, const char*);
const hkClass* FUN_1417c4cc0(const hkClassMember*);
int FUN_1417c4ce0(const hkClassMember*);
const void* FUN_1417c4d40(const hkClassMember*, const char*);
void* FUN_1417c8e30(void*, const char*, int);
void FUN_1417c8ee0(void*, const char*, unsigned __int64);
hkDataClassDict* FUN_1417cda10(hkDataClassDict*, hkDataWorldDict*, const char*, int);
void FUN_1417d8360(void*, hkDataClassDict*);
hkTypeManager::Type* FUN_1417dbd20(hkTypeManager*, int, int, const char*, int);
void FUN_141938940(hkClassMemberAccessor*, const void*, const char*);
const char** FUN_141938a00(hkClassMemberAccessor*, int);
void FUN_1414d7200(hkMemoryAllocator*, void*, int);
__int64 FUN_141654fb0(const char*);
}

// src: PC_PDB_2019 0x1417cab10
hkDataClassImpl* hkDataWorldDict::wrapClass(const hkClass& klass)
{
    hkClass* classInfo = const_cast<hkClass*>(&klass);
    hkDataClassDict* allocation = static_cast<hkDataClassDict*>(hkMemoryRouter::getInstance().heap().blockAlloc(96));
    hkDataClassDict* result;
    if (allocation != 0)
        result = FUN_1417cda10(allocation, this, FUN_1414ff3b0(classInfo), FUN_1414fffe0(classInfo));
    else
        result = 0;
    if (FUN_1414ff420(classInfo) != 0)
    {
        const hkClass* parentClass = FUN_1414ff420(classInfo);
        const char* parentName = FUN_1414ff3b0(parentClass);
        hkDataWorldDict::ObjectTracker* tracker = m_tracker;
        hkDataClassDict* found = parentName != 0 ? static_cast<hkDataClassDict*>(FUN_1417c8e30(&tracker->m_classes.m_map, parentName, 0)) : 0;
        hkDataClassDict* parent = found ? found : static_cast<hkDataClassDict*>(wrapClass(*FUN_1414ff420(classInfo)));
        if (parent != 0)
            ++parent->m_count;
        hkDataClassImpl* oldParent = result->m_parent.m_pntr;
        if (oldParent != 0 && --oldParent->m_count == 0)
            reinterpret_cast<void (__fastcall *)(hkDataClassImpl*, int)>(oldParent->m_vtable[0])(oldParent, 1);
        result->m_parent.m_pntr = parent;
    }
    ++result->m_count;
    FUN_1417d8360(m_tracker, result);
    int memberIndex = 0;
    if (FUN_1414ffa70(classInfo) > 0)
    {
        hkDataClassDict::Array* members = &result->m_memberInfo;
        hkClassMemberAccessor attrTypeName;
        hkClassMemberAccessor classAttrTypeName;
        for (;;)
        {
            const hkClassMember* member = FUN_1414ff950(classInfo, memberIndex);
            unsigned short memberFlags = member->getFlags().get();
            hkTypeManager::Type* type = m_typeManager.m_builtInTypes[1];
            if (((unsigned char)((unsigned int)memberFlags >> 10) & 1) == 0)
            {
                const hkClass* memberClass = FUN_1417c4cc0(member);
                const char* typeName = 0;
                if (memberClass != 0)
                {
                    typeName = FUN_1414ff3b0(memberClass);
                    const void* attribute = FUN_1417c4d40(member, DAT_143830470);
                    if (attribute != 0)
                    {
                        FUN_141938940(&attrTypeName, attribute, DAT_142dc7eb0);
                        typeName = *FUN_141938a00(&attrTypeName, 0);
                    }
                    else
                    {
                        attribute = FUN_141500280(memberClass, DAT_143830470);
                        if (attribute != 0)
                        {
                            FUN_141938940(&classAttrTypeName, attribute, DAT_142dc7eb0);
                            typeName = *FUN_141938a00(&classAttrTypeName, 0);
                        }
                    }
                }
                type = FUN_1417dbd20(&m_typeManager, member->getType(), member->getSubType(), typeName, FUN_1417c4ce0(member));
            }
            const char* name = member->getName();
            hkCachedHashMap* tracker = reinterpret_cast<hkCachedHashMap*>(m_tracker);
            const char* cachedName;
            if (name != 0)
            {
                cachedName = static_cast<const char*>(FUN_1417c8e30(&tracker[5], name, 0));
                if (cachedName == 0)
                {
                    cachedName = reinterpret_cast<const char*>(FUN_141654fb0(name));
                    FUN_1417c8ee0(&tracker[5], cachedName, reinterpret_cast<unsigned __int64>(cachedName));
                }
            }
            else
                cachedName = 0;
            if (members->m_size == (members->m_capacityAndFlags & 0x3FFFFFFF))
                FUN_1414d7200(result->m_world->m_allocator, &members->m_data, 32);
            const char** cachedString = &members->m_data[members->m_size].m_name.m_cachedString;
            if (cachedString != 0)
            {
                cachedString[0] = cachedName;
                cachedString[1] = 0;
                cachedString[2] = reinterpret_cast<const char*>(type);
                cachedString[3] = 0;
            }
            ++members->m_size;
            ++memberIndex;
            if (memberIndex >= FUN_1414ffa70(&klass))
                return result;
        }
    }
    return result;
}
}   // namespace f4m_1417cab10
