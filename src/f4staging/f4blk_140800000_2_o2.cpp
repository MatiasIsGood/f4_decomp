// src/f4staging/f4blk_140800000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140802090
namespace f4m_140802090 {
class IAnimationGraphManagerHolder
{
public:
    void** vtable;
};

struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

class BSAnimationGraphManager;

struct ContourQueryParams
{
    bool* result;
    SubgraphIdentifier* identifier;
    BSFixedString* contourName;
};

struct VisithkbGraphFunctor
{
    ContourQueryParams* params;
    BSFixedString contourName;
    SubgraphIdentifier identifier;
};

struct RefCountedGraph
{
    void** vtable;
    long refCount;
};

typedef bool (*GetGraphFn)(IAnimationGraphManagerHolder* holder, BSAnimationGraphManager** manager);

void FUN_1414a5bd0(SubgraphIdentifier* identifier);
void FUN_141b41ca0(BSFixedString* str);
void FUN_141b41e60(BSFixedString* str);
void FUN_140804fe0(BSAnimationGraphManager* manager, VisithkbGraphFunctor* visitor);

class AnimationSystemUtils
{
public:
    static bool GetContourInformation(IAnimationGraphManagerHolder const& arHolderC,
                                      SubgraphIdentifier& arIdentifier,
                                      BSFixedString& arContourName);
};

// src: PC_PDB_2019 0x140802090
bool AnimationSystemUtils::GetContourInformation(IAnimationGraphManagerHolder const& arHolderC,
                                                 SubgraphIdentifier& arIdentifier,
                                                 BSFixedString& arContourName)
{
    bool bvalidContour = false;
    BSAnimationGraphManager* spmanager = 0;

    if (reinterpret_cast<GetGraphFn>(arHolderC.vtable[4])(const_cast<IAnimationGraphManagerHolder*>(&arHolderC), &spmanager))
    {
        VisithkbGraphFunctor myhkbVisitor;
        ContourQueryParams graphContourQuery;

        FUN_1414a5bd0(&myhkbVisitor.identifier);
        FUN_141b41ca0(&myhkbVisitor.contourName);
        graphContourQuery.result = &bvalidContour;
        graphContourQuery.identifier = &arIdentifier;
        graphContourQuery.contourName = &arContourName;
        myhkbVisitor.params = &graphContourQuery;
        FUN_140804fe0(spmanager, &myhkbVisitor);
        FUN_141b41e60(&myhkbVisitor.contourName);
    }

    RefCountedGraph* object = reinterpret_cast<RefCountedGraph*>(spmanager);
    bool result = bvalidContour;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        reinterpret_cast<void (*)(RefCountedGraph*, int)>(object->vtable[0])(object, 1);

    return result;
}
}   // namespace f4m_140802090

// @f4 0x140802260
namespace f4m_140802260 {
// A point in the lookup result.  src: reasoned name
struct Point {
    float x, y, z;
};

// The lookup result: a large record ending in a point at +0x108.
// src: reasoned name
struct LookupInfo {
    uint8_t pad000[0x108];
    Point   point;   // +0x108
};

// The asset lookup and the extension setter.  src: reasoned name
extern "C" bool FUN_141b458a0(void* path, void* name, LookupInfo* out);
extern "C" void FUN_1400395c0(void* name, const char* extension);

// Finds the .hkx beside the requested asset.  src: reasoned name
bool FUN_140802260(void* path, void* name)
{
    LookupInfo info;
    memset(&info.point, 0, sizeof(info.point));

    if (FUN_141b458a0(path, name, &info))
    {
        FUN_1400395c0(name, ".hkx");
        return true;
    }

    return false;
}
}   // namespace f4m_140802260

// @f4 0x1408025e0
namespace f4m_1408025e0 {
void* FUN_14013ec10(void*, void*);
void* FUN_141c0f840();
uint8_t FUN_141c15670(void*, int, bool, float, float, int64_t, uint8_t);

bool FUN_1408025e0(void*, void* object)
{
    void* result = FUN_141c0f840();
    if (result != 0) {
        void* result2 = FUN_14013ec10(result, object);
        if (result2 != 0) {
            if (FUN_141c15670(result2, 0, true, 1.0f, 0.0f, 0, 0) != 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1408025e0

// @f4 0x140802650
namespace f4m_140802650 {
// An entry of the searched array.  src: reasoned name
struct Entry {
    unsigned char pad00[0x68];  // 0x00
    uint32_t field68;           // 0x68
};

// The object holding the array of entries.  src: reasoned name
struct EntryHolder {
    unsigned char pad00[0x50];  // 0x50
    Entry** entries;            // 0x50
    unsigned char pad58[2];     // 0x58
    uint16_t count;             // 0x5a
};

extern "C" EntryHolder* FUN_141c0f840(void* arg);

// Checks whether any entry carries the wanted value.  src: reasoned name
bool FUN_140802650(void* arg)
{
    bool found = false;
    EntryHolder* holder = FUN_141c0f840(arg);
    if (holder != 0) {
        uint32_t count = holder->count;
        for (uint32_t i = 0; i < count && !found; ++i) {
            Entry* entry = holder->entries[i];
            found = entry != 0 && entry->field68 == 1;
        }
    }
    return found;
}
}   // namespace f4m_140802650

// @f4 0x1408026b0
namespace f4m_1408026b0 {
class VisitedItem6B0;
void FUN_141622190(VisitedItem6B0* item);  // visits the item

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitedAny6B0 {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the item when there is one and notes it;
// asks to continue.
uint32_t FUN_1408026b0(VisitedAny6B0* functor, VisitedItem6B0* const* item)
{
    if (*item) {
        FUN_141622190(*item);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_1408026b0

// @f4 0x1408026e0
namespace f4m_1408026e0 {
// src: reasoned name. An owner with a member at +0x1c8 that callers take the address of.
struct MemberOwner1C8 {
    char unk000[0x1c8];
    char member[8];  // 1C8
};

// src: reasoned name (one instance of a getter template). Hands out the address of the member at +0x1c8; returns
// whether that address is null.
uint32_t FUN_1408026e0(char** result, MemberOwner1C8* owner)
{
    char* member = owner->member;
    *result = member;
    return member == 0;
}
}   // namespace f4m_1408026e0

// @f4 0x140802700
namespace f4m_140802700 {
class TestedItem700;
bool FUN_141622310(TestedItem700* item, void* argument);  // the test

// src: reasoned name. A functor holding the argument and the last answer.
struct TestFunctor700 {
    void* argument;  // 00
    bool result;     // 08
};

// src: reasoned name (one instance of a functor template). Tests the item with the stored argument when there is
// one and keeps the answer.
void FUN_140802700(TestFunctor700* functor, TestedItem700* const* item)
{
    if (*item) {
        functor->result = FUN_141622310(*item, functor->argument);
    }
}
}   // namespace f4m_140802700

// @f4 0x140802730
namespace f4m_140802730 {
class NamedObject;

// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

const PooledStringHandle* FUN_141620eb0(NamedObject* object);  // the object's name
void FUN_141b41ed0(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's assignment

// src: reasoned name (one instance of a functor template). Copies the held object's name into the target string.
void FUN_140802730(PooledStringHandle** target, NamedObject** object)
{
    if (*object) {
        FUN_141b41ed0(*target, FUN_141620eb0(*object));
    }
}
}   // namespace f4m_140802730

// @f4 0x1408029f0
namespace f4m_1408029f0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void FUN_141b41ed0(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's assignment

// src: reasoned name. What the lookup finds: its name at +0x18.
struct NamedLookupEntry {
    char unk00[0x18];
    PooledStringHandle name;  // 18
};

struct LookupKey;
extern LookupKey DAT_146098df0;  // the key looked up

class NameTable;
NamedLookupEntry* FUN_141b97a10(NameTable* table, LookupKey* key);  // finds the entry for the key

// src: reasoned name (the second parameter is unused). Copies the name found for the key into the result; false when
// there is none.
bool FUN_1408029f0(NameTable* table, void* unused, PooledStringHandle* result)
{
    NamedLookupEntry* entry = FUN_141b97a10(table, &DAT_146098df0);
    if (entry) {
        FUN_141b41ed0(result, &entry->name);
        return true;
    }
    return false;
}
}   // namespace f4m_1408029f0

// @f4 0x140802ab0
namespace f4m_140802ab0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

PooledStringHandle* FUN_141b41d40(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
void FUN_141b41d70(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's copy constructor
void FUN_141b41ca0(PooledStringHandle* string);                                  // BSFixedString's default constructor
void FUN_141b41e60(PooledStringHandle* string);                                  // BSFixedString's destructor
int FUN_142936bcc(void (*function)());  // atexit
void FUN_142bc26d0();  // destroys the static entry at exit

// src: reasoned name. A named entry built once: a value, its name and a second name.
struct NamedStaticEntry {
    void* value;                // 00
    PooledStringHandle name;    // 08
    PooledStringHandle second;  // 10
};

extern NamedStaticEntry DAT_145a585a0;  // the entry
extern uint32_t DAT_145a585b8;          // its construction guard (bit 0)

// src: reasoned name (a function-local static, written out with its guard). Builds the "StartMotionDriven" entry
// on the first call, arranges for its destruction at exit, and returns it.
NamedStaticEntry* FUN_140802ab0()
{
    if (!(DAT_145a585b8 & 1)) {
        DAT_145a585b8 |= 1;
        PooledStringHandle name;
        const PooledStringHandle* built = FUN_141b41d40(&name, "StartMotionDriven");
        DAT_145a585a0.value = 0;
        FUN_141b41d70(&DAT_145a585a0.name, built);
        FUN_141b41ca0(&DAT_145a585a0.second);
        FUN_141b41e60(&name);
        FUN_142936bcc(FUN_142bc26d0);
    }
    return &DAT_145a585a0;
}
}   // namespace f4m_140802ab0

// @f4 0x140802b30
namespace f4m_140802b30 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

PooledStringHandle* FUN_141b41d40(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
void FUN_141b41d70(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's copy constructor
void FUN_141b41ca0(PooledStringHandle* string);                                  // BSFixedString's default constructor
void FUN_141b41e60(PooledStringHandle* string);                                  // BSFixedString's destructor
int FUN_142936bcc(void (*function)());  // atexit
void FUN_142bc2630();  // destroys the static entry at exit

// src: reasoned name. A named entry built once: a value, its name and a second name.
struct NamedStaticEntry {
    void* value;                // 00
    PooledStringHandle name;    // 08
    PooledStringHandle second;  // 10
};

extern NamedStaticEntry DAT_145a585c0;  // the entry
extern uint32_t DAT_145a585d8;          // its construction guard (bit 0)

// src: reasoned name (a function-local static, written out with its guard). Builds the "StartAnimationDriven" entry
// on the first call, arranges for its destruction at exit, and returns it.
NamedStaticEntry* FUN_140802b30()
{
    if (!(DAT_145a585d8 & 1)) {
        DAT_145a585d8 |= 1;
        PooledStringHandle name;
        const PooledStringHandle* built = FUN_141b41d40(&name, "StartAnimationDriven");
        DAT_145a585c0.value = 0;
        FUN_141b41d70(&DAT_145a585c0.name, built);
        FUN_141b41ca0(&DAT_145a585c0.second);
        FUN_141b41e60(&name);
        FUN_142936bcc(FUN_142bc2630);
    }
    return &DAT_145a585c0;
}
}   // namespace f4m_140802b30

// @f4 0x140802bb0
namespace f4m_140802bb0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

PooledStringHandle* FUN_141b41d40(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
void FUN_141b41d70(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's copy constructor
void FUN_141b41ca0(PooledStringHandle* string);                                  // BSFixedString's default constructor
void FUN_141b41e60(PooledStringHandle* string);                                  // BSFixedString's destructor
int FUN_142936bcc(void (*function)());  // atexit
void FUN_142bc2610();  // destroys the static entry at exit

// src: reasoned name. A named entry built once: a value, its name and a second name.
struct NamedStaticEntry {
    void* value;                // 00
    PooledStringHandle name;    // 08
    PooledStringHandle second;  // 10
};

extern NamedStaticEntry DAT_145a585e0;  // the entry
extern uint32_t DAT_145a585f8;          // its construction guard (bit 0)

// src: reasoned name (a function-local static, written out with its guard). Builds the "StartAllowRotation" entry
// on the first call, arranges for its destruction at exit, and returns it.
NamedStaticEntry* FUN_140802bb0()
{
    if (!(DAT_145a585f8 & 1)) {
        DAT_145a585f8 |= 1;
        PooledStringHandle name;
        const PooledStringHandle* built = FUN_141b41d40(&name, "StartAllowRotation");
        DAT_145a585e0.value = 0;
        FUN_141b41d70(&DAT_145a585e0.name, built);
        FUN_141b41ca0(&DAT_145a585e0.second);
        FUN_141b41e60(&name);
        FUN_142936bcc(FUN_142bc2610);
    }
    return &DAT_145a585e0;
}
}   // namespace f4m_140802bb0

// @f4 0x140802c30
namespace f4m_140802c30 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58128;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802c30()
{
    TESForm* form = DAT_145a58128;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802c30

// @f4 0x140802c50
namespace f4m_140802c50 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58160;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802c50()
{
    TESForm* form = DAT_145a58160;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802c50

// @f4 0x140802c70
namespace f4m_140802c70 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58320;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802c70()
{
    TESForm* form = DAT_145a58320;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802c70

// @f4 0x140802c90
namespace f4m_140802c90 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58198;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802c90()
{
    TESForm* form = DAT_145a58198;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802c90

// @f4 0x140802cb0
namespace f4m_140802cb0 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a581d0;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802cb0()
{
    TESForm* form = DAT_145a581d0;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802cb0

// @f4 0x140802cd0
namespace f4m_140802cd0 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58208;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802cd0()
{
    TESForm* form = DAT_145a58208;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802cd0

// @f4 0x140802cf0
namespace f4m_140802cf0 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58240;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802cf0()
{
    TESForm* form = DAT_145a58240;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802cf0

// @f4 0x140802d10
namespace f4m_140802d10 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58278;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802d10()
{
    TESForm* form = DAT_145a58278;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802d10

// @f4 0x140802d30
namespace f4m_140802d30 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a582b0;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802d30()
{
    TESForm* form = DAT_145a582b0;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802d30

// @f4 0x140802d50
namespace f4m_140802d50 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a582e8;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802d50()
{
    TESForm* form = DAT_145a582e8;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802d50

// @f4 0x140802d70
namespace f4m_140802d70 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58358;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802d70()
{
    TESForm* form = DAT_145a58358;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802d70

// @f4 0x140802d90
namespace f4m_140802d90 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58390;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802d90()
{
    TESForm* form = DAT_145a58390;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802d90

// @f4 0x140802db0
namespace f4m_140802db0 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a583c8;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802db0()
{
    TESForm* form = DAT_145a583c8;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802db0

// @f4 0x140802dd0
namespace f4m_140802dd0 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58400;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* FUN_140802dd0()
{
    TESForm* form = DAT_145a58400;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802dd0

// @f4 0x140802df0
namespace f4m_140802df0 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a58470;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* FUN_140802df0()
{
    TESForm* form = DAT_145a58470;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802df0

// @f4 0x140802e10
namespace f4m_140802e10 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a58438;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* FUN_140802e10()
{
    TESForm* form = DAT_145a58438;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802e10

// @f4 0x140802e30
namespace f4m_140802e30 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a584a8;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* FUN_140802e30()
{
    TESForm* form = DAT_145a584a8;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802e30

// @f4 0x140802e50
namespace f4m_140802e50 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a584e0;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* FUN_140802e50()
{
    TESForm* form = DAT_145a584e0;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802e50

// @f4 0x140802e70
namespace f4m_140802e70 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a58518;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* FUN_140802e70()
{
    TESForm* form = DAT_145a58518;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802e70

// @f4 0x140802e90
namespace f4m_140802e90 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a58550;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* FUN_140802e90()
{
    TESForm* form = DAT_145a58550;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802e90
