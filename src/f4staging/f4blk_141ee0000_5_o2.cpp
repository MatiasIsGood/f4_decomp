// src/f4staging/f4blk_141ee0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ee5020
namespace f4m_141ee5020 {
// src: PC_PDB_2019 0x141ee5020
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_141ee5020
{
	char m_head[88];
	hkStringPtr m_member;

	~Elem_141ee5020() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ee5020
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem_141ee5020, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141ee5020

// @f4 0x141ee51a0
namespace f4m_141ee51a0 {
// src: PC_PDB_2019 0x141ee51a0
// hkArrayBase<hkbHandIkModifier::Hand>::copy

struct hkVector4f
{
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& rhs)
    {
        m_quad = rhs.m_quad;
        return *this;
    }
};

struct hkQuaternionf
{
    __m128 m_vec;

    hkQuaternionf& operator=(const hkQuaternionf& rhs)
    {
        m_vec = rhs.m_vec;
        return *this;
    }
};

class hkStringPtr
{
public:
    hkStringPtr& operator=(const hkStringPtr& rhs);

private:
    const char* m_stringAndFlag;
};

typedef unsigned char hkBool;

namespace hkbHandIkModifier
{
    struct Hand
    {
        hkVector4f m_elbowAxisLS;
        hkVector4f m_backHandNormalLS;
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrientationOffsetLS;
        float m_maxElbowAngleDegrees;
        float m_minElbowAngleDegrees;
        short m_shoulderIndex;
        short m_shoulderSiblingIndex;
        short m_elbowIndex;
        short m_elbowSiblingIndex;
        short m_wristIndex;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;
        hkStringPtr m_localFrameName;
    };
}

template <typename T>
class hkArrayBase
{
public:
    static void copy(T* dst, const T* src, int numElems);
};

template <typename T>
void hkArrayBase<T>::copy(T* dst, const T* src, int numElems)
{
    for (int i = 0; i < numElems; ++i)
    {
        dst[i] = src[i];
    }
}

template class hkArrayBase<hkbHandIkModifier::Hand>;
}   // namespace f4m_141ee51a0

// @f4 0x141ee5850
namespace f4m_141ee5850 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};


extern unsigned char DAT_142e56388[];
void FUN_1418baaa0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141ee5850(Object* apArg1)
{
    apArg1->m0 = DAT_142e56388;
    if (apArg1->m30 != 0)
    {
        HkRemoveReference(apArg1->m30);
    }
    apArg1->m30 = 0;
    FUN_1418baaa0(apArg1);
}
}   // namespace f4m_141ee5850

// @f4 0x141ee58c0
namespace f4m_141ee58c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void FUN_141ee58c0(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m30 != 0)
    {
        apArg1->m30->vf4(apArg2);
    }
}
}   // namespace f4m_141ee58c0

// @f4 0x141ee5a10
namespace f4m_141ee5a10 {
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

void FUN_141ee5a10(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ee5a10

// @f4 0x141ee5a40
namespace f4m_141ee5a40 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141ee5a40)

struct hkRefObj_141ee5a40 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141ee5a40*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141ee5a40 {
    const hkRefObj_141ee5a40* m_pntr;

    void FUN_141ee5a40(const hkRefPtr_141ee5a40& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141ee5a40(hkRefPtr_141ee5a40* a, const hkRefPtr_141ee5a40& b) {
    a->FUN_141ee5a40(b);
}
}   // namespace f4m_141ee5a40

// @f4 0x141ee5af0
namespace f4m_141ee5af0 {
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

struct Obj_141ee5af0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141ee5af0
template <>
void hkRefPtr<Obj_141ee5af0>::setAndDontIncrementRefCount(Obj_141ee5af0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141ee5af0

// @f4 0x141ee5bc0
namespace f4m_141ee5bc0 {
struct hkContainerHeapAllocator;

template <typename T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
};

template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }

    STORAGE m_storage;
};

class hkBool {
public:
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    char m_bool;
};

struct hkVector4f {
    float v[4];
};

enum hkbNodeType {
    HKB_NODE_TYPE_JIGGLER_MODIFIER = 0x60,
};

class hkbBehaviorGraph;

class hkbNode {
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const = 0;

    char m_bindableAndNode[0x48];
};

class hkbModifier : public hkbNode {
public:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}

    hkBool m_enable;
    char m_padModifier[7];
};

struct hkbJigglerGroup;

// src: PC_PDB_2019 (152 bytes)
class hkbJigglerModifier : public hkbModifier {
public:
    enum JiggleCoordinates {
        JIGGLE_IN_WORLD_COORDINATES = 0,
        JIGGLE_IN_MODEL_COORDINATES = 1,
    };

    hkbJigglerModifier();

    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;

    hkArray<hkbJigglerGroup*, hkContainerHeapAllocator> m_jigglerGroups;
    hkEnum<JiggleCoordinates, signed char> m_jiggleCoordinates;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentVelocitiesWS;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentPositions;
    float m_timeStep;
    hkBool m_initNextModify;
};

// src: PC_PDB_2019 0x141ee5bc0
hkbJigglerModifier::hkbJigglerModifier()
    : hkbModifier(HKB_NODE_TYPE_JIGGLER_MODIFIER)
    , m_jiggleCoordinates(JIGGLE_IN_WORLD_COORDINATES)
    , m_timeStep(0.0f)
    , m_initNextModify(false)
{
}
}   // namespace f4m_141ee5bc0

// @f4 0x141ee5f40
namespace f4m_141ee5f40 {
struct Visitor_141ee5f40 {
    virtual void unk00(void* target);
};

struct Element_141ee5f40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(Visitor_141ee5f40* visitor);
};

struct Container_141ee5f40 {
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
    Element_141ee5f40** elements;
    int32_t count;
};

void FUN_141ee5f40(Container_141ee5f40* container, Visitor_141ee5f40* visitor)
{
    visitor->unk00(container);

    int64_t count = container->count;
    for (int64_t i = 0; i < count; ++i) {
        container->elements[i]->unk20(visitor);
    }
}
}   // namespace f4m_141ee5f40

// @f4 0x141ee5fb0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141ee5fb0 {
#define g_vectorfConstants DAT_143828450

class hkbContext;

class hkbBoneIndexArray
{
public:
    char m_pad[0x30];
    hkArray<hkInt16> m_boneIndices;
};

class hkbJigglerGroup
{
public:
    char m_pad[0x30];
    hkbBoneIndexArray* m_boneIndices;
};

class hkbJigglerModifier
{
public:
    virtual void activate(const hkbContext& context);

    char m_pad0[0x58 - 8];
    hkArray<hkbJigglerGroup*> m_jigglerGroups;
    char m_pad1[0x70 - 0x68];
    hkArray<hkVector4f> m_currentVelocitiesWS;
    hkArray<hkVector4f> m_currentPositions;
    float m_timeStep;
    hkBool m_initNextModify;
};

// src: PC_PDB_2019 0x141ee5fb0
void hkbJigglerModifier::activate(const hkbContext& context)
{
    int numBones = 0;
    for (int i = 0; i < m_jigglerGroups.getSize(); i++)
    {
        const hkbBoneIndexArray* boneIndices = m_jigglerGroups[i]->m_boneIndices;
        numBones += !boneIndices ? 0 : boneIndices->m_boneIndices.getSize();
    }

    m_currentVelocitiesWS.setSize(0);
    m_currentVelocitiesWS.reserveExactly(numBones);
    m_currentVelocitiesWS.setSize(numBones, hkVector4f::getZero());
    m_currentPositions.reserveExactly(numBones);
    m_currentPositions.setSize(numBones);
    m_timeStep = 0.0f;
    m_initNextModify = true;
}
}   // namespace f4m_141ee5fb0
#pragma pop_macro("g_vectorfConstants")
