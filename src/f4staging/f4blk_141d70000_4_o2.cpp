// src/f4staging/f4blk_141d70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "havok_base.h"
#include <new>

// @f4 0x141d74010
namespace f4m_141d74010 {
struct hknpBodyId
{
    uint32_t m_serialAndIndex;

    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    int32_t getIndex() const { return static_cast<int32_t>(m_serialAndIndex); }
};

struct hknpThreadSafetyCheck
{
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess
    {
        hknpThreadSafetyCheck& m_check;
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
    };
};

struct hknpBody
{
    uint64_t unk00[8];
    uint8_t m_flags;
    uint8_t unk41[0x4f];
};

struct hknpWorld
{
    enum RebuildCachesMode
    {
        kRebuildNone = 0
    };

    uint64_t unk00[4];
    hknpBody* m_bodies;
    uint32_t m_bodySize;
    uint32_t m_bodyCapacityAndFlags;
    uint8_t unk30[0x660];
    hknpThreadSafetyCheck m_threadSafety;

    void activateBody(hknpBodyId bodyId);

    int isBodyValid(hknpBodyId bodyId)
    {
        hknpThreadSafetyCheck::ReadAccess guard(m_threadSafety);
        return bodyId.isValid()
            && static_cast<uint32_t>(bodyId.getIndex()) < (m_bodyCapacityAndFlags & 0x3fffffff)
            && (m_bodies[bodyId.getIndex()].m_flags & 3) != 0;
    }
};

struct ActivateBody
{
    hknpWorld* world;
    int FUN_141d74010(hknpBodyId aBodyId) const;
};

// src: PC_PDB_2019 0x141d74010
int ActivateBody::FUN_141d74010(hknpBodyId aBodyId) const
{
    if (world->isBodyValid(aBodyId))
        world->activateBody(aBodyId);
    return 1;
}
}   // namespace f4m_141d74010

// @f4 0x141d740b0
namespace f4m_141d740b0 {
class hknpWorld;
class hkcdVertex;
class hkAabb;
struct hknpShapeType { enum Enum : int; };

template <class T> class hkSignal1 {
public:
    void fire(T flags);
};

class hknpShapeSignals {
public:
    hkSignal1<hkUint8> m_shapeMutated;
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode : int;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();

    hkUint32 shapeProperties;
    hkReal m_convexRadius;
    hkUint8 remainingShapeData[0x18];
};

template <class T> struct hkRelArray {
    hkUint16 m_size;
    hkUint16 m_offset;

    const T* begin() const {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape : public hknpShape {
public:
    hkRelArray<hkcdVertex> m_vertices;
};

class hknpScaledConvexShape : public hknpShape {
public:
    const hknpConvexShape* m_childShape;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

class hknpShapeUtil {
public:
    static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex* __restrict, int,
        hknpShape::ScaleMode, hkVector4f* __restrict, float* __restrict, hkVector4f* __restrict);
};

struct hknpApiCommand { hkUint8 commandHeader[0x10]; };
namespace DeferredPhysicsWorld {
    struct hknpBSScaleConvexShapeCommand : hknpApiCommand {
        hkVector4f m_scale;
        hkRefPtr<hknpScaledConvexShape> spScaledConvexShape;
        hknpShape::ScaleMode m_scaleMode;
        void executeCommand(hknpWorld*) const;
    };
}

// src: PC_PDB_2019 0x141d740b0
void DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand::executeCommand(hknpWorld*) const {
    hknpScaledConvexShape& shape = *spScaledConvexShape.val();
    const hknpConvexShape& child = *shape.m_childShape;
    // Q14: Bind the in/out radius and snapshot the mode before copying the scale.
    hkReal& radius = shape.m_convexRadius;
    const hknpShape::ScaleMode mode = m_scaleMode;

    shape.m_scale = m_scale;
    radius = child.m_convexRadius;
    hknpShapeUtil::calcScalingParameters(child.getType(), child.m_vertices.begin(),
        child.m_vertices.m_size, mode, &shape.m_scale, &radius, &shape.m_translation);

    hkVector4f scaleX;
    scaleX.setBroadcast<0>(shape.m_scale);
    shape.m_scale.setInt24W(scaleX.equal(shape.m_scale).allAreSet<hkVector4ComparisonMask::MASK_XYZ>());

    if (shape.getMutationSignals())
        shape.getMutationSignals()->m_shapeMutated.fire(3);
}
}   // namespace f4m_141d740b0

// @f4 0x141d746e0
namespace f4m_141d746e0 {
// Reader/writer lock: the writing thread and the lock count.  src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockValue;
};

// BSReadWriteLock::LockWrite (named after its bound neighbours TryLockWrite/UnlockWrite).
void FUN_141b109b0(BSReadWriteLock* lock);

// Visitor step: takes the write lock that sits at offset 0x6D8 of the visited object, and asks to keep going.
uint32_t FUN_141d746e0(void* visitor, char* object)
{
    FUN_141b109b0(reinterpret_cast<BSReadWriteLock*>(object + 0x6d8));
    return 1;
}
}   // namespace f4m_141d746e0

// @f4 0x141d74700
namespace f4m_141d74700 {
struct Member6d8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x6d8];
	Member6d8 k6d8;
};
void FUN_141b109b0(void* apThis);

int FUN_141d74700(Object* apThis)
{
	FUN_141b109b0(&apThis->k6d8);
	return 1;
}
}   // namespace f4m_141d74700

// @f4 0x141d74730
namespace f4m_141d74730 {
class BSReadWriteLock
{
public:
    void UnlockWrite();
};

union ReferenceWord
{
    long raw;
    struct
    {
        uint32_t count : 16;
        uint32_t memSize : 16;
    } bits;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject();

    union
    {
        long memSizeAndRefCount;
        struct
        {
            uint16_t refCount;
            uint16_t memSize;
        } halves;
    };

    void RemoveReference()
    {
        if (halves.memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = memSizeAndRefCount;
                ReferenceWord word;
                word.raw = oldValue;
                word.bits.count = word.bits.count - 1;
                newValue = word.raw;
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0)
                DeleteThisReferencedObject();
        }
    }
};

class LockedWorld : public hkReferencedObject
{
public:
    BSReadWriteLock& GetLock() { return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<uint8_t*>(this) + 0x6d8); }
};

struct WorldUnlocker
{
    int FUN_141d74730(LockedWorld* world);
};

int WorldUnlocker::FUN_141d74730(LockedWorld* world)
{
    world->GetLock().UnlockWrite();
    world->RemoveReference();
    return 1;
}
}   // namespace f4m_141d74730

// @f4 0x141d74790
namespace f4m_141d74790 {
struct BSReadWriteLock
{
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class Shared_141d74790
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

class Owner_141d74790 : public Shared_141d74790
{
public:
    char pad[0x6d8 - 0x10];
    BSReadWriteLock lock;           // 0x6d8

    int FUN_141d74790() throw();
};

int Owner_141d74790::FUN_141d74790() throw()
{
    lock.UnlockWrite();
    Release();
    return 1;
}
}   // namespace f4m_141d74790

// @f4 0x141d74a00
namespace f4m_141d74a00 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141d74a00: hash a 64-bit value with the supplied seed.
uint32_t FUN_141d74a00(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141d74a00

// @f4 0x141d74a20
namespace f4m_141d74a20 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_141d74a20(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141d74a20

// @f4 0x141d74a40
namespace f4m_141d74a40 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141d74a40(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141d74a40

// @f4 0x141d74a90
namespace f4m_141d74a90 {
// A qword array with its element count. The element data pointer is at offset 0
// and the count at offset 0x10; the layout follows from the search's accesses.
struct QwordArray {
    uint64_t* data;    // +0x00
    uint64_t unk08;    // +0x08
    uint32_t count;    // +0x10
};

// Returns the index of the first element equal to *value, or -1 if absent.
int FUN_141d74a90(QwordArray* array, uint64_t* value) {
    int found = -1;
    uint32_t i = 0;
    while (i < array->count && found == -1) {
        if (array->data[i] == *value) {
            found = static_cast<int>(i);
        }
        ++i;
    }
    return found;
}
}   // namespace f4m_141d74a90

// @f4 0x141d74ae0
namespace f4m_141d74ae0 {
void FUN_141d74bc0(void* self, void** value);

void FUN_141d74ae0(void* self, void* value)
{
    void* saved = value;
    FUN_141d74bc0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_141d74ae0

// @f4 0x141d74b00
namespace f4m_141d74b00 {
void FUN_141d74cd0(void* self, void** value);

void FUN_141d74b00(void* self, void* value)
{
    void* saved = value;
    FUN_141d74cd0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_141d74b00

// @f4 0x141d74b20
namespace f4m_141d74b20 {
extern "C" void FUN_141b109b0(void* sub);
struct _141d74b20_Entry {
    uint8_t* key;
    _141d74b20_Entry* next;
};

struct _141d74b20_Iter {
    _141d74b20_Entry* cur;
    _141d74b20_Entry* end;

    _141d74b20_Iter(_141d74b20_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141d74b20_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _141d74b20_Entry* entries;

    _141d74b20_Iter Begin() const {
        return _141d74b20_Iter(entries, cap);
    }

    _141d74b20_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x141d74b20
void _141d74b20_TraverseEntries(_141d74b20_Table* table) {
    _141d74b20_Iter it = table->Begin();
    _141d74b20_Entry* end = table->End();
    while (it.cur != end) {
        FUN_141b109b0(it.cur->key + 0x6d8);
        it.Advance();
    }
}
}   // namespace f4m_141d74b20

// @f4 0x141d74bc0
namespace f4m_141d74bc0 {
struct hknpBodyId { int m_value; };
struct ScatterEntry { hknpBodyId value; int reserved; uint64_t key; };
struct ScatterTable {
    char reserved0[4];
    uint32_t entryCount;
    char reserved1[0x20 - 8];
    ScatterEntry* pTable;
};
// src: Havok Content Tools 2012.1.0
struct hknpThreadSafetyCheck {
    void acquireReadAccess();  // 0x1414b2500
    void releaseReadAccess();  // 0x1414b2640
};
// src: Havok Content Tools 2012.1.0
struct hknpBody { char reserved0[0x40]; uint8_t flags; char reserved1[0x90 - 0x41]; };
// src: Havok Content Tools 2012.1.0
struct hknpWorld {
    char reserved0[0x20];
    hknpBody* bodies;
    char reserved1[4];
    uint32_t numBodies;
    char reserved2[0x690 - 0x30];
    hknpThreadSafetyCheck threadSafetyCheck;
    void activateBody(hknpBodyId id);  // 0x1414c08d0
};
struct ForEachFunctor { hknpWorld** world; };
struct CheckPtr { hknpThreadSafetyCheck* p; };

// src: PC_PDB_2019 0x141d74bc0
void FUN_141d74bc0(const ScatterTable* table, const ForEachFunctor& functor)
{
    ScatterEntry* const base = table->pTable;
    ScatterEntry* entry = 0;
    ScatterEntry* end = 0;
    if (base) {
        end = base + table->entryCount;
        entry = base;
        while (entry < end ? entry->key == 0 : false)
            ++entry;
    }
    ScatterEntry* loopEnd;
    if (table->pTable)
        loopEnd = base + table->entryCount;
    else
        loopEnd = 0;
    if (entry == loopEnd)
        return;

    do {
        hknpWorld** captured = functor.world;
        hknpBodyId id = entry->value;
        hknpWorld* world = *captured;
        CheckPtr check = {&world->threadSafetyCheck};
        check.p->acquireReadAccess();

        int activate;
        if (id.m_value != 0x7fffffff &&
            static_cast<uint32_t>(id.m_value) < (world->numBodies & 0x3fffffffu) &&
            (world->bodies[id.m_value].flags & 3))
            activate = true;
        else
            activate = false;

        check.p->releaseReadAccess();
        if (activate)
            (*captured)->activateBody(id);

        do {
            ++entry;
        } while (entry < end && entry->key == 0);
    } while (entry != loopEnd);
}
}   // namespace f4m_141d74bc0

// @f4 0x141d74cd0
namespace f4m_141d74cd0 {
// src: PC_PDB_2019 0x141d74cd0

// The game's reader/writer lock; only its unlock is called here.
class BSReadWriteLock
{
public:
	void UnlockWrite();

	long writerThread;  // 00
	long lockCount;     // 04
};

// The Havok world of the game: a reference-counted object that carries a lock at +0x6d8.
class hknpBSWorld_141d74cd0 : public hkReferencedObject
{
public:
	uint64_t unk010;
	uint64_t unk018;
	uint64_t unk020;
	uint64_t unk028;
	uint64_t unk030;
	uint64_t unk038;
	uint64_t unk040;
	uint64_t unk048;
	uint64_t unk050;
	uint64_t unk058;
	uint64_t unk060;
	uint64_t unk068;
	uint64_t unk070;
	uint64_t unk078;
	uint64_t unk080;
	uint64_t unk088;
	uint64_t unk090;
	uint64_t unk098;
	uint64_t unk0a0;
	uint64_t unk0a8;
	uint64_t unk0b0;
	uint64_t unk0b8;
	uint64_t unk0c0;
	uint64_t unk0c8;
	uint64_t unk0d0;
	uint64_t unk0d8;
	uint64_t unk0e0;
	uint64_t unk0e8;
	uint64_t unk0f0;
	uint64_t unk0f8;
	uint64_t unk100;
	uint64_t unk108;
	uint64_t unk110;
	uint64_t unk118;
	uint64_t unk120;
	uint64_t unk128;
	uint64_t unk130;
	uint64_t unk138;
	uint64_t unk140;
	uint64_t unk148;
	uint64_t unk150;
	uint64_t unk158;
	uint64_t unk160;
	uint64_t unk168;
	uint64_t unk170;
	uint64_t unk178;
	uint64_t unk180;
	uint64_t unk188;
	uint64_t unk190;
	uint64_t unk198;
	uint64_t unk1a0;
	uint64_t unk1a8;
	uint64_t unk1b0;
	uint64_t unk1b8;
	uint64_t unk1c0;
	uint64_t unk1c8;
	uint64_t unk1d0;
	uint64_t unk1d8;
	uint64_t unk1e0;
	uint64_t unk1e8;
	uint64_t unk1f0;
	uint64_t unk1f8;
	uint64_t unk200;
	uint64_t unk208;
	uint64_t unk210;
	uint64_t unk218;
	uint64_t unk220;
	uint64_t unk228;
	uint64_t unk230;
	uint64_t unk238;
	uint64_t unk240;
	uint64_t unk248;
	uint64_t unk250;
	uint64_t unk258;
	uint64_t unk260;
	uint64_t unk268;
	uint64_t unk270;
	uint64_t unk278;
	uint64_t unk280;
	uint64_t unk288;
	uint64_t unk290;
	uint64_t unk298;
	uint64_t unk2a0;
	uint64_t unk2a8;
	uint64_t unk2b0;
	uint64_t unk2b8;
	uint64_t unk2c0;
	uint64_t unk2c8;
	uint64_t unk2d0;
	uint64_t unk2d8;
	uint64_t unk2e0;
	uint64_t unk2e8;
	uint64_t unk2f0;
	uint64_t unk2f8;
	uint64_t unk300;
	uint64_t unk308;
	uint64_t unk310;
	uint64_t unk318;
	uint64_t unk320;
	uint64_t unk328;
	uint64_t unk330;
	uint64_t unk338;
	uint64_t unk340;
	uint64_t unk348;
	uint64_t unk350;
	uint64_t unk358;
	uint64_t unk360;
	uint64_t unk368;
	uint64_t unk370;
	uint64_t unk378;
	uint64_t unk380;
	uint64_t unk388;
	uint64_t unk390;
	uint64_t unk398;
	uint64_t unk3a0;
	uint64_t unk3a8;
	uint64_t unk3b0;
	uint64_t unk3b8;
	uint64_t unk3c0;
	uint64_t unk3c8;
	uint64_t unk3d0;
	uint64_t unk3d8;
	uint64_t unk3e0;
	uint64_t unk3e8;
	uint64_t unk3f0;
	uint64_t unk3f8;
	uint64_t unk400;
	uint64_t unk408;
	uint64_t unk410;
	uint64_t unk418;
	uint64_t unk420;
	uint64_t unk428;
	uint64_t unk430;
	uint64_t unk438;
	uint64_t unk440;
	uint64_t unk448;
	uint64_t unk450;
	uint64_t unk458;
	uint64_t unk460;
	uint64_t unk468;
	uint64_t unk470;
	uint64_t unk478;
	uint64_t unk480;
	uint64_t unk488;
	uint64_t unk490;
	uint64_t unk498;
	uint64_t unk4a0;
	uint64_t unk4a8;
	uint64_t unk4b0;
	uint64_t unk4b8;
	uint64_t unk4c0;
	uint64_t unk4c8;
	uint64_t unk4d0;
	uint64_t unk4d8;
	uint64_t unk4e0;
	uint64_t unk4e8;
	uint64_t unk4f0;
	uint64_t unk4f8;
	uint64_t unk500;
	uint64_t unk508;
	uint64_t unk510;
	uint64_t unk518;
	uint64_t unk520;
	uint64_t unk528;
	uint64_t unk530;
	uint64_t unk538;
	uint64_t unk540;
	uint64_t unk548;
	uint64_t unk550;
	uint64_t unk558;
	uint64_t unk560;
	uint64_t unk568;
	uint64_t unk570;
	uint64_t unk578;
	uint64_t unk580;
	uint64_t unk588;
	uint64_t unk590;
	uint64_t unk598;
	uint64_t unk5a0;
	uint64_t unk5a8;
	uint64_t unk5b0;
	uint64_t unk5b8;
	uint64_t unk5c0;
	uint64_t unk5c8;
	uint64_t unk5d0;
	uint64_t unk5d8;
	uint64_t unk5e0;
	uint64_t unk5e8;
	uint64_t unk5f0;
	uint64_t unk5f8;
	uint64_t unk600;
	uint64_t unk608;
	uint64_t unk610;
	uint64_t unk618;
	uint64_t unk620;
	uint64_t unk628;
	uint64_t unk630;
	uint64_t unk638;
	uint64_t unk640;
	uint64_t unk648;
	uint64_t unk650;
	uint64_t unk658;
	uint64_t unk660;
	uint64_t unk668;
	uint64_t unk670;
	uint64_t unk678;
	uint64_t unk680;
	uint64_t unk688;
	uint64_t unk690;
	uint64_t unk698;
	uint64_t unk6a0;
	uint64_t unk6a8;
	uint64_t unk6b0;
	uint64_t unk6b8;
	uint64_t unk6c0;
	uint64_t unk6c8;
	uint64_t unk6d0;
	BSReadWriteLock lock;  // 6d8
};

struct SetEntry_141d74cd0
{
	hknpBSWorld_141d74cd0* key;  // 00
	unsigned __int64 next;       // 08: zero when the slot is free
};

struct SetTable_141d74cd0
{
	static bool Skippable(const SetEntry_141d74cd0* p, const SetEntry_141d74cd0* e) { return p < e && p->next == 0; }

	unsigned int unk00;
	unsigned int size;  // 04
	unsigned __int64 unk08;
	unsigned __int64 unk10;
	unsigned __int64 unk18;
	SetEntry_141d74cd0* entries;  // 20

	void FUN_141d74cd0() const;
};

void SetTable_141d74cd0::FUN_141d74cd0() const
{
	SetEntry_141d74cd0* last = 0;
	SetEntry_141d74cd0* it = 0;
	SetEntry_141d74cd0* end = 0;
	if (entries) {
		end = entries + size;
		it = entries;
		while (Skippable(it, end))
			++it;
	}
	if (entries)
		last = entries + size;
	for (; it != last;) {
		hknpBSWorld_141d74cd0* world = it->key;
		world->lock.UnlockWrite();
		world->removeReference();
		do
			++it;
		while (it < end && it->next == 0);
	}
}
}   // namespace f4m_141d74cd0

// @f4 0x141d74da0
namespace f4m_141d74da0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A lock that many readers or one writer can hold.  src: RTTI; layout src: reasoned (8 bytes)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForWrite  // src: modding community (Buffout 4 PDB)
    void FUN_141b109b0();

    uint32_t writerThread;
    volatile int32_t lockValue;
};

// A physics world.  src: RTTI; layout src: reasoned (lock at +0x6d8)
class hknpBSWorld {
public:
    uint8_t pad000[0x6d8];
    BSReadWriteLock lock;
};

// A hash table: a set of physics worlds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class WorldSet {
public:
    struct Entry {
        hknpBSWorld* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<hknpBSWorld*,BSTScatterTableDefaultHashPolicy,BSTScatt  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_141d74da0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_dfcf8f7c4caefce714415872774ce214_>: write-locks each world (the lambda's type
// has no name in C++).
struct LockWorldsDfcf8f7c {
    BSContainer::ForEachResult operator()(hknpBSWorld* const& world)
    {
        world->lock.FUN_141b109b0();
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void WorldSet::FUN_141d74da0<LockWorldsDfcf8f7c>(LockWorldsDfcf8f7c& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_141d74da0

// @f4 0x141d74e40
namespace f4m_141d74e40 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_141d74e40(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141d74e40

// @f4 0x141d74f00
namespace f4m_141d74f00 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_141d74f00(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141d74f00

// @f4 0x141d74fc0
namespace f4m_141d74fc0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_141d74fc0(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141d74fc0
