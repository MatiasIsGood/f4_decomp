// src/f4staging/f4blk_1419b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b32a0
namespace f4m_1419b32a0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkSimdFloat32
{
public:
    uint64_t unk00;
    uint64_t unk08;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1419b32a0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkSimdFloat32* hkArray<hkSimdFloat32, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_1419b32a0

// @f4 0x1419b3380
namespace f4m_1419b3380 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t FUN_1414b01b0(uint64_t);

extern unsigned char DAT_142de4428[];

void FUN_1419b3380(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142de4428);
        FUN_1414b01b0((arg1 + 16));
    }
}
}   // namespace f4m_1419b3380

// @f4 0x1419b33b0
namespace f4m_1419b33b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419b33b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b33b0

// @f4 0x1419b33c0
namespace f4m_1419b33c0 {
class hkFinishLoadedObjectFlag {
public:
    int value;
    hkFinishLoadedObjectFlag() : value(0) {}
};

class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbExpressionCondition {
public:
    hkbExpressionCondition()
        : m_expression(hkFinishLoadedObjectFlag())
    {
    }
    virtual ~hkbExpressionCondition() {}
    char pad[8];
    hkStringPtr m_expression;
};

void* FUN_1419b33c0()
{
    hkbExpressionCondition obj;
    return *(void**)&obj;
}
}   // namespace f4m_1419b33c0

// @f4 0x1419b3470
namespace f4m_1419b3470 {
// Same code as 0x141a97c80 (matched). Original name unknown.

extern void* DAT_142de4938;

void FUN_1414b01b0(void* ptr);

void FUN_1419b3470(void* self)
{
    if (self != 0)
    {
        *(void**)self = &DAT_142de4938;
        FUN_1414b01b0((char*)self + 0x20);
    }
}
}   // namespace f4m_1419b3470

// @f4 0x1419b34a0
namespace f4m_1419b34a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419b34a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b34a0

// @f4 0x1419b34b0
namespace f4m_1419b34b0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct Target
{
    void* m_vtable;
    __int64 m_pad0;
    __int64 m_pad1;
    __int64 m_pad2;
    unsigned __int64 m_base[1];
};

extern "C" char DAT_142de4938;
extern "C" void FUN_1414b01b0(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x1419b34b0
void* getVtablehkbAssetBundle()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    Target u;
    u.m_vtable = &DAT_142de4938;
    FUN_1414b01b0(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace f4m_1419b34b0

// @f4 0x1419b34e0
namespace f4m_1419b34e0 {
extern void FUN_1414b01b0(void* p, int finishing);

// src: PC_PDB_2019 0x1419b34e0
void finishLoadedObjecthkbAssetBundleStringData(void* p, int finishing) {
    if (p) {
        FUN_1414b01b0(p, finishing);
    }
}
}   // namespace f4m_1419b34e0

// @f4 0x1419b3500
namespace f4m_1419b3500 {
void FUN_1419b3680();

void FUN_1419b3500(void)
{
    FUN_1419b3680();
    return;
}
}   // namespace f4m_1419b3500

// @f4 0x1419b3510
namespace f4m_1419b3510 {
// src: PC_PDB_2019 0x1419b3510  hkEnum<hkbAssetBundle::BundleType,signed char>::hkEnum<hkbAssetBundle::BundleType,signed char>()
struct FUN_1419b3510
{
    FUN_1419b3510();
};

FUN_1419b3510::FUN_1419b3510()
{
}
}   // namespace f4m_1419b3510

// @f4 0x1419b3520
namespace f4m_1419b3520 {
// src: PC_PDB_2019 0x1419b3520  hkArrayBase<hkRefVariant>::hkArrayBase<hkRefVariant>(hkFinishLoadedObjectFlag f)
struct FUN_1419b3520
{
    FUN_1419b3520();
};

FUN_1419b3520::FUN_1419b3520()
{
}
}   // namespace f4m_1419b3520

// @f4 0x1419b3530
namespace f4m_1419b3530 {
// src: PC_PDB_2019 0x1419b3530  hkEnum<hkbAssetBundle::BundleType,signed char>::hkEnum<hkbAssetBundle::BundleType,signed char>()
struct FUN_1419b3530
{
    FUN_1419b3530();
};

FUN_1419b3530::FUN_1419b3530()
{
}
}   // namespace f4m_1419b3530

// @f4 0x1419b3570
namespace f4m_1419b3570 {
void FUN_1414b01b0(void*);

void* FUN_1419b3570(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_1419b3570

// @f4 0x1419b3680
namespace f4m_1419b3680 {
// src: PC_PDB_2019 0x1419b3680

extern "C" void FUN_1414b01c0(void* str);
extern "C" uint8_t DAT_14382a4d0[];

// src: Havok SDK
struct StringPtr { void* data; };
struct Bundle {
    uint8_t pad[8];
    StringPtr* strings;
    int32_t count;
    uint32_t capacity;
    ~Bundle();
};

Bundle::~Bundle() {

    StringPtr* arr = strings;
    for (int32_t i = count - 1; i >= 0; --i) FUN_1414b01c0(&arr[i]);
    uint32_t cap = capacity;
    count = 0;
    if ((int32_t)cap >= 0) {
        void* mgr = DAT_14382a4d0;
        void** fn = *(void***)mgr;
        uint32_t bytes = (cap & 0x3fffffff) * 8;
        ((void (*)(void*, void*, uint32_t))fn[4])(mgr, strings, bytes);
    }
    strings = nullptr;
    capacity = 0x80000000;
    FUN_1414b01c0(this);
}
}   // namespace f4m_1419b3680

// @f4 0x1419b3730
namespace f4m_1419b3730 {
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

void FUN_1419b3730(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b3730

// @f4 0x1419b3780
namespace f4m_1419b3780 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_1419b3780(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419b3780

// @f4 0x1419b37c0
namespace f4m_1419b37c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419b3590(void* self);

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

hkObj* target_1419b37c0(hkObj* self, uint32_t flags) {
    FUN_1419b3590(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419b37c0

// @f4 0x1419b3820
namespace f4m_1419b3820 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419b3680(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1419b3820(void* self, uint32_t flags) {
    FUN_1419b3680(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_1419b3820

// @f4 0x1419b3890
namespace f4m_1419b3890 {
extern uint8_t DAT_142dcc618;

struct BoneAttachment_1419b3890
{
    void* vtable;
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

void FUN_1414b01b0(void* object, uint32_t value);

void FUN_1419b3890(BoneAttachment_1419b3890* attachment, uint32_t value)
{
    if (attachment == 0)
        return;
    void** vtableSlot = &attachment->vtable;
    BoneAttachment_1419b3890* self = attachment;
    *vtableSlot = &DAT_142dcc618;
    uint32_t arg = value;
    FUN_1414b01b0((char*)self + 0x10, arg);
    FUN_1414b01b0(&self->unk68, arg);
}
}   // namespace f4m_1419b3890

// @f4 0x1419b38e0
namespace f4m_1419b38e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419b38e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b38e0

// @f4 0x1419b38f0
namespace f4m_1419b38f0 {
// addr: 0x1419b38f0
// src: reasoned from hkaBoneAttachment load constructor

extern "C" const void* const DAT_142dcc618[];
extern void FUN_1414b01b0(void* object, uint32_t flags);

struct hkaBoneAttachment_1419b38f0
{
    void* vtable;
    char pad0[0x08];
    char s1[8];
    char pad1[0x50];
    char s2[8];
    char pad2[0x10];
};

void* FUN_1419b38f0()
{
    hkaBoneAttachment_1419b38f0 obj;
    obj.vtable = (void*)DAT_142dcc618;
    FUN_1414b01b0(&obj.s1, 0);
    FUN_1414b01b0(&obj.s2, 0);
    return obj.vtable;
}
}   // namespace f4m_1419b38f0

// @f4 0x1419b39a0
namespace f4m_1419b39a0 {
void FUN_1419b39a0()
{
}
}   // namespace f4m_1419b39a0

// @f4 0x1419b39b0
namespace f4m_1419b39b0 {
// src: PC_PDB_2019 0x1419b39b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class Unnamed_1419b39b0;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1419b39b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1419b39b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed_1419b39b0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1419b39b0

// @f4 0x1419b3a20
namespace f4m_1419b3a20 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141a69cc0(void* apThis);

void FUN_1419b3a20(void* apThis)
{
	if (apThis)
		FUN_141a69cc0(apThis);
}
}   // namespace f4m_1419b3a20

// @f4 0x1419b3a40
namespace f4m_1419b3a40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419b3a40(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b3a40

// @f4 0x1419b3a50
namespace f4m_1419b3a50 {
extern "C" void* FUN_141a69cc0(void* object, int flags);  // src: PC_PDB_2019 0x141a69cc0

void* getVtablehkaMeshBinding()  // src: PC_PDB_2019 0x1419b3a50
{
    struct MeshBindingBuffer
    {
        void* vtablePtr;
        char reserved[0x40];
    };

    MeshBindingBuffer instance;
    FUN_141a69cc0(&instance, 0);
    return instance.vtablePtr;
}
}   // namespace f4m_1419b3a50

// @f4 0x1419b3a80
namespace f4m_1419b3a80 {
// src: PC_PDB_2019 0x1419b3a80
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class Unnamed_1419b3a80;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1419b3a80
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1419b3a80
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed_1419b3a80, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1419b3a80

// @f4 0x1419b3b00
namespace f4m_1419b3b00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_1419b3b00(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1419b3b00

// @f4 0x1419b3b40
namespace f4m_1419b3b40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

extern uint32_t DAT_145b02960;

class hkContainerAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
    static hkContainerAllocator& get();
};

extern hkContainerAllocator DAT_14382a4d0;
inline hkContainerAllocator& hkContainerAllocator::get() { return DAT_14382a4d0; }

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;
};

struct hkArrayShort
{
    ~hkArrayShort()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(short));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    short* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Mapping_1419b3b40
{
    ~Mapping_1419b3b40() {}
    void operator delete(void* p, size_t)
    {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
    hkArrayShort m_mapping;
    void* FUN_1419b3b40(uint32_t flags);
};

// src: PC_PDB_2019 0x1419b3b40
void* Mapping_1419b3b40::FUN_1419b3b40(uint32_t flags)
{
    this->~Mapping_1419b3b40();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1419b3b40

// @f4 0x1419b3bc0
namespace f4m_1419b3bc0 {
extern unsigned char DAT_145b08f30[];

void* FUN_1419b3bc0()
{
    return DAT_145b08f30;
}
}   // namespace f4m_1419b3bc0

// @f4 0x1419b3bd0
namespace f4m_1419b3bd0 {
extern unsigned char DAT_145b08e90[];

void* FUN_1419b3bd0()
{
    return DAT_145b08e90;
}
}   // namespace f4m_1419b3bd0

// @f4 0x1419b3be0
namespace f4m_1419b3be0 {
extern unsigned char DAT_145b08ee0[];

void* FUN_1419b3be0()
{
    return DAT_145b08ee0;
}
}   // namespace f4m_1419b3be0

// @f4 0x1419b3bf0
namespace f4m_1419b3bf0 {
void FUN_1419b3bf0()
{
}
}   // namespace f4m_1419b3bf0

// @f4 0x1419b3c00
namespace f4m_1419b3c00 {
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

struct hkRefPtr_1419b3c00 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419b3c00();
};

hkRefPtr_1419b3c00::~hkRefPtr_1419b3c00() {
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
}   // namespace f4m_1419b3c00

// @f4 0x1419b3c70
namespace f4m_1419b3c70 {
void FUN_1414b01b0(void* object);

void FUN_1419b3c70(void* object)
{
    if (object != 0)
        FUN_1414b01b0(object);
}
}   // namespace f4m_1419b3c70

// @f4 0x1419b3c90
namespace f4m_1419b3c90 {
void FUN_1414b01c0();

void FUN_1419b3c90(void)
{
    FUN_1414b01c0();
    return;
}
}   // namespace f4m_1419b3c90

// @f4 0x1419b3ca0
namespace f4m_1419b3ca0 {
extern void* DAT_142dbec88;

void FUN_1414b01b0(void* p);

void FUN_1419b3ca0(void* self)
{
    if (self != 0)
    {
        *(void**)self = &DAT_142dbec88;
        FUN_1414b01b0((char*)self + 0x10);
    }
}
}   // namespace f4m_1419b3ca0

// @f4 0x1419b3cd0
namespace f4m_1419b3cd0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419b3cd0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b3cd0

// @f4 0x1419b3ce0
namespace f4m_1419b3ce0 {
// src: PC_PDB_2019 0x1419b3ce0

class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag f = hkFinishLoadedObjectFlag());
    void* m_data;
};

class hkaSkeleton {
public:
    virtual void* getClass();
    int m_referenceCount;
    hkStringPtr m_name;
    unsigned char m_unk18[0x70];
};

void* getVtablehkaSkeleton()
{
    hkaSkeleton u;
    return *(void**)&u;
}
}   // namespace f4m_1419b3ce0

// @f4 0x1419b3dd0
namespace f4m_1419b3dd0 {
void FUN_1414b01b0(void*);

void* FUN_1419b3dd0(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_1419b3dd0

// @f4 0x1419b3e90
namespace f4m_1419b3e90 {
// src: PC_PDB_2019 0x1419b3e90
// Cleanup callback for a loaded hkaSkeletonMapperData partition mapping range.
// The loaded object owns nothing that needs releasing here, so the body is empty.
void cleanupLoadedObjecthkaSkeletonMapperDataPartitionMappingRange(void*) {}
}   // namespace f4m_1419b3e90

// @f4 0x1419b3ea0
namespace f4m_1419b3ea0 {
void FUN_1419b3ea0()
{
}
}   // namespace f4m_1419b3ea0

// @f4 0x1419b3eb0
namespace f4m_1419b3eb0 {
// Nothing to unload for a skeleton mapper partition mapping range.
// src: PC_PDB_2019 0x1419b3eb0
void cleanupLoadedObjecthkaSkeletonMapperDataPartitionMappingRange()
{
}
}   // namespace f4m_1419b3eb0

// @f4 0x1419b3ec0
namespace f4m_1419b3ec0 {
void FUN_1419888f0(void* object);

void FUN_1419b3ec0(void* object)
{
    if (object != 0)
        FUN_1419888f0(object);
}
}   // namespace f4m_1419b3ec0

// @f4 0x1419b3ee0
namespace f4m_1419b3ee0 {
void FUN_141988900();

void FUN_1419b3ee0(void)
{
    FUN_141988900();
    return;
}
}   // namespace f4m_1419b3ee0

// @f4 0x1419b3ef0
namespace f4m_1419b3ef0 {
// src: PC_PDB_2019 0x1419b3ef0  static void* hkaSkeletonMapperData::operator new(unsigned __int64, void* p)
void* FUN_1419b3ef0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b3ef0

// @f4 0x1419b3f00
namespace f4m_1419b3f00 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1419b3f00(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xb0));
  }
  return;
}
}   // namespace f4m_1419b3f00

// @f4 0x1419b3f40
namespace f4m_1419b3f40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141988900(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1419b3f40(void* self, uint32_t flags) {
    FUN_141988900(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0xb0);
    }
    return self;
}
}   // namespace f4m_1419b3f40

// @f4 0x1419b3fa0
namespace f4m_1419b3fa0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de43c8;

void FUN_1419b3fa0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de43c8;
    }
}
}   // namespace f4m_1419b3fa0

// @f4 0x1419b3fc0
namespace f4m_1419b3fc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419b3fc0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b3fc0

// @f4 0x1419b3fd0
namespace f4m_1419b3fd0 {
extern unsigned char DAT_142de43c8[];

void* FUN_1419b3fd0()
{
    return DAT_142de43c8;
}
}   // namespace f4m_1419b3fd0

// @f4 0x1419b3fe0
namespace f4m_1419b3fe0 {
// src: PC_PDB_2019 0x1419b3fe0  hkArrayBase<hkbVariableBounds>::hkArrayBase<hkbVariableBounds>(hkFinishLoadedObjectFlag f)
struct FUN_1419b3fe0
{
    FUN_1419b3fe0();
};

FUN_1419b3fe0::FUN_1419b3fe0()
{
}
}   // namespace f4m_1419b3fe0

// @f4 0x1419b3ff0
namespace f4m_1419b3ff0 {
// src: PC_PDB_2019 0x1419b3ff0  hkArray<hkbEventInfo,hkContainerHeapAllocator>::hkArray<hkbEventInfo,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct FUN_1419b3ff0
{
    FUN_1419b3ff0();
};

FUN_1419b3ff0::FUN_1419b3ff0()
{
}
}   // namespace f4m_1419b3ff0
