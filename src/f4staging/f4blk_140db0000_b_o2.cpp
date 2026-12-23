// src/f4staging/f4blk_140db0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dbb280
namespace f4m_140dbb280 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class NiCamera;

// src: PC_PDB_2019 (NiUpdateData)
class NiUpdateData
{
public:
    NiUpdateData(float afTime, uint32_t auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;                // 00
    NiCamera* pCamera;          // 08
    uint32_t uiFlags;           // 10
    uint32_t uiRenderObjects;   // 14
    uint32_t uiFadeNodeDepth;   // 18
};

// src: PC_PDB_2019
class NiAVObject
{
public:
    void Update(NiUpdateData& arData) throw();
};

class AIProcess;

// Main::MenuRootCamera  src: PC_PDB_2019
NiCamera* FUN_140d3c6b0() throw();

// AIProcess::ForEachMuzzleFlash<lambda>  src: PC_PDB_2019 (the lambda type can't be named here)
struct UpdateMuzzleFlashFunctor
{
    class Actor* pActor;
};
void FUN_140dd97d0(AIProcess* apProcess, UpdateMuzzleFlashFunctor* apFunctor) throw();

// global settings object; bit 1 of +0x360 asks for immediate scene graph updates
struct UpdateSettings
{
    char m_unk000[0x360];
    bool GetImmediateSceneGraphUpdates() const { return (uiFlags >> 1) & 1; }

    uint32_t uiFlags;   // 360
};
extern UpdateSettings* DAT_145a73360;

// the frame's update time
extern float DAT_1458d08b4;

// src: PC_PDB_2019 (TESObjectREFR vtable; slot 140 is Get3D() const)
class Actor
{
public:
    enum
    {
        FLAG_UPDATE_SCENE_GRAPH = 1
    };

    virtual ~Actor();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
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
    virtual NiAVObject* Get3D() const throw();

    void UpdateSceneGraph(bool abSkipQueue) throw();

    char m_unk008[0x2c8];
    uint32_t m_uFlags;          // 2d0
    char m_unk2d4[0x2c];
    AIProcess* pCurrentProcess; // 300
};

// src: PC_PDB_2019 0x140dbb280
void Actor::UpdateSceneGraph(bool abSkipQueue) throw()
{
    MemoryContextScope scope(0x65);
    if (!abSkipQueue && !DAT_145a73360->GetImmediateSceneGraphUpdates())
    {
        m_uFlags |= FLAG_UPDATE_SCENE_GRAPH;
        return;
    }
    NiAVObject* p3D = Get3D();
    if (p3D)
    {
        NiUpdateData updateData(DAT_1458d08b4, 0x301);
        updateData.pCamera = FUN_140d3c6b0();
        p3D->Update(updateData);
        UpdateMuzzleFlashFunctor functor = { this };
        FUN_140dd97d0(pCurrentProcess, &functor);
    }
}
}   // namespace f4m_140dbb280

// @f4 0x140dbb370
namespace f4m_140dbb370 {
struct Cls_140dbb370 {
    uint8_t unk00[0x130];
    uint32_t unk130;
    uint8_t unk134[0x2d0 - 0x134];
    uint32_t unk2d0;
    uint8_t unk2d4[0x43c - 0x2d4];
    uint32_t unk43c;
};

extern "C" void FUN_140dbb370(Cls_140dbb370* self)
{
    uint32_t eax = self->unk2d0;
    uint8_t dil = 1;
    if ((dil & static_cast<uint8_t>(eax >> 0x1f)) != 0) {
        goto skip;
    }
    {
        void** vtbl = *reinterpret_cast<void***>(self);
        bool r = reinterpret_cast<bool(*)(void*, uint32_t)>(vtbl[0xc0])(self, 0);
        if (!r) {
            goto cont;
        }
    }
skip:
    dil = 0;
cont:
    {
        uint32_t eax2 = self->unk130;
        uint32_t ecx = (eax2 >> 0x15) & 0xf;
        if (ecx != 0) {
            uint32_t edi = dil;
            if (ecx != 7) {
                edi = 0;
            }
            dil = static_cast<uint8_t>(edi);
        }
        if ((eax2 & 0x1e0000U) != 0x60000U && dil != 0) {
            self->unk43c |= 0x2000U;
            return;
        }
        self->unk43c &= 0xffffdfffU;
    }
}
}   // namespace f4m_140dbb370

// @f4 0x140dbb4e0
namespace f4m_140dbb4e0 {
// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class ActorPackageRefCounted {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer, released by hand)
struct ActorPackagePointer {
    ActorPackageRefCounted* object;
};

// src: RTTI (.?AVActor@@); slot 292 gives the value the lookup uses
class ActorPackageActorView {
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
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    virtual void v256();
    virtual void v257();
    virtual void v258();
    virtual void v259();
    virtual void v260();
    virtual void v261();
    virtual void v262();
    virtual void v263();
    virtual void v264();
    virtual void v265();
    virtual void v266();
    virtual void v267();
    virtual void v268();
    virtual void v269();
    virtual void v270();
    virtual void v271();
    virtual void v272();
    virtual void v273();
    virtual void v274();
    virtual void v275();
    virtual void v276();
    virtual void v277();
    virtual void v278();
    virtual void v279();
    virtual void v280();
    virtual void v281();
    virtual void v282();
    virtual void v283();
    virtual void v284();
    virtual void v285();
    virtual void v286();
    virtual void v287();
    virtual void v288();
    virtual void v289();
    virtual void v290();
    virtual void v291();
    virtual void* v292();
};

// src: RTTI (Actor's base at +0x48); fields from this function
struct ActorPackageSinkView {
    uint8_t unk000[0x2b8];
    void* unk2B8;   // 2B8
};

class ActorPackageManager;
extern ActorPackageManager* DAT_145ac6b68;                                                         // the manager asked
bool FUN_140df5bf0(ActorPackageManager* manager, void* value, ActorPackagePointer* result) throw();  // the lookup
void FUN_140e71040(void* target, ActorPackagePointer* result) throw();                             // hands the result on

// src: RTTI (slot 12 of Actor's vtable for its base at +0x48); the function's name is not known. When the argument is
// set and +0x2B8 exists, looks up the actor's slot-292 value with DAT_145ac6b68 and hands the result to +0x2B8.
void FUN_140dbb4e0(ActorPackageSinkView* sink, void** argument)
{
    if (*argument && sink->unk2B8) {
        ActorPackageActorView* actor = reinterpret_cast<ActorPackageActorView*>(reinterpret_cast<char*>(sink) - 0x48);
        ActorPackageManager* manager = DAT_145ac6b68;
        ActorPackagePointer result;
        result.object = 0;
        if (FUN_140df5bf0(manager, actor->v292(), &result)) {
            FUN_140e71040(sink->unk2B8, &result);
        }
        ActorPackageRefCounted* released = result.object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
}
}   // namespace f4m_140dbb4e0

// @f4 0x140dbb910
namespace f4m_140dbb910 {
// Actor::SetupAnimEventSinks: registers the actor's event sinks with a newly attached animation graph.

// src: PC_PDB_2019 (class name)
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 (class name)
struct BSActiveGraphIfInactiveEvent;
// src: PC_PDB_2019 (class name)
struct BSMovementDataChangedEvent;
// src: PC_PDB_2019 (class name)
struct BSSubGraphActivationUpdate;
// src: PC_PDB_2019 (class name)
class BSTransformDeltaEvent;
// src: PC_PDB_2019 (class name)
struct BGSInventoryListEvent {
    struct Event;
};

// src: PC_PDB_2019 (class name)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue,  // src: reasoned name
    BSEventNotifyControl_Stop       // src: reasoned name
};

template <class Event>
class BSTEventSink;

// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);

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
};

// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: PC_PDB_2019 (class name)
class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph();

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
    BSTEventSource<BSAnimationGraphEvent> animationGraphEventSource;            // src: reasoned name
    BSTEventSource<BSMovementDataChangedEvent> movementDataChangedEventSource;  // src: reasoned name
    BSTEventSource<BSSubGraphActivationUpdate> subGraphActivationUpdateSource;  // src: reasoned name
    BSTEventSource<BSTransformDeltaEvent> transformDeltaEventSource;            // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    T* ptr;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019 (class name)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t refCount;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& animGraph) = 0;
};

// src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 (class name)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
};

// src: PC_PDB_2019 (class name)
class MagicTarget {
public:
    virtual ~MagicTarget();

    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 (class name)
class ActorState {
public:
    virtual ~ActorState();

    uint64_t unk08;
};

// The sink that receives animation graph events for all actors.  src: reasoned name
extern BSTEventSink<BSAnimationGraphEvent>* DAT_145aa4710;

// src: PC_PDB_2019 (class name)
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate> {
protected:
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& animGraph);
};

// src: PC_PDB_2019 0x140dbb910
bool Actor::SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& animGraph)
{
    if (animGraph.ptr) {
        animGraph.ptr->animationGraphEventSource.RegisterSink(DAT_145aa4710);
        animGraph.ptr->movementDataChangedEventSource.RegisterSink(this);
        animGraph.ptr->subGraphActivationUpdateSource.RegisterSink(this);
        animGraph.ptr->transformDeltaEventSource.RegisterSink(this);
        return true;
    }
    return false;
}
}   // namespace f4m_140dbb910
