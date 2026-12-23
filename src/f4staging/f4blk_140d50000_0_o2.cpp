// src/f4staging/f4blk_140d50000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140d50020
namespace f4m_140d50020 {
extern void* DAT_145a5f890;
void FUN_1409e5a10(void*);

void FUN_140d50020()
{
    if (DAT_145a5f890 != 0)
    {
        FUN_1409e5a10(DAT_145a5f890);
        DAT_145a5f890 = 0;
    }
}
}   // namespace f4m_140d50020

// @f4 0x140d50050
namespace f4m_140d50050 {
extern void* DAT_1458d0ac0;
void FUN_140d1d820(void*);

void FUN_140d50050()
{
    if (DAT_1458d0ac0 != 0)
    {
        FUN_140d1d820(DAT_1458d0ac0);
        DAT_1458d0ac0 = 0;
    }
}
}   // namespace f4m_140d50050

// @f4 0x140d50080
namespace f4m_140d50080 {
// CharacterCollisionHandler: the singleton object (destroyed through its virtual destructor).
class CharacterCollisionHandler {
public:
    virtual ~CharacterCollisionHandler();
};

extern CharacterCollisionHandler* g_145aa4720;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>
struct CharacterCollisionHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CharacterCollisionHandlerSDMBase::KillSDM()
{
    if (g_145aa4720) {
        g_145aa4720->~CharacterCollisionHandler();
        g_145aa4720 = nullptr;
    }
}
}   // namespace f4m_140d50080

// @f4 0x140d500b0
namespace f4m_140d500b0 {
extern void* DAT_1459d9dc8;
void FUN_141084190(void*);

void FUN_140d500b0()
{
    if (DAT_1459d9dc8 != 0)
    {
        FUN_141084190(DAT_1459d9dc8);
        DAT_1459d9dc8 = 0;
    }
}
}   // namespace f4m_140d500b0

// @f4 0x140d500e0
namespace f4m_140d500e0 {
extern void* DAT_1458e0ae0;
void FUN_140d480d0(void*);

void FUN_140d500e0()
{
    if (DAT_1458e0ae0 != 0)
    {
        FUN_140d480d0(DAT_1458e0ae0);
        DAT_1458e0ae0 = 0;
    }
}
}   // namespace f4m_140d500e0

// @f4 0x140d50110
namespace f4m_140d50110 {
extern void* DAT_1459da210;
void FUN_141b27960(void*);

void FUN_140d50110()
{
    if (DAT_1459da210 != 0)
    {
        FUN_141b27960(DAT_1459da210);
        DAT_1459da210 = 0;
    }
}
}   // namespace f4m_140d50110

// @f4 0x140d50140
namespace f4m_140d50140 {
extern void* DAT_1458e0ae8;
void FUN_1424d6ab0(void*);

void FUN_140d50140()
{
    if (DAT_1458e0ae8 != 0)
    {
        FUN_1424d6ab0(DAT_1458e0ae8);
        DAT_1458e0ae8 = 0;
    }
}
}   // namespace f4m_140d50140

// @f4 0x140d50170
namespace f4m_140d50170 {
// FOCollisionListener: the singleton object (destroyed through its virtual destructor).
class FOCollisionListener {
public:
    virtual ~FOCollisionListener();
};

extern FOCollisionListener* g_1458d0ad0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener,BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>
struct FOCollisionListenerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FOCollisionListenerSDMBase::KillSDM()
{
    if (g_1458d0ad0) {
        g_1458d0ad0->~FOCollisionListener();
        g_1458d0ad0 = nullptr;
    }
}
}   // namespace f4m_140d50170

// @f4 0x140d501a0
namespace f4m_140d501a0 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a5fc90;

void FUN_140d501a0()
{
	if (DAT_145a5fc90)
	{
		reinterpret_cast<Virtual1*>(DAT_145a5fc90 + 0x10)->Dtor(0);
		DAT_145a5fc90 = 0;
	}
}
}   // namespace f4m_140d501a0

// @f4 0x140d501d0
namespace f4m_140d501d0 {
// FlatScreenModel: the singleton object (destroyed through its virtual destructor).
class FlatScreenModel {
public:
    virtual ~FlatScreenModel();
};

extern FlatScreenModel* g_145a600f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>
struct FlatScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDMBase::KillSDM()
{
    if (g_145a600f0) {
        g_145a600f0->~FlatScreenModel();
        g_145a600f0 = nullptr;
    }
}
}   // namespace f4m_140d501d0

// @f4 0x140d50200
namespace f4m_140d50200 {
// GameUIModel: the singleton object (destroyed through its virtual destructor).
class GameUIModel {
public:
    virtual ~GameUIModel();
};

extern GameUIModel* g_145a62f40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameUIModel,BSTSingletonSDMOpStaticBuffer<GameUIModel>>>
struct GameUIModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameUIModelSDMBase::KillSDM()
{
    if (g_145a62f40) {
        g_145a62f40->~GameUIModel();
        g_145a62f40 = nullptr;
    }
}
}   // namespace f4m_140d50200

// @f4 0x140d50230
namespace f4m_140d50230 {
// GameVM: the singleton object (destroyed through its virtual destructor).
class GameVM {
public:
    virtual ~GameVM();
};

extern GameVM* g_1458d3308;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameVM,BSTSingletonSDMOpStaticBuffer<GameVM>>>
struct GameVMSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameVMSDMBase::KillSDM()
{
    if (g_1458d3308) {
        g_1458d3308->~GameVM();
        g_1458d3308 = nullptr;
    }
}
}   // namespace f4m_140d50230

// @f4 0x140d50260
namespace f4m_140d50260 {
// HUDScreenModel: the singleton object (destroyed through its virtual destructor).
class HUDScreenModel {
public:
    virtual ~HUDScreenModel();
};

extern HUDScreenModel* g_145a60168;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>
struct HUDScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDMBase::KillSDM()
{
    if (g_145a60168) {
        g_145a60168->~HUDScreenModel();
        g_145a60168 = nullptr;
    }
}
}   // namespace f4m_140d50260

// @f4 0x140d50290
namespace f4m_140d50290 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da118;

void FUN_140d50290()
{
	if (DAT_1459da118)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da118 + 0x10)->Dtor(0);
		DAT_1459da118 = 0;
	}
}
}   // namespace f4m_140d50290

// @f4 0x140d502c0
namespace f4m_140d502c0 {
// HolotapeDataManager: the singleton object (destroyed through its virtual destructor).
class HolotapeDataManager {
public:
    virtual ~HolotapeDataManager();
};

extern HolotapeDataManager* g_145a67e60;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>
struct HolotapeDataManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HolotapeDataManagerSDMBase::KillSDM()
{
    if (g_145a67e60) {
        g_145a67e60->~HolotapeDataManager();
        g_145a67e60 = nullptr;
    }
}
}   // namespace f4m_140d502c0

// @f4 0x140d502f0
namespace f4m_140d502f0 {
extern void* DAT_145a675a0;
void FUN_140d46cc0(void*);

void FUN_140d502f0()
{
    if (DAT_145a675a0 != 0)
    {
        void* v1 = (void*)((uintptr_t)DAT_145a675a0 + 8);
        FUN_140d46cc0(v1);
        DAT_145a675a0 = 0;
    }
}
}   // namespace f4m_140d502f0

// @f4 0x140d50320
namespace f4m_140d50320 {
// `anonymous_namespace'::MainCullingCamera: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_MainCullingCamera {
public:
    virtual ~Anonymous_namespace_MainCullingCamera();
};

extern Anonymous_namespace_MainCullingCamera* g_145aa4738;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::MainCullingCamera>>>
struct Anonymous_namespace_MainCullingCameraSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_MainCullingCameraSDMBase::KillSDM()
{
    if (g_145aa4738) {
        g_145aa4738->~Anonymous_namespace_MainCullingCamera();
        g_145aa4738 = nullptr;
    }
}
}   // namespace f4m_140d50320

// @f4 0x140d50350
namespace f4m_140d50350 {
extern void* DAT_145a6ad70;
void FUN_140d48380(void*);

void FUN_140d50350()
{
    if (DAT_145a6ad70 != 0)
    {
        FUN_140d48380(DAT_145a6ad70);
        DAT_145a6ad70 = 0;
    }
}
}   // namespace f4m_140d50350

// @f4 0x140d50380
namespace f4m_140d50380 {
// FUN_140d50380: tears down the object that DAT_145a6bd90 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6bd90;

void FUN_140d50380()
{
    if (DAT_145a6bd90)
    {
        DAT_145a6bd90->~ItemRegistry();
        DAT_145a6bd90 = 0;
    }
}
}   // namespace f4m_140d50380

// @f4 0x140d503d0
namespace f4m_140d503d0 {
// FUN_140d503d0: tears down the object that DAT_145a6ab60 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6ab60;

void FUN_140d503d0()
{
    if (DAT_145a6ab60)
    {
        DAT_145a6ab60->~ItemRegistry();
        DAT_145a6ab60 = 0;
    }
}
}   // namespace f4m_140d503d0

// @f4 0x140d50420
namespace f4m_140d50420 {
extern void* DAT_1458d32f0;
void FUN_140fc9120(void*);

void FUN_140d50420()
{
    if (DAT_1458d32f0 != 0)
    {
        FUN_140fc9120(DAT_1458d32f0);
        DAT_1458d32f0 = 0;
    }
}
}   // namespace f4m_140d50420

// @f4 0x140d50450
namespace f4m_140d50450 {
extern void* DAT_1458d0ad8;
void FUN_1412a7b90(void*);

void FUN_140d50450()
{
    if (DAT_1458d0ad8 != 0)
    {
        FUN_1412a7b90(DAT_1458d0ad8);
        DAT_1458d0ad8 = 0;
    }
}
}   // namespace f4m_140d50450

// @f4 0x140d50480
namespace f4m_140d50480 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a67210;

void FUN_140d50480()
{
	if (DAT_145a67210)
	{
		reinterpret_cast<Virtual1*>(DAT_145a67210 + 0x10)->Dtor(0);
		DAT_145a67210 = 0;
	}
}
}   // namespace f4m_140d50480

// @f4 0x140d504b0
namespace f4m_140d504b0 {
// MenuTopicManager: the singleton object (destroyed through its virtual destructor).
class MenuTopicManager {
public:
    virtual ~MenuTopicManager();
};

extern MenuTopicManager* g_1458ceb30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>
struct MenuTopicManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MenuTopicManagerSDMBase::KillSDM()
{
    if (g_1458ceb30) {
        g_1458ceb30->~MenuTopicManager();
        g_1458ceb30 = nullptr;
    }
}
}   // namespace f4m_140d504b0

// @f4 0x140d504e0
namespace f4m_140d504e0 {
extern void* DAT_1458d0ae8;
void FUN_1412ad0b0(void*);

void FUN_140d504e0()
{
    if (DAT_1458d0ae8 != 0)
    {
        FUN_1412ad0b0(DAT_1458d0ae8);
        DAT_1458d0ae8 = 0;
    }
}
}   // namespace f4m_140d504e0

// @f4 0x140d50510
namespace f4m_140d50510 {
extern void* DAT_145a6bda8;
void FUN_142530a40(void*);

void FUN_140d50510()
{
    if (DAT_145a6bda8 != 0)
    {
        FUN_142530a40(DAT_145a6bda8);
        DAT_145a6bda8 = 0;
    }
}
}   // namespace f4m_140d50510

// @f4 0x140d50540
namespace f4m_140d50540 {
// MovementAvoidanceManager: the singleton object (destroyed through its virtual destructor).
class MovementAvoidanceManager {
public:
    virtual ~MovementAvoidanceManager();
};

extern MovementAvoidanceManager* g_145a6bd98;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>
struct MovementAvoidanceManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MovementAvoidanceManagerSDMBase::KillSDM()
{
    if (g_145a6bd98) {
        g_145a6bd98->~MovementAvoidanceManager();
        g_145a6bd98 = nullptr;
    }
}
}   // namespace f4m_140d50540

// @f4 0x140d50570
namespace f4m_140d50570 {
extern void* DAT_145a6bdb0;
void FUN_142531db0(void*);

void FUN_140d50570()
{
    if (DAT_145a6bdb0 != 0)
    {
        FUN_142531db0(DAT_145a6bdb0);
        DAT_145a6bdb0 = 0;
    }
}
}   // namespace f4m_140d50570

// @f4 0x140d505a0
namespace f4m_140d505a0 {
// MultiActivateManager: the singleton object (destroyed through its virtual destructor).
class MultiActivateManager {
public:
    virtual ~MultiActivateManager();
};

extern MultiActivateManager* g_145a65b00;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager,BSTSingletonSDMOpStaticBuffer<MultiActivateManager>>>
struct MultiActivateManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MultiActivateManagerSDMBase::KillSDM()
{
    if (g_145a65b00) {
        g_145a65b00->~MultiActivateManager();
        g_145a65b00 = nullptr;
    }
}
}   // namespace f4m_140d505a0

// @f4 0x140d505d0
namespace f4m_140d505d0 {
extern void* DAT_1458d0af8;
void FUN_140756ae0(void*);

void FUN_140d505d0()
{
    if (DAT_1458d0af8 != 0)
    {
        FUN_140756ae0(DAT_1458d0af8);
        DAT_1458d0af8 = 0;
    }
}
}   // namespace f4m_140d505d0

// @f4 0x140d50600
namespace f4m_140d50600 {
// Pathing: the singleton object (destroyed through its virtual destructor).
class Pathing {
public:
    virtual ~Pathing();
};

extern Pathing* g_1458cd038;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<Pathing,BSTSingletonSDMOpStaticBuffer<Pathing>>>
struct PathingSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PathingSDMBase::KillSDM()
{
    if (g_1458cd038) {
        g_1458cd038->~Pathing();
        g_1458cd038 = nullptr;
    }
}
}   // namespace f4m_140d50600

// @f4 0x140d50630
namespace f4m_140d50630 {
extern void* DAT_1458d0af0;
void FUN_140c06150(void*);

void FUN_140d50630()
{
    if (DAT_1458d0af0 != 0)
    {
        FUN_140c06150(DAT_1458d0af0);
        DAT_1458d0af0 = 0;
    }
}
}   // namespace f4m_140d50630

// @f4 0x140d50660
namespace f4m_140d50660 {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* g_1459d9dd0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager>>>
struct PipboyManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDMBase::KillSDM()
{
    if (g_1459d9dd0) {
        g_1459d9dd0->~PipboyManager();
        g_1459d9dd0 = nullptr;
    }
}
}   // namespace f4m_140d50660

// @f4 0x140d50690
namespace f4m_140d50690 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da218;

void FUN_140d50690()
{
	if (DAT_1459da218)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da218 + 0x10)->Dtor(0);
		DAT_1459da218 = 0;
	}
}
}   // namespace f4m_140d50690

// @f4 0x140d506c0
namespace f4m_140d506c0 {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* g_1458cee98;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists>>>
struct ProcessListsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDMBase::KillSDM()
{
    if (g_1458cee98) {
        g_1458cee98->~ProcessLists();
        g_1458cee98 = nullptr;
    }
}
}   // namespace f4m_140d506c0

// @f4 0x140d506f0
namespace f4m_140d506f0 {
// StaticAvoidNodeManager: the singleton object (destroyed through its virtual destructor).
class StaticAvoidNodeManager {
public:
    virtual ~StaticAvoidNodeManager();
};

extern StaticAvoidNodeManager* g_145a5cd60;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>
struct StaticAvoidNodeManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void StaticAvoidNodeManagerSDMBase::KillSDM()
{
    if (g_145a5cd60) {
        g_145a5cd60->~StaticAvoidNodeManager();
        g_145a5cd60 = nullptr;
    }
}
}   // namespace f4m_140d506f0

// @f4 0x140d50720
namespace f4m_140d50720 {
void FUN_140d478b0(char*);
void FUN_140d463d0(char*);
extern char* DAT_1458d0ae0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d50720()
{
    char* value1 = DAT_1458d0ae0;
    if (value1 != 0) {
        FUN_140d478b0((value1 + 0x28));
        FUN_140d463d0((value1 + 0x8));
        DAT_1458d0ae0 = 0;
    }
}
}   // namespace f4m_140d50720

// @f4 0x140d50760
namespace f4m_140d50760 {
extern void* DAT_145aa4730;
void FUN_1412b6090(void*);

void FUN_140d50760()
{
    if (DAT_145aa4730 != 0)
    {
        FUN_1412b6090(DAT_145aa4730);
        DAT_145aa4730 = 0;
    }
}
}   // namespace f4m_140d50760

// @f4 0x140d50790
namespace f4m_140d50790 {
extern char* DAT_1458d0898;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d50790()
{
    char* value1 = DAT_1458d0898;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[1](value1, 0);
        DAT_1458d0898 = 0;
    }
}
}   // namespace f4m_140d50790

// @f4 0x140d507c0
namespace f4m_140d507c0 {
// UIBlurManager: the singleton object (destroyed through its virtual destructor).
class UIBlurManager {
public:
    virtual ~UIBlurManager();
};

extern UIBlurManager* g_145a73648;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager,BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>
struct UIBlurManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UIBlurManagerSDMBase::KillSDM()
{
    if (g_145a73648) {
        g_145a73648->~UIBlurManager();
        g_145a73648 = nullptr;
    }
}
}   // namespace f4m_140d507c0

// @f4 0x140d507f0
namespace f4m_140d507f0 {
extern void* DAT_1458d0ac8;
void FUN_14204cb60(void*);

void FUN_140d507f0()
{
    if (DAT_1458d0ac8 != 0)
    {
        FUN_14204cb60(DAT_1458d0ac8);
        DAT_1458d0ac8 = 0;
    }
}
}   // namespace f4m_140d507f0

// @f4 0x140d50820
namespace f4m_140d50820 {
// UISaveLoadManager: the singleton object (destroyed through its virtual destructor).
class UISaveLoadManager {
public:
    virtual ~UISaveLoadManager();
};

extern UISaveLoadManager* g_1459da208;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>
struct UISaveLoadManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UISaveLoadManagerSDMBase::KillSDM()
{
    if (g_1459da208) {
        g_1459da208->~UISaveLoadManager();
        g_1459da208 = nullptr;
    }
}
}   // namespace f4m_140d50820

// @f4 0x140d50850
namespace f4m_140d50850 {
// VATS: the singleton object (destroyed through its virtual destructor).
class VATS {
public:
    virtual ~VATS();
};

extern VATS* g_1458e2a30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS>>>
struct VATSSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDMBase::KillSDM()
{
    if (g_1458e2a30) {
        g_1458e2a30->~VATS();
        g_1458e2a30 = nullptr;
    }
}
}   // namespace f4m_140d50850

// @f4 0x140d508c0
namespace f4m_140d508c0 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSFootstepEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSFootstepEvent*));
}
}   // namespace f4m_140d508c0

// @f4 0x140d508f0
namespace f4m_140d508f0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMainStatus_StageEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMainStatus_StageEvent*));
}
}   // namespace f4m_140d508f0

// @f4 0x140d50920
namespace f4m_140d50920 {
// Does nothing (an empty override or callback).
void FUN_140d50920()
{
}
}   // namespace f4m_140d50920

// @f4 0x140d50930
namespace f4m_140d50930 {
// Does nothing (an empty override or callback).
void FUN_140d50930()
{
}
}   // namespace f4m_140d50930

// @f4 0x140d50940
namespace f4m_140d50940 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d50940Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d50940Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d50940;
class Unknown140d50940;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d50940 {
public:
    virtual ~UnknownSink140d50940();
    virtual int ProcessEvent(const UnknownEvent140d50940* event, Unknown140d50940* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d50940 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d50940*> sinks;
    BSTArray<UnknownSink140d50940*> pendingRegisters;
    BSTArray<UnknownSink140d50940*> pendingUnregisters;
    int8_t notifying;

    void FUN_140d50940(const UnknownEvent140d50940* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d50940::FUN_140d50940(const UnknownEvent140d50940* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d50940

// @f4 0x140d50c40
namespace f4m_140d50c40 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d50c40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d50c40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d50c40;
class Unknown140d50c40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d50c40 {
public:
    virtual ~UnknownSink140d50c40();
    virtual int ProcessEvent(const UnknownEvent140d50c40* event, Unknown140d50c40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d50c40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d50c40*> sinks;
    BSTArray<UnknownSink140d50c40*> pendingRegisters;
    BSTArray<UnknownSink140d50c40*> pendingUnregisters;
    int8_t notifying;

    void FUN_140d50c40(const UnknownEvent140d50c40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d50c40::FUN_140d50c40(const UnknownEvent140d50c40* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d50c40

// @f4 0x140d50f40
namespace f4m_140d50f40 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d50f40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d50f40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d50f40;
class Unknown140d50f40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d50f40 {
public:
    virtual ~UnknownSink140d50f40();
    virtual int ProcessEvent(const UnknownEvent140d50f40* event, Unknown140d50f40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d50f40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d50f40*> sinks;
    BSTArray<UnknownSink140d50f40*> pendingRegisters;
    BSTArray<UnknownSink140d50f40*> pendingUnregisters;
    int8_t notifying;

    void FUN_140d50f40(const UnknownEvent140d50f40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d50f40::FUN_140d50f40(const UnknownEvent140d50f40* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d50f40
