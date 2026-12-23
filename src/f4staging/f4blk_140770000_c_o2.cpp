// src/f4staging/f4blk_140770000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x14077c020
namespace f4m_14077c020 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool FUN_14077c020(Stream* object, void* destination)
{
    memcpy_s(destination, 2, object->source, 2);
    object->source += 2;
    return true;
}
}   // namespace f4m_14077c020

// @f4 0x14077c060
namespace f4m_14077c060 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool FUN_14077c060(Stream* object, void* destination)
{
    memcpy_s(destination, 4, object->source, 4);
    object->source += 4;
    return true;
}
}   // namespace f4m_14077c060

// @f4 0x14077c0a0
namespace f4m_14077c0a0 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool FUN_14077c0a0(Stream* object, void* destination)
{
    memcpy_s(destination, 4, object->source, 4);
    object->source += 4;
    return true;
}
}   // namespace f4m_14077c0a0

// @f4 0x14077c0e0
namespace f4m_14077c0e0 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool FUN_14077c0e0(Stream* object, void* destination)
{
    uint8_t* source = object->source;
    memcpy_s(destination, 8, source, 8);
    object->source += 8;
    return true;
}
}   // namespace f4m_14077c0e0

// @f4 0x14077c120
namespace f4m_14077c120 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool FUN_14077c120(Stream* object, void* destination)
{
    uint8_t* source = object->source;
    memcpy_s(destination, 8, source, 8);
    object->source += 8;
    return true;
}
}   // namespace f4m_14077c120

// @f4 0x14077c160
namespace f4m_14077c160 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool FUN_14077c160(Stream* object, void* destination)
{
    memcpy_s(destination, 4, object->source, 4);
    object->source += 4;
    return true;
}
}   // namespace f4m_14077c160

// @f4 0x14077c1a0
namespace f4m_14077c1a0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);
extern "C" void FUN_1401549f0(uint32_t& index, void* file);

struct FUN_14077c1a0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
    void* unk10;
};

extern "C" bool FUN_14077c1a0(FUN_14077c1a0_Struct* self, void* file)
{
    memcpy_s(file, 4, self->unk08, 4);
    void* unk10 = self->unk10;
    self->unk08 += 4;
    FUN_1401549f0(*reinterpret_cast<uint32_t*>(file), unk10);
    return true;
}
}   // namespace f4m_14077c1a0

// @f4 0x14077c1f0
namespace f4m_14077c1f0 {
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
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void FUN_14077c1f0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s12();
    return;
}
}   // namespace f4m_14077c1f0

// @f4 0x14077c310
namespace f4m_14077c310 {
struct Object;
struct Type1_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	char pad00[0x2b0];
	unsigned short u2b0;
};



unsigned int FUN_14077c310(Object* apThis)
{

	return apThis->p10->u2b0;
}
}   // namespace f4m_14077c310

// @f4 0x14077c330
namespace f4m_14077c330 {
class PathingStreamMasterFileRead;

int FUN_14077c330(const PathingStreamMasterFileRead*)
{
    return 0;
}
}   // namespace f4m_14077c330

// @f4 0x14077c340
namespace f4m_14077c340 {
extern int DAT_145a0744c;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14077c340()
{
    if (DAT_145a0744c == 0)
    {
        FUN_141b10470(&DAT_145a0744c, "MasterFilePathingStreamWriteToBuffer", 0, 0);
    }
    return DAT_145a0744c;
}
}   // namespace f4m_14077c340

// @f4 0x14077c380
namespace f4m_14077c380 {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool FUN_14077c380(Buffer* object, uint8_t value)
{
    memcpy_s(object->unknown008, 1, &value, 1);
    ++object->unknown008;
    return true;
}
}   // namespace f4m_14077c380

// @f4 0x14077c3c0
namespace f4m_14077c3c0 {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool FUN_14077c3c0(Buffer* object, uint8_t value)
{
    memcpy_s(object->unknown008, 1, &value, 1);
    ++object->unknown008;
    return true;
}
}   // namespace f4m_14077c3c0

// @f4 0x14077c400
namespace f4m_14077c400 {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool FUN_14077c400(Buffer* object, uint8_t value)
{
    memcpy_s(object->unknown008, 1, &value, 1);
    ++object->unknown008;
    return true;
}
}   // namespace f4m_14077c400

// @f4 0x14077c440
namespace f4m_14077c440 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_14077c440_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool FUN_14077c440(FUN_14077c440_Struct* self, uint16_t value)
{
    memcpy_s(self->unk08, 2, &value, 2);
    self->unk08 += 2;
    return true;
}
}   // namespace f4m_14077c440

// @f4 0x14077c480
namespace f4m_14077c480 {
class BufferWriter_14077c480
{
public:
    bool FUN_14077c480(uint16_t value);

    void* start;        // 0x00
    char* cursor;       // 0x08
};

// Appends a 16-bit value at the cursor.
bool BufferWriter_14077c480::FUN_14077c480(uint16_t value)
{
    memcpy_s(cursor, sizeof(value), &value, sizeof(value));
    cursor += sizeof(value);
    return true;
}
}   // namespace f4m_14077c480

// @f4 0x14077c4c0
namespace f4m_14077c4c0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_14077c4c0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool FUN_14077c4c0(FUN_14077c4c0_Struct* self, uint32_t value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace f4m_14077c4c0

// @f4 0x14077c500
namespace f4m_14077c500 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_14077c4c0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool FUN_14077c500(FUN_14077c4c0_Struct* self, uint32_t value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace f4m_14077c500

// @f4 0x14077c540
namespace f4m_14077c540 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_14077c540 {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

extern "C" bool FUN_14077c540(Cls_14077c540* self, const void* value)
{
    memcpy_s(self->ptr08, 8, &value, 8);
    self->ptr08 += 8;
    return true;
}
}   // namespace f4m_14077c540

// @f4 0x14077c580
namespace f4m_14077c580 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_14077c540 {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

extern "C" bool FUN_14077c580(Cls_14077c540* self, const void* value)
{
    memcpy_s(self->ptr08, 8, &value, 8);
    self->ptr08 += 8;
    return true;
}
}   // namespace f4m_14077c580

// @f4 0x14077c5c0
namespace f4m_14077c5c0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_14077c5c0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool FUN_14077c5c0(FUN_14077c5c0_Struct* self, float value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace f4m_14077c5c0

// @f4 0x14077c600
namespace f4m_14077c600 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_14077c4c0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool FUN_14077c600(FUN_14077c4c0_Struct* self, uint32_t value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace f4m_14077c600

// @f4 0x14077c640
namespace f4m_14077c640 {
extern "C" uint32_t FUN_141b42170(void* self);
extern "C" void* FUN_141b41fe0(void* self);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_14077c640 {
    void** vtable;
    uint8_t* unk08;
};

extern "C" bool FUN_14077c640(Cls_14077c640* self, void* src)
{
    uint32_t size = FUN_141b42170(src);
    void** vtbl = self->vtable;
    uint32_t ebx = size;
    reinterpret_cast<void(*)(Cls_14077c640*, uint32_t)>(vtbl[4])(self, size);
    if (ebx != 0) {
        void* data = FUN_141b41fe0(src);
        memcpy_s(self->unk08, ebx, data, ebx);
        self->unk08 += ebx;
    }
    return true;
}
}   // namespace f4m_14077c640

// @f4 0x14077c6b0
namespace f4m_14077c6b0 {
extern int DAT_145a07450;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14077c6b0()
{
    if (DAT_145a07450 == 0)
    {
        FUN_141b10470(&DAT_145a07450, "MasterFilePathingStreamGetSize", 0, 0);
    }
    return DAT_145a07450;
}
}   // namespace f4m_14077c6b0

// @f4 0x14077c7a0
namespace f4m_14077c7a0 {
uint64_t FUN_141b42170(uint64_t);

uint8_t FUN_14077c7a0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 4);
    const uint64_t callResult1 = FUN_141b42170(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + static_cast<uint32_t>(callResult1));
    return 1;
}
}   // namespace f4m_14077c7a0

// @f4 0x14077c7c0
namespace f4m_14077c7c0 {
extern int DAT_145a07450;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14077c7c0()
{
    if (DAT_145a07450 == 0)
    {
        FUN_141b10470(&DAT_145a07450, "MasterFilePathingStreamGetSize", 0, 0);
    }
    return DAT_145a07450;
}
}   // namespace f4m_14077c7c0

// @f4 0x14077c800
namespace f4m_14077c800 {
extern int DAT_145a0744c;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14077c800()
{
    if (DAT_145a0744c == 0)
    {
        FUN_141b10470(&DAT_145a0744c, "MasterFilePathingStreamWriteToBuffer", 0, 0);
    }
    return DAT_145a0744c;
}
}   // namespace f4m_14077c800

// @f4 0x14077c8a0
namespace f4m_14077c8a0 {
struct Member170
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x168];
	Member170 k170;
};
void FUN_14077e3c0(Object* apThis);
extern void* DAT_142d00050[];
void FUN_142488da0(void* apThis);

Object* FUN_14077c8a0(Object* apThis)
{
	FUN_14077e3c0(apThis);
	apThis->pVtable = DAT_142d00050;
	FUN_142488da0(&apThis->k170);
	return apThis;
}
}   // namespace f4m_14077c8a0

// @f4 0x14077c8e0
namespace f4m_14077c8e0 {
struct Member170
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x168];
	Member170 k170;
};
extern void* DAT_142d00050[];
void FUN_1424891c0(void* apThis);
void FUN_14077e740(Object* apThis);

void FUN_14077c8e0(Object* apThis)
{
	apThis->pVtable = DAT_142d00050;
	FUN_1424891c0(&apThis->k170);
	FUN_14077e740(apThis);
}
}   // namespace f4m_14077c8e0

// @f4 0x14077c920
namespace f4m_14077c920 {
// src: PC_PDB_2019 0x14077c920
// bool TeleportDoorSearch::BuildNodePath(const BSPathingLocation& arStartLocation,
//     const BSPathingLocation& arGoalLocation, TeleportPath* apRetPath, TELEPORT_DOOR_PATH_RESTRICTION aRestrictions,
//     float afMaxDist, BSPathingLockData* apLockData, DOOR_LOCK_DISPOSITION aDisposition)
// Seeds the A* search with the parent space (worldspace or interior cell) of the start location and runs it.

class TESWorldSpace;
class TESObjectCELL;

class PathingCell {
public:
    TESWorldSpace* FUN_140776450() const;  // GetWorldSpace
    TESObjectCELL* FUN_140776520() const;  // GetCell
};

class BSPathingLocation {
public:
    PathingCell* const& FUN_142489a50() const;                       // GetCell
    BSPathingLocation& FUN_1424891f0(const BSPathingLocation& other);  // operator=

    NiPoint3 Location;          // 00
    uint8_t unknown0c[0x24];    // 0c
};

struct ParentSpaceNode {
    bool bIsWorld;              // 00
    TESWorldSpace* pWorld;      // 08
    TESObjectCELL* pCell;       // 10
};

struct ParentSpaceArray {
    uint8_t unknown00[0x18];
};

class TeleportPath {
public:
    ParentSpaceArray Spaces;    // 00
    ParentSpaceArray Doors;     // 18
    NiPoint3 Start;             // 30
    NiPoint3 End;               // 3c
    bool bWorldMapOnly;         // 48
};

class BSPathingLockData;

enum TELEPORT_DOOR_PATH_RESTRICTION {
    kRestrictionNone = 0,
    kRestrictionInteriorOnly = 2,
    kRestrictionStartOnly = 3
};

enum DOOR_LOCK_DISPOSITION {
    kDispositionDefault = 0
};

class TeleportDoorSearch {
public:
    void FUN_14077ee30(uint64_t key, ParentSpaceNode* node, float costSoFar, float heuristic);  // AddStartNode
    bool FUN_14077e210(TeleportPath* path, ParentSpaceArray* doors, bool simplify);            // Search
    bool FUN_14077c920(const BSPathingLocation& arStartLocation, const BSPathingLocation& arGoalLocation,
        TeleportPath* apRetPath, TELEPORT_DOOR_PATH_RESTRICTION aRestrictions, float afMaxDist,
        BSPathingLockData* apLockData, DOOR_LOCK_DISPOSITION aDisposition);

    uint8_t searchBase[0x158];                        // 000: AStarSearch<ParentSpaceNode, TeleportLink, 1>
    ParentSpaceNode StartNode;                        // 158
    BSPathingLocation StartLocation;                  // 170
    ParentSpaceNode GoalNode;                         // 1a0
    TELEPORT_DOOR_PATH_RESTRICTION Restrictions;      // 1b8
    float fMaxDist;                                   // 1bc
    BSPathingLockData* pLockData;                     // 1c0
    DOOR_LOCK_DISPOSITION DoorLockDisposition;        // 1c8
};

bool TeleportDoorSearch::FUN_14077c920(const BSPathingLocation& arStartLocation, const BSPathingLocation& arGoalLocation,
    TeleportPath* apRetPath, TELEPORT_DOOR_PATH_RESTRICTION aRestrictions, float afMaxDist,
    BSPathingLockData* apLockData, DOOR_LOCK_DISPOSITION aDisposition) {
    if (!arStartLocation.FUN_142489a50() || !arGoalLocation.FUN_142489a50()) {
        return false;
    }
    StartLocation.FUN_1424891f0(arStartLocation);

    uint32_t startKey;
    if (arStartLocation.FUN_142489a50()->FUN_140776450()) {
        StartNode.pWorld = arStartLocation.FUN_142489a50()->FUN_140776450();
        StartNode.bIsWorld = true;
        StartNode.pCell = 0;
        startKey = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(StartNode.pWorld));
    } else if (arStartLocation.FUN_142489a50()->FUN_140776520()) {
        StartNode.pCell = arStartLocation.FUN_142489a50()->FUN_140776520();
        StartNode.bIsWorld = false;
        StartNode.pWorld = 0;
        startKey = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(StartNode.pCell));
    } else {
        return false;
    }
    if (startKey == 0xffffffff) {
        return false;
    }

    Restrictions = aRestrictions;
    if (!StartNode.pCell && aRestrictions == kRestrictionInteriorOnly) {
        return false;
    }
    fMaxDist = afMaxDist;
    DoorLockDisposition = aDisposition;
    if (Restrictions != kRestrictionStartOnly) {
        if (arGoalLocation.FUN_142489a50()->FUN_140776450()) {
            GoalNode.pWorld = arGoalLocation.FUN_142489a50()->FUN_140776450();
            GoalNode.bIsWorld = true;
            GoalNode.pCell = 0;
        } else if (arGoalLocation.FUN_142489a50()->FUN_140776520()) {
            GoalNode.pCell = arGoalLocation.FUN_142489a50()->FUN_140776520();
            GoalNode.bIsWorld = false;
            GoalNode.pWorld = 0;
        }
    }

    pLockData = apLockData;
    apRetPath->Start = arStartLocation.Location;
    apRetPath->End = arGoalLocation.Location;
    FUN_14077ee30(startKey, &StartNode, 0.0f, 1.0f);
    return FUN_14077e210(apRetPath, &apRetPath->Doors, true);
}
}   // namespace f4m_14077c920
