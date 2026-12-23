// src/f4staging/f4blk_1414d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <algorithm>
#include <intrin.h>
#include <type_traits>

// @f4 0x1414d4080
namespace f4m_1414d4080 {
void FUN_141761710(void*, void*);

void* FUN_1414d4080(void* apArg1, void* apArg2)
{
    FUN_141761710(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_1414d4080

// @f4 0x1414d40a0
namespace f4m_1414d40a0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_pad0[2];
};

class hknpConstraintManager
{
public:
    class Iterator
    {
    public:
        Iterator(const hknpConstraintManager& manager) throw();

        const void* m_constraints;
        const unsigned int m_numConstraints;
        unsigned int m_index;
    };

    unsigned char m_storage[0x30];
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpConstraintManager::Iterator getConstraintIterator() const;

    unsigned char m_pad10[0x120 - 0x10];
    hknpConstraintManager m_constraintManager;
    unsigned char m_pad150[0x690 - 0x150];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

private:
    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ScopedReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

// src: PC_PDB_2019 0x1414d40a0
hknpConstraintManager::Iterator hknpWorld::getConstraintIterator() const
{
    ScopedReadAccess access(m_threadSafetyCheck);
    hknpConstraintManager::Iterator iterator(m_constraintManager);
    return iterator;
}
}   // namespace f4m_1414d40a0

// @f4 0x1414d40f0
namespace f4m_1414d40f0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1414d40f0()
{
    return 1;
}
}   // namespace f4m_1414d40f0

// @f4 0x1414d4100
namespace f4m_1414d4100 {
struct hknpContactSolverType
{
    enum Enum { kUnknown = 0 };
};

class hknpStreamContactSolver
{
public:
    virtual hknpContactSolverType::Enum getContactSolverType();
};

// src: PC_PDB_2019 0x1414d4100
hknpContactSolverType::Enum hknpStreamContactSolver::getContactSolverType()
{
    return hknpContactSolverType::kUnknown;
}
}   // namespace f4m_1414d4100

// @f4 0x1414d4110
namespace f4m_1414d4110 {
// Returns the bitmask of enabled functions for the event creator.
int FUN_1414d4110()
{
    return 0x40;
}
}   // namespace f4m_1414d4110

// @f4 0x1414d4120
namespace f4m_1414d4120 {
// src: PC_PDB_2019 0x1414d4120
class hknpConstraintForceExceededEventCreator
{
public:
    virtual int getEnabledFunctions();
};

int hknpConstraintForceExceededEventCreator::getEnabledFunctions()
{
    return 0x40;
}
}   // namespace f4m_1414d4120

// @f4 0x1414d4130
namespace f4m_1414d4130 {
// Returns the bitmask of enabled event functions.
int FUN_1414d4130()
{
	return 33;
}
}   // namespace f4m_1414d4130

// @f4 0x1414d4140
namespace f4m_1414d4140 {
// Returns the bitmask of enabled functions for this event creator.
int FUN_1414d4140()
{
    return 0x11;
}
}   // namespace f4m_1414d4140

// @f4 0x1414d4150
namespace f4m_1414d4150 {
// hknpModifier is the polymorphic base; its vtable pointer makes hknpRestitutionModifier 8 bytes.
class hknpModifier {
public:
    virtual int getModifierFlags() const;
};

class hknpRestitutionModifier : public hknpModifier {
public:
    // src: PC_PDB_2019 0x1414d4150
    virtual int getEnabledFunctions();
};

int hknpRestitutionModifier::getEnabledFunctions()
{
    return 11;
}
}   // namespace f4m_1414d4150

// @f4 0x1414d4160
namespace f4m_1414d4160 {
// Base modifier type occupying vtable slot 0.
class hknpModifier {
public:
    virtual ~hknpModifier() {}
};

// Modifier whose enabled-function mask is reported to the world.
class hknpMassChangerModifier : public hknpModifier {
public:
    virtual int getEnabledFunctions();
};

// src: PC_PDB_2019 0x1414d4160
int hknpMassChangerModifier::getEnabledFunctions()
{
    return 2;
}
}   // namespace f4m_1414d4160

// @f4 0x1414d4170
namespace f4m_1414d4170 {
class hknpModifier
{
public:
	virtual ~hknpModifier() {}
};

class hknpTriggerModifier : public hknpModifier
{
public:
	virtual int getEnabledFunctions();
};

// src: PC_PDB_2019 0x1414d4170
int hknpTriggerModifier::getEnabledFunctions()
{
	return 5;
}
}   // namespace f4m_1414d4170

// @f4 0x1414d4180
namespace f4m_1414d4180 {
// Returns the enabled modifier functions as a bitmask.
int FUN_1414d4180()
{
    return 15;
}
}   // namespace f4m_1414d4180

// @f4 0x1414d4190
namespace f4m_1414d4190 {
// hknpTriggerModifier virtual slot 1: returns the enabled-function bitmask.
int FUN_1414d4190()
{
    return 0x17;
}
}   // namespace f4m_1414d4190

// @f4 0x1414d41a0
namespace f4m_1414d41a0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpEventDispatcher;

class hknpWorld
{
public:
    hknpEventDispatcher* getEventDispatcher() const;

    char pad00[0x648];
    hknpEventDispatcher* m_eventDispatcher;     // 0x648
    char pad650[0x690 - 0x650];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414d41a0
hknpEventDispatcher* hknpWorld::getEventDispatcher() const
{
    ReadAccessGuard guard(m_threadSafetyCheck);
    return m_eventDispatcher;
}
}   // namespace f4m_1414d41a0

// @f4 0x1414d42b0
namespace f4m_1414d42b0 {
// The Havok string buffer.  src: PC_PDB_2019 (hkStringBuf), 144 bytes
class hkStringBuf {
public:
    hkStringBuf& operator=(const char* apString);

private:
    uint8_t m_string[144];      // +0x00
};

// The base every referenced Havok object derives from.  src: PC_PDB_2019
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint8_t m_pad008[8];        // +0x08
};

// src: PC_PDB_2019 (hkTask), 16 bytes
class hkTask : public hkReferencedObject {
public:
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const;
};

// The empty string literal the node attribute buffer is set to.
// src: PC_PDB_2019 0x142c4bb83 (pooled "")
extern "C" const char DAT_142c4bb83[];

// src: PC_PDB_2019 0x1414d42b0
//
// A task with no special name: the base name is "Unnamed" and, when the caller
// wants node attributes, they are cleared to the empty string.
void hkTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
{
    nameOut = "Unnamed";
    if (nodeAttributesOut != NULL)
        *nodeAttributesOut = DAT_142c4bb83;
}
}   // namespace f4m_1414d42b0

// @f4 0x1414d42f0
namespace f4m_1414d42f0 {
void FUN_14175bb70(void*, const char*);

void FUN_1414d42f0(void* apArg1, void* apArg2)
{
    FUN_14175bb70(apArg2, "Post Collide");
}
}   // namespace f4m_1414d42f0

// @f4 0x1414d4300
namespace f4m_1414d4300 {
void FUN_14175bb70(void*, const char*);

void FUN_1414d4300(void* apArg1, void* apArg2)
{
    FUN_14175bb70(apArg2, "Post Solve");
}
}   // namespace f4m_1414d4300

// @f4 0x1414d4310
namespace f4m_1414d4310 {
// src: PC_PDB_2019 0x1414d4310  hkArrayBase<unsigned int>::getSize
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace f4m_1414d4310

// @f4 0x1414d4320
namespace f4m_1414d4320 {
// src: PC_PDB_2019 0x1414d4320  hknpSpaceSplitter::getNumLinks
struct hknpSpaceSplitter
{
    uint8_t pad0[0x20];      // 0x00
    int numLinks;             // 0x20
    int getNumLinks() const;
};

int hknpSpaceSplitter::getNumLinks() const
{
    return numLinks;
}
}   // namespace f4m_1414d4320

// @f4 0x1414d4330
namespace f4m_1414d4330 {
// src: PC_PDB_2019 0x1414d4330  hkArrayBase<hkTaskGraph::TaskInfo>::FUN_1414d4330
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1414d4330() const;
};

int hkArrayBase::FUN_1414d4330() const
{
    return size;
}
}   // namespace f4m_1414d4330

// @f4 0x1414d4340
namespace f4m_1414d4340 {
// src: PC_PDB_2019 0x1414d4340  hkArrayBase<hknpDeactivatedIsland*>::FUN_1414d4340
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1414d4340() const;
};

int hkArrayBase::FUN_1414d4340() const
{
    return size;
}
}   // namespace f4m_1414d4340

// @f4 0x1414d4350
namespace f4m_1414d4350 {
// src: PC_PDB_2019 0x1414d4350  hkArrayBase<hknpDeactivationState>::FUN_1414d4350
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1414d4350() const;
};

int hkArrayBase::FUN_1414d4350() const
{
    return size;
}
}   // namespace f4m_1414d4350

// @f4 0x1414d4360
namespace f4m_1414d4360 {
// src: PC_PDB_2019 0x1414d4360  int hkArrayBase<hknpSolverData::ThreadData>::FUN_1414d4360() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1414d4360() const;
};

int hkArrayBase::FUN_1414d4360() const
{
    return size;
}
}   // namespace f4m_1414d4360

// @f4 0x1414d4370
namespace f4m_1414d4370 {
// src: PC_PDB_2019 0x1414d4370  int hkArrayBase<hkBlockStreamBase::Range>::FUN_1414d4370() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1414d4370() const;
};

int hkArrayBase::FUN_1414d4370() const
{
    return size;
}
}   // namespace f4m_1414d4370

// @f4 0x1414d4380
namespace f4m_1414d4380 {
// src: PC_PDB_2019 0x1414d4380  int hkArrayBase<hkBlockStreamBase::LinkedRange>::FUN_1414d4380() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1414d4380() const;
};

int hkArrayBase::FUN_1414d4380() const
{
    return size;
}
}   // namespace f4m_1414d4380

// @f4 0x1414d4390
namespace f4m_1414d4390 {
// src: PC_PDB_2019 0x1414d4390  
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1414d4390() const;
};

int hkArrayBase::FUN_1414d4390() const
{
    return size;
}
}   // namespace f4m_1414d4390

// @f4 0x1414d43a0
namespace f4m_1414d43a0 {
// src: PC_PDB_2019 0x1414d43a0  int hkArrayBase<hkBlockStreamBase::Range>::FUN_1414d43a0() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1414d43a0() const;
};

int hkArrayBase::FUN_1414d43a0() const
{
    return size;
}
}   // namespace f4m_1414d43a0

// @f4 0x1414d43b0
namespace f4m_1414d43b0 {
class hkTask
{
public:
    virtual void* getSpuElf();
};

// src: PC_PDB_2019 0x1414d43b0
void* hkTask::getSpuElf()
{
    return NULL;
}
}   // namespace f4m_1414d43b0

// @f4 0x1414d43c0
namespace f4m_1414d43c0 {
void* FUN_1414d43c0(void* value)
{
    return value;
}
}   // namespace f4m_1414d43c0

// @f4 0x1414d43d0
namespace f4m_1414d43d0 {
// src: reasoned; a 0x3e0-byte entry
struct Entry_1414d43d0 {
    char data[0x3e0];
};

// src: reasoned layout: entries start at +0x10
struct Table_1414d43d0 {
    char header[0x10];
    Entry_1414d43d0 entries[1];  // 10
};

// src: reasoned; address of entry i. Name unknown.
Entry_1414d43d0* FUN_1414d43d0(Table_1414d43d0* table, int i)
{
    return &table->entries[i];
}
}   // namespace f4m_1414d43d0

// @f4 0x1414d43f0
namespace f4m_1414d43f0 {
bool FUN_1414d43f0(const uint64_t* self)
{
    return (*self & 0xfffffffffffffffcULL) != 0;
}
}   // namespace f4m_1414d43f0

// @f4 0x1414d4400
namespace f4m_1414d4400 {
void FUN_1414d4400(__int64* destination, __int64 value)
{
    *destination = value;
}
}   // namespace f4m_1414d4400

// @f4 0x1414d4410
namespace f4m_1414d4410 {
// src: REASONED sets the result to the largest signed 32-bit value.
void SetSignedMaximum(int32_t* value) {
    *value = 2147483647;
}
}   // namespace f4m_1414d4410

// @f4 0x1414d4420
namespace f4m_1414d4420 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x20];
	unsigned char u20;
};

struct Arg1
{
	unsigned char u0;
};



Arg1* FUN_1414d4420(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = (unsigned char)apThis->u20;
	return apArg1;
}
}   // namespace f4m_1414d4420

// @f4 0x1414d4430
namespace f4m_1414d4430 {
// src: reasoned layout: a count at +8
struct Counted_1414d4430 {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result. Name unknown.
bool* FUN_1414d4430(const Counted_1414d4430* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace f4m_1414d4430

// @f4 0x1414d4440
namespace f4m_1414d4440 {
// src: reasoned layout: a count at +8
struct Counted_1414d4440 {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result (a second instantiation). Name unknown.
bool* FUN_1414d4440(const Counted_1414d4440* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace f4m_1414d4440

// @f4 0x1414d4450
namespace f4m_1414d4450 {
// src: reasoned - negated dword field test at 0xc
bool FUN_1414d4450(void* self)
{
    return !(*(int*)((char*)self + 0xc));
}
}   // namespace f4m_1414d4450

// @f4 0x1414d4460
namespace f4m_1414d4460 {
// src: reasoned layout: a flag in bit 2 of the byte at +0x16
struct Flags_1414d4460 {
    char unk00[0x16];
    unsigned char bit0 : 1;  // 16
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
};

// src: reasoned; true when bit 2 of the +0x16 byte is clear. Name unknown.
bool FUN_1414d4460(const Flags_1414d4460* flags)
{
    return !flags->bit2;
}
}   // namespace f4m_1414d4460

// @f4 0x1414d4470
namespace f4m_1414d4470 {
bool FUN_1414d4470(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x24) == 0x7fffffff;
}
}   // namespace f4m_1414d4470

// @f4 0x1414d4480
namespace f4m_1414d4480 {
bool FUN_1414d4480(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x1c) == 0x7fffffffu;
}
}   // namespace f4m_1414d4480

// @f4 0x1414d4490
namespace f4m_1414d4490 {
bool FUN_1414d4490(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x1c) == 0x7fffffffu;
}
}   // namespace f4m_1414d4490

// @f4 0x1414d44a0
namespace f4m_1414d44a0 {
// Whether the first lanes of the two vectors differ.
int32_t FUN_1414d44a0(const __m128* vector, const __m128* other) {
    return _mm_ucomineq_ss(*vector, *other);
}
}   // namespace f4m_1414d44a0

// @f4 0x1414d44c0
namespace f4m_1414d44c0 {
// src: reasoned - negated dword field test at 0x2c
bool FUN_1414d44c0(void* self)
{
    return !(*(int*)((char*)self + 0x2c));
}
}   // namespace f4m_1414d44c0

// @f4 0x1414d44d0
namespace f4m_1414d44d0 {
bool FUN_1414d44d0(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace f4m_1414d44d0

// @f4 0x1414d44e0
namespace f4m_1414d44e0 {
bool FUN_1414d44e0(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace f4m_1414d44e0

// @f4 0x1414d44f0
namespace f4m_1414d44f0 {
bool FUN_1414d44f0(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace f4m_1414d44f0

// @f4 0x1414d4500
namespace f4m_1414d4500 {
bool FUN_1414d4500(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0xc) != 0x7fffffffu;
}
}   // namespace f4m_1414d4500

// @f4 0x1414d4510
namespace f4m_1414d4510 {
bool FUN_1414d4510(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace f4m_1414d4510

// @f4 0x1414d4520
namespace f4m_1414d4520 {
int FUN_1414d4520(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1414d4520

// @f4 0x1414d4540
namespace f4m_1414d4540 {
int FUN_1414d4540(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1414d4540

// @f4 0x1414d4560
namespace f4m_1414d4560 {
int FUN_1414d4560(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1414d4560

// @f4 0x1414d4580
namespace f4m_1414d4580 {
uint32_t FUN_1414d4580(int64_t *argument1)
{
  uint32_t value1;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  *(uint32_t *)((int64_t)argument1 + 0xc) = value1;
  if (value1 < ((uint32_t *)argument1)[2]) {
    do {
      if (*(int *)((uint64_t)value1 * 0x38 + *argument1) != 0x7fffffff) {
        return value1;
      }
      value1 = value1 + 1;
      *(uint32_t *)((int64_t)argument1 + 0xc) = value1;
    } while (value1 < ((uint32_t *)argument1)[2]);
  }
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0x7fffffff;
  return value1;
}
}   // namespace f4m_1414d4580

// @f4 0x1414d45d0
namespace f4m_1414d45d0 {
// Whether none of the bits in a_mask are set in the flag byte, as a 32-bit 0 or 1.
int FUN_1414d45d0(const unsigned char* a_flags, unsigned char a_mask)
{
	return (*a_flags & a_mask) == 0;
}
}   // namespace f4m_1414d45d0

// @f4 0x1414d45e0
namespace f4m_1414d45e0 {
// src: reasoned; 1 when none of the mask bits are set in the 16-bit value. Name unknown.
int FUN_1414d45e0(const unsigned short* value, unsigned short mask)
{
    return (*value & mask) == 0;
}
}   // namespace f4m_1414d45e0

// @f4 0x1414d45f0
namespace f4m_1414d45f0 {
// src: reasoned; adds a set of bits to a flag byte.
void FUN_1414d45f0(uint8_t* flags, uint8_t bits)
{
    *flags |= bits;
}
}   // namespace f4m_1414d45f0

// @f4 0x1414d4600
namespace f4m_1414d4600 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
};
void FUN_1414d4600(UnknownRecord* record, unsigned char value)
{
    record->unk3e = value;
}
}   // namespace f4m_1414d4600

// @f4 0x1414d4610
namespace f4m_1414d4610 {
class hkCommand;
class hkOstream;

class hkSecondaryCommandDispatcher
{
public:
    virtual void print(hkCommand const& command, hkOstream& stream) const;
};

// src: PC_PDB_2019 0x1414d4610
void hkSecondaryCommandDispatcher::print(hkCommand const& command, hkOstream& stream) const
{
}
}   // namespace f4m_1414d4610

// @f4 0x1414d4620
namespace f4m_1414d4620 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void FUN_1414c4a80(void*, void*);

void FUN_1414d4620(Object* apArg1)
{
    FUN_1414c4a80(apArg1->m10, apArg1->m18);
}
}   // namespace f4m_1414d4620

// @f4 0x1414d4630
namespace f4m_1414d4630 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void FUN_1414c4f20(void*, void*);

void FUN_1414d4630(Object* apArg1)
{
    FUN_1414c4f20(apArg1->m10, apArg1->m18);
}
}   // namespace f4m_1414d4630

// @f4 0x1414d4640
namespace f4m_1414d4640 {
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};
extern hkMemoryAllocator DAT_14382a4d0;

struct Element { uint32_t value; };
struct ArrayStorage
{
    Element* data;
    int size;
    int capacityAndFlags;
};

void FUN_1414d4640(ArrayStorage& array, const Element& item)
{
    if (array.size == (array.capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, &array, sizeof(Element));
    }
    std::copy_n(&item, 1, array.data + array.size);
    ++array.size;
}
}   // namespace f4m_1414d4640

// @f4 0x1414d4690
namespace f4m_1414d4690 {
struct HavokAllocator;

struct BodyId
{
    uint32_t value;
};

struct BodyIdArray
{
    BodyId* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

extern HavokAllocator DAT_14382a4c8;

void FUN_1414d7200(HavokAllocator* allocator, BodyIdArray* array, uint32_t elementSize);

void FUN_1414d4690(BodyIdArray* array, const BodyId& id)
{
    const int32_t capacity = static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu);
    if (array->size == capacity)
        FUN_1414d7200(&DAT_14382a4c8, array, sizeof(BodyId));

    BodyId* entry = array->entries + array->size;
    if (entry)
        *entry = id;
    ++array->size;
}
}   // namespace f4m_1414d4690

// @f4 0x1414d4740
namespace f4m_1414d4740 {
// src: PC_PDB_2019 0x1414d4740  hknpBodyManager::removeSingleBodyFromPendingAddLists (Havok 2014.1, hknpBodyManager.cpp)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        enum ChangeFlags
        {
            ADD_ACTIVE = 1 << 0,
            ADD_INACTIVE = 1 << 2,
        };
        hknpBodyId m_bodyId;
        hkFlags<ChangeFlags, hkUint16> m_scheduledBodyFlags;
        int m_pendingAddIndex;
    };

protected:
    hkBool32 removeSingleBodyFromPendingAddLists(hknpBodyId bodyId);

public:

    hkUint8 m_pad0[0x88];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive;
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;
};

hkBool32 hknpBodyManager::removeSingleBodyFromPendingAddLists(hknpBodyId bodyId)
{
    int changeIndex = m_scheduledBodyChangeIndices[bodyId.value()];
    if (changeIndex == 0x7fffffff)
    {
        return 0;
    }
    ScheduledBodyChange& change = m_scheduledBodyChanges[changeIndex];
    if (!change.m_scheduledBodyFlags.anyIsSet(ScheduledBodyChange::ADD_ACTIVE | ScheduledBodyChange::ADD_INACTIVE))
    {
        return 0;
    }
    hkArray<hknpBodyId>& list = change.m_scheduledBodyFlags.anyIsSet(ScheduledBodyChange::ADD_ACTIVE) ? m_bodiesToAddAsActive : m_bodiesToAddAsInactive;
    int last = list.getSize() - 1;
    int index = change.m_pendingAddIndex;
    if (index != last)
    {
        hknpBodyId movedId = list[last];
        m_scheduledBodyChanges[m_scheduledBodyChangeIndices[movedId.value()]].m_pendingAddIndex = index;
        list[index] = movedId;
    }
    list.popBack();
    change.m_pendingAddIndex = 0x7fffffff;
    change.m_scheduledBodyFlags.clear(ScheduledBodyChange::ADD_ACTIVE | ScheduledBodyChange::ADD_INACTIVE);
    return 1;
}
}   // namespace f4m_1414d4740

// @f4 0x1414d4800
namespace f4m_1414d4800 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_1414d4800(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d4800

// @f4 0x1414d4860
namespace f4m_1414d4860 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_1414d4860(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d4860

// @f4 0x1414d48e0
namespace f4m_1414d48e0 {
struct ArrayStorage {
    void* data;
    unsigned size;
    unsigned capacity;
};

struct Sized {
    char pad0[8];
    ArrayStorage array;
};

extern char DAT_14382a4d0;
void FUN_1414d7140(int* result, void* table, ArrayStorage* array, int newCapacity, int elemSize);

void FUN_1414d48e0(Sized* self, int count) {
    if (count > (int)self->array.size) {
        int capacity = self->array.capacity & 0x3fffffff;
        ArrayStorage* array = &self->array;
        if (capacity < count) {
            int doubled = capacity * 2;
            int newCapacity = count < doubled ? doubled : count;
            int result;
            FUN_1414d7140(&result, &DAT_14382a4d0, array, newCapacity, 0x10);
        }
        array->size = count;
    }
}
}   // namespace f4m_1414d48e0

// @f4 0x1414d4960
namespace f4m_1414d4960 {
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

// src: reasoned name. The object is an intrusively reference-counted node: a 16-bit count
// packed next to a 16-bit flag word, released through its vtable when the count drops to zero.
class RefCountedObject {
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void Fn2();
    virtual void DeleteThis();

    union {
        volatile long m_refCountWord;
        struct {
            uint16_t m_refCount;
            uint16_t m_flags;
        } m_parts;
    };
};

// src: reasoned name. A single-owner handle that releases the object it used to point at.
class RefCountedHandle {
public:
    void FUN_1414d4960(RefCountedObject* object);

    RefCountedObject* m_ptr;
};

void RefCountedHandle::FUN_1414d4960(RefCountedObject* object)
{
    RefCountedObject* old = m_ptr;
    if (old && old != object && old->m_parts.m_flags != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = old->m_refCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&old->m_refCountWord, newValue, oldValue) != oldValue);
        if ((uint16_t)newValue == 0)
            old->DeleteThis();
    }
    m_ptr = object;
}
}   // namespace f4m_1414d4960

// @f4 0x1414d49d0
namespace f4m_1414d49d0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1414d49d0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1414d49d0

// @f4 0x1414d4a40
namespace f4m_1414d4a40 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1414d4a40(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1414d4a40

// @f4 0x1414d4ae0
namespace f4m_1414d4ae0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1414d4ae0(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1414d4ae0

// @f4 0x1414d4b40
namespace f4m_1414d4b40 {
namespace hkBlockStreamBase {
class LinkedRange { public:
 unsigned __int64 field00; unsigned field08; unsigned m_numElements; void* m_next; unsigned __int64 field18;
 LinkedRange():m_numElements(0),m_next(0){}
};
}
// src: PC_PDB_2019 0x1414d4b40
void FUN_1414d4b40(hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator>* self,int size){ self->setSize(size); }
}   // namespace f4m_1414d4b40

// @f4 0x1414d4bd0
namespace f4m_1414d4bd0 {
class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        __forceinline Range() { m_numElements = 0; }

        Block* m_startBlock;           // 00
        int m_startByteLocation;       // 08
        int m_numElements;             // 0C
    };

    __declspec(align(16)) class LinkedRange : public Range
    {
    public:
        __forceinline LinkedRange() { m_next = nullptr; }

        __forceinline void clearRange()
        {
            m_startBlock = nullptr;
            m_numElements = 0;
            m_next = nullptr;
        }

        LinkedRange* m_next;           // 10
    };
};

template <typename T>
class hknpGrid
{
public:
    void setSize(int size);

    hkArray<T, hkContainerHeapAllocator> m_entries;
};

// src: PC_PDB_2019 0x1414d4bd0
template <>
void hknpGrid<hkBlockStreamBase::LinkedRange>::setSize(int size)
{
    m_entries.setSize(size);
    for (int i = 0; i < m_entries.getSize(); i++)
    {
        m_entries[i].clearRange();
    }
}
}   // namespace f4m_1414d4bd0

// @f4 0x1414d4e00
namespace f4m_1414d4e00 {
// src: RTTI
class ActionManagerBase {
public:
    virtual ~ActionManagerBase();

protected:
    ActionManagerBase() : memSizeAndRefCount(0xffff0001u) {}

private:
    uint32_t memSizeAndRefCount; // src: reasoned from the packed reference-count initializer
};

// src: modding community
template <class T>
struct ActionArray {
    ActionArray() : data(0), size(0), capacityAndFlags(0x80000000u) {}

    T* data;
    int size;
    uint32_t capacityAndFlags;
};

// src: reasoned from the word array and bit count
struct ActionBitField {
    ActionBitField() : numBits(0) {}

    ActionArray<uint32_t> words;
    int numBits;

    void FUN_140fa0db0(int start, int size, int fillValue) throw();
};

class hknpActionManager;
class hknpAction; // src: RTTI
struct hknpStepInput; // src: RTTI
class hkVector4f; // src: RTTI
struct hknpBodyId; // src: RTTI

// src: RTTI and the signal slot names
namespace FUN_1414d5db0 { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace FUN_1414d5ed0 { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace FUN_1414d5d20 { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace FUN_1414d5e40 { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }

// src: reasoned from the world access and signal subscriptions
class hknpWorld {
public:
    struct Signal {
        void* slots;
        template <class Callback>
        void subscribe(hknpActionManager* listener, Callback callback, const char* name) throw();
    };

    struct BodyAccessLock {
        uintptr_t state;

        void FUN_1414b2500() throw();
        void FUN_1414b2640() throw();
    };

    std::aligned_storage<0x20, 8>::type worldBase;
    ActionArray<void> bodies;
    std::aligned_storage<0x480, 8>::type bodyAndSimulationState;
    struct Signals {
        FUN_1414d5d20::Signal worldSignal;
        FUN_1414d5e40::Signal vectorSignal;
        std::aligned_storage<0x28, 8>::type signalState;
        FUN_1414d5ed0::Signal bodySignal;
        std::aligned_storage<0x88, 8>::type eventSignals;
        FUN_1414d5db0::Signal stepSignal;
    };

    Signals signals;
    std::aligned_storage<0x110, 8>::type simulationState;
    BodyAccessLock bodyAccessLock;
};

// src: RTTI and the ActionManager signal slot name
class hknpActionManager : public ActionManagerBase {
public:
    explicit hknpActionManager(hknpWorld* world);
    virtual ~hknpActionManager();

    void DAT_1414d58a0(hknpWorld*, const hknpStepInput&);
    void FUN_1414d58b0(hknpWorld*, hknpBodyId);
    void DAT_1414d5950(hknpWorld*);
    void DAT_1414d5960(hknpWorld*, const hkVector4f&);

private:
    hknpWorld* world;
    ActionArray<hknpAction*> actions;
    ActionBitField bodyFlags;
    struct ExecutionState {
        ExecutionState() : actionState(0), stepState(0) {}
        void* actionState;
        void* stepState;
    };

    ExecutionState executionState;
};



struct ScopedReadAccess {
    hknpWorld::BodyAccessLock* lock;
    ScopedReadAccess(hknpWorld::BodyAccessLock* l) : lock(l) { lock->FUN_1414b2500(); }
    ~ScopedReadAccess() { lock->FUN_1414b2640(); }
};

hknpActionManager::hknpActionManager(hknpWorld* world)
    : world(world)
{
    hknpWorld* bodyWorld = this->world;
    int bodyCapacity;
    {
        ScopedReadAccess guard(&bodyWorld->bodyAccessLock);
        bodyCapacity = static_cast<int>(bodyWorld->bodies.capacityAndFlags & 0x3fffffffu);
    }
    bodyFlags.FUN_140fa0db0(0, bodyCapacity, 0);
    hknpWorld::Signals& signals = this->world->signals;
    signals.stepSignal.subscribe(this, &hknpActionManager::DAT_1414d58a0, "ActionManager");
    signals.bodySignal.subscribe(this, &hknpActionManager::FUN_1414d58b0, "ActionManager");
    signals.worldSignal.subscribe(this, &hknpActionManager::DAT_1414d5950, "ActionManager");
    signals.vectorSignal.subscribe(this, &hknpActionManager::DAT_1414d5960, "ActionManager");
}
}   // namespace f4m_1414d4e00
