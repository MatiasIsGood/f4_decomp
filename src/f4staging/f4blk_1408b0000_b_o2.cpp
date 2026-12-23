// src/f4staging/f4blk_1408b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x1408bb890
namespace f4m_1408bb890 {
void FUN_1408b8db0();

void FUN_1408bb890(void)
{
    FUN_1408b8db0();
    return;
}
}   // namespace f4m_1408bb890

// @f4 0x1408bb8a0
namespace f4m_1408bb8a0 {
void FUN_1408b8e60();

void FUN_1408bb8a0(void)
{
    FUN_1408b8e60();
    return;
}
}   // namespace f4m_1408bb8a0

// @f4 0x1408bb8b0
namespace f4m_1408bb8b0 {
void FUN_1408b8f10();

void FUN_1408bb8b0(void)
{
    FUN_1408b8f10();
    return;
}
}   // namespace f4m_1408bb8b0

// @f4 0x1408bb8c0
namespace f4m_1408bb8c0 {
void FUN_1408b8ff0();

void FUN_1408bb8c0(void)
{
    FUN_1408b8ff0();
    return;
}
}   // namespace f4m_1408bb8c0

// @f4 0x1408bb8d0
namespace f4m_1408bb8d0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_1408bb8d0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 0xf8;
    }
    return nullptr;
}
}   // namespace f4m_1408bb8d0

// @f4 0x1408bb940
namespace f4m_1408bb940 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_1408bb940(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 192;
    }
    return nullptr;
}
}   // namespace f4m_1408bb940

// @f4 0x1408bb9b0
namespace f4m_1408bb9b0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

struct Actor
{
    uint8_t unknown000[0xa0];
    uint8_t unknown0a0;
};

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_1408bb9b0(Actor* object, uint32_t typeId)
{
    uint32_t flags = DAT_145a5ce34;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        DAT_145a5ce34 = flags | 1;
        cachedTypeId = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = cachedTypeId;
    }
    else
    {
        cachedTypeId = DAT_145a5ce30;
    }
    if (cachedTypeId == typeId && object != NULL)
        return &object->unknown0a0;
    return NULL;
}
}   // namespace f4m_1408bb9b0

// @f4 0x1408bba20
namespace f4m_1408bba20 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_1408bba20(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 104;
    }
    return nullptr;
}
}   // namespace f4m_1408bba20

// @f4 0x1408bba90
namespace f4m_1408bba90 {
extern int DAT_145a5ce3c;
extern int DAT_145a5ce38;
int FUN_14108a550(const char*);

void* FUN_1408bba90(void* a1, int a2)
{
    int& flag = DAT_145a5ce3c;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CoveredPath");
        DAT_145a5ce38 = result;
    }
    if (DAT_145a5ce38 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace f4m_1408bba90

// @f4 0x1408bbb00
namespace f4m_1408bbb00 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct CoveredPathData
{
    uint8_t unknown000[0x98];
    uint8_t unknown098;
};

extern uint32_t DAT_145a5ce3c;
extern uint32_t DAT_145a5ce38;

uint32_t FUN_14108a550(const char* name);

void* FUN_1408bbb00(CoveredPathData* object, uint32_t pathId)
{
    uint32_t flags = DAT_145a5ce3c;
    if ((flags & 1) == 0)
    {
        DAT_145a5ce3c = flags | 1;
        DAT_145a5ce38 = FUN_14108a550("CoveredPath");
    }
    if (DAT_145a5ce38 == pathId && object != NULL)
        return &object->unknown098;
    return NULL;
}
}   // namespace f4m_1408bbb00

// @f4 0x1408bbb70
namespace f4m_1408bbb70 {
// The path part of the combat path object.
struct CombatPathData
{
    uint8_t pathData[0x78];
};

// The covered-path part (CombatCoveredPath), the second base at 0x78.
struct CoveredPathPart
{
    uint64_t coveredData;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone, ...>
class CoveredCombatPath : public CombatPathData, public CoveredPathPart
{
public:
    CoveredPathPart* FUN_1408bbb70(uint32_t type);
};

extern uint32_t DAT_145a5ce3c;
extern uint32_t DAT_145a5ce38;

uint32_t FUN_14108a550(const char* typeName);

// Returns the covered-path part when asked for that type, otherwise null.
CoveredPathPart* CoveredCombatPath::FUN_1408bbb70(uint32_t type)
{
    if (!(DAT_145a5ce3c & 1))
    {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = FUN_14108a550("CoveredPath");
    }
    if (DAT_145a5ce38 == type)
        return this;
    return 0;
}
}   // namespace f4m_1408bbb70

// @f4 0x1408bbbe0
namespace f4m_1408bbbe0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0ea28[];
extern uint32_t DAT_145a5ce3c;
extern uint32_t DAT_145a5ce38;
}

void* FUN_1408bbbe0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce3c & 1)) {
        DAT_145a5ce3c |= 1;
        val = FUN_14108a550(DAT_142d0ea28);
        DAT_145a5ce38 = val;
    } else {
        val = DAT_145a5ce38;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_1408bbbe0

// @f4 0x1408bbc50
namespace f4m_1408bbc50 {
void FUN_140872020();

void FUN_1408bbc50(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_1408bbc50

// @f4 0x1408bbc60
namespace f4m_1408bbc60 {
void FUN_1408720a0();

void FUN_1408bbc60(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_1408bbc60

// @f4 0x1408bbc70
namespace f4m_1408bbc70 {
extern uint32_t DAT_145a59528;
extern const char DAT_142d09110[];
extern uint32_t DAT_145a59524;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408bbc70()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_1408bbc70

// @f4 0x1408bbcb0
namespace f4m_1408bbcb0 {
extern uint32_t DAT_145a594f4;
extern const char DAT_142d08f48[];
extern uint32_t DAT_145a594f0;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408bbcb0()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_1408bbcb0

// @f4 0x1408bbd00
namespace f4m_1408bbd00 {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408bbd00(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd00

// @f4 0x1408bbd10
namespace f4m_1408bbd10 {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408bbd10(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd10

// @f4 0x1408bbd20
namespace f4m_1408bbd20 {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408bbd20(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd20

// @f4 0x1408bbd30
namespace f4m_1408bbd30 {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408bbd30(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd30

// @f4 0x1408bbd40
namespace f4m_1408bbd40 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408bbd40(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd40

// @f4 0x1408bbd50
namespace f4m_1408bbd50 {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408bbd50(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd50

// @f4 0x1408bbd60
namespace f4m_1408bbd60 {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408bbd60(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd60

// @f4 0x1408bbd70
namespace f4m_1408bbd70 {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408bbd70(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd70

// @f4 0x1408bbd80
namespace f4m_1408bbd80 {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408bbd80(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bbd80

// @f4 0x1408bbd90
namespace f4m_1408bbd90 {
extern uint32_t DAT_145a5ce3c;
extern const char DAT_142d0ea28[];
extern uint32_t DAT_145a5ce38;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408bbd90()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = FUN_14108a550(DAT_142d0ea28);
    }
    return DAT_145a5ce38;
}
}   // namespace f4m_1408bbd90

// @f4 0x1408bbdd0
namespace f4m_1408bbdd0 {
extern uint32_t DAT_145a5ce3c;
extern const char DAT_142d0ea28[];
extern uint32_t DAT_145a5ce38;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408bbdd0()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = FUN_14108a550(DAT_142d0ea28);
    }
    return DAT_145a5ce38;
}
}   // namespace f4m_1408bbdd0

// @f4 0x1408bbe10
namespace f4m_1408bbe10 {
extern uint32_t DAT_145a5ce3c;
extern const char DAT_142d0ea28[];
extern uint32_t DAT_145a5ce38;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408bbe10()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = FUN_14108a550(DAT_142d0ea28);
    }
    return DAT_145a5ce38;
}
}   // namespace f4m_1408bbe10

// @f4 0x1408bbe50
namespace f4m_1408bbe50 {
extern uint32_t DAT_145a5ce3c;
extern const char DAT_142d0ea28[];
extern uint32_t DAT_145a5ce38;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408bbe50()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = FUN_14108a550(DAT_142d0ea28);
    }
    return DAT_145a5ce38;
}
}   // namespace f4m_1408bbe50

// @f4 0x1408bbe90
namespace f4m_1408bbe90 {
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

void FUN_141b10470(uint32_t* result, const char* name, uint32_t flags, uint32_t options);

// The policy stored inside the search object, at offset 0x1e0.
struct CombatPathingSearchPolicyStandard {
};

struct CombatNavmeshSearch {
    char prefix[0x1e0];
    CombatPathingSearchPolicyStandard searchPolicy;
};

// Returns the search policy sub-object when asked for the type id registered under its name, otherwise null.
void* FUN_1408bbe90(CombatNavmeshSearch* search, uint32_t typeId)
{
    uint32_t cachedId;
    if ((DAT_145a5ce5c & 1) == 0) {
        DAT_145a5ce5c |= 1;
        uint32_t resolved = 0;
        FUN_141b10470(&resolved, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = resolved;
        cachedId = resolved;
    } else {
        cachedId = DAT_145a5ce58;
    }
    if (cachedId == typeId && search != nullptr) {
        return &search->searchPolicy;
    }
    return nullptr;
}
}   // namespace f4m_1408bbe90

// @f4 0x1408bbf10
namespace f4m_1408bbf10 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x1e0];
    uint8_t unknown1e0;
};

extern int DAT_145a5ce6c;
extern int DAT_145a5ce68;

void FUN_141b10470(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* FUN_1408bbf10(SearchPolicyObject* object, int searchPolicy)
{
    int flags = DAT_145a5ce6c;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        DAT_145a5ce6c |= 1;
        FUN_141b10470(&policyIndex, "CombatPathingSearchPolicyCovered", 0, 0);
        DAT_145a5ce68 = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = DAT_145a5ce68;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown1e0;
    return NULL;
}
}   // namespace f4m_1408bbf10

// @f4 0x1408bbf90
namespace f4m_1408bbf90 {
struct CombatPathingSearchPolicyStandard; // src: PDB 1.10.155

extern unsigned int DAT_145a5ce58;
extern unsigned int DAT_145a5ce5c;
extern const char DAT_142d0ebb0[];

void __fastcall FUN_141b10470( // BSCRC32::GenerateCRC // src: PDB 1.10.155
    unsigned int *puicResult,
    const char *pszString,
    unsigned int uiFlags,
    unsigned int uiSeed);

CombatPathingSearchPolicyStandard * FUN_1408bbf90( // CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::GetSearchPolicy // src: PDB 1.10.155
    void *thisPtr,
    unsigned int auiType)
{
    unsigned int uicClassType;

    if ((DAT_145a5ce5c & 1) == 0)
    {
        unsigned int auiTypea = 0;
        DAT_145a5ce5c |= 1u;
        FUN_141b10470(&auiTypea, DAT_142d0ebb0, 0, 0);
        uicClassType = auiTypea;
        DAT_145a5ce58 = auiTypea;
    }
    else
    {
        uicClassType = DAT_145a5ce58;
    }
    if (uicClassType == auiType && thisPtr != nullptr)
        return (CombatPathingSearchPolicyStandard *)((char *)thisPtr + 0x1e0);
    else
        return nullptr;
}
}   // namespace f4m_1408bbf90
