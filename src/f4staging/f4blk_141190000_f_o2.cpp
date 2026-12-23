// src/f4staging/f4blk_141190000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x14119f010
namespace f4m_14119f010 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14119f010(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14119f010

// @f4 0x14119f060
namespace f4m_14119f060 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14119f060(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14119f060

// @f4 0x14119f0b0
namespace f4m_14119f0b0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_98afc5d1b34569384a0354a505456194_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest98afc5d1b34569384a0354a505456194 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_98afc5d1b34569384a0354a505456194_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_14119f0b0(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_14119f0b0<ShapeTest98afc5d1b34569384a0354a505456194>(ShapeTest98afc5d1b34569384a0354a505456194& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14119f0b0

// @f4 0x14119f180
namespace f4m_14119f180 {
struct MatchTarget {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
};

struct MatchRule;
typedef bool (*MatchFunction)(const MatchRule* rule, const MatchTarget* target);
extern MatchFunction** DAT_145a5cf50;

// One 0xA0-byte match rule: bit 7 of flags disables it, bit 0 says which result fails the match.
struct MatchRule {
    bool IsDisabled() const { return (flags & 0x80) != 0; }
    bool FailsOn() const { return (flags & 1) != 0; }
    bool Test(const MatchTarget* target) const { return DAT_145a5cf50[type][target->type](this, target); }

    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
    uint32_t unk04;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
};

// Rules with two in-place entries; bit 31 of capacity marks the in-place storage.
struct MatchRuleArray {
    MatchRule* GetData() { return (capacity & 0x80000000) ? local : heap; }
    MatchRule* begin() { return size == 0 ? 0 : GetData(); }
    MatchRule* end() { return size == 0 ? 0 : GetData() + size; }

    int FUN_14119f180(MatchTarget* const* target);

    uint32_t capacity;
    union {
        MatchRule local[2];
        MatchRule* heap;
    };
    uint32_t size;
};

// Returns 1 when every enabled rule accepts the target, 0 at the first rule that rejects it.
int MatchRuleArray::FUN_14119f180(MatchTarget* const* target)
{
    int result = 1;
    for (MatchRule& rule : *this) {
        if (!rule.IsDisabled()) {
            bool matched = rule.Test(*target);
            if (matched == rule.FailsOn()) {
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_14119f180

// @f4 0x14119f270
namespace f4m_14119f270 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char DAT_142d090b8[];
extern uint32_t DAT_145a59518;
extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath14119f270 {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId14119f270()
{
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, DAT_142d090b8, 0, 0);
        DAT_145a59514 = hash;
    }
    return DAT_145a59514;
}

__forceinline uint32_t GetOpenBuilderTypeId14119f270()
{
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
    }
    return DAT_145a5951c;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId_14119f270(CombatPath14119f270* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId14119f270();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId14119f270();
    return GetOpenBuilderTypeId14119f270();
}
}   // namespace f4m_14119f270

// @f4 0x14119f320
namespace f4m_14119f320 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char DAT_142d090b8[];
extern uint32_t DAT_145a59518;
extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath14119f320 {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId14119f320()
{
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, DAT_142d090b8, 0, 0);
        DAT_145a59514 = hash;
    }
    return DAT_145a59514;
}

__forceinline uint32_t GetOpenBuilderTypeId14119f320()
{
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
    }
    return DAT_145a5951c;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId_14119f320(CombatPath14119f320* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId14119f320();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId14119f320();
    return GetOpenBuilderTypeId14119f320();
}
}   // namespace f4m_14119f320

// @f4 0x14119f3d0
namespace f4m_14119f3d0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char DAT_142d090b8[];
extern uint32_t DAT_145a59518;
extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath14119f3d0 {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId14119f3d0()
{
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, DAT_142d090b8, 0, 0);
        DAT_145a59514 = hash;
    }
    return DAT_145a59514;
}

__forceinline uint32_t GetOpenBuilderTypeId14119f3d0()
{
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
    }
    return DAT_145a5951c;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId_14119f3d0(CombatPath14119f3d0* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId14119f3d0();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId14119f3d0();
    return GetOpenBuilderTypeId14119f3d0();
}
}   // namespace f4m_14119f3d0

// @f4 0x14119f480
namespace f4m_14119f480 {
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

void FUN_141b10470(uint32_t* hash, const char* name, uint32_t seed, uint32_t flags);

uint32_t FUN_14119f480()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
        return hash;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_14119f480

// @f4 0x14119f4d0
namespace f4m_14119f4d0 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_14119f4d0()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_14119f4d0

// @f4 0x14119f520
namespace f4m_14119f520 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_14119f520()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_14119f520

// @f4 0x14119f5c0
namespace f4m_14119f5c0 {
// FUN_14119f5c0: writes the CombatPathingGoalPolicyInvestigateLocation type id to the
// serializer, registering the id on first use.

struct TypeId
{
    unsigned int value;
};

void FUN_141b10470(TypeId* a_id, const char* a_name, int a_unk1, int a_unk2);

extern unsigned int DAT_145ada064;
extern TypeId DAT_145ada060;

class TypeSerializer
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void WriteTypeId(TypeId a_id);

    void FUN_14119f5c0();
};

void TypeSerializer::FUN_14119f5c0()
{
    TypeId id;
    if (!(DAT_145ada064 & 1)) {
        DAT_145ada064 |= 1;
        id.value = 0;
        FUN_141b10470(&id, "CombatPathingGoalPolicyInvestigateLocation", 0, 0);
        DAT_145ada060 = id;
    }
    WriteTypeId(DAT_145ada060);
}
}   // namespace f4m_14119f5c0

// @f4 0x14119f630
namespace f4m_14119f630 {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t DAT_145ada04c;
extern uint32_t DAT_145ada048;
void FUN_141b10470(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicySearch": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicySearchType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145ada04c & 1)) {
        DAT_145ada04c |= 1;
        typeID = 0;
        FUN_141b10470(&typeID, "CombatPathingGoalPolicySearch", nullptr, nullptr);
        DAT_145ada048 = typeID;
    }
    sink->WriteTypeID(DAT_145ada048);
}
}   // namespace f4m_14119f630

// @f4 0x14119f6a0
namespace f4m_14119f6a0 {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t DAT_145ada05c;
extern uint32_t DAT_145ada058;
void FUN_141b10470(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicySearchWander": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicySearchWanderType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145ada05c & 1)) {
        DAT_145ada05c |= 1;
        typeID = 0;
        FUN_141b10470(&typeID, "CombatPathingGoalPolicySearchWander", nullptr, nullptr);
        DAT_145ada058 = typeID;
    }
    sink->WriteTypeID(DAT_145ada058);
}
}   // namespace f4m_14119f6a0

// @f4 0x14119f7e0
namespace f4m_14119f7e0 {
struct UnkStruct_14088d920 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_14088d920* FUN_1411b5f90();

uint32_t FUN_14119f7e0()
{
    UnkStruct_14088d920* ptr = FUN_1411b5f90();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x30;
    return val;
}
}   // namespace f4m_14119f7e0

// @f4 0x14119f800
namespace f4m_14119f800 {
struct UnkStruct_14088d920 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_14088d920* FUN_1411b5f90();

uint32_t FUN_14119f800()
{
    UnkStruct_14088d920* ptr = FUN_1411b5f90();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x30;
    return val;
}
}   // namespace f4m_14119f800

// @f4 0x14119f900
namespace f4m_14119f900 {
// The one-time guard for the controller path id.  src: reasoned name
extern "C" uint32_t DAT_145ad74e4;

// The cached controller path id.  src: reasoned name
extern "C" int32_t DAT_145ad74e0;

// Resolves a path id by name.  src: traced callee
extern "C" int32_t FUN_14108a550(const char* name);

// Assigns the path id to the controller.  src: traced callee
extern "C" void FUN_1411da5a0(void* self, int32_t id);

// Sets the combat cover path id on the controller, resolving it once.
// src: reasoned name
void FUN_14119f900(void* self)
{
    if ((DAT_145ad74e4 & 1) == 0) {
        DAT_145ad74e4 |= 1;
        DAT_145ad74e0 = FUN_14108a550("CombatEnterCoverPathController");
    }

    FUN_1411da5a0(self, DAT_145ad74e0);
}
}   // namespace f4m_14119f900

// @f4 0x14119f960
namespace f4m_14119f960 {
extern const char DAT_142d08f58[];
extern unsigned DAT_145a594f8;
extern unsigned DAT_145a594fc;

extern "C" unsigned FUN_14108a550(const char* className);

struct CombatPathDestinationLocation;

// src: PDB 1.10.155 CombatPath
struct CombatPathView {
  virtual void vf0() = 0;
  virtual void vf1() = 0;
  virtual void vf2() = 0;
  virtual void vf3() = 0;
  virtual void vf4() = 0;
  virtual void vf5() = 0;
  virtual void vf6() = 0;
  virtual void vf7() = 0;
  virtual CombatPathDestinationLocation* GetPathDestination(unsigned classType) = 0;
};

// src: PDB 1.10.155 CombatPath::GetPathDestination<CombatPathDestinationLocation>
CombatPathDestinationLocation* FUN_14119f960(CombatPathView* self) {
  unsigned guard = DAT_145a594fc;
  unsigned classType;
  if ((guard & 1) == 0) {
    DAT_145a594fc = guard | 1;
    classType = FUN_14108a550(DAT_142d08f58);
    DAT_145a594f8 = classType;
  } else {
    classType = DAT_145a594f8;
  }
  return self->GetPathDestination(classType);
}
}   // namespace f4m_14119f960

// @f4 0x14119f9c0
namespace f4m_14119f9c0 {
uint64_t FUN_1411aec20();
typedef uint64_t (*HelperCallback14119f9c0_2b)(uint64_t, uint32_t);

void FUN_14119f9c0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = FUN_1411aec20();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x80);
    reinterpret_cast<HelperCallback14119f9c0_2b>(value3)(arg1, static_cast<uint32_t>(callResult1));
    return;
}
}   // namespace f4m_14119f9c0

// @f4 0x14119f9f0
namespace f4m_14119f9f0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d770c8;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_14119f9f0(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d770c8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_14119f9f0

// @f4 0x14119fa70
namespace f4m_14119fa70 {
extern char DAT_142d75ae8;
extern char DAT_142d75b28;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411aeec0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14119fa70(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411aeec0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d75ae8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d75b28;
    return object;
}
}   // namespace f4m_14119fa70

// @f4 0x14119fb30
namespace f4m_14119fb30 {
extern char DAT_142d75228;
extern char DAT_142d75268;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411aef50();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14119fb30(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411aef50();
    owner = object;
    key = id;
    object->vtable = &DAT_142d75228;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d75268;
    return object;
}
}   // namespace f4m_14119fb30

// @f4 0x14119fbf0
namespace f4m_14119fbf0 {
extern char DAT_142d756e8;
extern char DAT_142d75728;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411aefe0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14119fbf0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411aefe0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d756e8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d75728;
    return object;
}
}   // namespace f4m_14119fbf0

// @f4 0x14119fcb0
namespace f4m_14119fcb0 {
extern char DAT_142d75a68;
extern char DAT_142d75aa8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411af070();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14119fcb0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411af070();
    owner = object;
    key = id;
    object->vtable = &DAT_142d75a68;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d75aa8;
    return object;
}
}   // namespace f4m_14119fcb0

// @f4 0x14119fd70
namespace f4m_14119fd70 {
extern char DAT_142d751a8;
extern char DAT_142d751e8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411af100();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14119fd70(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411af100();
    owner = object;
    key = id;
    object->vtable = &DAT_142d751a8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d751e8;
    return object;
}
}   // namespace f4m_14119fd70

// @f4 0x14119fe30
namespace f4m_14119fe30 {
extern char DAT_142d75668;
extern char DAT_142d756a8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411af190();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14119fe30(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411af190();
    owner = object;
    key = id;
    object->vtable = &DAT_142d75668;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d756a8;
    return object;
}
}   // namespace f4m_14119fe30

// @f4 0x14119fef0
namespace f4m_14119fef0 {
extern char DAT_142d759e8;
extern char DAT_142d75a28;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411af220();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14119fef0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411af220();
    owner = object;
    key = id;
    object->vtable = &DAT_142d759e8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d75a28;
    return object;
}
}   // namespace f4m_14119fef0

// @f4 0x14119ffb0
namespace f4m_14119ffb0 {
extern char DAT_142d75128;
extern char DAT_142d75168;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411af2d0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14119ffb0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411af2d0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d75128;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d75168;
    return object;
}
}   // namespace f4m_14119ffb0
