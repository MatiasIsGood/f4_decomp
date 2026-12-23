// src/f4staging/f4blk_140d40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140d4f020
namespace f4m_140d4f020 {
// FUN_140d4f020: tears down the object that DAT_145a057e0 points to, when there is one: destroys it in place (its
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

extern ItemRegistry* DAT_145a057e0;

void FUN_140d4f020()
{
    if (DAT_145a057e0)
    {
        DAT_145a057e0->~ItemRegistry();
        DAT_145a057e0 = 0;
    }
}
}   // namespace f4m_140d4f020

// @f4 0x140d4f070
namespace f4m_140d4f070 {
// BGSStoryManager: the singleton object (destroyed through its virtual destructor).
class BGSStoryManager {
public:
    virtual ~BGSStoryManager();
};

extern BGSStoryManager* g_1458d32f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSStoryManager,BSTSingletonSDMOpStaticBuffer>
struct BGSStoryManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryManagerSDM::KillSDM()
{
    if (g_1458d32f8) {
        g_1458d32f8->~BGSStoryManager();
        g_1458d32f8 = nullptr;
    }
}
}   // namespace f4m_140d4f070

// @f4 0x140d4f0a0
namespace f4m_140d4f0a0 {
// BGSStoryTeller: the singleton object (destroyed through its virtual destructor).
class BGSStoryTeller {
public:
    virtual ~BGSStoryTeller();
};

extern BGSStoryTeller* g_1458d0778;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer>
struct BGSStoryTellerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryTellerSDM::KillSDM()
{
    if (g_1458d0778) {
        g_1458d0778->~BGSStoryTeller();
        g_1458d0778 = nullptr;
    }
}
}   // namespace f4m_140d4f0a0

// @f4 0x140d4f0d0
namespace f4m_140d4f0d0 {
extern void* DAT_1458d0880;
void FUN_140678780(void*);

void FUN_140d4f0d0()
{
    if (DAT_1458d0880 != 0)
    {
        FUN_140678780(DAT_1458d0880);
        DAT_1458d0880 = 0;
    }
}
}   // namespace f4m_140d4f0d0

// @f4 0x140d4f110
namespace f4m_140d4f110 {
struct SubObject
{
    virtual void unknown000(bool value);
};

struct Container
{
    uint8_t unknown000[0x10];
    SubObject unknown010;
};

extern Container* DAT_145a59238;

void FUN_140d4f110()
{
    Container* object = DAT_145a59238;
    if (object != NULL)
    {
        object->unknown010.unknown000(false);
        DAT_145a59238 = NULL;
    }
}
}   // namespace f4m_140d4f110

// @f4 0x140d4f140
namespace f4m_140d4f140 {
extern void* DAT_145a5f668;
void FUN_141b2bdb0(void*);

void FUN_140d4f140()
{
    if (DAT_145a5f668 != 0)
    {
        FUN_141b2bdb0(DAT_145a5f668);
        DAT_145a5f668 = 0;
    }
}
}   // namespace f4m_140d4f140

// @f4 0x140d4f170
namespace f4m_140d4f170 {
extern void* DAT_1458d0780;
void FUN_140d47f60(void*);

void FUN_140d4f170()
{
    if (DAT_1458d0780 != 0)
    {
        FUN_140d47f60(DAT_1458d0780);
        DAT_1458d0780 = 0;
    }
}
}   // namespace f4m_140d4f170

// @f4 0x140d4f1a0
namespace f4m_140d4f1a0 {
extern void* DAT_1459d96a0;
void FUN_14285fae0(void*);

void FUN_140d4f1a0()
{
    if (DAT_1459d96a0 != 0)
    {
        FUN_14285fae0(DAT_1459d96a0);
        DAT_1459d96a0 = 0;
    }
}
}   // namespace f4m_140d4f1a0

// @f4 0x140d4f1d0
namespace f4m_140d4f1d0 {
// BSPathEventManager: the singleton object (destroyed through its virtual destructor).
class BSPathEventManager {
public:
    virtual ~BSPathEventManager();
};

extern BSPathEventManager* g_145aa4700;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPathEventManager,BSTSingletonSDMOpStaticBuffer>
struct BSPathEventManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPathEventManagerSDM::KillSDM()
{
    if (g_145aa4700) {
        g_145aa4700->~BSPathEventManager();
        g_145aa4700 = nullptr;
    }
}
}   // namespace f4m_140d4f1d0

// @f4 0x140d4f200
namespace f4m_140d4f200 {
extern void* DAT_145aa4708;
void FUN_14289a8b0(void*);

void FUN_140d4f200()
{
    if (DAT_145aa4708 != 0)
    {
        FUN_14289a8b0(DAT_145aa4708);
        DAT_145aa4708 = 0;
    }
}
}   // namespace f4m_140d4f200

// @f4 0x140d4f230
namespace f4m_140d4f230 {
// BSScaleformManager: the singleton object (destroyed through its virtual destructor).
class BSScaleformManager {
public:
    virtual ~BSScaleformManager();
};

extern BSScaleformManager* g_1458de410;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSScaleformManager,BSTSingletonSDMOpStaticBuffer>
struct BSScaleformManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSScaleformManagerSDM::KillSDM()
{
    if (g_1458de410) {
        g_1458de410->~BSScaleformManager();
        g_1458de410 = nullptr;
    }
}
}   // namespace f4m_140d4f230

// @f4 0x140d4f260
namespace f4m_140d4f260 {
extern void* DAT_145a6bda0;
void FUN_141b62ec0(void*);

void FUN_140d4f260()
{
    if (DAT_145a6bda0 != 0)
    {
        FUN_141b62ec0(DAT_145a6bda0);
        DAT_145a6bda0 = 0;
    }
}
}   // namespace f4m_140d4f260

// @f4 0x140d4f290
namespace f4m_140d4f290 {
extern void* DAT_1458d0890;
void FUN_140694f80(void*);

void FUN_140d4f290()
{
    if (DAT_1458d0890 != 0)
    {
        FUN_140694f80(DAT_1458d0890);
        DAT_1458d0890 = 0;
    }
}
}   // namespace f4m_140d4f290

// @f4 0x140d4f2c0
namespace f4m_140d4f2c0 {
extern void* DAT_145a5f890;
void FUN_1409e5a10(void*);

void FUN_140d4f2c0()
{
    if (DAT_145a5f890 != 0)
    {
        FUN_1409e5a10(DAT_145a5f890);
        DAT_145a5f890 = 0;
    }
}
}   // namespace f4m_140d4f2c0

// @f4 0x140d4f2f0
namespace f4m_140d4f2f0 {
extern void* DAT_1458d0ac0;
void FUN_140d1d820(void*);

void FUN_140d4f2f0()
{
    if (DAT_1458d0ac0 != 0)
    {
        FUN_140d1d820(DAT_1458d0ac0);
        DAT_1458d0ac0 = 0;
    }
}
}   // namespace f4m_140d4f2f0

// @f4 0x140d4f320
namespace f4m_140d4f320 {
// CharacterCollisionHandler: the singleton object (destroyed through its virtual destructor).
class CharacterCollisionHandler {
public:
    virtual ~CharacterCollisionHandler();
};

extern CharacterCollisionHandler* g_145aa4720;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer>
struct CharacterCollisionHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CharacterCollisionHandlerSDM::KillSDM()
{
    if (g_145aa4720) {
        g_145aa4720->~CharacterCollisionHandler();
        g_145aa4720 = nullptr;
    }
}
}   // namespace f4m_140d4f320

// @f4 0x140d4f350
namespace f4m_140d4f350 {
extern void* DAT_1459d9dc8;
void FUN_141084190(void*);

void FUN_140d4f350()
{
    if (DAT_1459d9dc8 != 0)
    {
        FUN_141084190(DAT_1459d9dc8);
        DAT_1459d9dc8 = 0;
    }
}
}   // namespace f4m_140d4f350

// @f4 0x140d4f380
namespace f4m_140d4f380 {
extern void* DAT_1458e0ae0;
void FUN_140d480d0(void*);

void FUN_140d4f380()
{
    if (DAT_1458e0ae0 != 0)
    {
        FUN_140d480d0(DAT_1458e0ae0);
        DAT_1458e0ae0 = 0;
    }
}
}   // namespace f4m_140d4f380

// @f4 0x140d4f3b0
namespace f4m_140d4f3b0 {
extern void* DAT_1459da210;
void FUN_141b27960(void*);

void FUN_140d4f3b0()
{
    if (DAT_1459da210 != 0)
    {
        FUN_141b27960(DAT_1459da210);
        DAT_1459da210 = 0;
    }
}
}   // namespace f4m_140d4f3b0

// @f4 0x140d4f3e0
namespace f4m_140d4f3e0 {
extern void* DAT_1458e0ae8;
void FUN_1424d6ab0(void*);

void FUN_140d4f3e0()
{
    if (DAT_1458e0ae8 != 0)
    {
        FUN_1424d6ab0(DAT_1458e0ae8);
        DAT_1458e0ae8 = 0;
    }
}
}   // namespace f4m_140d4f3e0

// @f4 0x140d4f410
namespace f4m_140d4f410 {
// FOCollisionListener: the singleton object (destroyed through its virtual destructor).
class FOCollisionListener {
public:
    virtual ~FOCollisionListener();
};

extern FOCollisionListener* g_1458d0ad0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<FOCollisionListener,BSTSingletonSDMOpStaticBuffer>
struct FOCollisionListenerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FOCollisionListenerSDM::KillSDM()
{
    if (g_1458d0ad0) {
        g_1458d0ad0->~FOCollisionListener();
        g_1458d0ad0 = nullptr;
    }
}
}   // namespace f4m_140d4f410

// @f4 0x140d4f440
namespace f4m_140d4f440 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a5fc90;

void FUN_140d4f440()
{
	if (DAT_145a5fc90)
	{
		reinterpret_cast<Virtual1*>(DAT_145a5fc90 + 0x10)->Dtor(0);
		DAT_145a5fc90 = 0;
	}
}
}   // namespace f4m_140d4f440

// @f4 0x140d4f470
namespace f4m_140d4f470 {
// FlatScreenModel: the singleton object (destroyed through its virtual destructor).
class FlatScreenModel {
public:
    virtual ~FlatScreenModel();
};

extern FlatScreenModel* g_145a600f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>
struct FlatScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDM::KillSDM()
{
    if (g_145a600f0) {
        g_145a600f0->~FlatScreenModel();
        g_145a600f0 = nullptr;
    }
}
}   // namespace f4m_140d4f470

// @f4 0x140d4f4a0
namespace f4m_140d4f4a0 {
// GameUIModel: the singleton object (destroyed through its virtual destructor).
class GameUIModel {
public:
    virtual ~GameUIModel();
};

extern GameUIModel* g_145a62f40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameUIModel,BSTSingletonSDMOpStaticBuffer>
struct GameUIModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameUIModelSDM::KillSDM()
{
    if (g_145a62f40) {
        g_145a62f40->~GameUIModel();
        g_145a62f40 = nullptr;
    }
}
}   // namespace f4m_140d4f4a0

// @f4 0x140d4f4d0
namespace f4m_140d4f4d0 {
// GameVM: the singleton object (destroyed through its virtual destructor).
class GameVM {
public:
    virtual ~GameVM();
};

extern GameVM* g_1458d3308;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameVM,BSTSingletonSDMOpStaticBuffer>
struct GameVMSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameVMSDM::KillSDM()
{
    if (g_1458d3308) {
        g_1458d3308->~GameVM();
        g_1458d3308 = nullptr;
    }
}
}   // namespace f4m_140d4f4d0

// @f4 0x140d4f500
namespace f4m_140d4f500 {
// HUDScreenModel: the singleton object (destroyed through its virtual destructor).
class HUDScreenModel {
public:
    virtual ~HUDScreenModel();
};

extern HUDScreenModel* g_145a60168;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>
struct HUDScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDM::KillSDM()
{
    if (g_145a60168) {
        g_145a60168->~HUDScreenModel();
        g_145a60168 = nullptr;
    }
}
}   // namespace f4m_140d4f500

// @f4 0x140d4f530
namespace f4m_140d4f530 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da118;

void FUN_140d4f530()
{
	if (DAT_1459da118)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da118 + 0x10)->Dtor(0);
		DAT_1459da118 = 0;
	}
}
}   // namespace f4m_140d4f530

// @f4 0x140d4f560
namespace f4m_140d4f560 {
// HolotapeDataManager: the singleton object (destroyed through its virtual destructor).
class HolotapeDataManager {
public:
    virtual ~HolotapeDataManager();
};

extern HolotapeDataManager* g_145a67e60;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer>
struct HolotapeDataManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HolotapeDataManagerSDM::KillSDM()
{
    if (g_145a67e60) {
        g_145a67e60->~HolotapeDataManager();
        g_145a67e60 = nullptr;
    }
}
}   // namespace f4m_140d4f560

// @f4 0x140d4f590
namespace f4m_140d4f590 {
extern "C" {
    void FUN_140d46cc0(void* arg1);
}

extern "C" {
    extern uint64_t DAT_145a675a0;
}

void FUN_140d4f590()
{
    uint64_t val = DAT_145a675a0;

    if (val != 0)
    {
        FUN_140d46cc0((void*)((uint8_t*)val + 8));
        DAT_145a675a0 = 0;
    }
}
}   // namespace f4m_140d4f590

// @f4 0x140d4f5c0
namespace f4m_140d4f5c0 {
// `anonymous_namespace'::MainCullingCamera: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_MainCullingCamera {
public:
    virtual ~Anonymous_namespace_MainCullingCamera();
};

extern Anonymous_namespace_MainCullingCamera* g_145aa4738;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_MainCullingCameraSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_MainCullingCameraSDM::KillSDM()
{
    if (g_145aa4738) {
        g_145aa4738->~Anonymous_namespace_MainCullingCamera();
        g_145aa4738 = nullptr;
    }
}
}   // namespace f4m_140d4f5c0

// @f4 0x140d4f5f0
namespace f4m_140d4f5f0 {
extern void* DAT_145a6ad70;
void FUN_140d48380(void*);

void FUN_140d4f5f0()
{
    if (DAT_145a6ad70 != 0)
    {
        FUN_140d48380(DAT_145a6ad70);
        DAT_145a6ad70 = 0;
    }
}
}   // namespace f4m_140d4f5f0

// @f4 0x140d4f620
namespace f4m_140d4f620 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

struct ArrayOwner {
    void* unk00;
    PointerArray items;
};

extern ArrayOwner* DAT_145a6bd90;

// Tears down the owner's array and clears the global pointer to it.
void FUN_140d4f620()
{
    ArrayOwner* owner = DAT_145a6bd90;
    if (owner) {
        owner->items.Destroy();
        DAT_145a6bd90 = 0;
    }
}
}   // namespace f4m_140d4f620

// @f4 0x140d4f670
namespace f4m_140d4f670 {
// FUN_140d4f670: tears down the object that DAT_145a6ab60 points to, when there is one: destroys it in place (its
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

void FUN_140d4f670()
{
    if (DAT_145a6ab60)
    {
        DAT_145a6ab60->~ItemRegistry();
        DAT_145a6ab60 = 0;
    }
}
}   // namespace f4m_140d4f670

// @f4 0x140d4f6c0
namespace f4m_140d4f6c0 {
extern void* DAT_1458d32f0;
void FUN_140fc9120(void*);

void FUN_140d4f6c0()
{
    if (DAT_1458d32f0 != 0)
    {
        FUN_140fc9120(DAT_1458d32f0);
        DAT_1458d32f0 = 0;
    }
}
}   // namespace f4m_140d4f6c0

// @f4 0x140d4f6f0
namespace f4m_140d4f6f0 {
extern void* DAT_1458d0ad8;
void FUN_1412a7b90(void*);

void FUN_140d4f6f0()
{
    if (DAT_1458d0ad8 != 0)
    {
        FUN_1412a7b90(DAT_1458d0ad8);
        DAT_1458d0ad8 = 0;
    }
}
}   // namespace f4m_140d4f6f0

// @f4 0x140d4f720
namespace f4m_140d4f720 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a67210;

void FUN_140d4f720()
{
	if (DAT_145a67210)
	{
		reinterpret_cast<Virtual1*>(DAT_145a67210 + 0x10)->Dtor(0);
		DAT_145a67210 = 0;
	}
}
}   // namespace f4m_140d4f720

// @f4 0x140d4f750
namespace f4m_140d4f750 {
// MenuTopicManager: the singleton object (destroyed through its virtual destructor).
class MenuTopicManager {
public:
    virtual ~MenuTopicManager();
};

extern MenuTopicManager* g_1458ceb30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>
struct MenuTopicManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MenuTopicManagerSDM::KillSDM()
{
    if (g_1458ceb30) {
        g_1458ceb30->~MenuTopicManager();
        g_1458ceb30 = nullptr;
    }
}
}   // namespace f4m_140d4f750

// @f4 0x140d4f780
namespace f4m_140d4f780 {
extern void* DAT_1458d0ae8;
void FUN_1412ad0b0(void*);

void FUN_140d4f780()
{
    if (DAT_1458d0ae8 != 0)
    {
        FUN_1412ad0b0(DAT_1458d0ae8);
        DAT_1458d0ae8 = 0;
    }
}
}   // namespace f4m_140d4f780

// @f4 0x140d4f7b0
namespace f4m_140d4f7b0 {
extern void* DAT_145a6bda8;
void FUN_142530a40(void*);

void FUN_140d4f7b0()
{
    if (DAT_145a6bda8 != 0)
    {
        FUN_142530a40(DAT_145a6bda8);
        DAT_145a6bda8 = 0;
    }
}
}   // namespace f4m_140d4f7b0

// @f4 0x140d4f7e0
namespace f4m_140d4f7e0 {
// MovementAvoidanceManager: the singleton object (destroyed through its virtual destructor).
class MovementAvoidanceManager {
public:
    virtual ~MovementAvoidanceManager();
};

extern MovementAvoidanceManager* g_145a6bd98;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer>
struct MovementAvoidanceManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MovementAvoidanceManagerSDM::KillSDM()
{
    if (g_145a6bd98) {
        g_145a6bd98->~MovementAvoidanceManager();
        g_145a6bd98 = nullptr;
    }
}
}   // namespace f4m_140d4f7e0

// @f4 0x140d4f810
namespace f4m_140d4f810 {
extern void* DAT_145a6bdb0;
void FUN_142531db0(void*);

void FUN_140d4f810()
{
    if (DAT_145a6bdb0 != 0)
    {
        FUN_142531db0(DAT_145a6bdb0);
        DAT_145a6bdb0 = 0;
    }
}
}   // namespace f4m_140d4f810

// @f4 0x140d4f840
namespace f4m_140d4f840 {
// MultiActivateManager: the singleton object (destroyed through its virtual destructor).
class MultiActivateManager {
public:
    virtual ~MultiActivateManager();
};

extern MultiActivateManager* g_145a65b00;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MultiActivateManager,BSTSingletonSDMOpStaticBuffer>
struct MultiActivateManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MultiActivateManagerSDM::KillSDM()
{
    if (g_145a65b00) {
        g_145a65b00->~MultiActivateManager();
        g_145a65b00 = nullptr;
    }
}
}   // namespace f4m_140d4f840

// @f4 0x140d4f870
namespace f4m_140d4f870 {
extern void* DAT_1458d0af8;
void FUN_140756ae0(void*);

void FUN_140d4f870()
{
    if (DAT_1458d0af8 != 0)
    {
        FUN_140756ae0(DAT_1458d0af8);
        DAT_1458d0af8 = 0;
    }
}
}   // namespace f4m_140d4f870

// @f4 0x140d4f8a0
namespace f4m_140d4f8a0 {
// Pathing: the singleton object (destroyed through its virtual destructor).
class Pathing {
public:
    virtual ~Pathing();
};

extern Pathing* g_1458cd038;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<Pathing,BSTSingletonSDMOpStaticBuffer>
struct PathingSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PathingSDM::KillSDM()
{
    if (g_1458cd038) {
        g_1458cd038->~Pathing();
        g_1458cd038 = nullptr;
    }
}
}   // namespace f4m_140d4f8a0

// @f4 0x140d4f8d0
namespace f4m_140d4f8d0 {
extern void* DAT_1458d0af0;
void FUN_140c06150(void*);

void FUN_140d4f8d0()
{
    if (DAT_1458d0af0 != 0)
    {
        FUN_140c06150(DAT_1458d0af0);
        DAT_1458d0af0 = 0;
    }
}
}   // namespace f4m_140d4f8d0

// @f4 0x140d4f900
namespace f4m_140d4f900 {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* g_1459d9dd0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>
struct PipboyManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDM::KillSDM()
{
    if (g_1459d9dd0) {
        g_1459d9dd0->~PipboyManager();
        g_1459d9dd0 = nullptr;
    }
}
}   // namespace f4m_140d4f900

// @f4 0x140d4f930
namespace f4m_140d4f930 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da218;

void FUN_140d4f930()
{
	if (DAT_1459da218)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da218 + 0x10)->Dtor(0);
		DAT_1459da218 = 0;
	}
}
}   // namespace f4m_140d4f930

// @f4 0x140d4f960
namespace f4m_140d4f960 {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* g_1458cee98;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>
struct ProcessListsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDM::KillSDM()
{
    if (g_1458cee98) {
        g_1458cee98->~ProcessLists();
        g_1458cee98 = nullptr;
    }
}
}   // namespace f4m_140d4f960

// @f4 0x140d4f990
namespace f4m_140d4f990 {
// StaticAvoidNodeManager: the singleton object (destroyed through its virtual destructor).
class StaticAvoidNodeManager {
public:
    virtual ~StaticAvoidNodeManager();
};

extern StaticAvoidNodeManager* g_145a5cd60;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer>
struct StaticAvoidNodeManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void StaticAvoidNodeManagerSDM::KillSDM()
{
    if (g_145a5cd60) {
        g_145a5cd60->~StaticAvoidNodeManager();
        g_145a5cd60 = nullptr;
    }
}
}   // namespace f4m_140d4f990

// @f4 0x140d4f9c0
namespace f4m_140d4f9c0 {
extern "C" void* DAT_1458d0ae0;
extern "C" void FUN_140d478b0(void* self);
extern "C" void FUN_140d463d0(void* self);

extern "C" void FUN_140d4f9c0()
{
    void* p = DAT_1458d0ae0;
    if (p != nullptr) {
        FUN_140d478b0(reinterpret_cast<uint8_t*>(p) + 0x28);
        FUN_140d463d0(reinterpret_cast<uint8_t*>(p) + 8);
        DAT_1458d0ae0 = nullptr;
    }
}
}   // namespace f4m_140d4f9c0

// @f4 0x140d4fa00
namespace f4m_140d4fa00 {
extern void* DAT_145aa4730;
void FUN_1412b6090(void*);

void FUN_140d4fa00()
{
    if (DAT_145aa4730 != 0)
    {
        FUN_1412b6090(DAT_145aa4730);
        DAT_145aa4730 = 0;
    }
}
}   // namespace f4m_140d4fa00

// @f4 0x140d4fa30
namespace f4m_140d4fa30 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008(bool value);
};

extern Object* DAT_1458d0898;

void FUN_140d4fa30()
{
    Object* object = DAT_1458d0898;
    if (object != NULL)
    {
        object->unknown008(false);
        DAT_1458d0898 = NULL;
    }
}
}   // namespace f4m_140d4fa30

// @f4 0x140d4fa60
namespace f4m_140d4fa60 {
// UIBlurManager: the singleton object (destroyed through its virtual destructor).
class UIBlurManager {
public:
    virtual ~UIBlurManager();
};

extern UIBlurManager* g_145a73648;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<UIBlurManager,BSTSingletonSDMOpStaticBuffer>
struct UIBlurManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UIBlurManagerSDM::KillSDM()
{
    if (g_145a73648) {
        g_145a73648->~UIBlurManager();
        g_145a73648 = nullptr;
    }
}
}   // namespace f4m_140d4fa60

// @f4 0x140d4fa90
namespace f4m_140d4fa90 {
extern void* DAT_1458d0ac8;
void FUN_14204cb60(void*);

void FUN_140d4fa90()
{
    if (DAT_1458d0ac8 != 0)
    {
        FUN_14204cb60(DAT_1458d0ac8);
        DAT_1458d0ac8 = 0;
    }
}
}   // namespace f4m_140d4fa90

// @f4 0x140d4fac0
namespace f4m_140d4fac0 {
// UISaveLoadManager: the singleton object (destroyed through its virtual destructor).
class UISaveLoadManager {
public:
    virtual ~UISaveLoadManager();
};

extern UISaveLoadManager* g_1459da208;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer>
struct UISaveLoadManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UISaveLoadManagerSDM::KillSDM()
{
    if (g_1459da208) {
        g_1459da208->~UISaveLoadManager();
        g_1459da208 = nullptr;
    }
}
}   // namespace f4m_140d4fac0

// @f4 0x140d4faf0
namespace f4m_140d4faf0 {
// VATS: the singleton object (destroyed through its virtual destructor).
class VATS {
public:
    virtual ~VATS();
};

extern VATS* g_1458e2a30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>
struct VATSSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDM::KillSDM()
{
    if (g_1458e2a30) {
        g_1458e2a30->~VATS();
        g_1458e2a30 = nullptr;
    }
}
}   // namespace f4m_140d4faf0

// @f4 0x140d4fb20
namespace f4m_140d4fb20 {
extern void* DAT_145aa4728;
void FUN_140d48510(void*);

void FUN_140d4fb20()
{
    if (DAT_145aa4728 != 0)
    {
        FUN_140d48510(DAT_145aa4728);
        DAT_145aa4728 = 0;
    }
}
}   // namespace f4m_140d4fb20

// @f4 0x140d4fb50
namespace f4m_140d4fb50 {
extern "C" {
    void FUN_140d469a0(void* arg1);
}

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

void FUN_140d4fb50()
{
    uint64_t val = DAT_1459d75c8;

    if (val != 0)
    {
        FUN_140d469a0((void*)((uint8_t*)val + 8));
        DAT_1459d75c8 = 0;
    }
}
}   // namespace f4m_140d4fb50

// @f4 0x140d4fb80
namespace f4m_140d4fb80 {
// ActorMediator: the singleton object (destroyed through its virtual destructor).
class ActorMediator {
public:
    virtual ~ActorMediator();
};

extern ActorMediator* g_145aa4710;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<ActorMediator,BSTSingletonSDMOpStaticBuffer<ActorMediator>>>
struct ActorMediatorSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ActorMediatorSDMBase::KillSDM()
{
    if (g_145aa4710) {
        g_145aa4710->~ActorMediator();
        g_145aa4710 = nullptr;
    }
}
}   // namespace f4m_140d4fb80

// @f4 0x140d4fbb0
namespace f4m_140d4fbb0 {
extern void* DAT_1459d75c0;
void FUN_140f8cc60(void*);

void FUN_140d4fbb0()
{
    if (DAT_1459d75c0 != 0)
    {
        FUN_140f8cc60(DAT_1459d75c0);
        DAT_1459d75c0 = 0;
    }
}
}   // namespace f4m_140d4fbb0

// @f4 0x140d4fbe0
namespace f4m_140d4fbe0 {
extern void* DAT_145a59110;
void FUN_140834f30(void*);

void FUN_140d4fbe0()
{
    if (DAT_145a59110 != 0)
    {
        FUN_140834f30(DAT_145a59110);
        DAT_145a59110 = 0;
    }
}
}   // namespace f4m_140d4fbe0

// @f4 0x140d4fc20
namespace f4m_140d4fc20 {
extern void* DAT_1458d4660;
void FUN_1401807a0(void*);

void FUN_140d4fc20()
{
    if (DAT_1458d4660 != 0)
    {
        FUN_1401807a0(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
}
}   // namespace f4m_140d4fc20

// @f4 0x140d4fc50
namespace f4m_140d4fc50 {
extern void* DAT_1458d4bd0;
void FUN_1402adad0(void*);

void FUN_140d4fc50()
{
    if (DAT_1458d4bd0 != 0)
    {
        FUN_1402adad0(DAT_1458d4bd0);
        DAT_1458d4bd0 = 0;
    }
}
}   // namespace f4m_140d4fc50

// @f4 0x140d4fc80
namespace f4m_140d4fc80 {
// BGSFootstepManager: the singleton object (destroyed through its virtual destructor).
class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();
};

extern BGSFootstepManager* g_145aa4718;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>
struct BGSFootstepManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSFootstepManagerSDMBase::KillSDM()
{
    if (g_145aa4718) {
        g_145aa4718->~BGSFootstepManager();
        g_145aa4718 = nullptr;
    }
}
}   // namespace f4m_140d4fc80

// @f4 0x140d4fcb0
namespace f4m_140d4fcb0 {
extern void* DAT_1458d0a98;
void FUN_14018fe50(void*);

void FUN_140d4fcb0()
{
    if (DAT_1458d0a98 != 0)
    {
        FUN_14018fe50(DAT_1458d0a98);
        DAT_1458d0a98 = 0;
    }
}
}   // namespace f4m_140d4fcb0

// @f4 0x140d4fce0
namespace f4m_140d4fce0 {
// BGSImpactManager: the singleton object (destroyed through its virtual destructor).
class BGSImpactManager {
public:
    virtual ~BGSImpactManager();
};

extern BGSImpactManager* g_1459da120;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager,BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>
struct BGSImpactManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSImpactManagerSDMBase::KillSDM()
{
    if (g_1459da120) {
        g_1459da120->~BGSImpactManager();
        g_1459da120 = nullptr;
    }
}
}   // namespace f4m_140d4fce0

// @f4 0x140d4fd10
namespace f4m_140d4fd10 {
extern void* DAT_1458d4980;
void FUN_140d47e40(void* arg);

void FUN_140d4fd10()
{
    void* p = DAT_1458d4980;
    if (p) {
        FUN_140d47e40(p);
        DAT_1458d4980 = 0;
    }
}
}   // namespace f4m_140d4fd10

// @f4 0x140d4fd40
namespace f4m_140d4fd40 {
void FUN_140d47280(char*);
void FUN_140d471b0(char*);
extern char* DAT_1458ceb20;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d4fd40()
{
    char* value1 = DAT_1458ceb20;
    if (value1 != 0) {
        FUN_140d47280((value1 + 0x48));
        FUN_140d471b0((value1 + 0x18));
        DAT_1458ceb20 = 0;
    }
}
}   // namespace f4m_140d4fd40

// @f4 0x140d4fd80
namespace f4m_140d4fd80 {
// FUN_140d4fd80: tears down the object that DAT_145a057e0 points to, when there is one: destroys it in place (its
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

extern ItemRegistry* DAT_145a057e0;

void FUN_140d4fd80()
{
    if (DAT_145a057e0)
    {
        DAT_145a057e0->~ItemRegistry();
        DAT_145a057e0 = 0;
    }
}
}   // namespace f4m_140d4fd80

// @f4 0x140d4fdd0
namespace f4m_140d4fdd0 {
// BGSStoryManager: the singleton object (destroyed through its virtual destructor).
class BGSStoryManager {
public:
    virtual ~BGSStoryManager();
};

extern BGSStoryManager* g_1458d32f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager,BSTSingletonSDMOpStaticBuffer<BGSStoryManager>>>
struct BGSStoryManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryManagerSDMBase::KillSDM()
{
    if (g_1458d32f8) {
        g_1458d32f8->~BGSStoryManager();
        g_1458d32f8 = nullptr;
    }
}
}   // namespace f4m_140d4fdd0

// @f4 0x140d4fe00
namespace f4m_140d4fe00 {
// BGSStoryTeller: the singleton object (destroyed through its virtual destructor).
class BGSStoryTeller {
public:
    virtual ~BGSStoryTeller();
};

extern BGSStoryTeller* g_1458d0778;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>>>
struct BGSStoryTellerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryTellerSDMBase::KillSDM()
{
    if (g_1458d0778) {
        g_1458d0778->~BGSStoryTeller();
        g_1458d0778 = nullptr;
    }
}
}   // namespace f4m_140d4fe00

// @f4 0x140d4fe30
namespace f4m_140d4fe30 {
extern void* DAT_1458d0880;
void FUN_140678780(void*);

void FUN_140d4fe30()
{
    if (DAT_1458d0880 != 0)
    {
        FUN_140678780(DAT_1458d0880);
        DAT_1458d0880 = 0;
    }
}
}   // namespace f4m_140d4fe30

// @f4 0x140d4fe70
namespace f4m_140d4fe70 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a59238;

void FUN_140d4fe70()
{
	if (DAT_145a59238)
	{
		reinterpret_cast<Virtual1*>(DAT_145a59238 + 0x10)->Dtor(0);
		DAT_145a59238 = 0;
	}
}
}   // namespace f4m_140d4fe70

// @f4 0x140d4fea0
namespace f4m_140d4fea0 {
extern void* DAT_145a5f668;
void FUN_141b2bdb0(void*);

void FUN_140d4fea0()
{
    if (DAT_145a5f668 != 0)
    {
        FUN_141b2bdb0(DAT_145a5f668);
        DAT_145a5f668 = 0;
    }
}
}   // namespace f4m_140d4fea0

// @f4 0x140d4fed0
namespace f4m_140d4fed0 {
extern void* DAT_1458d0780;
void FUN_140d47f60(void*);

void FUN_140d4fed0()
{
    if (DAT_1458d0780 != 0)
    {
        FUN_140d47f60(DAT_1458d0780);
        DAT_1458d0780 = 0;
    }
}
}   // namespace f4m_140d4fed0

// @f4 0x140d4ff00
namespace f4m_140d4ff00 {
extern void* DAT_1459d96a0;
void FUN_14285fae0(void*);

void FUN_140d4ff00()
{
    if (DAT_1459d96a0 != 0)
    {
        FUN_14285fae0(DAT_1459d96a0);
        DAT_1459d96a0 = 0;
    }
}
}   // namespace f4m_140d4ff00

// @f4 0x140d4ff30
namespace f4m_140d4ff30 {
// BSPathEventManager: the singleton object (destroyed through its virtual destructor).
class BSPathEventManager {
public:
    virtual ~BSPathEventManager();
};

extern BSPathEventManager* g_145aa4700;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager,BSTSingletonSDMOpStaticBuffer<BSPathEventManager>>>
struct BSPathEventManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPathEventManagerSDMBase::KillSDM()
{
    if (g_145aa4700) {
        g_145aa4700->~BSPathEventManager();
        g_145aa4700 = nullptr;
    }
}
}   // namespace f4m_140d4ff30

// @f4 0x140d4ff60
namespace f4m_140d4ff60 {
extern void* DAT_145aa4708;
void FUN_14289a8b0(void*);

void FUN_140d4ff60()
{
    if (DAT_145aa4708 != 0)
    {
        FUN_14289a8b0(DAT_145aa4708);
        DAT_145aa4708 = 0;
    }
}
}   // namespace f4m_140d4ff60

// @f4 0x140d4ff90
namespace f4m_140d4ff90 {
// BSScaleformManager: the singleton object (destroyed through its virtual destructor).
class BSScaleformManager {
public:
    virtual ~BSScaleformManager();
};

extern BSScaleformManager* g_1458de410;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager,BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>
struct BSScaleformManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSScaleformManagerSDMBase::KillSDM()
{
    if (g_1458de410) {
        g_1458de410->~BSScaleformManager();
        g_1458de410 = nullptr;
    }
}
}   // namespace f4m_140d4ff90

// @f4 0x140d4ffc0
namespace f4m_140d4ffc0 {
extern void* DAT_145a6bda0;
void FUN_141b62ec0(void*);

void FUN_140d4ffc0()
{
    if (DAT_145a6bda0 != 0)
    {
        FUN_141b62ec0(DAT_145a6bda0);
        DAT_145a6bda0 = 0;
    }
}
}   // namespace f4m_140d4ffc0

// @f4 0x140d4fff0
namespace f4m_140d4fff0 {
extern void* DAT_1458d0890;
void FUN_140694f80(void*);

void FUN_140d4fff0()
{
    if (DAT_1458d0890 != 0)
    {
        FUN_140694f80(DAT_1458d0890);
        DAT_1458d0890 = 0;
    }
}
}   // namespace f4m_140d4fff0
