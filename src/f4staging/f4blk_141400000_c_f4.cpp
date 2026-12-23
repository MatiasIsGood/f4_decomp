// src/f4staging/f4blk_141400000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <new>

// @f4 0x14140c540
namespace f4m_14140c540 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    const char* QString() const;

    void* pData;
};

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSUtilities)
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abDepthFirst);
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

// src: PC_PDB_2019 (CFilter)
class CFilter
{
public:
    CFilter(const CFilter& arFilter) : usLayerAndFlags(arFilter.usLayerAndFlags), usSystemGroup(arFilter.usSystemGroup) {}
    unsigned short GetSystemGroup() const { return usSystemGroup; }

    unsigned short usLayerAndFlags;
    unsigned short usSystemGroup;
};

class Actor;

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    enum
    {
        kACHR = 0x41
    };

    virtual ~TESForm();

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    Actor* AsActor() { return cFormType == kACHR ? reinterpret_cast<Actor*>(this) : 0; }
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    CFilter GetCollisionFilter() const;
};

// src: PC_PDB_2019 (BSTerrainEffect)
class BSTerrainEffect
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    BSTerrainEffect();
    virtual ~BSTerrainEffect();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void Slot068();
    virtual void Slot070();
    virtual void Slot078();
    virtual void Slot080();
    virtual void Slot088();
    virtual void Slot090();
    virtual void Slot098();
    virtual void Slot0A0();
    virtual void Slot0A8();
    virtual void Slot0B0();
    virtual void Slot0B8();
    virtual void Slot0C0();
    virtual void Slot0C8();
    virtual void Slot0D0();
    virtual void Slot0D8();
    virtual void Slot0E0();
    virtual void Slot0E8();
    virtual void Slot0F0();
    virtual void Slot0F8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual bool SetupTerrainEffect(const char* apModelName, const BSPointerHandle<TESObjectREFR>& arTarget, unsigned int auiCollisionGroup);

    void SetFollowNode(NiAVObject* apNode);
    NiAVObject* GetRoot() const { return *(NiAVObject* const*)((const char*)this + 0x88); }

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    void FUN_140f0d920(BSTerrainEffect* apEffect);
};

extern ProcessLists* DAT_1458cee98;

namespace BSScript
{
class IVirtualMachine;

namespace ErrorLogger
{
enum Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};
} // namespace ErrorLogger
} // namespace BSScript

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x14140c540
void mem_ObjectReference_PlayTerrainEffect(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, const BSFixedString& arg1, const BSFixedString& arg2)
{
    BSTerrainEffect* pEffect = new BSTerrainEffect;
    unsigned int uiGroup;
    Actor* pActor = apSelf->AsActor();
    if (pActor)
        uiGroup = pActor->GetCollisionFilter().GetSystemGroup();
    else
        uiGroup = 0;
    const char* pModelName = arg1.QString();
    if (pEffect->SetupTerrainEffect(pModelName, apSelf->GetHandle(), uiGroup))
    {
        NiPointer<NiAVObject> spNode;
        NiAVObject* pRoot = pEffect->GetRoot();
        if (pRoot)
        {
            spNode = BSUtilities::GetObjectByName(pRoot, BSFixedString(arg2), true, true);
            if (spNode)
                pEffect->SetFollowNode(spNode);
        }
        DAT_1458cee98->FUN_140f0d920(pEffect);
    }
    else
    {
        delete pEffect;
        LogFormError(apSelf, "Could not set up terrain effect.", apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
    }
}
} // namespace GameScript
}   // namespace f4m_14140c540

// @f4 0x14140cba0
namespace f4m_14140cba0 {
class Actor;
class ExtraDataList;
class HandleManager;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef()
    {
        _InterlockedIncrement(&refCountAndHandle);
    }

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
    unsigned char referenceData[0xa0];

public:
    NiPoint3 location;
    unsigned char placementData[0x24];
    ExtraDataList* extraList;
    unsigned char referenceTail[8];
};

class AIProcess
{
public:
    void KnockExplosion(Actor* apActor, const NiPoint3& arOrigin, float afForce);
};

class Actor : public TESObjectREFR
{
    unsigned char actorData[0x1f0];

public:
    AIProcess* pCurrentProcess;
};

extern "C" int FUN_140db8920(Actor* apActor);

template <class T>
class NiPointer
{
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer()
    {
        if (object)
            object->DecRef();
    }

    NiPointer& operator=(T* replacement)
    {
        if (object != replacement)
        {
            T* previous = object;
            if (replacement)
                replacement->IncRef();
            object = replacement;
            if (previous)
                previous->DecRef();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& other)
    {
        if (object != other.object)
        {
            T* previous = object;
            if (other.object)
                other.object->IncRef();
            object = other.object;
            if (previous)
                previous->DecRef();
        }
        return *this;
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : private Handle
{
public:
    NiPointer<T> get() const;
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

extern "C" BSPointerHandle<TESObjectREFR> DAT_1438cce04;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Handle>
inline NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> pointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, pointer);
    return pointer;
}

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    void* pData;
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity { kError = 2 };
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual const BSFixedString& GetErrorMessage() const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            explicit CachedErrorMessageImpl(T message) : source(message) {}
            virtual const BSFixedString& GetErrorMessage() const;

        private:
            T source;
            BSFixedString cachedMessage;
        };
    }

    class IVirtualMachine
    {
        struct VirtualFunctions
        {
            void (*precedingSlots[60])();
            void (*PostCachedErrorToLogger)(const IVirtualMachine*, const ICachedErrorMessage&, unsigned int, ErrorLogger::Severity);
        };

        const VirtualFunctions* functions;

    public:
        void PostCachedErrorToLogger(const ICachedErrorMessage& message, unsigned int stackID, ErrorLogger::Severity severity) const
        {
            functions->PostCachedErrorToLogger(this, message, stackID, severity);
        }
    };
}

namespace GameScript
{
    class RefrOrInventoryObj
    {
    public:
        TESObjectREFR* pRef;
        TESObjectREFR* pContainer;
        unsigned short usUniqueID;
    };

    void LogFormError(const TESForm*, const char*, BSScript::IVirtualMachine*, unsigned int, BSScript::ErrorLogger::Severity);

    extern "C" const char DAT_142da8f80[];

    // src: PC_PDB_2019 0x14140cba0
    void mem_ObjectReference_PushActorAway(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                          RefrOrInventoryObj* apSelf, Actor* arg1, float arg2)
    {
        if (arg1)
        {
            AIProcess* process = arg1->pCurrentProcess;
            if (process && FUN_140db8920(arg1) == 0)
            {
                NiPointer<TESObjectREFR> spsourceRef = BSPointerHandle<TESObjectREFR>(DAT_1438cce04).get();
                if (apSelf->pRef)
                {
                    spsourceRef = apSelf->pRef->extraList->GetContainerReferenceHandle().get();
                    if (!spsourceRef.get())
                        spsourceRef = apSelf->pRef;
                }
                else
                {
                    spsourceRef = apSelf->pContainer;
                }
                process->KnockExplosion(arg1, spsourceRef->location, arg2);
            }
            else
            {
                LogFormError(arg1, DAT_142da8f80,
                             apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            BSScript::Internal::CachedErrorMessageImpl<const char*> message("Cannot push back a None actor");
            apVM->PostCachedErrorToLogger(message, auiStackID, BSScript::ErrorLogger::kError);
        }
    }
}
}   // namespace f4m_14140cba0

// @f4 0x14140cde0
namespace f4m_14140cde0 {
class TESObjectREFR;

namespace Workshop {
bool IsWorkshopActi(const TESObjectREFR& arRef);
void RecalculateResources(TESObjectREFR& arRef);
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMsg) : msg(aMsg) {}
    T msg;
    BSFixedString fixedStr;
};
}

class IVirtualMachine {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v2a() = 0; virtual void v2b() = 0;
    virtual void v2c() = 0; virtual void v2d() = 0; virtual void v2e() = 0; virtual void v2f() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v3a() = 0; virtual void v3b() = 0;
    virtual void TraceStack(const ICachedErrorMessage& arMsg, uint32_t auiStackID, uint32_t aeSeverity) = 0;
};

}

extern const char DAT_142da8fd0[];

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x14140cde0
void mem_ObjectReference_RecalculateResources(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf)
{
    if (Workshop::IsWorkshopActi(*apSelf))
    {
        Workshop::RecalculateResources(*apSelf);
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg(DAT_142da8fd0);
        apVM->TraceStack(msg, auiStackID, 2);
    }
}
}
}
}   // namespace f4m_14140cde0

// @f4 0x14140cf00
#pragma push_macro("VSLOT")
namespace f4m_14140cf00 {
#define VSLOT(n) virtual void VirtualSlot##n();

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;   // 00
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        Variable(const Variable& arOther)
        {
            kValue.p = 0;
            Assign(arOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48)
        virtual bool ReturnFromLatent(unsigned int auiStackID, const Variable& arReturnValue);   // +0x188
        VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
        virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}


class BSHandleRefObject : public NiRefObject
{
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arRHS) : kHandle(arRHS.kHandle) {}

    Handle kHandle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BGSComponent : public TESForm
{
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
        {
            __assume(apObject != 0);
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pObject;
};

namespace GameScript
{
    class __declspec(novtable) DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        unsigned int uiStackID;   // 0C
    };
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arspFunctor);
};

extern GameVM* DAT_1458d3308;   // GameVM::pinstanceS (BSTSingletonSDM storage, not in the shared symbol map)

namespace GameScript
{
    namespace
    {
        class RemoveComponentFunctor : public DelayFunctor
        {
        public:
            RemoveComponentFunctor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, const BSPointerHandle<TESObjectREFR>& ahRef, unsigned int auiComponentID, unsigned int auiCount, bool abSilent) :
                DelayFunctor(auiStackID),
                spVM(apVM),
                hRef(ahRef),
                uiComponentID(auiComponentID),
                uiCount(auiCount),
                bSilent(abSilent)
            {
            }
            virtual BSScript::Variable operator()();

            BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 10
            BSPointerHandle<TESObjectREFR> hRef;               // 18
            unsigned int uiComponentID;                        // 1C
            unsigned int uiCount;                              // 20
            bool bSilent;                                      // 24
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x14140cf00
        bool latentMem_ObjectReference_RemoveComponents(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, BGSComponent* arg1, unsigned int arg2, bool arg3)
        {
            bool bResult = true;
            if (arg1)
            {
                BSTSmartPointer<DelayFunctor> spFunctor(new RemoveComponentFunctor(apVM, auiStackID, apSelf->GetHandle(), arg1->iFormID, arg2, arg3));
                bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
            }
            else
            {
                apVM->TraceStack("Cannot remove None components", auiStackID, BSScript::ErrorLogger::kError);
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(DAT_142bd23c0);
                }
                apVM->ReturnFromLatent(auiStackID, DAT_145a69250);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_14140cf00
#pragma pop_macro("VSLOT")
