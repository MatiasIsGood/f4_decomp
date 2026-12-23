// src/f4staging/f4blk_1410b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1410b47f0
namespace f4m_1410b47f0 {
// Result block filled by the lookup helper.
struct LookupResult
{
    void* value;        // +0x00
    uint16_t count;     // +0x08
    uint16_t capacity;  // +0x0A
    void* owner;        // +0x10
};

// Opaque argument object handed to the constructor helper.
struct ConstructArg
{
    void* first;
    void* second;
};

// The pair of values the lookup and the constructor work on.
struct LookupFrame
{
    LookupResult result;
    ConstructArg arg;
};

// Opaque object built by the constructor helper.
struct Constructed
{
    void* data[7];
};

// Opaque tag the lookup helper does not read.
struct LookupTag
{
};

extern bool FUN_142489a90(void* object);
extern bool FUN_142489a60(void* object);
extern bool FUN_1410bc660(void* object, void* key, LookupResult* result, LookupTag* tag);
extern void* FUN_1424acdf0(void* value);
extern Constructed* FUN_1424890c0(Constructed* result, ConstructArg* arg, void* value, uint16_t count);
extern void FUN_1424891f0(void* target, void* value);
extern void FUN_1424891c0(Constructed* result);

static inline bool FindEntry(void* object, void* key, LookupResult* result)
{
    LookupTag tag;
    return FUN_1410bc660(object, key, result, &tag);
}

bool FUN_1410b47f0(void* object, void* key, void* target)
{
    if (!FUN_142489a90(object) || !FUN_142489a60(object))
    {
        FUN_1424891f0(target, object);
        return false;
    }

    LookupFrame frame;
    bool found = FindEntry(object, key, &frame.result);

    Constructed result;
    Constructed* created = FUN_1424890c0(&result, &frame.arg, FUN_1424acdf0(frame.result.value), frame.result.count);
    FUN_1424891f0(target, created);
    FUN_1424891c0(&result);
    return found;
}
}   // namespace f4m_1410b47f0

// @f4 0x1410b48a0
namespace f4m_1410b48a0 {
// Result block filled by the lookup helper.
struct LookupResult
{
    void* value;        // +0x00
    uint16_t count;     // +0x08
    uint16_t capacity;  // +0x0A
    void* owner;        // +0x10
};

// Opaque argument object handed to the constructor helper.
struct ConstructArg
{
    void* first;
    void* second;
};

// The pair of values the lookup and the constructor work on.
struct LookupFrame
{
    LookupResult result;
    ConstructArg arg;
};

// Opaque object built by the constructor helper.
struct Constructed
{
    void* data[7];
};

// Opaque tag the lookup helper does not read.
struct LookupTag
{
};

extern bool FUN_142489a90(void* object);
extern bool FUN_142489a60(void* object);
extern bool FUN_1410bc810(void* object, void* key, LookupResult* result, LookupTag* tag);
extern void* FUN_1424acdf0(void* value);
extern Constructed* FUN_1424890c0(Constructed* result, ConstructArg* arg, void* value, uint16_t count);
extern void FUN_1424891f0(void* target, void* value);
extern void FUN_1424891c0(Constructed* result);

static inline bool FindEntry(void* object, void* key, LookupResult* result)
{
    LookupTag tag;
    return FUN_1410bc810(object, key, result, &tag);
}

bool FUN_1410b48a0(void* object, void* key, void* target)
{
    if (!FUN_142489a90(object) || !FUN_142489a60(object))
    {
        FUN_1424891f0(target, object);
        return false;
    }

    LookupFrame frame;
    bool found = FindEntry(object, key, &frame.result);

    Constructed result;
    Constructed* created = FUN_1424890c0(&result, &frame.arg, FUN_1424acdf0(frame.result.value), frame.result.count);
    FUN_1424891f0(target, created);
    FUN_1424891c0(&result);
    return found;
}
}   // namespace f4m_1410b48a0

// @f4 0x1410b4950
namespace f4m_1410b4950 {
class TESObjectREFR;
class CombatUtilities {
public:
    static bool CheckStraightPath(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance);
    static bool CheckStraightPathNavmesh(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afMinDistance);
    static bool CheckStraightPathObstacles(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance);
};

// src: PC_PDB_2019 0x1410b4950
bool CombatUtilities::CheckStraightPath(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance)
{
    bool bResult = false;
    if (CheckStraightPathNavmesh(apRef, arStartLocation, arEndLocation, afMinDistance)) {
        if (CheckStraightPathObstacles(apRef, arStartLocation, arEndLocation, afSpeed, afMinDistance))
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1410b4950

// @f4 0x1410b49f0
namespace f4m_1410b49f0 {
extern "C" bool FUN_1410b5890(void* self, void* a, void* b, float f);
extern "C" bool FUN_1410b6080(void* self, void* a, void* b, float f, float g);

extern "C" bool FUN_1410b49f0(void* self, void* a, void* b, float f, float g)
{
    bool result = false;
    if (FUN_1410b5890(self, a, b, g)) {
        if (FUN_1410b6080(self, a, b, f, g)) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1410b49f0
