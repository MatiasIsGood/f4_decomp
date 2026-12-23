// src/f4staging/f4blk_1419c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1419c8070
namespace f4m_1419c8070 {
class hkStringPtr
{
    char* m_string;

public:
    ~hkStringPtr();
};

namespace hkMemUtil
{
    // Copies numBytes bytes, one 8-byte word at a time, from the lowest address up.
    inline void memCpy8(void* dst, const void* src, int numBytes)
    {
        unsigned __int64* d = static_cast<unsigned __int64*>(dst);
        const unsigned __int64* s = static_cast<const unsigned __int64*>(src);
        int word = 0;
        for (int i = 0; i < numBytes; i += 8)
        {
            d[word] = s[word];
            ++word;
        }
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void removeAtAndCopy(int index);
};

// src: PC_PDB_2019 0x1419c8070
template <>
void hkArrayBase<hkStringPtr>::removeAtAndCopy(int index)
{
    m_data[index].~hkStringPtr();
    m_size--;
    // Shift the following elements down by one, keeping their order.
    hkMemUtil::memCpy8(m_data + index, m_data + index + 1, (m_size - index) * (int)sizeof(hkStringPtr));
}
}   // namespace f4m_1419c8070

// @f4 0x1419c8110
namespace f4m_1419c8110 {
extern uint64_t FUN_141a772f0(void);

void FUN_1419c8110(uint64_t *argument1)
{
  uint64_t value1;

  *(uint8_t *)(argument1 + 4) = 1;
  value1 = FUN_141a772f0();
  *argument1 = value1;
  argument1[2] = value1;
  return;
}
}   // namespace f4m_1419c8110

// @f4 0x1419c8130
namespace f4m_1419c8130 {
// src: PC_PDB_2019 0x1419c8130

__int64 FUN_141a772f0();

class hkStopwatch
{
public:
    void stop();

private:
    unsigned __int64 m_ticks_at_start;
    unsigned __int64 m_ticks_total;
    unsigned __int64 m_ticks_at_split;
    unsigned __int64 m_split_total;
    bool m_running_flag;
    int m_num_timings;
    const char* m_name;
};

void hkStopwatch::stop()
{
    __int64 ticks = FUN_141a772f0();
    m_running_flag = false;
    m_ticks_total += ticks - m_ticks_at_start;
    m_split_total += ticks - m_ticks_at_split;
    ++m_num_timings;
}
}   // namespace f4m_1419c8130

// @f4 0x1419c8170
namespace f4m_1419c8170 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dd1b18;

void FUN_1419c8170(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dd1b18;
    }
}
}   // namespace f4m_1419c8170

// @f4 0x1419c8190
namespace f4m_1419c8190 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419c8190(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419c8190

// @f4 0x1419c81a0
namespace f4m_1419c81a0 {
extern unsigned char DAT_142dd1b18[];

void* FUN_1419c81a0()
{
    return DAT_142dd1b18;
}
}   // namespace f4m_1419c81a0

// @f4 0x1419c81b0
namespace f4m_1419c81b0 {
// src: PC_PDB_2019 0x1419c81b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkRangeInt32Attribute
{
public:
    hkRangeInt32Attribute(int, int, int, int);

    int m_absmin;   // 00
    int m_absmax;   // 04
    int m_softmin;   // 08
    int m_softmax;   // 0C
};

hkRangeInt32Attribute::hkRangeInt32Attribute(int absmin, int absmax, int softmin, int softmax)
    : m_absmin((int)absmin), m_absmax((int)absmax), m_softmin((int)softmin), m_softmax((int)softmax)
{
}
}   // namespace f4m_1419c81b0

// @f4 0x1419c81d0
namespace f4m_1419c81d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd1b18[];

Object* FUN_1419c81d0(Object* apArg1)
{
    apArg1->m0 = DAT_142dd1b18;
    return apArg1;
}
}   // namespace f4m_1419c81d0

// @f4 0x1419c81e0
namespace f4m_1419c81e0 {
// src: PC_PDB_2019 0x1419c81e0  static void* hknpCharacterProxyCinfo::operator new(unsigned __int64, void* p)
void* FUN_1419c81e0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419c81e0

// @f4 0x1419c81f0
namespace f4m_1419c81f0 {
extern unsigned char DAT_145b09ac0[];

void* FUN_1419c81f0()
{
    return DAT_145b09ac0;
}
}   // namespace f4m_1419c81f0

// @f4 0x1419c8200
namespace f4m_1419c8200 {
extern uint8_t DAT_142dd1b40;

void FUN_1419c8200(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dd1b40;
    }
}
}   // namespace f4m_1419c8200

// @f4 0x1419c8220
namespace f4m_1419c8220 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419c8220(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419c8220

// @f4 0x1419c8230
namespace f4m_1419c8230 {
extern unsigned char DAT_142dd1b40[];

void* FUN_1419c8230()
{
    return DAT_142dd1b40;
}
}   // namespace f4m_1419c8230

// @f4 0x1419c8240
namespace f4m_1419c8240 {
// src: PC_PDB_2019 0x1419c8240  
struct FUN_1419c8240
{
    FUN_1419c8240();
};

FUN_1419c8240::FUN_1419c8240()
{
}
}   // namespace f4m_1419c8240

// @f4 0x1419c8250
namespace f4m_1419c8250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd1b40[];

Object* FUN_1419c8250(Object* apArg1)
{
    apArg1->m0 = DAT_142dd1b40;
    return apArg1;
}
}   // namespace f4m_1419c8250

// @f4 0x1419c8260
namespace f4m_1419c8260 {
// src: PC_PDB_2019 0x1419c8260  static void* hknpCharacterRigidBodyCinfo::operator new(unsigned __int64, void* p)
void* FUN_1419c8260(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419c8260

// @f4 0x1419c8270
namespace f4m_1419c8270 {
int FUN_1419c8270(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1419c8270

// @f4 0x1419c8280
namespace f4m_1419c8280 {
int FUN_1419c8280(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1419c8280

// @f4 0x1419c8290
namespace f4m_1419c8290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd5478[];

Object* FUN_1419c8290(Object* apArg1)
{
    apArg1->m0 = DAT_142dd5478;
    return apArg1;
}
}   // namespace f4m_1419c8290

// @f4 0x1419c82b0
namespace f4m_1419c82b0 {
struct Obj_1419c82b0
{
    void FUN_1419c82b0();
};

void Obj_1419c82b0::FUN_1419c82b0()
{
}
}   // namespace f4m_1419c82b0

// @f4 0x1419c82c0
namespace f4m_1419c82c0 {
struct Obj_1419c82c0
{
    void FUN_1419c82c0();
};

void Obj_1419c82c0::FUN_1419c82c0()
{
}
}   // namespace f4m_1419c82c0

// @f4 0x1419c82d0
namespace f4m_1419c82d0 {
// hkpConstraintData::setBodyToNotify - notification hook with no work to do.
// src: PC_PDB_2019 0x1419c82d0

class hkpConstraintData {
public:
    virtual void setBodyToNotify(int bodyIdx);
};

void hkpConstraintData::setBodyToNotify(int bodyIdx) {
}
}   // namespace f4m_1419c82d0

// @f4 0x1419c82e0
namespace f4m_1419c82e0 {
// src: PC_PDB_2019 0x1419c82e0
//
// hkpConstraintData::getMaximumLinearImpulse: the base constraint data has no
// impulse limit, so it reports the largest impulse the solver can hold.

class hkpConstraintData
{
public:
	virtual float getMaximumLinearImpulse() const;
};

float hkpConstraintData::getMaximumLinearImpulse() const
{
	return 3.40282e38f;
}
}   // namespace f4m_1419c82e0

// @f4 0x1419c82f0
namespace f4m_1419c82f0 {
// Havok's largest finite real (stored as 0x7f7fffee).
static const float HK_REAL_MAX = 3.40282e+38f;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    virtual float FUN_1419c82f0() const;

    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 0x1419c82f0
// Plain constraints never break: the breaking impulse is the largest real.
// (The linker folded this identical body into slot 11 as well.)
float hkpConstraintData::FUN_1419c82f0() const
{
    return HK_REAL_MAX;
}
}   // namespace f4m_1419c82f0

// @f4 0x1419c8300
namespace f4m_1419c8300 {
// Havok's largest finite real (stored as 0x7f7fffee).
static const float HK_REAL_MAX = 3.40282e+38f;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    virtual float getBreachImpulse() const;

    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 0x1419c8300
// Plain constraints never break: the breaking impulse is the largest real.
float hkpConstraintData::getBreachImpulse() const
{
    return HK_REAL_MAX;
}
}   // namespace f4m_1419c8300

// @f4 0x1419c8310
namespace f4m_1419c8310 {
struct Obj_1419c8310
{
    void FUN_1419c8310();
};

void Obj_1419c8310::FUN_1419c8310()
{
}
}   // namespace f4m_1419c8310

// @f4 0x1419c8320
namespace f4m_1419c8320 {
unsigned char FUN_1419c8320()
{
    return 0xff;
}
}   // namespace f4m_1419c8320

// @f4 0x1419c8330
namespace f4m_1419c8330 {
struct Obj_1419c8330
{
    void FUN_1419c8330();
};

void Obj_1419c8330::FUN_1419c8330()
{
}
}   // namespace f4m_1419c8330

// @f4 0x1419c8340
namespace f4m_1419c8340 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_1419c8340(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1419c8340

// @f4 0x1419c8350
namespace f4m_1419c8350 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_1419c8350(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1419c8350

// @f4 0x1419c8360
namespace f4m_1419c8360 {
// src: PC_PDB_2019 0x1419c8360  virtual hkpSolverResults* hkpConstraintData::getSolverResults(hkpConstraintRuntime* runtime) const
void* FUN_1419c8360(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419c8360

// @f4 0x1419c8370
namespace f4m_1419c8370 {
extern void FUN_1416550c0(uint64_t, uint64_t);

void FUN_1419c8370(uint64_t argument1,int64_t argument2)
{
  if (argument2 == 0) {
    return;
  }
  FUN_1416550c0((uint64_t)(argument2), (uint64_t)(0));
  return;
}
}   // namespace f4m_1419c8370

// @f4 0x1419c8390
namespace f4m_1419c8390 {
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

// src: PC_PDB_2019 0x1419c8390
class hkpConstraintData
{
public:
    virtual void FUN_1419c8390(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out);
};

void hkpConstraintData::FUN_1419c8390(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out)
{
}
}   // namespace f4m_1419c8390

// @f4 0x1419c83a0
namespace f4m_1419c83a0 {
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

class hkpConstraintData {
public:
    virtual void buildJacobianCallback(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out);
};

// src: PC_PDB_2019 0x1419c83a0
void hkpConstraintData::buildJacobianCallback(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out) {}
}   // namespace f4m_1419c83a0

// @f4 0x1419c8610
namespace f4m_1419c8610 {
// src: PC_PDB_2019 0x1419c8610
namespace hkpJacobianSchemaInfo {
struct Bilateral1D;
}

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;

    template <class T> void add();
};

template <> void hkpConstraintInfo::add<hkpJacobianSchemaInfo::Bilateral1D>()
{
    m_sizeOfSchemas += 0x30;
    ++m_numSolverResults;
    ++m_numSolverElemTemps;
}
}   // namespace f4m_1419c8610

// @f4 0x1419c8620
namespace f4m_1419c8620 {
// src: PC_PDB_2019 0x1419c8620
//
// Adds the angular-motor schema's contribution to the constraint info.

struct hkpConstraintInfo {
    unsigned char pad_0000[0x04];
    unsigned int m_uiMaxSchemaSize;     // +0x04
    unsigned int m_uiSchemaSize;        // +0x08
    unsigned int m_uiNumSolverResults;  // +0x0C
};

void FUN_1419c8620(hkpConstraintInfo* apInfo)
{
    apInfo->m_uiMaxSchemaSize += 0x40;
    apInfo->m_uiSchemaSize += 2;
    apInfo->m_uiNumSolverResults += 2;
}
}   // namespace f4m_1419c8620

// @f4 0x1419c8630
namespace f4m_1419c8630 {
struct hkpJacobianSchemaInfo {
    struct BilateralUserTau1D {};
};

struct hkpConstraintInfo {
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;

    template <typename T> void add();
};

// src: PC_PDB_2019 0x1419c8630
template <>
void hkpConstraintInfo::add<hkpJacobianSchemaInfo::BilateralUserTau1D>() {
    m_sizeOfSchemas += 0x30;
    ++m_numSolverResults;
    ++m_numSolverElemTemps;
}
}   // namespace f4m_1419c8630

// @f4 0x1419c8640
namespace f4m_1419c8640 {
struct Counter_1419c8640
{
    uint32_t unk00;   
    uint32_t a;       
    uint32_t b;       
    uint32_t c;       
};

void FUN_1419c8640(Counter_1419c8640* counter)
{
    counter->a += 0x40;
    counter->b++;
    counter->c++;
}
}   // namespace f4m_1419c8640

// @f4 0x1419c8650
namespace f4m_1419c8650 {
struct Counter_1419c8650
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c8650(Counter_1419c8650* counter)
{
    counter->unk04 -= 0xFFFFFF80;
    counter->unk08 += 3;
    counter->unk0c += 3;
}
}   // namespace f4m_1419c8650

// @f4 0x1419c8660
namespace f4m_1419c8660 {
struct Counter_1419c8660
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c8660(Counter_1419c8660* counter)
{
    counter->unk04 -= 0xFFFFFF80;
    counter->unk08 += 3;
    counter->unk0c += 3;
}
}   // namespace f4m_1419c8660

// @f4 0x1419c8670
namespace f4m_1419c8670 {
struct Counter_1419c8670
{
    uint32_t unk00;
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

void FUN_1419c8670(Counter_1419c8670* counter)
{
    counter->a += 0x50;
    counter->b += 2;
    counter->c += 2;
}
}   // namespace f4m_1419c8670

// @f4 0x1419c8680
namespace f4m_1419c8680 {
struct Counter_1419c8680
{
    uint32_t unk00;   
    uint32_t a;       
    uint32_t b;       
    uint32_t c;       
};

void FUN_1419c8680(Counter_1419c8680* counter)
{
    counter->a += 0x40;
    counter->b++;
    counter->c++;
}
}   // namespace f4m_1419c8680

// @f4 0x1419c8690
namespace f4m_1419c8690 {
namespace hkpJacobianSchemaInfo
{
	struct StableAngular3D
	{
		enum
		{
			SCHEMA_SIZE = 48,
			NUM_SOLVER_RESULTS = 3,
			NUM_SOLVER_ELEM_TEMPS = 3
		};
	};
}

struct hkpConstraintInfo
{
	int m_maxSizeOfSchema;
	int m_sizeOfSchemas;
	int m_numSolverResults;
	int m_numSolverElemTemps;

	template <typename T>
	void add()
	{
		m_sizeOfSchemas += T::SCHEMA_SIZE;
		m_numSolverResults += T::NUM_SOLVER_RESULTS;
		m_numSolverElemTemps += T::NUM_SOLVER_ELEM_TEMPS;
	}
};

// src: PC_PDB_2019 0x1419c8690
template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::StableAngular3D>();
}   // namespace f4m_1419c8690

// @f4 0x1419c86a0
namespace f4m_1419c86a0 {
// The schema sizes and solver result counts of one constraint atom type.
struct hkpJacobianSchemaInfo {
    struct StableStiffSpring {
        enum { Sizeof = 0x30, NumSolverResults = 1, NumSolverElemTemps = 1 };
    };
};

// What a constraint needs from the solver: schema bytes, results and temporaries.
struct hkpConstraintInfo {
    // Accounts for one atom of the given schema type.
    template <typename SCHEMA>
    void add()
    {
        m_sizeOfSchemas += SCHEMA::Sizeof;
        m_numSolverResults += SCHEMA::NumSolverResults;
        m_numSolverElemTemps += SCHEMA::NumSolverElemTemps;
    }

    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

// src: PC_PDB_2019 0x1419c86a0
template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::StableStiffSpring>();
}   // namespace f4m_1419c86a0

// @f4 0x1419c86b0
namespace f4m_1419c86b0 {
struct hkpJacobianSchemaInfo
{
    struct WheelFriction
    {
        enum
        {
            Sizeof = 0x70,
            NumSolverResults = 0,
            NumSolverElemTemps = 2
        };
    };
};

struct hkpConstraintInfo
{
    // src: PC_PDB_2019 0x1419c86b0
    template<typename SCHEMA>
    void add()
    {
        m_sizeOfSchemas += SCHEMA::Sizeof;
        m_numSolverResults += SCHEMA::NumSolverResults;
        m_numSolverElemTemps += SCHEMA::NumSolverElemTemps;
    }

    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::WheelFriction>();
}   // namespace f4m_1419c86b0

// @f4 0x1419c86c0
namespace f4m_1419c86c0 {
// src: PC_PDB_2019 0x1419c86c0
//
// hkpConstraintInfo::addMultiple: adds n solver results and n element temporaries,
// and grows the schema-size total by the block each schema of the given kind
// takes, which is 32 bytes for the angular 1-D schema.

namespace hkpJacobianSchemaInfo
{
struct Angular1D
{
};
}

class hkpConstraintInfo
{
public:
	template <class Schema>
	void addMultiple(int n)
	{
		m_sizeOfSchemas += n * 32;
		m_numSolverResults += n;
		m_numSolverElemTemps += n;
	}

	int m_maxSizeOfSchema;     // +0
	int m_sizeOfSchemas;       // +4
	int m_numSolverResults;    // +8
	int m_numSolverElemTemps;  // +0xc
};

template void hkpConstraintInfo::addMultiple<hkpJacobianSchemaInfo::Angular1D>(int n);
}   // namespace f4m_1419c86c0

// @f4 0x1419c86d0
namespace f4m_1419c86d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

void FUN_1419c86d0(hkpConstraintInfo* info, int n)
{
    info->m_sizeOfSchemas += (n * 3) * 16;
    info->m_numSolverResults += n * 2;
    info->m_numSolverElemTemps += n * 2;
}
}   // namespace f4m_1419c86d0

// @f4 0x1419c86f0
namespace f4m_1419c86f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

void FUN_1419c86f0(hkpConstraintInfo* object, int n)
{
    object->m_sizeOfSchemas += n << 6;
    object->m_numSolverResults += n + n;
    object->m_numSolverElemTemps += n + n;
}
}   // namespace f4m_1419c86f0

// @f4 0x1419c8710
namespace f4m_1419c8710 {
// FUN_1419c8710: adds a byte offset to a buffer pointer.
char* FUN_1419c8710(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_1419c8710

// @f4 0x1419c8720
namespace f4m_1419c8720 {
// src: PC_PDB_2019 0x1419c8720  hkEnum<hkpConstraintAtom::AtomType,unsigned short>::operator hkpConstraintAtom::AtomType() const
struct FUN_1419c8720
{
    uint16_t value;           // 0x00
    unsigned int get() const;
};

unsigned int FUN_1419c8720::get() const
{
    return value;
}
}   // namespace f4m_1419c8720

// @f4 0x1419c8730
namespace f4m_1419c8730 {
struct AllocationStats {
    uint32_t pad0;
    uint32_t bytes;
    uint32_t countA;
    uint32_t countB;
};

void FUN_1419c8730(void*, AllocationStats* stats) {
    stats->bytes += 0x40;
    stats->countA += 2;
    stats->countB += 2;
}
}   // namespace f4m_1419c8730

// @f4 0x1419c8740
namespace f4m_1419c8740 {
struct Counter_1419c8740
{
    uint32_t unk00;
    uint32_t a;   
    uint32_t b;   
    uint32_t c;   
};

void FUN_1419c8740(void* unused, Counter_1419c8740* counters)
{
    counters->a += 0x30;
    counters->b += 3;
    counters->c += 3;
}
}   // namespace f4m_1419c8740

// @f4 0x1419c8750
namespace f4m_1419c8750 {
// src: PC_PDB_2019 0x1419c8750
//
// hkpAngConstraintAtom::addToConstraintInfo: one angular row per constrained axis
// goes into the constraint's totals, each row taking a 32-byte schema block.

class hkpConstraintInfo
{
public:
	int m_maxSizeOfSchema;     // +0
	int m_sizeOfSchemas;       // +4
	int m_numSolverResults;    // +8
	int m_numSolverElemTemps;  // +0xc
};

class hkpConstraintAtom
{
public:
	unsigned short m_type;   // +0
};

class hkpAngConstraintAtom : public hkpConstraintAtom
{
public:
	void addToConstraintInfo(hkpConstraintInfo& infoOut) const;

	unsigned char m_firstConstrainedAxis;   // +2
	unsigned char m_numConstrainedAxes;     // +3
};

void hkpAngConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
	unsigned char ucAxes = m_numConstrainedAxes;
	infoOut.m_sizeOfSchemas += ucAxes * 32;
	infoOut.m_numSolverResults += ucAxes;
	infoOut.m_numSolverElemTemps += ucAxes;
}
}   // namespace f4m_1419c8750

// @f4 0x1419c8770
namespace f4m_1419c8770 {
struct hkpConstraintInfo {
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

struct hkpAngFrictionConstraintAtom {
    unsigned short m_type;
    unsigned char m_isEnabled;
    unsigned char m_firstFrictionAxis;
    unsigned char m_numFrictionAxes;
    unsigned char m_pad5;
    unsigned char m_pad6;
    unsigned char m_pad7;
    float m_maxFrictionTorque;
    int m_padding;

    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

// src: PC_PDB_2019 0x1419c8770
void hkpAngFrictionConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    int n = m_numFrictionAxes;
    infoOut.m_sizeOfSchemas += 48 * n;
    infoOut.m_numSolverResults += 2 * n;
    infoOut.m_numSolverElemTemps += 2 * n;
}
}   // namespace f4m_1419c8770

// @f4 0x1419c8790
namespace f4m_1419c8790 {
struct Stats_1419c8790
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c8790(void* unused, Stats_1419c8790* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8790

// @f4 0x1419c87a0
namespace f4m_1419c87a0 {
// src: PC_PDB_2019 0x1419c87a0
//
// Adds the angular-motor atom's schema contribution to the constraint info.

struct hkpConstraintInfo {
    unsigned char pad_0000[0x04];
    unsigned int m_uiMaxSchemaSize;     // +0x04
    unsigned int m_uiSchemaSize;        // +0x08
    unsigned int m_uiNumSolverResults;  // +0x0C
};

class hkpAngMotorConstraintAtom {
public:
    void addToConstraintInfo(hkpConstraintInfo& apInfo) const;
};

void hkpAngMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo& apInfo) const
{
    apInfo.m_uiMaxSchemaSize += 0x40;
    apInfo.m_uiSchemaSize += 2;
    apInfo.m_uiNumSolverResults += 2;
}
}   // namespace f4m_1419c87a0

// @f4 0x1419c87b0
namespace f4m_1419c87b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    uint8_t unknown000[0x4];
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct hkpBallSocketConstraintAtom
{
    uint8_t unknown000[0x10];
};

void FUN_1419c87b0(const hkpBallSocketConstraintAtom* object, hkpConstraintInfo& infoOut)
{
    infoOut.unknown004 += 0x90;
    infoOut.unknown008 += 3;
    infoOut.unknown00c += 3;
}
}   // namespace f4m_1419c87b0

// @f4 0x1419c87c0
namespace f4m_1419c87c0 {
struct Stats_1419c87c0
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c87c0(void* unused, Stats_1419c87c0* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c87c0

// @f4 0x1419c87d0
namespace f4m_1419c87d0 {
struct Stats_1419c87d0
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c87d0(void* unused, Stats_1419c87d0* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c87d0

// @f4 0x1419c87e0
namespace f4m_1419c87e0 {
// src: PC_PDB_2019 0x1419c87e0
// hkpDeformableAngConstraintAtom::addToConstraintInfo
// Adds the size and the solver counts of this constraint atom to the constraint info.

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;      // 0x00
    int m_sizeOfSchemas;        // 0x04
    int m_numSolverResults;     // 0x08
    int m_numSolverElemTemps;   // 0x0c
};

struct hkpDeformableAngConstraintAtom
{
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

void hkpDeformableAngConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    infoOut.m_sizeOfSchemas += 128;
    infoOut.m_numSolverResults += 3;
    infoOut.m_numSolverElemTemps += 3;
}
}   // namespace f4m_1419c87e0

// @f4 0x1419c87f0
namespace f4m_1419c87f0 {
// The counter block the update touches: three words at +0x04, +0x08 and +0x0c.
struct CounterBlock {
    int m_reserved;   // +0x00
    int m_a;          // +0x04
    int m_b;          // +0x08
    int m_c;          // +0x0c
};

// src: no development-build name is bound to this address
void FUN_1419c87f0(void* owner, CounterBlock* counters)
{
    counters->m_a += 128;
    counters->m_b += 3;
    counters->m_c += 3;
}
}   // namespace f4m_1419c87f0

// @f4 0x1419c8800
namespace f4m_1419c8800 {
struct Stats_1419c8800
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c8800(void* unused, Stats_1419c8800* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8800

// @f4 0x1419c8810
namespace f4m_1419c8810 {
// src: PC_PDB_2019 0x1419c8810

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;     // 0x00
    int m_sizeOfSchemas;       // 0x04
    int m_numSolverResults;    // 0x08
    int m_numSolverElemTemps;  // 0x0c
};

struct hkpLinMotorConstraintAtom
{
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;

    unsigned char m_unk000[2];             // 0x00
    bool m_isEnabled;                      // 0x02
    unsigned char m_motorAxis;             // 0x03
    short m_initializedOffset;             // 0x04
    short m_previousTargetPositionOffset;  // 0x06
    float m_targetPosition;                // 0x08
    void* m_motor;                         // 0x10
};

void hkpLinMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    infoOut.m_sizeOfSchemas += 0x40;
    infoOut.m_numSolverResults += 2;
    infoOut.m_numSolverElemTemps += 2;
}
}   // namespace f4m_1419c8810

// @f4 0x1419c8820
namespace f4m_1419c8820 {
struct Stats_1419c8820
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c8820(void* unused, Stats_1419c8820* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8820

// @f4 0x1419c8830
namespace f4m_1419c8830 {
struct Stats_1419c8830
{
    uint32_t unk00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
};

void FUN_1419c8830(void* unused, Stats_1419c8830* stats)
{
    stats->field04 += 0x50;
    stats->field08 += 2;
    stats->field0c += 2;
}
}   // namespace f4m_1419c8830

// @f4 0x1419c8840
namespace f4m_1419c8840 {
struct Stats_1419c8840
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c8840(void* unused, Stats_1419c8840* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8840

// @f4 0x1419c8850
namespace f4m_1419c8850 {
struct Stats_1419c8850
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c8850(void* unused, Stats_1419c8850* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8850

// @f4 0x1419c8860
namespace f4m_1419c8860 {
struct Stats_1419c8860
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c8860(void* unused, Stats_1419c8860* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8860

// @f4 0x1419c8870
namespace f4m_1419c8870 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    uint8_t unknown000[0x4];
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct hkpRagdollMotorConstraintAtom
{
    uint8_t unknown000[0x4];
};

void FUN_1419c8870(const hkpRagdollMotorConstraintAtom* object, hkpConstraintInfo& info)
{
    info.unknown004 += 0xc0;
    info.unknown008 += 6;
    info.unknown00c += 6;
}
}   // namespace f4m_1419c8870

// @f4 0x1419c8880
namespace f4m_1419c8880 {
struct Stats_1419c8880
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c8880(void* unused, Stats_1419c8880* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8880

// @f4 0x1419c8890
namespace f4m_1419c8890 {
struct Stats_1419c8890
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_1419c8890(void* unused, Stats_1419c8890* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8890

// @f4 0x1419c88a0
namespace f4m_1419c88a0 {
struct hkpConstraintInfo {
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

class hkpWheelFrictionConstraintAtom {
public:
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

// src: PC_PDB_2019 0x1419c88a0
void hkpWheelFrictionConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const {
    infoOut.m_sizeOfSchemas += 0x70;
    infoOut.m_numSolverElemTemps += 2;
}
}   // namespace f4m_1419c88a0

// @f4 0x1419c88b0
namespace f4m_1419c88b0 {
// src: PC_PDB_2019 0x1419c88b0
struct hkpConstraintAtom;
class hkpAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c88b0

// @f4 0x1419c88c0
namespace f4m_1419c88c0 {
// src: PC_PDB_2019 0x1419c88c0
struct hkpConstraintAtom;
class hkp3dAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkp3dAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c88c0

// @f4 0x1419c88d0
namespace f4m_1419c88d0 {
// src: PC_PDB_2019 0x1419c88d0
struct hkpConstraintAtom;
class hkpAngLimitConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngLimitConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c88d0

// @f4 0x1419c88e0
namespace f4m_1419c88e0 {
// src: PC_PDB_2019 0x1419c88e0
struct hkpConstraintAtom;
class hkpAngFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c88e0

// @f4 0x1419c88f0
namespace f4m_1419c88f0 {
// src: PC_PDB_2019 0x1419c88f0
struct hkpConstraintAtom;
class hkpBallSocketConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpBallSocketConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c88f0

// @f4 0x1419c8900
namespace f4m_1419c8900 {
// src: PC_PDB_2019 0x1419c8900
struct hkpConstraintAtom;
class hkpAngMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x28);
}
}   // namespace f4m_1419c8900

// @f4 0x1419c8910
namespace f4m_1419c8910 {
struct Obj_1419c8910
{
    char pad[16];
    char f;
};

void* FUN_1419c8910(Obj_1419c8910* p)
{
    return &p->f;
}
}   // namespace f4m_1419c8910

// @f4 0x1419c8920
namespace f4m_1419c8920 {
// src: PC_PDB_2019 0x1419c8920
struct hkpConstraintAtom;
class hkpCogWheelConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpCogWheelConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c8920

// @f4 0x1419c8930
namespace f4m_1419c8930 {
struct Obj_1419c8930
{
    char pad[32];
    char f;
};

void* FUN_1419c8930(Obj_1419c8930* p)
{
    return &p->f;
}
}   // namespace f4m_1419c8930

// @f4 0x1419c8940
namespace f4m_1419c8940 {
// src: PC_PDB_2019 0x1419c8940
struct hkpConstraintAtom;
class hkpDeformableAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpDeformableAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x60);
}
}   // namespace f4m_1419c8940

// @f4 0x1419c8950
namespace f4m_1419c8950 {
struct Obj_1419c8950
{
    char pad[96];
    char f;
};

void* FUN_1419c8950(Obj_1419c8950* p)
{
    return &p->f;
}
}   // namespace f4m_1419c8950

// @f4 0x1419c8960
namespace f4m_1419c8960 {
// src: PC_PDB_2019 0x1419c8960
struct hkpConstraintAtom;
class hkpLinFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c8960

// @f4 0x1419c8970
namespace f4m_1419c8970 {
// src: PC_PDB_2019 0x1419c8970
struct hkpConstraintAtom;
class hkpLinSoftConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinSoftConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c8970

// @f4 0x1419c8980
namespace f4m_1419c8980 {
// src: PC_PDB_2019 0x1419c8980
struct hkpConstraintAtom;
class hkpLinMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x18);
}
}   // namespace f4m_1419c8980

// @f4 0x1419c8990
namespace f4m_1419c8990 {
// src: PC_PDB_2019 0x1419c8990
struct hkpConstraintAtom;
class hkpRackAndPinionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpRackAndPinionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c8990

// @f4 0x1419c89a0
namespace f4m_1419c89a0 {
// src: PC_PDB_2019 0x1419c89a0
struct hkpConstraintAtom;
class hkpPulleyConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpPulleyConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x40);
}
}   // namespace f4m_1419c89a0

// @f4 0x1419c89b0
namespace f4m_1419c89b0 {
// Returns a pointer to the member located at offset 0x10 of the object.
void* FUN_1419c89b0(void* pThis) {
    return static_cast<char*>(pThis) + 0x10;
}
}   // namespace f4m_1419c89b0

// @f4 0x1419c89c0
namespace f4m_1419c89c0 {
// src: PC_PDB_2019 0x1419c89c0
struct hkpConstraintAtom;
class hkpRagdollMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpRagdollMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x60);
}
}   // namespace f4m_1419c89c0

// @f4 0x1419c89d0
namespace f4m_1419c89d0 {
// Object whose data member begins at byte offset 0x70.
struct Container {
    char prefix[0x70];
    int value;
};

// Returns the address of the value member held by the container.
int* FUN_1419c89d0(Container* container) {
    return &container->value;
}
}   // namespace f4m_1419c89d0

// @f4 0x1419c89e0
namespace f4m_1419c89e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};


void* FUN_1419c89e0(Object* apArg1)
{
    return &apArg1->m90;
}
}   // namespace f4m_1419c89e0

// @f4 0x1419c89f0
namespace f4m_1419c89f0 {
// FUN_1419c89f0: returns a pointer to the object's data at offset 0x30.
void* FUN_1419c89f0(void* object)
{
    return (char*)object + 0x30;
}
}   // namespace f4m_1419c89f0

// @f4 0x1419c8a00
namespace f4m_1419c8a00 {
// src: PC_PDB_2019 0x1419c8a00
struct hkpConstraintAtom;
class hkpSetupStabilizationAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpSetupStabilizationAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c8a00

// @f4 0x1419c8a10
namespace f4m_1419c8a10 {
// Returns a pointer to the member at offset 0xC of the supplied object.
void* FUN_1419c8a10(void* a1) {
    return (char*)a1 + 0xC;
}
}   // namespace f4m_1419c8a10

// @f4 0x1419c8a20
namespace f4m_1419c8a20 {
// src: PC_PDB_2019 0x1419c8a20
struct hkpConstraintAtom;
class hkpTwistLimitConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpTwistLimitConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20);
}
}   // namespace f4m_1419c8a20

// @f4 0x1419c8a30
namespace f4m_1419c8a30 {
// src: PC_PDB_2019 0x1419c8a30
struct hkpConstraintAtom;
class hkpWheelFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpWheelFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x30);
}
}   // namespace f4m_1419c8a30

// @f4 0x1419c8a40
namespace f4m_1419c8a40 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int FUN_1419c8a40()
{
    return 3;
}
}   // namespace f4m_1419c8a40

// @f4 0x1419c8a50
namespace f4m_1419c8a50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
};


extern unsigned char DAT_142decb58[];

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

void* FUN_1419c8a50(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142decb58;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    apArg1->m18 = apArg2;
    return apArg1;
}
}   // namespace f4m_1419c8a50

// @f4 0x1419c8ab0
namespace f4m_1419c8ab0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1419c8290(ConstructedObject* object);

extern const char DAT_142decb58;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1419c8ab0(ConstructedObject* object)
{
    FUN_1419c8290(object);
    object->vtable = &DAT_142decb58;
    return object;
}
}   // namespace f4m_1419c8ab0

// @f4 0x1419c8ae0
namespace f4m_1419c8ae0 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_1419c8ae0();
};

void* Unk142596440::FUN_1419c8ae0() {
    return unk18;
}
}   // namespace f4m_1419c8ae0

// @f4 0x1419c8af0
namespace f4m_1419c8af0 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_1419c8af0();
};

void* Unk142596440::FUN_1419c8af0() {
    return unk18;
}
}   // namespace f4m_1419c8af0

// @f4 0x1419c8b00
namespace f4m_1419c8b00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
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


void FUN_1419c8b00(Object* apArg1)
{
    apArg1->m18->vf5();
}
}   // namespace f4m_1419c8b00

// @f4 0x1419c8b20
namespace f4m_1419c8b20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
};


void* FUN_1419c8b20(Object* apArg1, void* apArg2)
{
    apArg1->m18->vf6(apArg2);
    return apArg2;
}
}   // namespace f4m_1419c8b20

// @f4 0x1419c8b50
namespace f4m_1419c8b50 {
// src: PC_PDB_2019 0x1419c8b50

class hkBool
{
public:
    char m_bool;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_referenceCount;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    struct RuntimeInfo
    {
        int m_sizeOfExternalRuntime;
        int m_numSolverResults;
    };

    // The engine's virtual order is fixed ABI: getRuntimeInfo is slot 18 (vtable + 0x90).
    // The hierarchy's engine header is not part of the shared include set, so the slots this
    // translation unit needs are declared here in order.
    virtual void m_vtableSlot01();
    virtual void m_vtableSlot02();
    virtual void m_vtableSlot03();
    virtual void m_vtableSlot04();
    virtual void m_vtableSlot05();
    virtual void m_vtableSlot06();
    virtual void m_vtableSlot07();
    virtual void m_vtableSlot08();
    virtual void m_vtableSlot09();
    virtual void m_vtableSlot10();
    virtual void m_vtableSlot11();
    virtual void m_vtableSlot12();
    virtual void m_vtableSlot13();
    virtual void m_vtableSlot14();
    virtual void m_vtableSlot15();
    virtual void m_vtableSlot16();
    virtual void m_vtableSlot17();
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;

    unsigned int m_userData;
};

template <typename T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }

    T* m_pntr;
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;

private:
    hkRefPtr<hkpConstraintData> m_constraintData;
};

void hkpWrappedConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const
{
    m_constraintData->getRuntimeInfo(wantRuntime, infoOut);
}
}   // namespace f4m_1419c8b50

// @f4 0x1419c8b70
namespace f4m_1419c8b70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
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
};


void FUN_1419c8b70(Object* apArg1)
{
    apArg1->m18->vf19();
}
}   // namespace f4m_1419c8b70

// @f4 0x1419c8b90
namespace f4m_1419c8b90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hkpWrappedConstraintData;

struct hkpWrappedConstraintData
{
    void SetWrappedConstraintData(void* apData);
    uint8_t pad0[0x18];
    void* m18; // +0x18
};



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

// src: PC_PDB_2019 0x1419c8b90
void hkpWrappedConstraintData::SetWrappedConstraintData(void* apData)
{
    if (apData != 0)
    {
        HkAddReference(apData);
    }
    if (this->m18 != 0)
    {
        HkRemoveReference(this->m18);
    }
    if (apData != 0)
    {
        HkAddReference(apData);
    }
    if (this->m18 != 0)
    {
        HkRemoveReference(this->m18);
    }
    this->m18 = apData;
}
}   // namespace f4m_1419c8b90

// @f4 0x1419c8ca0
namespace f4m_1419c8ca0 {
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

void FUN_1419c8ca0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419c8ca0

// @f4 0x1419c8cf0
namespace f4m_1419c8cf0 {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x1419c8cf0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Heap_1419c8cf0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router_1419c8cf0 {
    uint64_t f0[11];
    Heap_1419c8cf0* m_heap;
};

struct hkRefObj_1419c8cf0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1419c8cf0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper_1419c8cf0 {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    uint64_t f_pre0;
    const hkRefObj_1419c8cf0* m_nameReg;

    void* FUN_1419c8cf0(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &DAT_142c4a7c0;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 32 : m_memSizeAndFlags;
            Router_1419c8cf0* r = reinterpret_cast<Router_1419c8cf0*>(TlsGetValue(DAT_145b02960));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call_1419c8cf0(Wrapper_1419c8cf0* w, uint32_t flags) {
    return w->FUN_1419c8cf0(flags);
}
}   // namespace f4m_1419c8cf0

// @f4 0x1419c8da0
namespace f4m_1419c8da0 {
extern uint8_t DAT_142decc38[];

uint64_t * FUN_1419c8da0(uint64_t *argument1,uint32_t *argument2,uint32_t *argument3,uint32_t argument4)
{
  uint32_t value1;

  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142decc38);
  *(uint32_t *)(argument1 + 2) = *argument2;
  value1 = *argument3;
  *(uint32_t *)(argument1 + 3) = argument4;
  *(uint32_t *)((int64_t)argument1 + 0x14) = value1;
  *(bool *)((int64_t)argument1 + 0x1c) =
       *(char *)((int64_t)argument1 + 0x11) != *(char *)((int64_t)argument1 + 0x15);
  return argument1;
}
}   // namespace f4m_1419c8da0

// @f4 0x1419c8de0
namespace f4m_1419c8de0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_1419c8de0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419c8de0
