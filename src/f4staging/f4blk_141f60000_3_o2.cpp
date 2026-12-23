// src/f4staging/f4blk_141f60000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141f631c0
namespace f4m_141f631c0 {
// Copy constructor of the behaviour-graph modifier that stores a bone index and
// copies the local-space pose outputs.  // src: PDB 1.10.155

// Havok behaviour-graph node hierarchy.  // src: PDB 1.10.155
struct __declspec(align(16)) hkVector4f
{
    __m128 m_quad;

    hkVector4f &operator=(const hkVector4f &v)
    {
        m_quad = v.m_quad;
        return *this;
    }
};

struct __declspec(align(8)) hkbBindable
{
    void *__vftable;
    unsigned int m_memSizeAndRefCount;
    int m_pad0c;
    void *m_variableBindingSet;
    void *m_cachedBindablesData;
    int m_cachedBindablesSize;
    int m_cachedBindablesCapacityAndFlags;
    char m_areBindablesCached;
    char m_hasEnableChanged;
    char m_pad2a[6];
};

struct __declspec(align(8)) hkbNode : hkbBindable
{
    unsigned __int64 m_userData;
    const char *m_name;
    unsigned __int16 m_id;
    char m_cloneState;
    unsigned char m_type;
    char m_pad44[4];
    void *m_nodeInfo;
};

struct __declspec(align(8)) hkbModifier : hkbNode
{
    char m_enable;
    char m_padModifier[3];
    int m_pad54;
};

struct __declspec(align(16)) BSComputeAddBoneAnimModifier : hkbModifier
{
    __int16 m_boneIndex;
    char m_pad5a[6];
    hkVector4f m_translationLSOut;
    hkVector4f m_rotationLSOut;
    hkVector4f m_scaleLSOut;
    char *m_pSkeletonMemory;

    BSComputeAddBoneAnimModifier(const BSComputeAddBoneAnimModifier &mod);
};

extern "C" const unsigned char DAT_142def588[];
extern "C" const unsigned char DAT_142ea4198[];
extern void FUN_1418bb5a0(void *self, const void *mod);

BSComputeAddBoneAnimModifier::BSComputeAddBoneAnimModifier(const BSComputeAddBoneAnimModifier &mod)
{
    FUN_1418bb5a0(this, &mod);
    this->__vftable = (void *)DAT_142def588;
    this->m_enable = mod.m_enable;
    this->__vftable = (void *)DAT_142ea4198;
    this->m_boneIndex = mod.m_boneIndex;
    this->m_translationLSOut = mod.m_translationLSOut;
    this->m_rotationLSOut = mod.m_rotationLSOut;
    this->m_scaleLSOut = mod.m_scaleLSOut;
    this->m_userData |= 1;
    this->m_pSkeletonMemory = nullptr;
}
}   // namespace f4m_141f631c0

// @f4 0x141f63250
namespace f4m_141f63250 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f63250(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f63250

// @f4 0x141f63280
namespace f4m_141f63280 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f63280(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f63280

// @f4 0x141f632d0
namespace f4m_141f632d0 {
void FUN_14171ccb0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSComputeAddBoneAnimModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSComputeAddBoneAnimModifier(void* object, uint32_t flags) {
    FUN_14171ccb0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f632d0

// @f4 0x141f63330
namespace f4m_141f63330 {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

extern void* DAT_142ea42e8[];extern char DAT_14382a4d0[];
struct Vector{__m128 value;};
struct Bones{short* data;int size,capacity;void Init(){data=0;size=0;capacity=0x80000000;}void FUN_1416fc1e0(void*,const short*,int);};struct Vectors{Vector* data;int size,capacity;void Init(){data=0;size=0;capacity=0x80000000;}};struct Name{const char* text;void FUN_1414b0120(const char*);};void FUN_1414d7140(int*,void*,void*,int,int);
struct Object{void** vtable;unsigned refs,unk0c;Ref* skin;Bones bones;Vectors transforms;Name name;Object* FUN_141f63330(Ref*,const short*,const Vector*,int);};
// src: PC_PDB_2019 0x141f63330
Object* Object::FUN_141f63330(Ref* full,const short* boneIds,const Vector* values,int count){refs=0xffff0001;vtable=DAT_142ea42e8;if(full)full->Add();skin=full;bones.Init();transforms.Init();name.FUN_1414b0120(0);bones.FUN_1416fc1e0(DAT_14382a4d0,boneIds,count);int added=count*2;int old=transforms.size;int next=old+added;int cap=transforms.capacity&0x3fffffff;if(cap<next){int twice=cap*2;int requested=next<twice?twice:next;int status;FUN_1414d7140(&status,DAT_14382a4d0,&transforms,requested,16);}transforms.size+=added;Vector* dst=transforms.data+old;if(added>0){size_t remaining=(unsigned)added;do{Vector* item=dst++;item->value=values++->value;}while(--remaining);}return this;}
}   // namespace f4m_141f63330

// @f4 0x141f63480
namespace f4m_141f63480 {
struct Tag {};
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
    void* m28; // +0x28
    int m30; // +0x30
    unsigned int m34; // +0x34
    unsigned char m38; // +0x38
};


extern unsigned char DAT_142ea42e8[];
void FUN_1414b0120(void*, int, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* FUN_141f63480(Object* apArg1, void* apArg2, Tag)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142ea42e8;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    (&apArg1->m10)[0] = apArg2;
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m34 = 0x80000000;
    FUN_1414b0120(&apArg1->m38, 0, apArg2);
    return apArg1;
}
}   // namespace f4m_141f63480

// @f4 0x141f63510
namespace f4m_141f63510 {
struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x30];
	Member38 k38;
};
extern void* DAT_142ea42e8[];
void FUN_1414b01b0(void* apThis);

Object* FUN_141f63510(Object* apThis)
{
	apThis->pVtable = DAT_142ea42e8;
	FUN_1414b01b0(&apThis->k38);
	return apThis;
}
}   // namespace f4m_141f63510

// @f4 0x141f638e0
namespace f4m_141f638e0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141f638e0();
};

int BGSActionData::FUN_141f638e0() {
    return 0;
}
}   // namespace f4m_141f638e0

// @f4 0x141f638f0
namespace f4m_141f638f0 {
// Empty stub: returns immediately without touching any state.
void FUN_141f638f0() {
}
}   // namespace f4m_141f638f0

// @f4 0x141f63900
namespace f4m_141f63900 {
// Empty stub: returns immediately without touching any state.
void FUN_141f63900() {
}
}   // namespace f4m_141f63900

// @f4 0x141f63910
namespace f4m_141f63910 {
// A Havok string: a pointer to the text, with the low bit telling owned text from static text.
class hkStringPtr
{
public:
    const char* GetText() const { return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1); }

private:
    uintptr_t m_stringAndFlag;      // 0x00
};

// A shape that refers to a skinned mesh instead of owning one.
class hkSkinnedRefMeshShape
{
public:
    uintptr_t FUN_141f63910() const;

private:
    uint8_t     Storage[0x38];      // the shape state; not touched by this getter
    hkStringPtr Name;               // 0x38
};

// src: RTTI (hkSkinnedRefMeshShape, virtual function slot 7)
uintptr_t hkSkinnedRefMeshShape::FUN_141f63910() const
{
    return (uintptr_t)Name.GetText();
}
}   // namespace f4m_141f63910

// @f4 0x141f63920
namespace f4m_141f63920 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

void FUN_1414b01e0(void*);

void FUN_141f63920(Object* apArg1)
{
    FUN_1414b01e0(&apArg1->m38);
}
}   // namespace f4m_141f63920

// @f4 0x141f63930
namespace f4m_141f63930 {
extern unsigned char DAT_14656df00[];

void* FUN_141f63930()
{
    return DAT_14656df00;
}
}   // namespace f4m_141f63930

// @f4 0x141f63940
namespace f4m_141f63940 {
struct Target
{
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

struct RefPtr
{
    Target* m_ptr;
};

// src: PC_PDB_2019 0x141f63940
RefPtr* FUN_141f63940(RefPtr* self, Target* value)
{
    RefPtr* result = self;
    if (value && value->m_state != 0)
    {
        long* counter = (long*)&value->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
        result->m_ptr = value;
        return result;
    }
    self->m_ptr = value;
    return result;
}
}   // namespace f4m_141f63940

// @f4 0x141f63990
namespace f4m_141f63990 {
struct Obj_141f63990
{
    void* FUN_141f63990();
};

void* Obj_141f63990::FUN_141f63990()
{
    return this;
}
}   // namespace f4m_141f63990

// @f4 0x141f639a0
namespace f4m_141f639a0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141f639a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f639a0();
};

hkRefPtr_141f639a0::~hkRefPtr_141f639a0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141f639a0

// @f4 0x141f63a00
namespace f4m_141f63a00 {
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

void FUN_141f63a00(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f63a00

// @f4 0x141f63a30
namespace f4m_141f63a30 {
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

void FUN_141f63a30(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f63a30

// @f4 0x141f63a80
namespace f4m_141f63a80 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141f63a80 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f63a80
template <>
void hkRefPtr<Obj_141f63a80>::operator=(Obj_141f63a80* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f63a80

// @f4 0x141f63b20
namespace f4m_141f63b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f63540(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f63b20(hkObj* self, uint32_t flags) {
    FUN_141f63540(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f63b20

// @f4 0x141f63b90
namespace f4m_141f63b90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    char pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* __restrict m78; // +0x78
    uint8_t pad80[0x10];
    void* m90; // +0x90
    unsigned int m98; // +0x98
    uint8_t pad9c[0x4];
    void* ma0; // +0xa0
    unsigned int ma8; // +0xa8
    uint8_t padac[0x4];
    void* mb0; // +0xb0
    unsigned int mb8; // +0xb8
    uint8_t padbc[0x4];
    void* mc0; // +0xc0
    unsigned int mc8; // +0xc8
    uint8_t padcc[0x4];
    void* md0; // +0xd0
    int md8; // +0xd8
    int mdc; // +0xdc
    unsigned char me0; // +0xe0
    uint8_t pade1[0x7];
    void* me8; // +0xe8
    int mf0; // +0xf0
    unsigned int mf4; // +0xf4
    void* mf8; // +0xf8
    int m100; // +0x100
    unsigned int m104; // +0x104
    void* m108; // +0x108
    unsigned char m110; // +0x110
};

extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142ea4338[];
void FUN_141872490(void*);
void FUN_1418bb520(void*, int);

void* FUN_141f63b90(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x10);
    apArg1->m0 = DAT_142dc2218;
    FUN_141872490(&apArg1->m50);
    apArg1->m78 = 0;
    apArg1->m0 = DAT_142ea4338;
    apArg1->m90 = 0;
    (&apArg1->m98)[0] = 0xffffffff;
    apArg1->ma0 = 0;
    (&apArg1->ma8)[0] = 0xffffffff;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0xffffffff;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0xffffffff;
    apArg1->md0 = 0;
    apArg1->md8 = 0;
    apArg1->mdc = 0x3e4ccccd;
    apArg1->me0 = 0;
    apArg1->me8 = 0;
    apArg1->mf0 = 0;
    apArg1->mf4 = 0x80000000;
    apArg1->mf8 = 0;
    apArg1->m100 = 0;
    apArg1->m104 = 0x80000000;
    (&apArg1->m108)[0] = 0;
    apArg1->m110 = 0xff;
    return apArg1;
}
}   // namespace f4m_141f63b90

// @f4 0x141f63d10
namespace f4m_141f63d10 {
// src: PC_PDB_2019 0x141f63d10

class hkMemoryAllocator {};
extern "C" hkMemoryAllocator DAT_14382a4d0;

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void reserve(int n) {
        int cap = getCapacity();
        if (cap < n) {
            hkArrayUtil::_reserve(DAT_14382a4d0, this, n, sizeof(T));
        }
    }

    void setSize(int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = cap + cap;
            hkArrayUtil::_reserve(DAT_14382a4d0, this, n < cap2 ? cap2 : n, sizeof(T));
        }
        m_size = n;
    }
};

struct LessThan {
    void* m_ptr;
};

namespace hkAlgorithm {
template <typename T, typename Cmp>
void bubbleSort(T* pArr, int count, Cmp cmp);
}

class hkbNode {
public:
    uint8_t m_unk00[0x43];
    uint8_t m_b43;
    uint8_t m_unk44[0x56];
    int16_t m_flags;
    uint8_t m_unk9C[4];
    void* m_unkA0;
    int m_count;
};

class hkbContext;

class hkbBehaviorGraph {
public:
    hkbNode* getOrCreateNodeClone(const hkbContext& context, hkbNode* node, bool reset);
};

class hkbCharacter {
public:
    uint8_t m_unk00[0x80];
    hkbBehaviorGraph* m_rootBehavior;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

class BSCyclicBlendTransitionGenerator {
public:
    virtual void activate(const hkbContext& context);

    uint8_t m_unk08[0x88];
    hkbNode* m_gen;
    uint8_t m_unk98[0x60];
    hkArray<int16_t> m_indices;
    uint8_t m_unk108[8];
    uint8_t m_b110;
};

void BSCyclicBlendTransitionGenerator::activate(const hkbContext& context) {
    m_b110 = 0;
    hkbBehaviorGraph* rootBeh = context.m_behavior ? context.m_behavior : context.m_character->m_rootBehavior;
    if (m_gen && rootBeh && m_gen->m_b43 == 3) {
        hkbNode* clone = rootBeh->getOrCreateNodeClone(context, m_gen, false);
        clone->m_flags &= ~0x10;
    }
    hkbNode* gen = m_gen;
    int count = gen->m_count;
    if (m_indices.m_size != count) {
        m_indices.reserve(count);
        m_indices.setSize(count);
        for (int16_t i = 0; i < count; ++i) {
            m_indices.m_data[i] = i;
        }
    }
    LessThan cmp;
    cmp.m_ptr = gen->m_unkA0;
    hkAlgorithm::bubbleSort(m_indices.m_data, count, cmp);
}
}   // namespace f4m_141f63d10

// @f4 0x141f63e50
namespace f4m_141f63e50 {
// src: REASONED sets the field to the observed constant.
void SetByteAt110ToFF(uint8_t* fields) {
    fields[272] = 0xff;
}
}   // namespace f4m_141f63e50
