// src/f4staging/f4blk_140f60000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140f6b1d0
namespace f4m_140f6b1d0 {
class BSFixedString;
class NiAVObject;
class BGSSoundDescriptorForm;

// src: PC_PDB_2019 (TBO_InstanceData: reference counted, the count after the virtual table)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    unsigned int uiRefCount;     // 0x08
};

// src: PC_PDB_2019 (TESObjectWEAP: its own instance data at 0x198)
class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 (TESObjectWEAP::InstanceData: the attack sound at 0x10)
    class InstanceData : public TBO_InstanceData
    {
    public:
        BGSSoundDescriptorForm* pAttackSound;   // 0x10
    };

    char cData000[0x198];
    InstanceData kWeaponData;   // 0x198
};

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && !_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)))
            delete pOld;
    }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>: an object and its instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;                                        // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 0x08
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}

    unsigned int uiIndex;
};

enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_SWING = 2
};

namespace BGSAudio
{
    void PlayOneShot(const BGSSoundDescriptorForm* apDescriptor, unsigned int auiFlags, const NiPoint3* apPosition, NiAVObject* apFollowObject);
}

__declspec(noalias) BGSEquipIndex FUN_140f70050();

// src: PC_PDB_2019 (Actor: the virtual slots this function uses, its position at 0xd0)
class Actor
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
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
    virtual NiAVObject* Get3D() const;   // slot 140 (name assumed)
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
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);   // slot 259 (name assumed)

    void SetAttackState(BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM aeState);
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;

    char cData008[0xd0 - 0x08];
    NiPoint3 kLocation;   // 0xd0
};

// src: PC_PDB_2019 (WeaponSwingHandler, an IHandlerFunctor<Actor, BSFixedString>)
class WeaponSwingHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// The weapon's attack sound, from the instance data or else from the weapon itself.
inline BGSSoundDescriptorForm* GetAttackSound(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    const TBO_InstanceData* pData = arWeapon.spInstanceData;
    return pData ? static_cast<const TESObjectWEAP::InstanceData*>(pData)->pAttackSound : arWeapon.pObject->kWeaponData.pAttackSound;
}

// Puts the actor's weapon into its swing and plays the weapon's attack sound at the actor.
// src: PC_PDB_2019 0x140f6b1d0
bool WeaponSwingHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    const BGSEquipIndex equipIndex = FUN_140f70050();
    arActor.SetAttackState(equipIndex, ATTACK_STATE_SWING);
    const BGSObjectInstanceT<TESObjectWEAP> kWeapon = arActor.GetCurrentWeapon(equipIndex);
    if (kWeapon.pObject && GetAttackSound(kWeapon))
        BGSAudio::PlayOneShot(GetAttackSound(kWeapon), 0, &arActor.kLocation, arActor.Get3D());
    arActor.WeaponSwingCallBack(equipIndex);
    return true;
}
}   // namespace f4m_140f6b1d0

// @f4 0x140f6b7b0
namespace f4m_140f6b7b0 {
class Actor;
class BSFixedString;

// Captures of the per-item visitor: the event's slot type and the actor being sheathed.
struct SheatheActorCapture {
    Actor** actor;
};

struct SheatheItemVisitor {
    uint8_t* type;
    SheatheActorCapture* capture;
};

struct EquippedItemArray {
    void FUN_140f71790(SheatheItemVisitor& visitor);
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    EquippedItemArray* FUN_140e7ad00();
};

class Actor {
public:
    AIProcess* GetCurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const uint8_t*>(this) + 0x300);
    }
};

template <class Object, class Key> class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Object& object, const Key& key) = 0;

    uint32_t refCount; // +0x08
};

class WeaponBeginSheatheHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// Runs the sheathe visitor over the actor's equipped items while holding the item lock.
bool WeaponBeginSheatheHandler::executeHandler(Actor& arActor, const BSFixedString&) // src: PC_PDB_2019 0x140f6b7b0
{
    AIProcess* process = arActor.GetCurrentProcess();
    Actor* actor = &arActor;
    SheatheActorCapture capture = {&actor};
    uint8_t type = 0x2b;
    BSAutoLock<BSSpinLock> locker(process->FUN_140e7ace0());
    EquippedItemArray* items = process->FUN_140e7ad00();
    if (items) {
        SheatheItemVisitor visitor = {&type, &capture};
        items->FUN_140f71790(visitor);
    }
    return true;
}
}   // namespace f4m_140f6b7b0

// @f4 0x140f6be60
namespace f4m_140f6be60 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class Actor;
class BSFixedString;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // The base object (OBJ_REFR data, +0xe0).
    TESForm* QBaseObject() const { return *reinterpret_cast<TESForm* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null handle

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140e75370() const; // AIProcess::GetOccupiedFurniture (bound under a stand-in name)
};

class BGSTerminal : public TESForm
{
public:
    void Show(TESObjectREFR* apTerminalRef);
};

class Actor : public TESObjectREFR
{
public:
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    // Bits 18-19 of the ActorState flags word at +0x134 (the modding community calls them the interacting state).
    unsigned int QStateBits18() const { return (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x134) >> 18) & 3; }
};

extern Actor* DAT_1459d6fd0;

class PlayerTerminalEnterHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6be60
bool PlayerTerminalEnterHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    if (arActor.QStateBits18() == 1)
    {
        BSPointerHandle<TESObjectREFR> curFur = arActor.QCurrentProcess() ? BSPointerHandle<TESObjectREFR>(arActor.QCurrentProcess()->FUN_140e75370())
                                                                              : BSPointerHandle<TESObjectREFR>(DAT_1438cce04);
        NiPointer<TESObjectREFR> spfurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(curFur, spfurniture);
        const BSPointerHandle<TESObjectREFR> furHandle = arActor.QCurrentProcess() ? BSPointerHandle<TESObjectREFR>(arActor.QCurrentProcess()->FUN_140e75370())
                                                                                   : BSPointerHandle<TESObjectREFR>(DAT_1438cce04);
        NiPointer<TESObjectREFR> spfurptr = GetReference(furHandle);
        if (&arActor == DAT_1459d6fd0 && spfurptr && spfurptr->QBaseObject() && spfurptr->QBaseObject()->cFormType == 0x37)
            static_cast<BGSTerminal*>(spfurptr->QBaseObject())->Show(spfurptr);
    }
    return false;
}
}   // namespace f4m_140f6be60
