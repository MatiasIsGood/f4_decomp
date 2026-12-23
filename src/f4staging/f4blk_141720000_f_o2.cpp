// src/f4staging/f4blk_141720000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14172f2f0
namespace f4m_14172f2f0 {
// src: PDB 1.10.155
struct hkbBehaviorGraph;
struct hkRefPtrBehaviorGraph
{
    hkbBehaviorGraph* m_pntr;
};

// src: PDB 1.10.155
struct hkbCharacter
{
    char m_base[0x10];
    char m_nearbyCharacters[0x10];
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    char m_pad2c[4];
    void* m_generatorOutput;
    void* m_name;
    void* m_ragdollDriver;
    void* m_ragdollInterface;
    void* m_characterControllerDriver;
    void* m_footIkDriver;
    void* m_handIkDriver;
    void* m_dockingDriver;
    void* m_aiControlDriver;
    void* m_setup;
    hkRefPtrBehaviorGraph m_behaviorGraph;
};

// src: PDB 1.10.155
struct GraphInspectionConfiguration
{
    float fOffsetTime;
    bool bCheckClips;
    bool bCheckStateMachines;
    bool bUpdateBehavior;
    bool bRecurseAllBlenderChildren;
    bool bCheckModifiers;
    bool bInitiallyInactive;
    bool bCheckAllMSGChildren;
    bool bActivateWhileRecursing;
    bool bRestoring;
};

// src: PDB 1.10.155
struct SaveDataRestoreFunctor
{
    const unsigned char* __vftable;
    const void* rDataToLoadC;
    const void* rEventToIDC;
    unsigned char SaveVersionC;
};

extern const unsigned char DAT_142dc2808[];

extern void FUN_14172aff0(GraphInspectionConfiguration* aConfig,
                          hkbCharacter* aCharacter,
                          SaveDataRestoreFunctor* aFunctor);

// Restores saved behavior data when the character has a behavior graph.
// src: PDB 1.10.155 BShkbUtils::RestoreSaveInformation
void FUN_14172f2f0(hkbCharacter* arCharacter, const void* arLoadData,
                   const void* arEventToID, unsigned char aSaveVersionC)
{
    if (arCharacter->m_behaviorGraph.m_pntr == nullptr)
        return;

    GraphInspectionConfiguration config;
    SaveDataRestoreFunctor setupFunctor;

    setupFunctor.rDataToLoadC = arLoadData;
    config.fOffsetTime = 0.0f;
    config.bCheckClips = true;
    config.bCheckStateMachines = true;
    config.bUpdateBehavior = true;
    config.bRecurseAllBlenderChildren = false;
    config.bInitiallyInactive = false;
    config.bCheckAllMSGChildren = false;
    config.bActivateWhileRecursing = false;
    config.bRestoring = true;
    config.bCheckModifiers = true;
    setupFunctor.__vftable = DAT_142dc2808;
    setupFunctor.rEventToIDC = arEventToID;
    setupFunctor.SaveVersionC = aSaveVersionC;

    FUN_14172aff0(&config, arCharacter, &setupFunctor);
}
}   // namespace f4m_14172f2f0

// @f4 0x14172f360
namespace f4m_14172f360 {
// src: PC_PDB_2019 0x14172f360
class BSFixedString {
public:
    BSFixedString(const char* s) throw();
    ~BSFixedString() throw();
    const char* p;
};
struct BSTObjectArenaScrapAlloc {};
template<class T, class A, unsigned N> class BSTObjectArena { public: char pad[16]; };
template<class T, class A, unsigned N>
unsigned int AddUnique(BSTObjectArena<T, A, N>& arr, const T& v) throw();

class hkReferencedObject {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void deleteThisInternal();
    long m_refDword;
    void addReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur + 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
        }
    }
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
struct IdleNode { char pad0[0x30]; unsigned char flags; char pad1[0x43 - 0x31]; unsigned char type; char pad2[0x90 - 0x44]; unsigned long long name; };
struct IdleEntry { void* pad; IdleNode* node; };
struct IdleArray { IdleEntry** data; int size; };
struct hkbCharacter_sub : public hkReferencedObject { char pad[0xe0 - 0x10]; IdleArray* idles; char pad2[0x1aa - 0xe8]; char active; };
class hkbCharacter { public: char pad[0x80]; hkbCharacter_sub* sub; };
bool FUN_14172f360(const hkbCharacter& arCharacterC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arIdleFilenameA)
{
    bool added = false;
    hkbCharacter_sub* s = arCharacterC.sub;
    if (s) {
        s->addReference();
        if (s->active) {
            IdleEntry** it = s->idles->data;
            IdleEntry** end = it + s->idles->size;
            for (; it != end; ++it) {
                IdleEntry* e = *it;
                if (e && e->node) {
                    IdleNode* n = e->node;
                    if (n->type == 4 && (n->flags & 8)) {
                        AddUnique(arIdleFilenameA, BSFixedString((const char*)(n->name & ~1ULL)));
                        added = true;
                    }
                }
            }
        }
        s->removeReference();
    }
    return added;
}
}   // namespace f4m_14172f360

// @f4 0x14172f480
namespace f4m_14172f480 {
// Copies the name of entry index (its tagged text pointer at +0x60, low bit masked off) into the caller's string and
// reports whether the result is non-empty. Real name unknown.

// src: symbol map (BSFixedString(const char*) and ~BSFixedString are bound)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString() throw();

    const char* data;
};

void FUN_141b41fc0(BSFixedString* string, const BSFixedString& rhs) throw();   // BSFixedString assignment
uint32_t FUN_141b42170(const BSFixedString* string);                   // length

struct NamedEntry14172f480
{
    char unk00[0x60];
    uintptr_t nameBits;   // 60 (low bit is a flag)
};

struct NamedEntries14172f480
{
    bool GetName(int32_t index, BSFixedString& name) const;

    char unk00[0xd0];
    NamedEntry14172f480** entries;   // d0
    int32_t count;                   // d8
};

bool NamedEntries14172f480::GetName(int32_t index, BSFixedString& name) const
{
    if (index >= 0 && index < count)
        FUN_141b41fc0(&name, BSFixedString((const char*)(entries[index]->nameBits & ~(uintptr_t)1)));
    return FUN_141b42170(&name) != 0;
}
}   // namespace f4m_14172f480

// @f4 0x14172f4f0
namespace f4m_14172f4f0 {
extern "C" int FUN_14189bb90(void* self);
extern "C" void* FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b41fc0(void* self, void* other);
extern "C" int FUN_141b42170(void* self);

struct Cls_14172f4f0 {
    uint8_t unk00[0xd0];
    void** unk_d0;
    int unk_d8;
};

extern "C" bool FUN_14172f4f0(Cls_14172f4f0* self, void* a2, void* out)
{
    int idx = FUN_14189bb90(self);
    if (idx >= 0 && idx < self->unk_d8) {
        void* entry = self->unk_d0[idx];
        const char* str = reinterpret_cast<const char*>(
            reinterpret_cast<uintptr_t>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 0x60)) & ~1ULL);
        uint8_t tmp[8];
        void* r = FUN_141b41d40(tmp, str);
        FUN_141b41fc0(out, r);
        FUN_141b41e60(tmp);
    }
    return FUN_141b42170(out) != 0;
}
}   // namespace f4m_14172f4f0

// @f4 0x14172f570
namespace f4m_14172f570 {
struct NameKey;

bool FUN_141b42020(const NameKey* name, uintptr_t other);

// A named entry; bit 0 of the name pointer is a flag.
struct NamedSlot
{
    uint8_t pad00[0x60];
    uintptr_t taggedName;  // 0x60
    int32_t id;            // 0x68
};

struct SlotTable
{
    uint8_t pad00[0xd0];
    NamedSlot** slots;  // 0xd0
    int32_t count;      // 0xd8

    int32_t FUN_14172f570(const NameKey* name);
};

// Returns the ID of the first slot whose name matches, or -1.
int32_t SlotTable::FUN_14172f570(const NameKey* name)
{
    int32_t id = -1;
    for (int32_t i = 0; i < count && id == -1; ++i)
    {
        NamedSlot* slot = slots[i];
        if (FUN_141b42020(name, slot->taggedName & ~(uintptr_t)1))
            id = slot->id;
    }
    return id;
}
}   // namespace f4m_14172f570

// @f4 0x14172f700
namespace f4m_14172f700 {
class BSBehaviorGraphSwapSingleton;
class BShkbAnimationGraph;
struct SubgraphIdentifier;
class hkbBehaviorGraph;
namespace BShkbAnimationGraphHelpers { BShkbAnimationGraph * GetGraphFromRootBehavior(hkbBehaviorGraph const &); }
int FUN_14172f700(uint8_t *a1,int64_t a2,int64_t *a3, uint8_t *a4);
class BSBehaviorGraphSwapSingleton {
public:
    bool GetSubGraphID(BShkbAnimationGraph &, unsigned __int64, SubgraphIdentifier &);
};

extern uint8_t * DAT_145a58600;
uint8_t FUN_1414a5bd0(int64_t *);

bool FUN_141b42020(uint8_t *, char *);

int FUN_14172f700(uint8_t *a1,int64_t a2,int64_t *a3, uint8_t *a4)
{
    int64_t v1;
    bool v2;
    uint8_t *v3;
    int64_t v4;
    int v5;
    int v6;
    int v7;
    int64_t v8;
    int64_t home_10;
    int64_t *home_18;
    uint8_t *home_20;

    v7 = -1;
    v5 = 1;
    v6 = -1;
    if (1 < *(int *)(a2 + 0xd8)) {
        v8 = 8;
        home_18 = a3;
        home_20 = a4;
        do {
            if (v7 != -1) break;
            v3 = ((uint8_t *)(BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(*(hkbBehaviorGraph const *)(a1))));
            v1 = *(int64_t *)(v8 + *(int64_t *)(a2 + 0xd0));
            v4 = *(int64_t *)(v1 + 0x58);
            if ((v4 == 0) || (*(char *)(v4 + 0x43) != '\x01')) {
                v4 = 0;
            }
            FUN_1414a5bd0(&home_10);
            if (!((((v3 == (uint8_t *)0x0) || (v4 == 0)) || (v2 = ((BSBehaviorGraphSwapSingleton *)(DAT_145a58600))->GetSubGraphID(*(BShkbAnimationGraph *)(v3), *(uint64_t *)(v4 + 0x30), *(SubgraphIdentifier *)((uint8_t *)&home_10)), !v2)) || (home_10 != *home_18))) {
                v7 = *(int *)(v1 + 0x68);
            }
            else {
                if ((v6 == -1) && (v2 = FUN_141b42020(home_20, (char *)(*(uint64_t *)(v1 + 0x60) & 0xfffffffffffffffe)), v2)) {
                    v6 = *(int *)(v1 + 0x68);
                }
            }
            v5 = v5 + 1;
            v8 = v8 + 8;
        } while (v5 < *(int *)(a2 + 0xd8));
    }
    return (v7 != -1 ? v7 : v6);
}
}   // namespace f4m_14172f700

// @f4 0x14172f840
namespace f4m_14172f840 {
// Private minimal layouts: the shared headers do not define these yet.
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

void FUN_1414a5bd0(SubgraphIdentifier* self); // SubgraphIdentifier::SubgraphIdentifier

class BShkbAnimationGraph;
class hkbNode {
public:
    char pad0[0xd0];
};

struct SubgraphExtra {
    char pad0[0x40];
    uint16_t flags;
};

struct SubgraphNode {
    char pad0[0x30];
    uint64_t subgraphKey;
    char pad1[0x0b];
    uint8_t nodeKind;
    char pad2[0x7c];
    SubgraphExtra* extra;
};

struct hkbStateMachineStateInfo {
    char pad0[0x58];
    SubgraphNode* node;
};

struct StateArray {
    hkbStateMachineStateInfo** data;
    int size;
    hkbStateMachineStateInfo* operator[](int index) const { return data[index]; }
};

class hkbStateMachine : public hkbNode {
public:
    StateArray states;
};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* templateNode) const;
};

class BSBehaviorGraphSwapSingleton {
public:
    bool GetSubGraphID(BShkbAnimationGraph& graph, uint64_t key, SubgraphIdentifier& out);
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph* GetGraphFromRootBehavior(const hkbBehaviorGraph& root);
}
namespace BSBehaviorGraphSwapUtils {
hkbStateMachine& GetTemplateStateMachine();
}
extern BSBehaviorGraphSwapSingleton* DAT_145a58600;

namespace {
// src: PC_PDB_2019 0x14172f840
unsigned short GetSubgraphNodeIDPrefix(const hkbBehaviorGraph& arRootBehavior, const SubgraphIdentifier& arIdentifierC)
{
    short prefix = 0;
    hkbStateMachine* machine = static_cast<hkbStateMachine*>(arRootBehavior.getNodeClone(&BSBehaviorGraphSwapUtils::GetTemplateStateMachine()));
    int i = 1;
    do {
        if (!machine || i >= machine->states.size)
            break;
        BShkbAnimationGraph* graph = BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(arRootBehavior);
        hkbStateMachineStateInfo* state = machine->states[i];
        SubgraphNode* node = (state->node && state->node->nodeKind == 1) ? state->node : 0;
        SubgraphIdentifier identifierToTest;
        FUN_1414a5bd0(&identifierToTest);
        if (graph && node && DAT_145a58600->GetSubGraphID(*graph, node->subgraphKey, identifierToTest)
            && identifierToTest.ulIdentifier == arIdentifierC.ulIdentifier) {
            prefix = node->extra ? (node->extra->flags & ~0x1ff) : 0;
        }
        ++i;
    } while (prefix == 0);
    return prefix;
}
}
}   // namespace f4m_14172f840

// @f4 0x14172f950
namespace f4m_14172f950 {
// src: PC_PDB_2019 0x14172f950 `anonymous namespace'::ValidateFromStateMachineID
class BSFixedString;
bool operator==(const BSFixedString& a, const char* b);
bool operator!=(const BSFixedString& a, const char* b);
struct SM14172f950 { char pad[0x38]; unsigned __int64 name; unsigned short id; }; // src: reasoned
struct SMInfo14172f950 { SM14172f950* sm; char pad[0x28]; }; // src: reasoned
class hkbBehaviorGraph { public:
class GlobalTransitionData : public hkReferencedObject { // src: reasoned
public:
    SMInfo14172f950* infos; int count; char pad[0x34];
    hkMapBase<hkUlong, hkUlong> map;
};
    const GlobalTransitionData* getGlobalTransitionData() const; };

void FUN_14172f950(const hkbBehaviorGraph& arRootBehaviorC, const BSFixedString& arNameC, short& arStateMachineID)
{
    const hkbBehaviorGraph::GlobalTransitionData* data = arRootBehaviorC.getGlobalTransitionData();
    if (data) {
        data->addReference();
        const SM14172f950* sm = (const SM14172f950*)data->map.getWithDefault((unsigned short)arStateMachineID, 0);
        if (!sm || arNameC != (const char*)(sm->name & ~1ULL)) {
            bool found = false;
            for (short i = 0; i < data->count; ++i) {
                if (found) break;
                const SM14172f950* e = data->infos[i].sm;
                if (e && ((e->id ^ (unsigned short)arStateMachineID) & 0xfe00) == 0 && arNameC == (const char*)(e->name & ~1ULL)) {
                    arStateMachineID = e->id;
                    found = true;
                }
            }
        }
        data->removeReference();
    }
}
}   // namespace f4m_14172f950

// @f4 0x14172fc80
namespace f4m_14172fc80 {
struct Head_14172fc80
{
    char data[0x10];
};

struct Sub_14172fc80
{
    char pad00[8];
    uint32_t count;     // 0x08
};

struct Holder_14172fc80 : public Head_14172fc80, public Sub_14172fc80
{
};

struct Entry_14172fc80
{
    char pad00[0x50];
    Holder_14172fc80* holder;   // 0x50
};

struct Owner_14172fc80
{
    char pad00[0x68];
    void* handler;              // 0x68
};

struct Object_14172fc80
{
    char pad00[0xc0];
    int key;                    // 0xc0
    char pad0c4[0xc];
    Entry_14172fc80** entries;  // 0xd0
    char pad0d8[8];
    Holder_14172fc80* extra;    // 0xe0
    char pad0e8[0x18];
    char first[0x10];           // 0x100
    char second[0x10];          // 0x110
};

struct Context_14172fc80
{
    char pad00[0xc8];
    Owner_14172fc80* owner;     // 0xc8
};

int FUN_14189bb90(Object_14172fc80* object, int key);
int FUN_141730840(void* handler, Object_14172fc80* object, Sub_14172fc80* list, void* slot, bool flag, void* out);

int FUN_14172fc80(Context_14172fc80* context, Object_14172fc80* object, void* out)
{
    int result = 0;
    if (context->owner && context->owner->handler)
    {
        void* handler = context->owner->handler;
        int index = FUN_14189bb90(object, object->key);
        Holder_14172fc80* holder = object->entries[index]->holder;
        if (holder && holder->count)
            result = FUN_141730840(handler, object, holder, object->first, false, out);
        Holder_14172fc80* extra = object->extra;
        if (extra)
        {
            Sub_14172fc80* list = extra;
            if (list && list->count)
                result += FUN_141730840(handler, object, list, object->second, true, out);
        }
    }
    return result;
}
}   // namespace f4m_14172fc80
