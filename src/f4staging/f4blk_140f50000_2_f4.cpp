// src/f4staging/f4blk_140f50000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140f52080
namespace f4m_140f52080 {
// The engine's interned string handle.  src: modding community
class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

void FUN_141b41ca0(BSFixedString* string);                       // BSFixedString default constructor
void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);  // CRC32 of a pointer-sized key

struct SaveBuffer_140f52080;
struct Reference_140f52080;
struct Actor_140f52080;

class Factory_140f52080;
class Handler_140f52080;

// One entry of the creator table: name key, factory, chain link.
struct Entry_140f52080
{
    const char* key;                 // 0x00
    Factory_140f52080* value;        // 0x08
    Entry_140f52080* next;           // 0x10
};

// The registry of creators, a scatter table keyed by name.
struct Registry_140f52080
{
    char pad00[0x0c];
    uint32_t capacity;               // 0x0c
    char pad10[8];
    Entry_140f52080* sentinel;       // 0x18
    char pad20[0x1820 - 0x20];
    Entry_140f52080* entries;        // 0x1820

    Entry_140f52080* Find(const char* key, uint32_t hash)
    {
        if (!entries)
            return 0;
        Entry_140f52080* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        Entry_140f52080* found = 0;
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }
};

class Factory_140f52080
{
public:
    virtual void Unk00();
    virtual Handler_140f52080* Create();     // 0x08
};

struct LoadTarget_140f52080;

class Handler_140f52080
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06();
    virtual void Load(SaveBuffer_140f52080* buffer, LoadTarget_140f52080* target);   // 0x38
};

struct Reference_140f52080
{
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34();
    virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44();
    virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49();
    virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54();
    virtual void Unk55(); virtual void Unk56(); virtual void Unk57();
    virtual const char* GetName();           // 0x1d0

    char pad08[0x0c];
    uint32_t formID;                         // 0x14
};

struct LoadArgs_140f52080
{
    SaveBuffer_140f52080* buffer;            // 0x00
    Reference_140f52080* reference;          // 0x08
};

extern char DAT_142d4a400;                   // log format

Actor_140f52080* FUN_14071a080(Reference_140f52080* reference);
void FUN_140d06e20(SaveBuffer_140f52080* buffer, void* data, uint32_t size, uint32_t alignment);
void FUN_140d06d40(SaveBuffer_140f52080* buffer, BSFixedString* string);
void FUN_1406a7a80(void* data, SaveBuffer_140f52080* buffer);
Registry_140f52080* FUN_1406bf130();
bool FUN_140153cc0(Reference_140f52080* reference);
bool FUN_1407205e0(Actor_140f52080* actor, uint32_t id);
void FUN_140cd9da0(void* format, const char* name, uint32_t formID);
void FUN_1406be890(Handler_140f52080* handler);

struct LoadTarget_140f52080
{
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Detach(Reference_140f52080* reference);   // 0x40

    char data[0x18];                         // 0x08
    Handler_140f52080* handler;              // 0x20

    void FUN_140f52080(LoadArgs_140f52080* args);
};

// Loads the handler from the save: reads the owner id and the handler's type name, creates it through the registry
// and lets it load; when the reference is an actor that no longer owns it, the handler is discarded.
void LoadTarget_140f52080::FUN_140f52080(LoadArgs_140f52080* args)
{
    Reference_140f52080* reference = args->reference;
    SaveBuffer_140f52080* buffer = args->buffer;
    Actor_140f52080* actor = 0;
    if (reference)
        actor = FUN_14071a080(reference);
    uint32_t ownerID = 0;
    FUN_140d06e20(buffer, &ownerID, 4, 4);
    FUN_1406a7a80(data, buffer);
    BSFixedString name;
    FUN_141b41ca0(&name);
    FUN_140d06d40(buffer, &name);
    Handler_140f52080* created = 0;
    Registry_140f52080* registry = FUN_1406bf130();
    uint32_t hash;
    FUN_141b10830(&hash, name.data, 0);
    Entry_140f52080* entry = registry->Find(name.data, hash);
    if (entry && entry->value)
        created = entry->value->Create();
    handler = created;
    if (created)
        created->Load(buffer, this);
    if (actor && !FUN_140153cc0(reference) && !FUN_1407205e0(actor, ownerID))
    {
        uint32_t formID = reference->formID;
        FUN_140cd9da0(&DAT_142d4a400, reference->GetName(), formID);
        FUN_1406be890(handler);
        handler = 0;
        Detach(reference);
    }
}
}   // namespace f4m_140f52080

// @f4 0x140f52930
namespace f4m_140f52930 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    template <class U>
    explicit BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : kHandle(arHandle.kHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        kHandle.uiBits = arHandle.kHandle.uiBits;
        return *this;
    }

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void PauseCurrentDialogue(bool abPause) throw();   // slot 174 (+0x570) (name assumed)

    void IncRefCount() { kHandleRefObject.IncRefCount(); }
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x18];
    BSHandleRefObject kHandleRefObject;  // 0x20
};

class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

class DialoguePackage;

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    void CheckForClosestConversation(Actor* apSpeaker, Actor* apTarget, DialoguePackage* apPackage) throw();
};

extern PlayerCharacter* DAT_145aa4388;   // the player

// src: PC_PDB_2019 (TESPackage, 200 bytes)
class TESPackage
{
protected:
    TESPackage();

public:
    virtual void unresolved_vfunc_0();

    char cData08[0xc0];
};

// src: PC_PDB_2019 (DialoguePackage, 0xE8 bytes)
class DialoguePackage : public TESPackage
{
public:
    DialoguePackage(BSPointerHandle<Actor> ahAct, BSPointerHandle<Actor> ahTarg, bool abCreated);

    BSPointerHandle<Actor> hTalkingActor;                // 0xC8
    BSPointerHandle<TESObjectREFR> hGenericSecondLoc;    // 0xCC
    BSPointerHandle<Actor> hActor;                       // 0xD0
    BSPointerHandle<Actor> hTargetActor;                 // 0xD4
    bool bActorHeadTrack;                                // 0xD8
    bool bCreatedPack;                                   // 0xD9
    float fEventWaitTimer;                               // 0xDC
    float fListenTimer;                                  // 0xE0
    bool bSceneGenerated;                                // 0xE4
};

// The object a handle refers to, held by a smart pointer.
template <class T>
static inline NiPointer<T> GetHandleReference(BSPointerHandle<T>& arHandle)
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, spObject);
    return spObject;
}

// A package for a conversation between an actor and its target: pauses the actor's current dialogue and lets the
// player check whether this is the closest conversation.
// src: PC_PDB_2019 0x140f52930
DialoguePackage::DialoguePackage(BSPointerHandle<Actor> ahAct, BSPointerHandle<Actor> ahTarg, bool abCreated)
{
    hActor = ahAct;
    hTargetActor = ahTarg;
    NiPointer<TESObjectREFR> spact;
    FUN_14000ac90(BSPointerHandle<TESObjectREFR>(ahAct), spact);
    if (spact)
        spact->PauseCurrentDialogue(false);
    bCreatedPack = abCreated;
    bActorHeadTrack = true;
    hGenericSecondLoc = BSPointerHandle<TESObjectREFR>();
    fEventWaitTimer = 0.0f;
    fListenTimer = 0.0f;
    bSceneGenerated = false;
    DAT_145aa4388->CheckForClosestConversation(GetHandleReference(ahAct), GetHandleReference(ahTarg), this);
}
}   // namespace f4m_140f52930

// @f4 0x140f52d80
namespace f4m_140f52d80 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    volatile long uiRefCount;
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    char formState[8];
};

class BGSScene;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:
    struct Methods {
        void* formMethods[0x2e0 / 8];
        BGSScene* (*GetCurrentScene)(Actor*);
    };
    BGSScene* GetCurrentScene() { return (*reinterpret_cast<Methods**>(this))->GetCurrentScene(this); }
    char actorData[0x43c - 0x30];
    unsigned uiFlags;
    bool IsDialogueReady() const { return ((uiFlags >> 4) & 1) != 0; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

struct HandleEntry {
    uint32_t iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            aHandle.uiHandle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}


extern float DAT_145b5b6d0;

typedef BSPointerHandle<Actor> ActorHandle;

class DialoguePackage {
public:
    bool Update();

    char pad_0000[0xd0];
    ActorHandle hActor;
    ActorHandle hTargetActor;
    bool bActorHeadTrack;
    bool bCreatedPack;
    float fEventWaitTimer;
    float fListenTimer;
};

static __forceinline bool ScenesDiffer(Actor* apActor, Actor* apTarget)
{
    BGSScene* pTargetScene = apTarget->GetCurrentScene();
    return apActor->GetCurrentScene() != pTargetScene;
}

// src: PC_PDB_2019 0x140f52d80
bool DialoguePackage::Update()
{
    bool bResult = false;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTargetActor, sptarget);
    if (!spactor || !sptarget || !spactor->IsDialogueReady() || !sptarget->IsDialogueReady()) {
        bResult = true;
    } else if (fEventWaitTimer < 0.0f && (!spactor->GetCurrentScene() || ScenesDiffer(spactor, sptarget))) {
        bResult = true;
    } else if (spactor->GetCurrentScene() && sptarget->GetCurrentScene()) {
        bResult = true;
    } else {
        fEventWaitTimer -= DAT_145b5b6d0;
    }
    return bResult;
}
}   // namespace f4m_140f52d80
