// src/f4staging/f4blk_1400d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x1400de070
namespace f4m_1400de070 {
struct StorageBlock
{
    uint8_t data[0xe00];
    StorageBlock* next;
};

struct Cursor
{
    const uint8_t* position;
    const StorageBlock* block;

    explicit Cursor(const uint8_t* end) : position(end), block(0) {}
    Cursor(const uint8_t* start, const StorageBlock* storage) : position(storage ? start : 0), block(storage) {}
};

struct SegmentedStorage
{
    void* allocator;
    StorageBlock* firstBlock;
    StorageBlock* writeBlock;
    StorageBlock* lastBlock;
    size_t size;
    uint8_t* end;
    uint8_t* begin;

    Cursor FUN_1400de070() const;
};


inline const uint8_t* EndPosition(const StorageBlock* lastBlock, const uint8_t* position)
{
    if (lastBlock && position >= lastBlock->data + sizeof(lastBlock->data) && lastBlock->next)
        position = lastBlock->next->data;
    return position;
}

Cursor SegmentedStorage::FUN_1400de070() const
{
    return begin == end ? Cursor(EndPosition(lastBlock, end)) : Cursor(begin, firstBlock);
}
}   // namespace f4m_1400de070

// @f4 0x1400de0e0
namespace f4m_1400de0e0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1400de0e0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1400de0e0

// @f4 0x1400de170
namespace f4m_1400de170 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1400de170(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1400de170

// @f4 0x1400de610
namespace f4m_1400de610 {
// addr: 0x1400de610
// src: reasoned name -- read-locked motion lookup by motion id

struct Motion_1400de610 {
    char pad[0x80];
};

struct MotionId_1400de610 {
    int32_t value;
};

struct ThreadSafetyCheck_1400de610 {
    char pad[1];
};

extern "C" {
void FUN_1414b2500(ThreadSafetyCheck_1400de610* check) throw();
void FUN_1414b2640(ThreadSafetyCheck_1400de610* check) throw();
}

struct ReadAccessGuard_1400de610 {
    ThreadSafetyCheck_1400de610& check;

    ReadAccessGuard_1400de610(ThreadSafetyCheck_1400de610& c) : check(c)
    {
        FUN_1414b2500(&check);
    }

    ~ReadAccessGuard_1400de610()
    {
        FUN_1414b2640(&check);
    }

private:
    ReadAccessGuard_1400de610& operator=(const ReadAccessGuard_1400de610&);
};

struct World_1400de610 {
    char pad000[0xe0];
    Motion_1400de610* motions;
    char pad0e8[0x690 - 0xe8];
    mutable ThreadSafetyCheck_1400de610 safetyCheck;

    const Motion_1400de610& FUN_1400de610(MotionId_1400de610 id) const;
};

const Motion_1400de610& World_1400de610::FUN_1400de610(MotionId_1400de610 id) const
{
    ReadAccessGuard_1400de610 guard(safetyCheck);
    return motions[id.value];
}
}   // namespace f4m_1400de610

// @f4 0x1400de700
namespace f4m_1400de700 {
struct ArrayAllocator;
extern ArrayAllocator DAT_14382a4d0;

struct ValueArray
{
    uint32_t* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

void FUN_1414d7200(ArrayAllocator* allocator, ValueArray* array, uint32_t elementSize);

void FUN_1400de700(ValueArray* array, const uint32_t& value)
{
    if (array->size == static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu))
        FUN_1414d7200(&DAT_14382a4d0, array, sizeof(value));

    new (array->entries + array->size) uint32_t(value);
    ++array->size;
}
}   // namespace f4m_1400de700

// @f4 0x1400de7f0
namespace f4m_1400de7f0 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	unsigned int u10;
};
extern void* DAT_142c4c1b8[];
void FUN_1401b2cf0(void* apThis);

Object* FUN_1400de7f0(Object* apThis)
{
	apThis->pVtable = DAT_142c4c1b8;
	FUN_1401b2cf0(&apThis->k8);
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_1400de7f0

// @f4 0x1400de830
namespace f4m_1400de830 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
void FUN_141b427e0(void* apThis);
extern void* DAT_142c4bf38[];

void FUN_1400de830(Object* apThis)
{
	FUN_141b427e0(&apThis->k8);
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_1400de830

// @f4 0x1400de860
namespace f4m_1400de860 {
struct RecordReader;

struct MarkerData
{
    void* vtable;
    void* name;
    uint8_t flags;
    uint8_t savedFlags;
    uint16_t markerType;
};

inline uint32_t RecordTag(char first, char second, char third, char fourth)
{
    return uint32_t(first) | (uint32_t(second) << 8) |
           (uint32_t(third) << 16) | (uint32_t(fourth) << 24);
}

uint32_t FUN_1401316e0(RecordReader* reader);
bool FUN_140131730(RecordReader* reader);
bool FUN_1401317f0(RecordReader* reader, void* output, uint32_t size);
void FUN_140159870(MarkerData* marker, RecordReader* reader);

bool FUN_1400de860(MarkerData* marker, RecordReader* reader)
{
    if (!reader || FUN_1401316e0(reader) != RecordTag('X', 'M', 'R', 'K') || !FUN_140131730(reader))
        return false;

    if (FUN_1401316e0(reader) == RecordTag('F', 'N', 'A', 'M'))
    {
        FUN_1401317f0(reader, &marker->flags, sizeof(marker->flags));
        marker->savedFlags = marker->flags;
        if (!FUN_140131730(reader))
            return false;
    }

    if (FUN_1401316e0(reader) != RecordTag('F', 'U', 'L', 'L'))
        return false;
    FUN_140159870(marker, reader);
    if (!FUN_140131730(reader) || FUN_1401316e0(reader) != RecordTag('T', 'N', 'A', 'M'))
        return false;
    FUN_1401317f0(reader, &marker->markerType, sizeof(marker->markerType));
    return true;
}
}   // namespace f4m_1400de860

// @f4 0x1400de950
namespace f4m_1400de950 {
class Object;
struct Arg1;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	char pad08[0x8];
	unsigned char u10;
	char pad11[0x1];
	unsigned short u12;
};

struct Arg1
{
	char pad00[0x10];
	unsigned char u10;
	char pad11[0x1];
	unsigned short u12;
};



void FUN_1400de950(Object* apThis, Arg1* apArg1)
{
	apThis->V6();
	apThis->u10 = (unsigned char)apArg1->u10;
	unsigned short v0 = apArg1->u12;
	apThis->u12 = (unsigned short)v0;
}
}   // namespace f4m_1400de950

// @f4 0x1400de990
namespace f4m_1400de990 {
bool FUN_140159810(void*, void*);

bool FUN_1400de990(void* apArg1, void* apArg2)
{
    bool result = FUN_140159810(apArg1, apArg2);
    if (result)
    {
        return true;
    }

    uint8_t flag1 = *(uint8_t*)((uint8_t*)apArg1 + 0x10);
    uint8_t flag2 = *(uint8_t*)((uint8_t*)apArg2 + 0x10);
    if (flag1 != flag2)
    {
        return true;
    }

    uint16_t type1 = *(uint16_t*)((uint8_t*)apArg1 + 0x12);
    uint16_t type2 = *(uint16_t*)((uint8_t*)apArg2 + 0x12);
    if (type1 != type2)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_1400de990

// @f4 0x1400de9e0
namespace f4m_1400de9e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void FUN_1400de9e0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_1400de9e0

// @f4 0x1400dea40
namespace f4m_1400dea40 {
struct Self1400dea40 {
    void* f000; void* f008;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x10
bool FUN_1400dea40(Self1400dea40* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace f4m_1400dea40

// @f4 0x1400dea50
namespace f4m_1400dea50 {
// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetVisible(bool set);

    uint8_t pad00[0x10];
    uint8_t flags;
};

// Sets or clears flag 0x1.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetVisible(bool set)
{
    if (set) {
        flags |= 0x1;
    } else {
        flags &= ~0x1;
    }
}
}   // namespace f4m_1400dea50

// @f4 0x1400dea70
namespace f4m_1400dea70 {
struct Flags
{
	char pad00[0x10];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool FUN_1400dea70(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1400dea70

// @f4 0x1400dea80
namespace f4m_1400dea80 {
// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetTravelLoc(bool set);

    uint8_t pad00[0x10];
    uint8_t flags;
};

// Sets or clears flag 0x2.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetTravelLoc(bool set)
{
    if (set) {
        flags |= 0x2;
    } else {
        flags &= ~0x2;
    }
}
}   // namespace f4m_1400dea80

// @f4 0x1400deaa0
namespace f4m_1400deaa0 {
struct Flags
{
	char pad00[0x10];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool FUN_1400deaa0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1400deaa0

// @f4 0x1400deab0
namespace f4m_1400deab0 {
// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetHidden(bool set);

    uint8_t pad00[0x10];
    uint8_t flags;
};

// Sets or clears flag 0x4.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetHidden(bool set)
{
    if (set) {
        flags |= 0x4;
    } else {
        flags &= ~0x4;
    }
}
}   // namespace f4m_1400deab0

// @f4 0x1400dead0
namespace f4m_1400dead0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int FUN_1400dead0(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_1400dead0

// @f4 0x1400deae0
namespace f4m_1400deae0 {
struct Record_1400deae0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned short unk10;
    unsigned short value;
};

void FUN_1400deae0(Record_1400deae0* record, unsigned char value)
{
    record->value = value;
}
}   // namespace f4m_1400deae0

// @f4 0x1400deaf0
namespace f4m_1400deaf0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1400deaf0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1400deaf0

// @f4 0x1400deb00
namespace f4m_1400deb00 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400deb00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400deb00

// @f4 0x1400deb80
namespace f4m_1400deb80 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400deb80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400deb80

// @f4 0x1400dec10
namespace f4m_1400dec10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400dec10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400dec10

// @f4 0x1400dec60
namespace f4m_1400dec60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400dec60(ManagedObject* const& object)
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
}   // namespace f4m_1400dec60

// @f4 0x1400dece0
namespace f4m_1400dece0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1400dece0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400dece0

// @f4 0x1400ded00
namespace f4m_1400ded00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1400ded00(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400ded00

// @f4 0x1400ded90
namespace f4m_1400ded90 {
extern float DAT_1436d3fb8;
extern float DAT_1436d3fbc;
extern float DAT_1436d3fc0;

uint64_t FUN_1400ded90(uint64_t arg1)
{
    const float value1 = DAT_1436d3fb8;
    *reinterpret_cast<float*>(arg1) = value1;
    const float value3 = DAT_1436d3fbc;
    *reinterpret_cast<float*>(arg1 + 0x4) = value3;
    const float value5 = DAT_1436d3fc0;
    *reinterpret_cast<float*>(arg1 + 0x8) = value5;
    return arg1;
}
}   // namespace f4m_1400ded90

// @f4 0x1400dedc0
namespace f4m_1400dedc0 {
uint32_t FUN_1401316e0(void*);
void FUN_1401317f0(void*, void*, uint32_t);

bool FUN_1400dedc0(void* object, void* object2)
{
    if (object2 != 0) {
        if (FUN_1401316e0(object2) == 0x4f424d58) {
            FUN_1401317f0(object2, object, 12);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1400dedc0

// @f4 0x1400dee50
namespace f4m_1400dee50 {
struct Point1400dee50 {
    float x;
    float y;
    float z;
};

// Copies the point when there is one.
void FUN_1400dee50(Point1400dee50* destination, const Point1400dee50* source)
{
    if (source) {
        destination->x = source->x;
        destination->y = source->y;
        destination->z = source->z;
    }
}
}   // namespace f4m_1400dee50

// @f4 0x1400deeb0
namespace f4m_1400deeb0 {
// Returns zero.
int FUN_1400deeb0()
{
    return 0;
}
}   // namespace f4m_1400deeb0
