// src/f4staging/f4blk_141f40000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f49040
namespace f4m_141f49040 {
// src: PC_PDB_2019 0x141f49040
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class hkbBehaviorGraph : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x141f49040
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>;
}   // namespace f4m_141f49040

// @f4 0x141f490d0
namespace f4m_141f490d0 {
// src: PC_PDB_2019 0x141f490d0
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class hkbClientCharacterState : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x141f490d0
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<hkbClientCharacterState>, hkContainerHeapAllocator>;
}   // namespace f4m_141f490d0

// @f4 0x141f49190
namespace f4m_141f49190 {
// The base of Havok's reference-counted objects.
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        mutable uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkbClientCharacterState : public hkReferencedObject {};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

namespace hkMemUtil {
// Copies one element of the given size and alignment.
template <int SIZE, int ALIGN>
inline void memCpyOneAligned(void* dst, const void* src)
{
    typedef uint64_t CopyType;
    for (unsigned int i = 0; i < SIZE / sizeof(CopyType); ++i)
        static_cast<CopyType*>(dst)[i] = static_cast<const CopyType*>(src)[i];
}
}

template <class T>
class hkArrayBase {
public:
    void removeAt(int index);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Removes the element at index, moving the last element into its place.  src: PC_PDB_2019 0x141f49190
template <class T>
void hkArrayBase<T>::removeAt(int index)
{
    m_data[index].~T();
    m_size--;
    if (m_size != index)
        hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
}

template void hkArrayBase<hkRefPtr<hkbClientCharacterState> >::removeAt(int index);
}   // namespace f4m_141f49190

// @f4 0x141f49290
namespace f4m_141f49290 {
enum hkbNodeType { HKB_NODE_TYPE_COMPUTE_WORLD_FROM_MODEL_MODIFIER = 0x67 };
class hkBool {
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    char m_bool;
};
class hkbNode {
public:
    hkbNode(hkbNodeType type);
    virtual ~hkbNode();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};
class __declspec(novtable) hkbModifier : public hkbNode {
public:
    hkbModifier(hkbNodeType type) : hkbNode(type), m_enable(true) {}
    hkBool m_enable;   // 50
    uint8_t unk51;
    uint16_t unk52;
    uint32_t unk54;
};
class hkbComputeWorldFromModelModifier : public hkbModifier {
public:
    hkbComputeWorldFromModelModifier();
    virtual ~hkbComputeWorldFromModelModifier();
    short m_poseMatchingRootBoneIndex;      // 58
    short m_poseMatchingOtherBoneIndex;     // 5a
    short m_poseMatchingAnotherBoneIndex;   // 5c
};

// src: PC_PDB_2019 0x141f49290
hkbComputeWorldFromModelModifier::hkbComputeWorldFromModelModifier()
    : hkbModifier(HKB_NODE_TYPE_COMPUTE_WORLD_FROM_MODEL_MODIFIER), m_poseMatchingRootBoneIndex(-1), m_poseMatchingOtherBoneIndex(-1), m_poseMatchingAnotherBoneIndex(-1) {}
}   // namespace f4m_141f49290

// @f4 0x141f492d0
namespace f4m_141f492d0 {
// src: PC_PDB_2019 0x141f492d0
class hkbBehaviorGraph;

class hkbNode
{
public:
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;
};

class hkbModifier : public hkbNode
{
};

class hkbComputeWorldFromModelModifier : public hkbModifier
{
public:
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const override;
};

// src: PC_PDB_2019 0x141f492d0
hkbNode* hkbComputeWorldFromModelModifier::cloneNode(hkbBehaviorGraph& rootBehavior) const
{
    return hkbNode::cloneNode(rootBehavior);
}
}   // namespace f4m_141f492d0

// @f4 0x141f49820
namespace f4m_141f49820 {
// src: PC_PDB_2019 0x141f49820

// The finish-loaded-object flag Havok passes to constructors when an object
// is built from a packfile.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// A behavior graph node. Only the layout and the constructor are needed here.
class hkbNode
{
public:
    virtual ~hkbNode();

    hkbNode(hkFinishLoadedObjectFlag flag);

    int    m_unk08;
    int    m_unk0C;
    void*  m_unk10;
    void*  m_unk18;
    int    m_unk20;
    int    m_unk24;
    short  m_unk28;
    short  m_unk2A;
    int    m_unk2C;
    void*  m_unk30;
    void*  m_name;       // 0x38
    short  m_unk40;
    char   m_unk42;
    char   m_nodeType;   // 0x43
    int    m_unk44;
    void*  m_unk48;
};

// A behavior modifier (hkbNode plus the enable flag).
class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    char m_enable;       // 0x50
    int  m_unk54;
};

// The computed-world modifier: the indices of the bones used for pose
// matching, all filled in when the object is loaded.
class hkbComputeWorldFromModelModifier : public hkbModifier
{
public:
    hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

    short m_poseMatchingRootBoneIndex;      // 0x58
    short m_poseMatchingOtherBoneIndex;     // 0x5A
    short m_poseMatchingAnotherBoneIndex;   // 0x5C
};

hkbComputeWorldFromModelModifier::hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_nodeType = 0x67;
}
}   // namespace f4m_141f49820

// @f4 0x141f49860
namespace f4m_141f49860 {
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

void FUN_141f49860(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f49860

// @f4 0x141f498b0
namespace f4m_141f498b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14171ccb0(void* self);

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

hkObj* target_141f498b0(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f498b0

// @f4 0x141f49910
namespace f4m_141f49910 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1418a5140(ConstructedObject* object);

extern const char DAT_142ea2998;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141f49910(ConstructedObject* object)
{
    FUN_1418a5140(object);
    object->vtable = &DAT_142ea2998;
    return object;
}
}   // namespace f4m_141f49910

// @f4 0x141f49940
namespace f4m_141f49940 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea2998[];
void FUN_1418a5230(void*);

void* FUN_141f49940(Object* apArg1)
{
    FUN_1418a5230(apArg1);
    apArg1->m0 = DAT_142ea2998;
    return apArg1;
}
}   // namespace f4m_141f49940

// @f4 0x141f49970
namespace f4m_141f49970 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    unsigned char mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    unsigned char mb8; // +0xb8
};

extern unsigned char DAT_142ea2a98[];
void FUN_1414b0100(void*);
void FUN_1414b0210(void*, void*);
void FUN_1416550a0(void*, void*, int);
void FUN_141f49910(void*, void*);

void* FUN_141f49970(Object* apArg1, Object2* apArg2)
{
    FUN_141f49910(apArg1, apArg2);
    apArg1->m0 = DAT_142ea2a98;
    FUN_1414b0100(&apArg1->mb8);
    FUN_1416550a0(&apArg1->ma8, &apArg2->ma8, 0x55);
    apArg1->mb0 = apArg2->mb0;
    FUN_1414b0210(&apArg1->mb8, &apArg2->mb8);
    return apArg1;
}
}   // namespace f4m_141f49970

// @f4 0x141f49a40
namespace f4m_141f49a40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xf8];
    void* m100; // +0x100
    unsigned char m108; // +0x108
};

struct Object2
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
    unsigned char m108; // +0x108
};


extern unsigned char DAT_142ea2b98[];
void FUN_1416550a0(void*, void*, int);
void FUN_141f49970(void*, void*);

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

void* FUN_141f49a40(Object* apArg1, Object2* apArg2)
{
    FUN_141f49970(apArg1, apArg2);
    apArg1->m0 = DAT_142ea2b98;
    if (apArg2->m100 != 0)
    {
        HkAddReference(apArg2->m100);
    }
    apArg1->m100 = apArg2->m100;
    FUN_1416550a0(&apArg1->m108, &apArg2->m108, 0x69);
    return apArg1;
}
}   // namespace f4m_141f49a40

// @f4 0x141f49ae0
namespace f4m_141f49ae0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea2b98[];
void FUN_141f49a00(void*);

void* FUN_141f49ae0(Object* apArg1)
{
    FUN_141f49a00(apArg1);
    apArg1->m0 = DAT_142ea2b98;
    return apArg1;
}
}   // namespace f4m_141f49ae0
