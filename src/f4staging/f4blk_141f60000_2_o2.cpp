// src/f4staging/f4blk_141f60000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141f62030
namespace f4m_141f62030 {
extern unsigned char DAT_14656dd00[];

void* FUN_141f62030()
{
    return DAT_14656dd00;
}
}   // namespace f4m_141f62030

// @f4 0x141f62040
namespace f4m_141f62040 {
struct Record_141f62040
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    int value;
};
int FUN_141f62040(const Record_141f62040* record)
{
    return record->value;
}
}   // namespace f4m_141f62040

// @f4 0x141f62050
namespace f4m_141f62050 {
struct Obj_141f62050
{
    char pad[8];
    int f;
    int FUN_141f62050();
};

int Obj_141f62050::FUN_141f62050()
{
    return f;
}
}   // namespace f4m_141f62050

// @f4 0x141f62060
namespace f4m_141f62060 {
struct Obj_141f62060
{
    char pad[8];
    int f;
    int FUN_141f62060();
};

int Obj_141f62060::FUN_141f62060()
{
    return f;
}
}   // namespace f4m_141f62060

// @f4 0x141f62070
namespace f4m_141f62070 {
struct Obj_141f62070
{
    char pad[8];
    int f;
    int FUN_141f62070();
};

int Obj_141f62070::FUN_141f62070()
{
    return f;
}
}   // namespace f4m_141f62070

// @f4 0x141f62080
namespace f4m_141f62080 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141ac7ae0(void*, void*);

void FUN_141f62080(Object* apArg1, void* apArg2)
{
    FUN_141ac7ae0(apArg2, &apArg1->m10);
}
}   // namespace f4m_141f62080

// @f4 0x141f62090
namespace f4m_141f62090 {
struct Object;

struct Object
{
    uint8_t pad0[0x15d];
    unsigned char m15d; // +0x15d
};


bool FUN_141f62090(Object* apArg1)
{
    return (apArg1->m15d != 0);
}
}   // namespace f4m_141f62090

// @f4 0x141f620a0
namespace f4m_141f620a0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// src: RTTI (class key)
class hkMultipleVertexBuffer {
public:
    // class key unknown (no RTTI)
    struct LockedElement {
        uint8_t data[0x7];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator DAT_14382a4d0;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<hkMultipleVertexBuffer::LockedElement, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::FUN_1414d7140(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(hkMultipleVertexBuffer::LockedElement));
    }
    m_size = n;
}
}   // namespace f4m_141f620a0

// @f4 0x141f62160
namespace f4m_141f62160 {
struct Target_141f62160 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

extern "C" void FUN_141f62160(Target_141f62160* self, void** obj)
{
    void** vtable = reinterpret_cast<void**>(*obj);
    typedef void (*Func0)(void*, void*);
    reinterpret_cast<Func0>(vtable[0])(obj, self);

    void* sub = self->unk38;
    if (sub != nullptr) {
        void** subVtable = reinterpret_cast<void**>(*reinterpret_cast<void**>(sub));
        typedef void (*Func20)(void*, void*);
        reinterpret_cast<Func20>(subVtable[4])(sub, obj);
    }
}
}   // namespace f4m_141f62160

// @f4 0x141f621a0
namespace f4m_141f621a0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
};
extern void* DAT_142ea4108[];

Object* FUN_141f621a0(Object* apThis)
{
	apThis->u24 = 0x80000000;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->pVtable = DAT_142ea4108;
	return apThis;
}
}   // namespace f4m_141f621a0

// @f4 0x141f623b0
namespace f4m_141f623b0 {
// Compiler intrinsic used for the atomic reference-count update.
extern "C" long _InterlockedCompareExchange(volatile long*, long, long);

// The 32-bit reference word: the low half is the count, the high half is the
// lock word that has to be set for the release to be recorded.
union RefWord {
    volatile long packed;   // 0x00
    uint16_t halves[2];     // 0x00: count, 0x02: lock
};

// The reference-counted object the slot points at.  src: reasoned name
// (vtable at +0, reference word at +8)
struct RefObject {
    virtual void v0();        // 0x00
    virtual void v1();        // 0x08
    virtual void v2();        // 0x10
    virtual void Destroy();   // 0x18
    RefWord refs;             // 0x08
};

// The owning object: the released slot lives at +0x38.  src: reasoned name
struct SlotOwner {
    uint8_t pad000[0x38];  // 0x00
    RefObject* slot;       // 0x38
};

// The base destructor the function chains to.  src: traced callee
extern "C" void FUN_1418baaa0(SlotOwner* self);

// Drops the reference held in the slot, clears the slot and continues with the
// base destructor.  src: reasoned name (destructor body)
void FUN_141f623b0(SlotOwner* self)
{
    RefObject* object = self->slot;
    if (object != 0 && object->refs.halves[1] != 0) {
        uint32_t oldCount;
        uint32_t newCount;
        do {
            oldCount = static_cast<uint32_t>(object->refs.packed);
            newCount = (oldCount & 0xffff0000u) | ((oldCount - 1) & 0xffffu);
        } while (static_cast<uint32_t>(_InterlockedCompareExchange(
                     &object->refs.packed, static_cast<long>(newCount),
                     static_cast<long>(oldCount))) != oldCount);

        if ((newCount & 0xffff) == 0)
            object->Destroy();
    }

    self->slot = 0;
    FUN_1418baaa0(self);
}
}   // namespace f4m_141f623b0

// @f4 0x141f62410
namespace f4m_141f62410 {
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
void FUN_141f62410(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f62410

// @f4 0x141f62460
namespace f4m_141f62460 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

struct SharedObject_141f62460 {
    void** methods;
    union {
        volatile long count;
        struct { uint16_t refs, allocationFlags; };
    };

    void Release() {
        if (!allocationFlags)
            return;
        long expected;
        long updated;
        do {
            expected = count;
            updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
        } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
        if ((updated & 0xffff) == 0) {
            typedef void (*Destroy)(SharedObject_141f62460*);
            reinterpret_cast<Destroy>(methods[3])(this);
        }
    }
};

class Base_FUN_1418baaa0
{
public:
    virtual ~Base_FUN_1418baaa0() throw();
    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class BSBoneSwitchGeneratorBoneData : public Base_FUN_1418baaa0
{
public:
    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        BSBoneSwitchGeneratorBoneData* object = static_cast<BSBoneSwitchGeneratorBoneData*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* FUN_141f62460(uint32_t flags);

    char pad10[0x38 - 0x10];
    SharedObject_141f62460* member;     // 0x38
};

void* BSBoneSwitchGeneratorBoneData::FUN_141f62460(uint32_t flags)
{
    if (member)
        member->Release();
    member = 0;
    this->Base_FUN_1418baaa0::~Base_FUN_1418baaa0();
    if (flags & 1)
        operator delete(this, 0x40);
    return this;
}
}   // namespace f4m_141f62460

// @f4 0x141f625e0
namespace f4m_141f625e0 {
struct DispatchObject141f625e0 { const void* dispatch; };
extern const char DAT_142ea4148[];

DispatchObject141f625e0* FUN_141f625e0(DispatchObject141f625e0* self)
{
    self->dispatch = DAT_142ea4148;
    return self;
}
}   // namespace f4m_141f625e0

// @f4 0x141f62600
namespace f4m_141f62600 {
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
    virtual void vf3();
    virtual void vf4();
};


void FUN_141f62600(Object* apArg1)
{
    apArg1->m10->vf4();
}
}   // namespace f4m_141f62600

// @f4 0x141f62620
namespace f4m_141f62620 {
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
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void FUN_141f62620(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace f4m_141f62620

// @f4 0x141f62640
namespace f4m_141f62640 {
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
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void FUN_141f62640(Object* apArg1)
{
    apArg1->m10->vf6();
}
}   // namespace f4m_141f62640

// @f4 0x141f62660
namespace f4m_141f62660 {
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
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};


void FUN_141f62660(Object* apArg1)
{
    apArg1->m10->vf7();
}
}   // namespace f4m_141f62660

// @f4 0x141f62680
namespace f4m_141f62680 {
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
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
};


void FUN_141f62680(Object* apArg1)
{
    apArg1->m10->vf8();
}
}   // namespace f4m_141f62680

// @f4 0x141f626a0
namespace f4m_141f626a0 {
extern unsigned char DAT_14656de00[];

void* FUN_141f626a0()
{
    return DAT_14656de00;
}
}   // namespace f4m_141f626a0

// @f4 0x141f626b0
namespace f4m_141f626b0 {
// Havok string helpers.
namespace hkString {
    int strCmp(const char* a, const char* b);
}

// A string owned when the low bit of the pointer is set.
class hkStringPtr {
public:
    const char* cString() const { return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1); }

    const char* m_stringAndFlag;
};

template <class T, class Allocator>
class hkArray {
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};
struct hkMatrix4f { float m[16]; };

// The base shape class.  src: PC_PDB_2019
class hkMeshShape {
public:
    void* m_vtable;
    uint32_t m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;
};

// A mesh shape with a skeleton binding.  src: PC_PDB_2019
class hkSkinBinding : public hkMeshShape {
public:
    int findBone(const char* name) const;

    hkRefPtr<hkMeshShape> m_skin;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_worldFromBoneTransforms;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_boneNames;
};

// src: PC_PDB_2019 0x141f626b0
int hkSkinBinding::findBone(const char* name) const
{
    for (int i = m_boneNames.getSize() - 1; i >= 0; i--) {
        const char* boneName = m_boneNames[i].cString();
        if (boneName && name && hkString::strCmp(boneName, name) == 0)
            return i;
    }
    return -1;
}
}   // namespace f4m_141f626b0

// @f4 0x141f62780
namespace f4m_141f62780 {
class Allocator_141f66250;

class Allocator_141f62780 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct SmallElement_141f62780 {
    uint64_t unk00;              
};

struct BigElement_141f62780 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
};

struct SmallArray_141f62780 {
    SmallElement_141f62780* data;    
    uint32_t size;                   
    uint32_t capacity;               
};

struct BigArray_141f62780 {
    BigElement_141f62780* data;      
    uint32_t size;                   
    uint32_t capacity;               
};

struct RefObject_141f62780 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();

    union {
        uint32_t refCount;           
        struct {
            uint16_t count;          
            uint16_t flags;          
        };
    };
};

struct Object_141f62780 {
    void* vtable;                    
    uint64_t unk08;                  
    RefObject_141f62780* refObject;  
    BigArray_141f62780 bigArray;     
    SmallArray_141f62780 smallArray; 
};

extern Allocator_141f66250 DAT_14382a4d0;
extern "C" uint8_t DAT_142c4a7c0[];

void FUN_1414b01c0(SmallElement_141f62780* element);

static inline Allocator_141f62780* GlobalAllocator_141f62780()
{
    return reinterpret_cast<Allocator_141f62780*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

void FUN_141f62780(Object_141f62780* object)
{
    SmallElement_141f62780* elements = object->smallArray.data;
    for (int index = (int)object->smallArray.size - 1; index >= 0; --index) {
        FUN_1414b01c0(&elements[index]);
    }

    uint32_t smallCapacity = object->smallArray.capacity;
    object->smallArray.size = 0;
    if ((int)smallCapacity >= 0)
        GlobalAllocator_141f62780()->unk20(object->smallArray.data, (smallCapacity & 0x3fffffff) * 8);
    object->smallArray.data = 0;
    (&object->smallArray.capacity)[0] = 0x80000000;

    uint32_t bigCapacity = object->bigArray.capacity;
    object->bigArray.size = 0;
    if ((int)bigCapacity >= 0)
        GlobalAllocator_141f62780()->unk20(object->bigArray.data, (bigCapacity & 0x3fffffff) * 64);
    object->bigArray.data = 0;
    (&object->bigArray.capacity)[0] = 0x80000000;

    RefObject_141f62780* refObject = object->refObject;
    if (refObject != 0 && refObject->flags != 0) {
        uint32_t current;
        uint32_t updated;
        do {
            current = refObject->refCount;
            updated = (current & 0xffff0000u) | ((current - 1) & 0xffffu);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&refObject->refCount), (long)updated, (long)current) != (long)current);
        if ((uint16_t)updated == 0)
            refObject->unk18();
    }
    object->refObject = 0;

    (&object->vtable)[0] = DAT_142c4a7c0;
}
}   // namespace f4m_141f62780

// @f4 0x141f62880
namespace f4m_141f62880 {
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

void FUN_141f62880(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f62880

// @f4 0x141f628e0
namespace f4m_141f628e0 {
extern uint32_t DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_pad08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
};

class hkSkinBinding : public hkReferencedObject {
public:
    uint64_t pad10[5];

    virtual ~hkSkinBinding();

    static void operator delete(void* p) {
        hkSkinBinding* obj = static_cast<hkSkinBinding*>(p);
        uint16_t memSize = obj->m_memSizeAndFlags;
        int size = sizeof(hkSkinBinding);
        if (memSize != 0xffff) {
            size = memSize;
        }
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(obj, size);
    }
};

// src: PC_PDB_2019 0x141f628e0
void* FUN_141f628e0(hkSkinBinding* self, unsigned int flags) {
    self->hkSkinBinding::~hkSkinBinding();
    if (flags & 1) {
        hkSkinBinding::operator delete(self);
    }
    return self;
}
}   // namespace f4m_141f628e0

// @f4 0x141f62940
namespace f4m_141f62940 {
struct Matrix {
    __m128 rows[4];

    void CopyFrom(const Matrix& other) {
        rows[0] = other.rows[0];
        rows[1] = other.rows[1];
        rows[2] = other.rows[2];
        rows[3] = other.rows[3];
    }
};

struct ArrayAllocator;
struct MatrixArray;

struct ReserveResult {
    int32_t status;
};

extern void FUN_1414d7140(ReserveResult* result, ArrayAllocator* allocator,
                         MatrixArray* array, int32_t capacity, uint32_t elementSize);

struct MatrixArray {
    Matrix* values;
    int32_t size;
    int32_t capacityAndFlags;

    void Reserve(ArrayAllocator* allocator, int32_t requestedCapacity) {
        const int32_t capacity = capacityAndFlags & 0x3fffffff;
        if (capacity < requestedCapacity) {
            ReserveResult result;
            const int32_t doubled = capacity * 2;
            FUN_1414d7140(&result, allocator, this,
                         requestedCapacity < doubled ? doubled : requestedCapacity, sizeof(Matrix));
        }
    }

    void FUN_141f62940(ArrayAllocator* allocator, const Matrix* source, int32_t count);
};

void MatrixArray::FUN_141f62940(ArrayAllocator* allocator, const Matrix* source, int32_t count) {
    const int32_t newSize = size + count;
    if (newSize > (capacityAndFlags & 0x3fffffff))
        Reserve(allocator, newSize);

    Matrix* destination = values + size;
    for (int32_t index = 0; index < count; ++index)
        destination[index].CopyFrom(source[index]);

    size = newSize;
}
}   // namespace f4m_141f62940

// @f4 0x141f62a40
namespace f4m_141f62a40 {
struct Object;

struct Object
{
    void* __restrict m0;
    char pad8[40];
    __int64 m30;
    int8_t pad38[0x18];
    unsigned char m50;
    bool pad51[0x7u];
    int16_t m58;
    uint8_t pad5a[0x6];
    __m128 m60;
    __m128 m70;
    __m128 m80;
    void* m90;
};

extern __m128 DAT_142c66aa0;
extern __m128 DAT_142de1f50;
extern unsigned char DAT_142ea4198[];
void FUN_1418bb520(void*, int) throw();
void* FUN_141f62a40(Object* __restrict apArg1)
{
    FUN_1418bb520(apArg1, 0x68);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = DAT_142ea4198;
    apArg1->m58 = 0xffffu;
    (&apArg1->m60)[0] = _mm_setzero_ps();
    (&apArg1->m70)[0] = DAT_142de1f50;
    (&apArg1->m80)[0] = DAT_142c66aa0;
    apArg1->m30 |= 1;
    apArg1->m90 = 0;
    return apArg1;
}
}   // namespace f4m_141f62a40

// @f4 0x141f62ab0
namespace f4m_141f62ab0 {
// src: RTTI (??_7BSComputeAddBoneAnimModifier@@6B@ at DAT_142ea4198, the vtable installed here).
extern const void* const DAT_142ea4198;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void FUN_1418bb890(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSComputeAddBoneAnimModifier: the modifier with nothing of its own touched here.
struct ComputeAddBoneAnimModifier_141f62ab0 : HavokModifierBase
{
	ComputeAddBoneAnimModifier_141f62ab0* FUN_141f62ab0(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
ComputeAddBoneAnimModifier_141f62ab0* ComputeAddBoneAnimModifier_141f62ab0::FUN_141f62ab0(HavokFinishLoadingFlag a_flag)
{
	FUN_1418bb890(this, a_flag);
	m_flags |= 1;
	m_vtable = &DAT_142ea4198;
	if (a_flag.m_finishing)
		m_type = 0x68;
	return this;
}
}   // namespace f4m_141f62ab0

// @f4 0x141f62af0
namespace f4m_141f62af0 {
class BSComputeAddBoneAnimModifier;

void FUN_1414b0260(void* report, const char* message);

// src: RTTI (slot 13 of BSComputeAddBoneAnimModifier's vtable); the function's name is not known. Validates the
// modifier: without a bone index (+0x58 is -1) it reports the problem and answers false.
bool FUN_141f62af0(BSComputeAddBoneAnimModifier* object, void* unused, void* report)
{
    if (*reinterpret_cast<int16_t*>(reinterpret_cast<char*>(object) + 0x58) == -1) {
        FUN_1414b0260(report, "The BSComputeAddBoneAnimModifier requires that targeted bone has a valid index.");
        return false;
    }
    return true;
}
}   // namespace f4m_141f62af0

// @f4 0x141f62b20
namespace f4m_141f62b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f631c0(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f62b20(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0xa0);
    return mem ? FUN_141f631c0(mem, arg) : 0;
}
}   // namespace f4m_141f62b20
