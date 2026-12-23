// src/f4staging/f4blk_140f00000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140f0e060
namespace f4m_140f0e060 {
struct NiRTTI;
extern const NiRTTI DAT_145a6ada0;

class TESEffectShader;
class TESObjectCELL;
class ReferenceEffectController;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;

    bool operator==(const BSUntypedPointerHandle& other) const { return handle == other.handle; }
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle();
    Handle GetHandle() const { return handle; }

private:
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class BSTempEffect : public NiObject {
private:
    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    uint32_t effectID;
};

class ReferenceEffect : public BSTempEffect {
public:
    ReferenceEffectController* controller;
    BSPointerHandle<TESObjectREFR> target;
    BSPointerHandle<TESObjectREFR> aimAtTarget;
    bool finished;
};

class ShaderReferenceEffect : public ReferenceEffect {
public:
    uint8_t shaderEffectData[0xA8];
    TESEffectShader* effectShader;
};

template <class T>
class NiPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

private:
    T* item;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() {
        return iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data));
    }
    iterator end() {
        return iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data) + this->size);
    }
};

class ProcessLists {
public:
    void FinishShaderEffect(TESObjectREFR* target, TESEffectShader* shader);

private:
    uint8_t processLists[0x118];
    BSTArray<NiPointer<BSTempEffect> > tempEffects;
    BSSpinLock tempEffectsLock;
};

// src: PC_PDB_2019 0x140f0e060
void ProcessLists::FinishShaderEffect(TESObjectREFR* target, TESEffectShader* shader) {
    BSAutoLock<BSSpinLock> lock(tempEffectsLock);
    auto&& entry = tempEffects.begin();
    const auto end = tempEffects.end();
    for (; entry != end; ++entry) {
        if ((*entry).get() && (*entry).get()->GetRTTI() == &DAT_145a6ada0) {
            ShaderReferenceEffect* effect = static_cast<ShaderReferenceEffect*>((*entry).get());
            const auto effectTarget = effect->target.GetHandle();
            if (effectTarget == target->GetHandle().GetHandle() && effect->effectShader == shader) {
                effect->finished = true;
            }
        }
    }
}
}   // namespace f4m_140f0e060

// @f4 0x140f0e180
namespace f4m_140f0e180 {
struct NiRTTI;
extern const NiRTTI DAT_145a6aab0;

class BGSArtObject;
class TESObjectCELL;
class ReferenceEffectController;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;

    bool operator==(const BSUntypedPointerHandle& other) const { return handle == other.handle; }
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle();
    Handle GetHandle() const { return handle; }

private:
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class BSTempEffect : public NiObject {
private:
    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    uint32_t effectID;
};

class ReferenceEffect : public BSTempEffect {
public:
    ReferenceEffectController* controller;
    BSPointerHandle<TESObjectREFR> target;
    BSPointerHandle<TESObjectREFR> aimAtTarget;
    bool finished;
};

class ModelReferenceEffect : public ReferenceEffect {
public:
    uint8_t modelEffectData[0x70];
    BGSArtObject* artObject;
};

template <class T>
class NiPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

private:
    T* item;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() {
        return iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data));
    }
    iterator end() {
        return iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data) + this->size);
    }
};

class ProcessLists {
public:
    void FinishModelEffect(TESObjectREFR* target, BGSArtObject* artObject);

private:
    uint8_t processLists[0x118];
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;
    BSSpinLock MagicEffectsLock;
};

// src: PC_PDB_2019 0x140f0e180
void ProcessLists::FinishModelEffect(TESObjectREFR* target, BGSArtObject* artObject) {
    BSAutoLock<BSSpinLock> lock(MagicEffectsLock);
    auto&& entry = MagicEffectA.begin();
    const auto end = MagicEffectA.end();
    for (; entry != end; ++entry) {
        if ((*entry).get() && (*entry).get()->GetRTTI() == &DAT_145a6aab0) {
            ModelReferenceEffect* effect = static_cast<ModelReferenceEffect*>((*entry).get());
            const auto effectTarget = effect->target.GetHandle();
            if (effectTarget == target->GetHandle().GetHandle() && effect->artObject == artObject) {
                effect->finished = true;
            }
        }
    }
}
}   // namespace f4m_140f0e180

// @f4 0x140f0e660
namespace f4m_140f0e660 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    // Q14: the handle has no constructor; a default constructor that zeroes it adds a second zero store of the
    // loop's handle in front of the loop.
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further members are not used here)
// src: modding-community layout (its own virtual functions fill slots 4a and up of the primary virtual table;
// none of them is used here; each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
};

// src: RTTI (Actor: TESObjectREFR at 0; its members are not used here)
// src: modding-community layout (its own virtual functions continue the primary virtual table from slot c0)
class Actor : public TESObjectREFR
{
public:
    virtual void Virtualc0(); virtual void Virtualc1(); virtual void Virtualc2(); virtual void Virtualc3();
    virtual void Virtualc4(); virtual void Virtualc5(); virtual void Virtualc6(); virtual void Virtualc7();
    virtual void Virtualc8(); virtual void Virtualc9(); virtual void Virtualca(); virtual void Virtualcb();
    virtual void Virtualcc(); virtual void Virtualcd(); virtual void Virtualce(); virtual void Virtualcf();
    virtual void Virtuald0(); virtual void Virtuald1(); virtual void Virtuald2(); virtual void Virtuald3();
    virtual void Virtuald4(); virtual void Virtuald5(); virtual void Virtuald6(); virtual void Virtuald7();
    virtual void Virtuald8(); virtual void Virtuald9(); virtual void Virtualda(); virtual void Virtualdb();
    virtual void Virtualdc(); virtual void Virtualdd(); virtual void Virtualde(); virtual void Virtualdf();
    virtual void Virtuale0(); virtual void Virtuale1(); virtual void Virtuale2(); virtual void Virtuale3();
    virtual void Virtuale4(); virtual void Virtuale5(); virtual void Virtuale6(); virtual void Virtuale7();
    virtual void Virtuale8(); virtual void Virtuale9(); virtual void Virtualea(); virtual void Virtualeb();
    virtual void Virtualec(); virtual void Virtualed(); virtual void Virtualee(); virtual void Virtualef();
    virtual void Virtualf0(); virtual void Virtualf1(); virtual void Virtualf2(); virtual void Virtualf3();
    virtual void Virtualf4(); virtual void Virtualf5();
    // src: reasoned name (virtual slot f6; called here to end the dialogue the actor is in)
    virtual void Virtualf6();

    // src: PC_PDB_2019 0x140da8e80
    bool IsinDialogue();
    // src: PC_PDB_2019 0x140d7f650
    BSPointerHandle<TESObjectREFR> GetCurrentTarget();
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740 (Actor), 0x14000ab60 (TESObjectREFR)
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
    // src: PC_PDB_2019 0x14000ac90 (TESObjectREFR)
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
// Q14: the holder keeps the smart pointer as a member; deriving it from NiPointer keeps the actor in a register
// across the release of the target, where the game reloads it.
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle and holds it while the expression is evaluated)
class ScopedRefLookup : public NiPointer<TESObjectREFR>
{
public:
    explicit ScopedRefLookup(const BSPointerHandle<TESObjectREFR>& arHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~ScopedRefLookup()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

typedef BSTArray<BSPointerHandle<Actor> > ActorHandleArray;

// src: PC_PDB_2019 (the player character)
extern TESObjectREFR* DAT_145aa4388;

// src: reasoned name (the player character as a reference)
inline TESObjectREFR* GetPlayerRef() { return DAT_145aa4388; }

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    void StopAllActorsInDialog();

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    ActorHandleArray HighActorHandleArray;              // 40
};

// src: PC_PDB_2019 0x140f0e660
// Ends the dialogue of every high process actor that is talking to someone other than the player.
void ProcessLists::StopAllActorsInDialog()
{
    BSPointerHandle<Actor> hactor;

    // Walk the handles of the high process actors.
    for (auto it = HighActorHandleArray.GetFirst(), itEnd = HighActorHandleArray.GetPastLast(); it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the releases.
        const ActorHandleArray::iterator& itCurrent = it;
        hactor = *itCurrent;

        // Look the actor up by its handle.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps the actor on the stack and reloads it after every call.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));

        // An actor in dialogue whose current target is not the player stops talking.
        // Q14: the target is compared through the smart pointer's operator!= and the player getter; the built-in
        // comparison or the global read directly reads the player after the target lookup instead of before it.
        if (spactor && spactor->IsinDialogue() && ScopedRefLookup(spactor->GetCurrentTarget()) != GetPlayerRef())
            spactor->Virtualf6();
    }
}
}   // namespace f4m_140f0e660

// @f4 0x140f0e7c0
namespace f4m_140f0e7c0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further members are not used here)
// src: modding-community layout (its own virtual functions fill slots 4a and up of the primary virtual table;
// only IsDead in slot c0 is used here, the others carry their slot numbers)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (slot c0)
    virtual bool IsDead(bool abNotEssential) const;
    virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    void* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    // src: PC_PDB_2019 (spExtraList, the reference's extra data)
    void* spExtraList;             // 100
    uint64_t unk108;                        // 108

    // src: PC_PDB_2019 0x14040ec60
    bool GetRefRespawns() const;

};

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0; only the member written here is named, the others carry their
// offsets)
class Actor : public TESObjectREFR
{
public:
    uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128;
    uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148;
    uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168;
    uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188;
    uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8;
    uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8;
    uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8;
    uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208;
    uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228;
    uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248;
    uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268;
    uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288;
    uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8;
    uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8;
    uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8;
    uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308;
    uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328;
    uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348;
    uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368;
    uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388;
    uint64_t unk390; uint64_t unk398; uint64_t unk3a0; uint64_t unk3a8;
    uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8;
    uint64_t unk3d0; uint64_t unk3d8; uint64_t unk3e0; uint64_t unk3e8;
    uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408;
    uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428;
    uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448;
    uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468;
    uint64_t unk470;
    // src: reasoned name (the day the actor's leveled items were last set up; -1 makes them set up again)
    uint32_t uiLeveledItemsInitDay;         // 478

    // src: PC_PDB_2019 0x140da8700
    bool ShouldReset(uint32_t auiDays, bool abCheckDetach) const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (PROCESS_TYPE; the names of its values are reasoned from the arrays they select)
enum PROCESS_TYPE
{
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3,
    PROCESS_TYPE_COUNT = 4
};

typedef BSTArray<BSPointerHandle<Actor> > ActorHandleArray;

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    void InitActorLeveledItems();

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    ActorHandleArray HighActorHandleArray;              // 40
    ActorHandleArray LowActorHandleArray;               // 58
    ActorHandleArray MiddleHighActorHandleArray;        // 70
    ActorHandleArray MiddleLowActorHandleArray;         // 88
};

// src: PC_PDB_2019 0x140f0e7c0
// Makes the middle low and low process actors that are due for a reset set up their leveled items again.
void ProcessLists::InitActorLeveledItems()
{
    // Q14: the array pointer is declared once outside the loop and the level is counted up right after the
    // switch; a for loop with the pointer set inside it moves the count to the end of the pass and drops the
    // alignment of the inner loop, and a pointer declared per pass gives other registers their roles.
    ActorHandleArray* pArray = 0;
    int i = PROCESS_TYPE_MIDDLE_LOW;
    while (i < PROCESS_TYPE_COUNT)
    {
        // The handle array of this process level.
        switch (i)
        {
        case PROCESS_TYPE_MIDDLE_LOW:
            pArray = &MiddleLowActorHandleArray;
            break;
        case PROCESS_TYPE_LOW:
            pArray = &LowActorHandleArray;
            break;
        }
        ++i;
        if (!pArray)
            continue;

        // Walk the handles of the actors at this level.
        for (auto it = pArray->GetFirst(), itEnd = pArray->GetPastLast(); it != itEnd; ++it)
        {
            // Q14: the element is read through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const ActorHandleArray::iterator& itCurrent = it;
            BSPointerHandle<Actor> hActor = *itCurrent;

            // Look the actor up by its handle.
            // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
            // handed straight to GetSmartPointer keeps other stack slots and gives other registers their roles.
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hActor));
            if (spactor)
            {
                // A living actor that respawns and is due for a reset gets its leveled items set up again.
                if (!spactor->IsDead(false) && spactor->GetRefRespawns() && spactor->ShouldReset(0xffffffff, true)
                    && spactor->uiLeveledItemsInitDay != 0)
                    spactor->uiLeveledItemsInitDay = 0xffffffff;
            }
        }
    }
}
}   // namespace f4m_140f0e7c0

// @f4 0x140f0ec80
namespace f4m_140f0ec80 {
template <int A, int B> class BSUntypedPointerHandle { public: unsigned int h; };
template <class T, class U> class BSPointerHandle { public: unsigned int h; };
class Actor;
class HandleManager;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    unsigned int uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() throw()
    {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&uiRefCount), -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESFormBase
{
public:
    virtual ~TESFormBase();
    char pad[0x18];
};

class Actor : public TESFormBase, public BSHandleRefObject
{
public:
    void UnloadPermanentMagic() throw();
};
extern Actor* DAT_145aa4388;

template <class T> class NiPointer
{
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (apObject != pOld) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

struct HandleEntry
{
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) throw();
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) throw();
};

template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) throw()
{
    const unsigned int iBits = h.h;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        out = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (out.m_pObject->uiRefCount >> 11) != iIndex) {
            h.h = 0;
            out = 0;
        }
    } else {
        out = 0;
    }
    return out.m_pObject != 0;
}

template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) throw()
{
    const unsigned int iBits = h.h;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        out = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (out.m_pObject->uiRefCount >> 11) != iIndex)
            out = 0;
    } else {
        out = 0;
    }
    return out.m_pObject != 0;
}


class IteratorBase { public: ~IteratorBase() throw() {} };
class HandleIterator : public IteratorBase {
public:
    ActorHandle* p;
    HandleIterator(ActorHandle* ap) : p(ap) {}
    ActorHandle& operator*() const { return *p; }
    HandleIterator& operator++() { ++p; return *this; }
    bool operator!=(const HandleIterator& o) const { return p != o.p; }
};

class ActorHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    HandleIterator begin() { ActorHandle* first = 0; if (size) first = (ActorHandle*)data; return HandleIterator(first); }
    HandleIterator end() { ActorHandle* last; if (!size) last = 0; else last = (ActorHandle*)data + size; return HandleIterator(last); }
};

class ProcessLists {
public:
    void UnloadAllActorPermanentMagic();
    char pad[0x40];
    ActorHandleArray HighActorHandleArray;
    char pad2[0x70 - 0x58];
    ActorHandleArray MiddleHighActorHandleArray;
};

// src: PC_PDB_2019 0x140f0ec80
void ProcessLists::UnloadAllActorPermanentMagic()
{
    for (ActorHandle& h : HighActorHandleArray) {
        ActorHandle hactor = h;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor.m_pObject)
            spactor.m_pObject->UnloadPermanentMagic();
    }
    for (ActorHandle& h : MiddleHighActorHandleArray) {
        ActorHandle hactor = h;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor.m_pObject)
            spactor.m_pObject->UnloadPermanentMagic();
    }
    if (DAT_145aa4388)
        DAT_145aa4388->UnloadPermanentMagic();
}
}   // namespace f4m_140f0ec80

// @f4 0x140f0edf0
namespace f4m_140f0edf0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return Iterator(first);
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};
class Actor;
class TESWorldSpace;
class Calendar;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class AIProcess {
public:
  char processData[0x48];
  float fLastUpdateHour;
};
struct ActorMethods {
  void *before[254];
  bool (*slot254)(Actor *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xb8 - 0x30];
  void *parentCell;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0xc0];
  AIProcess *currentProcess;
};
inline bool IsBitSet(unsigned flags, unsigned bit) {
  return ((flags >> bit) & 1) != 0;
}

extern Calendar *DAT_1458d0ac0;
extern Actor *DAT_145aa4388;
extern unsigned DAT_145aa4390;
extern float FUN_140d1dae0(Calendar const *self);
extern TESWorldSpace *FUN_14040f290(TESObjectREFR const *self);
extern bool FUN_140da7080(Actor *self);
extern bool FUN_140da6f10(Actor *self, Actor *apLeader);
extern void FUN_140d7a6c0(Actor *self, float afDelta);

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class ProcessLists {
  char listState[0x40];
  BSTArray<ActorHandle> HighActorHandleArray;
public:
  void ProcessHighActorsForFastTravel();
};

// src: PC_PDB_2019 0x140f0edf0
void ProcessLists::ProcessHighActorsForFastTravel() {
  for (ActorHandle hactor : HighActorHandleArray) {
    if (hactor.value != DAT_145aa4390) {
      NiPointer<Actor> spactor;
      ActorManager::GetSmartPointer(hactor, spactor);
      Actor *actor = spactor.ptr;
      if (actor) {
        if (!IsBitSet(actor->flags, 21) &&
            (actor->parentCell || FUN_14040f290(actor)) &&
            actor->currentProcess && !IsBitSet(actor->flags, 5) &&
            !IsBitSet(actor->flags, 11) &&
            !(*reinterpret_cast<ActorMethods **>(actor))->slot254(actor)) {
          float fLast = actor->currentProcess->fLastUpdateHour;
          float fHour = FUN_140d1dae0(DAT_1458d0ac0);
          float fDelta = fHour - fLast;
          if (!(fHour >= fLast))
            fDelta = fHour + 24.0f - fLast;
          if (!(fDelta >= 0.05))
            fDelta = 0;
          if (!FUN_140da7080(actor) && !FUN_140da6f10(actor, DAT_145aa4388))
            FUN_140d7a6c0(actor, fDelta);
        }
      }
    }
  }
}
}   // namespace f4m_140f0edf0

// @f4 0x140f0efd0
namespace f4m_140f0efd0 {
// src: PC_PDB_2019 0x140f0efd0
// Walks HighActorHandleArray and clears each actor's detection event.

class HandleManager;

class TESForm {
public:
	virtual ~TESForm();
};

class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	unsigned int m_uiRefCount;
};

class TESObjectREFR : public TESForm {
public:
	char _pad[0x18];
	BSHandleRefObject handleRef;
};

class AIProcess {
public:
	void RemoveDetectionEvent();
};

class Actor : public TESObjectREFR {
public:
	char _pad_actor[0x300 - 0x30];
	AIProcess* pCurrentProcess;
};

static_assert(offsetof(TESObjectREFR, handleRef) == 0x20, "handleRef");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "pCurrentProcess");

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <unsigned int FREE, unsigned int AGE>
class BSUntypedPointerHandle {
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	unsigned int m_bits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	static bool GetSmartPointer(
		BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};

// L0393: empty base with user-declared destructor keeps the iterator in a home slot.
class BSTArrayIteratorBase {
public:
	~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
	BSTArrayIterator() : p(0) {}
	explicit BSTArrayIterator(T* ap) : p(ap) {}

	bool operator!=(const BSTArrayIterator& aRhs) const { return p != aRhs.p; }
	BSTArrayIterator& operator++()
	{
		++p;
		return *this;
	}
	T& operator*() const { return *p; }

	T* p;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	BSTArrayIterator<T> begin()
	{
		T* first = 0;
		if (size) {
			first = static_cast<T*>(data);
		}
		return BSTArrayIterator<T>(first);
	}

	BSTArrayIterator<T> end()
	{
		T* last;
		if (!size) {
			last = 0;
		} else {
			last = static_cast<T*>(data) + size;
		}
		return BSTArrayIterator<T>(last);
	}
};

class ProcessLists {
public:
	char _pad[0x40];
	BSTArray<unsigned int> HighActorHandleArray;

	void RemoveDetectionEventsOnActors();
};

static_assert(offsetof(ProcessLists, HighActorHandleArray) == 0x40, "HighActorHandleArray");

void ProcessLists::RemoveDetectionEventsOnActors()
{
	for (unsigned int& bits : HighActorHandleArray) {
		BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor;
		hactor.m_bits = bits;
		NiPointer<Actor> spactor;
		spactor.m_pObject = 0;
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
		Actor* pActor = spactor.m_pObject;
		if (pActor) {
			pActor->pCurrentProcess->RemoveDetectionEvent();

			BSHandleRefObject* pRef = &pActor->handleRef;
			unsigned int uiNewRefCount = static_cast<unsigned int>(
				_InterlockedDecrement(reinterpret_cast<long*>(&pRef->m_uiRefCount)));
			if ((uiNewRefCount & 0x3FF) == 0) {
				pRef->DeleteThis();
			}
		}
	}
}
}   // namespace f4m_140f0efd0
