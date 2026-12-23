// src/f4staging/f4blk_1416d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1416d1310
namespace f4m_1416d1310 {
struct hknpManifoldSolverInfo
{
	hkHalf m_frictionRhsMultiplier;
};

struct hknpManifoldCollisionCache
{
	hkUint8 m_pad00[0x0b];
	hkUint8 m_sizeInQuads;             // 0x0b
	hkUint8 m_pad0c[0x09];
	hkUint8 m_flags;                   // 0x15
	hkUint8 m_pad16[0x02];
	hkUint32 m_numContactPointsBits;   // 0x18
	hkUint8 m_pad1c[0x04];
	hknpManifoldSolverInfo m_manifoldSolverInfo; // 0x20

	__forceinline int getNumPoints() const { return m_numContactPointsBits & 0xf; }

	__forceinline hkReal* getNormalImpulsesAddress()
	{
		const int hasNoImpulses = m_flags & 1;
		const int pointsSize = ((getNumPoints() * int(sizeof(hkReal)) + 15) & ~15) * (1 - hasNoImpulses);
		const int offset = pointsSize + (m_sizeInQuads + hasNoImpulses * 4) * 16;
		return reinterpret_cast<hkReal*>(reinterpret_cast<char*>(this) + offset);
	}

	__forceinline hkHalf& getImpulsesApplied() { return m_manifoldSolverInfo.m_frictionRhsMultiplier; }
};

namespace StreamContactSolver
{
	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;

		template <int N>
		void write(hknpManifoldCollisionCache* cache, int numPoints);
	};
}

// src: PC_PDB_2019 0x1416d1310
template <>
void StreamContactSolver::SolveStateHdr::write<1>(hknpManifoldCollisionCache* cache, int numPoints)
{
	hkReal* __restrict normalImpulses = cache->getNormalImpulsesAddress();
	const hkReal* __restrict src = &firstNormalImpulse;
	for (int i = 0; i < numPoints; i++)
	{
		normalImpulses[i] = src[i];
	}
	hkHalf& pimp = cache->getImpulsesApplied();
	pimp.setReal<false>(frictionFraction);
}
}   // namespace f4m_1416d1310

// @f4 0x1416d1470
namespace f4m_1416d1470 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void* FUN_14175e7b0(Object2*, Object2*, void*, int);

void* FUN_1416d1470(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m10 = apArg4;
    if (((int)(apArg2->m10 + apArg4)) <= 0xfe0)
    {
        apArg1->m8 = ((uint8_t*)&apArg2->m8->m20 + (__int64)apArg2->m10);
        return apArg1;
    }
    apArg1->m8 = (FUN_14175e7b0(apArg2, apArg2, apArg3, apArg4));
    return apArg1;
}
}   // namespace f4m_1416d1470

// @f4 0x1416d15c0
namespace f4m_1416d15c0 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpEventType
{
    enum Enum : int;
};

class hkCommand
{
protected:
    enum PrimaryType
    {
        TYPE_PHYSICS_EVENT = 0,
    };

    enum DispatchFilter
    {
        DISPATCH_ALL = 3,
    };

    hkCommand(PrimaryType primaryType, hkUint16 secondaryType, int size)
    {
        const hkUint16 alignedSize = static_cast<hkUint16>((size + 15) & ~15);
        m_primaryType = primaryType;
        m_dispatchFilter = DISPATCH_ALL;
        m_secondaryType = secondaryType;
        m_size = alignedSize;
    }

    hkUint16 m_size;
    hkEnum<PrimaryType, hkUint8> m_primaryType;
    hkEnum<DispatchFilter, hkUint8> m_dispatchFilter;
    hkUint16 m_secondaryType;
};

struct hknpEvent : hkCommand
{
protected:
    hknpEvent(hknpEventType::Enum type, int size)
        : hkCommand(TYPE_PHYSICS_EVENT, static_cast<hkUint16>(type), size)
    {
    }
};

struct hknpBinaryBodyEvent : hknpEvent
{
protected:
    hknpBinaryBodyEvent(hknpEventType::Enum type, int size, hknpBodyId bodyA, hknpBodyId bodyB)
        : hknpEvent(type, size)
    {
        m_bodyIds[0] = bodyA;
        m_bodyIds[1] = bodyB;
    }

    hknpBodyId m_bodyIds[2];
};

struct hknpContactJacobian;

struct __declspec(align(16)) hknpContactSolverEvent : hknpBinaryBodyEvent
{
    hknpContactSolverEvent(hknpEventType::Enum type, int size, hknpBodyId bodyA, hknpBodyId bodyB);

    enum JacobianType
    {
        JACOBIAN_TYPE_INVALID = 2,
    };

    const hknpContactJacobian* m_contactJacobian;
    hkUint8 m_manifoldIndex;
    hkEnum<JacobianType, hkUint8> m_jacobianType;
};

// src: PC_PDB_2019 0x1416d15c0
hknpContactSolverEvent::hknpContactSolverEvent(
    hknpEventType::Enum type, int size, hknpBodyId bodyA, hknpBodyId bodyB)
    : hknpBinaryBodyEvent(type, size, bodyA, bodyB),
      m_contactJacobian(nullptr),
      m_manifoldIndex(0),
      m_jacobianType(JACOBIAN_TYPE_INVALID)
{
}
}   // namespace f4m_1416d15c0

// @f4 0x1416d1600
namespace f4m_1416d1600 {
// src: PC_PDB_2019 0x1416d1600 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hknpCsJacAndTempsRange
{
public:
    hknpCsJacAndTempsRange() : unk0C(0), unk10(0), unk20(0), unk3C(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    uint8_t unk20;   // 20
    uint8_t pad21[0x1b];
    uint32_t unk3C;   // 3C
};

struct hknpCsContactJacWriter_SolveStateInfo
{
    hknpCsContactJacWriter_SolveStateInfo() : unk00(0), unk04(0) {}

    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint8_t pad08[0x8];
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
    hknpCsContactJacRange();

    hknpCsContactJacWriter_SolveStateInfo m_solveStateInfo;   // 40 hknpCsContactJacWriter::SolveStateInfo
};

hknpCsContactJacRange::hknpCsContactJacRange()
    : m_solveStateInfo()
{
}
}   // namespace f4m_1416d1600

// @f4 0x1416d1620
namespace f4m_1416d1620 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
    uint8_t pad21[0x1b];
    int m3c; // +0x3c
};


Object* FUN_1416d1620(Object* apArg1, unsigned char apArg2)
{
    apArg1->m20 = apArg2;
    apArg1->mc = 0;
    apArg1->m10 = 0;
    apArg1->m3c = 0;
    return apArg1;
}
}   // namespace f4m_1416d1620

// @f4 0x1416d1640
namespace f4m_1416d1640 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};


Object* FUN_1416d1640(Object* apArg1, unsigned char apArg2)
{
    apArg1->m20 = apArg2;
    apArg1->mc = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1416d1640

// @f4 0x1416d1650
namespace f4m_1416d1650 {
// src: PC_PDB_2019 0x1416d1650  
struct FUN_1416d1650
{
    FUN_1416d1650();
};

FUN_1416d1650::FUN_1416d1650()
{
}
}   // namespace f4m_1416d1650

// @f4 0x1416d1660
namespace f4m_1416d1660 {
// src: PC_PDB_2019 0x1416d1660  hknpStreamContactJacobian::hknpStreamContactJacobian()
struct FUN_1416d1660
{
    FUN_1416d1660();
};

FUN_1416d1660::FUN_1416d1660()
{
}
}   // namespace f4m_1416d1660

// @f4 0x1416d1670
namespace f4m_1416d1670 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

struct hknpBodyIdBaseDiscriminant;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hkCommand
{
    enum PrimaryType
    {
        TYPE_PHYSICS_EVENTS = 2
    };

    hkCommand(PrimaryType type, hkUint16 subType, int sizeInBytes)
    {
        m_sizePaddedTo16 = hkUint16(sizeInBytes);
        m_filterBits = 0;
        m_primaryType = hkUint8(type);
        m_secondaryType = subType;
    }

    hkUint16 m_sizePaddedTo16;
    hkUint8  m_filterBits;
    hkUint8  m_primaryType;
    hkUint16 m_secondaryType;
};

struct hknpEventType
{
    enum Enum
    {
        MOTION_WELD_TOI = 3
    };
};

struct hknpEvent : public hkCommand
{
    hknpEvent(hkUint16 subType, int sizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, subType, sizeInBytes) {}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpEvent(subType, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }

    hknpBodyId m_bodyIds[2];
};

struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
    hknpContactSolverEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(subType, sizeInBytes, idA, idB)
    {
        m_contactJacobian = 0;
        unk18 = 0;
        unk19 = 2;
    }

    void*   m_contactJacobian;
    hkUint8 unk18;
    hkUint8 unk19;
};

struct hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
    hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB);
};

// src: PC_PDB_2019 0x1416d1670
hknpMotionWeldTOICommand::hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB)
    : hknpContactSolverEvent(hknpEventType::MOTION_WELD_TOI, sizeof(hknpMotionWeldTOICommand), idA, idB)
{
}
}   // namespace f4m_1416d1670

// @f4 0x1416d16a0
namespace f4m_1416d16a0 {
// src: PC_PDB_2019 0x1416d16a0  hknpStreamContactJacobian::hknpStreamContactJacobian()
struct FUN_1416d16a0
{
    FUN_1416d16a0();
};

FUN_1416d16a0::FUN_1416d16a0()
{
}
}   // namespace f4m_1416d16a0

// @f4 0x1416d16b0
namespace f4m_1416d16b0 {
struct BlockStreamReaderU8
{
    void FUN_1416d16b0();
};

void BlockStreamReaderU8::FUN_1416d16b0()
{
}
}   // namespace f4m_1416d16b0

// @f4 0x1416d16c0
namespace f4m_1416d16c0 {
class hkBaseObject {
public:
    virtual void FUN_1416d16c0();
};

// src: PC_PDB_2019 0x1416d16c0
void hkBaseObject::FUN_1416d16c0() {}
}   // namespace f4m_1416d16c0

// @f4 0x1416d16d0
namespace f4m_1416d16d0 {
class hknpCsUint8Reader
{
public:
    ~hknpCsUint8Reader();
    void* m_reader;
};

// src: PC_PDB_2019 0x1416d16d0
hknpCsUint8Reader::~hknpCsUint8Reader()
{
}
}   // namespace f4m_1416d16d0

// @f4 0x1416d16e0
namespace f4m_1416d16e0 {
class hkBlockStreamBase
{
public:
    class Reader
    {
    public:
        ~Reader();
        void* m_data;
    };
};

// src: PC_PDB_2019 0x1416d16e0
hkBlockStreamBase::Reader::~Reader()
{
}
}   // namespace f4m_1416d16e0

// @f4 0x1416d16f0
namespace f4m_1416d16f0 {
// No-op stub: the function performs no work and returns without a value.
void FUN_1416d16f0()
{
}
}   // namespace f4m_1416d16f0

// @f4 0x1416d1700
namespace f4m_1416d1700 {
struct ContactSolverTypeEnum
{
    void FUN_1416d1700(int e);
    unsigned char m_storage;
};

void ContactSolverTypeEnum::FUN_1416d1700(int e)
{
    m_storage = (unsigned char)e;
}
}   // namespace f4m_1416d1700

// @f4 0x1416d1710
namespace f4m_1416d1710 {
struct Big { char bytes[8]; int a[6]; __m128 v; int b; short s1, s2; unsigned long long q; };
void* Copy(Big* dst, const Big* src) {

    for (int i = 0; i < 8; ++i) ((unsigned char*)dst)[i] = ((const unsigned char*)src)[i];
    for (int i = 0; i < 6; ++i) dst->a[i] = src->a[i];
    dst->v = src->v;
    dst->b = src->b;
    dst->s1 = src->s1;
    dst->s2 = src->s2;
    dst->q = src->q;
    return dst;
}
}   // namespace f4m_1416d1710

// @f4 0x1416d17a0
namespace f4m_1416d17a0 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_1416d17a0(Object* apArg1, Object2* apArg2, unsigned char apArg3)
{
    apArg2->m0 = (apArg1->m0 == apArg3);
    return apArg2;
}
}   // namespace f4m_1416d17a0

// @f4 0x1416d17b0
namespace f4m_1416d17b0 {
struct PointerArray_1416d17b0 {
    void** data;
};

void** FUN_1416d17b0(const PointerArray_1416d17b0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_1416d17b0

// @f4 0x1416d17c0
namespace f4m_1416d17c0 {
struct PointerArray_1416d17c0 {
    void** data;
};

void** FUN_1416d17c0(const PointerArray_1416d17c0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_1416d17c0

// @f4 0x1416d17d0
namespace f4m_1416d17d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCsContactJacRange
{
    uint8_t unknown000[0x50];
};

struct hkArrayBasehknpCsContactJacRange
{
    hknpCsContactJacRange* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hknpCsContactJacRange& FUN_1416d17d0(hkArrayBasehknpCsContactJacRange* const object, int index)
{
    return object->m_data[index];
}
}   // namespace f4m_1416d17d0

// @f4 0x1416d17e0
namespace f4m_1416d17e0 {
// src: PC_PDB_2019 0x1416d17e0  hkPadSpu<hknpModifierManager*>::operator->
struct hkPadSpu
{
    uint8_t value;            // 0x00
    unsigned int operator->() const;
};

unsigned int hkPadSpu::operator->() const
{
    return value;
}
}   // namespace f4m_1416d17e0

// @f4 0x1416d17f0
namespace f4m_1416d17f0 {
// src: PC_PDB_2019 0x1416d17f0  hkPadSpu<hknpModifierManager*>::operator hknpModifierManager*
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkPadSpu::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1416d17f0

// @f4 0x1416d1800
namespace f4m_1416d1800 {
// src: PC_PDB_2019 0x1416d1800  hkPadSpu<hknpModifierManager*>::operator->
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* FUN_1416d1800() const;
};

void* hkPadSpu::FUN_1416d1800() const
{
    return ptr;
}
}   // namespace f4m_1416d1800

// @f4 0x1416d1810
namespace f4m_1416d1810 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1416d1810();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1416d1810()
{
    return form;
}
}   // namespace f4m_1416d1810

// @f4 0x1416d1820
namespace f4m_1416d1820 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1416d1820();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1416d1820()
{
    return form;
}
}   // namespace f4m_1416d1820

// @f4 0x1416d1830
namespace f4m_1416d1830 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1416d1830();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1416d1830()
{
    return form;
}
}   // namespace f4m_1416d1830

// @f4 0x1416d1840
namespace f4m_1416d1840 {
void FUN_1416d1840(int* object, int count, int maximum)
{
    *object += count;
    if (object[1] > maximum)
        maximum = object[1];
    object[1] = maximum;
}
}   // namespace f4m_1416d1840

// @f4 0x1416d1850
namespace f4m_1416d1850 {
// src: REASONED 0x1416d1850
//
// No name for this address survived in the symbol data. It is the four-wide float kernel of
// the engine's vector math: it multiplies two adjacent vectors and adds the running value,
// all four lanes at once, which is why it moves whole 16-byte values.

// A four-wide float vector: the engine keeps one per SSE register.
class Vector4
{
public:
    __m128 m_quad;
};

// Stores a * b + value back into value.
void FUN_1416d1850(Vector4* apResult, const Vector4* apA, const Vector4* apB)
{
    apResult->m_quad = _mm_add_ps(_mm_mul_ps(apA->m_quad, apB->m_quad), apResult->m_quad);
}
}   // namespace f4m_1416d1850

// @f4 0x1416d1860
namespace f4m_1416d1860 {
// src: PC_PDB_2019 0x1416d1860
namespace hkBlockStreamBase
{
	class Reader
	{
	public:
		char m_pad0[8];
		const char* m_pData;
		char m_pad10[4];
		int m_iCount;

		const void* Advance(int numBytes);

	protected:
		const void* advanceToNewBlock();
	};
}

// src: PC_PDB_2019 0x1416d1860
const void* hkBlockStreamBase::Reader::Advance(int numBytes)
{
	if (--m_iCount > 0)
	{
		const char* pNew = m_pData + numBytes;
		m_pData = pNew;
		return pNew;
	}
	return advanceToNewBlock();
}
}   // namespace f4m_1416d1860

// @f4 0x1416d1880
namespace f4m_1416d1880 {
class hkBlockStreamBase
{
public:
    class Block;

    class Reader
    {
    public:
        const void* advanceAndAccessNext(int thisElemSize);

        const Block* m_currentBlock;              // 0x00
        const char* m_currentByteLocation;        // 0x08
        int m_numElementsToReadInOtherBlocks;     // 0x10
        int m_numElementsToReadInThisBlock;       // 0x14

    protected:
        const void* advanceToNewBlock();
    };
};

// src: PC_PDB_2019 0x1416d1880
const void* hkBlockStreamBase::Reader::advanceAndAccessNext(int thisElemSize)
{
    if (--m_numElementsToReadInThisBlock > 0)
    {
        const char* pNext = m_currentByteLocation + thisElemSize;
        m_currentByteLocation = pNext;
        return pNext;
    }
    return advanceToNewBlock();
}
}   // namespace f4m_1416d1880

// @f4 0x1416d18a0
namespace f4m_1416d18a0 {
class hkBlockStreamBase {
public:
    class Stream {
    public:
        void* m_allocator;
        int m_numTotalElements;
    };

    class Writer {
    public:
        Stream* m_blockStream;
        void* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        void* unk18;
        void* unk20;

        void batchReserveAndAdvance(int numElements, int elementSize);
    };

    class Range {
    public:
        void* m_startBlock;
        uint16_t m_startByteOffset;
        uint16_t m_startBlockNumElements;
        int m_numElements;

        void setStartPoint(const Writer* writer)
        {
            void* block = writer->m_currentBlock;
            uint16_t byteOffset = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteOffset = byteOffset;
            m_startBlockNumElements = blockNumElems;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);
    };
};

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {
};

class hknpCsJacAndTempsRange {
public:
    uint8_t m_jacobians[0x30];
    hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
    int m_numTempBytes;
    int m_numManifolds;
    uint64_t unk48;
};

namespace StreamContactSolver {
    void allocateTemps(hknpCsContactJacRange* jacRange, hknpCsUint8Writer* writer);
}

// Reserves the solver temporaries of a jacobian range in the writer, adding the per-block overhead
// for every block boundary the reservation crosses.
// src: PC_PDB_2019 0x1416d18a0
void StreamContactSolver::allocateTemps(hknpCsContactJacRange* jacRange, hknpCsUint8Writer* writer)
{
    int overheadPerBlock = jacRange->m_numManifolds * 4 + 4;
    int bytes = writer->m_currentByteLocation + jacRange->m_numTempBytes;
    int overhead = 0;
    int numBlocks = bytes / 0xfe0;
    while (numBlocks > 0) {
        bytes += numBlocks * (overheadPerBlock - 0xfe0);
        overhead += numBlocks * overheadPerBlock;
        numBlocks = bytes / 0xfe0;
    }
    hkBlockStreamBase::Range* range = &jacRange->m_tempsRange;
    range->setStartPoint(writer);
    writer->batchReserveAndAdvance((jacRange->m_numTempBytes + overhead) / 4, 4);
    range->setEndPoint(writer);
}
}   // namespace f4m_1416d18a0

// @f4 0x1416d1ae0
namespace f4m_1416d1ae0 {
extern void* FUN_14175e7b0();

void FUN_1416d1ae0(void* apArg1, int apArg2, void*& apArg3)
{
    int size = *(int*)((uint8_t*)apArg1 + 0x10);
    int offset = size + apArg2;
    if (offset <= 0xfe0)
    {
        void* block = *(void**)((uint8_t*)apArg1 + 0x8);
        block = (uint8_t*)block + 0x20 + size;
        apArg3 = block;
    }
    else
    {
        apArg3 = FUN_14175e7b0();
    }
}
}   // namespace f4m_1416d1ae0
