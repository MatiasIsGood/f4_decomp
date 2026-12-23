// src/f4staging/f4blk_140630000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14063e400
namespace f4m_14063e400 {
uint64_t FUN_141d7f810(uint64_t);
uint64_t FUN_141d8f4c0(uint64_t);

uint32_t FUN_14063e400(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = FUN_141d7f810(arg2);
    const uint64_t callResult2 = FUN_141d8f4c0(callResult1);
    *reinterpret_cast<uint32_t*>(value1) = (*reinterpret_cast<const uint32_t*>(value1) + static_cast<uint32_t>(callResult2));
    return 0;
}
}   // namespace f4m_14063e400

// @f4 0x14063e440
namespace f4m_14063e440 {
struct Info_14063e440
{
	char pad00[0x40];
	uint32_t flags;             // 0x40
};

struct Counts_14063e440
{
	uint32_t a;     // 0x0
	uint32_t b;     // 0x4
	uint32_t c;     // 0x8
};

struct Obj_14063e440;
Info_14063e440* FUN_141d7f660(Obj_14063e440* obj);
int* FUN_141d7f7c0(Obj_14063e440* obj, int* out);

struct Holder_14063e440
{
	Counts_14063e440* counts;
	int FUN_14063e440(Obj_14063e440* obj);
};

int Holder_14063e440::FUN_14063e440(Obj_14063e440* obj)
{
	int value;
	if (*FUN_141d7f7c0(obj, &value) != 0x7fffffff) {
		Info_14063e440* info = FUN_141d7f660(obj);
		if (info) {
			uint32_t flags = info->flags;
			if (flags & 1)
				++counts->c;
			else if (flags & 4)
				++counts->b;
			else
				++counts->a;
		}
	}
	return 0;
}
}   // namespace f4m_14063e440

// @f4 0x14063e4d0
namespace f4m_14063e4d0 {
float FUN_141d803e0(uint64_t);

uint32_t FUN_14063e4d0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        if (!(value91 == 0)) {
            const uint8_t value181 = *reinterpret_cast<const uint8_t*>(value91 + 0x108);
            if (!((value181 & 1) != 0)) {
                const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1);
                const float callResult381 = FUN_141d803e0(arg2);
                const float value431 = *reinterpret_cast<const float*>(value321);
                *reinterpret_cast<float*>(value321) = (callResult381 + value431);
            }
        }
    }
    return 0;
}
}   // namespace f4m_14063e4d0

// @f4 0x14063eb00
namespace f4m_14063eb00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14063eb00(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14063eb00

// @f4 0x14063eb80
namespace f4m_14063eb80 {
extern char* DAT_1438ccfd8;
void FUN_140006840(void* registry, void* item, uint32_t value);

struct ItemRegisterVisitor14063eb80 {
    uint32_t value;

    bool operator()(void* const& item) const;
};

// src: reasoned name (visitor: registers each non-null item with the global registry; never stops the walk)
bool ItemRegisterVisitor14063eb80::operator()(void* const& item) const
{
    if (item)
        FUN_140006840(DAT_1438ccfd8 + 0x200, item, value);
    return false;
}
}   // namespace f4m_14063eb80

// @f4 0x14063ec10
namespace f4m_14063ec10 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_14063ec10(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14063ec10

// @f4 0x14063ec60
namespace f4m_14063ec60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14063ec60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14063ec60

// @f4 0x14063ece0
namespace f4m_14063ece0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14063ece0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14063ece0

// @f4 0x14063ed00
namespace f4m_14063ed00 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14063ed00(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14063ed00

// @f4 0x14063ed30
namespace f4m_14063ed30 {
struct hknpBodyId_14063ed30
{
    enum { INVALID = 0x7fffffff };
    bool isValid() const { return m_value != INVALID; }
    uint32_t m_value;
};

class hknpThreadSafetyCheck_14063ed30
{
public:
    // acquireReadAccess
    void FUN_1414b2500() throw();
    // releaseReadAccess
    void FUN_1414b2640() throw();
};

namespace hknpBodyManager_14063ed30
{
struct PropertyBuffer_14063ed30
{
    char pad00[8];
    uint32_t* m_occupancy;          // 0x08
    char pad10[8];
    uint32_t m_numEntries;          // 0x18
    char pad1c[4];
    char* m_data;                   // 0x20

    bool isOccupied(uint32_t id) const { return (m_occupancy[(int)id >> 5] >> (id & 0x1f)) & 1; }
};
}

template <class K> struct hkMapOperations_14063ed30 {};

template <class K, class V, class Ops>
class hkMapBase_14063ed30
{
public:
    // getWithDefault
    V FUN_1416e6080(K key, V def) const throw();
    void* m_elem;
    uint32_t m_numElems;
    uint32_t m_hashMod;
};

class hknpBSWorld_14063ed30
{
public:
    char pad000[0x58];
    hkMapBase_14063ed30<unsigned short, hknpBodyManager_14063ed30::PropertyBuffer_14063ed30*, hkMapOperations_14063ed30<unsigned short> > m_propertyMap;   // 0x58
    char pad068[0x690 - 0x68];
    mutable hknpThreadSafetyCheck_14063ed30 m_threadSafetyCheck;      // 0x690

    struct ReadLock_14063ed30
    {
        ReadLock_14063ed30(hknpThreadSafetyCheck_14063ed30& c) : m_check(c) { m_check.FUN_1414b2500(); }
        ~ReadLock_14063ed30() { m_check.FUN_1414b2640(); }
        hknpThreadSafetyCheck_14063ed30& m_check;
    };
    template <class T>
    __forceinline T* getProp(hknpBodyId_14063ed30 id, unsigned short key) const
    {
        hknpBodyManager_14063ed30::PropertyBuffer_14063ed30* buffer = m_propertyMap.FUN_1416e6080(key, 0);
        if (buffer && buffer->m_numEntries > id.m_value && buffer->isOccupied(id.m_value))
            return (T*)buffer->m_data + id.m_value;
        return 0;
    }
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId_14063ed30 id, unsigned short key) const
    {
        ReadLock_14063ed30 lock(m_threadSafetyCheck);
        return getProp<T>(id, key);
    }
};

class bhkPhysicsSystem_14063ed30
{
public:
    const hknpBSWorld_14063ed30* FUN_141d83de0() const throw();   // getWorld
};

template <class T>
class NiPointer_14063ed30 { public: T* m_pObject; };

class bhkNPCollisionObject_14063ed30
{
public:
    bool FUN_14063ed30(unsigned short key, unsigned int& arPropOut) const;
    hknpBodyId_14063ed30 FUN_141d7f7c0() const throw();   // GetBodyId

    char pad00[0x20];
    NiPointer_14063ed30<bhkPhysicsSystem_14063ed30> spSystem;       // 0x20
    uint32_t uiSystemBodyIdx;                   // 0x28
};

// addr: 0x14063ed30
// src: public symbol name, PC_PDB_2019 0x14063ed30
// bhkNPCollisionObject::GetProperty<unsigned int>(key, arPropOut)
bool bhkNPCollisionObject_14063ed30::FUN_14063ed30(unsigned short key, unsigned int& arPropOut) const
{
    uint32_t* prop = 0;
    hknpBodyId_14063ed30 bodyId = FUN_141d7f7c0();
    if (bodyId.isValid())
    {
        prop = spSystem.m_pObject->FUN_141d83de0()->getBodyProperty<uint32_t>(bodyId, key);
        if (prop)
            arPropOut = *prop;
    }
    return prop != 0;
}
}   // namespace f4m_14063ed30

// @f4 0x14063ee00
namespace f4m_14063ee00 {
struct hknpBodyId_14063ed30
{
    enum { INVALID = 0x7fffffff };
    bool isValid() const { return m_value != INVALID; }
    uint32_t m_value;
};

class hknpThreadSafetyCheck_14063ed30
{
public:
    // acquireReadAccess
    void FUN_1414b2500() throw();
    // releaseReadAccess
    void FUN_1414b2640() throw();
};

namespace hknpBodyManager_14063ed30
{
struct PropertyBuffer_14063ed30
{
    char pad00[8];
    uint32_t* m_occupancy;          // 0x08
    char pad10[8];
    uint32_t m_numEntries;          // 0x18
    char pad1c[4];
    char* m_data;                   // 0x20

    bool isOccupied(uint32_t id) const { return (m_occupancy[(int)id >> 5] >> (id & 0x1f)) & 1; }
};
}

template <class K> struct hkMapOperations_14063ed30 {};

template <class K, class V, class Ops>
class hkMapBase_14063ed30
{
public:
    // getWithDefault
    V FUN_1416e6080(K key, V def) const throw();
    void* m_elem;
    uint32_t m_numElems;
    uint32_t m_hashMod;
};

class hknpBSWorld_14063ed30
{
public:
    char pad000[0x58];
    hkMapBase_14063ed30<unsigned short, hknpBodyManager_14063ed30::PropertyBuffer_14063ed30*, hkMapOperations_14063ed30<unsigned short> > m_propertyMap;   // 0x58
    char pad068[0x690 - 0x68];
    mutable hknpThreadSafetyCheck_14063ed30 m_threadSafetyCheck;      // 0x690

    struct ReadLock_14063ed30
    {
        ReadLock_14063ed30(hknpThreadSafetyCheck_14063ed30& c) : m_check(c) { m_check.FUN_1414b2500(); }
        ~ReadLock_14063ed30() { m_check.FUN_1414b2640(); }
        hknpThreadSafetyCheck_14063ed30& m_check;
    };
    template <class T>
    __forceinline T* getProp(hknpBodyId_14063ed30 id, unsigned short key) const
    {
        hknpBodyManager_14063ed30::PropertyBuffer_14063ed30* buffer = m_propertyMap.FUN_1416e6080(key, 0);
        if (buffer && buffer->m_numEntries > id.m_value && buffer->isOccupied(id.m_value))
            return (T*)buffer->m_data + id.m_value;
        return 0;
    }
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId_14063ed30 id, unsigned short key) const
    {
        ReadLock_14063ed30 lock(m_threadSafetyCheck);
        return getProp<T>(id, key);
    }
};

class bhkPhysicsSystem_14063ed30
{
public:
    const hknpBSWorld_14063ed30* FUN_141d83de0() const throw();   // getWorld
};

template <class T>
class NiPointer_14063ed30 { public: T* m_pObject; };

class bhkNPCollisionObject_14063ed30
{
public:
    bool FUN_14063ee00(unsigned short key, unsigned int& arPropOut) const;
    hknpBodyId_14063ed30 FUN_141d7f7c0() const throw();   // GetBodyId

    char pad00[0x20];
    NiPointer_14063ed30<bhkPhysicsSystem_14063ed30> spSystem;       // 0x20
    uint32_t uiSystemBodyIdx;                   // 0x28
};

// addr: 0x14063ed30
// src: public symbol name, PC_PDB_2019 0x14063ed30
// bhkNPCollisionObject::GetProperty<unsigned int>(key, arPropOut)
bool bhkNPCollisionObject_14063ed30::FUN_14063ee00(unsigned short key, unsigned int& arPropOut) const
{
    uint32_t* prop = 0;
    hknpBodyId_14063ed30 bodyId = FUN_141d7f7c0();
    if (bodyId.isValid())
    {
        prop = spSystem.m_pObject->FUN_141d83de0()->getBodyProperty<uint32_t>(bodyId, key);
        if (prop)
            arPropOut = *prop;
    }
    return prop != 0;
}
}   // namespace f4m_14063ee00
