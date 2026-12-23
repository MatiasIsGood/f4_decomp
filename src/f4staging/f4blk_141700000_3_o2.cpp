// src/f4staging/f4blk_141700000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141703590
namespace f4m_141703590 {
// src: PC_PDB_2019 0x141703590
//
// BShkbUtils::LinkClipsAndSetupAnimationBindings: builds a resource loader over the caller's handle
// array, joins the project root with the project's animation path, hands everything to the clip
// loader, then reports the animation binding set's capability word.

extern char DAT_142c4bb83[];

class hkbCharacter;
class hkbCharacterSetup;
class hkbBehaviorGraph;
class hkbProjectData;
class hkbAnimationBindingSet;

// A fixed-length string: the characters live in the object, the pointer and the length follow them.
template <int N>
class BSStaticStringT
{
public:
    char          m_buffer[N];
    char          m_padToPointer[4];
    char*         m_pString;
    unsigned int  m_len;

    BSStaticStringT() : m_pString(0), m_len(0) {}

    char const* c_str() const { return m_pString ? m_pString : DAT_142c4bb83; }
};

namespace FilePathUtilities
{
    bool Join(char const* apLeft, char const* apRight, BSStaticStringT<260>& arOut);
}

// The animation binding set: a reference-counted object whose capability word sits at 0x18.
class hkbAnimationBindingSet
{
public:
    char          m_pad00[0x18];
    unsigned int  m_field18;   // 0x18
};

// A project string entry. Its character pointer carries a low tag bit that the accessor strips.
class hkbProjectString
{
public:
    char   m_pad00[0x50];
    char*  m_pTaggedString;   // 0x50

    char const* GetText() const { return (char const*)((uintptr_t)m_pTaggedString & ~(uintptr_t)1); }
};

// The project data: the string entry table and the animation database entry the loader reads.
class hkbProjectData
{
public:
    char               m_pad00[0x20];
    hkbProjectString*  m_pStrings;   // 0x20
    char               m_pad28[0xb0 - 0x28];
    void*              m_pDBEntry;   // 0xb0
};

// The setup's animation database holder.
class hkbSetupDB
{
public:
    char   m_pad00[0xb0];
    void*  m_pDBEntry;   // 0xb0
};

// The character setup: the generator output/behavior graph pointers and the database holder.
class hkbCharacterSetup
{
public:
    char          m_pad00[0x20];
    void*         m_field20;   // 0x20
    char          m_pad28[0x38 - 0x28];
    void*         m_field38;   // 0x38
    hkbSetupDB*   m_pDB;       // 0x40
};

class hkbCharacter
{
public:
    char                    m_pad00[0x78];
    hkbCharacterSetup*      m_setup;              // 0x78
    hkbBehaviorGraph*       m_behaviorGraph;      // 0x80
    hkbProjectData*         m_projectData;        // 0x88
    hkbAnimationBindingSet* m_animationBindingSet; // 0x90

    hkbAnimationBindingSet* accessAnimationBindingSet();
};

// The caller's handle array and the annotation-to-event-id map: only their addresses are used here.
class BSTArrayHandles
{
public:
    char m_pad00[0x10];
};

class BSTHashMapEvents
{
public:
    char m_pad00[0x30];
};

// The resource loader: constructed in place, torn down before the result is returned.
extern "C" void* FUN_14170b6c0(void* pThis, void* pHandles);
extern "C" void  FUN_1417061f0(void* pThis);

// Loads the clips for the project into the character's binding set.
extern "C" void FUN_1417079f0(void* apDBEntry, hkbAnimationBindingSet* apBindingSet, void* apLoader,
                              hkbBehaviorGraph* apBehaviorGraph, char const* apPath,
                              BSTHashMapEvents const* apEvents, void* apField20,
                              bool* apbHasUserControlledGenerators);

unsigned int FUN_141703590(char const* apProjectRootPath, hkbCharacter& arCharacter,
                           BSTHashMapEvents const& arAnnotationToEventIdMap, BSTArrayHandles& arHandleA,
                           bool& arbHasUserControlledGenerators)
{
    char loader[0x80];
    FUN_14170b6c0(loader, &arHandleA);

    void*             pField20 = arCharacter.m_setup->m_field20;
    hkbBehaviorGraph* behaviorGraph = arCharacter.m_behaviorGraph;
    hkbSetupDB*       pDB = arCharacter.m_setup->m_pDB;
    hkbProjectData*   projectData = arCharacter.m_projectData;

    hkbAnimationBindingSet* bindingSet = arCharacter.accessAnimationBindingSet();

    BSStaticStringT<260> path;
    hkbProjectData* __restrict pd = projectData;
    FilePathUtilities::Join(apProjectRootPath, pd->m_pStrings->GetText(), path);

    if (pDB->m_pDBEntry)
    {
        FUN_1417079f0(pDB->m_pDBEntry, bindingSet, loader, behaviorGraph, path.c_str(),
                      &arAnnotationToEventIdMap, pField20, &arbHasUserControlledGenerators);
    }

    hkbAnimationBindingSet* result = arCharacter.m_animationBindingSet;
    if (!result)
    {
        result = arCharacter.m_setup ? (hkbAnimationBindingSet*)arCharacter.m_setup->m_field38 : 0;
    }
    unsigned int capabilities = result->m_field18;

    FUN_1417061f0(loader);
    return capabilities;
}
}   // namespace f4m_141703590

// @f4 0x1417036c0
namespace f4m_1417036c0 {
void FUN_141706c60(void*);
void FUN_141707050(void*);
void FUN_14173dce0(void*);

void FUN_1417036c0(void* apArg1)
{
    FUN_141706c60(apArg1);
    FUN_14173dce0(apArg1);
    FUN_141707050(apArg1);
}
}   // namespace f4m_1417036c0

// @f4 0x1417039f0
namespace f4m_1417039f0 {
struct State_1417039f0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    uint64_t unk38;   
    uint64_t unk40;   
    uint64_t unk48;   
    uint64_t unk50;   
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    uint64_t unk80;   
    uint64_t unk88;   
    uint64_t unk90;   
    uint64_t unk98;   
    uint64_t unka0;   
    uint64_t unka8;   
    uint64_t unkb0;   
    uint64_t unkb8;   
    uint64_t unkc0;   
    uint64_t unkc8;   
    uint64_t unkd0;   
    uint64_t unkd8;   
    uint64_t unke0;   
    uint64_t unke8;   
    uint64_t unkf0;   
    uint64_t unkf8;   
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
    uint8_t unk1a8;   
    uint8_t unk1a9;   
    uint8_t unk1aa;   
    bool unk1ab;      
};

struct Expression_1417039f0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    uint64_t unk38;   
    uint64_t unk40;   
    uint64_t unk48;   
    uint64_t unk50;   
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    void* unk80;      
    uint64_t unk88;   
    uint64_t unk90;   
    uint64_t unk98;   
    uint64_t unka0;   
    uint64_t unka8;   
    uint64_t unkb0;   
    uint64_t unkb8;   
    uint64_t unkc0;   
    uint64_t unkc8;   
    uint64_t unkd0;   
    uint64_t unkd8;   
};

struct Params_1417039f0
{
    float unk00;      
    uint8_t unk04;    
    uint8_t unk05;    
    uint8_t unk06;    
    uint8_t unk07;    
    bool unk08;       
    uint8_t unk09;    
    uint8_t unk0a;    
    uint8_t unk0b;    
    uint8_t unk0c;    
};

struct Functor_1417039f0
{
    const void* unk00; 
};

extern const void* const DAT_142dc1d70[];

void FUN_1417036f0(State_1417039f0* state);
void FUN_141709f40(State_1417039f0* state, void* source, uint8_t flag, uint8_t value, uint8_t flag2);
void FUN_14187dae0(Expression_1417039f0* expression);
void FUN_14187e500(Expression_1417039f0* expression, State_1417039f0* state);
void FUN_1418b1000(Expression_1417039f0* expression);
void FUN_14172aff0(Params_1417039f0* params, Expression_1417039f0* expression, Functor_1417039f0* functor);
void FUN_14187dd20(Expression_1417039f0* expression);

void FUN_1417039f0(State_1417039f0* state, void* source, bool value)
{
    Params_1417039f0 params;
    Expression_1417039f0 first;
    Expression_1417039f0 second;

    state->unk1ab = true;
    FUN_1417036f0(state);
    FUN_141709f40(state, source, 1, value, 1);

    FUN_14187dae0(&second);
    FUN_14187e500(&second, state);
    FUN_1418b1000(&second);

    FUN_14187dae0(&first);
    FUN_14187e500(&first, state);

    if (first.unk80 != 0)
    {
        Functor_1417039f0 functor;
        params.unk04 = 0;
        params.unk05 = 1;
        params.unk06 = 1;
        params.unk07 = 1;
        params.unk00 = 0.0f;
        functor.unk00 = DAT_142dc1d70;
        params.unk09 = 1;
        params.unk0a = 1;
        params.unk0b = 0;
        params.unk0c = 0;
        params.unk08 = true;
        FUN_14172aff0(&params, &first, &functor);
    }

    FUN_14187dd20(&first);
    FUN_14187dd20(&second);
}
}   // namespace f4m_1417039f0

// @f4 0x141703b00
namespace f4m_141703b00 {
struct hkbNode;
struct hkbSymbolIdMap;
struct hkbStateMachine;
struct hkbBehaviorReferenceGenerator;

// Layout from the class definition of the target's build. // src: PDB 1.10.155
struct hkbBehaviorGraph
{
    uint8_t pad00[0x40];
    uint16_t volatile m_id;             // 0x40
    uint8_t pad42[0x166];
    uint16_t volatile m_nextUniqueId;   // 0x1a8
    uint8_t pad1aa[1];
    uint8_t volatile m_isLinked; // 0x1ab
    uint8_t pad1ac[4];
};

// A visited node as far as this routine is concerned. // src: PDB 1.10.155
struct hkbNode
{
    uint8_t pad00[0x40];
    uint16_t m_id;             // 0x40
    uint8_t pad42[1];
    uint8_t m_typeStorage;     // 0x43
    uint8_t pad44[0x3c];
};

struct BSTObjectArenaStub
{
    uint8_t data[0x40];
};

struct BSTBTreePolicyStub
{
    uint8_t data[0x30];
};

struct GraphTraverser
{
    BSTObjectArenaStub visitQueue;    // 0x00
    BSTBTreePolicyStub seenNodes;     // 0x40
};

struct BShkbUtils
{
    static void ClearLoadedBehaviorInfo(hkbBehaviorGraph& arBehavior);
};

struct ZeroHolder
{
    int value;
};

void FUN_14173cdb0(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void FUN_14173ce40(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void FUN_14173cd20(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void FUN_14173ced0(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void FUN_141705c30(GraphTraverser* traverser, int count, hkbNode* node);
hkbNode* FUN_141705d60(GraphTraverser* traverser);
hkbStateMachine& FUN_1416fcbe0();
void FUN_1418a9dc0(hkbBehaviorReferenceGenerator* node, hkbBehaviorGraph* behavior);
void FUN_1416351a0(BSTBTreePolicyStub* policy);
void FUN_141635740(BSTObjectArenaStub* arena);

// src: PC_PDB_2019 0x141703b00
void BShkbUtils::ClearLoadedBehaviorInfo(hkbBehaviorGraph& arBehavior)
{
    arBehavior.m_isLinked = 0;

    GraphTraverser traverser;
    ZeroHolder zero;
    zero.value = 0;

    arBehavior.m_id = (uint16_t)zero.value;
    arBehavior.m_nextUniqueId = (uint16_t)zero.value;

    FUN_14173cdb0(&arBehavior, nullptr);
    FUN_14173ce40(&arBehavior, nullptr);
    FUN_14173cd20(&arBehavior, nullptr);
    FUN_14173ced0(&arBehavior, nullptr);

    FUN_141705c30(&traverser, zero.value + 12, (hkbNode*)&arBehavior);

    hkbNode* node = FUN_141705d60(&traverser);
    while (node != nullptr)
    {
        hkbStateMachine* templateMachine = &FUN_1416fcbe0();
        int id = node != (hkbNode*)templateMachine ? 0 : node->m_id;
        bool clearBehavior = node->m_typeStorage == 2;
        node->m_id = (uint16_t)id;
        if (clearBehavior)
            FUN_1418a9dc0((hkbBehaviorReferenceGenerator*)node, nullptr);
        node = FUN_141705d60(&traverser);
    }

    FUN_1416351a0(&traverser.seenNodes);
    FUN_141635740(&traverser.visitQueue);
}
}   // namespace f4m_141703b00

// @f4 0x141703be0
namespace f4m_141703be0 {
void* FUN_141709f40(void* a, void* b, void* c, void* d, bool e);

// src: reasoned; FUN_141709f40 with null third and fourth arguments and false fifth. Name unknown.
void* FUN_141703be0(void* a, void* b)
{
    return FUN_141709f40(a, b, 0, 0, false);
}
}   // namespace f4m_141703be0

// @f4 0x141703c00
namespace f4m_141703c00 {
struct Result0;
struct Type1_b8;

struct Result0
{
	char pad00[0x88];
	unsigned char u88;
	char pad89[0x2f];
	Type1_b8* pb8;
};

struct Type1_b8
{
	unsigned int u0;
	unsigned int u4;
};

extern unsigned char DAT_14382e070;
Result0* FUN_14173c040(unsigned __int64, unsigned int);
unsigned int FUN_141b12db0();
void FUN_14187e500(unsigned __int64, Result0*);

Result0* FUN_141703c00(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Result0* r0 = FUN_14173c040(auiArg1, 0);
	if (r0)
	{
	Type1_b8* v0 = r0->pb8;
	if (v0)
	{
	if (DAT_14382e070)
	{
	unsigned int r1 = FUN_141b12db0();
	v0->u0 = (unsigned int)r1;
	v0->u4 = (unsigned int)r1;
	}
	}
	r0->u88 = 1;
	}
	FUN_14187e500(auiArg0, r0);
	return r0;
}
}   // namespace f4m_141703c00
