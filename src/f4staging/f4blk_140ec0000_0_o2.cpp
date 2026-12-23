// src/f4staging/f4blk_140ec0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140ec02e0
namespace f4m_140ec02e0 {
// src: RTTI (.?AVPlayerCharacter@@); slot 139 takes a bool and returns an object (non-null tested)
class PlayerCharacterEventView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void* v139(bool flag);
};

// src: reasoned layout from this function: the event (its kind at +0x50, a 0/1 value at +0xD8)
struct PlayerEventData {
    uint8_t unk00[0x50];
    uint32_t kind;     // 50
    uint8_t unk54[0x84];
    uint32_t value;    // D8
};

// src: RTTI (PlayerCharacter's event-sink base at +0x48); fields from this function
struct PlayerCharacterSinkView {
    uint8_t unk000[0xdb6];
    uint8_t flagsDB6;   // DB6 (bit 4)
};

class PlayerCamera;
extern PlayerCamera* DAT_1458ceb28;                              // the player camera (modding community: PlayerCamera singleton)
bool FUN_14124e7f0(PlayerCamera* camera, bool flag);             // a camera state query
void FUN_140ebb0d0(PlayerCharacterEventView* player, bool value);  // applies it to the player
void FUN_140ebb890(PlayerCharacterEventView* player);             // the update when the event's value differs
int32_t FUN_140dc44b0(PlayerCharacterSinkView* sink, PlayerEventData** event);  // the base class's handler

// src: RTTI (slot 24 of PlayerCharacter's vtable for its base at +0x48); the function's name is not known. Updates the
// player from the camera when slot 139 gives an object, updates it again when a kind-2 event's value differs from
// the inverse of bit 4 at +0xDB6, then passes the event to the base handler.
int32_t FUN_140ec02e0(PlayerCharacterSinkView* sink, PlayerEventData** event)
{
    PlayerCharacterEventView* player = reinterpret_cast<PlayerCharacterEventView*>(reinterpret_cast<char*>(sink) - 0x48);
    if (player->v139(true)) {
        FUN_140ebb0d0(player, FUN_14124e7f0(DAT_1458ceb28, false));
    }
    PlayerEventData* data = *event;
    if (data && data->kind == 2 && (~(sink->flagsDB6 >> 4) & 1) != data->value) {
        FUN_140ebb890(player);
    }
    return FUN_140dc44b0(sink, event);
}
}   // namespace f4m_140ec02e0

// @f4 0x140ec04f0
namespace f4m_140ec04f0 {
class PlayerCharacter;

bool FUN_140ec04f0(const PlayerCharacter*)
{
    return false;
}
}   // namespace f4m_140ec04f0

// @f4 0x140ec0500
namespace f4m_140ec0500 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

unsigned __int64 FUN_140dc4520();

void FUN_140ec0500(void*, Arg1* apArg1)
{
	unsigned __int64 r0 = FUN_140dc4520();
	unsigned __int64 v0 = r0;
	apArg1->u8 = 0;
}
}   // namespace f4m_140ec0500

// @f4 0x140ec0530
namespace f4m_140ec0530 {
class Object;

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
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual unsigned char V142();
	char pad08[0x2f8];
	unsigned __int64 u300;
};

unsigned char FUN_140e71920(unsigned __int64, unsigned char, unsigned __int64);

unsigned char FUN_140ec0530(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned char r0 = apThis->V142();
	unsigned char r1 = FUN_140e71920(v0, !(unsigned char)r0, auiArg1);
	if ((unsigned char)r1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140ec0530

// @f4 0x140ec0590
namespace f4m_140ec0590 {
struct StringBuffer {
    char inlineBuffer[0x100];
    uint64_t field_100;
    char* heapData;
    uint32_t length;
    uint32_t capacity;
    char field_118[8];
};

struct PathOwner;

struct PlayerCharacter {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual bool HasOverridePath();
};

extern bool FUN_140dc48b0(PlayerCharacter* player, BSFixedString* result);
extern PathOwner* FUN_140f92990(PlayerCharacter* player);
extern void FUN_141b41ca0(BSFixedString* string);
extern bool FUN_1408023d0(PathOwner* owner, BSFixedString* path);
extern const char* FUN_141b41fe0(BSFixedString* string);
extern void FUN_141b457e0(const char* source, StringBuffer* first, StringBuffer* second);
extern bool FUN_140802910(const char* first, const char* second, StringBuffer* output);
extern void FUN_141b41e70(BSFixedString* string, const char* text);
extern void FUN_141b41e60(BSFixedString* string);

bool FUN_140ec0590(PlayerCharacter* player, BSFixedString* result) {
    bool resolved = false;
    if (player->HasOverridePath())
        return FUN_140dc48b0(player, result);
    PathOwner* owner = FUN_140f92990(player);
    BSFixedString path;
    FUN_141b41ca0(&path);
    if (FUN_1408023d0(owner, &path)) {
        StringBuffer directory;
        directory.heapData = 0;
        directory.length = 0;
        StringBuffer name;
        name.heapData = 0;
        name.length = 0;
        StringBuffer output;
        output.heapData = 0;
        output.length = 0;
        FUN_141b457e0(FUN_141b41fe0(&path), &directory, &name);
        if (FUN_140802910(directory.heapData ? directory.heapData : "", name.heapData ? name.heapData : "", &output)) {
            FUN_141b41e70(result, output.heapData ? output.heapData : "");
            resolved = true;
        }
    }
    FUN_141b41e60(&path);
    return resolved;
}
}   // namespace f4m_140ec0590

// @f4 0x140ec06d0
namespace f4m_140ec06d0 {
// addr: 0x140ec06d0
// src: reasoned, PC_PDB_2019 0x140ec06d0
// PlayerCharacter::GetBehaviorRootData
//
// Collects the actor's behavior roots, then (for active roots only) drops
// those that do not belong to the current first or third person view.

// One behavior graph root, 0x20 bytes.
struct BGSBehaviorRootData_140ec06d0
{
    void* pGraph;               // 00
    void* pRoot;                // 08
    void* pGraphManager;        // 10
    bool bFirstPerson;          // 18
};

// Scrap array of behavior roots: allocator block followed by the element count.
class BehaviorRootArray_140ec06d0
{
public:
    class iterator_140ec06d0
    {
    public:
        iterator_140ec06d0(BehaviorRootArray_140ec06d0& arArray, uint32_t auiIndex) : pItem(arArray.uiSize == 0 ? 0 : arArray.pData + auiIndex) {}
        ~iterator_140ec06d0() {}

        bool operator!=(const iterator_140ec06d0& arRHS) const { return pItem != arRHS.pItem; }
        iterator_140ec06d0& operator++() { ++pItem; return *this; }
        BGSBehaviorRootData_140ec06d0* operator->() const { return pItem; }

        BGSBehaviorRootData_140ec06d0* pItem;
    };

    // BSTArray::Remove
    void FUN_140ef29b0(uint32_t auiIndex, uint32_t auiCount);

    void* pScrapHeap;                       // 00
    BGSBehaviorRootData_140ec06d0* pData;   // 08
    uint32_t uiCapacity;                    // 10
    uint32_t uiPad14;                       // 14
    uint32_t uiSize;                        // 18
};

class Actor_140ec06d0
{
public:
    virtual ~Actor_140ec06d0();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual bool IsInThirdPerson() const;   // 142
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();

    // Actor::GetBehaviorRootData
    bool FUN_140dc4940(bool abOnlyCollectActiveRoots, BehaviorRootArray_140ec06d0& arBehaviorRootA) const;
};

class PlayerCharacter_140ec06d0 : public Actor_140ec06d0
{
public:
    bool FUN_140ec06d0(bool abOnlyCollectActiveRoots, BehaviorRootArray_140ec06d0& arBehaviorRootA) const;
};

bool PlayerCharacter_140ec06d0::FUN_140ec06d0(bool abOnlyCollectActiveRoots, BehaviorRootArray_140ec06d0& arBehaviorRootA) const
{
    bool bResult = Actor_140ec06d0::FUN_140dc4940(abOnlyCollectActiveRoots, arBehaviorRootA);
    if (bResult && abOnlyCollectActiveRoots)
    {
        BehaviorRootArray_140ec06d0::iterator_140ec06d0 iter(arBehaviorRootA, 0);
        while (abOnlyCollectActiveRoots && iter != BehaviorRootArray_140ec06d0::iterator_140ec06d0(arBehaviorRootA, arBehaviorRootA.uiSize))
        {
            if (iter->bFirstPerson != !IsInThirdPerson())
            {
                uint32_t uiIndex = (uint32_t)(iter.pItem - arBehaviorRootA.pData);
                arBehaviorRootA.FUN_140ef29b0(uiIndex, 1);
                iter = BehaviorRootArray_140ec06d0::iterator_140ec06d0(arBehaviorRootA, uiIndex);
            }
            else
            {
                ++iter;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140ec06d0

// @f4 0x140ec07b0
namespace f4m_140ec07b0 {
extern char DAT_1458d5118;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140ec07b0() const;
};

const void* BGSProcedureRangeExecState::FUN_140ec07b0() const
{
    return &DAT_1458d5118;
}
}   // namespace f4m_140ec07b0

// @f4 0x140ec0a90
namespace f4m_140ec0a90 {
extern bool DAT_143795e30;

extern bool FUN_140e47570(void* object);

struct Object
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

bool FUN_140ec0a90(Object* object)
{
    void* field = object->unknown300;
    if (field == nullptr)
        return false;
    if (DAT_143795e30)
        return FUN_140e47570(field);
    return false;
}
}   // namespace f4m_140ec0a90

// @f4 0x140ec0ac0
namespace f4m_140ec0ac0 {
extern "C" void FUN_140ae1e90(void* self, uint32_t a, uint8_t b, uint8_t c);
extern "C" void FUN_140e11bd0(void* self, void* obj);
extern "C" void* FUN_140ec3c10();
extern "C" void FUN_140ee94f0(void* self, void* holder);

extern "C" uint32_t DAT_145ac8b28;
extern "C" uint32_t DAT_145ac8b24;
extern "C" uint32_t DAT_1438cce04;
extern "C" void* DAT_1437320f8;

struct Cls_140ec0ac0 {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct RefCounted_140ec0ac0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Holder_140ec0ac0 {
    void* ptr;
    uint32_t flag;
};

extern "C" void FUN_140ec0ac0(void* self, Cls_140ec0ac0* obj)
{
    if (obj != nullptr) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x48);
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            bool r = reinterpret_cast<bool(*)(void*)>(vtbl[0x75])(p);
            if (r) {
                uint32_t eax;
                if ((DAT_145ac8b28 & 1U) == 0) {
                    DAT_145ac8b28 |= 1U;
                    DAT_145ac8b24 = DAT_1438cce04;
                    eax = DAT_1438cce04;
                } else {
                    eax = DAT_145ac8b24;
                }
                if (eax != obj->unk38) {
                    FUN_140ae1e90(DAT_1437320f8, 0, 1, 1);
                    DAT_145ac8b24 = obj->unk38;
                }
            }
        }
    }

    FUN_140e11bd0(self, obj);

    Holder_140ec0ac0 holder;
    holder.ptr = obj;
    if (obj != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_140ec0ac0*>(obj)->refCount);
    }
    holder.flag = 0;
    void* q = FUN_140ec3c10();
    FUN_140ee94f0(q, &holder);

    void* rc = holder.ptr;
    if (rc != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140ec0ac0*>(rc)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0])(rc, 1);
        }
    }
}
}   // namespace f4m_140ec0ac0

// @f4 0x140ec0ba0
namespace f4m_140ec0ba0 {
extern "C" void FUN_140e11ce0(void* self);
extern "C" void* FUN_140ec3c10();
extern "C" void FUN_140ee94f0(void* self, void* ref);

struct Ref_140ec0ba0 {
    void* vtable;
    volatile long refCount;
};

extern "C" void FUN_140ec0ba0(void* self, Ref_140ec0ba0* ref)
{
    FUN_140e11ce0(self);
    struct {
        Ref_140ec0ba0* ptr;
        int flag;
    } local;
    local.ptr = ref;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    local.flag = 1;
    void* obj = FUN_140ec3c10();
    FUN_140ee94f0(obj, &local);
    Ref_140ec0ba0* p = local.ptr;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*Fn)(Ref_140ec0ba0*, int);
            reinterpret_cast<Fn>(vt[0])(p, 1);
        }
    }
}
}   // namespace f4m_140ec0ba0

// @f4 0x140ec0c00
namespace f4m_140ec0c00 {
uint64_t FUN_140c6d3e0();
uint64_t FUN_140ec3c10();
uint64_t FUN_140ee94f0(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140ec0c00_4e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_140ec0c00(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
    };
    LocalHelperState1 localState1;
    FUN_140c6d3e0();
    localState1.value1 = arg2;
    if (!(arg2 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
    }
    localState1.value2 = 2;
    const uint64_t callResult361 = FUN_140ec3c10();
    const uint64_t callResult491 = FUN_140ee94f0(callResult361, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value541 = localState1.value1;
    if (value541 == 0) {
        return callResult491;
    } else {
        const uint32_t atomicValue641 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value541)->value));
        if (atomicValue641 != 0) {
            return callResult491;
        } else {
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value541);
            const uint64_t callResult781 = reinterpret_cast<DispatchInterface140ec0c00_4e*>(value541)->Invoke(1);
            return callResult781;
        }
    }
}
}   // namespace f4m_140ec0c00
