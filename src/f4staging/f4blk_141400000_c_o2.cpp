// src/f4staging/f4blk_141400000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include <new>

// @f4 0x14140c030
namespace f4m_14140c030 {
// src: PC_PDB_2019 0x14140c030 (function name, parameters and locals)
// src: PDB 1.10.155 (class, member, method, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const BSFixedString& arString) throw();
    ~BSFixedString() throw();

    BSFixedString& operator=(const BSFixedString& arString) throw();

    void* pData;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

class BSAnimationGraphManager;
class BSAnimationGraphChannel;
class BShkbAnimationGraph;
class NiAVObject;
template <class T> class BSScrapArray;
template <class T, template <class> class TRefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class, virtual slots, NotifyAnimationGraph and its parameter; a private stand-in because the shared header declares no NotifyAnimationGraph)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder() throw();
protected:
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName) throw();
public:
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
private:
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, bool& arbOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, int& ariOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, float& arfOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, float& arOut) const;
public:
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);

    bool NotifyAnimationGraph(const BSFixedString& arEventName) throw() { return NotifyAnimationGraphImpl(arEventName); }
};

// src: PDB 1.10.155 (bases, the size, 0x110; a private stand-in because the shared header declares no virtual list)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    uint8_t unknown0b8[0x58];
};

namespace BSScript
{
    // src: PDB 1.10.155 (enumeration)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3
        };
    };

    // src: PDB 1.10.155 (class, virtual slots)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() throw();
        virtual ~ICachedErrorMessage() throw();
        virtual void GetErrorMsg(BSFixedString& arMessage) const throw() = 0;
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (class template, members)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) throw() : kMessage(aMessage) {}
            virtual void GetErrorMsg(BSFixedString& arMessage) const throw();

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    // src: PDB 1.10.155 (member)
    struct BSIntrusiveRefCounted
    {
        unsigned int uiRefCount;
    };

    // src: PDB 1.10.155 (class, virtual slots; the PostCachedErrorToLogger overloads are declared in descending slot order)
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();    // 000
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void unknown060();
        virtual void unknown068();
        virtual void unknown070();
        virtual void unknown078();
        virtual void unknown080();
        virtual void unknown088();
        virtual void unknown090();
        virtual void unknown098();
        virtual void unknown0a0();
        virtual void unknown0a8();
        virtual void unknown0b0();
        virtual void unknown0b8();
        virtual void unknown0c0();
        virtual void unknown0c8();
        virtual void unknown0d0();
        virtual void unknown0d8();
        virtual void unknown0e0();
        virtual void unknown0e8();
        virtual void unknown0f0();
        virtual void unknown0f8();
        virtual void unknown100();
        virtual void unknown108();
        virtual void unknown110();
        virtual void unknown118();
        virtual void unknown120();
        virtual void unknown128();
        virtual void unknown130();
        virtual void unknown138();
        virtual void unknown140();
        virtual void unknown148();
        virtual void unknown150();
        virtual void unknown158();
        virtual void unknown160();
        virtual void unknown168();
        virtual void unknown170();
        virtual void unknown178();
        virtual void unknown180();
        virtual void unknown188();
        virtual void unknown190();
        virtual void unknown198();
        virtual void unknown1a0();
        virtual void unknown1a8();
        virtual void unknown1b0();
        virtual void unknown1b8();
        virtual void unknown1c0();
        virtual void unknown1c8();
        virtual void unknown1d0();
        virtual void unknown1d8();
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, ErrorLogger::Severity) const throw();    // 1e8
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, unsigned int, ErrorLogger::Severity) const throw();    // 1e0
    };
}

namespace GameScript
{
    // src: PC_PDB_2019 0x141359110
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                      BSScript::ErrorLogger::Severity aeSeverity) throw();

    namespace
    {
        bool mem_ObjectReference_PlaySyncedAnimationSS(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                                                       const BSFixedString& arg1, TESObjectREFR* arg2, const BSFixedString& arg3) throw();
    }
}

// a string literal with no name in the shared map, read at its use through its placeholder
extern const char DAT_142da8d60[];
extern const char DAT_142da8da0[];

namespace GameScript
{
    namespace
    {
        bool mem_ObjectReference_PlaySyncedAnimationSS(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                                                       const BSFixedString& arg1, TESObjectREFR* arg2, const BSFixedString& arg3) throw()
        {
    BSFixedString sanim1(arg1);
    BSFixedString sanim2(arg3);
    bool bResult = false;  // Q14: result accumulator, kept for the bytes (the PDB lists no such local)
    TESObjectREFR* pSelf = (apSelf->cFormType == 0x41 ? apSelf : (TESObjectREFR*)0);  // Q14: form-type-checked self, kept for the bytes (the PDB lists no such local)

    if (arg2)
    {
        if (pSelf == 0)
        {
            if ((arg2->cFormType == 0x41 ? arg2 : (TESObjectREFR*)0) == 0)
            {
                bResult = apSelf->NotifyAnimationGraph(sanim1);
                bResult = arg2->NotifyAnimationGraph(sanim2) || bResult;
            }
            else
            {
                LogFormError(arg2, DAT_142da8d60, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        }
        else
        {
            LogFormError(apSelf, DAT_142da8da0, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    }
    else
    {
        apVM->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot play an animation on a None object"),
                                       auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }

            return bResult;
        }
    }
}
}   // namespace f4m_14140c030

// @f4 0x14140c6e0
namespace f4m_14140c6e0 {
extern const char DAT_142da7fe0[];
extern void* DAT_145aa4288;

struct Ref_14140c6e0
{
    char pad00[0xd0];
    float posX;     // 0xd0
    float posY;     // 0xd4
};

void* FUN_14040f290(Ref_14140c6e0* ref) throw();
void FUN_1400fc0d0(void* world, void* cell, int x, int y, bool flag) throw();
void FUN_141359110(Ref_14140c6e0* ref, const char* text, void* self, uint32_t id, uint32_t level) throw();

static float FloorF(float v)
{
    float t = (float)(int)v;
    if (!(v - t >= 0.0f))
        t -= 1.0f;
    return t;
}

void FUN_14140c6e0(void* self, uint32_t id, Ref_14140c6e0* ref)
{
    void* cell = FUN_14040f290(ref);
    if (cell) {
        float fy = FloorF(ref->posY);
        float fx = FloorF(ref->posX);
        FUN_1400fc0d0(DAT_145aa4288, cell, (int)fx >> 12, (int)fy >> 12, true);
    } else {
        FUN_141359110(ref, "PreloadExteriorCell called on non-exterior ref.", self, id, 2);
    }
}
}   // namespace f4m_14140c6e0

// @f4 0x14140ce90
namespace f4m_14140ce90 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

enum ITEM_REMOVE_REASON
{
};

class TESObjectREFR : public TESForm
{
public:
    void RemoveAllItems(TESObjectREFR* target, ITEM_REMOVE_REASON reason);
};

namespace BSScript
{
    class IVirtualMachine;

    namespace ErrorLogger
    {
        enum Severity
        {
        };
    }
}

class PlayerCharacter
{
public:
    void CheckForQuestTargetUpdate(TESObjectREFR* object);
};

namespace GameScript
{
    void LogFormError(TESForm const* form, char const* message, BSScript::IVirtualMachine* machine, unsigned int index, BSScript::ErrorLogger::Severity severity);
}

extern PlayerCharacter* DAT_145aa4388;
extern char DAT_142da9010[];

void FUN_14140ce90(BSScript::IVirtualMachine* machine, unsigned int index, TESObjectREFR* source, TESObjectREFR* target, uint8_t reason)
{
    if (source != target)
    {
        source->RemoveAllItems(target, (ITEM_REMOVE_REASON)(reason != 0));
        DAT_145aa4388->CheckForQuestTargetUpdate(source);
        return;
    }
    GameScript::LogFormError(source, DAT_142da9010, machine, index, (BSScript::ErrorLogger::Severity)2);
}
}   // namespace f4m_14140ce90
